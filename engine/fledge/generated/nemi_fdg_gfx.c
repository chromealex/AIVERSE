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
typedef struct S_compute_policy_ComputeStats S_compute_policy_ComputeStats;
typedef struct S_compute_policy_ComputeTwin S_compute_policy_ComputeTwin;
typedef struct S_compute_policy_ComputeSwitch S_compute_policy_ComputeSwitch;
typedef struct S_compute_policy_Load S_compute_policy_Load;
typedef struct S_compute_policy_Log S_compute_policy_Log;
typedef struct S_glsl_text__Declared S_glsl_text__Declared;
typedef struct S_gpu_Gpu S_gpu_Gpu;
typedef struct S_gpu_BufferInfo S_gpu_BufferInfo;
typedef struct S_gpu_Time S_gpu_Time;
typedef struct S_gpu_ComputeDesc S_gpu_ComputeDesc;
typedef struct S_gpu_Reading S_gpu_Reading;
typedef struct S_gpu_sort_SortPlan S_gpu_sort_SortPlan;
typedef struct S_gpu_times_FrameTag S_gpu_times_FrameTag;
typedef struct S_gpu_times_GpuTime S_gpu_times_GpuTime;
typedef struct S_gpu_times_ScopeTag S_gpu_times_ScopeTag;
typedef struct S_virtual_pages_PageSlot S_virtual_pages_PageSlot;
typedef struct S_virtual_pages_Pages S_virtual_pages_Pages;
typedef struct S_virtual_pages_Allocation S_virtual_pages_Allocation;
typedef struct S_virtual_pages_Table S_virtual_pages_Table;
typedef struct S_virtual_prefetch_Region S_virtual_prefetch_Region;
typedef struct S_virtual_prefetch_Request S_virtual_prefetch_Request;
typedef struct S_virtual_prefetch_Limits S_virtual_prefetch_Limits;
typedef struct S_virtual_prefetch__Seen S_virtual_prefetch__Seen;
typedef struct S_virtual_prefetch__Candidate S_virtual_prefetch__Candidate;
typedef struct S_virtual_prefetch__Count S_virtual_prefetch__Count;
typedef struct S_json_Reader S_json_Reader;
typedef struct S_json_tree_Tree S_json_tree_Tree;
typedef struct S_fs_Info S_fs_Info;
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_draw_Region S_gpu_draw_Region;
typedef struct S_gpu_draw_TextureInfo S_gpu_draw_TextureInfo;
typedef struct S_gpu_draw_SamplerDesc S_gpu_draw_SamplerDesc;
typedef struct S_gpu_draw_ShaderDesc S_gpu_draw_ShaderDesc;
typedef struct S_gpu_draw_Attribute S_gpu_draw_Attribute;
typedef struct S_gpu_draw_PipelineDesc S_gpu_draw_PipelineDesc;
typedef struct S_gpu_draw_BuildStats S_gpu_draw_BuildStats;
typedef struct S_gpu_draw_PassDesc S_gpu_draw_PassDesc;
typedef struct S_gpu_draw_Attachment S_gpu_draw_Attachment;
typedef struct S_gpu_rays_Geometry S_gpu_rays_Geometry;
typedef struct S_gpu_rays_AccelInfo S_gpu_rays_AccelInfo;
typedef struct S_gpu_rays_Icb S_gpu_rays_Icb;
typedef struct S_gpu_trace_PassTime S_gpu_trace_PassTime;
typedef struct S_gpu_trace_FramePasses S_gpu_trace_FramePasses;
typedef struct S_gpu_trace_ModelCounter S_gpu_trace_ModelCounter;
typedef struct S_gpu_trace_TextureResource S_gpu_trace_TextureResource;
typedef struct { int32_t tag; } tn_enum;
struct S_compute_policy_ComputeStats { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; uint64_t f4; uint32_t f5; uint32_t f6; uint32_t f7; uint32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_compute_policy_ComputeStats) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeStats, f8) == 52, "layout");
_Static_assert(sizeof(struct S_compute_policy_ComputeStats) == 56, "layout");
#endif
struct S_compute_policy_ComputeTwin { double f0; double f1; double f2; int64_t f3; int64_t f4; int64_t f5; int32_t f6; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_compute_policy_ComputeTwin) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f7) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f8) == 53, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f9) == 54, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f10) == 55, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f11) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeTwin, f12) == 57, "layout");
_Static_assert(sizeof(struct S_compute_policy_ComputeTwin) == 64, "layout");
#endif
struct S_compute_policy_ComputeSwitch { int64_t f0; float f1; float f2; uint16_t f3; uint8_t f4; uint8_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_compute_policy_ComputeSwitch) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeSwitch, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeSwitch, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeSwitch, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeSwitch, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeSwitch, f4) == 18, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeSwitch, f5) == 19, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_ComputeSwitch, f6) == 20, "layout");
_Static_assert(sizeof(struct S_compute_policy_ComputeSwitch) == 24, "layout");
#endif
struct S_compute_policy_Load { double f0; double f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_compute_policy_Load) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_Load, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_Load, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_Load, f2) == 16, "layout");
_Static_assert(sizeof(struct S_compute_policy_Load) == 24, "layout");
#endif
struct S_glsl_text__Declared { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_glsl_text__Declared) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_glsl_text__Declared, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_glsl_text__Declared, f1) == 4, "layout");
_Static_assert(sizeof(struct S_glsl_text__Declared) == 8, "layout");
#endif
struct S_gpu_BufferInfo { int64_t f0; int64_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_BufferInfo) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_BufferInfo, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_BufferInfo, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_BufferInfo, f2) == 16, "layout");
_Static_assert(sizeof(struct S_gpu_BufferInfo) == 24, "layout");
#endif
struct S_gpu_Time { int64_t f0; double f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Time) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Time, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Time, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Time, f2) == 16, "layout");
_Static_assert(sizeof(struct S_gpu_Time) == 24, "layout");
#endif
struct S_gpu_Reading { int64_t f0; int64_t f4; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Reading) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Reading, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Reading, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Reading, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Reading, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Reading, f3) == 24, "layout");
_Static_assert(sizeof(struct S_gpu_Reading) == 32, "layout");
#endif
struct S_gpu_sort_SortPlan { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_sort_SortPlan) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_sort_SortPlan, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_sort_SortPlan, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_sort_SortPlan, f2) == 8, "layout");
_Static_assert(sizeof(struct S_gpu_sort_SortPlan) == 12, "layout");
#endif
struct S_gpu_times_FrameTag { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_times_FrameTag) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_FrameTag, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_FrameTag, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_FrameTag, f2) == 16, "layout");
_Static_assert(sizeof(struct S_gpu_times_FrameTag) == 24, "layout");
#endif
struct S_gpu_times_GpuTime { int64_t f0; double f1; int64_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_times_GpuTime) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_GpuTime, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_GpuTime, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_GpuTime, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_GpuTime, f3) == 24, "layout");
_Static_assert(sizeof(struct S_gpu_times_GpuTime) == 32, "layout");
#endif
struct S_gpu_times_ScopeTag { int64_t f0; int64_t f1; double f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_times_ScopeTag) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_ScopeTag, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_ScopeTag, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_ScopeTag, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_times_ScopeTag, f3) == 24, "layout");
_Static_assert(sizeof(struct S_gpu_times_ScopeTag) == 32, "layout");
#endif
struct S_virtual_pages_PageSlot { int64_t f0; int64_t f1; int64_t f2; uint8_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_pages_PageSlot) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_PageSlot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_PageSlot, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_PageSlot, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_PageSlot, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_PageSlot, f4) == 25, "layout");
_Static_assert(sizeof(struct S_virtual_pages_PageSlot) == 32, "layout");
#endif
struct S_virtual_pages_Allocation { int64_t f1; int32_t f0; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_pages_Allocation) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Allocation, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Allocation, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Allocation, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Allocation, f3) == 13, "layout");
_Static_assert(sizeof(struct S_virtual_pages_Allocation) == 16, "layout");
#endif
struct S_virtual_prefetch_Region { double f0; double f1; double f2; double f3; int32_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_prefetch_Region) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Region, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Region, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Region, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Region, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Region, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Region, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Region, f6) == 40, "layout");
_Static_assert(sizeof(struct S_virtual_prefetch_Region) == 48, "layout");
#endif
struct S_virtual_prefetch_Request { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f5; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_prefetch_Request) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Request, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Request, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Request, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Request, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Request, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Request, f4) == 20, "layout");
_Static_assert(sizeof(struct S_virtual_prefetch_Request) == 24, "layout");
#endif
struct S_virtual_prefetch_Limits { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_prefetch_Limits) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch_Limits, f8) == 32, "layout");
_Static_assert(sizeof(struct S_virtual_prefetch_Limits) == 36, "layout");
#endif
struct S_virtual_prefetch__Seen { S_virtual_prefetch_Region f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_prefetch__Seen) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch__Seen, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch__Seen, f1) == 48, "layout");
_Static_assert(sizeof(struct S_virtual_prefetch__Seen) == 56, "layout");
#endif
struct S_fs_Info { int64_t f0; double f1; int32_t f4; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fs_Info) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fs_Info, f3) == 21, "layout");
_Static_assert(sizeof(struct S_fs_Info) == 24, "layout");
#endif
struct S_gpu_draw_Region { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_Region) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f10) == 40, "layout");
_Static_assert(sizeof(struct S_gpu_draw_Region) == 44, "layout");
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
struct S_gpu_draw_BuildStats { int64_t f0; int64_t f1; int64_t f2; int64_t f3; double f4; double f5; int64_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_BuildStats) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_BuildStats, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_BuildStats, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_BuildStats, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_BuildStats, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_BuildStats, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_BuildStats, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_BuildStats, f6) == 48, "layout");
_Static_assert(sizeof(struct S_gpu_draw_BuildStats) == 56, "layout");
#endif
struct S_gpu_rays_Geometry { int64_t f1; int64_t f3; int64_t f5; int64_t f7; int32_t f0; int32_t f2; int32_t f4; int32_t f6; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_rays_Geometry) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f7) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f0) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f2) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Geometry, f8) == 48, "layout");
_Static_assert(sizeof(struct S_gpu_rays_Geometry) == 56, "layout");
#endif
struct S_gpu_rays_AccelInfo { int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; int64_t f7; int32_t f1; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_rays_AccelInfo) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_AccelInfo, f0) == 52, "layout");
_Static_assert(sizeof(struct S_gpu_rays_AccelInfo) == 56, "layout");
#endif
struct S_gpu_trace_ModelCounter { int64_t f0; int64_t f1; int64_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_trace_ModelCounter) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_ModelCounter, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_ModelCounter, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_ModelCounter, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_ModelCounter, f3) == 24, "layout");
_Static_assert(sizeof(struct S_gpu_trace_ModelCounter) == 32, "layout");
#endif
struct S_gpu_trace_TextureResource { int64_t f11; int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; uint8_t f9; uint8_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_trace_TextureResource) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f11) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_TextureResource, f10) == 45, "layout");
_Static_assert(sizeof(struct S_gpu_trace_TextureResource) == 48, "layout");
#endif
typedef struct { int32_t tag; uint64_t v0_0; } E_3b611457;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_3b611457) == 16, "layout");
_Static_assert(__builtin_offsetof(E_3b611457, v0_0) == 8, "layout");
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
typedef struct { int32_t tag; S_gpu_rays_AccelInfo v0_0; } E_a2330f58;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_a2330f58) == 64, "layout");
_Static_assert(__builtin_offsetof(E_a2330f58, v0_0) == 8, "layout");
#endif
struct S_compute_policy_Log { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_compute_policy_Log) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_Log, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_compute_policy_Log, f1) == 8, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
#endif
struct S_gpu_ComputeDesc { tn_str * f0; tn_str * f1; tn_str * f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f10; int32_t f11; uint8_t f9; uint8_t f12; uint8_t f13; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_ComputeDesc) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f9) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f12) == 57, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_ComputeDesc, f13) == 58, "layout");
#endif
struct S_virtual_pages_Pages { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_pages_Pages) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Pages, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Pages, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Pages, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Pages, f3) == 24, "layout");
#endif
struct S_virtual_pages_Table { tn_arr * f0; tn_arr * f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_pages_Table) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Table, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Table, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Table, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Table, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_pages_Table, f4) == 24, "layout");
#endif
struct S_virtual_prefetch__Candidate { int64_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_prefetch__Candidate) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch__Candidate, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch__Candidate, f1) == 8, "layout");
#endif
struct S_virtual_prefetch__Count { int64_t f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_virtual_prefetch__Count) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch__Count, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_virtual_prefetch__Count, f0) == 8, "layout");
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
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
struct S_gpu_draw_TextureDesc { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; tn_arr * f9; tn_str * f10; };
#endif
struct S_gpu_draw_SamplerDesc { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; float f6; float f7; float f8; float f9; int32_t f11; uint8_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_SamplerDesc) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f11) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_SamplerDesc, f10) == 44, "layout");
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
#endif
struct S_gpu_draw_Attachment { int32_t f0; int32_t f1; int32_t f2; float f4; float f5; float f6; float f7; int32_t f8; int32_t f9; int32_t f10; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_Attachment) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f4) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f6) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f7) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f8) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f9) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f10) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attachment, f3) == 40, "layout");
struct S_gpu_rays_Icb { tn_arr * f3; tn_arr * f4; tn_arr * f6; int32_t f0; int32_t f1; int32_t f2; int32_t f5; };
_Static_assert((sizeof(struct S_gpu_rays_Icb) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Icb, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Icb, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Icb, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Icb, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Icb, f1) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Icb, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_rays_Icb, f5) == 36, "layout");
struct S_gpu_trace_PassTime { tn_str * f0; double f1; double f2; };
_Static_assert((sizeof(struct S_gpu_trace_PassTime) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_PassTime, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_PassTime, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_PassTime, f2) == 16, "layout");
struct S_gpu_trace_FramePasses { int64_t f0; double f1; tn_arr * f4; int32_t f2; int32_t f3; };
_Static_assert((sizeof(struct S_gpu_trace_FramePasses) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_FramePasses, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_FramePasses, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_FramePasses, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_FramePasses, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_trace_FramePasses, f3) == 28, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_2;
_Static_assert((sizeof(V_93a359bc_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_13;
_Static_assert((sizeof(V_93a359bc_13) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_13, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_17;
_Static_assert((sizeof(V_93a359bc_17) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_17, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_18;
_Static_assert((sizeof(V_93a359bc_18) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_18, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_18;
_Static_assert((sizeof(V_caa9cd69_18) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_18, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_26;
_Static_assert((sizeof(V_93a359bc_26) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_26, f0) == 8, "layout");
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_d67427f5;
_Static_assert((sizeof(V_d67427f5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_d67427f5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_42;
_Static_assert((sizeof(V_93a359bc_42) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_42, f0) == 8, "layout");
#else
struct S_gpu_rays_Icb { int32_t f0; int32_t f1; int32_t f2; tn_arr * f3; tn_arr * f4; int32_t f5; tn_arr * f6; };
struct S_gpu_trace_PassTime { double f1; double f2; tn_str * f0; };
struct S_gpu_trace_FramePasses { int64_t f0; double f1; int32_t f2; int32_t f3; tn_arr * f4; };
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_2;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_13;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_17;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_18;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_18;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_26;
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_929f09d7;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_42;
#endif
typedef struct { int32_t tag; S_fs_Info f0; } V_1a52e676;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_1a52e676) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(V_1a52e676, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_211;
_Static_assert((sizeof(V_93a359bc_211) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_211, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_211;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_pow pow
#define x_ceil ceil
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_c_copy fdg_c_copy
#define x_fdg_json_plain fdg_json_plain
#define x_fdg_json_same fdg_json_same
#define x_fdg_json_slot fdg_json_slot
#define x_fdg_json_closing fdg_json_closing
#define x_fdg_json_unescape fdg_json_unescape
#define x_fdg_fs_list fdg_fs_list
#define x_fdg_fs_text fdg_fs_text
#define x_fdg_fs_error fdg_fs_error
#define x_fdg_fs_stat fdg_fs_stat
#define x_fdg_fs_kind fdg_fs_kind
#define x_fdg_fs_mkdir fdg_fs_mkdir
#define x_fdg_fs_unlink fdg_fs_unlink
#define x_fdg_fs_rmdir fdg_fs_rmdir
#define x_fdg_fs_remove_tree fdg_fs_remove_tree
#define x_fdg_fs_rename fdg_fs_rename
#define x_fdg_fs_write fdg_fs_write
#define x_fdg_fs_is_link fdg_fs_is_link
#define x_fdg_fs_link_at fdg_fs_link_at
#define x_fdg_fs_read fdg_fs_read
#define x_fdg_fs_read_failed fdg_fs_read_failed
static tn_str * f_glsl_translated(tn_str * v0, tn_str * v1, uint8_t v2, tn_arr * v3);
static tn_str * f_glsl_scaled_bytes(tn_str * v0, int64_t v1);
static tn_str * f_gles_compute_text(tn_str * v0, uint8_t v1, int32_t v2, int32_t v3, uint8_t v4);
static inline uint64_t f_glsl_hash(tn_arr * v0);
static void f_pages_clear(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline S_virtual_pages_Allocation f_pages_reserve(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, uint8_t v8);
static inline uint8_t f_pages_complete(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, int64_t v9, uint8_t v10);
static inline uint8_t f_pages_mark(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8);
static inline int32_t f_pages_resolve(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline int32_t f_pages_resolve_up(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static inline int32_t f_pages_changes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int64_t v4, int32_t v5);
static inline int64_t f_pages_table(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, int32_t v7, int32_t v8, int64_t v9);
static inline int64_t f_page_mip_bytes(int32_t v0, int32_t v1);
static void f_page_mips_build(tn_arr * v0, int32_t v1, int32_t v2, uint8_t v3);
static tn_arr * f_prefetch_plan(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, uint8_t v9, void * v10, tn_arr * v11);
static tn_arr * f_feedback_decode(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, tn_arr * v7);
static inline int64_t f_feedback_page_at(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
static tn_arr * f_prefetch_wrapped(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f_residency_next(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f_residency_whole(tn_arr * v0, int32_t v1, int32_t v2);
static inline int32_t f_residency_finest(tn_arr * v0, int32_t v1, int32_t v2);
static tn_str * f_page_store_pack(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4);
static tn_str * f_page_store_load(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_page_store_check(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3);
static void f_compute_apply(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static void f_compute_frame(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, double v5, double v6, uint8_t v7);
static void f_compute_averages(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static void f_compute_add(tn_arr * v0, tn_arr * v1);
static inline int32_t f_gpu_sort_pairs(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int32_t v6, int64_t v7);
static inline S_gpu_sort_SortPlan f_gpu_sort_plan(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3);
static tn_str * f_gpu_calls(void * v0, void * v1);
static inline int64_t f_gpu_picture(void * v0, int32_t v1);
static inline int64_t f_gpu_read(void * v0, int64_t v1, tn_arr * v2);
static inline int32_t f_gpu_steps(void * v0, tn_arr * v1);
static inline int64_t f_gpu_draws(void * v0, int32_t v1);
static inline uint8_t f_gpu_reserve(tn_arr * v0, int64_t v1, int64_t v2);
static inline uint8_t f_gpu_retire(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3);
static void f_gpu_collect(tn_arr * v0, tn_arr * v1, int64_t v2);
static inline int32_t f_gpu_background(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline int32_t f_gpu_picture_work(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, int64_t v7);
static inline int64_t f_times_subscribe(tn_arr * v0);
static void f_times_unsubscribe(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3);
static void f_times_cancel(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3);
static inline int64_t f_times_ask(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3);
static void f_times_arrive(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5);
static inline int32_t f_times_take(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3);
static inline int64_t f_scope_begin(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f_scope_drop(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f_scope_arrive_gfx(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5);
static void f_scope_expire_gfx(tn_arr * v0, tn_arr * v1, int64_t v2);
static inline uint8_t f_scope_take_gfx(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3);
static inline int32_t f_scope_old(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline double f_pow(double v0, double v1);
static inline double f_ceil(double v0);
static void f__set_compute_policy(tn_arr * v0, S_compute_policy_Log * v1, int32_t v2, int32_t v3, int32_t v4, double v5, double v6);
static void f_apply_compute_policy(tn_arr * v0, S_compute_policy_Log * v1, int32_t v2);
static inline double f__blend_compute_policy(double v0, uint64_t v1, int64_t v2, double v3);
static void f__learn(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3);
static inline double f__positive_compute_policy(double v0);
static void f__decide(tn_arr * v0, S_compute_policy_Log * v1, int32_t v2, S_compute_policy_Load v3);
static void f_frame_compute_policy(tn_arr * v0, S_compute_policy_Log * v1, tn_arr * v2, tn_arr * v3, S_compute_policy_Load v4);
static void f_averages(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static void f_add_compute_policy(tn_arr * v0, tn_arr * v1);
static inline int32_t f_binding(int32_t v0, int32_t v1);
static inline uint8_t f__space_gles_compute(int32_t v0);
static inline int32_t f__find_gles_compute(tn_str * v0, tn_str * v1, int32_t v2);
static tn_str * f__compact(tn_str * v0);
static inline int32_t f__number_gles_compute(tn_str * v0);
static inline uint8_t f__starts_gles_compute(tn_str * v0, int32_t v1, tn_arr * v2);
static tn_str * f__layout_gles_compute(tn_str * v0, tn_str * v1, int32_t v2, uint8_t v3, int32_t v4, int32_t v5, uint8_t v6);
static tn_str * f_make_gles_compute(tn_str * v0, uint8_t v1, int32_t v2, int32_t v3, uint8_t v4);
static inline uint8_t f__name_glsl_text(int32_t v0);
static inline uint8_t f__blank_glsl_text(int32_t v0);
static inline int32_t f__skip_glsl_text(tn_str * v0, int32_t v1);
static inline int32_t f__back_glsl_text(tn_str * v0, int32_t v1);
static inline int32_t f__name_end(tn_str * v0, int32_t v1);
static inline uint8_t f__is_glsl_text(tn_str * v0, int32_t v1, tn_str * v2);
static tn_arr * f__places_glsl_text(tn_str * v0, tn_str * v1);
static inline int32_t f__byte_glsl_text(tn_str * v0, int32_t v1, int32_t v2);
static tn_str * f__blanks(int32_t v0);
static tn_str * f__plain_glsl_text(tn_str * v0);
static tn_str * f__renamed_glsl_text(tn_str * v0, tn_str * v1, tn_str * v2);
static inline int32_t f__slot_glsl_text(tn_str * v0, int32_t v1, int32_t v2, tn_str * v3);
static tn_str * f__qualifiers(tn_str * v0);
static inline S_glsl_text__Declared f__declared(tn_str * v0, int32_t v1);
static tn_str * f__one_by_one(tn_str * v0);
static inline int32_t f__layout_before(tn_str * v0, int32_t v1, tn_arr * v2);
static tn_str * f__bound_glsl_text(tn_str * v0, tn_arr * v1);
static tn_str * f__without_main(tn_str * v0, tn_str * v1);
static tn_str * f_translated(tn_str * v0, tn_str * v1, uint8_t v2, tn_arr * v3);
static inline int32_t f__location(tn_str * v0);
static tn_str * f_scaled_bytes(tn_str * v0, int64_t v1);
static inline uint64_t f_hash_of(tn_arr * v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline int64_t f__bytes_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f__floats_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_floats(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8);
static tn_str * f__text_gpu(void * v0, int32_t v1);
static inline int64_t f_bits_gpu(float v0);
static inline float f_number_gpu(int64_t v0);
static inline int64_t f_address(void * v0);
static void * f_nothing_gpu(void);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_bytes(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static void f_update_bytes(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static void f_update_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static void f_update_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline uint8_t f_update_shared(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline uint8_t f_copy_storage(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5);
static E_c6174886 f_buffer_info(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_fits_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static tn_arr * f_buffer_stats(S_gpu_Gpu * v0, int32_t v1);
static inline int64_t f_buffer_address(S_gpu_Gpu * v0, int32_t v1);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static S_gpu_ComputeDesc * f_compute_desc(tn_str * v0, tn_str * v1, tn_str * v2);
static inline int32_t f_create_compute(S_gpu_Gpu * v0, S_gpu_ComputeDesc * v1);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_compute_geometry(S_gpu_Gpu * v0, int32_t v1, int32_t v2, uint8_t v3);
static void f_compute_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static void f_compute_floats(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static inline uint8_t f_dispatch_indirect(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline uint8_t f_run_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, tn_arr * v3, int64_t v4, int64_t v5);
static inline uint8_t f_readable_gpu(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_use_buffers(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_now(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f_now_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static inline int64_t f_read_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_read_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_read_color(S_gpu_Gpu * v0, int32_t v1);
static inline int64_t f_read_depth(S_gpu_Gpu * v0, int32_t v1);
static inline int64_t f_read_pixel(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_read_depth_pixel(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_read_capture(S_gpu_Gpu * v0, int32_t v1);
static inline int64_t f_capture_frame(S_gpu_Gpu * v0);
static inline int64_t f_ready_gpu(S_gpu_Gpu * v0, int64_t v1);
static inline S_gpu_Reading f_reading(S_gpu_Gpu * v0, int64_t v1);
static tn_arr * f_take_gpu(S_gpu_Gpu * v0, int64_t v1);
static tn_arr * f_take_words(S_gpu_Gpu * v0, int64_t v1);
static tn_arr * f_take_floats(S_gpu_Gpu * v0, int64_t v1);
static inline uint8_t f_take_into(S_gpu_Gpu * v0, int64_t v1, tn_arr * v2);
static void f_drop(S_gpu_Gpu * v0, int64_t v1);
static void f_begin_frame(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_begin_offscreen(S_gpu_Gpu * v0);
static void f_end_frame(S_gpu_Gpu * v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0);
static inline int64_t f_done_frame(S_gpu_Gpu * v0);
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0);
static inline int64_t f_done_fence(S_gpu_Gpu * v0);
static inline uint8_t f_dispatched(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline float f_gpu_frame_ms(S_gpu_Gpu * v0);
static inline int32_t f_width_gpu(S_gpu_Gpu * v0);
static inline int32_t f_height_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static tn_str * f_name_gpu(S_gpu_Gpu * v0);
static tn_str * f_last_error(S_gpu_Gpu * v0);
static inline uint8_t f_wait_idle(S_gpu_Gpu * v0);
static inline uint8_t f_wait_submitted(S_gpu_Gpu * v0);
static inline uint8_t f_wait_resources(S_gpu_Gpu * v0);
static inline int64_t f_begin_retirement(S_gpu_Gpu * v0);
static inline int32_t f_retirement(S_gpu_Gpu * v0, int64_t v1);
static void f_end_retirement(S_gpu_Gpu * v0, int64_t v1, uint8_t v2);
static inline uint8_t f_time_frame(S_gpu_Gpu * v0, int64_t v1);
static inline uint8_t f_begin_scope(S_gpu_Gpu * v0, int64_t v1);
static void f_end_scope(S_gpu_Gpu * v0);
static tn_arr * f_take_times(S_gpu_Gpu * v0, uint8_t v1);
static void f_switch_to(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static inline uint8_t f_reserve_gpu_budget(tn_arr * v0, int64_t v1, int64_t v2);
static inline uint8_t f_retire(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3);
static void f_collect_gpu_budget(tn_arr * v0, tn_arr * v1, int64_t v2);
static inline int32_t f_background(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline int32_t f__background(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline int32_t f_picture_gpu_budget(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, int64_t v7);
static void f__buffers_gpu_check(S_gpu_Gpu * v0, tn_arr * v1);
static void f__compute(S_gpu_Gpu * v0, void * v1, tn_arr * v2);
static void f__reads_gpu_check(S_gpu_Gpu * v0, tn_arr * v1);
static void f__device(S_gpu_Gpu * v0, tn_arr * v1);
static void f__textures(S_gpu_Gpu * v0, tn_arr * v1);
static void f__pipelines(S_gpu_Gpu * v0, tn_arr * v1);
static void f__draws(S_gpu_Gpu * v0, tn_arr * v1);
static void f__rays_gpu_check(S_gpu_Gpu * v0, tn_arr * v1);
static void f__trace_gpu_check(S_gpu_Gpu * v0, tn_arr * v1);
static tn_str * f_calls(S_gpu_Gpu * v0, void * v1);
static void f__vertex_gpu_check(tn_arr * v0, float v1, float v2, float v3, float v4, float v5);
static inline int64_t f_draw_picture(S_gpu_Gpu * v0, int32_t v1);
static inline int64_t f_read_into(S_gpu_Gpu * v0, int64_t v1, tn_arr * v2);
static inline int64_t f_many_draws(S_gpu_Gpu * v0, int32_t v1);
static inline int32_t f_steps_gpu_check(S_gpu_Gpu * v0, tn_arr * v1);
static inline S_gpu_sort_SortPlan f_plan_gpu_sort(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3);
static inline int32_t f_sort_pairs(S_gpu_Gpu * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int32_t v6, int64_t v7);
static void f__level_gpu_sort(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4);
static inline int32_t f__client(tn_arr * v0, int64_t v1);
static inline int64_t f_subscribe(tn_arr * v0);
static void f_unsubscribe(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3);
static void f_cancel_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3);
static void f__forget_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, uint8_t v4);
static inline int64_t f_ask_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3);
static inline int32_t f__tagged(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f_arrive_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5);
static inline int32_t f_take_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3);
static inline int64_t f_scope(tn_arr * v0, tn_arr * v1, int64_t v2);
static inline int32_t f__part_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f__end_gpu_times(tn_arr * v0, tn_arr * v1, int32_t v2);
static void f_drop_scope(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f_scope_arrive_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5);
static void f_scope_expire_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2);
static inline uint8_t f_scope_take_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3);
static inline int32_t f_take_old(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int64_t f_chain_bytes(int32_t v0, int32_t v1);
static tn_arr * f__lights_page_mips(void);
static tn_arr * f__guesses(tn_arr * v0);
static inline int32_t f__rounded_page_mips(double v0);
static inline int32_t f__nearest_page_mips(tn_arr * v0, tn_arr * v1, double v2);
static void f_build_page_mips(tn_arr * v0, int32_t v1, int32_t v2, uint8_t v3);
static void f__light_row(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7);
static void f__even_row(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline int32_t f__half_way(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8);
static inline uint64_t f__mixed_page_store(uint64_t v0, tn_arr * v1);
static inline uint64_t f__mixed_number(uint64_t v0, int64_t v1);
static tn_str * f__hex_page_store(uint64_t v0);
static inline int32_t f__inner_page_store(tn_arr * v0);
static inline int32_t f__tiles_page_store(int32_t v0, int32_t v1);
static inline int32_t f__half_page_store(int32_t v0);
static inline int32_t f__mips(int32_t v0);
static inline int64_t f__count_page_store(tn_arr * v0, int64_t v1);
static inline int64_t f__page_bytes(tn_arr * v0);
static tn_str * f__folder(tn_str * v0, int32_t v1, int32_t v2);
static tn_str * f__file_page_store(tn_str * v0, int32_t v1, int32_t v2);
static tn_str * f__manifest(tn_arr * v0);
static tn_str * f__write_row_page_store(tn_str * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5);
static tn_enum * f__write_layer(tn_str * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static tn_str * f__wrong_shape(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_str * f__wrong_size(tn_arr * v0, tn_arr * v1);
static tn_enum * f__publish(tn_str * v0, tn_str * v1, tn_str * v2, tn_arr * v3, void * v4);
static tn_enum * f__write_page_store(tn_str * v0, tn_str * v1, tn_str * v2, tn_arr * v3, void * v4);
static tn_str * f__staging(tn_str * v0, tn_str * v1, int32_t v2);
static tn_str * f_pack_page_store(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4);
static inline uint64_t f__hash_of(uint64_t v0, void * v1, int32_t v2);
static E_3b611457 f__whole_page_store(S_json_tree_Tree * v0, tn_str * v1);
static inline uint8_t f__within_page_store(S_json_tree_Tree * v0, tn_str * v1, int32_t v2, int32_t v3, tn_arr * v4, int32_t v5);
static inline uint8_t f__mode_page_store(S_json_tree_Tree * v0, tn_str * v1, tn_arr * v2, int32_t v3);
static inline int32_t f__digit_page_store(int32_t v0);
static inline uint8_t f__is_hex(S_json_tree_Tree * v0, int32_t v1);
static inline uint8_t f__hash_in(S_json_tree_Tree * v0, tn_arr * v1);
static inline uint8_t f__sources_page_store(S_json_tree_Tree * v0, int32_t v1);
static inline uint8_t f__says_page_store(S_json_tree_Tree * v0, tn_str * v1, int64_t v2);
static tn_str * f__wrong_fields(S_json_tree_Tree * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__is_folder(tn_str * v0);
static tn_str * f__wrong_page(tn_str * v0, int64_t v1);
static tn_str * f__wrong_files(tn_str * v0, tn_arr * v1);
static tn_enum * f__manifest_in(tn_str * v0);
static tn_str * f_load_page_store(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_check_page_store(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3);
static inline int32_t f_next_texture_residency(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f_whole_texture_residency(tn_arr * v0, int32_t v1, int32_t v2);
static inline int32_t f_finest_texture_residency(tn_arr * v0, int32_t v1, int32_t v2);
static inline int64_t f_key_of(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f_level_of(int64_t v0);
static inline int32_t f_layer_of(int64_t v0);
static inline int32_t f_y_of(int64_t v0);
static inline int32_t f_x_of(int64_t v0);
static inline int32_t f_tiles_at(int32_t v0, int32_t v1);
static inline uint8_t f_valid_virtual_pages(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static void f_clear_virtual_pages(S_virtual_pages_Pages * v0);
static inline int32_t f__place_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1);
static inline int32_t f__hashed_virtual_pages(int64_t v0, int32_t v1);
static inline int32_t f_slot_of(S_virtual_pages_Pages * v0, int64_t v1);
static inline int32_t f_find_virtual_pages(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f__enter_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1, int32_t v2);
static void f__leave_virtual_pages(S_virtual_pages_Pages * v0, int32_t v1);
static void f__changed_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1);
static inline int64_t f__now_virtual_pages(S_virtual_pages_Pages * v0);
static inline int32_t f__take_virtual_pages(S_virtual_pages_Pages * v0);
static inline S_virtual_pages_Allocation f_reserve_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1, uint8_t v2);
static void f__drop_virtual_pages(S_virtual_pages_Pages * v0, int32_t v1);
static inline uint8_t f_complete_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1, int32_t v2, int64_t v3, uint8_t v4);
static inline uint8_t f_touch_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1);
static inline uint8_t f_pin(S_virtual_pages_Pages * v0, int64_t v1, uint8_t v2);
static inline uint8_t f_evict(S_virtual_pages_Pages * v0, int64_t v1);
static inline int32_t f_resolve_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1);
static inline int32_t f_resolve_in(tn_arr * v0, tn_arr * v1, int64_t v2);
static inline int32_t f_resolve_one(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline int32_t f_resolve_up(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static inline int32_t f_changes_since(S_virtual_pages_Pages * v0, int64_t v1, int32_t v2);
static inline int32_t f__cell_virtual_pages(int32_t v0, int32_t v1);
static inline int64_t f__write_row_virtual_pages(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
static inline uint8_t f__few_virtual_pages(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, int64_t v2, int32_t v3, int64_t v4);
static inline int64_t f_rebuild_virtual_pages(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, int64_t v2);
static inline uint8_t f__finite_virtual_prefetch(double v0);
static inline double f__inside_virtual_prefetch(double v0);
static inline double f__part_virtual_prefetch(double v0);
static inline double f_addressed(double v0, int32_t v1);
static inline uint8_t f__usable_virtual_prefetch(S_virtual_prefetch_Region v0, S_virtual_prefetch_Limits v1);
static inline int32_t f__first_virtual_prefetch(double v0, int32_t v1);
static inline int32_t f__last_virtual_prefetch(double v0, int32_t v1);
static tn_arr * f_plan_virtual_prefetch(tn_arr * v0, S_virtual_prefetch_Limits v1, void * v2, tn_arr * v3);
static inline uint8_t f__examine(int32_t v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, S_virtual_prefetch_Region v5, S_virtual_prefetch_Limits v6, void * v7, tn_map * v8, tn_arr * v9, tn_arr * v10);
static tn_arr * f__ordered_virtual_prefetch(tn_arr * v0, S_virtual_prefetch_Limits v1, tn_arr * v2);
static inline uint8_t f__before_virtual_prefetch(S_virtual_prefetch__Candidate * v0, S_virtual_prefetch__Candidate * v1);
static inline uint8_t f__real_virtual_prefetch(int32_t v0, S_virtual_prefetch_Limits v1);
static tn_arr * f_decode_virtual_prefetch(tn_arr * v0, S_virtual_prefetch_Limits v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline S_virtual_prefetch_Region f__region_virtual_prefetch(S_virtual_prefetch__Count * v0, S_virtual_prefetch_Limits v1);
static inline uint8_t f__more_virtual_prefetch(S_virtual_prefetch__Count * v0, S_virtual_prefetch__Count * v1);
static inline int64_t f_page_at_virtual_prefetch(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
static inline int32_t f__split_virtual_prefetch(double v0, double v1, int32_t v2, tn_arr * v3);
static inline uint8_t f_wrapped_virtual_prefetch(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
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
static inline uint8_t f_is_text_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static tn_enum * f_list_fs(tn_str * v0);
static tn_str * f_join_fs(tn_str * v0, tn_str * v1);
static tn_enum * f_info_fs(tn_str * v0);
static inline uint8_t f_exists(tn_str * v0);
static inline uint8_t f_is_dir(tn_str * v0);
static inline uint8_t f_is_link_fs(tn_str * v0);
static tn_enum * f_make_dir(tn_str * v0);
static tn_enum * f_remove(tn_str * v0);
static tn_enum * f_read_fs(tn_str * v0, int64_t v1, int64_t v2);
static tn_enum * f_write_fs(tn_str * v0, tn_str * v1);
static tn_enum * f_rename_fs(tn_str * v0, tn_str * v1);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static void f_update_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, tn_arr * v6, int32_t v7);
static inline uint8_t f_update_region(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_Region v2, tn_arr * v3);
static E_5baa3b28 f_texture_info(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_copy_to_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, uint8_t v7, int32_t v8);
static inline uint8_t f_copy_color(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_copy_color_depth(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static inline int32_t f_create_view(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
static void f_destroy_view(S_gpu_Gpu * v0, int32_t v1);
static S_gpu_draw_SamplerDesc * f_sampler_desc(int32_t v0, int32_t v1, int32_t v2);
static inline int32_t f_create_sampler(S_gpu_Gpu * v0, S_gpu_draw_SamplerDesc * v1);
static void f_destroy_sampler(S_gpu_Gpu * v0, int32_t v1);
static S_gpu_draw_ShaderDesc * f_shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5);
static inline int64_t f__shader_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_ShaderDesc * v2);
static inline int32_t f_create_shader(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1);
static inline int64_t f_shader_later(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1);
static inline int32_t f_poll(S_gpu_Gpu * v0, int64_t v1);
static void f_destroy_shader(S_gpu_Gpu * v0, int32_t v1);
static void f_set_prelude(S_gpu_Gpu * v0, tn_str * v1);
static S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3);
static inline int64_t f__pipeline(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_PipelineDesc * v2);
static inline int32_t f_create_pipeline(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1);
static inline int64_t f_pipeline_later(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1);
static void f_destroy_pipeline(S_gpu_Gpu * v0, int32_t v1);
static inline int32_t f_warm_gpu_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline S_gpu_draw_BuildStats f_build_stats(S_gpu_Gpu * v0);
static S_gpu_draw_PassDesc * f_pass_desc(int32_t v0, int32_t v1);
static void f_begin_pass(S_gpu_Gpu * v0, S_gpu_draw_PassDesc * v1);
static S_gpu_draw_Attachment * f_attachment(int32_t v0, int32_t v1, int32_t v2);
static void f__attach_gpu_draw(tn_arr * v0, S_gpu_draw_Attachment * v1);
static inline uint8_t f_begin_targets(S_gpu_Gpu * v0, tn_arr * v1, S_gpu_draw_Attachment * v2, float v3, uint8_t v4);
static void f_end_pass(S_gpu_Gpu * v0);
static void f_viewport(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static void f_scissor(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_set_pipeline_checked(S_gpu_Gpu * v0, int32_t v1);
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_indices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_set_view(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static void f_set_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static void f_draw_gpu_draw(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_draw_indexed(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static void f_draw_canonical(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_draw_checked(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, uint8_t v5);
static inline uint8_t f_draw_indirect(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, int32_t v4);
static inline uint8_t f_draw_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static inline uint8_t f_draw_mesh(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int32_t v5, int32_t v6, int32_t v7);
static inline int64_t f_mesh_draws(S_gpu_Gpu * v0);
static inline int64_t f_meshlet_draws(S_gpu_Gpu * v0);
static void f_push_group(S_gpu_Gpu * v0, tn_str * v1);
static void f_pop_group(S_gpu_Gpu * v0);
static inline int64_t f__words_gpu_rays(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f__icb(void * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5);
static tn_arr * f__geometries(tn_arr * v0, int32_t v1, int64_t v2);
static inline int32_t f_create_bottom(S_gpu_Gpu * v0, tn_arr * v1, int32_t v2, int64_t v3, tn_str * v4);
static inline uint8_t f_refit_bottom(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3);
static inline uint8_t f_compact_bottom(S_gpu_Gpu * v0, int32_t v1);
static inline int32_t f_create_top(S_gpu_Gpu * v0, int64_t v1, int32_t v2, int64_t v3, tn_str * v4);
static void f_put_instance(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static inline uint8_t f_build_top(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, uint8_t v4);
static void f_destroy_accel(S_gpu_Gpu * v0, int32_t v1);
static E_a2330f58 f_accel_info(S_gpu_Gpu * v0, int32_t v1);
static tn_arr * f_ray_stats(S_gpu_Gpu * v0);
static inline uint8_t f_bind_accel(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline int32_t f_create_table(S_gpu_Gpu * v0, int32_t v1, tn_str * v2);
static inline uint8_t f_write_table(S_gpu_Gpu * v0, int32_t v1, int32_t v2, tn_arr * v3);
static void f_destroy_table(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_bind_table(S_gpu_Gpu * v0, int32_t v1);
static inline int64_t f_prepare_icb(S_gpu_Gpu * v0, S_gpu_rays_Icb * v1);
static void f_finish_icb(S_gpu_Gpu * v0);
static inline uint8_t f_run_icb(S_gpu_Gpu * v0, int64_t v1);
static inline int64_t f_icb_bytes(S_gpu_Gpu * v0);
static inline int64_t f__named_gpu_trace(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline double f__ms_gpu_trace(int64_t v0);
static inline uint8_t f_enable_timeline(S_gpu_Gpu * v0, uint8_t v1);
static void f_set_label(S_gpu_Gpu * v0, tn_str * v1);
static tn_arr * f_take_timeline(S_gpu_Gpu * v0);
static tn_str * f_pass_name(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline uint8_t f_enable_counters(S_gpu_Gpu * v0, uint8_t v1);
static inline uint8_t f_sample_model(S_gpu_Gpu * v0, int32_t v1, uint8_t v2);
static tn_arr * f_take_counters(S_gpu_Gpu * v0);
static tn_arr * f_textures(S_gpu_Gpu * v0);
static tn_arr * f_native(S_gpu_Gpu * v0);
static tn_arr * f_native_image(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_native_barrier(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static tn_arr * f_bytes_c(void * v0, int32_t v1);
static inline int32_t f__texel_page_archive(int32_t v0, int32_t v1, int32_t v2);
static void f_cut_page_archive(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, int32_t v9);
static void f_halve_page_archive(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5);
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
static inline int64_t f_list_core(tn_str * v0);
static tn_str * f_text_core_n(void);
static tn_str * f_error(void);
static inline int32_t f_stat(tn_str * v0, tn_arr * v1);
static inline int32_t f_kind_core(tn_str * v0);
static inline int32_t f_mkdir(tn_str * v0);
static inline int32_t f_unlink(tn_str * v0);
static inline int32_t f_rmdir(tn_str * v0);
static inline int32_t f_remove_tree(tn_str * v0);
static inline int32_t f_rename_core(tn_str * v0, tn_str * v1);
static inline int32_t f_write_core(tn_str * v0, tn_str * v1, int64_t v2, int32_t v3);
static inline int32_t f_is_link_core(tn_str * v0);
static inline int32_t f_link_at(tn_str * v0);
static tn_str * f_read_core(int64_t v0, int64_t v1, tn_str * v2);
static inline int32_t f_read_failed(void);
static tn_str * f_why_core(tn_str * v0, tn_str * v1);
static inline S_fs_Info f_info_core(tn_arr * v0);
static void * f__of_gpu_list(void * v0);
static inline int64_t f__get_gpu_list(void * v0, int32_t v1);
static void f__set_gpu_list(void * v0, int32_t v1, int64_t v2);
static void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2);
static void f__fill_words(int64_t v0, tn_arr * v1, int64_t v2);
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2);
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_act_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_texture(void * v0, int32_t v1, int32_t v2);
static inline uint8_t f_floats(void * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f_words_gpu_list(void * v0, int32_t v1, tn_arr * v2);
static inline int64_t f__uniforms(void * v0, int32_t v1, int64_t v2);
static void f_copy_in(tn_arr * v0, void * v1, int64_t v2);
static void f__write_layer_parallel_for(void * v0, int64_t v1, int64_t v2, tn_arr * v3);
struct c_mesh_reduce_234 { int64_t * p_2; tn_str * *o_2; };
static void w_mesh_reduce_223(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_234 *c = c_;
int64_t * p_2 = c->p_2; tn_str * *o_2 = c->o_2;
int64_t v5;
for (int64_t i_2 = lo; i_2 < hi; i_2++) {
v5 = p_2[i_2];
tn_str * t_3 = tn_str_int(v5);
o_2[i_2] = t_3;
}
}
struct c_mesh_reduce_235 { uint32_t * p_4; tn_str * *o_4; };
static void w_mesh_reduce_224(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_235 *c = c_;
uint32_t * p_4 = c->p_4; tn_str * *o_4 = c->o_4;
int64_t v5;
for (int64_t i_4 = lo; i_4 < hi; i_4++) {
v5 = p_4[i_4];
tn_str * t_5 = tn_str_int(v5);
o_4[i_4] = t_5;
}
}
struct c_mesh_reduce_236 { tn_u8 * p_6; tn_str * *o_6; };
static void w_mesh_reduce_225(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_236 *c = c_;
tn_u8 * p_6 = c->p_6; tn_str * *o_6 = c->o_6;
int32_t v8;
for (int64_t i_6 = lo; i_6 < hi; i_6++) {
v8 = p_6[i_6];
tn_str * t_7 = tn_str_int(v8);
o_6[i_6] = t_7;
}
}
struct c_mesh_reduce_237 { int64_t * p_8; tn_str * *o_8; };
static void w_mesh_reduce_226(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_237 *c = c_;
int64_t * p_8 = c->p_8; tn_str * *o_8 = c->o_8;
int64_t v7;
for (int64_t i_8 = lo; i_8 < hi; i_8++) {
v7 = p_8[i_8];
tn_str * t_9 = tn_str_int(v7);
o_8[i_8] = t_9;
}
}
struct c_mesh_reduce_238 { S_gpu_trace_PassTime * * p_10; tn_str * *o_10; };
static void w_mesh_reduce_227(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_238 *c = c_;
S_gpu_trace_PassTime * * p_10 = c->p_10; tn_str * *o_10 = c->o_10;
S_gpu_trace_PassTime * v3;
for (int64_t i_10 = lo; i_10 < hi; i_10++) {
v3 = p_10[i_10];
tn_str * t_11 = v3->f0;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 32,0 } };
double t_13 = v3->f1;
_Alignas(8) char b_14[72];
tn_str * t_15 = tn_str_float_at(b_14, t_13);
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 32,0 } };
double t_17 = v3->f2;
_Alignas(8) char b_18[72];
tn_str * t_19 = tn_str_float_at(b_18, t_17);
tn_str * t_20 = tn_concat_n((tn_str *[]){ t_11, ((tn_str *)&s_12), t_15, ((tn_str *)&s_16), t_19 }, 5);
o_10[i_10] = t_20;
}
}
struct c_mesh_reduce_239 { int64_t * p_21; tn_str * *o_21; };
static void w_mesh_reduce_228(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_239 *c = c_;
int64_t * p_21 = c->p_21; tn_str * *o_21 = c->o_21;
int64_t v5;
for (int64_t i_21 = lo; i_21 < hi; i_21++) {
v5 = p_21[i_21];
tn_str * t_22 = tn_str_int(v5);
o_21[i_21] = t_22;
}
}
struct c_mesh_reduce_240 { int64_t * p_23; tn_str * *o_23; };
static void w_mesh_reduce_229(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_240 *c = c_;
int64_t * p_23 = c->p_23; tn_str * *o_23 = c->o_23;
int64_t v6;
for (int64_t i_23 = lo; i_23 < hi; i_23++) {
v6 = p_23[i_23];
tn_str * t_24 = tn_str_int(v6);
o_23[i_23] = t_24;
}
}
struct c_mesh_reduce_241 { int64_t a_25; double *o_25; };
static void w_mesh_reduce_230(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_241 *c = c_;
int64_t a_25 = c->a_25; double *o_25 = c->o_25;
int32_t v4;
for (int64_t i_25 = lo; i_25 < hi; i_25++) {
v4 = a_25 + i_25;
o_25[i_25] = (((double)v4) / (255.0));
}
}
struct c_mesh_reduce_242 { S_virtual_prefetch__Seen * p_26; int64_t *o_26; };
static void w_mesh_reduce_231(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_242 *c = c_;
S_virtual_prefetch__Seen * p_26 = c->p_26; int64_t *o_26 = c->o_26;
S_virtual_prefetch__Seen v8;
for (int64_t i_26 = lo; i_26 < hi; i_26++) {
v8 = p_26[i_26];
int32_t t_27 = v8.f0.f6;
int32_t t_28 = v8.f1;
o_26[i_26] = (((- ((int64_t)((int64_t)t_27))) * INT64_C(4096)) + ((int64_t)((int64_t)t_28)));
}
}
typedef struct { int64_t none; } c_mesh_reduce_243;
static inline uint8_t l_mesh_reduce_12(c_mesh_reduce_243 *c, S_virtual_prefetch__Candidate * v3, S_virtual_prefetch__Candidate * v4) {
uint8_t t_1 = f__before_virtual_prefetch(v3, v4);
uint8_t r = t_1;
return r;
}
TN_SORT_BY(s_mesh_reduce_12, S_virtual_prefetch__Candidate *, c_mesh_reduce_243, l_mesh_reduce_12)
typedef struct { int64_t none; } c_mesh_reduce_244;
static inline uint8_t l_mesh_reduce_13(c_mesh_reduce_244 *c, S_virtual_prefetch__Count * v12, S_virtual_prefetch__Count * v13) {
uint8_t t_1 = f__more_virtual_prefetch(v12, v13);
uint8_t r = t_1;
return r;
}
TN_SORT_BY(s_mesh_reduce_13, S_virtual_prefetch__Count *, c_mesh_reduce_244, l_mesh_reduce_13)
struct c_mesh_reduce_854 { int64_t a_221; int32_t *o_221; int32_t v6; int32_t v10; int32_t v5; int32_t v1; int32_t v8; };
static void w_mesh_reduce_789(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_854 *c = c_;
int64_t a_221 = c->a_221; int32_t *o_221 = c->o_221;
int32_t v6 = c->v6;
int32_t v10 = c->v10;
int32_t v5 = c->v5;
int32_t v1 = c->v1;
int32_t v8 = c->v8;
int32_t v11;
for (int64_t i_221 = lo; i_221 < hi; i_221++) {
v11 = a_221 + i_221;
int32_t t_222; if (__builtin_expect(__builtin_mul_overflow(v6, v10, &t_222), 0)) tn_panic(217, 11811160085, 0, 0);
int32_t t_223; if (__builtin_expect(__builtin_add_overflow(t_222, v11, &t_223), 0)) tn_panic(217, 11811160085, 0, 0);
int32_t t_224; if (__builtin_expect(__builtin_sub_overflow(t_223, v5, &t_224), 0)) tn_panic(217, 11811160085, 0, 0);
int32_t t_225 = f__texel_page_archive(t_224, v1, v8);
int32_t t_226; if (__builtin_expect(__builtin_mul_overflow(t_225, 4, &t_226), 0)) tn_panic(217, 11811160085, 0, 0);
o_221[i_221] = t_226;
}
}
static tn_str * f_glsl_translated(tn_str * v0, tn_str * v1, uint8_t v2, tn_arr * v3) {
tn_str * t_1 = f_translated(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_glsl_scaled_bytes(tn_str * v0, int64_t v1) {
tn_str * t_1 = f_scaled_bytes(v0, v1);
return t_1;
}
static tn_str * f_gles_compute_text(tn_str * v0, uint8_t v1, int32_t v2, int32_t v3, uint8_t v4) {
tn_str * t_1 = f_make_gles_compute(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint64_t f_glsl_hash(tn_arr * v0) {
uint64_t t_1 = f_hash_of(v0);
return t_1;
}
static void f_pages_clear(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_virtual_pages_Pages * t_1 = tn_alloc(sizeof(S_virtual_pages_Pages));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
tn_ks = ks; tn_ksd = 0;
f_clear_virtual_pages(t_1);
}
static inline S_virtual_pages_Allocation f_pages_reserve(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, uint8_t v8) {
S_virtual_pages_Pages * v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_virtual_pages_Pages * t_1 = tn_alloc(sizeof(S_virtual_pages_Pages));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
v9 = t_1;
uint8_t t_2 = f_valid_virtual_pages(v0, v4, v5, v6, v7);
if ((!t_2)) {
return ((S_virtual_pages_Allocation){ .f0 = (-1), .f1 = INT64_C(0), .f2 = 0, .f3 = 0 });
}
int64_t t_3 = f_key_of(v4, v5, v6, v7);
tn_ks = ks; tn_ksd = 0;
S_virtual_pages_Allocation t_4 = f_reserve_virtual_pages(v9, t_3, v8);
return t_4;
}
static inline uint8_t f_pages_complete(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, int64_t v9, uint8_t v10) {
S_virtual_pages_Pages * v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_virtual_pages_Pages * t_1 = tn_alloc(sizeof(S_virtual_pages_Pages));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
v11 = t_1;
uint8_t t_2 = f_valid_virtual_pages(v0, v4, v5, v6, v7);
uint8_t t_3 = t_2;
if (t_3) {
int64_t t_4 = f_key_of(v4, v5, v6, v7);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f_complete_virtual_pages(v11, t_4, v8, v9, v10);
t_3 = t_5;
}
return t_3;
}
static inline uint8_t f_pages_mark(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8) {
S_virtual_pages_Pages * v9;
int64_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_virtual_pages_Pages * t_1 = tn_alloc(sizeof(S_virtual_pages_Pages));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
v9 = t_1;
uint8_t t_2 = f_valid_virtual_pages(v0, v4, v5, v6, v7);
if ((!t_2)) {
return 0;
}
int64_t t_3 = f_key_of(v4, v5, v6, v7);
v10 = t_3;
if ((v8 == 0)) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_4 = f_touch_virtual_pages(v9, v10);
return t_4;
}
uint8_t t_5;
uint8_t t_6 = (v8 == 3);
switch (t_6) {
case INT64_C(1):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_7 = f_evict(v9, v10);
t_5 = t_7;
break;
}
default: {
tn_ks = ks; tn_ksd = 0;
uint8_t t_8 = f_pin(v9, v10, (v8 == 1));
t_5 = t_8;
break;
}
}
return t_5;
}
static inline int32_t f_pages_resolve(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
int32_t t_1 = f_resolve_one(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline int32_t f_pages_resolve_up(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
uint8_t t_1 = f_valid_virtual_pages(v0, v3, v4, v5, v6);
if ((!t_1)) {
return (-1);
}
int32_t t_2 = f_resolve_up(v0, v1, v2, v3, v4, v5, v6);
return t_2;
}
static inline int32_t f_pages_changes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int64_t v4, int32_t v5) {
S_virtual_pages_Pages * t_1 = tn_alloc(sizeof(S_virtual_pages_Pages));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
int32_t t_2 = f_changes_since(t_1, v4, v5);
return t_2;
}
static inline int64_t f_pages_table(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, int32_t v7, int32_t v8, int64_t v9) {
S_virtual_pages_Table * v10;
S_virtual_pages_Table * t_1 = tn_alloc(sizeof(S_virtual_pages_Table));
t_1->f0 = v4;
t_1->f1 = v5;
t_1->f2 = v6;
t_1->f3 = v7;
t_1->f4 = v8;
v10 = t_1;
S_virtual_pages_Pages * t_2 = tn_alloc(sizeof(S_virtual_pages_Pages));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = v3;
int64_t t_3 = f_rebuild_virtual_pages(v10, t_2, v9);
return t_3;
}
static inline int64_t f_page_mip_bytes(int32_t v0, int32_t v1) {
int64_t t_1 = f_chain_bytes(v0, v1);
return t_1;
}
static void f_page_mips_build(tn_arr * v0, int32_t v1, int32_t v2, uint8_t v3) {
f_build_page_mips(v0, v1, v2, v3);
}
static tn_arr * f_prefetch_plan(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, uint8_t v9, void * v10, tn_arr * v11) {
S_virtual_prefetch_Limits v12;
v12 = ((S_virtual_prefetch_Limits){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4, .f4 = v5, .f5 = v6, .f6 = v7, .f7 = v8, .f8 = v9 });
tn_arr * t_1 = f_plan_virtual_prefetch(v0, v12, v10, v11);
return t_1;
}
static tn_arr * f_feedback_decode(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, tn_arr * v7) {
S_virtual_prefetch_Limits v8;
v8 = ((S_virtual_prefetch_Limits){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4, .f4 = 0, .f5 = 0, .f6 = 0, .f7 = 0, .f8 = 0 });
tn_arr * t_1 = f_decode_virtual_prefetch(v0, v8, v5, v6, v7);
return t_1;
}
static inline int64_t f_feedback_page_at(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
int64_t t_1 = f_page_at_virtual_prefetch(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static tn_arr * f_prefetch_wrapped(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3) {
tn_arr * v4;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_virtual_prefetch_Region), 33319551115);
v4 = t_1;
uint8_t t_2 = f_wrapped_virtual_prefetch(v0, v1, v2, v3, v4);
if (t_2) {
return v4;
}
tn_arr * t_3 = tn_arr_new(1, sizeof(S_virtual_prefetch_Region), 33319551117);
((S_virtual_prefetch_Region *)t_3->p)[0] = ((S_virtual_prefetch_Region){ .f0 = (0.0), .f1 = (0.0), .f2 = (0.0), .f3 = (0.0), .f4 = (-1), .f5 = 0, .f6 = 0 });
return t_3;
}
static inline int32_t f_residency_next(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t t_1 = f_next_texture_residency(v0, v1, v2);
return t_1;
}
static inline uint8_t f_residency_whole(tn_arr * v0, int32_t v1, int32_t v2) {
uint8_t t_1 = f_whole_texture_residency(v0, v1, v2);
return t_1;
}
static inline int32_t f_residency_finest(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t t_1 = f_finest_texture_residency(v0, v1, v2);
return t_1;
}
static tn_str * f_page_store_pack(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4) {
tn_str * t_1 = f_pack_page_store(v0, v1, v2, v3, v4);
return t_1;
}
static tn_str * f_page_store_load(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * t_1 = f_load_page_store(v0, v1, v2);
return t_1;
}
static tn_str * f_page_store_check(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3) {
tn_str * t_1 = f_check_page_store(v0, v1, v2, v3);
return t_1;
}
static void f_compute_apply(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_compute_policy_Log * t_1 = tn_alloc(sizeof(S_compute_policy_Log));
t_1->f0 = v1;
t_1->f1 = v2;
tn_ks = ks; tn_ksd = 0;
f_apply_compute_policy(v0, t_1, v3);
}
static void f_compute_frame(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, double v5, double v6, uint8_t v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_compute_policy_Log * t_1 = tn_alloc(sizeof(S_compute_policy_Log));
t_1->f0 = v1;
t_1->f1 = v2;
tn_ks = ks; tn_ksd = 0;
f_frame_compute_policy(v0, t_1, v3, v4, ((S_compute_policy_Load){ .f0 = v5, .f1 = v6, .f2 = v7 }));
}
static void f_compute_averages(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
f_averages(v0, v1, v2, v3);
}
static void f_compute_add(tn_arr * v0, tn_arr * v1) {
f_add_compute_policy(v0, v1);
}
static inline int32_t f_gpu_sort_pairs(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int32_t v6, int64_t v7) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_sort_pairs(t_1, v1, v2, v3, v4, v5, v6, v7);
return t_2;
}
static inline S_gpu_sort_SortPlan f_gpu_sort_plan(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3) {
S_gpu_sort_SortPlan t_1 = f_plan_gpu_sort(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_gpu_calls(void * v0, void * v1) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
tn_str * t_2 = f_calls(t_1, v1);
return t_2;
}
static inline int64_t f_gpu_picture(void * v0, int32_t v1) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int64_t t_2 = f_draw_picture(t_1, v1);
return t_2;
}
static inline int64_t f_gpu_read(void * v0, int64_t v1, tn_arr * v2) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int64_t t_2 = f_read_into(t_1, v1, v2);
return t_2;
}
static inline int32_t f_gpu_steps(void * v0, tn_arr * v1) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_steps_gpu_check(t_1, v1);
return t_2;
}
static inline int64_t f_gpu_draws(void * v0, int32_t v1) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int64_t t_2 = f_many_draws(t_1, v1);
return t_2;
}
static inline uint8_t f_gpu_reserve(tn_arr * v0, int64_t v1, int64_t v2) {
uint8_t t_1 = f_reserve_gpu_budget(v0, v1, v2);
return t_1;
}
static inline uint8_t f_gpu_retire(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3) {
uint8_t t_1 = f_retire(v0, v1, v2, v3);
return t_1;
}
static void f_gpu_collect(tn_arr * v0, tn_arr * v1, int64_t v2) {
f_collect_gpu_budget(v0, v1, v2);
}
static inline int32_t f_gpu_background(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5) {
int32_t t_1 = f_background(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline int32_t f_gpu_picture_work(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, int64_t v7) {
int32_t t_1 = f_picture_gpu_budget(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static inline int64_t f_times_subscribe(tn_arr * v0) {
int64_t t_1 = f_subscribe(v0);
return t_1;
}
static void f_times_unsubscribe(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_unsubscribe(v0, v1, v2, v3);
}
static void f_times_cancel(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_cancel_gpu_times(v0, v1, v2, v3);
}
static inline int64_t f_times_ask(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int64_t t_1 = f_ask_gpu_times(v0, v1, v2, v3);
return t_1;
}
static void f_times_arrive(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_arrive_gpu_times(v0, v1, v2, v3, v4, v5);
}
static inline int32_t f_times_take(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_take_gpu_times(v0, v1, v2, v3);
return t_1;
}
static inline int64_t f_scope_begin(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int64_t t_1 = f_scope(v0, v1, v2);
return t_1;
}
static void f_scope_drop(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_drop_scope(v0, v1, v2);
}
static void f_scope_arrive_gfx(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_scope_arrive_gpu_times(v0, v1, v2, v3, v4, v5);
}
static void f_scope_expire_gfx(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_scope_expire_gpu_times(v0, v1, v2);
}
static inline uint8_t f_scope_take_gfx(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_scope_take_gpu_times(v0, v1, v2, v3);
return t_1;
}
static inline int32_t f_scope_old(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_take_old(v0, v1, v2);
return t_1;
}
static inline double f_pow(double v0, double v1) { return x_pow(v0, v1); }
static inline double f_ceil(double v0) { return x_ceil(v0); }
static void f__set_compute_policy(tn_arr * v0, S_compute_policy_Log * v1, int32_t v2, int32_t v3, int32_t v4, double v5, double v6) {
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427666, t_1, v0->len);
int32_t t_2 = ((S_compute_policy_ComputeTwin *)v0->p)[t_1].f8;
v7 = t_2;
if ((v7 == v3)) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427668, t_3, v0->len);
if (__builtin_expect((uint8_t)v3 != v3, 0)) tn_panic(17, 46959427668, v3, 1);
((S_compute_policy_ComputeTwin *)v0->p)[t_3].f8 = v3;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427669, t_4, v0->len);
tn_arr * t_5 = v1->f1;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 46959427669, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
((S_compute_policy_ComputeTwin *)v0->p)[t_4].f3 = t_7;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427670, t_8, v0->len);
((S_compute_policy_ComputeTwin *)v0->p)[t_8].f6 = 0;
tn_arr * t_9 = v1->f0;
tn_arr * t_10 = v1->f1;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 46959427671, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
tn_arr * t_13 = v1->f0;
int32_t t_14 = t_13->len;
int64_t t_15 = ((int64_t)t_14);
if (__builtin_expect(t_15 == 0, 0)) tn_panic(2, 46959427671, 0, 0);
int64_t t_16 = (int64_t)((int32_t)(t_12 % t_15));
tn_arr * t_17 = v1->f1;
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 46959427671, t_18, t_17->len);
int64_t t_19 = ((int64_t *)t_17->p)[t_18];
if (__builtin_expect((uint16_t)v2 != v2, 0)) tn_panic(17, 46959427671, v2, 3);
if (__builtin_expect((uint8_t)v3 != v3, 0)) tn_panic(17, 46959427671, v3, 1);
if (__builtin_expect((uint8_t)v4 != v4, 0)) tn_panic(17, 46959427671, v4, 1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_9->len, 0)) tn_panic(1, 46959427671, t_16, t_9->len);
((S_compute_policy_ComputeSwitch *)t_9->p)[t_16] = ((S_compute_policy_ComputeSwitch){ .f0 = t_19, .f1 = ((float)v5), .f2 = ((float)v6), .f3 = v2, .f4 = v7, .f5 = v3, .f6 = v4 });
tn_arr * t_20 = v1->f1;
int64_t t_21 = (int64_t)1;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 46959427672, t_21, t_20->len);
int64_t t_22 = ((int64_t *)t_20->p)[t_21];
((int64_t *)t_20->p)[t_21] = (t_22 + INT64_C(1));
}
static void f_apply_compute_policy(tn_arr * v0, S_compute_policy_Log * v1, int32_t v2) {
S_compute_policy_ComputeTwin v3;
double v4;
double v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427677, t_1, v0->len);
S_compute_policy_ComputeTwin t_2 = ((S_compute_policy_ComputeTwin *)v0->p)[t_1];
v3 = t_2;
double t_3 = v3.f0;
int64_t t_4 = v3.f5;
v4 = (t_3 * ((double)t_4));
double t_5 = v3.f1;
double t_6 = v3.f2;
double t_7 = tn_max_f64(t_5, t_6);
int64_t t_8 = v3.f5;
v5 = (t_7 * ((double)t_8));
int32_t t_9 = v3.f7;
if ((t_9 == 1)) {
tn_ks = ks; tn_ksd = 0;
f__set_compute_policy(v0, v1, v2, 0, 0, v4, v5);
} else {
int32_t t_10 = v3.f7;
if ((t_10 == 2)) {
int32_t t_11;
uint8_t t_12 = v3.f10;
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
t_11 = 1;
break;
}
default: {
t_11 = 0;
break;
}
}
int32_t t_14;
uint8_t t_15 = v3.f10;
uint8_t t_16 = t_15;
switch (t_16) {
case INT64_C(1):
{
t_14 = 0;
break;
}
default: {
t_14 = 1;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__set_compute_policy(v0, v1, v2, t_11, t_14, v4, v5);
} else {
uint8_t t_17 = v3.f10;
if ((!t_17)) {
tn_ks = ks; tn_ksd = 0;
f__set_compute_policy(v0, v1, v2, 0, 1, v4, v5);
}
}
}
}
static inline double f__blend_compute_policy(double v0, uint64_t v1, int64_t v2, double v3) {
double v4;
v4 = (((((double)v1) * (1e-6)) / ((double)v2)) / v3);
if ((!((uint8_t)tn_lt_f64((0.0), v4)))) {
return v0;
}
double t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64((0.0), v0));
switch (t_2) {
case INT64_C(1):
{
t_1 = ((v0 * (0.8)) + (v4 * (0.2)));
break;
}
default: {
t_1 = v4;
break;
}
}
return t_1;
}
static void f__learn(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3) {
S_compute_policy_ComputeTwin v4;
S_compute_policy_ComputeStats v5;
double v6;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 46959427697, t_1, v2->len);
int64_t t_2 = ((S_compute_policy_ComputeStats *)v2->p)[t_1].f5;
uint8_t t_3 = (t_2 == INT64_C(0));
if (t_3) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 46959427697, t_4, v2->len);
int64_t t_5 = ((S_compute_policy_ComputeStats *)v2->p)[t_4].f6;
t_3 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 46959427697, t_7, v3->len);
int64_t t_8 = ((S_compute_policy_ComputeStats *)v3->p)[t_7].f7;
t_6 = (t_8 == INT64_C(0));
}
if (t_6) {
return;
}
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427698, t_9, v0->len);
S_compute_policy_ComputeTwin t_10 = ((S_compute_policy_ComputeTwin *)v0->p)[t_9];
v4 = t_10;
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 46959427699, t_11, v2->len);
S_compute_policy_ComputeStats t_12 = ((S_compute_policy_ComputeStats *)v2->p)[t_11];
v5 = t_12;
int64_t t_13 = v4.f5;
int64_t t_14 = INT64_C(1);
int64_t t_15 = t_13 > t_14 ? t_13 : t_14;
v6 = ((double)t_15);
int64_t t_16 = v5.f5;
if ((t_16 != INT64_C(0))) {
int64_t t_17 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427701, t_17, v0->len);
double t_18 = v4.f0;
uint64_t t_19 = v5.f0;
int64_t t_20 = v5.f5;
double t_21 = f__blend_compute_policy(t_18, t_19, t_20, v6);
((S_compute_policy_ComputeTwin *)v0->p)[t_17].f0 = t_21;
}
int64_t t_22 = v5.f6;
if ((t_22 != INT64_C(0))) {
int64_t t_23 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427702, t_23, v0->len);
double t_24 = v4.f2;
uint64_t t_25 = v5.f1;
int64_t t_26 = v5.f6;
double t_27 = f__blend_compute_policy(t_24, t_25, t_26, v6);
((S_compute_policy_ComputeTwin *)v0->p)[t_23].f2 = t_27;
}
int64_t t_28 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v3->len, 0)) tn_panic(1, 46959427703, t_28, v3->len);
int64_t t_29 = ((S_compute_policy_ComputeStats *)v3->p)[t_28].f7;
if ((t_29 != INT64_C(0))) {
int64_t t_30 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427703, t_30, v0->len);
double t_31 = v4.f1;
int64_t t_32 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v3->len, 0)) tn_panic(1, 46959427703, t_32, v3->len);
uint64_t t_33 = ((S_compute_policy_ComputeStats *)v3->p)[t_32].f2;
int64_t t_34 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 46959427703, t_34, v3->len);
int64_t t_35 = ((S_compute_policy_ComputeStats *)v3->p)[t_34].f7;
double t_36 = f__blend_compute_policy(t_31, t_33, t_35, v6);
((S_compute_policy_ComputeTwin *)v0->p)[t_30].f1 = t_36;
}
}
static inline double f__positive_compute_policy(double v0) {
double t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64((0.0), v0));
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
t_1 = (0.0);
break;
}
}
return t_1;
}
static void f__decide(tn_arr * v0, S_compute_policy_Log * v1, int32_t v2, S_compute_policy_Load v3) {
int32_t v4;
S_compute_policy_ComputeTwin v5;
double v6;
double v7;
double v8;
double v9;
double v10;
double v11;
double v12;
double v13;
int32_t v14;
int32_t v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427709, t_1, v0->len);
int32_t t_2 = ((S_compute_policy_ComputeTwin *)v0->p)[t_1].f7;
uint8_t t_3 = (t_2 != 0);
if (!t_3) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427709, t_4, v0->len);
uint8_t t_5 = ((S_compute_policy_ComputeTwin *)v0->p)[t_4].f10;
t_3 = (!t_5);
}
if (t_3) {
return;
}
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427710, t_6, v0->len);
int32_t t_7 = ((S_compute_policy_ComputeTwin *)v0->p)[t_6].f8;
v4 = t_7;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427711, t_8, v0->len);
uint8_t t_9 = ((S_compute_policy_ComputeTwin *)v0->p)[t_8].f12;
if (t_9) {
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427712, t_10, v0->len);
((S_compute_policy_ComputeTwin *)v0->p)[t_10].f12 = 0;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427713, t_11, v0->len);
int32_t t_12 = ((S_compute_policy_ComputeTwin *)v0->p)[t_11].f9;
tn_ks = ks; tn_ksd = 0;
f__set_compute_policy(v0, v1, v2, t_12, 6, (0.0), (0.0));
return;
}
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427716, t_13, v0->len);
S_compute_policy_ComputeTwin t_14 = ((S_compute_policy_ComputeTwin *)v0->p)[t_13];
v5 = t_14;
double t_15 = v5.f0;
uint8_t t_16 = (t_15 == (0.0));
if (!t_16) {
double t_17 = v5.f1;
uint8_t t_18 = (t_17 == (0.0));
if (t_18) {
double t_19 = v5.f2;
t_18 = (t_19 == (0.0));
}
t_16 = t_18;
}
if (t_16) {
uint8_t t_20 = v5.f11;
uint8_t t_21 = t_20;
if (t_21) {
tn_arr * t_22 = v1->f1;
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 46959427718, t_23, t_22->len);
int64_t t_24 = ((int64_t *)t_22->p)[t_23];
int64_t t_25 = v5.f4;
t_21 = ((t_24 - t_25) >= INT64_C(600));
}
uint8_t t_26 = t_21;
if (t_26) {
tn_arr * t_27 = v1->f1;
int64_t t_28 = (int64_t)0;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 46959427718, t_28, t_27->len);
int64_t t_29 = ((int64_t *)t_27->p)[t_28];
int64_t t_30 = v5.f3;
t_26 = ((t_29 - t_30) >= INT64_C(60));
}
if (t_26) {
int64_t t_31 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427719, t_31, v0->len);
tn_arr * t_32 = v1->f1;
int64_t t_33 = (int64_t)0;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 46959427719, t_33, t_32->len);
int64_t t_34 = ((int64_t *)t_32->p)[t_33];
((S_compute_policy_ComputeTwin *)v0->p)[t_31].f4 = t_34;
int64_t t_35 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427720, t_35, v0->len);
((S_compute_policy_ComputeTwin *)v0->p)[t_35].f12 = 1;
int64_t t_36 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427721, t_36, v0->len);
((S_compute_policy_ComputeTwin *)v0->p)[t_36].f9 = v4;
int32_t t_37;
uint8_t t_38 = (v4 == 0);
switch (t_38) {
case INT64_C(1):
{
t_37 = 1;
break;
}
default: {
t_37 = 0;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__set_compute_policy(v0, v1, v2, t_37, 5, (0.0), (0.0));
}
return;
}
int64_t t_39 = v5.f5;
int64_t t_40 = INT64_C(1);
int64_t t_41 = t_39 > t_40 ? t_39 : t_40;
v6 = ((double)t_41);
double t_42 = v5.f0;
v7 = (t_42 * v6);
double t_43;
double t_44 = v5.f1;
uint8_t t_45 = ((uint8_t)tn_lt_f64((0.0), t_44));
switch (t_45) {
case INT64_C(1):
{
double t_46 = v5.f1;
t_43 = t_46;
break;
}
default: {
double t_47 = v5.f2;
t_43 = t_47;
break;
}
}
double t_48;
uint8_t t_49 = v3.f2;
uint8_t t_50 = t_49;
switch (t_50) {
case INT64_C(1):
{
t_48 = (1.5);
break;
}
default: {
t_48 = (1.0);
break;
}
}
v8 = ((t_43 * v6) * t_48);
double t_51 = v5.f2;
v9 = (t_51 * v6);
double t_52 = v3.f0;
double t_53;
uint8_t t_54 = (v4 == 0);
switch (t_54) {
case INT64_C(1):
{
t_53 = v7;
break;
}
default: {
t_53 = v9;
break;
}
}
double t_55 = f__positive_compute_policy((t_52 - t_53));
v10 = t_55;
double t_56 = v3.f1;
double t_57;
uint8_t t_58 = (v4 == 1);
switch (t_58) {
case INT64_C(1):
{
t_57 = v8;
break;
}
default: {
t_57 = (0.0);
break;
}
}
double t_59 = f__positive_compute_policy((t_56 - t_57));
v11 = t_59;
double t_60 = tn_max_f64((v10 + v7), v11);
v12 = t_60;
double t_61 = tn_max_f64((v10 + v9), (v11 + v8));
v13 = t_61;
int32_t t_62;
uint8_t t_63 = ((uint8_t)tn_lt_f64(v13, v12));
switch (t_63) {
case INT64_C(1):
{
t_62 = 1;
break;
}
default: {
t_62 = 0;
break;
}
}
v14 = t_62;
uint8_t t_64 = (v14 == v4);
if (!t_64) {
double t_65 = (v12 - v13);
double t_66 = fabs(t_65);
double t_67 = tn_max_f64((0.25), ((0.05) * (v7 + v8)));
t_64 = ((uint8_t)tn_lt_f64(t_66, t_67));
}
if (t_64) {
int64_t t_68 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427737, t_68, v0->len);
((S_compute_policy_ComputeTwin *)v0->p)[t_68].f6 = 0;
return;
}
int64_t t_69 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v0->len, 0)) tn_panic(1, 46959427740, t_69, v0->len);
int32_t t_70 = ((S_compute_policy_ComputeTwin *)v0->p)[t_69].f6;
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(t_70, 1, &t_71), 0)) tn_panic(217, 46959427740, 0, 0);
((S_compute_policy_ComputeTwin *)v0->p)[t_69].f6 = t_71;
int32_t t_72 = v5.f6;
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(t_72, 1, &t_73), 0)) tn_panic(217, 46959427741, 0, 0);
uint8_t t_74 = (t_73 < 8);
if (!t_74) {
tn_arr * t_75 = v1->f1;
int64_t t_76 = (int64_t)0;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_75->len, 0)) tn_panic(1, 46959427741, t_76, t_75->len);
int64_t t_77 = ((int64_t *)t_75->p)[t_76];
int64_t t_78 = v5.f3;
t_74 = ((t_77 - t_78) < INT64_C(60));
}
if (t_74) {
return;
}
v15 = 4;
uint8_t t_79 = v3.f2;
uint8_t t_80 = t_79;
if (t_80) {
t_80 = (v14 == 0);
}
if (t_80) {
v15 = 7;
} else {
uint8_t t_81 = ((uint8_t)tn_lt_f64(v10, v11));
if (t_81) {
t_81 = (v14 == 0);
}
if (t_81) {
v15 = 2;
} else {
uint8_t t_82 = ((uint8_t)tn_lt_f64(v11, v10));
if (t_82) {
t_82 = (v14 == 1);
}
if (t_82) {
v15 = 3;
}
}
}
double t_83 = tn_max_f64(v8, v9);
tn_ks = ks; tn_ksd = 0;
f__set_compute_policy(v0, v1, v2, v14, v15, v7, t_83);
}
static void f_frame_compute_policy(tn_arr * v0, S_compute_policy_Log * v1, tn_arr * v2, tn_arr * v3, S_compute_policy_Load v4) {
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 46959427751, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
{
for (v5 = 0; v5 < t_5; v5++) { 
f__learn(v0, v5, v2, v3);
tn_ks = ks; tn_ksd = 0;
f__decide(v0, v1, v5, v4);
}

}

}
static void f_averages(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
S_compute_policy_ComputeStats v5;
double v6;
double v7;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 46959427760, t_1, v3->len);
((float *)v3->p)[t_1] = (0.0f);
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 46959427761, t_2, v3->len);
((float *)v3->p)[t_2] = (0.0f);
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v0->len; void *d_5 = v0->p;
int64_t l_6 = v1->len; void *d_6 = v1->p;
int64_t l_7 = v3->len; void *d_7 = v3->p;
int64_t l_8 = v2->len; void *d_8 = v2->p;
int64_t t_9 = INT64_C(0) * 2;
int64_t t_10 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6) && tn_fits_int(t_9, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1) && tn_fits(t_9, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1, l_8) && tn_fits_int(t_10, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1) && tn_fits(t_10, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1, l_8), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_4; v4++) { 
S_compute_policy_ComputeStats t_11 = ((S_compute_policy_ComputeStats *)d_5)[(int64_t)v4];
v5 = t_11;
int64_t t_12 = v5.f5;
uint8_t t_13 = (t_12 != INT64_C(0));
if (!t_13) {
int64_t t_14 = v5.f6;
t_13 = (t_14 != INT64_C(0));
}
if (t_13) {
int64_t t_15 = (int64_t)v4;
((tn_u8 *)d_6)[t_15] = 1;
}
uint64_t t_16 = v5.f0;
v6 = (((double)t_16) / (1000000.0));
uint64_t t_17;
uint64_t t_18 = v5.f2;
uint8_t t_19 = (t_18 != UINT64_C(0));
switch (t_19) {
case INT64_C(1):
{
uint64_t t_20 = v5.f2;
t_17 = t_20;
break;
}
default: {
uint64_t t_21 = v5.f1;
t_17 = t_21;
break;
}
}
v7 = (((double)t_17) / (1000000.0));
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427767, t_22, l_7);
float t_23 = ((float *)d_7)[t_22];
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427767, t_22, l_7);
((float *)d_7)[t_22] = (t_23 + ((float)v6));
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427768, t_24, l_7);
float t_25 = ((float *)d_7)[t_24];
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427768, t_24, l_7);
((float *)d_7)[t_24] = (t_25 + ((float)v7));
uint8_t t_26 = ((tn_u8 *)d_6)[(int64_t)v4];
if (t_26) {
int64_t t_27 = ((int64_t)2 * (int64_t)v4);
double t_28 = ((double *)d_8)[t_27];
double t_29 = ((double *)d_8)[((int64_t)2 * (int64_t)v4)];
((double *)d_8)[t_27] = (t_28 + ((v6 - t_29) * (0.1)));
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_30), 0)) tn_panic(217, 46959427771, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 1, &t_31), 0)) tn_panic(217, 46959427771, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_8, 0)) tn_panic(1, 46959427771, t_32, l_8);
double t_33 = ((double *)d_8)[t_32];
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_34), 0)) tn_panic(217, 46959427771, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 1, &t_35), 0)) tn_panic(217, 46959427771, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_8, 0)) tn_panic(1, 46959427771, t_36, l_8);
double t_37 = ((double *)d_8)[t_36];
((double *)d_8)[t_32] = (t_33 + ((v7 - t_37) * (0.1)));
}
}
} else {
for (v4 = 0; v4 < t_4; v4++) { 
int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_5, 0)) tn_panic(1, 46959427763, t_38, l_5);
S_compute_policy_ComputeStats t_39 = ((S_compute_policy_ComputeStats *)d_5)[t_38];
v5 = t_39;
int64_t t_40 = v5.f5;
uint8_t t_41 = (t_40 != INT64_C(0));
if (!t_41) {
int64_t t_42 = v5.f6;
t_41 = (t_42 != INT64_C(0));
}
if (t_41) {
int64_t t_43 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_6, 0)) tn_panic(1, 46959427764, t_43, l_6);
((tn_u8 *)d_6)[t_43] = 1;
}
uint64_t t_44 = v5.f0;
v6 = (((double)t_44) / (1000000.0));
uint64_t t_45;
uint64_t t_46 = v5.f2;
uint8_t t_47 = (t_46 != UINT64_C(0));
switch (t_47) {
case INT64_C(1):
{
uint64_t t_48 = v5.f2;
t_45 = t_48;
break;
}
default: {
uint64_t t_49 = v5.f1;
t_45 = t_49;
break;
}
}
v7 = (((double)t_45) / (1000000.0));
int64_t t_50 = (int64_t)0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427767, t_50, l_7);
float t_51 = ((float *)d_7)[t_50];
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427767, t_50, l_7);
((float *)d_7)[t_50] = (t_51 + ((float)v6));
int64_t t_52 = (int64_t)1;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427768, t_52, l_7);
float t_53 = ((float *)d_7)[t_52];
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_7, 0)) tn_panic(1, 46959427768, t_52, l_7);
((float *)d_7)[t_52] = (t_53 + ((float)v7));
int64_t t_54 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_6, 0)) tn_panic(1, 46959427769, t_54, l_6);
uint8_t t_55 = ((tn_u8 *)d_6)[t_54];
if (t_55) {
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_56), 0)) tn_panic(217, 46959427770, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_8, 0)) tn_panic(1, 46959427770, t_57, l_8);
double t_58 = ((double *)d_8)[t_57];
int32_t t_59; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_59), 0)) tn_panic(217, 46959427770, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_8, 0)) tn_panic(1, 46959427770, t_60, l_8);
double t_61 = ((double *)d_8)[t_60];
((double *)d_8)[t_57] = (t_58 + ((v6 - t_61) * (0.1)));
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_62), 0)) tn_panic(217, 46959427771, 0, 0);
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(t_62, 1, &t_63), 0)) tn_panic(217, 46959427771, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_8, 0)) tn_panic(1, 46959427771, t_64, l_8);
double t_65 = ((double *)d_8)[t_64];
int32_t t_66; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_66), 0)) tn_panic(217, 46959427771, 0, 0);
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_66, 1, &t_67), 0)) tn_panic(217, 46959427771, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_8, 0)) tn_panic(1, 46959427771, t_68, l_8);
double t_69 = ((double *)d_8)[t_68];
((double *)d_8)[t_64] = (t_65 + ((v7 - t_69) * (0.1)));
}
}

}

}
static void f_add_compute_policy(tn_arr * v0, tn_arr * v1) {
int32_t v2;
S_compute_policy_ComputeStats v3;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = v1->p;
int64_t l_4 = v0->len; void *d_4 = v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
S_compute_policy_ComputeStats t_5 = ((S_compute_policy_ComputeStats *)d_3)[(int64_t)v2];
v3 = t_5;
int64_t t_6 = (int64_t)v2;
uint64_t t_7 = ((S_compute_policy_ComputeStats *)d_4)[t_6].f0;
uint64_t t_8 = v3.f0;
((S_compute_policy_ComputeStats *)d_4)[t_6].f0 = (t_7 + t_8);
int64_t t_9 = (int64_t)v2;
uint64_t t_10 = ((S_compute_policy_ComputeStats *)d_4)[t_9].f1;
uint64_t t_11 = v3.f1;
((S_compute_policy_ComputeStats *)d_4)[t_9].f1 = (t_10 + t_11);
int64_t t_12 = (int64_t)v2;
uint64_t t_13 = ((S_compute_policy_ComputeStats *)d_4)[t_12].f2;
uint64_t t_14 = v3.f2;
((S_compute_policy_ComputeStats *)d_4)[t_12].f2 = (t_13 + t_14);
int64_t t_15 = (int64_t)v2;
uint64_t t_16 = ((S_compute_policy_ComputeStats *)d_4)[t_15].f3;
uint64_t t_17 = v3.f3;
((S_compute_policy_ComputeStats *)d_4)[t_15].f3 = (t_16 + t_17);
int64_t t_18 = (int64_t)v2;
uint64_t t_19 = ((S_compute_policy_ComputeStats *)d_4)[t_18].f4;
uint64_t t_20 = v3.f4;
((S_compute_policy_ComputeStats *)d_4)[t_18].f4 = (t_19 + t_20);
int64_t t_21 = (int64_t)v2;
int64_t t_22 = ((S_compute_policy_ComputeStats *)d_4)[t_21].f5;
int64_t t_23 = v3.f5;
int64_t t_24 = (t_22 + t_23);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 46959427784, t_24, 5);
((S_compute_policy_ComputeStats *)d_4)[t_21].f5 = t_24;
int64_t t_25 = (int64_t)v2;
int64_t t_26 = ((S_compute_policy_ComputeStats *)d_4)[t_25].f6;
int64_t t_27 = v3.f6;
int64_t t_28 = (t_26 + t_27);
if (__builtin_expect((uint32_t)t_28 != t_28, 0)) tn_panic(17, 46959427785, t_28, 5);
((S_compute_policy_ComputeStats *)d_4)[t_25].f6 = t_28;
int64_t t_29 = (int64_t)v2;
int64_t t_30 = ((S_compute_policy_ComputeStats *)d_4)[t_29].f7;
int64_t t_31 = v3.f7;
int64_t t_32 = (t_30 + t_31);
if (__builtin_expect((uint32_t)t_32 != t_32, 0)) tn_panic(17, 46959427786, t_32, 5);
((S_compute_policy_ComputeStats *)d_4)[t_29].f7 = t_32;
int64_t t_33 = (int64_t)v2;
int64_t t_34 = ((S_compute_policy_ComputeStats *)d_4)[t_33].f8;
int64_t t_35 = v3.f8;
int64_t t_36 = (t_34 + t_35);
if (__builtin_expect((uint32_t)t_36 != t_36, 0)) tn_panic(17, 46959427787, t_36, 5);
((S_compute_policy_ComputeStats *)d_4)[t_33].f8 = t_36;
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_37 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_3, 0)) tn_panic(1, 46959427778, t_37, l_3);
S_compute_policy_ComputeStats t_38 = ((S_compute_policy_ComputeStats *)d_3)[t_37];
v3 = t_38;
int64_t t_39 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427779, t_39, l_4);
uint64_t t_40 = ((S_compute_policy_ComputeStats *)d_4)[t_39].f0;
uint64_t t_41 = v3.f0;
((S_compute_policy_ComputeStats *)d_4)[t_39].f0 = (t_40 + t_41);
int64_t t_42 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427780, t_42, l_4);
uint64_t t_43 = ((S_compute_policy_ComputeStats *)d_4)[t_42].f1;
uint64_t t_44 = v3.f1;
((S_compute_policy_ComputeStats *)d_4)[t_42].f1 = (t_43 + t_44);
int64_t t_45 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427781, t_45, l_4);
uint64_t t_46 = ((S_compute_policy_ComputeStats *)d_4)[t_45].f2;
uint64_t t_47 = v3.f2;
((S_compute_policy_ComputeStats *)d_4)[t_45].f2 = (t_46 + t_47);
int64_t t_48 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427782, t_48, l_4);
uint64_t t_49 = ((S_compute_policy_ComputeStats *)d_4)[t_48].f3;
uint64_t t_50 = v3.f3;
((S_compute_policy_ComputeStats *)d_4)[t_48].f3 = (t_49 + t_50);
int64_t t_51 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427783, t_51, l_4);
uint64_t t_52 = ((S_compute_policy_ComputeStats *)d_4)[t_51].f4;
uint64_t t_53 = v3.f4;
((S_compute_policy_ComputeStats *)d_4)[t_51].f4 = (t_52 + t_53);
int64_t t_54 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427784, t_54, l_4);
int64_t t_55 = ((S_compute_policy_ComputeStats *)d_4)[t_54].f5;
int64_t t_56 = v3.f5;
int64_t t_57 = (t_55 + t_56);
if (__builtin_expect((uint32_t)t_57 != t_57, 0)) tn_panic(17, 46959427784, t_57, 5);
((S_compute_policy_ComputeStats *)d_4)[t_54].f5 = t_57;
int64_t t_58 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427785, t_58, l_4);
int64_t t_59 = ((S_compute_policy_ComputeStats *)d_4)[t_58].f6;
int64_t t_60 = v3.f6;
int64_t t_61 = (t_59 + t_60);
if (__builtin_expect((uint32_t)t_61 != t_61, 0)) tn_panic(17, 46959427785, t_61, 5);
((S_compute_policy_ComputeStats *)d_4)[t_58].f6 = t_61;
int64_t t_62 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427786, t_62, l_4);
int64_t t_63 = ((S_compute_policy_ComputeStats *)d_4)[t_62].f7;
int64_t t_64 = v3.f7;
int64_t t_65 = (t_63 + t_64);
if (__builtin_expect((uint32_t)t_65 != t_65, 0)) tn_panic(17, 46959427786, t_65, 5);
((S_compute_policy_ComputeStats *)d_4)[t_62].f7 = t_65;
int64_t t_66 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_4, 0)) tn_panic(1, 46959427787, t_66, l_4);
int64_t t_67 = ((S_compute_policy_ComputeStats *)d_4)[t_66].f8;
int64_t t_68 = v3.f8;
int64_t t_69 = (t_67 + t_68);
if (__builtin_expect((uint32_t)t_69 != t_69, 0)) tn_panic(17, 46959427787, t_69, 5);
((S_compute_policy_ComputeStats *)d_4)[t_66].f8 = t_69;
}

}

}
static inline int32_t f_binding(int32_t v0, int32_t v1) {
int32_t v2;
int32_t v3;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
t_1 = (v1 >= 8);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (((v0 >> (v1 & 31)) & 1) == 0);
}
if (t_2) {
return (-1);
}
v2 = 0;
int32_t t_3 = v1;
{
for (v3 = 0; v3 < t_3; v3++) { 
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, ((v0 >> (v3 & 31)) & 1), &t_4), 0)) tn_panic(217, 29997662220, 0, 0);
v2 = t_4;
}

}

return v2;
}
static inline uint8_t f__space_gles_compute(int32_t v0) {
uint8_t t_1 = (v0 == 32);
if (!t_1) {
t_1 = (v0 == 9);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 13);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v0 == 10);
}
return t_3;
}
static inline int32_t f__find_gles_compute(tn_str * v0, tn_str * v1, int32_t v2) {
int32_t v3;
char *mark = tn_mark();
int32_t t_1 = v0->len;
tn_str * t_2 = tn_slice(v0, v2, (int64_t)t_1, 29997662227);
int32_t t_3 = tn_find(t_2, v1);
v3 = t_3;
int32_t t_4;
uint8_t t_5 = (v3 < 0);
switch (t_5) {
case INT64_C(1):
{
t_4 = v3;
break;
}
default: {
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_6), 0)) tn_panic(217, 29997662228, 0, 0);
t_4 = t_6;
break;
}
}
int32_t t_7 = t_4;
tn_release(mark); return t_7;
}
static tn_str * f__compact(tn_str * v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 32,0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = tn_replace(v0, ((tn_str *)&s_1), ((tn_str *)&s_2), 29997662232);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 9,0 } };
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
tn_str * t_6 = tn_replace(t_3, ((tn_str *)&s_4), ((tn_str *)&s_5), 29997662232);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 13,0 } };
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
tn_str * t_9 = tn_replace(t_6, ((tn_str *)&s_7), ((tn_str *)&s_8), 29997662232);
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 10,0 } };
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
tn_str * t_12 = tn_replace(t_9, ((tn_str *)&s_10), ((tn_str *)&s_11), 29997662232);
return t_12;
}
static inline int32_t f__number_gles_compute(tn_str * v0) {
int32_t v1;
int32_t v2;
static const struct { int32_t len; char d[9]; } s_1 = { 8, { 98,105,110,100,105,110,103,61,0 } };
int32_t t_2 = tn_find(v0, ((tn_str *)&s_1));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 8, &t_3), 0)) tn_panic(217, 29997662237, 0, 0);
v1 = t_3;
v2 = (-1);
for (;;) { 
int32_t t_4 = v0->len;
uint8_t t_5 = (v1 < t_4);
if (t_5) {
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 29997662239, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
t_5 = (t_7 >= 48);
}
uint8_t t_8 = t_5;
if (t_8) {
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 29997662239, t_9, v0->len);
int32_t t_10 = (uint8_t)v0->d[t_9];
t_8 = (t_10 <= 57);
}
if (!t_8) break;
if ((v2 > 1000)) {
return (-1);
}
int32_t t_11 = 0 > v2 ? 0 : v2;
int64_t t_12 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 29997662241, t_12, v0->len);
int32_t t_13 = (uint8_t)v0->d[t_12];
v2 = (((t_11 * 10) + t_13) - 48);
v1 = (v1 + 1);
}


return v2;
}
static inline uint8_t f__starts_gles_compute(tn_str * v0, int32_t v1, tn_arr * v2) {
tn_str * v3;
char *mark = tn_mark();
tn_arr * t_1 = v2;
int32_t t_2 = t_1->len;
char *m_3 = tn_mark();
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { tn_release(m_3);
v3 = ((tn_str * *)t_1->p)[it_1];
int32_t t_4 = v3->len;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, t_4, &t_5), 0)) tn_panic(217, 29997662249, 0, 0);
int32_t t_6 = v0->len;
uint8_t t_7 = (t_5 <= t_6);
if (t_7) {
int32_t t_8 = v3->len;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, t_8, &t_9), 0)) tn_panic(217, 29997662249, 0, 0);
tn_str * t_10 = tn_slice(v0, v1, (int64_t)t_9, 29997662249);
t_7 = ((uint8_t)tn_streq(t_10, v3));
}
if (t_7) {
uint8_t t_11 = 1;
tn_release(mark); return t_11;
}
}
tn_release(m_3);

uint8_t t_12 = 0;
tn_release(mark); return t_12;
}
static tn_str * f__layout_gles_compute(tn_str * v0, tn_str * v1, int32_t v2, uint8_t v3, int32_t v4, int32_t v5, uint8_t v6) {
int32_t v7;
tn_str * v8;
int32_t v9;
int32_t v10;
int32_t v11;
uint8_t v12;
int32_t v13;
int32_t t_1 = f__number_gles_compute(v0);
v7 = t_1;
if ((v7 == (-1))) {
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
return ((tn_str *)&s_2);
}
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 98,105,110,100,105,110,103,61,0 } };
_Alignas(8) char b_4[72];
tn_str * t_5 = tn_str_int_at(b_4, v7);
tn_str * t_6 = tn_concat(((tn_str *)&s_3), t_5);
v8 = t_6;
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 115,116,100,52,51,48,44,0 } };
tn_str * t_8 = tn_concat(((tn_str *)&s_7), v8);
uint8_t t_9 = ((uint8_t)tn_streq(v0, t_8));
if (!t_9) {
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 44,115,116,100,52,51,48,0 } };
tn_str * t_11 = tn_concat(v8, ((tn_str *)&s_10));
t_9 = ((uint8_t)tn_streq(v0, t_11));
}
if (t_9) {
int32_t t_12;
uint8_t t_13 = v3;
switch (t_13) {
case INT64_C(1):
{
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(v7, 12, &t_14), 0)) tn_panic(217, 29997662260, 0, 0);
t_12 = t_14;
break;
}
default: {
t_12 = v7;
break;
}
}
v9 = t_12;
uint8_t t_15 = (v9 < 0);
if (!t_15) {
t_15 = (v9 >= 8);
}
if (t_15) {
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
return ((tn_str *)&s_16);
}
int32_t t_17 = f_binding(v4, v9);
v10 = t_17;
static const struct { int32_t len; char d[23]; } s_18 = { 22, { 108,97,121,111,117,116,40,115,116,100,52,51,48,44,98,105,110,100,105,110,103,61,0 } };
int32_t t_19;
uint8_t t_20 = (v10 == (-1));
switch (t_20) {
case INT64_C(1):
{
t_19 = (8 + v9);
break;
}
default: {
t_19 = v10;
break;
}
}
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, t_19);
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 41,0 } };
tn_str * t_24 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), t_22, ((tn_str *)&s_23) }, 3);
return t_24;
}
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 115,116,100,49,52,48,44,0 } };
tn_str * t_26 = tn_concat(((tn_str *)&s_25), v8);
uint8_t t_27 = ((uint8_t)tn_streq(v0, t_26));
if (!t_27) {
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 44,115,116,100,49,52,48,0 } };
tn_str * t_29 = tn_concat(v8, ((tn_str *)&s_28));
t_27 = ((uint8_t)tn_streq(v0, t_29));
}
if (t_27) {
tn_str * t_30;
int32_t t_31;
uint8_t t_32 = v3;
switch (t_32) {
case INT64_C(1):
{
t_31 = 16;
break;
}
default: {
t_31 = 8;
break;
}
}
uint8_t t_33 = (v7 == t_31);
switch (t_33) {
case INT64_C(1):
{
static const struct { int32_t len; char d[25]; } s_34 = { 24, { 108,97,121,111,117,116,40,115,116,100,49,52,48,44,98,105,110,100,105,110,103,61,56,41,0 } };
t_30 = ((tn_str *)&s_34);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_35 = { 0, { 0 } };
t_30 = ((tn_str *)&s_35);
break;
}
}
return t_30;
}
v11 = v2;
for (;;) { 
int32_t t_36 = v1->len;
uint8_t t_37 = (v11 < t_36);
if (t_37) {
int64_t t_38 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 29997662268, t_38, v1->len);
int32_t t_39 = (uint8_t)v1->d[t_38];
uint8_t t_40 = f__space_gles_compute(t_39);
t_37 = t_40;
}
if (!t_37) break;
v11 = (v11 + 1);
}


static const struct { int32_t len; char d[9]; } s_41 = { 8, { 44,114,103,98,97,49,54,102,0 } };
tn_str * t_42 = tn_concat(v8, ((tn_str *)&s_41));
uint8_t t_43 = ((uint8_t)tn_streq(v0, t_42));
if (!t_43) {
static const struct { int32_t len; char d[9]; } s_44 = { 8, { 114,103,98,97,49,54,102,44,0 } };
tn_str * t_45 = tn_concat(((tn_str *)&s_44), v8);
t_43 = ((uint8_t)tn_streq(v0, t_45));
}
if (t_43) {
static const struct { int32_t len; char d[27]; } s_46 = { 26, { 119,114,105,116,101,111,110,108,121,32,117,110,105,102,111,114,109,32,105,109,97,103,101,50,68,32,0 } };
static const struct { int32_t len; char d[33]; } s_47 = { 32, { 119,114,105,116,101,111,110,108,121,32,117,110,105,102,111,114,109,32,104,105,103,104,112,32,105,109,97,103,101,50,68,32,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_48 = tn_arr_new(2, 8, 29997662270);
#else
tn_arr * t_48 = tn_arr_new(2, 4, 29997662270);
#endif
((tn_str * *)t_48->p)[0] = ((tn_str *)&s_46);
((tn_str * *)t_48->p)[1] = ((tn_str *)&s_47);
uint8_t t_49 = f__starts_gles_compute(v1, v11, t_48);
v12 = t_49;
tn_str * t_50;
uint8_t t_51 = v3;
if (t_51) {
t_51 = v6;
}
uint8_t t_52 = t_51;
if (t_52) {
t_52 = (v7 == 0);
}
uint8_t t_53 = t_52;
if (t_53) {
t_53 = v12;
}
uint8_t t_54 = t_53;
switch (t_54) {
case INT64_C(1):
{
static const struct { int32_t len; char d[26]; } s_55 = { 25, { 108,97,121,111,117,116,40,114,103,98,97,49,54,102,44,98,105,110,100,105,110,103,61,48,41,0 } };
t_50 = ((tn_str *)&s_55);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_56 = { 0, { 0 } };
t_50 = ((tn_str *)&s_56);
break;
}
}
return t_50;
}
uint8_t t_57 = ((uint8_t)!tn_streq(v0, v8));
if (!t_57) {
t_57 = (!v3);
}
uint8_t t_58 = t_57;
if (!t_58) {
t_58 = (v7 < 4);
}
uint8_t t_59 = t_58;
if (!t_59) {
t_59 = (v7 >= 12);
}
uint8_t t_60 = t_59;
if (!t_60) {
static const struct { int32_t len; char d[19]; } s_61 = { 18, { 117,110,105,102,111,114,109,32,115,97,109,112,108,101,114,50,68,32,0 } };
static const struct { int32_t len; char d[25]; } s_62 = { 24, { 117,110,105,102,111,114,109,32,104,105,103,104,112,32,115,97,109,112,108,101,114,50,68,32,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_63 = tn_arr_new(2, 8, 29997662273);
#else
tn_arr * t_63 = tn_arr_new(2, 4, 29997662273);
#endif
((tn_str * *)t_63->p)[0] = ((tn_str *)&s_61);
((tn_str * *)t_63->p)[1] = ((tn_str *)&s_62);
uint8_t t_64 = f__starts_gles_compute(v1, v11, t_63);
t_60 = (!t_64);
}
if (t_60) {
static const struct { int32_t len; char d[1]; } s_65 = { 0, { 0 } };
return ((tn_str *)&s_65);
}
int32_t t_66 = f_binding(v5, (v7 - 4));
v13 = t_66;
tn_str * t_67;
uint8_t t_68 = (v13 == (-1));
switch (t_68) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
t_67 = ((tn_str *)&s_69);
break;
}
default: {
static const struct { int32_t len; char d[16]; } s_70 = { 15, { 108,97,121,111,117,116,40,98,105,110,100,105,110,103,61,0 } };
_Alignas(8) char b_71[72];
tn_str * t_72 = tn_str_int_at(b_71, v13);
static const struct { int32_t len; char d[2]; } s_73 = { 1, { 41,0 } };
tn_str * t_74 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_70), t_72, ((tn_str *)&s_73) }, 3);
t_67 = t_74;
break;
}
}
return t_67;
}
static tn_str * f_make_gles_compute(tn_str * v0, uint8_t v1, int32_t v2, int32_t v3, uint8_t v4) {
tn_str * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
tn_str * v11;
tn_str * v12;
int own5 = 0;
uint8_t t_1 = (v2 <= 0);
if (!t_1) {
t_1 = (v2 > 255);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v3 < 0);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v3 > 255);
}
uint8_t t_4 = t_3;
if (!t_4) {
uint8_t t_5 = (!v1);
if (t_5) {
uint8_t t_6 = (v3 != 0);
if (!t_6) {
t_6 = v4;
}
t_5 = t_6;
}
t_4 = t_5;
}
if (t_4) {
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
return ((tn_str *)&s_7);
}
static const struct { int32_t len; char d[88]; } s_8 = { 87, { 35,118,101,114,115,105,111,110,32,51,49,48,32,101,115,10,112,114,101,99,105,115,105,111,110,32,104,105,103,104,112,32,102,108,111,97,116,59,10,112,114,101,99,105,115,105,111,110,32,104,105,103,104,112,32,105,110,116,59,10,112,114,101,99,105,115,105,111,110,32,104,105,103,104,112,32,115,97,109,112,108,101,114,50,68,59,10,0 } };
v5 = ((tn_str *)&s_8);
own5 = 0;
if (v4) {
static const struct { int32_t len; char d[26]; } s_9 = { 25, { 112,114,101,99,105,115,105,111,110,32,104,105,103,104,112,32,105,109,97,103,101,50,68,59,10,0 } };
v5 = tn_append(v5, own5, ((tn_str *)&s_9)); own5 = 1;
}
v6 = 0;
static const struct { int32_t len; char d[13]; } s_10 = { 12, { 35,118,101,114,115,105,111,110,32,52,53,48,0 } };
uint8_t t_11 = tn_starts(v0, ((tn_str *)&s_10));
if (t_11) {
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 10,0 } };
int32_t t_13 = tn_find(v0, ((tn_str *)&s_12));
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 29997662284, 0, 0);
v6 = t_14;
if ((v6 == 0)) {
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
return ((tn_str *)&s_15);
}
} else {
static const struct { int32_t len; char d[9]; } s_16 = { 8, { 35,118,101,114,115,105,111,110,0 } };
uint8_t t_17 = tn_find(v0, ((tn_str *)&s_16)) >= 0;
if (t_17) {
static const struct { int32_t len; char d[1]; } s_18 = { 0, { 0 } };
return ((tn_str *)&s_18);
}
}
v7 = 0;
v8 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_19 = tn_mark();
for (;;) { tn_release(m_19);
if (!1) break;
static const struct { int32_t len; char d[8]; } s_20 = { 7, { 108,97,121,111,117,116,40,0 } };
int32_t t_21 = f__find_gles_compute(v0, ((tn_str *)&s_20), v6);
v9 = t_21;
if ((v9 < 0)) {
break;
}
tn_str * t_22 = tn_slice(v0, v6, (int64_t)v9, 29997662294);
v5 = tn_append_in(v5, own5, t_22, &sv0); own5 = 1;
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 41,0 } };
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v9, 7, &t_24), 0)) tn_panic(217, 29997662295, 0, 0);
int32_t t_25 = f__find_gles_compute(v0, ((tn_str *)&s_23), t_24);
v10 = t_25;
if ((v10 < 0)) {
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
tn_str * t_27 = tn_keep_str(((tn_str *)&s_26), &sv0);
tn_side_exit(&sv0);
return t_27;
}
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_28), 0)) tn_panic(217, 29997662297, 0, 0);
v6 = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v9, 7, &t_29), 0)) tn_panic(217, 29997662298, 0, 0);
tn_str * t_30 = tn_slice(v0, t_29, (int64_t)v10, 29997662298);
tn_str * t_31 = f__compact(t_30);
v11 = t_31;
static const struct { int32_t len; char d[9]; } s_32 = { 8, { 98,105,110,100,105,110,103,61,0 } };
uint8_t t_33 = tn_find(v11, ((tn_str *)&s_32)) >= 0;
if ((!t_33)) {
static const struct { int32_t len; char d[14]; } s_34 = { 13, { 112,117,115,104,95,99,111,110,115,116,97,110,116,0 } };
uint8_t t_35 = tn_find(v11, ((tn_str *)&s_34)) >= 0;
uint8_t t_36 = t_35;
if (!t_36) {
static const struct { int32_t len; char d[5]; } s_37 = { 4, { 115,101,116,61,0 } };
uint8_t t_38 = tn_find(v11, ((tn_str *)&s_37)) >= 0;
t_36 = t_38;
}
if (t_36) {
static const struct { int32_t len; char d[1]; } s_39 = { 0, { 0 } };
tn_str * t_40 = tn_keep_str(((tn_str *)&s_39), &sv0);
tn_side_exit(&sv0);
return t_40;
}
tn_str * t_41 = tn_slice(v0, v9, (int64_t)v6, 29997662301);
v5 = tn_append_in(v5, own5, t_41, &sv0); own5 = 1;
continue;
}
static const struct { int32_t len; char d[7]; } s_42 = { 6, { 115,101,116,61,48,44,0 } };
uint8_t t_43 = tn_starts(v11, ((tn_str *)&s_42));
if (t_43) {
int32_t t_44 = v11->len;
tn_str * t_45 = tn_slice(v11, 6, (int64_t)t_44, 29997662304);
v11 = t_45;
}
tn_str * t_46 = f__layout_gles_compute(v11, v0, v6, v1, v2, v3, v4);
v12 = t_46;
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
if (((uint8_t)tn_streq(v12, ((tn_str *)&s_47)))) {
static const struct { int32_t len; char d[1]; } s_48 = { 0, { 0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), &sv0);
tn_side_exit(&sv0);
return t_49;
}
static const struct { int32_t len; char d[7]; } s_50 = { 6, { 115,116,100,49,52,48,0 } };
uint8_t t_51 = tn_find(v12, ((tn_str *)&s_50)) >= 0;
if (t_51) {
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_52), 0)) tn_panic(217, 29997662307, 0, 0);
v7 = t_52;
}
static const struct { int32_t len; char d[8]; } s_53 = { 7, { 114,103,98,97,49,54,102,0 } };
uint8_t t_54 = tn_find(v12, ((tn_str *)&s_53)) >= 0;
if (t_54) {
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_55), 0)) tn_panic(217, 29997662308, 0, 0);
v8 = t_55;
}
v5 = tn_append_in(v5, own5, v12, &sv0); own5 = 1;
}
tn_release(m_19);
tn_side_exit(&sv0);
tn_str * t_56;
uint8_t t_57 = (v7 == 1);
if (t_57) {
int32_t t_58;
uint8_t t_59 = v4;
switch (t_59) {
case INT64_C(1):
{
t_58 = 1;
break;
}
default: {
t_58 = 0;
break;
}
}
t_57 = (v8 == t_58);
}
uint8_t t_60 = t_57;
switch (t_60) {
case INT64_C(1):
{
int32_t t_61 = v0->len;
tn_str * t_62 = tn_slice(v0, v6, (int64_t)t_61, 29997662311);
tn_str * t_63 = tn_concat(v5, t_62);
t_56 = t_63;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_64 = { 0, { 0 } };
t_56 = ((tn_str *)&s_64);
break;
}
}
return t_56;
}
static inline uint8_t f__name_glsl_text(int32_t v0) {
uint8_t t_1 = (v0 >= 97);
if (t_1) {
t_1 = (v0 <= 122);
}
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = (v0 >= 65);
if (t_3) {
t_3 = (v0 <= 90);
}
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = (v0 >= 48);
if (t_5) {
t_5 = (v0 <= 57);
}
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (!t_6) {
t_6 = (v0 == 95);
}
return t_6;
}
static inline uint8_t f__blank_glsl_text(int32_t v0) {
uint8_t t_1 = (v0 == 32);
if (!t_1) {
uint8_t t_2 = (v0 >= 9);
if (t_2) {
t_2 = (v0 <= 13);
}
t_1 = t_2;
}
return t_1;
}
static inline int32_t f__skip_glsl_text(tn_str * v0, int32_t v1) {
int32_t v2;
v2 = v1;
for (;;) { 
int32_t t_1 = v0->len;
uint8_t t_2 = (v2 < t_1);
if (t_2) {
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619602, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = f__blank_glsl_text(t_4);
t_2 = t_5;
}
if (!t_2) break;
v2 = (v2 + 1);
}


return v2;
}
static inline int32_t f__back_glsl_text(tn_str * v0, int32_t v1) {
int32_t v2;
v2 = v1;
for (;;) { 
uint8_t t_1 = (v2 > 0);
if (t_1) {
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_2), 0)) tn_panic(217, 90999619609, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619609, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = f__blank_glsl_text(t_4);
t_1 = t_5;
}
if (!t_1) break;
v2 = (v2 - 1);
}


return v2;
}
static inline int32_t f__name_end(tn_str * v0, int32_t v1) {
int32_t v2;
v2 = v1;
for (;;) { 
int32_t t_1 = v0->len;
uint8_t t_2 = (v2 < t_1);
if (t_2) {
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619615, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = f__name_glsl_text(t_4);
t_2 = t_5;
}
if (!t_2) break;
v2 = (v2 + 1);
}


return v2;
}
static inline uint8_t f__is_glsl_text(tn_str * v0, int32_t v1, tn_str * v2) {
int32_t v3;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
int32_t t_2 = v2->len;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, t_2, &t_3), 0)) tn_panic(217, 90999619620, 0, 0);
int32_t t_4 = v0->len;
t_1 = (t_3 > t_4);
}
if (t_1) {
return 0;
}
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
{
for (v3 = 0; v3 < t_6; v3++) { 
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_7), 0)) tn_panic(217, 90999619622, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619622, t_8, v0->len);
int32_t t_9 = (uint8_t)v0->d[t_8];
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 90999619622, t_10, v2->len);
int32_t t_11 = (uint8_t)v2->d[t_10];
if ((t_9 != t_11)) {
return 0;
}
}

}

return 1;
}
static tn_arr * f__places_glsl_text(tn_str * v0, tn_str * v1) {
tn_arr * v2;
int32_t v3;
tn_str * v4;
int32_t v5;
tn_arr * t_1 = tn_arr_new(0, 4, 90999619629);
v2 = t_1;
v3 = 0;
tn_str * t_2 = v0;
tn_str * t_3 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t att_2 = 0;
for (;;) { tn_release(m_4);
tn_str *pt_2 = tn_split_next(t_2, t_3, &att_2, 90999619631);
if (!pt_2) break;
v4 = pt_2;
int32_t t_5 = v4->len;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v3, t_5, &t_6), 0)) tn_panic(217, 90999619632, 0, 0);
v3 = t_6;
int32_t t_7 = v1->len;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v3, t_7, &t_8), 0)) tn_panic(217, 90999619633, 0, 0);
v5 = t_8;
int32_t t_9 = v0->len;
uint8_t t_10 = (v5 <= t_9);
if (t_10) {
uint8_t t_11 = (v3 > 0);
if (t_11) {
int64_t t_12 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619634, t_12, v0->len);
int32_t t_13 = (uint8_t)v0->d[t_12];
uint8_t t_14 = f__name_glsl_text(t_13);
t_11 = t_14;
}
uint8_t t_15 = t_11;
if (!t_15) {
int32_t t_16 = v0->len;
uint8_t t_17 = (v5 < t_16);
if (t_17) {
int64_t t_18 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619634, t_18, v0->len);
int32_t t_19 = (uint8_t)v0->d[t_18];
uint8_t t_20 = f__name_glsl_text(t_19);
t_17 = t_20;
}
t_15 = t_17;
}
t_10 = (!t_15);
}
if (t_10) {
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((int32_t *)v2->p)[v2->len++] = v3;
}
v3 = v5;
}
tn_release(m_4);
tn_side_exit(&sv0);
return v2;
}
static inline int32_t f__byte_glsl_text(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
{
for (v3 = v1; v3 < t_2; v3++) { 
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619642, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
if ((t_4 == v2)) {
return v3;
}
}

}

return (-1);
}
static tn_str * f__blanks(int32_t v0) {
tn_str * t_1;
static const struct { int32_t len; char d[121]; } s_2 = { 120, { 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0 } };
int32_t t_3 = ((tn_str *)&s_2)->len;
uint8_t t_4 = (v0 <= t_3);
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[121]; } s_5 = { 120, { 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0 } };
tn_str * t_6 = tn_slice(((tn_str *)&s_5), 0, (int64_t)v0, 90999619650);
t_1 = t_6;
break;
}
default: {
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v0, 1, &t_7), 0)) tn_panic(217, 90999619650, 0, 0);
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_fill(t_7, &(tn_str *){ ((tn_str *)&s_8) }, 8, 90999619650);
#else
tn_arr * t_9 = tn_arr_fill(t_7, &(tn_str *){ ((tn_str *)&s_8) }, 4, 90999619650);
#endif
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 32,0 } };
tn_str * t_11 = tn_join(t_9, ((tn_str *)&s_10));
t_1 = t_11;
break;
}
}
return t_1;
}
static tn_str * f__plain_glsl_text(tn_str * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
tn_str * v4;
int32_t v5;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
v2 = 0;
v3 = (-1);
tn_str * t_2 = v0;
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 47,0 } };
tn_str * t_4 = ((tn_str *)&s_3);
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t att_2 = 0;
for (;;) { tn_release(m_5);
tn_str *pt_2 = tn_split_next(t_2, t_4, &att_2, 90999619658);
if (!pt_2) break;
v4 = pt_2;
int32_t t_6 = v4->len;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 90999619659, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v3, t_7, &t_8), 0)) tn_panic(217, 90999619659, 0, 0);
v3 = t_8;
uint8_t t_9 = (v3 < v2);
if (!t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 90999619660, 0, 0);
int32_t t_11 = v0->len;
t_9 = (t_10 >= t_11);
}
uint8_t t_12 = t_9;
if (!t_12) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_13), 0)) tn_panic(217, 90999619660, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619660, t_14, v0->len);
int32_t t_15 = (uint8_t)v0->d[t_14];
uint8_t t_16 = (t_15 != 47);
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 90999619660, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619660, t_18, v0->len);
int32_t t_19 = (uint8_t)v0->d[t_18];
t_16 = (t_19 != 42);
}
t_12 = t_16;
}
if (t_12) {
continue;
}
tn_str * t_20 = tn_slice(v0, v2, (int64_t)v3, 90999619661);
v1 = tn_append_in(v1, own1, t_20, &sv0); own1 = 1;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_21), 0)) tn_panic(217, 90999619662, 0, 0);
v2 = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_22), 0)) tn_panic(217, 90999619663, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619663, t_23, v0->len);
int32_t t_24 = (uint8_t)v0->d[t_23];
if ((t_24 == 47)) {
for (;;) { 
int32_t t_25 = v0->len;
uint8_t t_26 = (v2 < t_25);
if (t_26) {
int64_t t_27 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619664, t_27, v0->len);
int32_t t_28 = (uint8_t)v0->d[t_27];
t_26 = (t_28 != 10);
}
if (!t_26) break;
v2 = (v2 + 1);
}


tn_str * t_29 = f__blanks((v2 - v3));
v1 = tn_append_in(v1, own1, t_29, &sv0); own1 = 1;
continue;
}
v5 = v3;
tn_side sv1; tn_side_enter(&sv1);
char *m_30 = tn_mark();
for (;;) { tn_release(m_30);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_31), 0)) tn_panic(217, 90999619669, 0, 0);
int32_t t_32 = v0->len;
uint8_t t_33 = (t_31 < t_32);
if (t_33) {
int64_t t_34 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619669, t_34, v0->len);
int32_t t_35 = (uint8_t)v0->d[t_34];
uint8_t t_36 = (t_35 == 42);
if (t_36) {
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_37), 0)) tn_panic(217, 90999619669, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619669, t_38, v0->len);
int32_t t_39 = (uint8_t)v0->d[t_38];
t_36 = (t_39 == 47);
}
t_33 = (!t_36);
}
if (!t_33) break;
int64_t t_40 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619670, t_40, v0->len);
int32_t t_41 = (uint8_t)v0->d[t_40];
if ((t_41 == 10)) {
tn_str * t_42 = f__blanks((v2 - v5));
v1 = tn_append_in(v1, own1, t_42, &sv0); own1 = 1;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 10,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_43), &sv0); own1 = 1;
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_44), 0)) tn_panic(217, 90999619673, 0, 0);
v5 = t_44;
}
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_45), 0)) tn_panic(217, 90999619675, 0, 0);
v2 = t_45;
}
tn_release(m_30);
tn_side_exit(&sv1);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_46), 0)) tn_panic(217, 90999619677, 0, 0);
int32_t t_47 = v0->len;
if ((t_46 < t_47)) {
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_48), 0)) tn_panic(217, 90999619677, 0, 0);
v2 = t_48;
}
tn_str * t_49 = f__blanks((v2 - v5));
v1 = tn_append_in(v1, own1, t_49, &sv0); own1 = 1;
}
tn_release(m_5);
tn_side_exit(&sv0);
tn_str * t_50 = tn_slice(v0, v2, INT64_MAX, 90999619680);
v1 = tn_append(v1, own1, t_50); own1 = 1;
own1 = 0;
return v1;
}
static tn_str * f__renamed_glsl_text(tn_str * v0, tn_str * v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int32_t v5;
int own3 = 0;
uint8_t t_1 = tn_find(v0, v1) >= 0;
if ((!t_1)) {
return v0;
}
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
v3 = ((tn_str *)&s_2);
own3 = 0;
v4 = 0;
tn_arr * t_3 = f__places_glsl_text(v0, v1);
tn_arr * t_4 = t_3;
int32_t t_5 = t_4->len;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { 
v5 = ((int32_t *)t_4->p)[it_4];
tn_str * t_6 = tn_slice(v0, v4, (int64_t)v5, 90999619689);
v3 = tn_append(v3, own3, t_6); own3 = 1;
v3 = tn_append(v3, own3, v2); own3 = 1;
int32_t t_7 = v1->len;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v5, t_7, &t_8), 0)) tn_panic(217, 90999619691, 0, 0);
v4 = t_8;
}


if ((v4 == 0)) {
return v0;
}
tn_str * t_9 = tn_slice(v0, v4, INT64_MAX, 90999619694);
v3 = tn_append(v3, own3, t_9); own3 = 1;
own3 = 0;
return v3;
}
static inline int32_t f__slot_glsl_text(tn_str * v0, int32_t v1, int32_t v2, tn_str * v3) {
int32_t v4;
int32_t v5;
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_1), 0)) tn_panic(217, 90999619700, 0, 0);
int32_t t_2 = v3->len;
uint8_t t_3 = (t_1 <= t_2);
if (!t_3) {
uint8_t t_4 = f__is_glsl_text(v0, v1, v3);
t_3 = (!t_4);
}
if (t_3) {
return (-1);
}
v4 = 0;
int32_t t_5 = v3->len;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, t_5, &t_6), 0)) tn_panic(217, 90999619702, 0, 0);
int32_t t_7 = v2;
{
for (v5 = t_6; v5 < t_7; v5++) { 
int64_t t_8 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619703, t_8, v0->len);
int32_t t_9 = (uint8_t)v0->d[t_8];
uint8_t t_10 = (t_9 < 48);
if (!t_10) {
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619703, t_11, v0->len);
int32_t t_12 = (uint8_t)v0->d[t_11];
t_10 = (t_12 > 57);
}
if (t_10) {
return (-1);
}
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v4, 10, &t_13), 0)) tn_panic(217, 90999619704, 0, 0);
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619704, t_14, v0->len);
int32_t t_15 = (uint8_t)v0->d[t_14];
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_13, t_15, &t_16), 0)) tn_panic(217, 90999619704, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_16, 48, &t_17), 0)) tn_panic(217, 90999619704, 0, 0);
int32_t t_18 = 1000000 < t_17 ? 1000000 : t_17;
v4 = t_18;
}

}

return v4;
}
static tn_str * f__qualifiers(tn_str * v0) {
tn_str * v1;
tn_str * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
v5 = 0;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 44,0 } };
tn_str * t_4 = ((tn_str *)&s_3);
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t att_2 = 0;
for (;;) { tn_release(m_5);
tn_str *pt_2 = tn_split_next(t_2, t_4, &att_2, 90999619712);
if (!pt_2) break;
v2 = pt_2;
int32_t t_6 = f__skip_glsl_text(v2, 0);
v3 = t_6;
int32_t t_7 = v2->len;
int32_t t_8 = f__back_glsl_text(v2, t_7);
v4 = t_8;
uint8_t t_9 = (v3 >= v4);
if (!t_9) {
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 98,105,110,100,105,110,103,0 } };
uint8_t t_11 = f__is_glsl_text(v2, v3, ((tn_str *)&s_10));
t_9 = t_11;
}
uint8_t t_12 = t_9;
if (!t_12) {
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 115,101,116,0 } };
uint8_t t_14 = f__is_glsl_text(v2, v3, ((tn_str *)&s_13));
t_12 = t_14;
}
if (t_12) {
continue;
}
if (1) {
if (v5) {
static const struct { int32_t len; char d[3]; } s_15 = { 2, { 44,32,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_15), &sv0); own1 = 1;
}
tn_str * t_16 = tn_slice(v2, v3, (int64_t)v4, 90999619716);
v1 = tn_append_in(v1, own1, t_16, &sv0); own1 = 1;
v5 = 1;
}
}
tn_release(m_5);
tn_side_exit(&sv0);
own1 = 0;
return v1;
}
static inline S_glsl_text__Declared f__declared(tn_str * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_1), 0)) tn_panic(217, 90999619728, 0, 0);
int32_t t_2 = f__skip_glsl_text(v0, t_1);
v2 = t_2;
int32_t t_3 = f__name_end(v0, v2);
v3 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v3, v2, &t_4), 0)) tn_panic(217, 90999619730, 0, 0);
uint8_t t_5 = (t_4 == 4);
if (t_5) {
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 108,111,119,112,0 } };
uint8_t t_7 = f__is_glsl_text(v0, v2, ((tn_str *)&s_6));
t_5 = t_7;
}
uint8_t t_8 = t_5;
if (!t_8) {
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(v3, v2, &t_9), 0)) tn_panic(217, 90999619730, 0, 0);
uint8_t t_10 = (t_9 == 7);
if (t_10) {
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 109,101,100,105,117,109,112,0 } };
uint8_t t_12 = f__is_glsl_text(v0, v2, ((tn_str *)&s_11));
t_10 = t_12;
}
t_8 = t_10;
}
uint8_t t_13 = t_8;
if (!t_13) {
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(v3, v2, &t_14), 0)) tn_panic(217, 90999619730, 0, 0);
uint8_t t_15 = (t_14 == 5);
if (t_15) {
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 104,105,103,104,112,0 } };
uint8_t t_17 = f__is_glsl_text(v0, v2, ((tn_str *)&s_16));
t_15 = t_17;
}
t_13 = t_15;
}
if (t_13) {
int32_t t_18 = f__skip_glsl_text(v0, v3);
v4 = t_18;
int32_t t_19 = f__name_end(v0, v4);
return ((S_glsl_text__Declared){ .f0 = v4, .f1 = t_19 });
}
return ((S_glsl_text__Declared){ .f0 = v2, .f1 = v3 });
}
static tn_str * f__one_by_one(tn_str * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int32_t v4;
S_glsl_text__Declared v5;
int32_t v6;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
v2 = 0;
v3 = 0;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 117,110,105,102,111,114,109,0 } };
tn_arr * t_3 = f__places_glsl_text(v0, ((tn_str *)&s_2));
tn_arr * t_4 = t_3;
int32_t t_5 = t_4->len;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { tn_release(m_6);
v4 = ((int32_t *)t_4->p)[it_4];
S_glsl_text__Declared t_7 = f__declared(v0, v4);
v5 = t_7;
uint8_t t_8 = (v4 < v3);
if (!t_8) {
int32_t t_9 = v5.f0;
int32_t t_10 = v5.f1;
tn_str * t_11 = tn_slice(v0, t_9, (int64_t)t_10, 90999619745);
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 115,97,109,112,108,101,114,0 } };
uint8_t t_13 = tn_find(t_11, ((tn_str *)&s_12)) >= 0;
t_8 = (!t_13);
}
if (t_8) {
continue;
}
int32_t t_14 = v5.f1;
int32_t t_15 = f__byte_glsl_text(v0, t_14, 59);
v3 = t_15;
if ((v3 < 0)) {
break;
}
int32_t t_16 = v5.f1;
int32_t t_17 = v3;
{
for (v6 = t_16; v6 < t_17; v6++) { 
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619749, t_18, v0->len);
int32_t t_19 = (uint8_t)v0->d[t_18];
if ((t_19 != 44)) {
continue;
}
tn_str * t_20 = tn_slice(v0, v2, (int64_t)v6, 90999619750);
v1 = tn_append_in(v1, own1, t_20, &sv0); own1 = 1;
static const struct { int32_t len; char d[3]; } s_21 = { 2, { 59,32,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_21), &sv0); own1 = 1;
int32_t t_22 = v5.f1;
tn_str * t_23 = tn_slice(v0, v4, (int64_t)t_22, 90999619752);
v1 = tn_append_in(v1, own1, t_23, &sv0); own1 = 1;
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 32,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_24), &sv0); own1 = 1;
v2 = (v6 + 1);
}

}

}
tn_release(m_6);
tn_side_exit(&sv0);
if ((v2 == 0)) {
return v0;
}
tn_str * t_25 = tn_slice(v0, v2, INT64_MAX, 90999619758);
v1 = tn_append(v1, own1, t_25); own1 = 1;
own1 = 0;
return v1;
}
static inline int32_t f__layout_before(tn_str * v0, int32_t v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1 = f__back_glsl_text(v0, v1);
v3 = t_1;
uint8_t t_2 = (v3 == 0);
if (!t_2) {
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_3), 0)) tn_panic(217, 90999619765, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619765, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
t_2 = (t_5 != 41);
}
if (t_2) {
return (-1);
}
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_6), 0)) tn_panic(217, 90999619766, 0, 0);
v4 = t_6;
for (;;) { 
uint8_t t_7 = (v4 >= 0);
if (t_7) {
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619767, t_8, v0->len);
int32_t t_9 = (uint8_t)v0->d[t_8];
t_7 = (t_9 != 40);
}
if (!t_7) break;
v4 = (v4 - 1);
}


if ((v4 < 0)) {
return (-1);
}
int32_t t_10 = f__back_glsl_text(v0, v4);
v5 = t_10;
uint8_t t_11 = (v5 < 6);
if (!t_11) {
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v5, 6, &t_12), 0)) tn_panic(217, 90999619770, 0, 0);
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 108,97,121,111,117,116,0 } };
uint8_t t_14 = f__is_glsl_text(v0, t_12, ((tn_str *)&s_13));
t_11 = (!t_14);
}
uint8_t t_15 = t_11;
if (!t_15) {
uint8_t t_16 = (v5 > 6);
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v5, 7, &t_17), 0)) tn_panic(217, 90999619770, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619770, t_18, v0->len);
int32_t t_19 = (uint8_t)v0->d[t_18];
uint8_t t_20 = f__name_glsl_text(t_19);
t_16 = t_20;
}
t_15 = t_16;
}
if (t_15) {
return (-1);
}
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 90999619771, t_21, v2->len);
((int32_t *)v2->p)[t_21] = (v4 + 1);
int64_t t_22 = (int64_t)1;
int32_t t_23; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_23), 0)) tn_panic(217, 90999619772, 0, 0);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 90999619772, t_22, v2->len);
((int32_t *)v2->p)[t_22] = t_23;
return (v5 - 6);
}
static tn_str * f__bound_glsl_text(tn_str * v0, tn_arr * v1) {
tn_str * v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
S_glsl_text__Declared v6;
int32_t v7;
uint8_t v8;
uint8_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_str * v16;
int own2 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v2 = ((tn_str *)&s_1);
own2 = 0;
v3 = 0;
tn_arr * t_2 = tn_arr_new(2, 4, 90999619780);
((int32_t *)t_2->p)[0] = 0;
((int32_t *)t_2->p)[1] = 0;
v4 = t_2;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 117,110,105,102,111,114,109,0 } };
tn_arr * t_4 = f__places_glsl_text(v0, ((tn_str *)&s_3));
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
int64_t l_7 = v1->len; void *d_7 = v1->p;
int64_t l_8 = v4->len; void *d_8 = v4->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
for (int64_t it_5 = 0; it_5 < t_6; it_5++) { tn_release(m_9);
v5 = ((int32_t *)t_5->p)[it_5];
S_glsl_text__Declared t_10 = f__declared(v0, v5);
v6 = t_10;
int32_t t_11 = v6.f0;
int32_t t_12 = v6.f1;
if ((t_11 == t_12)) {
continue;
}
int32_t t_13 = v6.f1;
int32_t t_14 = f__skip_glsl_text(v0, t_13);
v7 = t_14;
int32_t t_15 = v6.f0;
int32_t t_16 = v6.f1;
tn_str * t_17 = tn_slice(v0, t_15, (int64_t)t_16, 90999619785);
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 115,97,109,112,108,101,114,0 } };
uint8_t t_19 = tn_find(t_17, ((tn_str *)&s_18)) >= 0;
v8 = t_19;
uint8_t t_20 = (!v8);
if (t_20) {
int32_t t_21 = v0->len;
t_20 = (v7 < t_21);
}
uint8_t t_22 = t_20;
if (t_22) {
int64_t t_23 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619786, t_23, v0->len);
int32_t t_24 = (uint8_t)v0->d[t_23];
t_22 = (t_24 == 123);
}
v9 = t_22;
v10 = 0;
if (v8) {
int32_t t_25 = f__name_end(v0, v7);
static const struct { int32_t len; char d[4]; } s_26 = { 3, { 116,101,120,0 } };
int32_t t_27 = f__slot_glsl_text(v0, v7, t_25, ((tn_str *)&s_26));
v11 = t_27;
int32_t t_28;
uint8_t t_29 = (v11 >= 0);
if (t_29) {
t_29 = (v11 < 32);
}
uint8_t t_30 = t_29;
switch (t_30) {
case INT64_C(1):
{
t_28 = v11;
break;
}
default: {
t_28 = 0;
break;
}
}
v12 = t_28;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(8, v12, &t_31), 0)) tn_panic(217, 90999619791, 0, 0);
v10 = t_31;
int32_t t_32 = v6.f0;
int32_t t_33 = v6.f1;
tn_str * t_34 = tn_slice(v0, t_32, (int64_t)t_33, 90999619792);
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 83,104,97,100,111,119,0 } };
uint8_t t_36 = tn_find(t_34, ((tn_str *)&s_35)) >= 0;
if (t_36) {
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_7, 0)) tn_panic(1, 90999619792, t_37, l_7);
int64_t t_38 = ((int64_t *)d_7)[t_37];
((int64_t *)d_7)[t_37] = (t_38 | ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v12 & 63))));
}
} else {
if (v9) {
int32_t t_39 = v6.f0;
int32_t t_40 = v6.f1;
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 85,0 } };
int32_t t_42 = f__slot_glsl_text(v0, t_39, t_40, ((tn_str *)&s_41));
v13 = t_42;
int32_t t_43;
uint8_t t_44 = (v13 >= 0);
if (t_44) {
t_44 = (v13 < 8);
}
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
t_43 = v13;
break;
}
default: {
t_43 = (8 - 1);
break;
}
}
v10 = t_43;
} else {
continue;
}
}
int32_t t_46 = f__layout_before(v0, v5, v4);
v14 = t_46;
int32_t t_47;
uint8_t t_48 = (v14 < v3);
switch (t_48) {
case INT64_C(1):
{
t_47 = (-1);
break;
}
default: {
t_47 = v14;
break;
}
}
v15 = t_47;
tn_str * t_49;
uint8_t t_50 = (v15 < 0);
switch (t_50) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_51 = { 0, { 0 } };
t_49 = ((tn_str *)&s_51);
break;
}
default: {
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619799, t_52, l_8);
int32_t t_53 = ((int32_t *)d_8)[t_52];
int64_t t_54 = (int64_t)1;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619799, t_54, l_8);
int32_t t_55 = ((int32_t *)d_8)[t_54];
tn_str * t_56 = tn_slice(v0, t_53, (int64_t)t_55, 90999619799);
tn_str * t_57 = f__qualifiers(t_56);
t_49 = t_57;
break;
}
}
v16 = t_49;
uint8_t t_58 = v9;
if (t_58) {
static const struct { int32_t len; char d[7]; } s_59 = { 6, { 115,116,100,49,52,48,0 } };
uint8_t t_60 = tn_find(v16, ((tn_str *)&s_59)) >= 0;
t_58 = (!t_60);
}
uint8_t t_61 = t_58;
if (t_61) {
static const struct { int32_t len; char d[7]; } s_62 = { 6, { 115,116,100,52,51,48,0 } };
uint8_t t_63 = tn_find(v16, ((tn_str *)&s_62)) >= 0;
t_61 = (!t_63);
}
if (t_61) {
tn_str * t_64;
static const struct { int32_t len; char d[1]; } s_65 = { 0, { 0 } };
uint8_t t_66 = ((uint8_t)tn_streq(v16, ((tn_str *)&s_65)));
switch (t_66) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_67 = { 6, { 115,116,100,49,52,48,0 } };
t_64 = ((tn_str *)&s_67);
break;
}
default: {
static const struct { int32_t len; char d[9]; } s_68 = { 8, { 115,116,100,49,52,48,44,32,0 } };
tn_str * t_69 = tn_concat(((tn_str *)&s_68), v16);
t_64 = t_69;
break;
}
}
v16 = t_64;
}
int32_t t_70;
uint8_t t_71 = (v15 < 0);
switch (t_71) {
case INT64_C(1):
{
t_70 = v5;
break;
}
default: {
t_70 = v15;
break;
}
}
tn_str * t_72 = tn_slice(v0, v3, (int64_t)t_70, 90999619803);
v2 = tn_append_in(v2, own2, t_72, &sv0); own2 = 1;
static const struct { int32_t len; char d[8]; } s_73 = { 7, { 108,97,121,111,117,116,40,0 } };
v2 = tn_append_in(v2, own2, ((tn_str *)&s_73), &sv0); own2 = 1;
static const struct { int32_t len; char d[1]; } s_74 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v16, ((tn_str *)&s_74)))) {
static const struct { int32_t len; char d[3]; } s_75 = { 2, { 44,32,0 } };
v2 = tn_append_in(v2, own2, v16, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_75), &sv0); own2 = 1;
}
static const struct { int32_t len; char d[20]; } s_76 = { 19, { 115,101,116,32,61,32,48,44,32,98,105,110,100,105,110,103,32,61,32,0 } };
_Alignas(8) char b_77[72];
tn_str * t_78 = tn_str_int_at(b_77, v10);
static const struct { int32_t len; char d[3]; } s_79 = { 2, { 41,32,0 } };
v2 = tn_append_in(v2, own2, ((tn_str *)&s_76), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_78, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_79), &sv0); own2 = 1;
v3 = v5;
}
tn_release(m_9);
tn_side_exit(&sv0);
tn_str * t_80 = tn_slice(v0, v3, INT64_MAX, 90999619809);
v2 = tn_append(v2, own2, t_80); own2 = 1;
own2 = 0;
return v2;
}
static tn_str * f__without_main(tn_str * v0, tn_str * v1) {
tn_str * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int own2 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v2 = ((tn_str *)&s_1);
own2 = 0;
v3 = 0;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 109,97,105,110,0 } };
tn_arr * t_3 = f__places_glsl_text(v0, ((tn_str *)&s_2));
tn_arr * t_4 = t_3;
int32_t t_5 = t_4->len;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { 
v4 = ((int32_t *)t_4->p)[it_4];
int32_t t_6 = f__back_glsl_text(v0, v4);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 4, &t_7), 0)) tn_panic(217, 90999619818, 0, 0);
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 118,111,105,100,0 } };
uint8_t t_9 = f__is_glsl_text(v0, t_7, ((tn_str *)&s_8));
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_10), 0)) tn_panic(217, 90999619819, 0, 0);
int32_t t_11 = f__skip_glsl_text(v0, t_10);
v5 = t_11;
int32_t t_12 = v0->len;
uint8_t t_13 = (v5 < t_12);
if (t_13) {
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619820, t_14, v0->len);
int32_t t_15 = (uint8_t)v0->d[t_14];
t_13 = (t_15 == 40);
}
if (t_13) {
tn_str * t_16 = tn_slice(v0, v3, (int64_t)v4, 90999619821);
v2 = tn_append(v2, own2, t_16); own2 = 1;
v2 = tn_append(v2, own2, v1); own2 = 1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_17), 0)) tn_panic(217, 90999619823, 0, 0);
v3 = t_17;
}
}
}


if ((v3 == 0)) {
return v0;
}
tn_str * t_18 = tn_slice(v0, v3, INT64_MAX, 90999619828);
v2 = tn_append(v2, own2, t_18); own2 = 1;
own2 = 0;
return v2;
}
static tn_str * f_translated(tn_str * v0, tn_str * v1, uint8_t v2, tn_arr * v3) {
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_str * t_1 = f__plain_glsl_text(v0);
static const struct { int32_t len; char d[12]; } s_2 = { 11, { 103,108,95,86,101,114,116,101,120,73,68,0 } };
static const struct { int32_t len; char d[15]; } s_3 = { 14, { 103,108,95,86,101,114,116,101,120,73,110,100,101,120,0 } };
tn_str * t_4 = f__renamed_glsl_text(t_1, ((tn_str *)&s_2), ((tn_str *)&s_3));
static const struct { int32_t len; char d[14]; } s_5 = { 13, { 103,108,95,73,110,115,116,97,110,99,101,73,68,0 } };
static const struct { int32_t len; char d[17]; } s_6 = { 16, { 103,108,95,73,110,115,116,97,110,99,101,73,110,100,101,120,0 } };
tn_str * t_7 = f__renamed_glsl_text(t_4, ((tn_str *)&s_5), ((tn_str *)&s_6));
v4 = t_7;
tn_str * t_8 = f__one_by_one(v4);
tn_str * t_9 = f__bound_glsl_text(t_8, v3);
v5 = t_9;
static const struct { int32_t len; char d[36]; } s_10 = { 35, { 35,118,101,114,115,105,111,110,32,52,53,48,10,35,100,101,102,105,110,101,32,78,69,77,73,95,86,85,76,75,65,78,32,49,10,0 } };
v6 = ((tn_str *)&s_10);
tn_str * t_11 = tn_concat(v6, v1);
v6 = t_11;
if ((!v2)) {
tn_str * t_12 = tn_concat(v6, v5);
v6 = t_12;
return v6;
}
static const struct { int32_t len; char d[15]; } s_13 = { 14, { 110,101,109,105,95,117,115,101,114,95,109,97,105,110,0 } };
tn_str * t_14 = f__without_main(v5, ((tn_str *)&s_13));
v7 = t_14;
tn_str * t_15 = tn_concat(v6, v7);
v6 = t_15;
int32_t t_16 = v7->len;
int32_t t_17 = v5->len;
if ((t_16 != t_17)) {
static const struct { int32_t len; char d[99]; } s_18 = { 98, { 10,118,111,105,100,32,109,97,105,110,40,41,32,123,10,32,32,32,32,110,101,109,105,95,117,115,101,114,95,109,97,105,110,40,41,59,10,32,32,32,32,103,108,95,80,111,115,105,116,105,111,110,46,122,32,61,32,40,103,108,95,80,111,115,105,116,105,111,110,46,122,32,43,32,103,108,95,80,111,115,105,116,105,111,110,46,119,41,32,42,32,48,46,53,59,10,125,10,0 } };
tn_str * t_19 = tn_concat(v6, ((tn_str *)&s_18));
v6 = t_19;
}
return v6;
}
static inline int32_t f__location(tn_str * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int own1 = 0;
char *mark = tn_mark();
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
tn_str * t_2 = v0;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v2 = (uint8_t)t_2->d[it_2];
uint8_t t_4 = f__blank_glsl_text(v2);
if ((!t_4)) {
tn_str * t_5 = tn_chr(v2, 90999619854);
v1 = tn_append(v1, own1, t_5); own1 = 1;
}
}


static const struct { int32_t len; char d[10]; } s_6 = { 9, { 108,111,99,97,116,105,111,110,61,0 } };
uint8_t t_7 = tn_starts(v1, ((tn_str *)&s_6));
if ((!t_7)) {
int32_t t_8 = (-1);
tn_release(mark); return t_8;
}
v3 = 0;
int32_t t_9 = v1->len;
int32_t t_10 = t_9;
{
for (v4 = 9; v4 < t_10; v4++) { 
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 90999619859, t_11, v1->len);
int32_t t_12 = (uint8_t)v1->d[t_11];
uint8_t t_13 = (t_12 < 48);
if (!t_13) {
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 90999619859, t_14, v1->len);
int32_t t_15 = (uint8_t)v1->d[t_14];
t_13 = (t_15 > 57);
}
if (t_13) {
break;
}
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_16), 0)) tn_panic(217, 90999619860, 0, 0);
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 90999619860, t_17, v1->len);
int32_t t_18 = (uint8_t)v1->d[t_17];
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_16, t_18, &t_19), 0)) tn_panic(217, 90999619860, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(t_19, 48, &t_20), 0)) tn_panic(217, 90999619860, 0, 0);
int32_t t_21 = 1000 < t_20 ? 1000 : t_20;
v3 = t_21;
}

}

int32_t t_22 = v3;
tn_release(mark); return t_22;
}
static tn_str * f_scaled_bytes(tn_str * v0, int64_t v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
int32_t v5;
int64_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_str * v16;
tn_str * v17;
tn_str * v18;
int own3 = 0;
int own4 = 0;
if ((v1 == INT64_C(0))) {
return v0;
}
tn_str * t_1 = f__plain_glsl_text(v0);
v2 = t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
v3 = ((tn_str *)&s_2);
own3 = 0;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
v4 = ((tn_str *)&s_3);
own4 = 0;
v5 = 0;
v6 = ((int64_t)INT64_C(0));
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 108,97,121,111,117,116,0 } };
tn_arr * t_5 = f__places_glsl_text(v2, ((tn_str *)&s_4));
tn_arr * t_6 = t_5;
int32_t t_7 = t_6->len;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
for (int64_t it_6 = 0; it_6 < t_7; it_6++) { tn_release(m_8);
v7 = ((int32_t *)t_6->p)[it_6];
if ((v7 < v5)) {
continue;
}
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v7, 6, &t_9), 0)) tn_panic(217, 90999619876, 0, 0);
int32_t t_10 = f__skip_glsl_text(v2, t_9);
v8 = t_10;
int32_t t_11 = v2->len;
uint8_t t_12 = (v8 >= t_11);
if (!t_12) {
int64_t t_13 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 90999619877, t_13, v2->len);
int32_t t_14 = (uint8_t)v2->d[t_13];
t_12 = (t_14 != 40);
}
if (t_12) {
continue;
}
int32_t t_15 = f__byte_glsl_text(v2, v8, 41);
v9 = t_15;
if ((v9 < 0)) {
continue;
}
tn_str * t_16 = tn_slice(v2, (v8 + 1), (int64_t)v9, 90999619880);
int32_t t_17 = f__location(t_16);
v10 = t_17;
uint8_t t_18 = (v10 < 0);
if (!t_18) {
t_18 = (v10 > 31);
}
uint8_t t_19 = t_18;
if (!t_19) {
t_19 = ((v1 & ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v10 & 63)))) == INT64_C(0));
}
if (t_19) {
continue;
}
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_20), 0)) tn_panic(217, 90999619882, 0, 0);
int32_t t_21 = f__skip_glsl_text(v2, t_20);
v11 = t_21;
int32_t t_22 = f__name_end(v2, v11);
int32_t t_23; if (__builtin_expect(__builtin_sub_overflow(t_22, v11, &t_23), 0)) tn_panic(217, 90999619883, 0, 0);
uint8_t t_24 = (t_23 != 2);
if (!t_24) {
static const struct { int32_t len; char d[3]; } s_25 = { 2, { 105,110,0 } };
uint8_t t_26 = f__is_glsl_text(v2, v11, ((tn_str *)&s_25));
t_24 = (!t_26);
}
if (t_24) {
continue;
}
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_27), 0)) tn_panic(217, 90999619884, 0, 0);
int32_t t_28 = f__skip_glsl_text(v2, t_27);
v12 = t_28;
int32_t t_29 = f__name_end(v2, v12);
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(t_29, v12, &t_30), 0)) tn_panic(217, 90999619885, 0, 0);
uint8_t t_31 = (t_30 != 4);
if (!t_31) {
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 118,101,99,52,0 } };
uint8_t t_33 = f__is_glsl_text(v2, v12, ((tn_str *)&s_32));
t_31 = (!t_33);
}
if (t_31) {
continue;
}
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v12, 4, &t_34), 0)) tn_panic(217, 90999619886, 0, 0);
int32_t t_35 = f__skip_glsl_text(v2, t_34);
v13 = t_35;
int32_t t_36 = f__name_end(v2, v13);
v14 = t_36;
int32_t t_37 = f__skip_glsl_text(v2, v14);
v15 = t_37;
uint8_t t_38 = (v13 == v14);
if (!t_38) {
int32_t t_39 = v2->len;
t_38 = (v15 >= t_39);
}
uint8_t t_40 = t_38;
if (!t_40) {
int64_t t_41 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 90999619889, t_41, v2->len);
int32_t t_42 = (uint8_t)v2->d[t_41];
t_40 = (t_42 != 59);
}
if (t_40) {
continue;
}
tn_str * t_43 = tn_slice(v2, v13, (int64_t)v14, 90999619890);
v16 = t_43;
static const struct { int32_t len; char d[16]; } s_44 = { 15, { 78,69,77,73,95,85,66,52,95,83,67,65,76,69,95,0 } };
_Alignas(8) char b_45[72];
tn_str * t_46 = tn_str_int_at(b_45, v10);
tn_str * t_47 = tn_concat(((tn_str *)&s_44), t_46);
v17 = t_47;
tn_str * t_48 = tn_slice(v2, v5, (int64_t)v7, 90999619892);
v3 = tn_append_in(v3, own3, t_48, &sv0); own3 = 1;
static const struct { int32_t len; char d[19]; } s_49 = { 18, { 108,97,121,111,117,116,40,108,111,99,97,116,105,111,110,32,61,32,0 } };
_Alignas(8) char b_50[72];
tn_str * t_51 = tn_str_int_at(b_50, v10);
static const struct { int32_t len; char d[11]; } s_52 = { 10, { 41,32,105,110,32,118,101,99,52,32,0 } };
static const struct { int32_t len; char d[19]; } s_53 = { 18, { 95,110,101,109,105,95,117,110,111,114,109,59,10,118,101,99,52,32,0 } };
static const struct { int32_t len; char d[11]; } s_54 = { 10, { 59,10,35,100,101,102,105,110,101,32,0 } };
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 32,0 } };
static const struct { int32_t len; char d[4]; } s_56 = { 3, { 32,61,32,0 } };
static const struct { int32_t len; char d[22]; } s_57 = { 21, { 95,110,101,109,105,95,117,110,111,114,109,32,42,32,50,53,53,46,48,59,10,0 } };
v3 = tn_append_in(v3, own3, ((tn_str *)&s_49), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, t_51, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_52), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_53), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_54), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v17, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_55), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_56), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_57), &sv0); own3 = 1;
v5 = (v15 + 1);
if (((v6 & ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v10 & 63)))) == INT64_C(0))) {
static const struct { int32_t len; char d[8]; } s_58 = { 7, { 35,105,102,100,101,102,32,0 } };
static const struct { int32_t len; char d[6]; } s_59 = { 5, { 10,32,32,32,32,0 } };
static const struct { int32_t len; char d[9]; } s_60 = { 8, { 10,35,101,110,100,105,102,10,0 } };
v4 = tn_append_in(v4, own4, ((tn_str *)&s_58), &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, v17, &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, ((tn_str *)&s_59), &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, v17, &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, ((tn_str *)&s_60), &sv0); own4 = 1;
}
v6 = (v6 | ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v10 & 63))));
}
tn_release(m_8);
tn_side_exit(&sv0);
static const struct { int32_t len; char d[1]; } s_61 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_61)))) {
return v2;
}
tn_str * t_62 = tn_slice(v2, v5, INT64_MAX, 90999619899);
v3 = tn_append(v3, own3, t_62); own3 = 1;
own3 = 0;
static const struct { int32_t len; char d[14]; } s_63 = { 13, { 110,101,109,105,95,117,98,52,95,109,97,105,110,0 } };
tn_str * t_64 = f__without_main(v3, ((tn_str *)&s_63));
v18 = t_64;
int32_t t_65 = v18->len;
int32_t t_66 = v3->len;
if ((t_65 == t_66)) {
own3 = 0;
return v3;
}
static const struct { int32_t len; char d[16]; } s_67 = { 15, { 10,118,111,105,100,32,109,97,105,110,40,41,32,123,10,0 } };
static const struct { int32_t len; char d[24]; } s_68 = { 23, { 32,32,32,32,110,101,109,105,95,117,98,52,95,109,97,105,110,40,41,59,10,125,10,0 } };
tn_str * t_69 = tn_concat_n((tn_str *[]){ v18, ((tn_str *)&s_67), v4, ((tn_str *)&s_68) }, 4);
return t_69;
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
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4) { return x_nemi_gpu_row(v0, v1, v2, v3, v4->p); }
static inline int64_t f__bytes_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f__floats_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f__make_floats(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); char b4[64]; char *s4 = tn_cstr_at(v4, b4, 4); char b5[64]; char *s5 = tn_cstr_at(v5, b5, 5); char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); char b7[64]; char *s7 = tn_cstr_at(v7, b7, 7); char b8[64]; char *s8 = tn_cstr_at(v8, b8, 8); return x_nemi_gpu_shader(v0, v1, v2->p, s3, s4, s5, s6, s7, s8); }
static tn_str * f__text_gpu(void * v0, int32_t v1) { return tn_from_cstr(x_nemi_gpu_text(v0, v1)); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline int64_t f_address(void * v0) { return x_nemi_gpu_address(v0); }
static void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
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
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(3, 8, 92073361524);
((int64_t *)t_2->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_2->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_2->p)[2] = v2;
void * t_3 = f_nothing_gpu();
int64_t t_4 = f_make_gpu(t_1, 0, INT64_C(0), t_2, t_3, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 92073361524, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); return t_5;
}
static inline int32_t f_create_bytes(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int32_t t_1 = v2->len;
v5 = ((int64_t)((int64_t)t_1));
void * t_2 = v0->f0;
tn_arr * t_3 = tn_arr_new(3, 8, 92073361529);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v5;
int64_t t_4 = f_make_of(t_2, 0, INT64_C(0), t_3, v2, v5, v4);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 92073361529, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); return t_5;
}
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int32_t t_1 = v2->len;
v5 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
void * t_2 = v0->f0;
tn_arr * t_3 = tn_arr_new(3, 8, 92073361534);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v5;
int64_t t_4 = f__make_words(t_2, 0, INT64_C(0), t_3, v2, v5, v4);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 92073361534, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); return t_5;
}
static inline int32_t f_create_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int32_t t_1 = v2->len;
v5 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
void * t_2 = v0->f0;
tn_arr * t_3 = tn_arr_new(3, 8, 92073361539);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v5;
int64_t t_4 = f__make_floats(t_2, 0, INT64_C(0), t_3, v2, v5, v4);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 92073361539, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); return t_5;
}
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 5, ((int64_t)v1), INT64_C(0));
}
static void f_update_bytes(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361548, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__bytes_gpu(t_3, 1, ((int64_t)v1), v4, v2, v3);
}
static void f_update_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361553, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__words_gpu(t_3, 1, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
}
static void f_update_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361558, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__floats_gpu(t_3, 1, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
}
static inline uint8_t f_update_shared(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361564, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__bytes_gpu(t_3, 2, ((int64_t)v1), v4, v2, v3);
return (t_4 != INT64_C(0));
}
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361569, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__words_gpu(t_3, 3, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
return (t_4 != INT64_C(0));
}
static inline uint8_t f_copy_storage(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(3, 8, 92073361574);
((int64_t *)t_2->p)[0] = v3;
((int64_t *)t_2->p)[1] = v4;
((int64_t *)t_2->p)[2] = v5;
int64_t t_3 = f_row_gpu(t_1, 4, ((int64_t)v1), ((int64_t)v2), t_2);
uint8_t t_4 = (t_3 != INT64_C(0));
tn_release(mark); return t_4;
}
static E_c6174886 f_buffer_info(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_new(3, 8, 92073361578);
((int64_t *)t_1->p)[0] = INT64_C(0);
((int64_t *)t_1->p)[1] = INT64_C(0);
((int64_t *)t_1->p)[2] = INT64_C(0);
v2 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_answer_gpu(t_2, 6, ((int64_t)v1), INT64_C(0), v2, INT64_C(24));
if ((t_3 == INT64_C(0))) {
E_c6174886 t_4 = ((E_c6174886){ .tag = 1 });
tn_release(mark); return t_4;
}
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361580, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361580, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361580, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
E_c6174886 t_11 = ((E_c6174886){ .tag = 0, .v0_0 = ((S_gpu_BufferInfo){ .f0 = t_6, .f1 = t_8, .f2 = (t_10 != INT64_C(0)) }) });
tn_release(mark); return t_11;
}
static inline uint8_t f_fits_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
S_gpu_BufferInfo v3;
if ((v1 == 0)) {
return 0;
}
E_c6174886 t_1 = f_buffer_info(v0, v1);
E_c6174886 t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v3 = t_2.v0_0;
uint8_t t_3 = v3.f2;
uint8_t t_4 = t_3;
if (t_4) {
int64_t t_5 = v3.f0;
t_4 = (t_5 >= v2);
}
return t_4;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return 0;
}
static tn_arr * f_buffer_stats(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_arr_fill(11, &(int64_t){ INT64_C(0) }, 8, 92073361593);
v2 = t_1;
tn_arr * t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 7, ((int64_t)v1), INT64_C(0), v2, INT64_C(88));
uint8_t t_5 = (t_4 != INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
t_2 = v2;
break;
}
default: {
tn_arr * t_6 = tn_arr_new(0, 8, 92073361594);
t_2 = t_6;
break;
}
}
return t_2;
}
static inline int64_t f_buffer_address(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 8, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3) {
char *mark = tn_mark();
void * t_1 = v0->f0;
int64_t t_2 = f_address(v1);
tn_arr * t_3 = tn_arr_new(1, 8, 92073361609);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v2));
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_1, 9, t_2, t_3, t_4, INT64_C(0), v3);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361609, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); return t_6;
}
static S_gpu_ComputeDesc * f_compute_desc(tn_str * v0, tn_str * v1, tn_str * v2) {
S_gpu_ComputeDesc * t_1 = tn_alloc(sizeof(S_gpu_ComputeDesc));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = 0;
t_1->f4 = 64;
t_1->f5 = 1;
t_1->f6 = 8;
t_1->f7 = 19;
t_1->f8 = 0;
t_1->f9 = 0;
t_1->f10 = 0;
t_1->f11 = 0;
t_1->f12 = 0;
t_1->f13 = 0;
return t_1;
}
static inline int32_t f_create_compute(S_gpu_Gpu * v0, S_gpu_ComputeDesc * v1) {
tn_arr * v2;
char *mark = tn_mark();
int32_t t_1 = v1->f3;
int32_t t_2 = v1->f4;
int32_t t_3 = v1->f5;
int32_t t_4 = v1->f6;
int32_t t_5 = v1->f7;
int32_t t_6 = v1->f8;
uint8_t t_7 = v1->f9;
int64_t t_8 = f_yes_gpu(t_7);
int32_t t_9 = v1->f10;
int32_t t_10 = v1->f11;
uint8_t t_11 = v1->f12;
int64_t t_12 = f_yes_gpu(t_11);
uint8_t t_13 = v1->f13;
int64_t t_14 = f_yes_gpu(t_13);
tn_arr * t_15 = tn_arr_new(11, 8, 92073361635);
((int64_t *)t_15->p)[0] = ((int64_t)t_1);
((int64_t *)t_15->p)[1] = ((int64_t)t_2);
((int64_t *)t_15->p)[2] = ((int64_t)t_3);
((int64_t *)t_15->p)[3] = ((int64_t)t_4);
((int64_t *)t_15->p)[4] = ((int64_t)t_5);
((int64_t *)t_15->p)[5] = ((int64_t)t_6);
((int64_t *)t_15->p)[6] = t_8;
((int64_t *)t_15->p)[7] = ((int64_t)t_9);
((int64_t *)t_15->p)[8] = ((int64_t)t_10);
((int64_t *)t_15->p)[9] = t_12;
((int64_t *)t_15->p)[10] = t_14;
v2 = t_15;
void * t_16 = v0->f0;
tn_str * t_17 = v1->f2;
tn_str * t_18 = v1->f0;
tn_str * t_19 = v1->f1;
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_22 = { 0, { 0 } };
int64_t t_23 = f_sources_gpu(t_16, 10, v2, t_17, t_18, t_19, ((tn_str *)&s_20), ((tn_str *)&s_21), ((tn_str *)&s_22));
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 92073361636, t_23, 4);
int32_t t_24 = ((int32_t)t_23);
tn_release(mark); return t_24;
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
static inline uint8_t f_compute_geometry(S_gpu_Gpu * v0, int32_t v1, int32_t v2, uint8_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v3);
int64_t t_3 = f_pair_gpu(((int64_t)v1), t_2);
int64_t t_4 = f_ask_gpu(t_1, 14, t_3, ((int64_t)v2));
return (t_4 != INT64_C(0));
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
static void f_compute_floats(S_gpu_Gpu * v0, tn_arr * v1) {
void * t_1 = v0->f0;
int32_t t_2 = v1->len;
int64_t t_3 = f_float_uniforms(t_1, 17, 0, v1, (INT64_C(4) * ((int64_t)((int64_t)t_2))));
}
static inline uint8_t f_dispatch(S_gpu_Gpu * v0, int64_t v1, int64_t v2) {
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
static inline uint8_t f_run_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, tn_arr * v3, int64_t v4, int64_t v5) {
int32_t v6;
uint8_t v7;
uint8_t t_1 = f_begin_compute(v0, v1);
if ((!t_1)) {
return 0;
}
int32_t t_2 = v2->len;
int32_t t_3 = t_2;
int64_t l_4 = v2->len; void *d_4 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_3; v6++) { 
int32_t t_5 = ((int32_t *)d_4)[(int64_t)v6];
f_compute_buffer(v0, v6, t_5);
}
} else {
for (v6 = 0; v6 < t_3; v6++) { 
int64_t t_6 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 92073361689, t_6, l_4);
int32_t t_7 = ((int32_t *)d_4)[t_6];
f_compute_buffer(v0, v6, t_7);
}

}

int32_t t_8 = v3->len;
if ((t_8 > 0)) {
f_compute_words(v0, v3);
}
uint8_t t_9 = f_dispatch(v0, v4, v5);
v7 = t_9;
f_end_compute(v0);
return v7;
}
static inline uint8_t f_readable_gpu(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 21, ((int64_t)v1), ((int64_t)v2));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_use_buffers(S_gpu_Gpu * v0, tn_arr * v1) {
void * t_1 = v0->f0;
int32_t t_2 = v1->len;
int32_t t_3 = v1->len;
int64_t t_4 = f__words_gpu(t_1, 22, ((int64_t)t_2), INT64_C(0), v1, (INT64_C(4) * ((int64_t)((int64_t)t_3))));
return (t_4 != INT64_C(0));
}
static inline uint8_t f_now(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
int32_t t_2 = v2->len;
int64_t t_3 = f__words_gpu(t_1, 23, ((int64_t)v1), INT64_C(0), v2, (INT64_C(4) * ((int64_t)((int64_t)t_2))));
return (t_3 != INT64_C(0));
}
static inline uint8_t f_now_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
int32_t t_2 = v2->len;
int64_t t_3 = f__floats_gpu(t_1, 23, ((int64_t)v1), INT64_C(0), v2, (INT64_C(4) * ((int64_t)((int64_t)t_2))));
return (t_3 != INT64_C(0));
}
static inline int64_t f_read_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), v3);
int64_t t_3 = f_ask_gpu(t_1, 24, t_2, v2);
return t_3;
}
static inline int64_t f_read_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 25, ((int64_t)v1), t_2);
return t_3;
}
static inline int64_t f_read_color(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 26, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline int64_t f_read_depth(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 27, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline int64_t f_read_pixel(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 28, ((int64_t)v1), t_2);
return t_3;
}
static inline int64_t f_read_depth_pixel(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 29, ((int64_t)v1), t_2);
return t_3;
}
static inline int64_t f_read_capture(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 30, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline int64_t f_capture_frame(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 31, INT64_C(0), INT64_C(0));
return t_2;
}
static inline int64_t f_ready_gpu(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 32, v1, INT64_C(0));
return t_2;
}
static inline S_gpu_Reading f_reading(S_gpu_Gpu * v0, int64_t v1) {
tn_arr * v2;
int64_t v3;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_new(4, 8, 92073361770);
((int64_t *)t_1->p)[0] = INT64_C(0);
((int64_t *)t_1->p)[1] = INT64_C(0);
((int64_t *)t_1->p)[2] = INT64_C(0);
((int64_t *)t_1->p)[3] = INT64_C(0);
v2 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_answer_gpu(t_2, 32, v1, INT64_C(0), v2, INT64_C(32));
v3 = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361772, t_5, 4);
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 92073361772, t_7, 4);
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 92073361772, t_9, 4);
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
S_gpu_Reading t_12 = ((S_gpu_Reading){ .f0 = v3, .f1 = ((int32_t)t_5), .f2 = ((int32_t)t_7), .f3 = ((int32_t)t_9), .f4 = t_11 });
tn_release(mark); return t_12;
}
static tn_arr * f_take_gpu(S_gpu_Gpu * v0, int64_t v1) {
tn_arr * v2;
int64_t t_1 = f_ready_gpu(v0, v1);
int64_t t_2 = INT64_C(0);
int64_t t_3 = t_2 > t_1 ? t_2 : t_1;
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 92073361776, t_3, 4);
tn_arr * t_4 = tn_arr_fill(((int32_t)t_3), &(uint8_t){ 0 }, 1, 92073361776);
v2 = t_4;
void * t_5 = v0->f0;
int32_t t_6 = v2->len;
int64_t t_7 = f__bytes_gpu(t_5, 33, v1, INT64_C(0), v2, ((int64_t)t_6));
return v2;
}
static tn_arr * f_take_words(S_gpu_Gpu * v0, int64_t v1) {
tn_arr * v2;
int64_t t_1 = f_ready_gpu(v0, v1);
int64_t t_2 = INT64_C(0);
int64_t t_3 = t_2 > t_1 ? t_2 : t_1;
int64_t t_4 = INT64_C(4);
int64_t t_5 = (t_3 / t_4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361782, t_5, 4);
tn_arr * t_6 = tn_arr_fill(((int32_t)t_5), &(uint32_t){ INT64_C(0) }, 4, 92073361782);
v2 = t_6;
void * t_7 = v0->f0;
int32_t t_8 = v2->len;
int64_t t_9 = f__words_gpu(t_7, 33, v1, INT64_C(0), v2, (INT64_C(4) * ((int64_t)((int64_t)t_8))));
return v2;
}
static tn_arr * f_take_floats(S_gpu_Gpu * v0, int64_t v1) {
tn_arr * v2;
int64_t t_1 = f_ready_gpu(v0, v1);
int64_t t_2 = INT64_C(0);
int64_t t_3 = t_2 > t_1 ? t_2 : t_1;
int64_t t_4 = INT64_C(4);
int64_t t_5 = (t_3 / t_4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361788, t_5, 4);
tn_arr * t_6 = tn_arr_fill(((int32_t)t_5), &(float){ (0.0f) }, 4, 92073361788);
v2 = t_6;
void * t_7 = v0->f0;
int32_t t_8 = v2->len;
int64_t t_9 = f__floats_gpu(t_7, 33, v1, INT64_C(0), v2, (INT64_C(4) * ((int64_t)((int64_t)t_8))));
return v2;
}
static inline uint8_t f_take_into(S_gpu_Gpu * v0, int64_t v1, tn_arr * v2) {
int64_t v3;
uint8_t v4;
int32_t t_1 = v2->len;
v3 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
int64_t t_2 = f_ready_gpu(v0, v1);
v4 = (t_2 >= v3);
void * t_3 = v0->f0;
int64_t t_4;
uint8_t t_5 = v4;
switch (t_5) {
case INT64_C(1):
{
t_4 = v3;
break;
}
default: {
t_4 = INT64_C(0);
break;
}
}
int64_t t_6 = f__words_gpu(t_3, 33, v1, INT64_C(0), v2, t_4);
return v4;
}
static void f_drop(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 33, v1, INT64_C(0));
}
static void f_begin_frame(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 34, ((int64_t)v1), ((int64_t)v2));
}
static inline uint8_t f_begin_offscreen(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 35, INT64_C(0), INT64_C(0));
return (t_2 != INT64_C(0));
}
static void f_end_frame(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 36, INT64_C(0), INT64_C(0));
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
static inline int64_t f_done_fence(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(4), INT64_C(0));
return t_2;
}
static inline uint8_t f_dispatched(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(5), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(6), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline float f_gpu_frame_ms(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(7), INT64_C(0));
float t_3 = f_number_gpu(t_2);
return t_3;
}
static inline int32_t f_width_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(8), INT64_C(0));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 92073361854, t_2, 4);
return ((int32_t)t_2);
}
static inline int32_t f_height_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(9), INT64_C(0));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 92073361858, t_2, 4);
return ((int32_t)t_2);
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
static tn_str * f_name_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
tn_str * t_2 = f__text_gpu(t_1, 40);
return t_2;
}
static tn_str * f_last_error(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
tn_str * t_2 = f__text_gpu(t_1, 41);
return t_2;
}
static inline uint8_t f_wait_idle(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 42, INT64_C(0), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_wait_submitted(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 42, INT64_C(1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_wait_resources(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 42, INT64_C(2), INT64_C(0));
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
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 92073361960, t_2, 4);
return ((int32_t)t_2);
}
static void f_end_retirement(S_gpu_Gpu * v0, int64_t v1, uint8_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v2);
int64_t t_3 = f_ask_gpu(t_1, 45, v1, t_2);
}
static inline uint8_t f_time_frame(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 46, v1, INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_begin_scope(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 47, v1, INT64_C(0));
return (t_2 != INT64_C(0));
}
static void f_end_scope(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 48, INT64_C(0), INT64_C(0));
}
static tn_arr * f_take_times(S_gpu_Gpu * v0, uint8_t v1) {
tn_arr * v2;
tn_arr * v3;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_gpu_Time), 92073361984);
v2 = t_1;
tn_arr * t_2 = tn_arr_fill(3, &(int64_t){ INT64_C(0) }, 8, 92073361985);
v3 = t_2;
for (;;) { 
void * t_3 = v0->f0;
int64_t t_4 = f_yes_gpu(v1);
int64_t t_5 = f_answer_gpu(t_3, 49, t_4, INT64_C(0), v3, INT64_C(24));
if (!(t_5 != INT64_C(0))) break;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 92073361987, t_6, v3->len);
int64_t t_7 = ((int64_t *)v3->p)[t_6];
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 92073361987, t_8, v3->len);
int64_t t_9 = ((int64_t *)v3->p)[t_8];
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 92073361987, t_10, v3->len);
int64_t t_11 = ((int64_t *)v3->p)[t_10];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, sizeof(S_gpu_Time));
((S_gpu_Time *)v2->p)[v2->len++] = ((S_gpu_Time){ .f0 = t_7, .f1 = (((double)t_9) * (1e-6)), .f2 = (t_11 != INT64_C(0)) });
}


return v2;
}
static void f_switch_to(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 50, ((int64_t)v1), v2);
}
static inline uint8_t f_reserve_gpu_budget(tn_arr * v0, int64_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616275, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616275, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
v3 = (t_2 + t_4);
int64_t t_5;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616276, t_6, v0->len);
int64_t t_7 = ((int64_t *)v0->p)[t_6];
uint8_t t_8 = (t_7 != INT64_C(0));
switch (t_8) {
case INT64_C(1):
{
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616276, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
int64_t t_11 = v2 < t_10 ? v2 : t_10;
t_5 = t_11;
break;
}
default: {
t_5 = v2;
break;
}
}
v4 = t_5;
uint8_t t_12 = (v1 <= INT64_C(0));
if (!t_12) {
t_12 = (v3 > v4);
}
uint8_t t_13 = t_12;
if (!t_13) {
t_13 = (v1 > (v4 - v3));
}
if (t_13) {
int64_t t_14 = (int64_t)4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616278, t_14, v0->len);
int64_t t_15 = ((int64_t *)v0->p)[t_14];
((int64_t *)v0->p)[t_14] = (t_15 + INT64_C(1));
return 0;
}
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616281, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
((int64_t *)v0->p)[t_16] = (t_17 + v1);
int64_t t_18 = (int64_t)3;
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616282, t_19, v0->len);
int64_t t_20 = ((int64_t *)v0->p)[t_19];
int64_t t_21 = (v3 + v1);
int64_t t_22 = t_21 > t_20 ? t_21 : t_20;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616282, t_18, v0->len);
((int64_t *)v0->p)[t_18] = t_22;
return 1;
}
static inline uint8_t f_retire(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
uint8_t t_1 = (v2 <= INT64_C(0));
if (!t_1) {
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616288, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
t_1 = (v2 > t_3);
}
if (t_1) {
return 1;
}
if ((v3 != INT64_C(0))) {
int64_t t_4 = (int64_t)5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616290, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 74507616290, t_5, 4);
v4 = ((int32_t)t_5);
for (;;) { 
uint8_t t_6 = (v4 > 0);
if (t_6) {
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_7), 0)) tn_panic(217, 74507616291, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 2, &t_8), 0)) tn_panic(217, 74507616291, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 74507616291, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
t_6 = (t_10 > v3);
}
if (!t_6) break;
v4 = (v4 - 1);
}


uint8_t t_11 = (v4 > 0);
if (t_11) {
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_12), 0)) tn_panic(217, 74507616292, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(t_12, 2, &t_13), 0)) tn_panic(217, 74507616292, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 74507616292, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
t_11 = (t_15 == v3);
}
if (t_11) {
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_16), 0)) tn_panic(217, 74507616293, 0, 0);
int64_t t_17 = ((int64_t)t_16 - (int64_t)1);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 74507616293, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
((int64_t *)v1->p)[t_17] = (t_18 + v2);
} else {
int64_t t_19 = (int64_t)5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616295, t_19, v0->len);
int64_t t_20 = ((int64_t *)v0->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 74507616295, t_20, 4);
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(2, ((int32_t)t_20), &t_21), 0)) tn_panic(217, 74507616295, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 2, &t_22), 0)) tn_panic(217, 74507616295, 0, 0);
int32_t t_23 = v1->len;
if ((t_22 > t_23)) {
return 0;
}
int64_t t_24 = (int64_t)5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616296, t_24, v0->len);
int64_t t_25 = ((int64_t *)v0->p)[t_24];
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 74507616296, t_25, 4);
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_25), v4, &t_26), 0)) tn_panic(217, 74507616296, 0, 0);
int32_t t_27 = t_26;
int64_t l_28 = v0->len; void *d_28 = v0->p;
int64_t l_29 = v1->len; void *d_29 = v1->p;
{
for (v5 = 0; v5 < t_27; v5++) { 
int64_t t_30 = (int64_t)5;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_28, 0)) tn_panic(1, 74507616297, t_30, l_28);
int64_t t_31 = ((int64_t *)d_28)[t_30];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 74507616297, t_31, 4);
int32_t t_32; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_31), v5, &t_32), 0)) tn_panic(217, 74507616297, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(2, t_32, &t_33), 0)) tn_panic(217, 74507616297, 0, 0);
v6 = t_33;
int64_t t_34 = (int64_t)v6;
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(v6, 2, &t_35), 0)) tn_panic(217, 74507616298, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_29, 0)) tn_panic(1, 74507616298, t_36, l_29);
int64_t t_37 = ((int64_t *)d_29)[t_36];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_29, 0)) tn_panic(1, 74507616298, t_34, l_29);
((int64_t *)d_29)[t_34] = t_37;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_38), 0)) tn_panic(217, 74507616299, 0, 0);
int64_t t_39 = (int64_t)t_38;
int32_t t_40; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_40), 0)) tn_panic(217, 74507616299, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_29, 0)) tn_panic(1, 74507616299, t_41, l_29);
int64_t t_42 = ((int64_t *)d_29)[t_41];
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_29, 0)) tn_panic(1, 74507616299, t_39, l_29);
((int64_t *)d_29)[t_39] = t_42;
}

}

int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_43), 0)) tn_panic(217, 74507616301, 0, 0);
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 74507616301, t_44, v1->len);
((int64_t *)v1->p)[t_44] = v3;
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_45), 0)) tn_panic(217, 74507616302, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_45, 1, &t_46), 0)) tn_panic(217, 74507616302, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 74507616302, t_47, v1->len);
((int64_t *)v1->p)[t_47] = v2;
int64_t t_48 = (int64_t)5;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616303, t_48, v0->len);
int64_t t_49 = ((int64_t *)v0->p)[t_48];
((int64_t *)v0->p)[t_48] = (t_49 + INT64_C(1));
}
int64_t t_50 = (int64_t)2;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616305, t_50, v0->len);
int64_t t_51 = ((int64_t *)v0->p)[t_50];
((int64_t *)v0->p)[t_50] = (t_51 + v2);
}
int64_t t_52 = (int64_t)1;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616307, t_52, v0->len);
int64_t t_53 = ((int64_t *)v0->p)[t_52];
((int64_t *)v0->p)[t_52] = (t_53 - v2);
return 1;
}
static void f_collect_gpu_budget(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int64_t t_1 = (int64_t)5;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616313, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 74507616313, t_2, 4);
v3 = ((int32_t)t_2);
v4 = 0;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
for (;;) { 
uint8_t t_5 = (v4 < v3);
if (t_5) {
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_6), 0)) tn_panic(217, 74507616315, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 74507616315, t_7, l_4);
int64_t t_8 = ((int64_t *)d_4)[t_7];
t_5 = (t_8 != INT64_C(9223372036854775807));
}
uint8_t t_9 = t_5;
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_10), 0)) tn_panic(217, 74507616315, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 74507616315, t_11, l_4);
int64_t t_12 = ((int64_t *)d_4)[t_11];
t_9 = (t_12 <= v2);
}
if (!t_9) break;
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 74507616316, t_13, l_3);
int64_t t_14 = ((int64_t *)d_3)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_15), 0)) tn_panic(217, 74507616316, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 74507616316, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_4, 0)) tn_panic(1, 74507616316, t_17, l_4);
int64_t t_18 = ((int64_t *)d_4)[t_17];
((int64_t *)d_3)[t_13] = (t_14 - t_18);
v4 = (v4 + 1);
}


if ((v4 == 0)) {
return;
}
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_19), 0)) tn_panic(217, 74507616320, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(2, v3, &t_20), 0)) tn_panic(217, 74507616320, 0, 0);
int32_t t_21 = t_20;
int64_t l_22 = v1->len; void *d_22 = v1->p;
int64_t t_23 = 2;
int64_t t_24 = v4;
int64_t t_25 = t_23 * t_24;
int64_t t_26 = INT64_C(0) - t_25;
if (__builtin_expect_with_probability(__builtin_expect(t_25 == (int32_t)t_25 && tn_fits_int(t_26, t_19, t_21) && tn_fits(t_26, t_19, t_21, l_22) && tn_fits(INT64_C(0), t_19, t_21, l_22), 1), 1, 1.0)) {
for (v5 = t_19; v5 < t_21; v5++) { 
int64_t t_27 = ((int64_t)v5 - ((int64_t)2 * (int64_t)v4));
int64_t t_28 = ((int64_t *)d_22)[(int64_t)v5];
((int64_t *)d_22)[t_27] = t_28;
}
} else {
for (v5 = t_19; v5 < t_21; v5++) { 
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_29), 0)) tn_panic(217, 74507616320, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v5, t_29, &t_30), 0)) tn_panic(217, 74507616320, 0, 0);
int64_t t_31 = (int64_t)t_30;
int64_t t_32 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_22, 0)) tn_panic(1, 74507616320, t_32, l_22);
int64_t t_33 = ((int64_t *)d_22)[t_32];
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_22, 0)) tn_panic(1, 74507616320, t_31, l_22);
((int64_t *)d_22)[t_31] = t_33;
}

}

int64_t t_34 = (int64_t)5;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616321, t_34, v0->len);
((int64_t *)v0->p)[t_34] = (((int64_t)v3) - ((int64_t)v4));
}
static inline int32_t f_background(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5) {
int32_t v6;
int32_t t_1 = f__background(v0, v1, v2, v3, v4, v5);
v6 = t_1;
int64_t t_2 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616347, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
((int64_t *)v0->p)[t_2] = (t_3 + INT64_C(1));
return v6;
}
static inline int32_t f__background(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5) {
uint8_t t_1 = (v1 <= INT64_C(0));
if (!t_1) {
t_1 = (v2 <= INT64_C(0));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v2 <= v3);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v4 <= INT64_C(0));
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v4 > INT64_C(65536));
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v5 <= INT64_C(0));
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v5 > INT64_C(524288));
}
if (t_6) {
return 1;
}
int64_t t_7 = (int64_t)5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616353, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
uint8_t t_9 = (v1 < t_8);
if (!t_9) {
int64_t t_10 = (int64_t)6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616353, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
t_9 = (v2 < t_11);
}
if (t_9) {
return 1;
}
int64_t t_12 = (int64_t)6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616354, t_12, v0->len);
int64_t t_13 = ((int64_t *)v0->p)[t_12];
uint8_t t_14 = (t_13 != INT64_C(0));
if (t_14) {
int64_t t_15 = (int64_t)6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616354, t_15, v0->len);
int64_t t_16 = ((int64_t *)v0->p)[t_15];
t_14 = (v3 < t_16);
}
if (t_14) {
return 2;
}
int64_t t_17 = (int64_t)5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616355, t_17, v0->len);
int64_t t_18 = ((int64_t *)v0->p)[t_17];
uint8_t t_19 = (t_18 != INT64_C(0));
if (t_19) {
int64_t t_20 = (int64_t)5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616355, t_20, v0->len);
int64_t t_21 = ((int64_t *)v0->p)[t_20];
t_19 = ((v1 - t_21) < INT64_C(8));
}
if (t_19) {
return 3;
}
int64_t t_22 = (int64_t)7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616356, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
uint8_t t_24 = (t_23 == INT64_C(0));
if (!t_24) {
int64_t t_25 = (int64_t)7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616356, t_25, v0->len);
int64_t t_26 = ((int64_t *)v0->p)[t_25];
t_24 = ((v1 - t_26) >= INT64_C(128));
}
if (t_24) {
int64_t t_27 = (int64_t)7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616357, t_27, v0->len);
((int64_t *)v0->p)[t_27] = v1;
int64_t t_28 = (int64_t)8;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616358, t_28, v0->len);
((int64_t *)v0->p)[t_28] = INT64_C(0);
}
int64_t t_29 = (int64_t)8;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616360, t_29, v0->len);
int64_t t_30 = ((int64_t *)v0->p)[t_29];
if ((t_30 >= INT64_C(16))) {
return 4;
}
int64_t t_31 = (int64_t)8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616361, t_31, v0->len);
int64_t t_32 = ((int64_t *)v0->p)[t_31];
((int64_t *)v0->p)[t_31] = (t_32 + INT64_C(1));
int64_t t_33 = (int64_t)5;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616362, t_33, v0->len);
((int64_t *)v0->p)[t_33] = v1;
int64_t t_34 = (int64_t)6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616363, t_34, v0->len);
((int64_t *)v0->p)[t_34] = v2;
return 0;
}
static inline int32_t f_picture_gpu_budget(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, int64_t v7) {
int32_t v8;
uint8_t t_1 = (v1 <= INT64_C(0));
if (!t_1) {
t_1 = (v2 <= INT64_C(0));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v2 <= v3);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v4 <= INT64_C(0));
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v5 <= INT64_C(0));
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v6 <= INT64_C(0));
}
uint8_t t_6 = t_5;
if (!t_6) {
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616385, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
t_6 = (v1 < t_8);
}
uint8_t t_9 = t_6;
if (!t_9) {
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616385, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
t_9 = (v2 < t_11);
}
if (t_9) {
return 1;
}
uint8_t t_12;
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616386, t_13, v0->len);
int64_t t_14 = ((int64_t *)v0->p)[t_13];
uint8_t t_15 = (v1 == t_14);
switch (t_15) {
case INT64_C(1):
{
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616386, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
t_12 = (v2 != t_17);
break;
}
default: {
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616386, t_18, v0->len);
int64_t t_19 = ((int64_t *)v0->p)[t_18];
t_12 = (v2 <= t_19);
break;
}
}
if (t_12) {
return 1;
}
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616387, t_20, v0->len);
int64_t t_21 = ((int64_t *)v0->p)[t_20];
if ((v1 != t_21)) {
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616388, t_22, v0->len);
((int64_t *)v0->p)[t_22] = v1;
int64_t t_23 = (int64_t)1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616389, t_23, v0->len);
((int64_t *)v0->p)[t_23] = v2;
int64_t l_24 = v0->len; void *d_24 = v0->p;
int64_t t_25 = 2;
int64_t t_26 = INT64_C(0) + t_25;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_26, 0, 4, l_24), 1), 1, 1.0)) {
for (v8 = 0; v8 < 4; v8++) { 
int64_t t_27 = ((int64_t)2 + (int64_t)v8);
((int64_t *)d_24)[t_27] = INT64_C(0);
}
} else {
for (v8 = 0; v8 < 4; v8++) { 
int64_t t_28 = ((int64_t)2 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_24, 0)) tn_panic(1, 74507616390, t_28, l_24);
((int64_t *)d_24)[t_28] = INT64_C(0);
}

}

}
int64_t t_29 = (int64_t)2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616392, t_29, v0->len);
int64_t t_30 = ((int64_t *)v0->p)[t_29];
uint8_t t_31 = (v4 > (INT64_C(16) - t_30));
if (!t_31) {
int64_t t_32 = ((int64_t)2 + (int64_t)1);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616392, t_32, v0->len);
int64_t t_33 = ((int64_t *)v0->p)[t_32];
t_31 = (v5 > (INT64_C(1024) - t_33));
}
uint8_t t_34 = t_31;
if (!t_34) {
int64_t t_35 = ((int64_t)2 + (int64_t)2);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616392, t_35, v0->len);
int64_t t_36 = ((int64_t *)v0->p)[t_35];
t_34 = (v6 > (INT64_C(262144) - t_36));
}
uint8_t t_37 = t_34;
if (!t_37) {
int64_t t_38 = ((int64_t)2 + (int64_t)3);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616392, t_38, v0->len);
int64_t t_39 = ((int64_t *)v0->p)[t_38];
t_37 = (v7 > (INT64_C(131072) - t_39));
}
if (t_37) {
return 2;
}
int64_t t_40 = (int64_t)2;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616393, t_40, v0->len);
int64_t t_41 = ((int64_t *)v0->p)[t_40];
((int64_t *)v0->p)[t_40] = (t_41 + v4);
int64_t t_42 = ((int64_t)2 + (int64_t)1);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616394, t_42, v0->len);
int64_t t_43 = ((int64_t *)v0->p)[t_42];
((int64_t *)v0->p)[t_42] = (t_43 + v5);
int64_t t_44 = ((int64_t)2 + (int64_t)2);
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616395, t_44, v0->len);
int64_t t_45 = ((int64_t *)v0->p)[t_44];
((int64_t *)v0->p)[t_44] = (t_45 + v6);
int64_t t_46 = ((int64_t)2 + (int64_t)3);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 74507616396, t_46, v0->len);
int64_t t_47 = ((int64_t *)v0->p)[t_46];
((int64_t *)v0->p)[t_46] = (t_47 + v7);
return 0;
}
static void f__buffers_gpu_check(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
S_gpu_BufferInfo v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 114,111,111,109,0 } };
int32_t t_2 = f_create_buffer(v0, 2, INT64_C(4096), (1 + 4), ((tn_str *)&s_1));
v2 = t_2;
tn_arr * t_3 = tn_arr_new(4, 1, 59626225674);
((tn_u8 *)t_3->p)[0] = 1;
((tn_u8 *)t_3->p)[1] = 2;
((tn_u8 *)t_3->p)[2] = 3;
((tn_u8 *)t_3->p)[3] = 250;
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 98,121,116,101,115,0 } };
int32_t t_5 = f_create_bytes(v0, 0, t_3, 0, ((tn_str *)&s_4));
v3 = t_5;
tn_arr * t_6 = tn_arr_new(2, 4, 59626225675);
((uint32_t *)t_6->p)[0] = INT64_C(7);
((uint32_t *)t_6->p)[1] = INT64_C(4000000000);
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 119,111,114,100,115,0 } };
int32_t t_8 = f_create_words(v0, 1, t_6, (1 + 2), ((tn_str *)&s_7));
tn_arr * t_9 = tn_arr_new(2, 4, 59626225676);
((float *)t_9->p)[0] = (0.5f);
((float *)t_9->p)[1] = (-2.0f);
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 102,108,111,97,116,115,0 } };
int32_t t_11 = f_create_floats(v0, 3, t_9, 0, ((tn_str *)&s_10));
tn_arr * t_12 = tn_arr_new(3, 1, 59626225677);
((tn_u8 *)t_12->p)[0] = 9;
((tn_u8 *)t_12->p)[1] = 8;
((tn_u8 *)t_12->p)[2] = 7;
f_update_bytes(v0, v2, t_12, INT64_C(2), INT64_C(16));
tn_arr * t_13 = tn_arr_new(2, 4, 59626225678);
((uint32_t *)t_13->p)[0] = INT64_C(5);
((uint32_t *)t_13->p)[1] = INT64_C(6);
f_update_words(v0, v2, t_13, INT64_C(2), INT64_C(20));
tn_arr * t_14 = tn_arr_new(1, 4, 59626225679);
((float *)t_14->p)[0] = (1.5f);
f_update_floats(v0, v2, t_14, INT64_C(1), INT64_C(24));
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 115,104,97,114,101,100,32,0 } };
tn_arr * t_16 = tn_arr_new(2, 1, 59626225680);
((tn_u8 *)t_16->p)[0] = 1;
((tn_u8 *)t_16->p)[1] = 2;
uint8_t t_17 = f_update_shared(v0, v2, t_16, INT64_C(2), INT64_C(3));
tn_str * t_18 = tn_str_bool(t_17);
static const struct { int32_t len; char d[10]; } s_19 = { 9, { 32,115,116,111,114,97,103,101,32,0 } };
tn_arr * t_20 = tn_arr_new(1, 4, 59626225680);
((uint32_t *)t_20->p)[0] = INT64_C(1);
uint8_t t_21 = f_update_storage(v0, v2, t_20, INT64_C(1), INT64_C(4));
tn_str * t_22 = tn_str_bool(t_21);
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 32,99,111,112,121,32,0 } };
uint8_t t_24 = f_copy_storage(v0, v2, v3, INT64_C(100), INT64_C(8), INT64_C(12));
tn_str * t_25 = tn_str_bool(t_24);
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_15), t_18, ((tn_str *)&s_19), t_22, ((tn_str *)&s_23), t_25 }, 6);
tn_str * t_27 = tn_keep_ks(t_26, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_27;
E_c6174886 t_28 = f_buffer_info(v0, v2);
E_c6174886 t_29 = t_28;
switch (t_29.tag) {
case INT64_C(0):
{
v4 = t_29.v0_0;
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 105,110,102,111,32,0 } };
int64_t t_31 = v4.f0;
_Alignas(8) char b_32[72];
tn_str * t_33 = tn_str_int_at(b_32, t_31);
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 32,0 } };
int64_t t_35 = v4.f1;
_Alignas(8) char b_36[72];
tn_str * t_37 = tn_str_int_at(b_36, t_35);
static const struct { int32_t len; char d[2]; } s_38 = { 1, { 32,0 } };
uint8_t t_39 = v4.f2;
tn_str * t_40 = tn_str_bool(t_39);
tn_str * t_41 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_30), t_33, ((tn_str *)&s_34), t_37, ((tn_str *)&s_38), t_40 }, 6);
tn_str * t_42 = tn_keep_ks(t_41, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_42;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[6]; } s_43 = { 5, { 102,105,116,115,32,0 } };
uint8_t t_44 = f_fits_gpu(v0, v2, INT64_C(4096));
tn_str * t_45 = tn_str_bool(t_44);
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 32,0 } };
uint8_t t_47 = f_fits_gpu(v0, v2, INT64_C(5000));
tn_str * t_48 = tn_str_bool(t_47);
static const struct { int32_t len; char d[2]; } s_49 = { 1, { 32,0 } };
uint8_t t_50 = f_fits_gpu(v0, 0, INT64_C(1));
tn_str * t_51 = tn_str_bool(t_50);
static const struct { int32_t len; char d[8]; } s_52 = { 7, { 32,115,116,97,116,115,32,0 } };
tn_arr * t_53 = f_buffer_stats(v0, v2);
tn_arr *x_54 = t_53;
int64_t n_54 = x_54->len;
int64_t *p_54 = x_54->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_54 = tn_arr_new(n_54, 8, 59626225682);
#else
tn_arr *t_54 = tn_arr_new(n_54, 4, 59626225682);
#endif
tn_str * *o_54 = t_54->p;
struct c_mesh_reduce_234 c_mesh_reduce_234 = { p_54, o_54 };
if (tn_par(w_mesh_reduce_223, &c_mesh_reduce_234, sizeof c_mesh_reduce_234, n_54, 84, 0)) {
} else {
for (int64_t i_54 = 0; i_54 < n_54; i_54++) {
v5 = p_54[i_54];
tn_str * t_55 = tn_str_int(v5);
o_54[i_54] = t_55;
}
}
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 32,0 } };
tn_str * t_57 = tn_join(t_54, ((tn_str *)&s_56));
static const struct { int32_t len; char d[10]; } s_58 = { 9, { 32,97,100,100,114,101,115,115,32,0 } };
int64_t t_59 = f_buffer_address(v0, v2);
_Alignas(8) char b_60[72];
tn_str * t_61 = tn_str_int_at(b_60, t_59);
tn_str * t_62 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_43), t_45, ((tn_str *)&s_46), t_48, ((tn_str *)&s_49), t_51, ((tn_str *)&s_52), t_57, ((tn_str *)&s_58), t_61 }, 10);
tn_str * t_63 = tn_keep_ks(t_62, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_63;
static const struct { int32_t len; char d[10]; } s_64 = { 9, { 114,101,97,100,97,98,108,101,32,0 } };
uint8_t t_65 = f_readable_gpu(v0, v2, 0);
tn_str * t_66 = tn_str_bool(t_65);
static const struct { int32_t len; char d[2]; } s_67 = { 1, { 32,0 } };
uint8_t t_68 = f_readable_gpu(v0, v2, 1);
tn_str * t_69 = tn_str_bool(t_68);
static const struct { int32_t len; char d[2]; } s_70 = { 1, { 32,0 } };
uint8_t t_71 = f_readable_gpu(v0, v2, 2);
tn_str * t_72 = tn_str_bool(t_71);
tn_str * t_73 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_64), t_66, ((tn_str *)&s_67), t_69, ((tn_str *)&s_70), t_72 }, 6);
tn_str * t_74 = tn_keep_ks(t_73, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_74;
f_destroy_buffer(v0, v3);
}
static void f__compute(S_gpu_Gpu * v0, void * v1, tn_arr * v2) {
int32_t v3;
S_gpu_ComputeDesc * v4;
int32_t v5;
uint8_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(3, 4, 59626225688);
((int32_t *)t_1->p)[0] = 0;
((int32_t *)t_1->p)[1] = 1;
((int32_t *)t_1->p)[2] = 2;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4);
v3 = ((int32_t *)t_2->p)[it_2];
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 107,101,114,110,101,108,32,0 } };
_Alignas(8) char b_6[72];
tn_str * t_7 = tn_str_int_at(b_6, v3);
tn_str * t_8 = tn_concat(((tn_str *)&s_5), t_7);
int32_t t_9 = f_create_kernel(v0, v1, v3, t_8);
}
tn_release(m_4);

static const struct { int32_t len; char d[11]; } s_10 = { 10, { 109,101,116,97,108,32,116,101,120,116,0 } };
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 103,108,115,108,32,116,101,120,116,0 } };
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 116,101,120,116,115,0 } };
S_gpu_ComputeDesc * t_13 = f_compute_desc(((tn_str *)&s_10), ((tn_str *)&s_11), ((tn_str *)&s_12));
v4 = t_13;
v4->f3 = 2;
v4->f4 = 8;
v4->f5 = 4;
v4->f6 = 12;
v4->f7 = 9;
v4->f8 = 1024;
v4->f9 = 1;
v4->f10 = 7;
v4->f11 = 3;
v4->f12 = 1;
v4->f13 = 1;
int32_t t_14 = f_create_compute(v0, v4);
v5 = t_14;
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 114,117,110,32,0 } };
tn_arr * t_16 = tn_arr_new(2, 4, 59626225702);
((int32_t *)t_16->p)[0] = 11;
((int32_t *)t_16->p)[1] = 12;
tn_arr * t_17 = tn_arr_new(3, 4, 59626225702);
((uint32_t *)t_17->p)[0] = INT64_C(1);
((uint32_t *)t_17->p)[1] = INT64_C(2);
((uint32_t *)t_17->p)[2] = INT64_C(3);
uint8_t t_18 = f_run_gpu(v0, v5, t_16, t_17, INT64_C(640), INT64_C(2));
tn_str * t_19 = tn_str_bool(t_18);
tn_str * t_20 = tn_concat(((tn_str *)&s_15), t_19);
tn_str * t_21 = tn_keep_ks(t_20, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_21;
uint8_t t_22 = f_begin_compute(v0, v5);
if (t_22) {
uint8_t t_23 = f_compute_geometry(v0, 3, 14, 1);
uint8_t t_24 = t_23;
if (t_24) {
uint8_t t_25 = f_compute_image(v0, 1, 16);
t_24 = t_25;
}
v6 = t_24;
f_compute_texture(v0, 2, 15);
tn_arr * t_26 = tn_arr_new(2, 4, 59626225706);
((float *)t_26->p)[0] = (0.25f);
((float *)t_26->p)[1] = (4.0f);
f_compute_floats(v0, t_26);
static const struct { int32_t len; char d[7]; } s_27 = { 6, { 98,111,117,110,100,32,0 } };
tn_str * t_28 = tn_str_bool(v6);
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 32,117,115,101,100,32,0 } };
tn_arr * t_30 = tn_arr_new(2, 4, 59626225707);
((uint32_t *)t_30->p)[0] = INT64_C(21);
((uint32_t *)t_30->p)[1] = INT64_C(22);
uint8_t t_31 = f_use_buffers(v0, t_30);
tn_str * t_32 = tn_str_bool(t_31);
static const struct { int32_t len; char d[8]; } s_33 = { 7, { 32,97,99,99,101,108,32,0 } };
uint8_t t_34 = f_bind_accel(v0, 0, 31);
tn_str * t_35 = tn_str_bool(t_34);
static const struct { int32_t len; char d[8]; } s_36 = { 7, { 32,116,97,98,108,101,32,0 } };
uint8_t t_37 = f_bind_table(v0, 32);
tn_str * t_38 = tn_str_bool(t_37);
static const struct { int32_t len; char d[11]; } s_39 = { 10, { 32,105,110,100,105,114,101,99,116,32,0 } };
uint8_t t_40 = f_dispatch_indirect(v0, 13, INT64_C(256));
tn_str * t_41 = tn_str_bool(t_40);
tn_str * t_42 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_27), t_28, ((tn_str *)&s_29), t_32, ((tn_str *)&s_33), t_35, ((tn_str *)&s_36), t_38, ((tn_str *)&s_39), t_41 }, 10);
tn_str * t_43 = tn_keep_ks(t_42, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_43;
f_end_compute(v0);
}
f_destroy_compute(v0, v5);
}
static void f__reads_gpu_check(S_gpu_Gpu * v0, tn_arr * v1) {
tn_arr * v2;
tn_arr * v3;
tn_arr * v4;
int64_t v5;
int64_t v6;
S_gpu_Reading v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(2, 4, 59626225714);
((uint32_t *)t_1->p)[0] = INT64_C(0);
((uint32_t *)t_1->p)[1] = INT64_C(0);
v2 = t_1;
tn_arr * t_2 = tn_arr_new(1, 4, 59626225715);
((float *)t_2->p)[0] = (0.0f);
v3 = t_2;
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 110,111,119,32,0 } };
uint8_t t_4 = f_now(v0, 41, v2);
tn_str * t_5 = tn_str_bool(t_4);
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 32,0 } };
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 59626225716, t_7, v2->len);
int64_t t_8 = ((uint32_t *)v2->p)[t_7];
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, t_8);
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 32,0 } };
int64_t t_12 = (int64_t)1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 59626225716, t_12, v2->len);
int64_t t_13 = ((uint32_t *)v2->p)[t_12];
_Alignas(8) char b_14[72];
tn_str * t_15 = tn_str_int_at(b_14, t_13);
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 32,0 } };
uint8_t t_17 = f_now_floats(v0, 42, v3);
tn_str * t_18 = tn_str_bool(t_17);
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), t_5, ((tn_str *)&s_6), t_10, ((tn_str *)&s_11), t_15, ((tn_str *)&s_16), t_18 }, 8);
tn_str * t_20 = tn_keep_ks(t_19, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_20;
int64_t t_21 = f_read_buffer(v0, 43, INT64_C(64), INT64_C(8));
int64_t t_22 = f_read_texture(v0, 44, 2, 3);
int64_t t_23 = f_read_color(v0, 45);
int64_t t_24 = f_read_depth(v0, 46);
int64_t t_25 = f_read_pixel(v0, 47, 5, 6);
int64_t t_26 = f_read_depth_pixel(v0, 0, 7, 8);
int64_t t_27 = f_read_capture(v0, 48);
int64_t t_28 = f_capture_frame(v0);
tn_arr * t_29 = tn_arr_new(8, 8, 59626225717);
((int64_t *)t_29->p)[0] = t_21;
((int64_t *)t_29->p)[1] = t_22;
((int64_t *)t_29->p)[2] = t_23;
((int64_t *)t_29->p)[3] = t_24;
((int64_t *)t_29->p)[4] = t_25;
((int64_t *)t_29->p)[5] = t_26;
((int64_t *)t_29->p)[6] = t_27;
((int64_t *)t_29->p)[7] = t_28;
v4 = t_29;
static const struct { int32_t len; char d[9]; } s_30 = { 8, { 119,97,105,116,105,110,103,32,0 } };
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v4->len, 0)) tn_panic(1, 59626225718, t_31, v4->len);
int64_t t_32 = ((int64_t *)v4->p)[t_31];
int64_t t_33 = f_ready_gpu(v0, t_32);
_Alignas(8) char b_34[72];
tn_str * t_35 = tn_str_int_at(b_34, t_33);
tn_str * t_36 = tn_concat(((tn_str *)&s_30), t_35);
tn_str * t_37 = tn_keep_ks(t_36, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_37;
f_begin_frame(v0, 320, 200);
static const struct { int32_t len; char d[7]; } s_38 = { 6, { 119,111,114,100,115,32,0 } };
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v4->len, 0)) tn_panic(1, 59626225720, t_39, v4->len);
int64_t t_40 = ((int64_t *)v4->p)[t_39];
tn_arr * t_41 = f_take_words(v0, t_40);
tn_arr *x_42 = t_41;
int64_t n_42 = x_42->len;
uint32_t *p_42 = x_42->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_42 = tn_arr_new(n_42, 8, 59626225720);
#else
tn_arr *t_42 = tn_arr_new(n_42, 4, 59626225720);
#endif
tn_str * *o_42 = t_42->p;
struct c_mesh_reduce_235 c_mesh_reduce_235 = { p_42, o_42 };
if (tn_par(w_mesh_reduce_224, &c_mesh_reduce_235, sizeof c_mesh_reduce_235, n_42, 84, 0)) {
} else {
for (int64_t i_42 = 0; i_42 < n_42; i_42++) {
v5 = p_42[i_42];
tn_str * t_43 = tn_str_int(v5);
o_42[i_42] = t_43;
}
}
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 32,0 } };
tn_str * t_45 = tn_join(t_42, ((tn_str *)&s_44));
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 32,116,104,101,110,32,0 } };
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v4->len, 0)) tn_panic(1, 59626225720, t_47, v4->len);
int64_t t_48 = ((int64_t *)v4->p)[t_47];
int64_t t_49 = f_ready_gpu(v0, t_48);
_Alignas(8) char b_50[72];
tn_str * t_51 = tn_str_int_at(b_50, t_49);
tn_str * t_52 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_38), t_45, ((tn_str *)&s_46), t_51 }, 4);
tn_str * t_53 = tn_keep_ks(t_52, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_53;
tn_arr * t_54 = tn_arr_slice(v4, 1, INT64_MAX, 8, 59626225721);
tn_arr * t_55 = t_54;
for (int64_t it_55 = 0; it_55 < t_55->len; it_55++) { 
v6 = ((int64_t *)t_55->p)[it_55];
S_gpu_Reading t_56 = f_reading(v0, v6);
v7 = t_56;
int64_t t_57 = v7.f0;
_Alignas(8) char b_58[72];
tn_str * t_59 = tn_str_int_at(b_58, t_57);
static const struct { int32_t len; char d[8]; } s_60 = { 7, { 32,98,121,116,101,115,32,0 } };
int32_t t_61 = v7.f1;
_Alignas(8) char b_62[72];
tn_str * t_63 = tn_str_int_at(b_62, t_61);
static const struct { int32_t len; char d[2]; } s_64 = { 1, { 120,0 } };
int32_t t_65 = v7.f2;
_Alignas(8) char b_66[72];
tn_str * t_67 = tn_str_int_at(b_66, t_65);
static const struct { int32_t len; char d[9]; } s_68 = { 8, { 32,102,111,114,109,97,116,32,0 } };
int32_t t_69 = v7.f3;
_Alignas(8) char b_70[72];
tn_str * t_71 = tn_str_int_at(b_70, t_69);
static const struct { int32_t len; char d[8]; } s_72 = { 7, { 32,102,114,97,109,101,32,0 } };
int64_t t_73 = v7.f4;
_Alignas(8) char b_74[72];
tn_str * t_75 = tn_str_int_at(b_74, t_73);
tn_str * t_76 = tn_concat_n((tn_str *[]){ t_59, ((tn_str *)&s_60), t_63, ((tn_str *)&s_64), t_67, ((tn_str *)&s_68), t_71, ((tn_str *)&s_72), t_75 }, 9);
tn_str * t_77 = tn_keep_ks(t_76, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_77;
}


static const struct { int32_t len; char d[7]; } s_78 = { 6, { 98,121,116,101,115,32,0 } };
int64_t t_79 = (int64_t)4;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v4->len, 0)) tn_panic(1, 59626225725, t_79, v4->len);
int64_t t_80 = ((int64_t *)v4->p)[t_79];
tn_arr * t_81 = f_take_gpu(v0, t_80);
tn_arr *x_82 = t_81;
int64_t n_82 = x_82->len;
tn_u8 *p_82 = x_82->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_82 = tn_arr_new(n_82, 8, 59626225725);
#else
tn_arr *t_82 = tn_arr_new(n_82, 4, 59626225725);
#endif
tn_str * *o_82 = t_82->p;
struct c_mesh_reduce_236 c_mesh_reduce_236 = { p_82, o_82 };
if (tn_par(w_mesh_reduce_225, &c_mesh_reduce_236, sizeof c_mesh_reduce_236, n_82, 84, 0)) {
} else {
for (int64_t i_82 = 0; i_82 < n_82; i_82++) {
v8 = p_82[i_82];
tn_str * t_83 = tn_str_int(v8);
o_82[i_82] = t_83;
}
}
static const struct { int32_t len; char d[2]; } s_84 = { 1, { 32,0 } };
tn_str * t_85 = tn_join(t_82, ((tn_str *)&s_84));
static const struct { int32_t len; char d[8]; } s_86 = { 7, { 32,100,101,112,116,104,32,0 } };
int64_t t_87 = (int64_t)5;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v4->len, 0)) tn_panic(1, 59626225725, t_87, v4->len);
int64_t t_88 = ((int64_t *)v4->p)[t_87];
tn_arr * t_89 = f_take_floats(v0, t_88);
int64_t t_90 = (int64_t)0;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 59626225725, t_90, t_89->len);
float t_91 = ((float *)t_89->p)[t_90];
tn_str * t_92 = tn_str_f32(t_91);
tn_str * t_93 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_78), t_85, ((tn_str *)&s_86), t_92 }, 4);
tn_str * t_94 = tn_keep_ks(t_93, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_94;
int64_t t_95 = (int64_t)1;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v4->len, 0)) tn_panic(1, 59626225726, t_95, v4->len);
int64_t t_96 = ((int64_t *)v4->p)[t_95];
f_drop(v0, t_96);
static const struct { int32_t len; char d[9]; } s_97 = { 8, { 100,114,111,112,112,101,100,32,0 } };
int64_t t_98 = (int64_t)1;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v4->len, 0)) tn_panic(1, 59626225727, t_98, v4->len);
int64_t t_99 = ((int64_t *)v4->p)[t_98];
int64_t t_100 = f_ready_gpu(v0, t_99);
_Alignas(8) char b_101[72];
tn_str * t_102 = tn_str_int_at(b_101, t_100);
static const struct { int32_t len; char d[8]; } s_103 = { 7, { 32,110,101,118,101,114,32,0 } };
int64_t t_104 = f_ready_gpu(v0, INT64_C(999));
_Alignas(8) char b_105[72];
tn_str * t_106 = tn_str_int_at(b_105, t_104);
tn_str * t_107 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_97), t_102, ((tn_str *)&s_103), t_106 }, 4);
tn_str * t_108 = tn_keep_ks(t_107, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_108;
f_end_frame(v0);
}
static void f__device(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
tn_str * v3;
int32_t v4;
tn_str * v5;
int64_t v6;
uint8_t v7;
S_gpu_Time v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_range(0, (25 + 1), 59626225732);
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(t_1->len, 8, 59626225732);
#else
tn_arr *t_2 = tn_arr_new(t_1->len, 4, 59626225732);
#endif
t_2->len = 0;
for (int64_t i_2 = 0; i_2 < t_1->len; i_2++) {
v2 = ((int32_t *)t_1->p)[i_2];
tn_str * t_3;
uint8_t t_4 = f_can_with(v0, v2, 1, 2);
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 49,0 } };
t_3 = ((tn_str *)&s_6);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 48,0 } };
t_3 = ((tn_str *)&s_7);
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow(t_2, 8);
#else
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow(t_2, 4);
#endif
((tn_str * *)t_2->p)[t_2->len++] = t_3;

}
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
tn_str * t_9 = tn_join(t_2, ((tn_str *)&s_8));
v3 = t_9;
tn_arr * t_10 = tn_range(0, (14 + 1), 59626225733);
#if __SIZEOF_POINTER__ == 8
tn_arr *t_11 = tn_arr_new(t_10->len, 8, 59626225733);
#else
tn_arr *t_11 = tn_arr_new(t_10->len, 4, 59626225733);
#endif
t_11->len = 0;
for (int64_t i_11 = 0; i_11 < t_10->len; i_11++) {
v4 = ((int32_t *)t_10->p)[i_11];
int64_t t_12 = f_fact_gpu(v0, v4);
tn_str * t_13 = tn_str_int(t_12);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow(t_11, 8);
#else
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow(t_11, 4);
#endif
((tn_str * *)t_11->p)[t_11->len++] = t_13;

}
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 32,0 } };
tn_str * t_15 = tn_join(t_11, ((tn_str *)&s_14));
v5 = t_15;
tn_str * t_16 = f_name_gpu(v0);
static const struct { int32_t len; char d[3]; } s_17 = { 2, { 58,32,0 } };
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 32,0 } };
uint8_t t_19 = f_can_gpu(v0, 0);
tn_str * t_20 = tn_str_bool(t_19);
static const struct { int32_t len; char d[8]; } s_21 = { 7, { 32,102,97,99,116,115,32,0 } };
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 32,101,114,114,111,114,32,0 } };
tn_str * t_23 = f_last_error(v0);
tn_str * t_24 = tn_concat_n((tn_str *[]){ t_16, ((tn_str *)&s_17), v3, ((tn_str *)&s_18), t_20, ((tn_str *)&s_21), v5, ((tn_str *)&s_22), t_23 }, 9);
tn_str * t_25 = tn_keep_ks(t_24, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_25;
static const struct { int32_t len; char d[11]; } s_26 = { 10, { 111,102,102,115,99,114,101,101,110,32,0 } };
uint8_t t_27 = f_begin_offscreen(v0);
tn_str * t_28 = tn_str_bool(t_27);
static const struct { int32_t len; char d[10]; } s_29 = { 9, { 32,104,101,97,108,116,104,121,32,0 } };
uint8_t t_30 = f_healthy_gpu(v0);
tn_str * t_31 = tn_str_bool(t_30);
static const struct { int32_t len; char d[8]; } s_32 = { 7, { 32,102,114,97,109,101,32,0 } };
int64_t t_33 = f_frame_gpu(v0);
_Alignas(8) char b_34[72];
tn_str * t_35 = tn_str_int_at(b_34, t_33);
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 32,0 } };
int64_t t_37 = f_done_frame(v0);
_Alignas(8) char b_38[72];
tn_str * t_39 = tn_str_int_at(b_38, t_37);
static const struct { int32_t len; char d[8]; } s_40 = { 7, { 32,102,101,110,99,101,32,0 } };
int64_t t_41 = f_fence_gpu(v0);
_Alignas(8) char b_42[72];
tn_str * t_43 = tn_str_int_at(b_42, t_41);
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 32,0 } };
int64_t t_45 = f_done_fence(v0);
_Alignas(8) char b_46[72];
tn_str * t_47 = tn_str_int_at(b_46, t_45);
tn_str * t_48 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_26), t_28, ((tn_str *)&s_29), t_31, ((tn_str *)&s_32), t_35, ((tn_str *)&s_36), t_39, ((tn_str *)&s_40), t_43, ((tn_str *)&s_44), t_47 }, 12);
tn_str * t_49 = tn_keep_ks(t_48, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_49;
static const struct { int32_t len; char d[12]; } s_50 = { 11, { 100,105,115,112,97,116,99,104,101,100,32,0 } };
uint8_t t_51 = f_dispatched(v0);
tn_str * t_52 = tn_str_bool(t_51);
static const struct { int32_t len; char d[9]; } s_53 = { 8, { 32,115,104,97,114,101,100,32,0 } };
uint8_t t_54 = f_can_update_shared(v0);
tn_str * t_55 = tn_str_bool(t_54);
static const struct { int32_t len; char d[5]; } s_56 = { 4, { 32,109,115,32,0 } };
float t_57 = f_gpu_frame_ms(v0);
tn_str * t_58 = tn_str_f32(t_57);
static const struct { int32_t len; char d[7]; } s_59 = { 6, { 32,115,105,122,101,32,0 } };
int32_t t_60 = f_width_gpu(v0);
_Alignas(8) char b_61[72];
tn_str * t_62 = tn_str_int_at(b_61, t_60);
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 120,0 } };
int32_t t_64 = f_height_gpu(v0);
_Alignas(8) char b_65[72];
tn_str * t_66 = tn_str_int_at(b_65, t_64);
tn_str * t_67 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_50), t_52, ((tn_str *)&s_53), t_55, ((tn_str *)&s_56), t_58, ((tn_str *)&s_59), t_62, ((tn_str *)&s_63), t_66 }, 10);
tn_str * t_68 = tn_keep_ks(t_67, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_68;
static const struct { int32_t len; char d[7]; } s_69 = { 6, { 119,97,105,116,115,32,0 } };
uint8_t t_70 = f_wait_idle(v0);
tn_str * t_71 = tn_str_bool(t_70);
static const struct { int32_t len; char d[2]; } s_72 = { 1, { 32,0 } };
uint8_t t_73 = f_wait_submitted(v0);
tn_str * t_74 = tn_str_bool(t_73);
static const struct { int32_t len; char d[2]; } s_75 = { 1, { 32,0 } };
uint8_t t_76 = f_wait_resources(v0);
tn_str * t_77 = tn_str_bool(t_76);
tn_str * t_78 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_69), t_71, ((tn_str *)&s_72), t_74, ((tn_str *)&s_75), t_77 }, 6);
tn_str * t_79 = tn_keep_ks(t_78, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_79;
int64_t t_80 = f_begin_retirement(v0);
v6 = t_80;
static const struct { int32_t len; char d[6]; } s_81 = { 5, { 109,97,114,107,32,0 } };
_Alignas(8) char b_82[72];
tn_str * t_83 = tn_str_int_at(b_82, v6);
static const struct { int32_t len; char d[5]; } s_84 = { 4, { 32,105,115,32,0 } };
int32_t t_85 = f_retirement(v0, v6);
_Alignas(8) char b_86[72];
tn_str * t_87 = tn_str_int_at(b_86, t_85);
tn_str * t_88 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_81), t_83, ((tn_str *)&s_84), t_87 }, 4);
tn_str * t_89 = tn_keep_ks(t_88, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_89;
f_end_retirement(v0, v6, 0);
f_end_retirement(v0, v6, 1);
static const struct { int32_t len; char d[7]; } s_90 = { 6, { 116,105,109,101,115,32,0 } };
uint8_t t_91 = f_time_frame(v0, INT64_C(71));
tn_str * t_92 = tn_str_bool(t_91);
static const struct { int32_t len; char d[2]; } s_93 = { 1, { 32,0 } };
uint8_t t_94 = f_begin_scope(v0, INT64_C(72));
tn_str * t_95 = tn_str_bool(t_94);
tn_str * t_96 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_90), t_92, ((tn_str *)&s_93), t_95 }, 4);
tn_str * t_97 = tn_keep_ks(t_96, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_97;
f_end_scope(v0);
tn_arr * t_98 = tn_arr_new(2, 1, 59626225744);
((tn_u8 *)t_98->p)[0] = 1;
((tn_u8 *)t_98->p)[1] = 0;
tn_arr * t_99 = t_98;
tn_side sv0; tn_side_enter(&sv0);
char *m_100 = tn_mark();
for (int64_t it_99 = 0; it_99 < t_99->len; it_99++) { tn_release(m_100);
v7 = ((tn_u8 *)t_99->p)[it_99];
tn_arr * t_101 = f_take_times(v0, v7);
tn_arr * t_102 = t_101;
for (int64_t it_102 = 0; it_102 < t_102->len; it_102++) { 
v8 = ((S_gpu_Time *)t_102->p)[it_102];
static const struct { int32_t len; char d[6]; } s_103 = { 5, { 116,105,109,101,32,0 } };
int64_t t_104 = v8.f0;
_Alignas(8) char b_105[72];
tn_str * t_106 = tn_str_int_at(b_105, t_104);
static const struct { int32_t len; char d[2]; } s_107 = { 1, { 32,0 } };
double t_108 = v8.f1;
_Alignas(8) char b_109[72];
tn_str * t_110 = tn_str_float_at(b_109, t_108);
static const struct { int32_t len; char d[2]; } s_111 = { 1, { 32,0 } };
uint8_t t_112 = v8.f2;
tn_str * t_113 = tn_str_bool(t_112);
tn_str * t_114 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_103), t_106, ((tn_str *)&s_107), t_110, ((tn_str *)&s_111), t_113 }, 6);
tn_str * t_115 = tn_keep_ks(t_114, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v1->p)[v1->len++] = t_115;
}


}
tn_release(m_100);
tn_side_exit(&sv0);
int32_t t_116 = (5 + 1);
{
for (v9 = 0; v9 < t_116; v9++) { 
f_switch_to(v0, v9, INT64_C(1));
}

}

f_switch_to(v0, 4, INT64_C(-1));
}
static void f__textures(S_gpu_Gpu * v0, tn_arr * v1) {
S_gpu_draw_TextureDesc * v2;
int32_t v3;
S_gpu_draw_TextureDesc * v4;
S_gpu_draw_TextureDesc * v5;
S_gpu_draw_Region v6;
S_gpu_draw_TextureInfo v7;
int32_t v8;
S_gpu_draw_SamplerDesc * v9;
int32_t v10;
S_gpu_trace_TextureResource v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 116,97,114,103,101,116,0 } };
S_gpu_draw_TextureDesc * t_2 = f_texture_desc(4, 2, 0, ((1 + 4) + 32), ((tn_str *)&s_1));
v2 = t_2;
tn_arr * t_3 = tn_arr_new(0, 1, 59626225753);
int32_t t_4 = f_create_texture(v0, v2, t_3);
v3 = t_4;
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 98,108,111,99,107,115,0 } };
S_gpu_draw_TextureDesc * t_6 = f_texture_desc(8, 8, 6, 2, ((tn_str *)&s_5));
v4 = t_6;
tn_arr * t_7 = tn_arr_new(2, 4, 59626225755);
((int32_t *)t_7->p)[0] = 32;
((int32_t *)t_7->p)[1] = 8;
v4->f9 = t_7;
tn_arr * t_8 = tn_arr_fill(40, &(uint8_t){ 3 }, 1, 59626225756);
int32_t t_9 = f_create_texture(v0, v4, t_8);
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 99,117,98,101,0 } };
S_gpu_draw_TextureDesc * t_11 = f_texture_desc(16, 16, 2, (8 + 16), ((tn_str *)&s_10));
v5 = t_11;
v5->f4 = 5;
v5->f6 = 12;
v5->f5 = 1;
v5->f7 = 5;
v5->f8 = 1;
tn_arr * t_12 = tn_arr_new(0, 1, 59626225763);
int32_t t_13 = f_create_texture(v0, v5, t_12);
tn_arr * t_14 = tn_arr_new(8, 1, 59626225764);
((tn_u8 *)t_14->p)[0] = 1;
((tn_u8 *)t_14->p)[1] = 2;
((tn_u8 *)t_14->p)[2] = 3;
((tn_u8 *)t_14->p)[3] = 4;
((tn_u8 *)t_14->p)[4] = 5;
((tn_u8 *)t_14->p)[5] = 6;
((tn_u8 *)t_14->p)[6] = 7;
((tn_u8 *)t_14->p)[7] = 8;
f_update_texture(v0, v3, 1, 0, 2, 1, t_14, 8);
v6 = ((S_gpu_draw_Region){ .f0 = 1, .f1 = 2, .f2 = 3, .f3 = 4, .f4 = 5, .f5 = 1, .f6 = 2, .f7 = 1, .f8 = 4, .f9 = 8, .f10 = 1 });
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 114,101,103,105,111,110,32,0 } };
tn_arr * t_16 = tn_arr_new(8, 1, 59626225766);
((tn_u8 *)t_16->p)[0] = 1;
((tn_u8 *)t_16->p)[1] = 1;
((tn_u8 *)t_16->p)[2] = 1;
((tn_u8 *)t_16->p)[3] = 1;
((tn_u8 *)t_16->p)[4] = 2;
((tn_u8 *)t_16->p)[5] = 2;
((tn_u8 *)t_16->p)[6] = 2;
((tn_u8 *)t_16->p)[7] = 2;
uint8_t t_17 = f_update_region(v0, v3, v6, t_16);
tn_str * t_18 = tn_str_bool(t_17);
tn_str * t_19 = tn_concat(((tn_str *)&s_15), t_18);
tn_str * t_20 = tn_keep_ks(t_19, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_20;
E_5baa3b28 t_21 = f_texture_info(v0, v3);
E_5baa3b28 t_22 = t_21;
switch (t_22.tag) {
case INT64_C(0):
{
v7 = t_22.v0_0;
static const struct { int32_t len; char d[9]; } s_23 = { 8, { 116,101,120,116,117,114,101,32,0 } };
int32_t t_24 = v7.f0;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, t_24);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 120,0 } };
int32_t t_28 = v7.f1;
_Alignas(8) char b_29[72];
tn_str * t_30 = tn_str_int_at(b_29, t_28);
static const struct { int32_t len; char d[2]; } s_31 = { 1, { 32,0 } };
int32_t t_32 = v7.f2;
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, t_32);
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 32,0 } };
int32_t t_36 = v7.f3;
_Alignas(8) char b_37[72];
tn_str * t_38 = tn_str_int_at(b_37, t_36);
static const struct { int32_t len; char d[2]; } s_39 = { 1, { 32,0 } };
uint8_t t_40 = v7.f4;
tn_str * t_41 = tn_str_bool(t_40);
tn_str * t_42 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_23), t_26, ((tn_str *)&s_27), t_30, ((tn_str *)&s_31), t_34, ((tn_str *)&s_35), t_38, ((tn_str *)&s_39), t_41 }, 10);
tn_str * t_43 = tn_keep_ks(t_42, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_43;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[8]; } s_44 = { 7, { 99,111,112,105,101,115,32,0 } };
uint8_t t_45 = f_copy_to_texture(v0, 51, v3, 4, 2, INT64_C(256), INT64_C(512), 1, 8);
tn_str * t_46 = tn_str_bool(t_45);
static const struct { int32_t len; char d[2]; } s_47 = { 1, { 32,0 } };
uint8_t t_48 = f_copy_color(v0, 0, v3);
tn_str * t_49 = tn_str_bool(t_48);
static const struct { int32_t len; char d[2]; } s_50 = { 1, { 32,0 } };
uint8_t t_51 = f_copy_color_depth(v0, 52, 53, 54, 55);
tn_str * t_52 = tn_str_bool(t_51);
tn_str * t_53 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_44), t_46, ((tn_str *)&s_47), t_49, ((tn_str *)&s_50), t_52 }, 6);
tn_str * t_54 = tn_keep_ks(t_53, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_54;
int32_t t_55 = f_create_view(v0, v3, 1, 0, 1, 2, 3, 4);
v8 = t_55;
S_gpu_draw_SamplerDesc * t_56 = f_sampler_desc(1, 1, 2);
v9 = t_56;
v9->f9 = (8.0f);
v9->f8 = (-0.5f);
v9->f10 = 1;
v9->f11 = 4;
int32_t t_57 = f_create_sampler(v0, v9);
v10 = t_57;
static const struct { int32_t len; char d[6]; } s_58 = { 5, { 118,105,101,119,32,0 } };
_Alignas(8) char b_59[72];
tn_str * t_60 = tn_str_int_at(b_59, v8);
static const struct { int32_t len; char d[10]; } s_61 = { 9, { 32,115,97,109,112,108,101,114,32,0 } };
_Alignas(8) char b_62[72];
tn_str * t_63 = tn_str_int_at(b_62, v10);
static const struct { int32_t len; char d[8]; } s_64 = { 7, { 32,98,111,117,110,100,32,0 } };
uint8_t t_65 = f_set_view(v0, 3, v8, v10);
tn_str * t_66 = tn_str_bool(t_65);
tn_str * t_67 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_58), t_60, ((tn_str *)&s_61), t_63, ((tn_str *)&s_64), t_66 }, 6);
tn_str * t_68 = tn_keep_ks(t_67, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_68;
f_destroy_view(v0, v8);
f_destroy_sampler(v0, v10);
f_destroy_texture(v0, v3);
tn_arr * t_69 = f_textures(v0);
tn_arr * t_70 = t_69;
for (int64_t it_70 = 0; it_70 < t_70->len; it_70++) { 
v11 = ((S_gpu_trace_TextureResource *)t_70->p)[it_70];
static const struct { int32_t len; char d[10]; } s_71 = { 9, { 116,104,101,114,101,32,105,115,32,0 } };
int32_t t_72 = v11.f0;
_Alignas(8) char b_73[72];
tn_str * t_74 = tn_str_int_at(b_73, t_72);
static const struct { int32_t len; char d[2]; } s_75 = { 1, { 32,0 } };
int32_t t_76 = v11.f1;
_Alignas(8) char b_77[72];
tn_str * t_78 = tn_str_int_at(b_77, t_76);
static const struct { int32_t len; char d[2]; } s_79 = { 1, { 32,0 } };
int32_t t_80 = v11.f2;
_Alignas(8) char b_81[72];
tn_str * t_82 = tn_str_int_at(b_81, t_80);
static const struct { int32_t len; char d[2]; } s_83 = { 1, { 32,0 } };
int32_t t_84 = v11.f3;
_Alignas(8) char b_85[72];
tn_str * t_86 = tn_str_int_at(b_85, t_84);
static const struct { int32_t len; char d[2]; } s_87 = { 1, { 120,0 } };
int32_t t_88 = v11.f4;
_Alignas(8) char b_89[72];
tn_str * t_90 = tn_str_int_at(b_89, t_88);
static const struct { int32_t len; char d[2]; } s_91 = { 1, { 120,0 } };
int32_t t_92 = v11.f5;
_Alignas(8) char b_93[72];
tn_str * t_94 = tn_str_int_at(b_93, t_92);
static const struct { int32_t len; char d[2]; } s_95 = { 1, { 32,0 } };
int32_t t_96 = v11.f6;
_Alignas(8) char b_97[72];
tn_str * t_98 = tn_str_int_at(b_97, t_96);
static const struct { int32_t len; char d[2]; } s_99 = { 1, { 32,0 } };
int32_t t_100 = v11.f7;
_Alignas(8) char b_101[72];
tn_str * t_102 = tn_str_int_at(b_101, t_100);
static const struct { int32_t len; char d[2]; } s_103 = { 1, { 32,0 } };
int32_t t_104 = v11.f8;
_Alignas(8) char b_105[72];
tn_str * t_106 = tn_str_int_at(b_105, t_104);
static const struct { int32_t len; char d[2]; } s_107 = { 1, { 32,0 } };
uint8_t t_108 = v11.f9;
tn_str * t_109 = tn_str_bool(t_108);
static const struct { int32_t len; char d[2]; } s_110 = { 1, { 32,0 } };
uint8_t t_111 = v11.f10;
tn_str * t_112 = tn_str_bool(t_111);
static const struct { int32_t len; char d[2]; } s_113 = { 1, { 32,0 } };
int64_t t_114 = v11.f11;
_Alignas(8) char b_115[72];
tn_str * t_116 = tn_str_int_at(b_115, t_114);
tn_str * t_117 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_71), t_74, ((tn_str *)&s_75), t_78, ((tn_str *)&s_79), t_82, ((tn_str *)&s_83), t_86, ((tn_str *)&s_87), t_90, ((tn_str *)&s_91), t_94, ((tn_str *)&s_95), t_98, ((tn_str *)&s_99), t_102, ((tn_str *)&s_103), t_106, ((tn_str *)&s_107), t_109, ((tn_str *)&s_110), t_112, ((tn_str *)&s_113), t_116 }, 24);
tn_str * t_118 = tn_keep_ks(t_117, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_118;
}


}
static void f__pipelines(S_gpu_Gpu * v0, tn_arr * v1) {
S_gpu_draw_ShaderDesc * v2;
int32_t v3;
int64_t v4;
S_gpu_draw_PipelineDesc * v5;
int32_t v6;
S_gpu_draw_BuildStats v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 35,100,101,102,105,110,101,32,65,32,49,0 } };
f_set_prelude(v0, ((tn_str *)&s_1));
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 118,101,114,116,101,120,0 } };
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 102,114,97,103,109,101,110,116,0 } };
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 109,101,116,97,108,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 115,104,97,100,101,114,0 } };
S_gpu_draw_ShaderDesc * t_6 = f_shader_desc(((tn_str *)&s_2), ((tn_str *)&s_3), ((tn_str *)&s_4), ((tn_str *)&s_5), 2, 3);
v2 = t_6;
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 110,105,110,101,0 } };
v2->f3 = ((tn_str *)&s_7);
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 101,108,101,118,101,110,0 } };
v2->f4 = ((tn_str *)&s_8);
v2->f8 = 1;
v2->f9 = 1;
v2->f10 = 2;
int32_t t_9 = f_create_shader(v0, v2);
v3 = t_9;
int64_t t_10 = f_shader_later(v0, v2);
v4 = t_10;
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 108,97,116,101,114,32,0 } };
int32_t t_12 = f_poll(v0, v4);
_Alignas(8) char b_13[72];
tn_str * t_14 = tn_str_int_at(b_13, t_12);
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 32,0 } };
int32_t t_16 = f_poll(v0, v4);
_Alignas(8) char b_17[72];
tn_str * t_18 = tn_str_int_at(b_17, t_16);
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 32,0 } };
int32_t t_20 = f_poll(v0, v4);
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, t_20);
tn_str * t_23 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), t_14, ((tn_str *)&s_15), t_18, ((tn_str *)&s_19), t_22 }, 6);
tn_str * t_24 = tn_keep_ks(t_23, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_24;
tn_arr * t_25 = tn_arr_new(2, sizeof(S_gpu_draw_Attribute), 59626225796);
((S_gpu_draw_Attribute *)t_25->p)[0] = ((S_gpu_draw_Attribute){ .f0 = 0, .f1 = 0, .f2 = 0 });
((S_gpu_draw_Attribute *)t_25->p)[1] = ((S_gpu_draw_Attribute){ .f0 = 5, .f1 = 3, .f2 = 8 });
static const struct { int32_t len; char d[9]; } s_26 = { 8, { 112,105,112,101,108,105,110,101,0 } };
S_gpu_draw_PipelineDesc * t_27 = f_pipeline_desc(v3, t_25, 12, ((tn_str *)&s_26));
v5 = t_27;
int32_t t_28 = f_create_pipeline(v0, v5);
v6 = t_28;
v5->f3 = 1;
v5->f4 = 2;
v5->f5 = 2;
v5->f6 = 6;
v5->f7 = 0;
v5->f8 = 0;
v5->f9 = 0;
v5->f10 = 1;
v5->f11 = 1;
v5->f12 = 1;
v5->f13 = 1;
v5->f14 = (1.5f);
v5->f15 = (-2.5f);
v5->f16 = 4;
tn_arr * t_29 = tn_arr_new(3, 4, 59626225812);
((int32_t *)t_29->p)[0] = 12;
((int32_t *)t_29->p)[1] = 0;
((int32_t *)t_29->p)[2] = 1;
v5->f17 = t_29;
static const struct { int32_t len; char d[10]; } s_30 = { 9, { 112,105,112,101,108,105,110,101,32,0 } };
int64_t t_31 = f_pipeline_later(v0, v5);
int32_t t_32 = f_poll(v0, t_31);
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, t_32);
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 32,119,97,114,109,32,0 } };
int32_t t_36 = f_warm_gpu_draw(v0, v6, 12);
_Alignas(8) char b_37[72];
tn_str * t_38 = tn_str_int_at(b_37, t_36);
tn_str * t_39 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_30), t_34, ((tn_str *)&s_35), t_38 }, 4);
tn_str * t_40 = tn_keep_ks(t_39, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_40;
S_gpu_draw_BuildStats t_41 = f_build_stats(v0);
v7 = t_41;
static const struct { int32_t len; char d[7]; } s_42 = { 6, { 98,117,105,108,116,32,0 } };
int64_t t_43 = v7.f0;
_Alignas(8) char b_44[72];
tn_str * t_45 = tn_str_int_at(b_44, t_43);
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 32,0 } };
int64_t t_47 = v7.f1;
_Alignas(8) char b_48[72];
tn_str * t_49 = tn_str_int_at(b_48, t_47);
static const struct { int32_t len; char d[2]; } s_50 = { 1, { 32,0 } };
int64_t t_51 = v7.f2;
_Alignas(8) char b_52[72];
tn_str * t_53 = tn_str_int_at(b_52, t_51);
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 32,0 } };
int64_t t_55 = v7.f3;
_Alignas(8) char b_56[72];
tn_str * t_57 = tn_str_int_at(b_56, t_55);
static const struct { int32_t len; char d[2]; } s_58 = { 1, { 32,0 } };
double t_59 = v7.f4;
_Alignas(8) char b_60[72];
tn_str * t_61 = tn_str_float_at(b_60, t_59);
static const struct { int32_t len; char d[2]; } s_62 = { 1, { 32,0 } };
double t_63 = v7.f5;
_Alignas(8) char b_64[72];
tn_str * t_65 = tn_str_float_at(b_64, t_63);
static const struct { int32_t len; char d[2]; } s_66 = { 1, { 32,0 } };
int64_t t_67 = v7.f6;
_Alignas(8) char b_68[72];
tn_str * t_69 = tn_str_int_at(b_68, t_67);
tn_str * t_70 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_42), t_45, ((tn_str *)&s_46), t_49, ((tn_str *)&s_50), t_53, ((tn_str *)&s_54), t_57, ((tn_str *)&s_58), t_61, ((tn_str *)&s_62), t_65, ((tn_str *)&s_66), t_69 }, 14);
tn_str * t_71 = tn_keep_ks(t_70, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_71;
f_destroy_pipeline(v0, v6);
f_destroy_shader(v0, v3);
}
static void f__draws(S_gpu_Gpu * v0, tn_arr * v1) {
S_gpu_draw_PassDesc * v2;
S_gpu_draw_Attachment * v3;
S_gpu_draw_Attachment * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_gpu_draw_PassDesc * t_1 = f_pass_desc(61, 62);
v2 = t_1;
v2->f3 = 0;
v2->f7 = (0.25f);
v2->f8 = (0.5f);
v2->f9 = 1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 103,114,111,117,112,0 } };
f_push_group(v0, ((tn_str *)&s_2));
f_begin_pass(v0, v2);
f_viewport(v0, (-1), 2, 300, 400);
f_scissor(v0, 5, 6, 7, 8);
f_set_pipeline(v0, 63);
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 99,104,101,99,107,101,100,32,0 } };
uint8_t t_4 = f_set_pipeline_checked(v0, 64);
tn_str * t_5 = tn_str_bool(t_4);
tn_str * t_6 = tn_concat(((tn_str *)&s_3), t_5);
tn_str * t_7 = tn_keep_ks(t_6, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_7;
f_set_vertices(v0, 65, ((int64_t)((uint64_t)INT64_C(1) << (33 & 63))));
f_set_indices(v0, 66, INT64_C(12));
f_set_texture(v0, 4, 67);
tn_arr * t_8 = tn_arr_new(3, 4, 59626225835);
((float *)t_8->p)[0] = (1.0f);
((float *)t_8->p)[1] = (2.0f);
((float *)t_8->p)[2] = (3.0f);
f_set_floats(v0, 1, t_8);
tn_arr * t_9 = tn_arr_new(1, 4, 59626225836);
((uint32_t *)t_9->p)[0] = INT64_C(1);
f_set_words(v0, 2, t_9);
f_draw_gpu_draw(v0, INT64_C(3), INT64_C(6));
f_draw_indexed(v0, INT64_C(36), INT64_C(12), INT64_C(-5), INT64_C(7));
f_draw_canonical(v0, INT64_C(3000000000), INT64_C(1), INT64_C(-2), INT64_C(1));
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 100,114,97,119,115,32,0 } };
uint8_t t_11 = f_draw_checked(v0, INT64_C(6), INT64_C(3), INT64_C(-1), INT64_C(2), 1);
tn_str * t_12 = tn_str_bool(t_11);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 32,0 } };
uint8_t t_14 = f_draw_indirect(v0, 68, INT64_C(40), 9, 20);
tn_str * t_15 = tn_str_bool(t_14);
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 32,0 } };
uint8_t t_17 = f_draw_gpu(v0, 69, ((int64_t)((uint64_t)INT64_C(1) << (32 & 63))));
tn_str * t_18 = tn_str_bool(t_17);
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 32,0 } };
tn_arr * t_20 = tn_arr_new(2, 1, 59626225840);
((tn_u8 *)t_20->p)[0] = 1;
((tn_u8 *)t_20->p)[1] = 2;
uint8_t t_21 = f_draw_mesh(v0, INT64_C(9), INT64_C(3), INT64_C(-4), t_20, 70, 71, 72);
tn_str * t_22 = tn_str_bool(t_21);
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 32,0 } };
int64_t t_24 = f_mesh_draws(v0);
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, t_24);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 32,0 } };
int64_t t_28 = f_meshlet_draws(v0);
_Alignas(8) char b_29[72];
tn_str * t_30 = tn_str_int_at(b_29, t_28);
tn_str * t_31 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), t_12, ((tn_str *)&s_13), t_15, ((tn_str *)&s_16), t_18, ((tn_str *)&s_19), t_22, ((tn_str *)&s_23), t_26, ((tn_str *)&s_27), t_30 }, 12);
tn_str * t_32 = tn_keep_ks(t_31, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_32;
f_end_pass(v0);
f_pop_group(v0);
S_gpu_draw_Attachment * t_33 = f_attachment(73, 1, 2);
v3 = t_33;
v3->f5 = (0.5f);
v3->f8 = 74;
v3->f9 = 3;
v3->f10 = 4;
S_gpu_draw_Attachment * t_34 = f_attachment(75, 0, 0);
v4 = t_34;
v4->f3 = 0;
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 116,97,114,103,101,116,115,32,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_36 = tn_arr_new(2, 8, 59626225850);
#else
tn_arr * t_36 = tn_arr_new(2, 4, 59626225850);
#endif
((S_gpu_draw_Attachment * *)t_36->p)[0] = v3;
((S_gpu_draw_Attachment * *)t_36->p)[1] = v4;
S_gpu_draw_Attachment * t_37 = f_attachment(76, 0, 5);
uint8_t t_38 = f_begin_targets(v0, t_36, t_37, (0.75f), 1);
tn_str * t_39 = tn_str_bool(t_38);
tn_str * t_40 = tn_concat(((tn_str *)&s_35), t_39);
tn_str * t_41 = tn_keep_ks(t_40, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_41;
f_end_pass(v0);
}
static void f__rays_gpu_check(S_gpu_Gpu * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_arr * v5;
S_gpu_rays_AccelInfo v6;
int64_t v7;
int32_t v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
int64_t v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_gpu_rays_Geometry t_1 = (S_gpu_rays_Geometry){ .f0 = 81, .f1 = INT64_C(12), .f2 = 24, .f3 = INT64_C(100), .f4 = 82, .f5 = ((int64_t)((uint64_t)INT64_C(1) << (32 & 63))), .f6 = 2, .f7 = INT64_C(300), .f8 = 0 };
tn_arr * t_2 = tn_arr_new(1, sizeof(S_gpu_rays_Geometry), 59626225855);
((S_gpu_rays_Geometry *)t_2->p)[0] = t_1;
v2 = t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 98,111,116,116,111,109,0 } };
int32_t t_4 = f_create_bottom(v0, v2, (1 + 4), INT64_C(1000), ((tn_str *)&s_3));
v3 = t_4;
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 114,101,102,105,116,32,0 } };
uint8_t t_6 = f_refit_bottom(v0, v3, v2, 4);
tn_str * t_7 = tn_str_bool(t_6);
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 32,99,111,109,112,97,99,116,32,0 } };
uint8_t t_9 = f_compact_bottom(v0, v3);
tn_str * t_10 = tn_str_bool(t_9);
tn_str * t_11 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), t_7, ((tn_str *)&s_8), t_10 }, 4);
tn_str * t_12 = tn_keep_ks(t_11, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_12;
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 116,111,112,0 } };
int32_t t_14 = f_create_top(v0, INT64_C(50), 2, INT64_C(2000), ((tn_str *)&s_13));
v4 = t_14;
tn_arr * t_15 = tn_arr_fill((2 * 15), &(uint32_t){ INT64_C(0) }, 4, 59626225859);
v5 = t_15;
tn_arr * t_16 = tn_arr_new(12, 4, 59626225860);
((float *)t_16->p)[0] = (1.0f);
((float *)t_16->p)[1] = (0.0f);
((float *)t_16->p)[2] = (0.0f);
((float *)t_16->p)[3] = (5.0f);
((float *)t_16->p)[4] = (0.0f);
((float *)t_16->p)[5] = (1.0f);
((float *)t_16->p)[6] = (0.0f);
((float *)t_16->p)[7] = (6.0f);
((float *)t_16->p)[8] = (0.0f);
((float *)t_16->p)[9] = (0.0f);
((float *)t_16->p)[10] = (1.0f);
((float *)t_16->p)[11] = (7.0f);
f_put_instance(v5, 1, t_16, 11259375, 3, 4, v3);
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 116,111,112,32,0 } };
uint8_t t_18 = f_build_top(v0, v4, v5, 2, 1);
tn_str * t_19 = tn_str_bool(t_18);
tn_str * t_20 = tn_concat(((tn_str *)&s_17), t_19);
tn_str * t_21 = tn_keep_ks(t_20, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_21;
E_a2330f58 t_22 = f_accel_info(v0, v4);
E_a2330f58 t_23 = t_22;
switch (t_23.tag) {
case INT64_C(0):
{
v6 = t_23.v0_0;
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 97,99,99,101,108,32,0 } };
uint8_t t_25 = v6.f0;
tn_str * t_26 = tn_str_bool(t_25);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 32,0 } };
int32_t t_28 = v6.f1;
_Alignas(8) char b_29[72];
tn_str * t_30 = tn_str_int_at(b_29, t_28);
static const struct { int32_t len; char d[2]; } s_31 = { 1, { 32,0 } };
int64_t t_32 = v6.f2;
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, t_32);
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 32,0 } };
int64_t t_36 = v6.f3;
_Alignas(8) char b_37[72];
tn_str * t_38 = tn_str_int_at(b_37, t_36);
static const struct { int32_t len; char d[2]; } s_39 = { 1, { 32,0 } };
int64_t t_40 = v6.f4;
_Alignas(8) char b_41[72];
tn_str * t_42 = tn_str_int_at(b_41, t_40);
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 32,0 } };
int64_t t_44 = v6.f5;
_Alignas(8) char b_45[72];
tn_str * t_46 = tn_str_int_at(b_45, t_44);
static const struct { int32_t len; char d[2]; } s_47 = { 1, { 32,0 } };
int64_t t_48 = v6.f6;
_Alignas(8) char b_49[72];
tn_str * t_50 = tn_str_int_at(b_49, t_48);
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 32,0 } };
int64_t t_52 = v6.f7;
_Alignas(8) char b_53[72];
tn_str * t_54 = tn_str_int_at(b_53, t_52);
tn_str * t_55 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_24), t_26, ((tn_str *)&s_27), t_30, ((tn_str *)&s_31), t_34, ((tn_str *)&s_35), t_38, ((tn_str *)&s_39), t_42, ((tn_str *)&s_43), t_46, ((tn_str *)&s_47), t_50, ((tn_str *)&s_51), t_54 }, 16);
tn_str * t_56 = tn_keep_ks(t_55, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_56;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 114,97,121,115,32,0 } };
tn_arr * t_58 = f_ray_stats(v0);
tn_arr *x_59 = t_58;
int64_t n_59 = x_59->len;
int64_t *p_59 = x_59->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_59 = tn_arr_new(n_59, 8, 59626225863);
#else
tn_arr *t_59 = tn_arr_new(n_59, 4, 59626225863);
#endif
tn_str * *o_59 = t_59->p;
struct c_mesh_reduce_237 c_mesh_reduce_237 = { p_59, o_59 };
if (tn_par(w_mesh_reduce_226, &c_mesh_reduce_237, sizeof c_mesh_reduce_237, n_59, 84, 0)) {
} else {
for (int64_t i_59 = 0; i_59 < n_59; i_59++) {
v7 = p_59[i_59];
tn_str * t_60 = tn_str_int(v7);
o_59[i_59] = t_60;
}
}
static const struct { int32_t len; char d[2]; } s_61 = { 1, { 32,0 } };
tn_str * t_62 = tn_join(t_59, ((tn_str *)&s_61));
tn_str * t_63 = tn_concat(((tn_str *)&s_57), t_62);
tn_str * t_64 = tn_keep_ks(t_63, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_64;
f_destroy_accel(v0, v4);
static const struct { int32_t len; char d[6]; } s_65 = { 5, { 116,97,98,108,101,0 } };
int32_t t_66 = f_create_table(v0, 1024, ((tn_str *)&s_65));
v8 = t_66;
static const struct { int32_t len; char d[7]; } s_67 = { 6, { 116,97,98,108,101,32,0 } };
tn_arr * t_68 = tn_arr_new(3, 4, 59626225866);
((uint32_t *)t_68->p)[0] = INT64_C(91);
((uint32_t *)t_68->p)[1] = INT64_C(0);
((uint32_t *)t_68->p)[2] = INT64_C(92);
uint8_t t_69 = f_write_table(v0, v8, 5, t_68);
tn_str * t_70 = tn_str_bool(t_69);
tn_str * t_71 = tn_concat(((tn_str *)&s_67), t_70);
tn_str * t_72 = tn_keep_ks(t_71, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_72;
f_destroy_table(v0, v8);
tn_arr * t_73 = tn_arr_fill((2 * 56), &(uint32_t){ INT64_C(0) }, 4, 59626225868);
v9 = t_73;
int32_t t_74 = v9->len;
int32_t t_75 = t_74;
int64_t l_76 = v9->len; void *d_76 = v9->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_75, l_76), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_75; v10++) { 
int64_t t_77 = (int64_t)v10;
((uint32_t *)d_76)[t_77] = ((int64_t)v10);
}
} else {
for (v10 = 0; v10 < t_75; v10++) { 
int64_t t_78 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_76, 0)) tn_panic(1, 59626225869, t_78, l_76);
((uint32_t *)d_76)[t_78] = ((int64_t)v10);
}

}

tn_arr * t_79 = tn_arr_new(3, 4, 59626225870);
((int32_t *)t_79->p)[0] = 0;
((int32_t *)t_79->p)[1] = 1;
((int32_t *)t_79->p)[2] = 2;
tn_arr * t_80 = t_79;
tn_side sv0; tn_side_enter(&sv0);
char *m_81 = tn_mark();
for (int64_t it_80 = 0; it_80 < t_80->len; it_80++) { tn_release(m_81);
v11 = ((int32_t *)t_80->p)[it_80];
tn_arr * t_82 = tn_arr_new(2, 4, 59626225871);
((uint32_t *)t_82->p)[0] = INT64_C(4);
((uint32_t *)t_82->p)[1] = INT64_C(9);
tn_arr * t_83 = tn_arr_new(3, 1, 59626225871);
((tn_u8 *)t_83->p)[0] = 1;
((tn_u8 *)t_83->p)[1] = 2;
((tn_u8 *)t_83->p)[2] = 3;
S_gpu_rays_Icb * t_84 = tn_alloc(sizeof(S_gpu_rays_Icb));
t_84->f0 = 93;
t_84->f1 = 94;
t_84->f2 = 95;
t_84->f3 = t_82;
t_84->f4 = t_83;
t_84->f5 = v11;
t_84->f6 = v9;
int64_t t_85 = f_prepare_icb(v0, t_84);
v12 = t_85;
static const struct { int32_t len; char d[5]; } s_86 = { 4, { 105,99,98,32,0 } };
_Alignas(8) char b_87[72];
tn_str * t_88 = tn_str_int_at(b_87, v12);
static const struct { int32_t len; char d[2]; } s_89 = { 1, { 32,0 } };
uint8_t t_90 = f_run_icb(v0, v12);
tn_str * t_91 = tn_str_bool(t_90);
tn_str * t_92 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_86), t_88, ((tn_str *)&s_89), t_91 }, 4);
tn_str * t_93 = tn_keep_ks(t_92, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v1->p)[v1->len++] = t_93;
}
tn_release(m_81);
tn_side_exit(&sv0);
f_finish_icb(v0);
static const struct { int32_t len; char d[11]; } s_94 = { 10, { 105,99,98,32,98,121,116,101,115,32,0 } };
int64_t t_95 = f_icb_bytes(v0);
_Alignas(8) char b_96[72];
tn_str * t_97 = tn_str_int_at(b_96, t_95);
tn_str * t_98 = tn_concat(((tn_str *)&s_94), t_97);
tn_str * t_99 = tn_keep_ks(t_98, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_99;
}
static void f__trace_gpu_check(S_gpu_Gpu * v0, tn_arr * v1) {
S_gpu_trace_FramePasses * v2;
S_gpu_trace_PassTime * v3;
S_gpu_trace_ModelCounter v4;
int64_t v5;
int64_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[10]; } s_1 = { 9, { 116,105,109,101,108,105,110,101,32,0 } };
uint8_t t_2 = f_enable_timeline(v0, 1);
tn_str * t_3 = tn_str_bool(t_2);
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 32,99,111,117,110,116,101,114,115,32,0 } };
uint8_t t_5 = f_enable_counters(v0, 1);
tn_str * t_6 = tn_str_bool(t_5);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 32,0 } };
uint8_t t_8 = f_sample_model(v0, 1, 1);
tn_str * t_9 = tn_str_bool(t_8);
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_3, ((tn_str *)&s_4), t_6, ((tn_str *)&s_7), t_9 }, 6);
tn_str * t_11 = tn_keep_ks(t_10, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_11;
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 115,104,97,100,111,119,115,0 } };
f_set_label(v0, ((tn_str *)&s_12));
tn_arr * t_13 = f_take_timeline(v0);
tn_arr * t_14 = t_13;
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) { tn_release(m_15);
v2 = ((S_gpu_trace_FramePasses * *)t_14->p)[it_14];
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 102,114,97,109,101,32,0 } };
int64_t t_17 = v2->f0;
_Alignas(8) char b_18[72];
tn_str * t_19 = tn_str_int_at(b_18, t_17);
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 32,0 } };
double t_21 = v2->f1;
_Alignas(8) char b_22[72];
tn_str * t_23 = tn_str_float_at(b_22, t_21);
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 32,0 } };
int32_t t_25 = v2->f2;
_Alignas(8) char b_26[72];
tn_str * t_27 = tn_str_int_at(b_26, t_25);
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 32,0 } };
int32_t t_29 = v2->f3;
_Alignas(8) char b_30[72];
tn_str * t_31 = tn_str_int_at(b_30, t_29);
static const struct { int32_t len; char d[2]; } s_32 = { 1, { 32,0 } };
tn_arr * t_33 = v2->f4;
tn_arr *x_34 = t_33;
int64_t n_34 = x_34->len;
S_gpu_trace_PassTime * *p_34 = x_34->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_34 = tn_arr_new(n_34, 8, 59626225882);
#else
tn_arr *t_34 = tn_arr_new(n_34, 4, 59626225882);
#endif
tn_str * *o_34 = t_34->p;
struct c_mesh_reduce_238 c_mesh_reduce_238 = { p_34, o_34 };
if (tn_par(w_mesh_reduce_227, &c_mesh_reduce_238, sizeof c_mesh_reduce_238, n_34, 490, 0)) {
} else {
for (int64_t i_34 = 0; i_34 < n_34; i_34++) {
v3 = p_34[i_34];
tn_str * t_35 = v3->f0;
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 32,0 } };
double t_37 = v3->f1;
_Alignas(8) char b_38[72];
tn_str * t_39 = tn_str_float_at(b_38, t_37);
static const struct { int32_t len; char d[2]; } s_40 = { 1, { 32,0 } };
double t_41 = v3->f2;
_Alignas(8) char b_42[72];
tn_str * t_43 = tn_str_float_at(b_42, t_41);
tn_str * t_44 = tn_concat_n((tn_str *[]){ t_35, ((tn_str *)&s_36), t_39, ((tn_str *)&s_40), t_43 }, 5);
o_34[i_34] = t_44;
}
}
static const struct { int32_t len; char d[3]; } s_45 = { 2, { 44,32,0 } };
tn_str * t_46 = tn_join(t_34, ((tn_str *)&s_45));
tn_str * t_47 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_16), t_19, ((tn_str *)&s_20), t_23, ((tn_str *)&s_24), t_27, ((tn_str *)&s_28), t_31, ((tn_str *)&s_32), t_46 }, 10);
tn_str * t_48 = tn_keep_ks(t_47, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v1->p)[v1->len++] = t_48;
}
tn_release(m_15);
tn_side_exit(&sv0);
tn_arr * t_49 = f_take_counters(v0);
tn_arr * t_50 = t_49;
for (int64_t it_50 = 0; it_50 < t_50->len; it_50++) { 
v4 = ((S_gpu_trace_ModelCounter *)t_50->p)[it_50];
static const struct { int32_t len; char d[9]; } s_51 = { 8, { 99,111,117,110,116,101,114,32,0 } };
int64_t t_52 = v4.f0;
_Alignas(8) char b_53[72];
tn_str * t_54 = tn_str_int_at(b_53, t_52);
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 32,0 } };
int64_t t_56 = v4.f1;
_Alignas(8) char b_57[72];
tn_str * t_58 = tn_str_int_at(b_57, t_56);
static const struct { int32_t len; char d[2]; } s_59 = { 1, { 32,0 } };
int64_t t_60 = v4.f2;
_Alignas(8) char b_61[72];
tn_str * t_62 = tn_str_int_at(b_61, t_60);
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 32,0 } };
uint8_t t_64 = v4.f3;
tn_str * t_65 = tn_str_bool(t_64);
tn_str * t_66 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_51), t_54, ((tn_str *)&s_55), t_58, ((tn_str *)&s_59), t_62, ((tn_str *)&s_63), t_65 }, 8);
tn_str * t_67 = tn_keep_ks(t_66, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_67;
}


static const struct { int32_t len; char d[8]; } s_68 = { 7, { 110,97,116,105,118,101,32,0 } };
tn_arr * t_69 = f_native(v0);
tn_arr *x_70 = t_69;
int64_t n_70 = x_70->len;
int64_t *p_70 = x_70->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_70 = tn_arr_new(n_70, 8, 59626225885);
#else
tn_arr *t_70 = tn_arr_new(n_70, 4, 59626225885);
#endif
tn_str * *o_70 = t_70->p;
struct c_mesh_reduce_239 c_mesh_reduce_239 = { p_70, o_70 };
if (tn_par(w_mesh_reduce_228, &c_mesh_reduce_239, sizeof c_mesh_reduce_239, n_70, 84, 0)) {
} else {
for (int64_t i_70 = 0; i_70 < n_70; i_70++) {
v5 = p_70[i_70];
tn_str * t_71 = tn_str_int(v5);
o_70[i_70] = t_71;
}
}
static const struct { int32_t len; char d[2]; } s_72 = { 1, { 32,0 } };
tn_str * t_73 = tn_join(t_70, ((tn_str *)&s_72));
static const struct { int32_t len; char d[8]; } s_74 = { 7, { 32,105,109,97,103,101,32,0 } };
tn_arr * t_75 = f_native_image(v0, 96);
tn_arr *x_76 = t_75;
int64_t n_76 = x_76->len;
int64_t *p_76 = x_76->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_76 = tn_arr_new(n_76, 8, 59626225885);
#else
tn_arr *t_76 = tn_arr_new(n_76, 4, 59626225885);
#endif
tn_str * *o_76 = t_76->p;
struct c_mesh_reduce_240 c_mesh_reduce_240 = { p_76, o_76 };
if (tn_par(w_mesh_reduce_229, &c_mesh_reduce_240, sizeof c_mesh_reduce_240, n_76, 84, 0)) {
} else {
for (int64_t i_76 = 0; i_76 < n_76; i_76++) {
v6 = p_76[i_76];
tn_str * t_77 = tn_str_int(v6);
o_76[i_76] = t_77;
}
}
static const struct { int32_t len; char d[2]; } s_78 = { 1, { 32,0 } };
tn_str * t_79 = tn_join(t_76, ((tn_str *)&s_78));
static const struct { int32_t len; char d[10]; } s_80 = { 9, { 32,98,97,114,114,105,101,114,32,0 } };
uint8_t t_81 = f_native_barrier(v0, 96, 5, 1);
tn_str * t_82 = tn_str_bool(t_81);
tn_str * t_83 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_68), t_73, ((tn_str *)&s_74), t_79, ((tn_str *)&s_80), t_82 }, 6);
tn_str * t_84 = tn_keep_ks(t_83, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_84;
}
static tn_str * f_calls(S_gpu_Gpu * v0, void * v1) {
tn_arr * v2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 59626225890);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 59626225890);
#endif
v2 = t_1;
f__buffers_gpu_check(v0, v2);
f__compute(v0, v1, v2);
f__reads_gpu_check(v0, v2);
f__device(v0, v2);
f__textures(v0, v2);
f__pipelines(v0, v2);
f__draws(v0, v2);
f__rays_gpu_check(v0, v2);
f__trace_gpu_check(v0, v2);
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 10,0 } };
tn_str * t_3 = tn_join(v2, ((tn_str *)&s_2));
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 10,0 } };
tn_str * t_5 = tn_concat(t_3, ((tn_str *)&s_4));
return t_5;
}
static void f__vertex_gpu_check(tn_arr * v0, float v1, float v2, float v3, float v4, float v5) {
float v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(6, 4, 59626225915);
((float *)t_1->p)[0] = v1;
((float *)t_1->p)[1] = v2;
((float *)t_1->p)[2] = v3;
((float *)t_1->p)[3] = v4;
((float *)t_1->p)[4] = v5;
((float *)t_1->p)[5] = (1.0f);
tn_arr * t_2 = t_1;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { 
v6 = ((float *)t_2->p)[it_2];
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
((float *)v0->p)[v0->len++] = v6;
}


}
static inline int64_t f_draw_picture(S_gpu_Gpu * v0, int32_t v1) {
int32_t v2;
tn_arr * v3;
S_gpu_draw_PipelineDesc * v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_arr * v8;
int32_t v9;
float v10;
float v11;
int32_t v12;
tn_arr * v13;
int32_t v14;
int32_t v15;
S_gpu_draw_PassDesc * v16;
static const struct { int32_t len; char d[190]; } s_1 = { 189, { 108,97,121,111,117,116,40,108,111,99,97,116,105,111,110,61,48,41,32,105,110,32,118,101,99,50,32,97,116,59,32,108,97,121,111,117,116,40,108,111,99,97,116,105,111,110,61,49,41,32,105,110,32,118,101,99,52,32,99,111,108,111,114,59,32,108,97,121,111,117,116,40,115,116,100,49,52,48,41,32,117,110,105,102,111,114,109,32,85,48,32,123,32,118,101,99,52,32,115,104,105,102,116,59,32,125,59,32,111,117,116,32,118,101,99,52,32,99,59,10,118,111,105,100,32,109,97,105,110,40,41,32,123,32,99,32,61,32,99,111,108,111,114,59,32,103,108,95,80,111,115,105,116,105,111,110,32,61,32,118,101,99,52,40,97,116,43,115,104,105,102,116,46,120,121,44,32,48,46,53,44,32,49,46,48,41,59,32,125,0 } };
static const struct { int32_t len; char d[137]; } s_2 = { 136, { 112,114,101,99,105,115,105,111,110,32,104,105,103,104,112,32,102,108,111,97,116,59,32,117,110,105,102,111,114,109,32,115,97,109,112,108,101,114,50,68,32,116,101,120,48,59,32,105,110,32,118,101,99,52,32,99,59,32,108,97,121,111,117,116,40,108,111,99,97,116,105,111,110,61,48,41,32,111,117,116,32,118,101,99,52,32,111,59,10,118,111,105,100,32,109,97,105,110,40,41,32,123,32,111,32,61,32,99,42,116,101,120,116,117,114,101,40,116,101,120,48,44,32,118,101,99,50,40,48,46,53,41,41,59,32,125,0 } };
static const struct { int32_t len; char d[455]; } s_3 = { 454, { 35,105,110,99,108,117,100,101,32,60,109,101,116,97,108,95,115,116,100,108,105,98,62,10,117,115,105,110,103,32,110,97,109,101,115,112,97,99,101,32,109,101,116,97,108,59,10,115,116,114,117,99,116,32,73,110,32,123,32,102,108,111,97,116,50,32,97,116,32,91,91,97,116,116,114,105,98,117,116,101,40,48,41,93,93,59,32,102,108,111,97,116,52,32,99,111,108,111,114,32,91,91,97,116,116,114,105,98,117,116,101,40,49,41,93,93,59,32,125,59,10,115,116,114,117,99,116,32,79,117,116,32,123,32,102,108,111,97,116,52,32,97,116,32,91,91,112,111,115,105,116,105,111,110,93,93,59,32,102,108,111,97,116,52,32,99,59,32,125,59,10,118,101,114,116,101,120,32,79,117,116,32,118,115,95,109,97,105,110,40,73,110,32,105,110,32,91,91,115,116,97,103,101,95,105,110,93,93,44,32,99,111,110,115,116,97,110,116,32,102,108,111,97,116,52,38,32,115,104,105,102,116,32,91,91,98,117,102,102,101,114,40,49,41,93,93,41,32,123,32,114,101,116,117,114,110,32,123,32,102,108,111,97,116,52,40,105,110,46,97,116,43,115,104,105,102,116,46,120,121,44,32,48,46,53,44,32,49,46,48,41,44,32,105,110,46,99,111,108,111,114,32,125,59,32,125,10,102,114,97,103,109,101,110,116,32,102,108,111,97,116,52,32,102,115,95,109,97,105,110,40,79,117,116,32,105,110,32,91,91,115,116,97,103,101,95,105,110,93,93,44,32,116,101,120,116,117,114,101,50,100,60,102,108,111,97,116,62,32,116,32,91,91,116,101,120,116,117,114,101,40,48,41,93,93,44,32,115,97,109,112,108,101,114,32,115,32,91,91,115,97,109,112,108,101,114,40,48,41,93,93,41,32,123,32,114,101,116,117,114,110,32,105,110,46,99,42,116,46,115,97,109,112,108,101,40,115,44,32,102,108,111,97,116,50,40,48,46,53,41,41,59,32,125,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 103,112,117,32,99,104,101,99,107,0 } };
S_gpu_draw_ShaderDesc * t_5 = f_shader_desc(((tn_str *)&s_1), ((tn_str *)&s_2), ((tn_str *)&s_3), ((tn_str *)&s_4), 1, 1);
int32_t t_6 = f_create_shader(v0, t_5);
v2 = t_6;
tn_arr * t_7 = tn_arr_new(2, sizeof(S_gpu_draw_Attribute), 59626225921);
((S_gpu_draw_Attribute *)t_7->p)[0] = ((S_gpu_draw_Attribute){ .f0 = 0, .f1 = 0, .f2 = 0 });
((S_gpu_draw_Attribute *)t_7->p)[1] = ((S_gpu_draw_Attribute){ .f0 = 1, .f1 = 2, .f2 = 8 });
v3 = t_7;
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 103,112,117,32,99,104,101,99,107,0 } };
S_gpu_draw_PipelineDesc * t_9 = f_pipeline_desc(v2, v3, 24, ((tn_str *)&s_8));
v4 = t_9;
v4->f5 = 0;
v4->f7 = 0;
v4->f8 = 0;
int32_t t_10 = f_create_pipeline(v0, v4);
v5 = t_10;
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 103,112,117,32,99,104,101,99,107,0 } };
S_gpu_draw_TextureDesc * t_12 = f_texture_desc(v1, v1, 0, 4, ((tn_str *)&s_11));
tn_arr * t_13 = tn_arr_new(0, 1, 59626225927);
int32_t t_14 = f_create_texture(v0, t_12, t_13);
v6 = t_14;
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 103,114,101,121,0 } };
S_gpu_draw_TextureDesc * t_16 = f_texture_desc(1, 1, 0, 0, ((tn_str *)&s_15));
tn_arr * t_17 = tn_arr_new(4, 1, 59626225928);
((tn_u8 *)t_17->p)[0] = 255;
((tn_u8 *)t_17->p)[1] = 51;
((tn_u8 *)t_17->p)[2] = 0;
((tn_u8 *)t_17->p)[3] = 255;
int32_t t_18 = f_create_texture(v0, t_16, t_17);
v7 = t_18;
tn_arr * t_19 = tn_arr_new(0, 4, 59626225929);
v8 = t_19;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
{
for (v9 = 0; v9 < 2; v9++) { tn_release(m_20);
float t_21;
uint8_t t_22 = (v9 == 0);
switch (t_22) {
case INT64_C(1):
{
t_21 = (-1.5f);
break;
}
default: {
t_21 = (-0.5f);
break;
}
}
v10 = t_21;
float t_23;
uint8_t t_24 = (v9 == 0);
switch (t_24) {
case INT64_C(1):
{
t_23 = (1.0f);
break;
}
default: {
t_23 = (0.0f);
break;
}
}
v11 = t_23;
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, v10, (-1.0f), v11, ((1.0f) - v11), (0.0f));
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, (v10 + (1.0f)), (-1.0f), v11, ((1.0f) - v11), (0.0f));
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, (v10 + (1.0f)), (1.0f), v11, ((1.0f) - v11), (0.0f));
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, v10, (1.0f), v11, ((1.0f) - v11), (0.0f));
}
tn_release(m_20);
}
tn_side_exit(&sv0);
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 99,111,114,110,101,114,115,0 } };
int32_t t_26 = f_create_floats(v0, 0, v8, 0, ((tn_str *)&s_25));
v12 = t_26;
tn_arr * t_27 = tn_arr_new(0, 1, 59626225939);
v13 = t_27;
tn_arr * t_28 = tn_arr_new(12, 4, 59626225940);
((int32_t *)t_28->p)[0] = 0;
((int32_t *)t_28->p)[1] = 1;
((int32_t *)t_28->p)[2] = 2;
((int32_t *)t_28->p)[3] = 0;
((int32_t *)t_28->p)[4] = 2;
((int32_t *)t_28->p)[5] = 3;
((int32_t *)t_28->p)[6] = 4;
((int32_t *)t_28->p)[7] = 5;
((int32_t *)t_28->p)[8] = 6;
((int32_t *)t_28->p)[9] = 4;
((int32_t *)t_28->p)[10] = 6;
((int32_t *)t_28->p)[11] = 7;
tn_arr * t_29 = t_28;
for (int64_t it_29 = 0; it_29 < t_29->len; it_29++) { 
v14 = ((int32_t *)t_29->p)[it_29];
if (__builtin_expect((uint8_t)v14 != v14, 0)) tn_panic(17, 59626225941, v14, 1);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 1);
((tn_u8 *)v13->p)[v13->len++] = v14;
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 1);
((tn_u8 *)v13->p)[v13->len++] = 0;
}


static const struct { int32_t len; char d[6]; } s_30 = { 5, { 111,114,100,101,114,0 } };
int32_t t_31 = f_create_bytes(v0, 1, v13, 0, ((tn_str *)&s_30));
v15 = t_31;
uint8_t t_32 = (v2 == 0);
if (!t_32) {
t_32 = (v5 == 0);
}
uint8_t t_33 = t_32;
if (!t_33) {
t_33 = (v6 == 0);
}
uint8_t t_34 = t_33;
if (!t_34) {
t_34 = (v7 == 0);
}
uint8_t t_35 = t_34;
if (!t_35) {
t_35 = (v12 == 0);
}
uint8_t t_36 = t_35;
if (!t_36) {
t_36 = (v15 == 0);
}
if (t_36) {
return INT64_C(0);
}
S_gpu_draw_PassDesc * t_37 = f_pass_desc(v6, 0);
v16 = t_37;
v16->f6 = (1.0f);
f_begin_pass(v0, v16);
f_viewport(v0, 0, 0, v1, v1);
f_set_pipeline(v0, v5);
f_set_vertices(v0, v12, INT64_C(0));
f_set_indices(v0, v15, INT64_C(0));
f_set_texture(v0, 0, v7);
tn_arr * t_38 = tn_arr_new(4, 4, 59626225954);
((float *)t_38->p)[0] = (0.5f);
((float *)t_38->p)[1] = (0.0f);
((float *)t_38->p)[2] = (0.0f);
((float *)t_38->p)[3] = (0.0f);
f_set_floats(v0, 0, t_38);
f_draw_indexed(v0, INT64_C(6), INT64_C(0), INT64_C(0), INT64_C(1));
f_draw_indexed(v0, INT64_C(6), INT64_C(6), INT64_C(0), INT64_C(1));
f_end_pass(v0);
int64_t t_39 = f_read_color(v0, v6);
return t_39;
}
static inline int64_t f_read_into(S_gpu_Gpu * v0, int64_t v1, tn_arr * v2) {
int64_t v3;
int64_t t_1 = f_ready_gpu(v0, v1);
v3 = t_1;
if ((v3 > INT64_C(0))) {
uint8_t t_2 = f_take_into(v0, v1, v2);
}
return v3;
}
static inline int64_t f_many_draws(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_fill(16, &(float){ (0.0f) }, 4, 59626225970);
v2 = t_1;
int32_t t_2 = v1;
int64_t l_3 = v2->len; void *d_3 = v2->p;
{
for (v3 = 0; v3 < t_2; v3++) { 
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 59626225972, t_4, l_3);
((float *)d_3)[t_4] = ((float)v3);
f_set_pipeline(v0, 1);
f_set_vertices(v0, 1, INT64_C(0));
f_set_floats(v0, 0, v2);
f_draw_indexed(v0, INT64_C(6), INT64_C(0), INT64_C(0), INT64_C(1));
}

}

int64_t t_5 = ((int64_t)v1);
tn_release(mark); return t_5;
}
static inline int32_t f_steps_gpu_check(S_gpu_Gpu * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int64_t v4;
int64_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_arr * v9;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_new(0, 4, 59626225983);
v2 = t_1;
int32_t t_2 = v1->len;
int32_t t_3 = (t_2 / 5);
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
{
for (v3 = 0; v3 < t_3; v3++) { tn_release(m_4);
int64_t t_5 = (((int64_t)5 * (int64_t)v3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225985, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
v4 = t_6;
int64_t t_7 = (((int64_t)5 * (int64_t)v3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225986, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
v5 = t_8;
int64_t t_9 = (((int64_t)5 * (int64_t)v3) + (int64_t)3);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225987, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 59626225987, t_10, 4);
v6 = ((int32_t)t_10);
int64_t t_11 = (((int64_t)5 * (int64_t)v3) + (int64_t)4);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225988, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 59626225988, t_12, 4);
v7 = ((int32_t)t_12);
int64_t t_13 = ((int64_t)5 * (int64_t)v3);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225989, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 59626225989, t_14, 4);
int32_t t_15 = ((int32_t)t_14);
switch (t_15) {
case INT64_C(0):
{
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626225990, v4, 4);
f_set_pipeline(v0, ((int32_t)v4));
break;
}
case INT64_C(1):
{
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626225991, v4, 4);
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 59626225991, v5, 4);
f_set_texture(v0, ((int32_t)v4), ((int32_t)v5));
break;
}
case INT64_C(2):
{
for (;;) { 
int32_t t_16 = v2->len;
if (!(t_16 > 0)) break;
if (__builtin_expect(v2->len == 0, 0)) tn_panic(4, 59626225993, 0, 0);
float t_17 = ((float *)v2->p)[--v2->len];
}


if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 59626225994, v5, 4);
int32_t t_18 = ((int32_t)v5);
{
for (v8 = 0; v8 < t_18; v8++) { 
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v6, v8, &t_19), 0)) tn_panic(217, 59626225994, 0, 0);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((float *)v2->p)[v2->len++] = ((float)t_19);
}

}

if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626225995, v4, 4);
f_set_floats(v0, ((int32_t)v4), v2);
break;
}
case INT64_C(3):
{
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626225997, v4, 4);
f_set_vertices(v0, ((int32_t)v4), v5);
break;
}
case INT64_C(4):
{
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626225998, v4, 4);
f_set_indices(v0, ((int32_t)v4), v5);
break;
}
case INT64_C(5):
{
f_draw_gpu_draw(v0, v4, v5);
break;
}
case INT64_C(6):
{
f_draw_indexed(v0, v4, v5, ((int64_t)v6), ((int64_t)v7));
break;
}
case INT64_C(7):
{
f_draw_canonical(v0, v4, v5, ((int64_t)v6), ((int64_t)v7));
break;
}
case INT64_C(8):
{
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626226002, v4, 4);
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 59626226002, v5, 4);
f_viewport(v0, ((int32_t)v4), ((int32_t)v5), v6, v7);
break;
}
case INT64_C(9):
{
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626226003, v4, 4);
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 59626226003, v5, 4);
f_scissor(v0, ((int32_t)v4), ((int32_t)v5), v6, v7);
break;
}
default: {
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 59626226005, v5, 4);
int64_t t_20 = ((int64_t)((int32_t)v5));
if (__builtin_expect((uint32_t)t_20 != t_20, 0)) tn_panic(17, 59626226005, t_20, 5);
int64_t t_21 = ((int64_t)v6);
if (__builtin_expect((uint32_t)t_21 != t_21, 0)) tn_panic(17, 59626226005, t_21, 5);
int64_t t_22 = ((int64_t)v7);
if (__builtin_expect((uint32_t)t_22 != t_22, 0)) tn_panic(17, 59626226005, t_22, 5);
tn_arr * t_23 = tn_arr_new(3, 4, 59626226005);
((uint32_t *)t_23->p)[0] = t_20;
((uint32_t *)t_23->p)[1] = t_21;
((uint32_t *)t_23->p)[2] = t_22;
v9 = t_23;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626226006, v4, 4);
f_set_words(v0, ((int32_t)v4), v9);
break;
}
}
}
tn_release(m_4);
}
tn_side_exit(&sv0);
int32_t t_24 = v1->len;
int32_t t_25 = (t_24 / 5);
tn_release(mark); return t_25;
}
static inline S_gpu_sort_SortPlan f_plan_gpu_sort(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3) {
S_gpu_sort_SortPlan v4;
int64_t v5;
int64_t v6;
int64_t v7;
int32_t v8;
v4 = ((S_gpu_sort_SortPlan){ .f0 = 0, .f1 = 0, .f2 = 0 });
uint8_t t_1 = (v0 <= INT64_C(0));
if (!t_1) {
t_1 = (v0 > v1);
}
if (t_1) {
return v4;
}
int64_t t_2 = ((v0 + INT64_C(256)) - INT64_C(1));
int64_t t_3 = INT64_C(256);
v5 = (t_2 / t_3);
v6 = (v5 * INT64_C(16));
v7 = INT64_C(0);
v8 = 0;
int64_t l_4 = v2->len; void *d_4 = v2->p;
int64_t l_5 = v3->len; void *d_5 = v3->p;
for (;;) { 
if (!1) break;
if ((v8 == 8)) {
return v4;
}
int64_t t_6 = (int64_t)v8;
if (__builtin_expect((int32_t)v7 != v7, 0)) tn_panic(17, 36171677722, v7, 4);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 36171677722, t_6, l_4);
((int32_t *)d_4)[t_6] = ((int32_t)v7);
int64_t t_7 = (int64_t)v8;
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 36171677723, v6, 4);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 36171677723, t_7, l_5);
((int32_t *)d_5)[t_7] = ((int32_t)v6);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_8), 0)) tn_panic(217, 36171677724, 0, 0);
v8 = t_8;
v7 = (v7 + v6);
if ((v6 <= INT64_C(256))) {
break;
}
int64_t t_9 = ((v6 + INT64_C(256)) - INT64_C(1));
int64_t t_10 = INT64_C(256);
v6 = (t_9 / t_10);
}


if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 36171677729, v5, 4);
if (__builtin_expect((int32_t)v7 != v7, 0)) tn_panic(17, 36171677729, v7, 4);
return ((S_gpu_sort_SortPlan){ .f0 = ((int32_t)v5), .f1 = v8, .f2 = ((int32_t)v7) });
}
static inline int32_t f_sort_pairs(S_gpu_Gpu * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int32_t v6, int64_t v7) {
tn_arr * v8;
tn_arr * v9;
S_gpu_sort_SortPlan v10;
int64_t v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_fill(8, &(int32_t){ 0 }, 4, 36171677734);
v8 = t_1;
tn_arr * t_2 = tn_arr_fill(8, &(int32_t){ 0 }, 4, 36171677735);
v9 = t_2;
S_gpu_sort_SortPlan t_3 = f_plan_gpu_sort(v5, v7, v8, v9);
v10 = t_3;
int32_t t_4 = v10.f2;
uint8_t t_5 = (t_4 == 0);
if (!t_5) {
t_5 = (v6 < 1);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v6 > 32);
}
uint8_t t_7 = t_6;
if (!t_7) {
int64_t t_8 = f_frame_gpu(v0);
t_7 = (t_8 == INT64_C(0));
}
uint8_t t_9 = t_7;
if (!t_9) {
t_9 = (v2 == v3);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v2 == v4);
}
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v3 == v4);
}
if (t_11) {
int32_t t_12 = 0;
tn_release(mark); return t_12;
}
uint8_t t_13 = f_fits_gpu(v0, v2, (v5 * INT64_C(8)));
uint8_t t_14 = (!t_13);
if (!t_14) {
uint8_t t_15 = f_fits_gpu(v0, v3, (v5 * INT64_C(8)));
t_14 = (!t_15);
}
uint8_t t_16 = t_14;
if (!t_16) {
int32_t t_17 = v10.f2;
uint8_t t_18 = f_fits_gpu(v0, v4, (((int64_t)((int64_t)t_17)) * INT64_C(4)));
t_16 = (!t_18);
}
if (t_16) {
int32_t t_19 = 0;
tn_release(mark); return t_19;
}
tn_arr * t_20 = v1;
int32_t t_21 = t_20->len;
for (int64_t it_20 = 0; it_20 < t_21; it_20++) { 
v11 = ((uint32_t *)t_20->p)[it_20];
if ((v11 == INT64_C(0))) {
int32_t t_22 = 0;
tn_release(mark); return t_22;
}
}


if (__builtin_expect((uint32_t)v5 != v5, 0)) tn_panic(17, 36171677742, v5, 5);
int32_t t_23 = v10.f0;
int64_t t_24 = ((int64_t)t_23);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 36171677742, t_24, 5);
tn_arr * t_25 = tn_arr_new(8, 4, 36171677742);
((uint32_t *)t_25->p)[0] = v5;
((uint32_t *)t_25->p)[1] = t_24;
((uint32_t *)t_25->p)[2] = INT64_C(0);
((uint32_t *)t_25->p)[3] = INT64_C(0);
((uint32_t *)t_25->p)[4] = INT64_C(0);
((uint32_t *)t_25->p)[5] = INT64_C(0);
((uint32_t *)t_25->p)[6] = INT64_C(0);
((uint32_t *)t_25->p)[7] = INT64_C(0);
v12 = t_25;
int32_t t_26 = v10.f0;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(t_26, 64, &t_27), 0)) tn_panic(217, 36171677743, 0, 0);
v13 = t_27;
v14 = v2;
v15 = v3;
int32_t t_28 = (v6 + 3);
int32_t t_29 = (t_28 / 4);
int64_t l_30 = v12->len; void *d_30 = v12->p;
int64_t l_31 = v1->len; void *d_31 = v1->p;
int64_t l_32 = v9->len; void *d_32 = v9->p;
char *m_33 = tn_mark();
{
for (v16 = 0; v16 < t_29; v16++) { tn_release(m_33);
int64_t t_34 = (int64_t)2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_30, 0)) tn_panic(1, 36171677747, t_34, l_30);
((uint32_t *)d_30)[t_34] = (INT64_C(4) * ((int64_t)v16));
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 4, 7, l_30), 1), 1, 1.0)) {
for (v17 = 4; v17 < 7; v17++) { 
int64_t t_35 = (int64_t)v17;
((uint32_t *)d_30)[t_35] = INT64_C(0);
}
} else {
for (v17 = 4; v17 < 7; v17++) { 
int64_t t_36 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_30, 0)) tn_panic(1, 36171677748, t_36, l_30);
((uint32_t *)d_30)[t_36] = INT64_C(0);
}

}

int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_31, 0)) tn_panic(1, 36171677749, t_37, l_31);
int64_t t_38 = ((uint32_t *)d_31)[t_37];
if (__builtin_expect((int32_t)t_38 != t_38, 0)) tn_panic(17, 36171677749, t_38, 4);
tn_arr * t_39 = tn_arr_new(2, 4, 36171677749);
((int32_t *)t_39->p)[0] = v14;
((int32_t *)t_39->p)[1] = v4;
uint8_t t_40 = f_run_gpu(v0, ((int32_t)t_38), t_39, v12, ((int64_t)v13), INT64_C(1));
if ((!t_40)) {
int32_t t_41 = 0;
tn_release(mark); return t_41;
}
int32_t t_42 = v10.f1;
int32_t t_43 = t_42;
char *m_44 = tn_mark();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_43, l_32), 1), 1, 1.0)) {
for (v18 = 0; v18 < t_43; v18++) { tn_release(m_44);
int32_t t_45 = v10.f1;
f__level_gpu_sort(v12, v8, v9, v18, t_45);
int64_t t_46 = (int64_t)1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_31, 0)) tn_panic(1, 36171677752, t_46, l_31);
int64_t t_47 = ((uint32_t *)d_31)[t_46];
if (__builtin_expect((int32_t)t_47 != t_47, 0)) tn_panic(17, 36171677752, t_47, 4);
tn_arr * t_48 = tn_arr_new(1, 4, 36171677752);
((int32_t *)t_48->p)[0] = v4;
int32_t t_49 = ((int32_t *)d_32)[(int64_t)v18];
int64_t t_50 = (((int64_t)t_49) + INT64_C(255));
int64_t t_51 = INT64_C(256);
uint8_t t_52 = f_run_gpu(v0, ((int32_t)t_47), t_48, v12, ((t_50 / t_51) * INT64_C(64)), INT64_C(1));
if ((!t_52)) {
int32_t t_53 = 0;
tn_release(mark); return t_53;
}
}
} else {
for (v18 = 0; v18 < t_43; v18++) { tn_release(m_44);
int32_t t_54 = v10.f1;
f__level_gpu_sort(v12, v8, v9, v18, t_54);
int64_t t_55 = (int64_t)1;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_31, 0)) tn_panic(1, 36171677752, t_55, l_31);
int64_t t_56 = ((uint32_t *)d_31)[t_55];
if (__builtin_expect((int32_t)t_56 != t_56, 0)) tn_panic(17, 36171677752, t_56, 4);
tn_arr * t_57 = tn_arr_new(1, 4, 36171677752);
((int32_t *)t_57->p)[0] = v4;
int64_t t_58 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_32, 0)) tn_panic(1, 36171677752, t_58, l_32);
int32_t t_59 = ((int32_t *)d_32)[t_58];
int64_t t_60 = (((int64_t)t_59) + INT64_C(255));
int64_t t_61 = INT64_C(256);
uint8_t t_62 = f_run_gpu(v0, ((int32_t)t_56), t_57, v12, ((t_60 / t_61) * INT64_C(64)), INT64_C(1));
if ((!t_62)) {
int32_t t_63 = 0;
tn_release(mark); return t_63;
}
}
tn_release(m_44);
}

int32_t t_64 = v10.f1;
int32_t t_65; if (__builtin_expect(__builtin_sub_overflow(t_64, 1, &t_65), 0)) tn_panic(217, 36171677754, 0, 0);
int32_t t_66 = t_65;
char *m_67 = tn_mark();
{
for (v19 = 0; v19 < t_66; v19++) { tn_release(m_67);
int32_t t_68 = v10.f1;
int32_t t_69; if (__builtin_expect(__builtin_sub_overflow(t_68, 2, &t_69), 0)) tn_panic(217, 36171677755, 0, 0);
int32_t t_70; if (__builtin_expect(__builtin_sub_overflow(t_69, v19, &t_70), 0)) tn_panic(217, 36171677755, 0, 0);
v20 = t_70;
int32_t t_71 = v10.f1;
f__level_gpu_sort(v12, v8, v9, v20, t_71);
int64_t t_72 = (int64_t)2;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_31, 0)) tn_panic(1, 36171677757, t_72, l_31);
int64_t t_73 = ((uint32_t *)d_31)[t_72];
if (__builtin_expect((int32_t)t_73 != t_73, 0)) tn_panic(17, 36171677757, t_73, 4);
tn_arr * t_74 = tn_arr_new(1, 4, 36171677757);
((int32_t *)t_74->p)[0] = v4;
int64_t t_75 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_32, 0)) tn_panic(1, 36171677757, t_75, l_32);
int32_t t_76 = ((int32_t *)d_32)[t_75];
uint8_t t_77 = f_run_gpu(v0, ((int32_t)t_73), t_74, v12, ((int64_t)t_76), INT64_C(1));
if ((!t_77)) {
int32_t t_78 = 0;
tn_release(mark); return t_78;
}
}
tn_release(m_67);
}

int64_t t_79 = (int64_t)3;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_31, 0)) tn_panic(1, 36171677759, t_79, l_31);
int64_t t_80 = ((uint32_t *)d_31)[t_79];
if (__builtin_expect((int32_t)t_80 != t_80, 0)) tn_panic(17, 36171677759, t_80, 4);
tn_arr * t_81 = tn_arr_new(3, 4, 36171677759);
((int32_t *)t_81->p)[0] = v14;
((int32_t *)t_81->p)[1] = v15;
((int32_t *)t_81->p)[2] = v4;
uint8_t t_82 = f_run_gpu(v0, ((int32_t)t_80), t_81, v12, ((int64_t)v13), INT64_C(1));
if ((!t_82)) {
int32_t t_83 = 0;
tn_release(mark); return t_83;
}
v21 = v14;
v14 = v15;
v15 = v21;
}
tn_release(m_33);
}

int32_t t_84 = v14;
tn_release(mark); return t_84;
}
static void f__level_gpu_sort(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4) {
int64_t t_1 = (int64_t)4;
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 36171677768, t_2, v1->len);
int32_t t_3 = ((int32_t *)v1->p)[t_2];
int64_t t_4 = ((int64_t)t_3);
if (__builtin_expect((uint32_t)t_4 != t_4, 0)) tn_panic(17, 36171677768, t_4, 5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 36171677768, t_1, v0->len);
((uint32_t *)v0->p)[t_1] = t_4;
int64_t t_5 = (int64_t)5;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 36171677769, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
int64_t t_8 = ((int64_t)t_7);
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 36171677769, t_8, 5);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 36171677769, t_5, v0->len);
((uint32_t *)v0->p)[t_5] = t_8;
int64_t t_9 = (int64_t)6;
int64_t t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 36171677770, 0, 0);
uint8_t t_12 = (t_11 < v4);
switch (t_12) {
case INT64_C(1):
{
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_13), 0)) tn_panic(217, 36171677770, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 36171677770, t_14, v1->len);
int32_t t_15 = ((int32_t *)v1->p)[t_14];
t_10 = ((int64_t)((int64_t)t_15));
break;
}
default: {
t_10 = INT64_C(4294967295);
break;
}
}
if (__builtin_expect((uint32_t)t_10 != t_10, 0)) tn_panic(17, 36171677770, t_10, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 36171677770, t_9, v0->len);
((uint32_t *)v0->p)[t_9] = t_10;
}
static inline int32_t f__client(tn_arr * v0, int64_t v1) {
int32_t v2;
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643441, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643441, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
int64_t l_4 = v0->len; void *d_4 = v0->p;
int64_t t_5 = 6;
int64_t t_6 = 1;
int64_t t_7 = t_5 + t_6;
int64_t t_8 = INT64_C(0) + t_7;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_8, 0, t_3) && tn_fits(t_8, 0, t_3, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) { 
int64_t t_9 = ((int64_t *)d_4)[(((int64_t)6 + (int64_t)1) + (int64_t)v2)];
if ((t_9 == v1)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_3; v2++) { 
int32_t t_10; if (__builtin_expect(__builtin_add_overflow((6 + 1), v2, &t_10), 0)) tn_panic(217, 7331643442, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643442, t_11, l_4);
int64_t t_12 = ((int64_t *)d_4)[t_11];
if ((t_12 == v1)) {
return v2;
}
}

}

return (-1);
}
static inline int64_t f_subscribe(tn_arr * v0) {
int32_t v1;
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643449, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if ((t_2 >= INT64_C(32))) {
return INT64_C(0);
}
int32_t t_3 = (32 + 2);
int64_t l_4 = v0->len; void *d_4 = v0->p;
{
for (v1 = 0; v1 < t_3; v1++) { 
int64_t t_5 = (int64_t)0;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643451, t_6, l_4);
int64_t t_7 = ((int64_t *)d_4)[t_6];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643451, t_5, l_4);
((int64_t *)d_4)[t_5] = ((t_7 + INT64_C(1)) & INT64_C(4294967295));
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643452, t_8, l_4);
int64_t t_9 = ((int64_t *)d_4)[t_8];
uint8_t t_10 = (t_9 != INT64_C(0));
if (t_10) {
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643452, t_11, l_4);
int64_t t_12 = ((int64_t *)d_4)[t_11];
int32_t t_13 = f__client(v0, t_12);
t_10 = (t_13 < 0);
}
if (t_10) {
break;
}
}

}

int64_t t_14 = (int64_t)6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643454, t_14, v0->len);
int64_t t_15 = ((int64_t *)v0->p)[t_14];
((int64_t *)v0->p)[t_14] = (t_15 + INT64_C(1));
int64_t t_16 = (int64_t)6;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643455, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 7331643455, t_17, 4);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(6, ((int32_t)t_17), &t_18), 0)) tn_panic(217, 7331643455, 0, 0);
int64_t t_19 = (int64_t)t_18;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643455, t_20, v0->len);
int64_t t_21 = ((int64_t *)v0->p)[t_20];
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643455, t_19, v0->len);
((int64_t *)v0->p)[t_19] = t_21;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643456, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
return t_23;
}
static void f_unsubscribe(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__client(v0, v3);
v4 = t_1;
if ((v4 < 0)) {
return;
}
int32_t t_2; if (__builtin_expect(__builtin_add_overflow((6 + 1), v4, &t_2), 0)) tn_panic(217, 7331643462, 0, 0);
int64_t t_3 = (int64_t)t_2;
int64_t t_4 = (int64_t)6;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643462, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 7331643462, t_5, 4);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(6, ((int32_t)t_5), &t_6), 0)) tn_panic(217, 7331643462, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643462, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643462, t_3, v0->len);
((int64_t *)v0->p)[t_3] = t_8;
int64_t t_9 = (int64_t)6;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643463, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
((int64_t *)v0->p)[t_9] = (t_10 - INT64_C(1));
tn_ks = ks; tn_ksd = 0;
f__forget_gpu_times(v0, v1, v3, INT64_C(0), 1);
v5 = 0;
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643466, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 7331643466, t_12, 4);
int32_t t_13 = ((int32_t)t_12);
int64_t l_14 = v2->len; void *d_14 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_13, l_14) && tn_counts_in(v5, INT64_C(1), 0, t_13), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_13; v6++) { 
int64_t t_15 = (int64_t)v6;
int64_t t_16 = ((S_gpu_times_GpuTime *)d_14)[t_15].f2;
if ((t_16 == v3)) {
continue;
}
int64_t t_17 = (int64_t)v5;
S_gpu_times_GpuTime t_18 = ((S_gpu_times_GpuTime *)d_14)[(int64_t)v6];
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_14, 0)) tn_panic(1, 7331643468, t_17, l_14);
((S_gpu_times_GpuTime *)d_14)[t_17] = t_18;
v5 = (v5 + 1);
}
} else {
for (v6 = 0; v6 < t_13; v6++) { 
int64_t t_19 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_14, 0)) tn_panic(1, 7331643467, t_19, l_14);
int64_t t_20 = ((S_gpu_times_GpuTime *)d_14)[t_19].f2;
if ((t_20 == v3)) {
continue;
}
int64_t t_21 = (int64_t)v5;
int64_t t_22 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_14, 0)) tn_panic(1, 7331643468, t_22, l_14);
S_gpu_times_GpuTime t_23 = ((S_gpu_times_GpuTime *)d_14)[t_22];
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_14, 0)) tn_panic(1, 7331643468, t_21, l_14);
((S_gpu_times_GpuTime *)d_14)[t_21] = t_23;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_24), 0)) tn_panic(217, 7331643469, 0, 0);
v5 = t_24;
}

}

int64_t t_25 = (int64_t)3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643471, t_25, v0->len);
((int64_t *)v0->p)[t_25] = ((int64_t)v5);
}
static void f_cancel_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__forget_gpu_times(v0, v1, v2, v3, 0);
}
static void f__forget_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, uint8_t v4) {
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v5 = 0;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643479, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643479, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_counts_in(v5, INT64_C(1), 0, t_3), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_3; v6++) { 
int64_t t_5 = (int64_t)v6;
int64_t t_6 = ((S_gpu_times_FrameTag *)d_4)[t_5].f1;
uint8_t t_7 = (t_6 == v2);
if (t_7) {
uint8_t t_8 = v4;
if (!t_8) {
int64_t t_9 = (int64_t)v6;
int64_t t_10 = ((S_gpu_times_FrameTag *)d_4)[t_9].f2;
t_8 = (t_10 == v3);
}
t_7 = t_8;
}
if (t_7) {
continue;
}
int64_t t_11 = (int64_t)v5;
S_gpu_times_FrameTag t_12 = ((S_gpu_times_FrameTag *)d_4)[(int64_t)v6];
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643481, t_11, l_4);
((S_gpu_times_FrameTag *)d_4)[t_11] = t_12;
v5 = (v5 + 1);
}
} else {
for (v6 = 0; v6 < t_3; v6++) { 
int64_t t_13 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643480, t_13, l_4);
int64_t t_14 = ((S_gpu_times_FrameTag *)d_4)[t_13].f1;
uint8_t t_15 = (t_14 == v2);
if (t_15) {
uint8_t t_16 = v4;
if (!t_16) {
int64_t t_17 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643480, t_17, l_4);
int64_t t_18 = ((S_gpu_times_FrameTag *)d_4)[t_17].f2;
t_16 = (t_18 == v3);
}
t_15 = t_16;
}
if (t_15) {
continue;
}
int64_t t_19 = (int64_t)v5;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643481, t_20, l_4);
S_gpu_times_FrameTag t_21 = ((S_gpu_times_FrameTag *)d_4)[t_20];
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643481, t_19, l_4);
((S_gpu_times_FrameTag *)d_4)[t_19] = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_22), 0)) tn_panic(217, 7331643482, 0, 0);
v5 = t_22;
}

}

int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643484, t_23, v0->len);
((int64_t *)v0->p)[t_23] = ((int64_t)v5);
}
static inline int64_t f_ask_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3) {
int32_t v4;
int64_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643490, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643490, t_2, 4);
v4 = ((int32_t)t_2);
uint8_t t_3 = (v4 >= 64);
if (!t_3) {
int32_t t_4 = f__client(v0, v2);
t_3 = (t_4 < 0);
}
if (t_3) {
return INT64_C(0);
}
v5 = INT64_C(0);
int32_t t_5 = (v4 + 1);
int64_t l_6 = v0->len; void *d_6 = v0->p;
{
for (v6 = 0; v6 < t_5; v6++) { 
int64_t t_7 = (int64_t)1;
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 7331643494, t_8, l_6);
int64_t t_9 = ((int64_t *)d_6)[t_8];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 7331643494, t_7, l_6);
((int64_t *)d_6)[t_7] = ((t_9 + INT64_C(1)) & INT64_C(281474976710655));
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 7331643495, t_10, l_6);
int64_t t_11 = ((int64_t *)d_6)[t_10];
v5 = (((int64_t)((uint64_t)((int64_t)INT64_C(-11910)) << (48 & 63))) | t_11);
int32_t t_12 = f__tagged(v0, v1, v5);
if ((t_12 < 0)) {
break;
}
}

}

int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643498, t_13, v1->len);
((S_gpu_times_FrameTag *)v1->p)[t_13] = ((S_gpu_times_FrameTag){ .f0 = v5, .f1 = v2, .f2 = v3 });
return v5;
}
static inline int32_t f__tagged(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643503, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643503, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) { 
int64_t t_5 = (int64_t)v3;
int64_t t_6 = ((S_gpu_times_FrameTag *)d_4)[t_5].f0;
if ((t_6 == v2)) {
return v3;
}
}
} else {
for (v3 = 0; v3 < t_3; v3++) { 
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643504, t_7, l_4);
int64_t t_8 = ((S_gpu_times_FrameTag *)d_4)[t_7].f0;
if ((t_8 == v2)) {
return v3;
}
}

}

return (-1);
}
static void f_arrive_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5) {
int32_t v6;
S_gpu_times_FrameTag v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__tagged(v0, v1, v3);
v6 = t_1;
if ((v6 < 0)) {
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643513, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
((int64_t *)v0->p)[t_2] = (t_3 + INT64_C(1));
return;
}
int64_t t_4 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643516, t_4, v1->len);
S_gpu_times_FrameTag t_5 = ((S_gpu_times_FrameTag *)v1->p)[t_4];
v7 = t_5;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643517, t_6, v0->len);
int64_t t_7 = ((int64_t *)v0->p)[t_6];
((int64_t *)v0->p)[t_6] = (t_7 - INT64_C(1));
int64_t t_8 = (int64_t)v6;
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643518, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 7331643518, t_10, 4);
int64_t t_11 = (int64_t)((int32_t)t_10);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643518, t_11, v1->len);
S_gpu_times_FrameTag t_12 = ((S_gpu_times_FrameTag *)v1->p)[t_11];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643518, t_8, v1->len);
((S_gpu_times_FrameTag *)v1->p)[t_8] = t_12;
int64_t t_13 = (int64_t)3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643519, t_13, v0->len);
int64_t t_14 = ((int64_t *)v0->p)[t_13];
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 7331643519, t_14, 4);
v8 = ((int32_t)t_14);
v9 = (-1);
v10 = 0;
int32_t t_15 = v8;
int64_t l_16 = v2->len; void *d_16 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_15, l_16) && tn_counts_in(v10, INT64_C(1), 0, t_15), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_15; v11++) { 
int64_t t_17 = (int64_t)v11;
int64_t t_18 = ((S_gpu_times_GpuTime *)d_16)[t_17].f2;
int64_t t_19 = v7.f1;
if ((t_18 != t_19)) {
continue;
}
if ((v10 == 0)) {
v9 = v11;
}
v10 = (v10 + 1);
}
} else {
for (v11 = 0; v11 < t_15; v11++) { 
int64_t t_20 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_16, 0)) tn_panic(1, 7331643523, t_20, l_16);
int64_t t_21 = ((S_gpu_times_GpuTime *)d_16)[t_20].f2;
int64_t t_22 = v7.f1;
if ((t_21 != t_22)) {
continue;
}
if ((v10 == 0)) {
v9 = v11;
}
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_23), 0)) tn_panic(217, 7331643525, 0, 0);
v10 = t_23;
}

}

if ((v10 >= 64)) {
int32_t t_24 = v8;
int64_t l_25 = v2->len; void *d_25 = v2->p;
int32_t t_26 = (v9 + 1);
int64_t t_27 = 1;
int64_t t_28 = INT64_C(0) - t_27;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_28, t_26, t_24, l_25) && tn_fits(INT64_C(0), t_26, t_24, l_25), 1), 1, 1.0)) {
for (v12 = t_26; v12 < t_24; v12++) { 
int64_t t_29 = ((int64_t)v12 - (int64_t)1);
S_gpu_times_GpuTime t_30 = ((S_gpu_times_GpuTime *)d_25)[(int64_t)v12];
((S_gpu_times_GpuTime *)d_25)[t_29] = t_30;
}
} else {
for (v12 = t_26; v12 < t_24; v12++) { 
int64_t t_31 = ((int64_t)v12 - (int64_t)1);
int64_t t_32 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_25, 0)) tn_panic(1, 7331643528, t_32, l_25);
S_gpu_times_GpuTime t_33 = ((S_gpu_times_GpuTime *)d_25)[t_32];
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_25, 0)) tn_panic(1, 7331643528, t_31, l_25);
((S_gpu_times_GpuTime *)d_25)[t_31] = t_33;
}

}

int64_t t_34 = (int64_t)3;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643529, t_34, v0->len);
int64_t t_35 = ((int64_t *)v0->p)[t_34];
((int64_t *)v0->p)[t_34] = (t_35 - INT64_C(1));
int64_t t_36 = (int64_t)5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643530, t_36, v0->len);
int64_t t_37 = ((int64_t *)v0->p)[t_36];
((int64_t *)v0->p)[t_36] = (t_37 + INT64_C(1));
}
int64_t t_38 = (int64_t)3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643532, t_38, v0->len);
int64_t t_39 = ((int64_t *)v0->p)[t_38];
if (__builtin_expect((int32_t)t_39 != t_39, 0)) tn_panic(17, 7331643532, t_39, 4);
int64_t t_40 = (int64_t)((int32_t)t_39);
int64_t t_41 = v7.f2;
int64_t t_42 = v7.f1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v2->len, 0)) tn_panic(1, 7331643532, t_40, v2->len);
((S_gpu_times_GpuTime *)v2->p)[t_40] = ((S_gpu_times_GpuTime){ .f0 = t_41, .f1 = v4, .f2 = t_42, .f3 = v5 });
int64_t t_43 = (int64_t)3;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643533, t_43, v0->len);
int64_t t_44 = ((int64_t *)v0->p)[t_43];
((int64_t *)v0->p)[t_43] = (t_44 + INT64_C(1));
}
static inline int32_t f_take_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
S_gpu_times_GpuTime v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v4 = 0;
v5 = 0;
int64_t t_1 = (int64_t)3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643540, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643540, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
int64_t l_4 = v1->len; void *d_4 = v1->p;
int64_t l_5 = v2->len; void *d_5 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_counts_in(v4, INT64_C(1), 0, t_3) && tn_counts_in(v5, INT64_C(1), 0, t_3), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_3; v6++) { 
S_gpu_times_GpuTime t_6 = ((S_gpu_times_GpuTime *)d_4)[(int64_t)v6];
v7 = t_6;
int64_t t_7 = v7.f2;
if ((t_7 == v3)) {
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 7331643543, t_8, l_5);
((S_gpu_times_GpuTime *)d_5)[t_8] = v7;
v4 = (v4 + 1);
} else {
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643546, t_9, l_4);
((S_gpu_times_GpuTime *)d_4)[t_9] = v7;
v5 = (v5 + 1);
}
}
} else {
for (v6 = 0; v6 < t_3; v6++) { 
int64_t t_10 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643541, t_10, l_4);
S_gpu_times_GpuTime t_11 = ((S_gpu_times_GpuTime *)d_4)[t_10];
v7 = t_11;
int64_t t_12 = v7.f2;
if ((t_12 == v3)) {
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_5, 0)) tn_panic(1, 7331643543, t_13, l_5);
((S_gpu_times_GpuTime *)d_5)[t_13] = v7;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_14), 0)) tn_panic(217, 7331643544, 0, 0);
v4 = t_14;
} else {
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643546, t_15, l_4);
((S_gpu_times_GpuTime *)d_4)[t_15] = v7;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 7331643547, 0, 0);
v5 = t_16;
}
}

}

int64_t t_17 = (int64_t)3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643550, t_17, v0->len);
((int64_t *)v0->p)[t_17] = ((int64_t)v5);
return v4;
}
static inline int64_t f_scope(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
int64_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643566, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643566, t_2, 4);
v3 = ((int32_t)t_2);
uint8_t t_3 = (v3 >= 64);
if (!t_3) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643567, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
t_3 = (t_5 == INT64_C(281474976710655));
}
uint8_t t_6 = t_3;
if (!t_6) {
t_6 = (v2 == INT64_C(0));
}
if (t_6) {
return INT64_C(0);
}
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643568, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
((int64_t *)v0->p)[t_7] = (t_8 + INT64_C(1));
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643569, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
v4 = (((int64_t)((uint64_t)((int64_t)INT64_C(-11909)) << (48 & 63))) | t_10);
int64_t t_11 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643570, t_11, v1->len);
((S_gpu_times_ScopeTag *)v1->p)[t_11] = ((S_gpu_times_ScopeTag){ .f0 = v4, .f1 = v2, .f2 = (0.0), .f3 = 0 });
return v4;
}
static inline int32_t f__part_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643575, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643575, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) { 
int64_t t_5 = (int64_t)v3;
int64_t t_6 = ((S_gpu_times_ScopeTag *)d_4)[t_5].f0;
if ((t_6 == v2)) {
return v3;
}
}
} else {
for (v3 = 0; v3 < t_3; v3++) { 
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643576, t_7, l_4);
int64_t t_8 = ((S_gpu_times_ScopeTag *)d_4)[t_7].f0;
if ((t_8 == v2)) {
return v3;
}
}

}

return (-1);
}
static void f__end_gpu_times(tn_arr * v0, tn_arr * v1, int32_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643582, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
((int64_t *)v0->p)[t_1] = (t_2 - INT64_C(1));
int64_t t_3 = (int64_t)v2;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643583, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 7331643583, t_5, 4);
int64_t t_6 = (int64_t)((int32_t)t_5);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643583, t_6, v1->len);
S_gpu_times_ScopeTag t_7 = ((S_gpu_times_ScopeTag *)v1->p)[t_6];
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643583, t_3, v1->len);
((S_gpu_times_ScopeTag *)v1->p)[t_3] = t_7;
}
static void f_drop_scope(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__part_gpu_times(v0, v1, v2);
v3 = t_1;
if ((v3 >= 0)) {
tn_ks = ks; tn_ksd = 0;
f__end_gpu_times(v0, v1, v3);
}
}
static void f_scope_arrive_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, uint8_t v5) {
int32_t v6;
S_gpu_times_ScopeTag v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if (((v3 >> (48 & 63)) == INT64_C(-11909))) {
int32_t t_1 = f__part_gpu_times(v0, v1, v3);
v6 = t_1;
uint8_t t_2 = (v6 < 0);
if (!t_2) {
int64_t t_3 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643595, t_3, v1->len);
int32_t t_4 = ((S_gpu_times_ScopeTag *)v1->p)[t_3].f3;
t_2 = (t_4 != 0);
}
if (t_2) {
return;
}
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643596, t_5, v1->len);
S_gpu_times_ScopeTag t_6 = ((S_gpu_times_ScopeTag *)v1->p)[t_5];
v7 = t_6;
v7.f2 = v4;
int32_t t_7;
uint8_t t_8 = v5;
switch (t_8) {
case INT64_C(1):
{
t_7 = 2;
break;
}
default: {
t_7 = 1;
break;
}
}
v7.f3 = t_7;
int64_t t_9 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643599, t_9, v1->len);
((S_gpu_times_ScopeTag *)v1->p)[t_9] = v7;
return;
}
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643602, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
if ((t_11 >= INT64_C(128))) {
int64_t t_12 = (int64_t)2;
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643603, t_13, v0->len);
int64_t t_14 = ((int64_t *)v0->p)[t_13];
int64_t t_15 = (t_14 + INT64_C(1));
int64_t t_16 = INT64_C(128);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643603, t_12, v0->len);
((int64_t *)v0->p)[t_12] = (t_15 % t_16);
int64_t t_17 = (int64_t)3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643604, t_17, v0->len);
int64_t t_18 = ((int64_t *)v0->p)[t_17];
((int64_t *)v0->p)[t_17] = (t_18 - INT64_C(1));
}
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643606, t_19, v0->len);
int64_t t_20 = ((int64_t *)v0->p)[t_19];
int64_t t_21 = (int64_t)3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643606, t_21, v0->len);
int64_t t_22 = ((int64_t *)v0->p)[t_21];
int64_t t_23 = (t_20 + t_22);
int64_t t_24 = INT64_C(128);
int64_t t_25 = (int64_t)((int32_t)(t_23 % t_24));
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 7331643606, t_25, v2->len);
((S_gpu_times_GpuTime *)v2->p)[t_25] = ((S_gpu_times_GpuTime){ .f0 = v3, .f1 = v4, .f2 = INT64_C(0), .f3 = v5 });
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643607, t_26, v0->len);
int64_t t_27 = ((int64_t *)v0->p)[t_26];
((int64_t *)v0->p)[t_26] = (t_27 + INT64_C(1));
}
static void f_scope_expire_gpu_times(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = 0;
int64_t l_1 = v1->len; void *d_1 = v1->p;
for (;;) { 
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643613, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 7331643613, t_3, 4);
if (!(v3 < ((int32_t)t_3))) break;
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_1, 0)) tn_panic(1, 7331643614, t_4, l_1);
int64_t t_5 = ((S_gpu_times_ScopeTag *)d_1)[t_4].f1;
if (((v2 - t_5) > INT64_C(240))) {
tn_ks = ks; tn_ksd = 0;
f__end_gpu_times(v0, v1, v3);
} else {
v3 = (v3 + 1);
}
}


}
static inline uint8_t f_scope_take_gpu_times(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3) {
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__part_gpu_times(v0, v1, v3);
v4 = t_1;
uint8_t t_2 = (v4 < 0);
if (!t_2) {
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643622, t_3, v1->len);
int32_t t_4 = ((S_gpu_times_ScopeTag *)v1->p)[t_3].f3;
t_2 = (t_4 == 0);
}
if (t_2) {
return 0;
}
int64_t t_5 = (int64_t)0;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643623, t_6, v1->len);
double t_7 = ((S_gpu_times_ScopeTag *)v1->p)[t_6].f2;
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 7331643623, t_8, v1->len);
int32_t t_9 = ((S_gpu_times_ScopeTag *)v1->p)[t_8].f3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 7331643623, t_5, v2->len);
((S_gpu_times_GpuTime *)v2->p)[t_5] = ((S_gpu_times_GpuTime){ .f0 = v3, .f1 = t_7, .f2 = INT64_C(0), .f3 = (t_9 == 2) });
tn_ks = ks; tn_ksd = 0;
f__end_gpu_times(v0, v1, v4);
return 1;
}
static inline int32_t f_take_old(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643629, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 7331643629, t_2, 4);
v3 = ((int32_t)t_2);
int32_t t_3 = v3;
int64_t l_4 = v2->len; void *d_4 = v2->p;
int64_t l_5 = v0->len; void *d_5 = v0->p;
int64_t l_6 = v1->len; void *d_6 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_3; v4++) { 
int64_t t_7 = (int64_t)v4;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 7331643630, t_8, l_5);
int64_t t_9 = ((int64_t *)d_5)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 7331643630, t_9, 4);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_9), v4, &t_10), 0)) tn_panic(217, 7331643630, 0, 0);
int64_t t_11 = (int64_t)(t_10 % 128);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_6, 0)) tn_panic(1, 7331643630, t_11, l_6);
S_gpu_times_GpuTime t_12 = ((S_gpu_times_GpuTime *)d_6)[t_11];
((S_gpu_times_GpuTime *)d_4)[t_7] = t_12;
}
} else {
for (v4 = 0; v4 < t_3; v4++) { 
int64_t t_13 = (int64_t)v4;
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_5, 0)) tn_panic(1, 7331643630, t_14, l_5);
int64_t t_15 = ((int64_t *)d_5)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 7331643630, t_15, 4);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_15), v4, &t_16), 0)) tn_panic(217, 7331643630, 0, 0);
int64_t t_17 = (int64_t)(t_16 % 128);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_6, 0)) tn_panic(1, 7331643630, t_17, l_6);
S_gpu_times_GpuTime t_18 = ((S_gpu_times_GpuTime *)d_6)[t_17];
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 7331643630, t_13, l_4);
((S_gpu_times_GpuTime *)d_4)[t_13] = t_18;
}

}

int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643631, t_19, v0->len);
((int64_t *)v0->p)[t_19] = INT64_C(0);
int64_t t_20 = (int64_t)3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 7331643632, t_20, v0->len);
((int64_t *)v0->p)[t_20] = INT64_C(0);
return v3;
}
static inline int64_t f_chain_bytes(int32_t v0, int32_t v1) {
int64_t v2;
int32_t v3;
int32_t v4;
uint8_t t_1 = (v0 < 1);
if (!t_1) {
t_1 = (v0 > 4096);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 < 1);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 > 32);
}
if (t_3) {
return INT64_C(0);
}
v2 = INT64_C(0);
v3 = v0;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
if ((v4 > 0)) {
if ((v3 == 1)) {
return INT64_C(0);
}
v3 = (v3 / 2);
}
v2 = (v2 + ((((int64_t)((int64_t)v3)) * ((int64_t)((int64_t)v3))) * INT64_C(4)));
}

}

return v2;
}
static tn_arr * f__lights_page_mips(void) {
tn_arr * v0;
int32_t v1;
double v2;
tn_arr * t_1 = tn_arr_fill(256, &(double){ (0.0) }, 8, 17280532504);
v0 = t_1;
int64_t l_2 = v0->len; void *d_2 = v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 256, l_2), 1), 1, 1.0)) {
for (v1 = 0; v1 < 256; v1++) { 
v2 = (((double)v1) / (255.0));
int64_t t_3 = (int64_t)v1;
double t_4;
uint8_t t_5 = (v2 <= (0.04045));
switch (t_5) {
case INT64_C(1):
{
t_4 = (v2 / (12.92));
break;
}
default: {
t_4 = (f_pow(((v2 + (0.055)) / (1.055)), (2.4)));
break;
}
}
((double *)d_2)[t_3] = t_4;
}
} else {
for (v1 = 0; v1 < 256; v1++) { 
v2 = (((double)v1) / (255.0));
int64_t t_6 = (int64_t)v1;
double t_7;
uint8_t t_8 = (v2 <= (0.04045));
switch (t_8) {
case INT64_C(1):
{
t_7 = (v2 / (12.92));
break;
}
default: {
t_7 = (f_pow(((v2 + (0.055)) / (1.055)), (2.4)));
break;
}
}
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 17280532507, t_6, l_2);
((double *)d_2)[t_6] = t_7;
}

}

return v0;
}
static tn_arr * f__guesses(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
tn_arr * t_1 = tn_arr_fill((4096 + 1), &(int32_t){ 0 }, 4, 17280532514);
v1 = t_1;
v2 = 0;
int32_t t_2 = (4096 + 1);
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
{
for (v3 = 0; v3 < t_2; v3++) { 
for (;;) { 
uint8_t t_5 = (v2 < 255);
if (t_5) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 17280532517, t_6, l_3);
double t_7 = ((double *)d_3)[t_6];
t_5 = ((uint8_t)tn_lt_f64(t_7, (((double)v3) / ((double)4096))));
}
if (!t_5) break;
v2 = (v2 + 1);
}


int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532518, t_8, l_4);
((int32_t *)d_4)[t_8] = v2;
}

}

return v1;
}
static inline int32_t f__rounded_page_mips(double v0) {
int32_t v1;
int32_t t_1 = tn_f2i32(v0);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = ((v0 - ((double)v1)) >= (0.5));
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 17280532525, 0, 0);
t_2 = t_4;
break;
}
default: {
t_2 = v1;
break;
}
}
int32_t t_5 = t_2 < 255 ? t_2 : 255;
return t_5;
}
static inline int32_t f__nearest_page_mips(tn_arr * v0, tn_arr * v1, double v2) {
double v3;
int32_t v4;
double t_1 = tn_max_f64((0.0), v2);
double t_2 = tn_min_f64((1.0), t_1);
v3 = t_2;
int32_t t_3 = tn_f2i32((v3 * ((double)4096)));
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 17280532530, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
v4 = t_5;
for (;;) { 
uint8_t t_6 = (v4 < 255);
if (t_6) {
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532531, t_7, v0->len);
double t_8 = ((double *)v0->p)[t_7];
t_6 = ((uint8_t)tn_lt_f64(t_8, v3));
}
if (!t_6) break;
v4 = (v4 + 1);
}


int32_t t_9;
uint8_t t_10 = (v4 > 0);
if (t_10) {
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_11), 0)) tn_panic(217, 17280532532, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532532, t_12, v0->len);
double t_13 = ((double *)v0->p)[t_12];
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532532, t_14, v0->len);
double t_15 = ((double *)v0->p)[t_14];
t_10 = ((v3 - t_13) <= (t_15 - v3));
}
uint8_t t_16 = t_10;
switch (t_16) {
case INT64_C(1):
{
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_17), 0)) tn_panic(217, 17280532532, 0, 0);
t_9 = t_17;
break;
}
default: {
t_9 = v4;
break;
}
}
return t_9;
}
static void f_build_page_mips(tn_arr * v0, int32_t v1, int32_t v2, uint8_t v3) {
int32_t v4;
tn_arr * v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
char *mark = tn_mark();
if ((v2 < 2)) {
{ tn_release(mark); return; }
}
int64_t a_1 = 0, n_1 = tn_range_len(a_1, 256, 17280532538);
tn_arr *t_1 = tn_arr_new(n_1, 8, 17280532538);
double *o_1 = t_1->p;
struct c_mesh_reduce_241 c_mesh_reduce_241 = { a_1, o_1 };
if (tn_par(w_mesh_reduce_230, &c_mesh_reduce_241, sizeof c_mesh_reduce_241, n_1, 7, 0)) {
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v4 = a_1 + i_1;
o_1[i_1] = (((double)v4) / (255.0));
}
}
v5 = t_1;
tn_arr * t_2;
uint8_t t_3 = v3;
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = f__lights_page_mips();
t_2 = t_4;
break;
}
default: {
t_2 = v5;
break;
}
}
v6 = t_2;
tn_arr * t_5;
uint8_t t_6 = v3;
switch (t_6) {
case INT64_C(1):
{
tn_arr * t_7 = f__guesses(v6);
t_5 = t_7;
break;
}
default: {
tn_arr * t_8 = tn_arr_new(1, 4, 17280532540);
((int32_t *)t_8->p)[0] = 0;
t_5 = t_8;
break;
}
}
v7 = t_5;
v8 = 0;
v9 = v1;
int32_t t_9 = v2;
{
for (v10 = 1; v10 < t_9; v10++) { 
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v9, v9, &t_10), 0)) tn_panic(217, 17280532544, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, 4, &t_11), 0)) tn_panic(217, 17280532544, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v8, t_11, &t_12), 0)) tn_panic(217, 17280532544, 0, 0);
v11 = t_12;
int32_t t_13 = (v9 / 2);
int32_t t_14 = t_13 > 1 ? t_13 : 1;
int32_t t_15 = t_14;
{
for (v12 = 0; v12 < t_15; v12++) { 
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow((v12 * 2), v9, &t_16), 0)) tn_panic(217, 17280532546, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(t_16, 4, &t_17), 0)) tn_panic(217, 17280532546, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v8, t_17, &t_18), 0)) tn_panic(217, 17280532546, 0, 0);
v13 = t_18;
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(v9, 1, &t_19), 0)) tn_panic(217, 17280532547, 0, 0);
int32_t t_20 = ((v12 * 2) + 1);
int32_t t_21 = t_20 < t_19 ? t_20 : t_19;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(t_21, v9, &t_22), 0)) tn_panic(217, 17280532547, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(t_22, 4, &t_23), 0)) tn_panic(217, 17280532547, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v8, t_23, &t_24), 0)) tn_panic(217, 17280532547, 0, 0);
v14 = t_24;
int32_t t_25 = (v9 / 2);
int32_t t_26 = t_25 > 1 ? t_25 : 1;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v12, t_26, &t_27), 0)) tn_panic(217, 17280532548, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(t_27, 4, &t_28), 0)) tn_panic(217, 17280532548, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v11, t_28, &t_29), 0)) tn_panic(217, 17280532548, 0, 0);
v15 = t_29;
if (v3) {
f__light_row(v0, v13, v14, v15, v9, v6, v7, v5);
} else {
f__even_row(v0, v13, v14, v15, v9, v5);
}
}

}

v8 = v11;
int32_t t_30 = (v9 / 2);
int32_t t_31 = t_30 > 1 ? t_30 : 1;
v9 = t_31;
}

}

tn_release(mark);
}
static void f__light_row(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7) {
int32_t v8;
int32_t v9;
int32_t v10;
double v11;
double v12;
double v13;
double v14;
double v15;
int32_t v16;
double v17;
int32_t t_1 = (v4 / 2);
int32_t t_2 = t_1 > 1 ? t_1 : 1;
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = v0->p;
int64_t l_5 = v7->len; void *d_5 = v7->p;
int64_t l_6 = v5->len; void *d_6 = v5->p;
{
for (v8 = 0; v8 < t_3; v8++) { 
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v8, 8, &t_7), 0)) tn_panic(217, 17280532558, 0, 0);
v9 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_8), 0)) tn_panic(217, 17280532559, 0, 0);
int32_t t_9 = ((v8 * 2) + 1);
int32_t t_10 = t_9 < t_8 ? t_9 : t_8;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, 4, &t_11), 0)) tn_panic(217, 17280532559, 0, 0);
v10 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, v9, &t_12), 0)) tn_panic(217, 17280532560, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 17280532560, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532560, t_14, l_4);
int32_t t_15 = ((tn_u8 *)d_4)[t_14];
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532560, t_16, l_5);
double t_17 = ((double *)d_5)[t_16];
v11 = t_17;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v1, v10, &t_18), 0)) tn_panic(217, 17280532561, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 3, &t_19), 0)) tn_panic(217, 17280532561, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532561, t_20, l_4);
int32_t t_21 = ((tn_u8 *)d_4)[t_20];
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532561, t_22, l_5);
double t_23 = ((double *)d_5)[t_22];
v12 = t_23;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v2, v9, &t_24), 0)) tn_panic(217, 17280532562, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 3, &t_25), 0)) tn_panic(217, 17280532562, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532562, t_26, l_4);
int32_t t_27 = ((tn_u8 *)d_4)[t_26];
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532562, t_28, l_5);
double t_29 = ((double *)d_5)[t_28];
v13 = t_29;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v2, v10, &t_30), 0)) tn_panic(217, 17280532563, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 3, &t_31), 0)) tn_panic(217, 17280532563, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532563, t_32, l_4);
int32_t t_33 = ((tn_u8 *)d_4)[t_32];
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532563, t_34, l_5);
double t_35 = ((double *)d_5)[t_34];
v14 = t_35;
v15 = (((v11 + v12) + v13) + v14);
int64_t t_36 = v1;
int64_t t_37 = v9;
int64_t t_38 = t_36 + t_37;
int64_t t_39 = INT64_C(0) + t_38;
int64_t t_40 = v1;
int64_t t_41 = v10;
int64_t t_42 = t_40 + t_41;
int64_t t_43 = INT64_C(0) + t_42;
int64_t t_44 = v2;
int64_t t_45 = v9;
int64_t t_46 = t_44 + t_45;
int64_t t_47 = INT64_C(0) + t_46;
int64_t t_48 = v2;
int64_t t_49 = v10;
int64_t t_50 = t_48 + t_49;
int64_t t_51 = INT64_C(0) + t_50;
int64_t t_52 = v3;
int64_t t_53 = v8;
int64_t t_54 = 4;
int64_t t_55 = t_53 * t_54;
int64_t t_56 = t_52 + t_55;
int64_t t_57 = INT64_C(0) + t_56;
if (__builtin_expect_with_probability(__builtin_expect(t_38 == (int32_t)t_38 && tn_fits_int(t_39, 0, 3) && tn_fits(t_39, 0, 3, l_4) && t_42 == (int32_t)t_42 && tn_fits_int(t_43, 0, 3) && tn_fits(t_43, 0, 3, l_4) && t_46 == (int32_t)t_46 && tn_fits_int(t_47, 0, 3) && tn_fits(t_47, 0, 3, l_4) && t_50 == (int32_t)t_50 && tn_fits_int(t_51, 0, 3) && tn_fits(t_51, 0, 3, l_4) && t_55 == (int32_t)t_55 && t_56 == (int32_t)t_56 && tn_fits_int(t_57, 0, 3) && tn_fits(t_57, 0, 3, l_4), 1), 1, 1.0)) {
for (v16 = 0; v16 < 3; v16++) { 
int32_t t_58 = ((tn_u8 *)d_4)[(((int64_t)v1 + (int64_t)v9) + (int64_t)v16)];
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_59, l_6);
double t_60 = ((double *)d_6)[t_59];
int32_t t_61 = ((tn_u8 *)d_4)[(((int64_t)v1 + (int64_t)v10) + (int64_t)v16)];
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_62, l_6);
double t_63 = ((double *)d_6)[t_62];
int32_t t_64 = ((tn_u8 *)d_4)[(((int64_t)v2 + (int64_t)v9) + (int64_t)v16)];
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_65, l_6);
double t_66 = ((double *)d_6)[t_65];
int32_t t_67 = ((tn_u8 *)d_4)[(((int64_t)v2 + (int64_t)v10) + (int64_t)v16)];
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_68, l_6);
double t_69 = ((double *)d_6)[t_68];
v17 = (((((v11 * t_60) + (v12 * t_63)) + (v13 * t_66)) + (v14 * t_69)) / v15);
int64_t t_70 = (((int64_t)v3 + ((int64_t)v8 * (int64_t)4)) + (int64_t)v16);
int32_t t_71;
uint8_t t_72 = ((uint8_t)tn_lt_f64((0.0), v15));
switch (t_72) {
case INT64_C(1):
{
int32_t t_73 = f__nearest_page_mips(v5, v6, v17);
t_71 = t_73;
break;
}
default: {
t_71 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_71 != t_71, 0)) tn_panic(17, 17280532567, t_71, 1);
((tn_u8 *)d_4)[t_70] = t_71;
}
} else {
for (v16 = 0; v16 < 3; v16++) { 
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v1, v9, &t_74), 0)) tn_panic(217, 17280532566, 0, 0);
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(t_74, v16, &t_75), 0)) tn_panic(217, 17280532566, 0, 0);
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532566, t_76, l_4);
int32_t t_77 = ((tn_u8 *)d_4)[t_76];
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_78, l_6);
double t_79 = ((double *)d_6)[t_78];
int32_t t_80; if (__builtin_expect(__builtin_add_overflow(v1, v10, &t_80), 0)) tn_panic(217, 17280532566, 0, 0);
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(t_80, v16, &t_81), 0)) tn_panic(217, 17280532566, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532566, t_82, l_4);
int32_t t_83 = ((tn_u8 *)d_4)[t_82];
int64_t t_84 = (int64_t)t_83;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_84, l_6);
double t_85 = ((double *)d_6)[t_84];
int32_t t_86; if (__builtin_expect(__builtin_add_overflow(v2, v9, &t_86), 0)) tn_panic(217, 17280532566, 0, 0);
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(t_86, v16, &t_87), 0)) tn_panic(217, 17280532566, 0, 0);
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532566, t_88, l_4);
int32_t t_89 = ((tn_u8 *)d_4)[t_88];
int64_t t_90 = (int64_t)t_89;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_90, l_6);
double t_91 = ((double *)d_6)[t_90];
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(v2, v10, &t_92), 0)) tn_panic(217, 17280532566, 0, 0);
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(t_92, v16, &t_93), 0)) tn_panic(217, 17280532566, 0, 0);
int64_t t_94 = (int64_t)t_93;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532566, t_94, l_4);
int32_t t_95 = ((tn_u8 *)d_4)[t_94];
int64_t t_96 = (int64_t)t_95;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_6, 0)) tn_panic(1, 17280532566, t_96, l_6);
double t_97 = ((double *)d_6)[t_96];
v17 = (((((v11 * t_79) + (v12 * t_85)) + (v13 * t_91)) + (v14 * t_97)) / v15);
int32_t t_98; if (__builtin_expect(__builtin_mul_overflow(v8, 4, &t_98), 0)) tn_panic(217, 17280532567, 0, 0);
int32_t t_99; if (__builtin_expect(__builtin_add_overflow(v3, t_98, &t_99), 0)) tn_panic(217, 17280532567, 0, 0);
int32_t t_100; if (__builtin_expect(__builtin_add_overflow(t_99, v16, &t_100), 0)) tn_panic(217, 17280532567, 0, 0);
int64_t t_101 = (int64_t)t_100;
int32_t t_102;
uint8_t t_103 = ((uint8_t)tn_lt_f64((0.0), v15));
switch (t_103) {
case INT64_C(1):
{
int32_t t_104 = f__nearest_page_mips(v5, v6, v17);
t_102 = t_104;
break;
}
default: {
t_102 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_102 != t_102, 0)) tn_panic(17, 17280532567, t_102, 1);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532567, t_101, l_4);
((tn_u8 *)d_4)[t_101] = t_102;
}

}

int32_t t_105; if (__builtin_expect(__builtin_mul_overflow(v8, 4, &t_105), 0)) tn_panic(217, 17280532569, 0, 0);
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(v3, t_105, &t_106), 0)) tn_panic(217, 17280532569, 0, 0);
int32_t t_107; if (__builtin_expect(__builtin_add_overflow(t_106, 3, &t_107), 0)) tn_panic(217, 17280532569, 0, 0);
int64_t t_108 = (int64_t)t_107;
int32_t t_109 = f__rounded_page_mips(((v15 * (255.0)) / (4.0)));
if (__builtin_expect((uint8_t)t_109 != t_109, 0)) tn_panic(17, 17280532569, t_109, 1);
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532569, t_108, l_4);
((tn_u8 *)d_4)[t_108] = t_109;
}

}

}
static void f__even_row(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t t_1 = (v4 / 2);
int32_t t_2 = t_1 > 1 ? t_1 : 1;
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = v0->p;
int64_t l_5 = v5->len; void *d_5 = v5->p;
{
for (v6 = 0; v6 < t_3; v6++) { 
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v6, 8, &t_6), 0)) tn_panic(217, 17280532576, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, t_6, &t_7), 0)) tn_panic(217, 17280532576, 0, 0);
v7 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_8), 0)) tn_panic(217, 17280532577, 0, 0);
int32_t t_9 = ((v6 * 2) + 1);
int32_t t_10 = t_9 < t_8 ? t_9 : t_8;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, 4, &t_11), 0)) tn_panic(217, 17280532577, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, t_11, &t_12), 0)) tn_panic(217, 17280532577, 0, 0);
v8 = t_12;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v6, 8, &t_13), 0)) tn_panic(217, 17280532578, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, t_13, &t_14), 0)) tn_panic(217, 17280532578, 0, 0);
v9 = t_14;
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_15), 0)) tn_panic(217, 17280532579, 0, 0);
int32_t t_16 = ((v6 * 2) + 1);
int32_t t_17 = t_16 < t_15 ? t_16 : t_15;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(t_17, 4, &t_18), 0)) tn_panic(217, 17280532579, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v2, t_18, &t_19), 0)) tn_panic(217, 17280532579, 0, 0);
v10 = t_19;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_20), 0)) tn_panic(217, 17280532580, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532580, t_21, l_4);
int32_t t_22 = ((tn_u8 *)d_4)[t_21];
v11 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_23), 0)) tn_panic(217, 17280532581, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532581, t_24, l_4);
int32_t t_25 = ((tn_u8 *)d_4)[t_24];
v12 = t_25;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_26), 0)) tn_panic(217, 17280532582, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532582, t_27, l_4);
int32_t t_28 = ((tn_u8 *)d_4)[t_27];
v13 = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_29), 0)) tn_panic(217, 17280532583, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532583, t_30, l_4);
int32_t t_31 = ((tn_u8 *)d_4)[t_30];
v14 = t_31;
v15 = (((v11 + v12) + v13) + v14);
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_32), 0)) tn_panic(217, 17280532585, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v3, t_32, &t_33), 0)) tn_panic(217, 17280532585, 0, 0);
v16 = t_33;
if ((v15 == 0)) {
int64_t t_34 = v16;
int64_t t_35 = INT64_C(0) + t_34;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_35, 0, 4) && tn_fits(t_35, 0, 4, l_4), 1), 1, 1.0)) {
for (v17 = 0; v17 < 4; v17++) { 
int64_t t_36 = ((int64_t)v16 + (int64_t)v17);
((tn_u8 *)d_4)[t_36] = 0;
}
} else {
for (v17 = 0; v17 < 4; v17++) { 
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v16, v17, &t_37), 0)) tn_panic(217, 17280532587, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532587, t_38, l_4);
((tn_u8 *)d_4)[t_38] = 0;
}

}

continue;
}
int64_t t_39 = v7;
int64_t t_40 = INT64_C(0) + t_39;
int64_t t_41 = v8;
int64_t t_42 = INT64_C(0) + t_41;
int64_t t_43 = v9;
int64_t t_44 = INT64_C(0) + t_43;
int64_t t_45 = v10;
int64_t t_46 = INT64_C(0) + t_45;
int64_t t_47 = v16;
int64_t t_48 = INT64_C(0) + t_47;
int64_t t_49 = v7;
int64_t t_50 = INT64_C(0) + t_49;
int64_t t_51 = v8;
int64_t t_52 = INT64_C(0) + t_51;
int64_t t_53 = v9;
int64_t t_54 = INT64_C(0) + t_53;
int64_t t_55 = v10;
int64_t t_56 = INT64_C(0) + t_55;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_40, 0, 3) && tn_fits(t_40, 0, 3, l_4) && tn_fits_int(t_42, 0, 3) && tn_fits(t_42, 0, 3, l_4) && tn_fits_int(t_44, 0, 3) && tn_fits(t_44, 0, 3, l_4) && tn_fits_int(t_46, 0, 3) && tn_fits(t_46, 0, 3, l_4) && tn_fits_int(t_48, 0, 3) && tn_fits(t_48, 0, 3, l_4) && tn_fits_int(t_50, 0, 3) && tn_fits(t_50, 0, 3, l_4) && tn_fits_int(t_52, 0, 3) && tn_fits(t_52, 0, 3, l_4) && tn_fits_int(t_54, 0, 3) && tn_fits(t_54, 0, 3, l_4) && tn_fits_int(t_56, 0, 3) && tn_fits(t_56, 0, 3, l_4), 1), 1, 1.0)) {
for (v18 = 0; v18 < 3; v18++) { 
int32_t t_57 = ((tn_u8 *)d_4)[((int64_t)v7 + (int64_t)v18)];
int32_t t_58 = ((tn_u8 *)d_4)[((int64_t)v8 + (int64_t)v18)];
int32_t t_59 = ((tn_u8 *)d_4)[((int64_t)v9 + (int64_t)v18)];
int32_t t_60 = ((tn_u8 *)d_4)[((int64_t)v10 + (int64_t)v18)];
v19 = ((2 * ((((v11 * t_57) + (v12 * t_58)) + (v13 * t_59)) + (v14 * t_60))) + v15);
int32_t t_61 = (2 * v15);
if (__builtin_expect(t_61 == 0, 0)) tn_panic(2, 17280532592, 0, 0);
v20 = (v19 / t_61);
int64_t t_62 = ((int64_t)v16 + (int64_t)v18);
int32_t t_63;
uint8_t t_64 = (((v20 * 2) * v15) == v19);
switch (t_64) {
case INT64_C(1):
{
int32_t t_65 = ((tn_u8 *)d_4)[((int64_t)v7 + (int64_t)v18)];
int32_t t_66 = ((tn_u8 *)d_4)[((int64_t)v8 + (int64_t)v18)];
int32_t t_67 = ((tn_u8 *)d_4)[((int64_t)v9 + (int64_t)v18)];
int32_t t_68 = ((tn_u8 *)d_4)[((int64_t)v10 + (int64_t)v18)];
int32_t t_69 = f__half_way(v5, v11, v12, v13, v14, t_65, t_66, t_67, t_68);
t_63 = t_69;
break;
}
default: {
t_63 = v20;
break;
}
}
if (__builtin_expect((uint8_t)t_63 != t_63, 0)) tn_panic(17, 17280532593, t_63, 1);
((tn_u8 *)d_4)[t_62] = t_63;
}
} else {
for (v18 = 0; v18 < 3; v18++) { 
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v7, v18, &t_70), 0)) tn_panic(217, 17280532591, 0, 0);
int64_t t_71 = (int64_t)t_70;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532591, t_71, l_4);
int32_t t_72 = ((tn_u8 *)d_4)[t_71];
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(v8, v18, &t_73), 0)) tn_panic(217, 17280532591, 0, 0);
int64_t t_74 = (int64_t)t_73;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532591, t_74, l_4);
int32_t t_75 = ((tn_u8 *)d_4)[t_74];
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v9, v18, &t_76), 0)) tn_panic(217, 17280532591, 0, 0);
int64_t t_77 = (int64_t)t_76;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532591, t_77, l_4);
int32_t t_78 = ((tn_u8 *)d_4)[t_77];
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(v10, v18, &t_79), 0)) tn_panic(217, 17280532591, 0, 0);
int64_t t_80 = (int64_t)t_79;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532591, t_80, l_4);
int32_t t_81 = ((tn_u8 *)d_4)[t_80];
v19 = ((2 * ((((v11 * t_72) + (v12 * t_75)) + (v13 * t_78)) + (v14 * t_81))) + v15);
int32_t t_82 = (2 * v15);
if (__builtin_expect(t_82 == 0, 0)) tn_panic(2, 17280532592, 0, 0);
v20 = (v19 / t_82);
int32_t t_83; if (__builtin_expect(__builtin_add_overflow(v16, v18, &t_83), 0)) tn_panic(217, 17280532593, 0, 0);
int64_t t_84 = (int64_t)t_83;
int32_t t_85;
uint8_t t_86 = (((v20 * 2) * v15) == v19);
switch (t_86) {
case INT64_C(1):
{
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(v7, v18, &t_87), 0)) tn_panic(217, 17280532593, 0, 0);
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532593, t_88, l_4);
int32_t t_89 = ((tn_u8 *)d_4)[t_88];
int32_t t_90; if (__builtin_expect(__builtin_add_overflow(v8, v18, &t_90), 0)) tn_panic(217, 17280532593, 0, 0);
int64_t t_91 = (int64_t)t_90;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532593, t_91, l_4);
int32_t t_92 = ((tn_u8 *)d_4)[t_91];
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v9, v18, &t_93), 0)) tn_panic(217, 17280532593, 0, 0);
int64_t t_94 = (int64_t)t_93;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532593, t_94, l_4);
int32_t t_95 = ((tn_u8 *)d_4)[t_94];
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v10, v18, &t_96), 0)) tn_panic(217, 17280532593, 0, 0);
int64_t t_97 = (int64_t)t_96;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532593, t_97, l_4);
int32_t t_98 = ((tn_u8 *)d_4)[t_97];
int32_t t_99 = f__half_way(v5, v11, v12, v13, v14, t_89, t_92, t_95, t_98);
t_85 = t_99;
break;
}
default: {
t_85 = v20;
break;
}
}
if (__builtin_expect((uint8_t)t_85 != t_85, 0)) tn_panic(17, 17280532593, t_85, 1);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532593, t_84, l_4);
((tn_u8 *)d_4)[t_84] = t_85;
}

}

int32_t t_100; if (__builtin_expect(__builtin_add_overflow(v16, 3, &t_100), 0)) tn_panic(217, 17280532595, 0, 0);
int64_t t_101 = (int64_t)t_100;
int32_t t_102;
uint8_t t_103 = ((v15 % 4) == 2);
switch (t_103) {
case INT64_C(1):
{
int64_t t_104 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532595, t_104, l_5);
double t_105 = ((double *)d_5)[t_104];
int64_t t_106 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532595, t_106, l_5);
double t_107 = ((double *)d_5)[t_106];
int64_t t_108 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532595, t_108, l_5);
double t_109 = ((double *)d_5)[t_108];
int64_t t_110 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_5, 0)) tn_panic(1, 17280532595, t_110, l_5);
double t_111 = ((double *)d_5)[t_110];
int32_t t_112 = f__rounded_page_mips((((((t_105 + t_107) + t_109) + t_111) * (255.0)) / (4.0)));
t_102 = t_112;
break;
}
default: {
int32_t t_113 = (v15 + 2);
t_102 = (t_113 / 4);
break;
}
}
if (__builtin_expect((uint8_t)t_102 != t_102, 0)) tn_panic(17, 17280532595, t_102, 1);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_4, 0)) tn_panic(1, 17280532595, t_101, l_4);
((tn_u8 *)d_4)[t_101] = t_102;
}

}

}
static inline int32_t f__half_way(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8) {
double v9;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int64_t t_3 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_3, v0->len);
double t_4 = ((double *)v0->p)[t_3];
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_5, v0->len);
double t_6 = ((double *)v0->p)[t_5];
int64_t t_7 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_7, v0->len);
double t_8 = ((double *)v0->p)[t_7];
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_9, v0->len);
double t_10 = ((double *)v0->p)[t_9];
int64_t t_11 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_11, v0->len);
double t_12 = ((double *)v0->p)[t_11];
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_13, v0->len);
double t_14 = ((double *)v0->p)[t_13];
int64_t t_15 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_15, v0->len);
double t_16 = ((double *)v0->p)[t_15];
int64_t t_17 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_17, v0->len);
double t_18 = ((double *)v0->p)[t_17];
int64_t t_19 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_19, v0->len);
double t_20 = ((double *)v0->p)[t_19];
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_21, v0->len);
double t_22 = ((double *)v0->p)[t_21];
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 17280532600, t_23, v0->len);
double t_24 = ((double *)v0->p)[t_23];
double t_25 = ((((t_2 * t_4) + (t_6 * t_8)) + (t_10 * t_12)) + (t_14 * t_16)) / (((t_18 + t_20) + t_22) + t_24);
v9 = t_25;
double t_26 = tn_min_f64((1.0), v9);
int32_t t_27 = f__rounded_page_mips((t_26 * (255.0)));
return t_27;
}
static inline uint64_t f__mixed_page_store(uint64_t v0, tn_arr * v1) {
uint64_t v2;
int32_t v3;
v2 = v0;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v3 = ((tn_u8 *)t_1->p)[it_1];
v2 = ((v2 ^ ((uint64_t)((int64_t)v3))) * UINT64_C(1099511628211));
}


return v2;
}
static inline uint64_t f__mixed_number(uint64_t v0, int64_t v1) {
uint64_t v2;
int32_t v3;
v2 = v0;
{
for (v3 = 0; v3 < 8; v3++) { 
v2 = ((v2 ^ ((uint64_t)((v1 >> ((8 * v3) & 63)) & INT64_C(255)))) * UINT64_C(1099511628211));
}

}

return v2;
}
static tn_str * f__hex_page_store(uint64_t v0) {
tn_str * v1;
int32_t v2;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
{
for (v2 = 0; v2 < 16; v2++) { 
static const struct { int32_t len; char d[17]; } s_2 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
uint64_t t_3 = ((v0 >> ((60 - (v2 * 4)) & 63)) & UINT64_C(15));
if (__builtin_expect(t_3 > INT32_MAX, 0)) tn_panic(117, 64609058870, t_3, 4);
int64_t t_4 = (int64_t)((int32_t)t_3);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)((tn_str *)&s_2)->len, 0)) tn_panic(1, 64609058870, t_4, ((tn_str *)&s_2)->len);
int32_t t_5 = (uint8_t)((tn_str *)&s_2)->d[t_4];
tn_str * t_6 = tn_chr(t_5, 64609058870);
v1 = tn_append(v1, own1, t_6); own1 = 1;
}

}

own1 = 0;
return v1;
}
static inline int32_t f__inner_page_store(tn_arr * v0) {
int64_t t_1 = (int64_t)8;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058874, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058874, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int64_t t_5 = (t_2 - (INT64_C(2) * t_4));
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 64609058874, t_5, 4);
return ((int32_t)t_5);
}
static inline int32_t f__tiles_page_store(int32_t v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v0, 1, &t_1), 0)) tn_panic(217, 64609058876, 0, 0);
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 64609058876, 0, 0);
if (__builtin_expect(v1 == -1 && t_1 == INT32_MIN, 0)) tn_panic(3, 64609058876, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(1, (t_1 / v1), &t_2), 0)) tn_panic(217, 64609058876, 0, 0);
return t_2;
}
static inline int32_t f__half_page_store(int32_t v0) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v0, 1, &t_1), 0)) tn_panic(217, 64609058878, 0, 0);
return (t_1 / 2);
}
static inline int32_t f__mips(int32_t v0) {
int32_t v1;
int32_t v2;
v1 = v0;
v2 = 1;
for (;;) { 
if (!(v1 > 1)) break;
int32_t t_1 = f__half_page_store(v1);
v1 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_2), 0)) tn_panic(217, 64609058885, 0, 0);
v2 = t_2;
}


return v2;
}
static inline int64_t f__count_page_store(tn_arr * v0, int64_t v1) {
int32_t v2;
int32_t v3;
int64_t v4;
int32_t v5;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058892, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 64609058892, t_2, 4);
v2 = ((int32_t)t_2);
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058893, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 64609058893, t_4, 4);
v3 = ((int32_t)t_4);
v4 = INT64_C(0);
int64_t t_5 = (int64_t)6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058895, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 64609058895, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
int64_t l_8 = v0->len; void *d_8 = v0->p;
{
for (v5 = 0; v5 < t_7; v5++) { 
int32_t t_9 = f__inner_page_store(v0);
int32_t t_10 = f__tiles_page_store(v2, t_9);
int32_t t_11 = f__inner_page_store(v0);
int32_t t_12 = f__tiles_page_store(v3, t_11);
int64_t t_13 = (int64_t)7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_8, 0)) tn_panic(1, 64609058896, t_13, l_8);
int64_t t_14 = ((int64_t *)d_8)[t_13];
v4 = (v4 + ((((int64_t)((int64_t)t_10)) * ((int64_t)t_12)) * t_14));
if ((v4 > v1)) {
return INT64_C(-1);
}
int32_t t_15 = f__half_page_store(v2);
v2 = t_15;
int32_t t_16 = f__half_page_store(v3);
v3 = t_16;
}

}

return v4;
}
static inline int64_t f__page_bytes(tn_arr * v0) {
int64_t t_1 = (int64_t)8;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058904, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)8;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058904, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
return ((t_2 * t_4) * INT64_C(4));
}
static tn_str * f__folder(tn_str * v0, int32_t v1, int32_t v2) {
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 47,109,0 } };
_Alignas(8) char b_2[72];
tn_str * t_3 = tn_str_int_at(b_2, v1);
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 47,108,0 } };
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, v2);
tn_str * t_7 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_1), t_3, ((tn_str *)&s_4), t_6 }, 5);
return t_7;
}
static tn_str * f__file_page_store(tn_str * v0, int32_t v1, int32_t v2) {
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 47,120,0 } };
_Alignas(8) char b_2[72];
tn_str * t_3 = tn_str_int_at(b_2, v1);
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 95,121,0 } };
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, v2);
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 46,114,103,98,97,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_1), t_3, ((tn_str *)&s_4), t_6, ((tn_str *)&s_7) }, 6);
return t_8;
}
static tn_str * f__manifest(tn_arr * v0) {
tn_arr * v1;
tn_str * v2;
static const struct { int32_t len; char d[6]; } s_1 = { 5, { 99,108,97,109,112,0 } };
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,112,101,97,116,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 109,105,114,114,111,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(3, 8, 64609058913);
#else
tn_arr * t_4 = tn_arr_new(3, 4, 64609058913);
#endif
((tn_str * *)t_4->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_4->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_4->p)[2] = ((tn_str *)&s_3);
v1 = t_4;
static const struct { int32_t len; char d[3]; } s_5 = { 2, { 123,10,0 } };
static const struct { int32_t len; char d[14]; } s_6 = { 13, { 32,32,34,115,99,104,101,109,97,34,58,32,34,0 } };
static const struct { int32_t len; char d[25]; } s_7 = { 24, { 97,105,118,101,114,115,101,46,118,116,46,100,105,115,107,45,112,97,103,101,115,46,118,49,0 } };
static const struct { int32_t len; char d[39]; } s_8 = { 38, { 34,44,10,32,32,34,102,111,114,109,97,116,34,58,32,34,82,71,66,65,56,34,44,10,32,32,34,114,101,118,105,115,105,111,110,34,58,32,0 } };
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058914, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
tn_str * t_11 = tn_str_u64(((uint64_t)t_10));
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 44,10,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), ((tn_str *)&s_6), ((tn_str *)&s_7), ((tn_str *)&s_8), t_11, ((tn_str *)&s_12) }, 6);
v2 = t_13;
static const struct { int32_t len; char d[24]; } s_14 = { 23, { 32,32,34,99,111,110,116,101,110,116,72,97,115,104,70,78,86,54,52,34,58,32,34,0 } };
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058915, t_15, v0->len);
int64_t t_16 = ((int64_t *)v0->p)[t_15];
tn_str * t_17 = f__hex_page_store(((uint64_t)t_16));
static const struct { int32_t len; char d[4]; } s_18 = { 3, { 34,44,10,0 } };
tn_str * t_19 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_14), t_17, ((tn_str *)&s_18) }, 4);
v2 = t_19;
static const struct { int32_t len; char d[12]; } s_20 = { 11, { 32,32,34,119,105,100,116,104,34,58,32,0 } };
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058916, t_21, v0->len);
int64_t t_22 = ((int64_t *)v0->p)[t_21];
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_int_at(b_23, t_22);
static const struct { int32_t len; char d[13]; } s_25 = { 12, { 44,32,34,104,101,105,103,104,116,34,58,32,0 } };
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058916, t_26, v0->len);
int64_t t_27 = ((int64_t *)v0->p)[t_26];
_Alignas(8) char b_28[72];
tn_str * t_29 = tn_str_int_at(b_28, t_27);
static const struct { int32_t len; char d[15]; } s_30 = { 14, { 44,10,32,32,34,116,105,108,101,115,88,34,58,32,0 } };
int64_t t_31 = (int64_t)4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058916, t_31, v0->len);
int64_t t_32 = ((int64_t *)v0->p)[t_31];
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, t_32);
static const struct { int32_t len; char d[13]; } s_35 = { 12, { 44,32,34,116,105,108,101,115,89,34,58,32,0 } };
int64_t t_36 = (int64_t)5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058916, t_36, v0->len);
int64_t t_37 = ((int64_t *)v0->p)[t_36];
_Alignas(8) char b_38[72];
tn_str * t_39 = tn_str_int_at(b_38, t_37);
static const struct { int32_t len; char d[3]; } s_40 = { 2, { 44,10,0 } };
tn_str * t_41 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_20), t_24, ((tn_str *)&s_25), t_29, ((tn_str *)&s_30), t_34, ((tn_str *)&s_35), t_39, ((tn_str *)&s_40) }, 10);
v2 = t_41;
static const struct { int32_t len; char d[16]; } s_42 = { 15, { 32,32,34,109,105,112,76,101,118,101,108,115,34,58,32,0 } };
int64_t t_43 = (int64_t)6;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058917, t_43, v0->len);
int64_t t_44 = ((int64_t *)v0->p)[t_43];
_Alignas(8) char b_45[72];
tn_str * t_46 = tn_str_int_at(b_45, t_44);
static const struct { int32_t len; char d[20]; } s_47 = { 19, { 44,32,34,118,105,114,116,117,97,108,76,97,121,101,114,115,34,58,32,0 } };
int64_t t_48 = (int64_t)7;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058917, t_48, v0->len);
int64_t t_49 = ((int64_t *)v0->p)[t_48];
_Alignas(8) char b_50[72];
tn_str * t_51 = tn_str_int_at(b_50, t_49);
static const struct { int32_t len; char d[25]; } s_52 = { 24, { 44,10,32,32,34,112,104,121,115,105,99,97,108,80,97,103,101,83,105,122,101,34,58,32,0 } };
int64_t t_53 = (int64_t)8;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058917, t_53, v0->len);
int64_t t_54 = ((int64_t *)v0->p)[t_53];
_Alignas(8) char b_55[72];
tn_str * t_56 = tn_str_int_at(b_55, t_54);
static const struct { int32_t len; char d[13]; } s_57 = { 12, { 44,32,34,103,117,116,116,101,114,34,58,32,0 } };
int64_t t_58 = (int64_t)9;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058917, t_58, v0->len);
int64_t t_59 = ((int64_t *)v0->p)[t_58];
_Alignas(8) char b_60[72];
tn_str * t_61 = tn_str_int_at(b_60, t_59);
static const struct { int32_t len; char d[3]; } s_62 = { 2, { 44,10,0 } };
tn_str * t_63 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_42), t_46, ((tn_str *)&s_47), t_51, ((tn_str *)&s_52), t_56, ((tn_str *)&s_57), t_61, ((tn_str *)&s_62) }, 10);
v2 = t_63;
static const struct { int32_t len; char d[23]; } s_64 = { 22, { 32,32,34,105,110,116,101,114,105,111,114,80,97,103,101,83,105,122,101,34,58,32,0 } };
int32_t t_65 = f__inner_page_store(v0);
_Alignas(8) char b_66[72];
tn_str * t_67 = tn_str_int_at(b_66, t_65);
static const struct { int32_t len; char d[18]; } s_68 = { 17, { 44,10,32,32,34,112,97,103,101,67,111,117,110,116,34,58,32,0 } };
int64_t t_69 = (int64_t)12;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058918, t_69, v0->len);
int64_t t_70 = ((int64_t *)v0->p)[t_69];
_Alignas(8) char b_71[72];
tn_str * t_72 = tn_str_int_at(b_71, t_70);
static const struct { int32_t len; char d[21]; } s_73 = { 20, { 44,10,32,32,34,97,114,99,104,105,118,101,66,121,116,101,115,34,58,32,0 } };
int64_t t_74 = (int64_t)13;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058918, t_74, v0->len);
int64_t t_75 = ((int64_t *)v0->p)[t_74];
_Alignas(8) char b_76[72];
tn_str * t_77 = tn_str_int_at(b_76, t_75);
tn_str * t_78 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_64), t_67, ((tn_str *)&s_68), t_72, ((tn_str *)&s_73), t_77 }, 7);
v2 = t_78;
int64_t t_79 = (int64_t)10;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058919, t_79, v0->len);
int64_t t_80 = ((int64_t *)v0->p)[t_79];
uint8_t t_81 = (t_80 != INT64_C(0));
if (!t_81) {
int64_t t_82 = (int64_t)11;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058919, t_82, v0->len);
int64_t t_83 = ((int64_t *)v0->p)[t_82];
t_81 = (t_83 != INT64_C(0));
}
if (t_81) {
static const struct { int32_t len; char d[18]; } s_84 = { 17, { 44,10,32,32,34,97,100,100,114,101,115,115,85,34,58,32,34,0 } };
int64_t t_85 = (int64_t)10;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058920, t_85, v0->len);
int64_t t_86 = ((int64_t *)v0->p)[t_85];
if (__builtin_expect((int32_t)t_86 != t_86, 0)) tn_panic(17, 64609058920, t_86, 4);
int64_t t_87 = (int64_t)((int32_t)t_86);
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058920, t_87, v1->len);
tn_str * t_88 = ((tn_str * *)v1->p)[t_87];
static const struct { int32_t len; char d[19]; } s_89 = { 18, { 34,44,10,32,32,34,97,100,100,114,101,115,115,86,34,58,32,34,0 } };
int64_t t_90 = (int64_t)11;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058920, t_90, v0->len);
int64_t t_91 = ((int64_t *)v0->p)[t_90];
if (__builtin_expect((int32_t)t_91 != t_91, 0)) tn_panic(17, 64609058920, t_91, 4);
int64_t t_92 = (int64_t)((int32_t)t_91);
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058920, t_92, v1->len);
tn_str * t_93 = ((tn_str * *)v1->p)[t_92];
static const struct { int32_t len; char d[2]; } s_94 = { 1, { 34,0 } };
tn_str * t_95 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_84), t_88, ((tn_str *)&s_89), t_93, ((tn_str *)&s_94) }, 6);
v2 = t_95;
}
static const struct { int32_t len; char d[4]; } s_96 = { 3, { 10,125,10,0 } };
tn_str * t_97 = tn_concat(v2, ((tn_str *)&s_96));
return t_97;
}
static tn_str * f__write_row_page_store(tn_str * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5) {
tn_arr * v6;
int32_t v7;
tn_str * v8;
int64_t t_1 = f__page_bytes(v1);
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 64609058927, t_1, 4);
tn_arr * t_2 = tn_arr_fill(((int32_t)t_1), &(uint8_t){ 0 }, 1, 64609058927);
v6 = t_2;
int32_t t_3 = f__inner_page_store(v1);
int32_t t_4 = f__tiles_page_store(v3, t_3);
int32_t t_5 = t_4;
int64_t l_6 = v1->len; void *d_6 = v1->p;
char *m_7 = tn_mark();
{
for (v7 = 0; v7 < t_5; v7++) { tn_release(m_7);
int64_t t_8 = (int64_t)8;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 64609058929, t_8, l_6);
int64_t t_9 = ((int64_t *)d_6)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 64609058929, t_9, 4);
int64_t t_10 = (int64_t)9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 64609058929, t_10, l_6);
int64_t t_11 = ((int64_t *)d_6)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 64609058929, t_11, 4);
int64_t t_12 = (int64_t)10;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_6, 0)) tn_panic(1, 64609058929, t_12, l_6);
int64_t t_13 = ((int64_t *)d_6)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 64609058929, t_13, 4);
int64_t t_14 = (int64_t)11;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_6, 0)) tn_panic(1, 64609058929, t_14, l_6);
int64_t t_15 = ((int64_t *)d_6)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 64609058929, t_15, 4);
f_cut_page_archive(v2, v3, v4, v6, ((int32_t)t_9), ((int32_t)t_11), v7, v5, ((int32_t)t_13), ((int32_t)t_15));
tn_str * t_16 = f__file_page_store(v0, v7, v5);
tn_str * t_17 = tn_str_bytes(v6);
tn_enum * t_18 = f_write_fs(t_16, t_17);
tn_enum * t_19 = t_18;
switch (t_19->tag) {
case INT64_C(0):
{
continue;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_13 *)t_19)->f0;
#else
v8 = ((V_ea9277c9_13 *)t_19)->f0;
#endif
return v8;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_7);
}

static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
return ((tn_str *)&s_20);
}
static tn_enum * f__write_layer(tn_str * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_arr * v8;
tn_str * v9;
tn_str * v10;
tn_arr * v11;
int32_t v12;
int32_t v13;
tn_arr * v14;
int32_t v15;
tn_str * v16;
int64_t v17;
int64_t v18;
tn_arr * v19;
v4 = v2;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058938, t_1, v1->len);
int64_t t_2 = ((int64_t *)v1->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 64609058938, t_2, 4);
v5 = ((int32_t)t_2);
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058939, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 64609058939, t_4, 4);
v6 = ((int32_t)t_4);
int64_t t_5 = (int64_t)6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058940, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 64609058940, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
int64_t l_8 = v1->len; void *d_8 = v1->p;
{
for (v7 = 0; v7 < t_7; v7++) { 
if ((v7 > 0)) {
int32_t t_9 = f__half_page_store(v5);
int32_t t_10 = f__half_page_store(v6);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 64609058942, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(t_11, 4, &t_12), 0)) tn_panic(217, 64609058942, 0, 0);
tn_arr * t_13 = tn_arr_fill(t_12, &(uint8_t){ 0 }, 1, 64609058942);
v8 = t_13;
int64_t t_14 = (int64_t)10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_8, 0)) tn_panic(1, 64609058943, t_14, l_8);
int64_t t_15 = ((int64_t *)d_8)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 64609058943, t_15, 4);
int64_t t_16 = (int64_t)11;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 64609058943, t_16, l_8);
int64_t t_17 = ((int64_t *)d_8)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 64609058943, t_17, 4);
f_halve_page_archive(v4, v5, v6, v8, ((int32_t)t_15), ((int32_t)t_17));
v4 = v8;
int32_t t_18 = f__half_page_store(v5);
v5 = t_18;
int32_t t_19 = f__half_page_store(v6);
v6 = t_19;
}
tn_str * t_20 = f__folder(v0, v7, v3);
v9 = t_20;
tn_enum * t_21 = f_make_dir(v9);
tn_enum * t_22 = t_21;
switch (t_22->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_13 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_93a359bc_13));
#else
v10 = ((V_ea9277c9_13 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_23->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_23)->f0 = v10;
#else
((V_ea9277c9_13 *)t_23)->f0 = v10;
#endif
return t_23;
break;
}
default: __builtin_unreachable();
}
v11 = v4;
v12 = v5;
v13 = v6;
int32_t t_24 = f__inner_page_store(v1);
int32_t t_25 = f__tiles_page_store(v6, t_24);
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_27 = tn_arr_fill(t_25, &(tn_str *){ ((tn_str *)&s_26) }, 8, 64609058953);
#else
tn_arr * t_27 = tn_arr_fill(t_25, &(tn_str *){ ((tn_str *)&s_26) }, 4, 64609058953);
#endif
v14 = t_27;
int32_t t_28 = v14->len;
#if __SIZEOF_POINTER__ == 8
void * t_29 = tn_alloc(48);
#else
void * t_29 = tn_alloc(32);
#endif
*(void **)t_29 = (void *)f__write_layer_parallel_for;
*(tn_arr * *)((char *)t_29 + 8) = v14;
#if __SIZEOF_POINTER__ == 8
*(tn_str * *)((char *)t_29 + 16) = v9;
*(tn_arr * *)((char *)t_29 + 24) = v1;
*(tn_arr * *)((char *)t_29 + 32) = v11;
*(int32_t *)((char *)t_29 + 40) = v12;
*(int32_t *)((char *)t_29 + 44) = v13;
#else
*(tn_str * *)((char *)t_29 + 12) = v9;
*(tn_arr * *)((char *)t_29 + 16) = v1;
*(tn_arr * *)((char *)t_29 + 20) = v11;
*(int32_t *)((char *)t_29 + 24) = v12;
*(int32_t *)((char *)t_29 + 28) = v13;
#endif
tn_conc((int64_t)(0), (int64_t)(((int64_t)0)), (int64_t)(((int64_t)t_28)), (int64_t)(intptr_t)(t_29), (int64_t)(768));
tn_arr * t_30 = v14;
int32_t t_31 = t_30->len;
char *m_32 = tn_mark();
for (int64_t it_30 = 0; it_30 < t_31; it_30++) { tn_release(m_32);
v16 = ((tn_str * *)t_30->p)[it_30];
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v16, ((tn_str *)&s_33)))) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_34 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_34 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_34->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_34)->f0 = v16;
#else
((V_ea9277c9_13 *)t_34)->f0 = v16;
#endif
return t_34;
}
}
tn_release(m_32);

}

}

return ((tn_enum *)&tags[0]);
}
static tn_str * f__wrong_shape(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
int32_t t_1 = v2->len;
v4 = (t_1 / 3);
int64_t t_2 = (int64_t)8;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058964, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
v5 = t_3;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
uint8_t t_5 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_4)));
if (!t_5) {
t_5 = (v4 < 1);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v4 > 16);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v5 < INT64_C(4));
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v5 > INT64_C(4096));
}
uint8_t t_9 = t_8;
if (!t_9) {
int64_t t_10 = (int64_t)9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058965, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
t_9 = (t_11 < INT64_C(0));
}
uint8_t t_12 = t_9;
if (!t_12) {
int64_t t_13 = (int64_t)9;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058965, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
t_12 = ((t_14 * INT64_C(2)) >= v5);
}
uint8_t t_15 = t_12;
if (!t_15) {
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 64609058965, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
t_15 = (t_17 == INT64_C(0));
}
uint8_t t_18 = t_15;
if (!t_18) {
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 64609058966, t_19, v3->len);
int64_t t_20 = ((int64_t *)v3->p)[t_19];
t_18 = (t_20 == INT64_C(0));
}
uint8_t t_21 = t_18;
if (!t_21) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 64609058966, t_22, v3->len);
int64_t t_23 = ((int64_t *)v3->p)[t_22];
t_21 = (t_23 == INT64_C(0));
}
uint8_t t_24 = t_21;
if (!t_24) {
int64_t t_25 = (int64_t)10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058966, t_25, v1->len);
int64_t t_26 = ((int64_t *)v1->p)[t_25];
t_24 = (t_26 > INT64_C(2));
}
uint8_t t_27 = t_24;
if (!t_27) {
int64_t t_28 = (int64_t)11;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058966, t_28, v1->len);
int64_t t_29 = ((int64_t *)v1->p)[t_28];
t_27 = (t_29 > INT64_C(2));
}
if (t_27) {
static const struct { int32_t len; char d[44]; } s_30 = { 43, { 105,110,118,97,108,105,100,32,86,84,32,97,114,99,104,105,118,101,32,108,97,121,111,117,116,44,32,103,117,116,116,101,114,32,111,114,32,98,117,100,103,101,116,0 } };
return ((tn_str *)&s_30);
}
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609058969, t_31, v2->len);
int64_t t_32 = ((int64_t *)v2->p)[t_31];
v6 = t_32;
int64_t t_33 = (int64_t)1;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609058970, t_33, v2->len);
int64_t t_34 = ((int64_t *)v2->p)[t_33];
v7 = t_34;
int32_t t_35 = f__inner_page_store(v1);
int64_t t_36 = ((int64_t)INT64_C(1048576));
int64_t t_37 = (((int64_t)INT64_C(2048)) * ((int64_t)t_35));
int64_t t_38 = t_37 < t_36 ? t_37 : t_36;
v8 = t_38;
uint8_t t_39 = (v6 < INT64_C(1));
if (!t_39) {
t_39 = (v7 < INT64_C(1));
}
uint8_t t_40 = t_39;
if (!t_40) {
t_40 = (v6 > v8);
}
uint8_t t_41 = t_40;
if (!t_41) {
t_41 = (v7 > v8);
}
if (t_41) {
static const struct { int32_t len; char d[47]; } s_42 = { 46, { 86,84,32,115,111,117,114,99,101,32,100,105,109,101,110,115,105,111,110,115,32,111,117,116,115,105,100,101,32,112,97,103,101,32,99,111,100,101,99,32,108,105,109,105,116,115,0 } };
return ((tn_str *)&s_42);
}
int64_t t_43 = (int64_t)2;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v3->len, 0)) tn_panic(1, 64609058973, t_43, v3->len);
int64_t t_44 = ((int64_t *)v3->p)[t_43];
int64_t t_45 = INT64_C(4);
int64_t t_46 = (t_44 / t_45);
int64_t t_47 = ((int64_t)v4);
uint8_t t_48 = ((v6 * v7) > (t_46 / t_47));
if (!t_48) {
t_48 = (((v6 * v7) * INT64_C(4)) > INT64_C(2147418112));
}
if (t_48) {
static const struct { int32_t len; char d[48]; } s_49 = { 47, { 86,84,32,115,111,117,114,99,101,32,101,120,99,101,101,100,115,32,99,117,109,117,108,97,116,105,118,101,32,115,111,117,114,99,101,32,98,121,116,101,32,98,117,100,103,101,116,0 } };
return ((tn_str *)&s_49);
}
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
return ((tn_str *)&s_50);
}
static tn_str * f__wrong_size(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058980, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if ((t_2 > INT64_C(30))) {
static const struct { int32_t len; char d[36]; } s_3 = { 35, { 86,84,32,109,105,112,32,99,111,117,110,116,32,101,120,99,101,101,100,115,32,102,101,101,100,98,97,99,107,32,99,111,100,101,99,0 } };
return ((tn_str *)&s_3);
}
int64_t t_4 = (int64_t)12;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058981, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
int64_t t_7 = f__count_page_store(v0, t_6);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058981, t_4, v0->len);
((int64_t *)v0->p)[t_4] = t_7;
int64_t t_8 = (int64_t)12;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058982, t_8, v0->len);
int64_t t_9 = ((int64_t *)v0->p)[t_8];
if ((t_9 < INT64_C(0))) {
static const struct { int32_t len; char d[31]; } s_10 = { 30, { 86,84,32,97,114,99,104,105,118,101,32,101,120,99,101,101,100,115,32,112,97,103,101,32,98,117,100,103,101,116,0 } };
return ((tn_str *)&s_10);
}
int64_t t_11 = (int64_t)12;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058983, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609058983, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
int64_t t_15 = f__page_bytes(v0);
if (__builtin_expect(t_15 == 0, 0)) tn_panic(2, 64609058983, 0, 0);
if (__builtin_expect(t_15 == -1 && t_14 == INT64_MIN, 0)) tn_panic(3, 64609058983, 0, 0);
if ((t_12 > (t_14 / t_15))) {
static const struct { int32_t len; char d[39]; } s_16 = { 38, { 86,84,32,97,114,99,104,105,118,101,32,101,120,99,101,101,100,115,32,111,110,45,100,105,115,107,32,98,121,116,101,32,98,117,100,103,101,116,0 } };
return ((tn_str *)&s_16);
}
int64_t t_17 = (int64_t)13;
int64_t t_18 = (int64_t)12;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058984, t_18, v0->len);
int64_t t_19 = ((int64_t *)v0->p)[t_18];
int64_t t_20 = f__page_bytes(v0);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 64609058984, t_17, v0->len);
((int64_t *)v0->p)[t_17] = (t_19 * t_20);
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
return ((tn_str *)&s_21);
}
static tn_enum * f__publish(tn_str * v0, tn_str * v1, tn_str * v2, tn_arr * v3, void * v4) {
int32_t v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 64609058989, t_1, v3->len);
int64_t t_2 = ((int64_t *)v3->p)[t_1];
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 64609058989, t_3, v3->len);
int64_t t_4 = ((int64_t *)v3->p)[t_3];
int64_t t_5 = ((t_2 * t_4) * INT64_C(4));
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 64609058989, t_5, 4);
v5 = ((int32_t)t_5);
int64_t t_6 = (int64_t)7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 64609058990, t_6, v3->len);
int64_t t_7 = ((int64_t *)v3->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 64609058990, t_7, 4);
int32_t t_8 = ((int32_t)t_7);
{
for (v6 = 0; v6 < t_8; v6++) { 
void * t_9 = ((void * (*)(void *, int32_t))*(void **)v4)(v4, v6);
tn_arr * t_10 = f_bytes_c(t_9, v5);
tn_enum * t_11 = f__write_layer(v1, v3, t_10, v6);
tn_enum * t_12 = t_11;
switch (t_12->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_13 *)t_12)->f0;
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_13));
#else
v7 = ((V_ea9277c9_13 *)t_12)->f0;
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_13)->f0 = v7;
#else
((V_ea9277c9_13 *)t_13)->f0 = v7;
#endif
return t_13;
break;
}
default: __builtin_unreachable();
}
}

}

static const struct { int32_t len; char d[15]; } s_14 = { 14, { 47,109,97,110,105,102,101,115,116,46,106,115,111,110,0 } };
tn_str * t_15 = tn_concat(v1, ((tn_str *)&s_14));
tn_enum * t_16 = f_write_fs(t_15, v2);
tn_enum * t_17 = t_16;
switch (t_17->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_13 *)t_17)->f0;
tn_enum * t_18 = tn_alloc(sizeof(V_93a359bc_13));
#else
v8 = ((V_ea9277c9_13 *)t_17)->f0;
tn_enum * t_18 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_18->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_18)->f0 = v8;
#else
((V_ea9277c9_13 *)t_18)->f0 = v8;
#endif
return t_18;
break;
}
default: __builtin_unreachable();
}
tn_enum * t_19 = f_rename_fs(v1, v0);
tn_enum * t_20 = t_19;
switch (t_20->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_13 *)t_20)->f0;
tn_enum * t_21 = tn_alloc(sizeof(V_93a359bc_13));
#else
v9 = ((V_ea9277c9_13 *)t_20)->f0;
tn_enum * t_21 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_21)->f0 = v9;
#else
((V_ea9277c9_13 *)t_21)->f0 = v9;
#endif
return t_21;
break;
}
default: __builtin_unreachable();
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__write_page_store(tn_str * v0, tn_str * v1, tn_str * v2, tn_arr * v3, void * v4) {
tn_str * v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
tn_enum * t_1 = f_make_dir(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_13 *)t_2)->f0;
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_13));
#else
v5 = ((V_ea9277c9_13 *)t_2)->f0;
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_3)->f0 = v5;
#else
((V_ea9277c9_13 *)t_3)->f0 = v5;
#endif
return t_3;
break;
}
default: __builtin_unreachable();
}
v6 = 0;
char *m_4 = tn_mark();
for (;;) { tn_release(m_4);
tn_str * t_5 = f__staging(v0, v1, v6);
uint8_t t_6 = f_exists(t_5);
if (!t_6) break;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_7), 0)) tn_panic(217, 64609058999, 0, 0);
v6 = t_7;
}
tn_release(m_4);

tn_str * t_8 = f__staging(v0, v1, v6);
v7 = t_8;
tn_enum * t_9 = f_make_dir(v7);
tn_enum * t_10 = t_9;
switch (t_10->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_13 *)t_10)->f0;
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
v8 = ((V_ea9277c9_13 *)t_10)->f0;
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = v8;
#else
((V_ea9277c9_13 *)t_11)->f0 = v8;
#endif
return t_11;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 47,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_12), v1 }, 3);
tn_enum * t_14 = f__publish(t_13, v7, v2, v3, v4);
tn_enum * t_15 = t_14;
switch (t_15->tag) {
case INT64_C(0):
{
return ((tn_enum *)&tags[0]);
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_13 *)t_15)->f0;
#else
v9 = ((V_ea9277c9_13 *)t_15)->f0;
#endif
tn_enum * t_16 = f_remove(v7);
tn_enum * t_17 = t_16;
switch (t_17->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
tn_enum * t_18 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_18 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_18->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_18)->f0 = v9;
#else
((V_ea9277c9_13 *)t_18)->f0 = v9;
#endif
return t_18;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_19->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_19)->f0 = v9;
#else
((V_ea9277c9_13 *)t_19)->f0 = v9;
#endif
return t_19;
break;
}
default: __builtin_unreachable();
}
}
static tn_str * f__staging(tn_str * v0, tn_str * v1, int32_t v2) {
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 47,46,0 } };
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 46,112,97,114,116,105,97,108,46,0 } };
_Alignas(8) char b_3[72];
tn_str * t_4 = tn_str_int_at(b_3, v2);
tn_str * t_5 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_1), v1, ((tn_str *)&s_2), t_4 }, 5);
return t_5;
}
static tn_str * f_pack_page_store(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4) {
tn_str * v5;
uint64_t v6;
int64_t v7;
int64_t v8;
int32_t v9;
tn_str * v10;
tn_str * v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_str * v15;
tn_str * t_1 = f__wrong_shape(v0, v1, v2, v3);
v5 = t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v5, ((tn_str *)&s_2)))) {
return v5;
}
int64_t t_3 = (int64_t)2;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059015, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059015, t_3, v1->len);
((int64_t *)v1->p)[t_3] = t_5;
int64_t t_6 = (int64_t)3;
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059016, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059016, t_6, v1->len);
((int64_t *)v1->p)[t_6] = t_8;
int64_t t_9 = (int64_t)7;
int32_t t_10 = v2->len;
int64_t t_11 = ((int64_t)t_10);
int64_t t_12 = INT64_C(3);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059017, t_9, v1->len);
((int64_t *)v1->p)[t_9] = ((int64_t)(t_11 / t_12));
v6 = UINT64_C(14695981039346656037);
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059019, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059019, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
int64_t t_17 = (int64_t)8;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059019, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
int64_t t_19 = (int64_t)9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059019, t_19, v1->len);
int64_t t_20 = ((int64_t *)v1->p)[t_19];
tn_arr * t_21 = tn_arr_new(4, 8, 64609059019);
((int64_t *)t_21->p)[0] = t_14;
((int64_t *)t_21->p)[1] = t_16;
((int64_t *)t_21->p)[2] = t_18;
((int64_t *)t_21->p)[3] = t_20;
tn_arr * t_22 = t_21;
int32_t t_23 = t_22->len;
for (int64_t it_22 = 0; it_22 < t_23; it_22++) { 
v7 = ((int64_t *)t_22->p)[it_22];
uint64_t t_24 = f__mixed_number(v6, v7);
v6 = t_24;
}


int64_t t_25 = (int64_t)10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059020, t_25, v1->len);
int64_t t_26 = ((int64_t *)v1->p)[t_25];
uint8_t t_27 = (t_26 != INT64_C(0));
if (!t_27) {
int64_t t_28 = (int64_t)11;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059020, t_28, v1->len);
int64_t t_29 = ((int64_t *)v1->p)[t_28];
t_27 = (t_29 != INT64_C(0));
}
if (t_27) {
int64_t t_30 = (int64_t)10;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059020, t_30, v1->len);
int64_t t_31 = ((int64_t *)v1->p)[t_30];
uint64_t t_32 = f__mixed_number(v6, t_31);
int64_t t_33 = (int64_t)11;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059020, t_33, v1->len);
int64_t t_34 = ((int64_t *)v1->p)[t_33];
uint64_t t_35 = f__mixed_number(t_32, t_34);
v6 = t_35;
}
int64_t t_36 = (int64_t)2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059021, t_36, v1->len);
int64_t t_37 = ((int64_t *)v1->p)[t_36];
int64_t t_38 = (int64_t)3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059021, t_38, v1->len);
int64_t t_39 = ((int64_t *)v1->p)[t_38];
v8 = ((t_37 * t_39) * INT64_C(4));
int64_t t_40 = (int64_t)7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059022, t_40, v1->len);
int64_t t_41 = ((int64_t *)v1->p)[t_40];
if (__builtin_expect((int32_t)t_41 != t_41, 0)) tn_panic(17, 64609059022, t_41, 4);
int32_t t_42 = ((int32_t)t_41);
{
for (v9 = 0; v9 < t_42; v9++) { 
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(v9, 3, &t_43), 0)) tn_panic(217, 64609059023, 0, 0);
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059023, t_44, v2->len);
int64_t t_45 = ((int64_t *)v2->p)[t_44];
int64_t t_46 = (int64_t)2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059023, t_46, v1->len);
int64_t t_47 = ((int64_t *)v1->p)[t_46];
uint8_t t_48 = (t_45 != t_47);
if (!t_48) {
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(v9, 3, &t_49), 0)) tn_panic(217, 64609059023, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 64609059023, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059023, t_51, v2->len);
int64_t t_52 = ((int64_t *)v2->p)[t_51];
int64_t t_53 = (int64_t)3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059023, t_53, v1->len);
int64_t t_54 = ((int64_t *)v1->p)[t_53];
t_48 = (t_52 != t_54);
}
uint8_t t_55 = t_48;
if (!t_55) {
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(v9, 3, &t_56), 0)) tn_panic(217, 64609059023, 0, 0);
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(t_56, 2, &t_57), 0)) tn_panic(217, 64609059023, 0, 0);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059023, t_58, v2->len);
int64_t t_59 = ((int64_t *)v2->p)[t_58];
t_55 = (t_59 != v8);
}
if (t_55) {
static const struct { int32_t len; char d[49]; } s_60 = { 48, { 86,84,32,108,97,121,101,114,32,100,105,109,101,110,115,105,111,110,115,32,111,114,32,82,71,66,65,56,32,98,121,116,101,32,99,111,117,110,116,32,109,105,115,109,97,116,99,104,0 } };
return ((tn_str *)&s_60);
}
void * t_61 = ((void * (*)(void *, int32_t))*(void **)v4)(v4, v9);
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 64609059024, v8, 4);
uint64_t t_62 = f__hash_of(v6, t_61, ((int32_t)v8));
v6 = t_62;
}

}

int64_t t_63 = (int64_t)1;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059026, t_63, v1->len);
((int64_t *)v1->p)[t_63] = ((int64_t)v6);
int64_t t_64 = (int64_t)4;
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059027, t_65, v1->len);
int64_t t_66 = ((int64_t *)v1->p)[t_65];
if (__builtin_expect((int32_t)t_66 != t_66, 0)) tn_panic(17, 64609059027, t_66, 4);
int32_t t_67 = f__inner_page_store(v1);
int32_t t_68 = f__tiles_page_store(((int32_t)t_66), t_67);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059027, t_64, v1->len);
((int64_t *)v1->p)[t_64] = ((int64_t)((int64_t)t_68));
int64_t t_69 = (int64_t)5;
int64_t t_70 = (int64_t)3;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059028, t_70, v1->len);
int64_t t_71 = ((int64_t *)v1->p)[t_70];
if (__builtin_expect((int32_t)t_71 != t_71, 0)) tn_panic(17, 64609059028, t_71, 4);
int32_t t_72 = f__inner_page_store(v1);
int32_t t_73 = f__tiles_page_store(((int32_t)t_71), t_72);
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059028, t_69, v1->len);
((int64_t *)v1->p)[t_69] = ((int64_t)((int64_t)t_73));
int64_t t_74 = (int64_t)6;
int64_t t_75 = (int64_t)4;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059029, t_75, v1->len);
int64_t t_76 = ((int64_t *)v1->p)[t_75];
int64_t t_77 = (int64_t)5;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059029, t_77, v1->len);
int64_t t_78 = ((int64_t *)v1->p)[t_77];
int64_t t_79 = t_78 > t_76 ? t_78 : t_76;
if (__builtin_expect((int32_t)t_79 != t_79, 0)) tn_panic(17, 64609059029, t_79, 4);
int32_t t_80 = f__mips(((int32_t)t_79));
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059029, t_74, v1->len);
((int64_t *)v1->p)[t_74] = ((int64_t)((int64_t)t_80));
tn_str * t_81 = f__wrong_size(v1, v3);
v10 = t_81;
static const struct { int32_t len; char d[1]; } s_82 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v10, ((tn_str *)&s_82)))) {
return v10;
}
static const struct { int32_t len; char d[2]; } s_83 = { 1, { 118,0 } };
int64_t t_84 = (int64_t)0;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059032, t_84, v1->len);
int64_t t_85 = ((int64_t *)v1->p)[t_84];
tn_str * t_86 = tn_str_u64(((uint64_t)t_85));
static const struct { int32_t len; char d[2]; } s_87 = { 1, { 45,0 } };
tn_str * t_88 = f__hex_page_store(v6);
tn_str * t_89 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_83), t_86, ((tn_str *)&s_87), t_88 }, 4);
v11 = t_89;
tn_str * t_90 = f__manifest(v1);
v12 = t_90;
static const struct { int32_t len; char d[2]; } s_91 = { 1, { 47,0 } };
tn_str * t_92 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_91), v11 }, 3);
uint8_t t_93 = f_exists(t_92);
if (t_93) {
tn_str * t_94;
static const struct { int32_t len; char d[2]; } s_95 = { 1, { 47,0 } };
static const struct { int32_t len; char d[15]; } s_96 = { 14, { 47,109,97,110,105,102,101,115,116,46,106,115,111,110,0 } };
tn_str * t_97 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_95), v11, ((tn_str *)&s_96) }, 4);
tn_enum * t_98 = f_read_fs(t_97, INT64_C(0), INT64_C(65536));
tn_enum * t_99 = t_98;
switch (t_99->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_93a359bc_17 *)t_99)->f0;
#else
v13 = ((V_ea9277c9_17 *)t_99)->f0;
#endif
t_94 = v13;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_100 = { 0, { 0 } };
t_94 = ((tn_str *)&s_100);
break;
}
default: __builtin_unreachable();
}
v14 = t_94;
tn_str * t_101;
uint8_t t_102 = ((uint8_t)tn_streq(v14, v12));
switch (t_102) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_103 = { 0, { 0 } };
t_101 = ((tn_str *)&s_103);
break;
}
default: {
static const struct { int32_t len; char d[47]; } s_104 = { 46, { 101,120,105,115,116,105,110,103,32,86,84,32,114,101,118,105,115,105,111,110,32,104,97,115,32,105,110,99,111,109,112,97,116,105,98,108,101,32,109,97,110,105,102,101,115,116,0 } };
t_101 = ((tn_str *)&s_104);
break;
}
}
return t_101;
}
tn_enum * t_105 = f__write_page_store(v0, v11, v12, v1, v4);
tn_enum * t_106 = t_105;
switch (t_106->tag) {
case INT64_C(0):
{
static const struct { int32_t len; char d[1]; } s_107 = { 0, { 0 } };
return ((tn_str *)&s_107);
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_93a359bc_13 *)t_106)->f0;
#else
v15 = ((V_ea9277c9_13 *)t_106)->f0;
#endif
static const struct { int32_t len; char d[26]; } s_108 = { 25, { 86,84,32,97,114,99,104,105,118,101,32,112,97,99,107,32,102,97,105,108,117,114,101,58,32,0 } };
tn_str * t_109 = tn_concat(((tn_str *)&s_108), v15);
return t_109;
break;
}
default: __builtin_unreachable();
}
}
static inline uint64_t f__hash_of(uint64_t v0, void * v1, int32_t v2) {
tn_arr * t_1 = f_bytes_c(v1, v2);
uint64_t t_2 = f__mixed_page_store(v0, t_1);
return t_2;
}
static E_3b611457 f__whole_page_store(S_json_tree_Tree * v0, tn_str * v1) {
S_json_tree_Tree * v2;
uint64_t v3;
int32_t v4;
char *mark = tn_mark();
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
v2 = t_1;
int32_t t_2 = v2->f0;
uint8_t t_3 = (t_2 != 2);
if (!t_3) {
tn_str * t_4 = v2->f1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
t_3 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
}
if (t_3) {
E_3b611457 t_6 = ((E_3b611457){ .tag = 1 });
tn_release(mark); return t_6;
}
v3 = UINT64_C(0);
tn_str * t_7 = v2->f1;
tn_str * t_8 = t_7;
int32_t t_9 = t_8->len;
for (int64_t it_8 = 0; it_8 < t_9; it_8++) { 
v4 = (uint8_t)t_8->d[it_8];
uint8_t t_10 = (v4 < 48);
if (!t_10) {
t_10 = (v4 > 57);
}
if (t_10) {
E_3b611457 t_11 = ((E_3b611457){ .tag = 1 });
tn_release(mark); return t_11;
}
uint64_t t_12 = ((((uint64_t)UINT64_C(0)) - ((uint64_t)UINT64_C(1))) - ((uint64_t)(((int64_t)v4) - INT64_C(48))));
uint64_t t_13 = UINT64_C(10);
if (__builtin_expect(t_13 == 0, 0)) tn_panic(2, 64609059052, 0, 0);
if ((v3 > (t_12 / t_13))) {
E_3b611457 t_14 = ((E_3b611457){ .tag = 1 });
tn_release(mark); return t_14;
}
v3 = ((v3 * UINT64_C(10)) + ((uint64_t)(((int64_t)v4) - INT64_C(48))));
}


E_3b611457 t_15 = ((E_3b611457){ .tag = 0, .v0_0 = v3 });
tn_release(mark); return t_15;
}
static inline uint8_t f__within_page_store(S_json_tree_Tree * v0, tn_str * v1, int32_t v2, int32_t v3, tn_arr * v4, int32_t v5) {
uint64_t v6;
E_3b611457 t_1 = f__whole_page_store(v0, v1);
E_3b611457 t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v6 = t_2.v0_0;
uint8_t t_3 = (v6 < ((uint64_t)((int64_t)v2)));
if (!t_3) {
t_3 = (v6 > ((uint64_t)((int64_t)v3)));
}
if (t_3) {
return 0;
}
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 64609059061, t_4, v4->len);
((int64_t *)v4->p)[t_4] = ((int64_t)v6);
return 1;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return 0;
}
static inline uint8_t f__mode_page_store(S_json_tree_Tree * v0, tn_str * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
char *mark = tn_mark();
int64_t t_1 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059068, t_1, v2->len);
((int64_t *)v2->p)[t_1] = ((int64_t)INT64_C(0));
uint8_t t_2 = f_has_name_json_tree(v0, v1);
if ((!t_2)) {
uint8_t t_3 = 1;
tn_release(mark); return t_3;
}
tn_str * t_4;
uint8_t t_5 = f_is_text_json_tree(v0, v1);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
S_json_tree_Tree * t_7 = f_part_json_tree(v0, v1);
tn_str * t_8 = t_7->f1;
t_4 = t_8;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
t_4 = ((tn_str *)&s_9);
break;
}
}
v4 = t_4;
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 114,101,112,101,97,116,0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_10)))) {
int64_t t_11 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059071, t_11, v2->len);
((int64_t *)v2->p)[t_11] = ((int64_t)INT64_C(1));
}
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 109,105,114,114,111,114,0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_12)))) {
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059072, t_13, v2->len);
((int64_t *)v2->p)[t_13] = ((int64_t)INT64_C(2));
}
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 99,108,97,109,112,0 } };
uint8_t t_15 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_14)));
if (!t_15) {
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 114,101,112,101,97,116,0 } };
t_15 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_16)));
}
uint8_t t_17 = t_15;
if (!t_17) {
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 109,105,114,114,111,114,0 } };
t_17 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_18)));
}
uint8_t t_19 = t_17;
tn_release(mark); return t_19;
}
static inline int32_t f__digit_page_store(int32_t v0) {
uint8_t t_1 = (v0 >= 48);
if (t_1) {
t_1 = (v0 <= 57);
}
if (t_1) {
return (v0 - 48);
}
uint8_t t_2 = (v0 >= 97);
if (t_2) {
t_2 = (v0 <= 102);
}
if (t_2) {
return ((v0 - 97) + 10);
}
int32_t t_3;
uint8_t t_4 = (v0 >= 65);
if (t_4) {
t_4 = (v0 <= 70);
}
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t_6), 0)) tn_panic(217, 64609059079, 0, 0);
t_3 = (t_6 + 10);
break;
}
default: {
t_3 = (-1);
break;
}
}
return t_3;
}
static inline uint8_t f__is_hex(S_json_tree_Tree * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 != 3);
if (!t_2) {
tn_str * t_3 = v0->f1;
int32_t t_4 = t_3->len;
t_2 = (t_4 != v1);
}
if (t_2) {
return 0;
}
tn_str * t_5 = v0->f1;
tn_str * t_6 = t_5;
int32_t t_7 = t_6->len;
for (int64_t it_6 = 0; it_6 < t_7; it_6++) { 
v2 = (uint8_t)t_6->d[it_6];
int32_t t_8 = f__digit_page_store(v2);
if ((t_8 < 0)) {
return 0;
}
}


return 1;
}
static inline uint8_t f__hash_in(S_json_tree_Tree * v0, tn_arr * v1) {
S_json_tree_Tree * v2;
int32_t v3;
char *mark = tn_mark();
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059091, t_1, v1->len);
((int64_t *)v1->p)[t_1] = INT64_C(0);
static const struct { int32_t len; char d[17]; } s_2 = { 16, { 99,111,110,116,101,110,116,72,97,115,104,70,78,86,54,52,0 } };
uint8_t t_3 = f_has_name_json_tree(v0, ((tn_str *)&s_2));
if ((!t_3)) {
uint8_t t_4 = 1;
tn_release(mark); return t_4;
}
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 99,111,110,116,101,110,116,72,97,115,104,70,78,86,54,52,0 } };
S_json_tree_Tree * t_6 = f_part_json_tree(v0, ((tn_str *)&s_5));
v2 = t_6;
uint8_t t_7 = f__is_hex(v2, 16);
if ((!t_7)) {
uint8_t t_8 = 0;
tn_release(mark); return t_8;
}
tn_str * t_9 = v2->f1;
tn_str * t_10 = t_9;
int32_t t_11 = t_10->len;
int64_t l_12 = v1->len; void *d_12 = v1->p;
for (int64_t it_10 = 0; it_10 < t_11; it_10++) { 
v3 = (uint8_t)t_10->d[it_10];
int64_t t_13 = (int64_t)1;
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_12, 0)) tn_panic(1, 64609059095, t_14, l_12);
int64_t t_15 = ((int64_t *)d_12)[t_14];
int32_t t_16 = f__digit_page_store(v3);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_12, 0)) tn_panic(1, 64609059095, t_13, l_12);
((int64_t *)d_12)[t_13] = (((int64_t)((uint64_t)t_15 << (4 & 63))) | ((int64_t)t_16));
}


uint8_t t_17 = 1;
tn_release(mark); return t_17;
}
static inline uint8_t f__sources_page_store(S_json_tree_Tree * v0, int32_t v1) {
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
char *mark = tn_mark();
static const struct { int32_t len; char d[13]; } s_1 = { 12, { 115,111,117,114,99,101,83,104,97,50,53,54,0 } };
uint8_t t_2 = f_has_name_json_tree(v0, ((tn_str *)&s_1));
if ((!t_2)) {
uint8_t t_3 = 1;
tn_release(mark); return t_3;
}
static const struct { int32_t len; char d[13]; } s_4 = { 12, { 115,111,117,114,99,101,83,104,97,50,53,54,0 } };
S_json_tree_Tree * t_5 = f_part_json_tree(v0, ((tn_str *)&s_4));
v2 = t_5;
int32_t t_6 = v2->f0;
uint8_t t_7 = (t_6 != 4);
if (!t_7) {
tn_arr * t_8 = v2->f3;
int32_t t_9 = t_8->len;
t_7 = (t_9 != v1);
}
if (t_7) {
uint8_t t_10 = 0;
tn_release(mark); return t_10;
}
tn_arr * t_11 = v2->f3;
tn_arr * t_12 = t_11;
int32_t t_13 = t_12->len;
for (int64_t it_12 = 0; it_12 < t_13; it_12++) { 
v3 = ((S_json_tree_Tree * *)t_12->p)[it_12];
uint8_t t_14 = f__is_hex(v3, 64);
if ((!t_14)) {
uint8_t t_15 = 0;
tn_release(mark); return t_15;
}
}


uint8_t t_16 = 1;
tn_release(mark); return t_16;
}
static inline uint8_t f__says_page_store(S_json_tree_Tree * v0, tn_str * v1, int64_t v2) {
uint64_t v3;
uint8_t t_1 = f_has_name_json_tree(v0, v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint64_t t_3;
E_3b611457 t_4 = f__whole_page_store(v0, v1);
E_3b611457 t_5 = t_4;
switch (t_5.tag) {
case INT64_C(0):
{
v3 = t_5.v0_0;
t_3 = v3;
break;
}
case INT64_C(1):
{
t_3 = (((uint64_t)UINT64_C(0)) - ((uint64_t)UINT64_C(1)));
break;
}
default: __builtin_unreachable();
}
t_2 = (t_3 == ((uint64_t)v2));
}
return t_2;
}
static tn_str * f__wrong_fields(S_json_tree_Tree * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
uint64_t v6;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 != 5);
if (!t_2) {
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 115,99,104,101,109,97,0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_str * t_5 = f_text_of_json_tree(v0, ((tn_str *)&s_3), ((tn_str *)&s_4));
static const struct { int32_t len; char d[25]; } s_6 = { 24, { 97,105,118,101,114,115,101,46,118,116,46,100,105,115,107,45,112,97,103,101,115,46,118,49,0 } };
t_2 = ((uint8_t)!tn_streq(t_5, ((tn_str *)&s_6)));
}
uint8_t t_7 = t_2;
if (!t_7) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 102,111,114,109,97,116,0 } };
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
tn_str * t_10 = f_text_of_json_tree(v0, ((tn_str *)&s_8), ((tn_str *)&s_9));
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 82,71,66,65,56,0 } };
t_7 = ((uint8_t)!tn_streq(t_10, ((tn_str *)&s_11)));
}
if (t_7) {
static const struct { int32_t len; char d[51]; } s_12 = { 50, { 117,110,115,117,112,112,111,114,116,101,100,32,86,84,32,97,114,99,104,105,118,101,32,115,99,104,101,109,97,44,32,102,111,114,109,97,116,32,111,114,32,100,105,114,101,99,116,111,114,121,0 } };
return ((tn_str *)&s_12);
}
tn_arr * t_13 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_14 = tn_arr_copy(t_13, 8, 64609059119);
#else
tn_arr * t_14 = tn_arr_copy(t_13, 4, 64609059119);
#endif
v3 = t_14;
tn_sort(v3, 10);
int32_t t_15 = v3->len;
int32_t t_16 = t_15;
int64_t l_17 = v3->len; void *d_17 = v3->p;
int64_t t_18 = 1;
int64_t t_19 = INT64_C(0) - t_18;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, t_16, l_17) && tn_fits(t_19, 1, t_16, l_17), 1), 1, 1.0)) {
for (v4 = 1; v4 < t_16; v4++) { 
tn_str * t_20 = ((tn_str * *)d_17)[(int64_t)v4];
tn_str * t_21 = ((tn_str * *)d_17)[((int64_t)v4 - (int64_t)1)];
if (((uint8_t)tn_streq(t_20, t_21))) {
static const struct { int32_t len; char d[26]; } s_22 = { 25, { 100,117,112,108,105,99,97,116,101,32,86,84,32,109,97,110,105,102,101,115,116,32,107,101,121,0 } };
return ((tn_str *)&s_22);
}
}
} else {
for (v4 = 1; v4 < t_16; v4++) { 
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_17, 0)) tn_panic(1, 64609059122, t_23, l_17);
tn_str * t_24 = ((tn_str * *)d_17)[t_23];
int64_t t_25 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_17, 0)) tn_panic(1, 64609059122, t_25, l_17);
tn_str * t_26 = ((tn_str * *)d_17)[t_25];
if (((uint8_t)tn_streq(t_24, t_26))) {
static const struct { int32_t len; char d[26]; } s_27 = { 25, { 100,117,112,108,105,99,97,116,101,32,86,84,32,109,97,110,105,102,101,115,116,32,107,101,121,0 } };
return ((tn_str *)&s_27);
}
}

}

static const struct { int32_t len; char d[6]; } s_28 = { 5, { 119,105,100,116,104,0 } };
uint8_t t_29 = f__within_page_store(v0, ((tn_str *)&s_28), 1, 1048576, v1, 2);
uint8_t t_30 = (!t_29);
if (!t_30) {
static const struct { int32_t len; char d[7]; } s_31 = { 6, { 104,101,105,103,104,116,0 } };
uint8_t t_32 = f__within_page_store(v0, ((tn_str *)&s_31), 1, 1048576, v1, 3);
t_30 = (!t_32);
}
uint8_t t_33 = t_30;
if (!t_33) {
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 116,105,108,101,115,88,0 } };
uint8_t t_35 = f__within_page_store(v0, ((tn_str *)&s_34), 1, 2048, v1, 4);
t_33 = (!t_35);
}
uint8_t t_36 = t_33;
if (!t_36) {
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 116,105,108,101,115,89,0 } };
uint8_t t_38 = f__within_page_store(v0, ((tn_str *)&s_37), 1, 2048, v1, 5);
t_36 = (!t_38);
}
uint8_t t_39 = t_36;
if (!t_39) {
static const struct { int32_t len; char d[10]; } s_40 = { 9, { 109,105,112,76,101,118,101,108,115,0 } };
uint8_t t_41 = f__within_page_store(v0, ((tn_str *)&s_40), 1, 30, v1, 6);
t_39 = (!t_41);
}
uint8_t t_42 = t_39;
if (!t_42) {
static const struct { int32_t len; char d[14]; } s_43 = { 13, { 118,105,114,116,117,97,108,76,97,121,101,114,115,0 } };
uint8_t t_44 = f__within_page_store(v0, ((tn_str *)&s_43), 1, 16, v1, 7);
t_42 = (!t_44);
}
uint8_t t_45 = t_42;
if (!t_45) {
static const struct { int32_t len; char d[17]; } s_46 = { 16, { 112,104,121,115,105,99,97,108,80,97,103,101,83,105,122,101,0 } };
uint8_t t_47 = f__within_page_store(v0, ((tn_str *)&s_46), 4, 4096, v1, 8);
t_45 = (!t_47);
}
uint8_t t_48 = t_45;
if (!t_48) {
static const struct { int32_t len; char d[7]; } s_49 = { 6, { 103,117,116,116,101,114,0 } };
uint8_t t_50 = f__within_page_store(v0, ((tn_str *)&s_49), 0, 2047, v1, 9);
t_48 = (!t_50);
}
uint8_t t_51 = t_48;
if (!t_51) {
int32_t t_52 = f__inner_page_store(v1);
t_51 = (t_52 < 1);
}
uint8_t t_53 = t_51;
if (!t_53) {
static const struct { int32_t len; char d[9]; } s_54 = { 8, { 97,100,100,114,101,115,115,85,0 } };
uint8_t t_55 = f__mode_page_store(v0, ((tn_str *)&s_54), v1, 10);
t_53 = (!t_55);
}
uint8_t t_56 = t_53;
if (!t_56) {
static const struct { int32_t len; char d[9]; } s_57 = { 8, { 97,100,100,114,101,115,115,86,0 } };
uint8_t t_58 = f__mode_page_store(v0, ((tn_str *)&s_57), v1, 11);
t_56 = (!t_58);
}
uint8_t t_59 = t_56;
if (!t_59) {
uint8_t t_60 = f__hash_in(v0, v1);
t_59 = (!t_60);
}
uint8_t t_61 = t_59;
if (!t_61) {
int64_t t_62 = (int64_t)7;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059128, t_62, v1->len);
int64_t t_63 = ((int64_t *)v1->p)[t_62];
if (__builtin_expect((int32_t)t_63 != t_63, 0)) tn_panic(17, 64609059128, t_63, 4);
uint8_t t_64 = f__sources_page_store(v0, ((int32_t)t_63));
t_61 = (!t_64);
}
if (t_61) {
static const struct { int32_t len; char d[59]; } s_65 = { 58, { 105,110,118,97,108,105,100,32,86,84,32,97,114,99,104,105,118,101,32,115,104,97,112,101,44,32,97,100,100,114,101,115,115,105,110,103,32,111,114,32,105,110,116,101,103,114,105,116,121,32,109,101,116,97,100,97,116,97,0 } };
return ((tn_str *)&s_65);
}
int64_t t_66 = (int64_t)4;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059131, t_66, v1->len);
int64_t t_67 = ((int64_t *)v1->p)[t_66];
int64_t t_68 = (int64_t)2;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059131, t_68, v1->len);
int64_t t_69 = ((int64_t *)v1->p)[t_68];
if (__builtin_expect((int32_t)t_69 != t_69, 0)) tn_panic(17, 64609059131, t_69, 4);
int32_t t_70 = f__inner_page_store(v1);
int32_t t_71 = f__tiles_page_store(((int32_t)t_69), t_70);
uint8_t t_72 = (t_67 != ((int64_t)t_71));
if (!t_72) {
int64_t t_73 = (int64_t)5;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059131, t_73, v1->len);
int64_t t_74 = ((int64_t *)v1->p)[t_73];
int64_t t_75 = (int64_t)3;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059131, t_75, v1->len);
int64_t t_76 = ((int64_t *)v1->p)[t_75];
if (__builtin_expect((int32_t)t_76 != t_76, 0)) tn_panic(17, 64609059131, t_76, 4);
int32_t t_77 = f__inner_page_store(v1);
int32_t t_78 = f__tiles_page_store(((int32_t)t_76), t_77);
t_72 = (t_74 != ((int64_t)t_78));
}
if (t_72) {
static const struct { int32_t len; char d[48]; } s_79 = { 47, { 109,97,110,105,102,101,115,116,32,112,97,103,101,32,103,114,105,100,32,109,105,115,109,97,116,99,104,101,115,32,115,111,117,114,99,101,32,100,105,109,101,110,115,105,111,110,115,0 } };
return ((tn_str *)&s_79);
}
static const struct { int32_t len; char d[17]; } s_80 = { 16, { 105,110,116,101,114,105,111,114,80,97,103,101,83,105,122,101,0 } };
int32_t t_81 = f__inner_page_store(v1);
uint8_t t_82 = f__says_page_store(v0, ((tn_str *)&s_80), ((int64_t)((int64_t)t_81)));
if ((!t_82)) {
static const struct { int32_t len; char d[37]; } s_83 = { 36, { 109,97,110,105,102,101,115,116,32,105,110,116,101,114,105,111,114,32,116,105,108,101,32,115,105,122,101,32,109,105,115,109,97,116,99,104,0 } };
return ((tn_str *)&s_83);
}
int64_t t_84 = (int64_t)1;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059135, t_84, v2->len);
int64_t t_85 = ((int64_t *)v2->p)[t_84];
uint8_t t_86 = (t_85 == INT64_C(0));
if (!t_86) {
int64_t t_87 = (int64_t)0;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059135, t_87, v2->len);
int64_t t_88 = ((int64_t *)v2->p)[t_87];
int64_t t_89 = f__page_bytes(v1);
t_86 = (t_88 < t_89);
}
if (t_86) {
static const struct { int32_t len; char d[28]; } s_90 = { 27, { 86,84,32,97,114,99,104,105,118,101,32,108,105,109,105,116,115,32,116,111,111,32,115,109,97,108,108,0 } };
return ((tn_str *)&s_90);
}
int64_t t_91 = (int64_t)12;
int64_t t_92 = (int64_t)1;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059136, t_92, v2->len);
int64_t t_93 = ((int64_t *)v2->p)[t_92];
int64_t t_94 = f__count_page_store(v1, t_93);
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059136, t_91, v1->len);
((int64_t *)v1->p)[t_91] = t_94;
int64_t t_95 = (int64_t)12;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059137, t_95, v1->len);
int64_t t_96 = ((int64_t *)v1->p)[t_95];
if ((t_96 < INT64_C(0))) {
static const struct { int32_t len; char d[35]; } s_97 = { 34, { 86,84,32,97,114,99,104,105,118,101,32,101,120,99,101,101,100,115,32,115,97,102,101,32,112,97,103,101,32,99,111,117,110,116,0 } };
return ((tn_str *)&s_97);
}
int64_t t_98 = (int64_t)4;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059138, t_98, v1->len);
int64_t t_99 = ((int64_t *)v1->p)[t_98];
int64_t t_100 = (int64_t)5;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059138, t_100, v1->len);
int64_t t_101 = ((int64_t *)v1->p)[t_100];
int64_t t_102 = t_101 > t_99 ? t_101 : t_99;
if (__builtin_expect((int32_t)t_102 != t_102, 0)) tn_panic(17, 64609059138, t_102, 4);
int32_t t_103 = f__mips(((int32_t)t_102));
v5 = t_103;
int64_t t_104 = (int64_t)6;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059139, t_104, v1->len);
int64_t t_105 = ((int64_t *)v1->p)[t_104];
if ((t_105 < (((int64_t)v5) - INT64_C(1)))) {
static const struct { int32_t len; char d[39]; } s_106 = { 38, { 86,84,32,97,114,99,104,105,118,101,32,108,97,99,107,115,32,99,111,97,114,115,101,115,116,32,102,97,108,108,98,97,99,107,32,109,105,112,0 } };
return ((tn_str *)&s_106);
}
int64_t t_107 = (int64_t)6;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059140, t_107, v1->len);
int64_t t_108 = ((int64_t *)v1->p)[t_107];
if ((t_108 != ((int64_t)v5))) {
static const struct { int32_t len; char d[32]; } s_109 = { 31, { 105,110,118,97,108,105,100,32,110,117,109,98,101,114,32,111,102,32,86,84,32,109,105,112,32,108,101,118,101,108,115,0 } };
return ((tn_str *)&s_109);
}
int64_t t_110 = (int64_t)12;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059141, t_110, v1->len);
int64_t t_111 = ((int64_t *)v1->p)[t_110];
int64_t t_112 = (int64_t)0;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v2->len, 0)) tn_panic(1, 64609059141, t_112, v2->len);
int64_t t_113 = ((int64_t *)v2->p)[t_112];
int64_t t_114 = f__page_bytes(v1);
if (__builtin_expect(t_114 == 0, 0)) tn_panic(2, 64609059141, 0, 0);
if (__builtin_expect(t_114 == -1 && t_113 == INT64_MIN, 0)) tn_panic(3, 64609059141, 0, 0);
if ((t_111 > (t_113 / t_114))) {
static const struct { int32_t len; char d[31]; } s_115 = { 30, { 86,84,32,97,114,99,104,105,118,101,32,101,120,99,101,101,100,115,32,98,121,116,101,32,98,117,100,103,101,116,0 } };
return ((tn_str *)&s_115);
}
int64_t t_116 = (int64_t)13;
int64_t t_117 = (int64_t)12;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059142, t_117, v1->len);
int64_t t_118 = ((int64_t *)v1->p)[t_117];
int64_t t_119 = f__page_bytes(v1);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059142, t_116, v1->len);
((int64_t *)v1->p)[t_116] = (t_118 * t_119);
static const struct { int32_t len; char d[10]; } s_120 = { 9, { 112,97,103,101,67,111,117,110,116,0 } };
int64_t t_121 = (int64_t)12;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059143, t_121, v1->len);
int64_t t_122 = ((int64_t *)v1->p)[t_121];
uint8_t t_123 = f__says_page_store(v0, ((tn_str *)&s_120), t_122);
if ((!t_123)) {
static const struct { int32_t len; char d[32]; } s_124 = { 31, { 86,84,32,109,97,110,105,102,101,115,116,32,112,97,103,101,32,99,111,117,110,116,32,109,105,115,109,97,116,99,104,0 } };
return ((tn_str *)&s_124);
}
static const struct { int32_t len; char d[13]; } s_125 = { 12, { 97,114,99,104,105,118,101,66,121,116,101,115,0 } };
int64_t t_126 = (int64_t)13;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059144, t_126, v1->len);
int64_t t_127 = ((int64_t *)v1->p)[t_126];
uint8_t t_128 = f__says_page_store(v0, ((tn_str *)&s_125), t_127);
if ((!t_128)) {
static const struct { int32_t len; char d[32]; } s_129 = { 31, { 86,84,32,109,97,110,105,102,101,115,116,32,98,121,116,101,32,99,111,117,110,116,32,109,105,115,109,97,116,99,104,0 } };
return ((tn_str *)&s_129);
}
static const struct { int32_t len; char d[9]; } s_130 = { 8, { 114,101,118,105,115,105,111,110,0 } };
uint8_t t_131 = f_has_name_json_tree(v0, ((tn_str *)&s_130));
if (t_131) {
static const struct { int32_t len; char d[9]; } s_132 = { 8, { 114,101,118,105,115,105,111,110,0 } };
E_3b611457 t_133 = f__whole_page_store(v0, ((tn_str *)&s_132));
E_3b611457 t_134 = t_133;
switch (t_134.tag) {
case INT64_C(0):
{
v6 = t_134.v0_0;
int64_t t_135 = (int64_t)0;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059147, t_135, v1->len);
int64_t t_136 = ((int64_t *)v1->p)[t_135];
uint8_t t_137 = (t_136 != INT64_C(0));
if (t_137) {
int64_t t_138 = (int64_t)0;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059147, t_138, v1->len);
int64_t t_139 = ((int64_t *)v1->p)[t_138];
t_137 = (((uint64_t)t_139) != v6);
}
if (t_137) {
static const struct { int32_t len; char d[29]; } s_140 = { 28, { 86,84,32,97,114,99,104,105,118,101,32,114,101,118,105,115,105,111,110,32,109,105,115,109,97,116,99,104,0 } };
return ((tn_str *)&s_140);
}
int64_t t_141 = (int64_t)0;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059148, t_141, v1->len);
((int64_t *)v1->p)[t_141] = ((int64_t)v6);
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[28]; } s_142 = { 27, { 105,110,118,97,108,105,100,32,86,84,32,97,114,99,104,105,118,101,32,114,101,118,105,115,105,111,110,0 } };
return ((tn_str *)&s_142);
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[1]; } s_143 = { 0, { 0 } };
return ((tn_str *)&s_143);
}
static inline uint8_t f__is_folder(tn_str * v0) {
uint8_t t_1 = f_is_dir(v0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f_is_link_fs(v0);
t_2 = (!t_3);
}
return t_2;
}
static tn_str * f__wrong_page(tn_str * v0, int64_t v1) {
S_fs_Info v2;
uint8_t t_1 = f_is_link_fs(v0);
if (t_1) {
static const struct { int32_t len; char d[38]; } s_2 = { 37, { 109,105,115,115,105,110,103,32,111,114,32,110,111,110,114,101,103,117,108,97,114,32,86,84,32,97,114,99,104,105,118,101,32,112,97,103,101,0 } };
return ((tn_str *)&s_2);
}
tn_enum * t_3 = f_info_fs(v0);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
v2 = ((V_1a52e676 *)t_4)->f0;
uint8_t t_5 = v2.f3;
if (t_5) {
tn_str * t_6;
int64_t t_7 = v2.f0;
uint8_t t_8 = (t_7 == v1);
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
t_6 = ((tn_str *)&s_9);
break;
}
default: {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 86,84,32,97,114,99,104,105,118,101,32,112,97,103,101,32,108,101,110,103,116,104,32,109,105,115,109,97,116,99,104,0 } };
t_6 = ((tn_str *)&s_10);
break;
}
}
return t_6;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[38]; } s_11 = { 37, { 109,105,115,115,105,110,103,32,111,114,32,110,111,110,114,101,103,117,108,97,114,32,86,84,32,97,114,99,104,105,118,101,32,112,97,103,101,0 } };
return ((tn_str *)&s_11);
}
static tn_str * f__wrong_files(tn_str * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_str * v6;
int32_t v7;
int32_t v8;
tn_str * v9;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059166, t_1, v1->len);
int64_t t_2 = ((int64_t *)v1->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 64609059166, t_2, 4);
v2 = ((int32_t)t_2);
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059167, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 64609059167, t_4, 4);
v3 = ((int32_t)t_4);
int64_t t_5 = (int64_t)6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 64609059168, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 64609059168, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
int64_t l_8 = v1->len; void *d_8 = v1->p;
char *m_9 = tn_mark();
{
for (v4 = 0; v4 < t_7; v4++) { tn_release(m_9);
static const struct { int32_t len; char d[3]; } s_10 = { 2, { 47,109,0 } };
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, v4);
tn_str * t_13 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_10), t_12 }, 3);
uint8_t t_14 = f__is_folder(t_13);
if ((!t_14)) {
static const struct { int32_t len; char d[44]; } s_15 = { 43, { 86,84,32,97,114,99,104,105,118,101,32,109,105,112,32,100,105,114,101,99,116,111,114,121,32,109,105,115,115,105,110,103,32,111,114,32,115,121,109,108,105,110,107,0 } };
return ((tn_str *)&s_15);
}
int64_t t_16 = (int64_t)7;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 64609059170, t_16, l_8);
int64_t t_17 = ((int64_t *)d_8)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 64609059170, t_17, 4);
int32_t t_18 = ((int32_t)t_17);
char *m_19 = tn_mark();
{
for (v5 = 0; v5 < t_18; v5++) { tn_release(m_19);
tn_str * t_20 = f__folder(v0, v4, v5);
v6 = t_20;
uint8_t t_21 = f__is_folder(v6);
if ((!t_21)) {
static const struct { int32_t len; char d[46]; } s_22 = { 45, { 86,84,32,97,114,99,104,105,118,101,32,108,97,121,101,114,32,100,105,114,101,99,116,111,114,121,32,109,105,115,115,105,110,103,32,111,114,32,115,121,109,108,105,110,107,0 } };
return ((tn_str *)&s_22);
}
int32_t t_23 = f__inner_page_store(v1);
int32_t t_24 = f__tiles_page_store(v3, t_23);
int32_t t_25 = t_24;
char *m_26 = tn_mark();
{
for (v7 = 0; v7 < t_25; v7++) { tn_release(m_26);
int32_t t_27 = f__inner_page_store(v1);
int32_t t_28 = f__tiles_page_store(v2, t_27);
int32_t t_29 = t_28;
char *m_30 = tn_mark();
{
for (v8 = 0; v8 < t_29; v8++) { tn_release(m_30);
tn_str * t_31 = f__file_page_store(v6, v8, v7);
int64_t t_32 = f__page_bytes(v1);
tn_str * t_33 = f__wrong_page(t_31, t_32);
v9 = t_33;
static const struct { int32_t len; char d[1]; } s_34 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v9, ((tn_str *)&s_34)))) {
return v9;
}
}
tn_release(m_30);
}

}
tn_release(m_26);
}

}
tn_release(m_19);
}

int32_t t_35 = f__half_page_store(v2);
v2 = t_35;
int32_t t_36 = f__half_page_store(v3);
v3 = t_36;
}
tn_release(m_9);
}

static const struct { int32_t len; char d[1]; } s_37 = { 0, { 0 } };
return ((tn_str *)&s_37);
}
static tn_enum * f__manifest_in(tn_str * v0) {
tn_str * v1;
S_fs_Info v2;
tn_str * v3;
static const struct { int32_t len; char d[15]; } s_1 = { 14, { 47,109,97,110,105,102,101,115,116,46,106,115,111,110,0 } };
tn_str * t_2 = tn_concat(v0, ((tn_str *)&s_1));
v1 = t_2;
uint8_t t_3 = f__is_folder(v0);
uint8_t t_4 = (!t_3);
if (!t_4) {
uint8_t t_5 = f_is_link_fs(v1);
t_4 = t_5;
}
if (t_4) {
return ((tn_enum *)&tags[1]);
}
tn_enum * t_6 = f_info_fs(v1);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
v2 = ((V_1a52e676 *)t_7)->f0;
uint8_t t_8 = v2.f3;
uint8_t t_9 = (!t_8);
if (!t_9) {
int64_t t_10 = v2.f0;
t_9 = (t_10 > INT64_C(65536));
}
if (t_9) {
return ((tn_enum *)&tags[1]);
}
tn_enum * t_11 = f_read_fs(v1, INT64_C(0), INT64_C(65536));
tn_enum * t_12 = t_11;
switch (t_12->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_17 *)t_12)->f0;
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_2));
#else
v3 = ((V_ea9277c9_17 *)t_12)->f0;
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_13->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_13)->f0 = v3;
#else
((V_ea9277c9_2 *)t_13)->f0 = v3;
#endif
return t_13;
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
return ((tn_enum *)&tags[1]);
}
static tn_str * f_load_page_store(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * v3;
tn_enum * t_1 = f__manifest_in(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_2 *)t_2)->f0;
#else
v3 = ((V_ea9277c9_2 *)t_2)->f0;
#endif
tn_str * t_3 = f_check_page_store(v3, v0, v1, v2);
return t_3;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[33]; } s_4 = { 32, { 105,110,118,97,108,105,100,32,86,84,32,109,97,110,105,102,101,115,116,32,102,105,108,101,32,111,114,32,112,97,116,104,0 } };
return ((tn_str *)&s_4);
}
static tn_str * f_check_page_store(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3) {
S_json_tree_Tree * v4;
tn_str * v5;
tn_str * v6;
tn_enum * t_1 = f_read_json_tree(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_d67427f5 *)t_2)->f0;
#else
v4 = ((V_929f09d7 *)t_2)->f0;
#endif
tn_str * t_3 = f__wrong_fields(v4, v2, v3);
v5 = t_3;
tn_str * t_4;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)tn_streq(v5, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
tn_str * t_7 = f__wrong_files(v1, v2);
t_4 = t_7;
break;
}
default: {
t_4 = v5;
break;
}
}
return t_4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_42 *)t_2)->f0;
#else
v6 = ((V_ea9277c9_42 *)t_2)->f0;
#endif
static const struct { int32_t len; char d[27]; } s_8 = { 26, { 86,84,32,109,97,110,105,102,101,115,116,32,112,97,114,115,101,32,102,97,105,108,101,100,58,32,0 } };
tn_str * t_9 = tn_concat(((tn_str *)&s_8), v6);
return t_9;
break;
}
default: __builtin_unreachable();
}
}
static inline int32_t f_next_texture_residency(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1 = v1;
int64_t l_2 = v0->len; void *d_2 = v0->p;
{
for (v3 = 0; v3 < t_1; v3++) { 
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_3), 0)) tn_panic(217, 41875931146, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, v3, &t_4), 0)) tn_panic(217, 41875931146, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(t_4, v2, &t_5), 0)) tn_panic(217, 41875931146, 0, 0);
v4 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v4, v2, &t_6), 0)) tn_panic(217, 41875931147, 0, 0);
int32_t t_7 = t_6;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v4, t_7, l_2), 1), 1, 1.0)) {
for (v5 = v4; v5 < t_7; v5++) { 
int32_t t_8 = ((tn_u8 *)d_2)[(int64_t)v5];
if ((t_8 == 0)) {
return v5;
}
}
} else {
for (v5 = v4; v5 < t_7; v5++) { 
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_2, 0)) tn_panic(1, 41875931148, t_9, l_2);
int32_t t_10 = ((tn_u8 *)d_2)[t_9];
if ((t_10 == 0)) {
return v5;
}
}

}

}

}

return (-1);
}
static inline uint8_t f_whole_texture_residency(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, v2, &t_1), 0)) tn_panic(217, 41875931155, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 41875931155, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_2, v2, &t_3), 0)) tn_panic(217, 41875931155, 0, 0);
int32_t t_4 = t_3;
int64_t l_5 = v0->len; void *d_5 = v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_1, t_4, l_5), 1), 1, 1.0)) {
for (v3 = t_1; v3 < t_4; v3++) { 
int32_t t_6 = ((tn_u8 *)d_5)[(int64_t)v3];
if ((t_6 != 2)) {
return 0;
}
}
} else {
for (v3 = t_1; v3 < t_4; v3++) { 
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 41875931156, t_7, l_5);
int32_t t_8 = ((tn_u8 *)d_5)[t_7];
if ((t_8 != 2)) {
return 0;
}
}

}

return 1;
}
static inline int32_t f_finest_texture_residency(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
v3 = v1;
for (;;) { 
uint8_t t_1 = (v3 > 0);
if (t_1) {
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_2), 0)) tn_panic(217, 41875931164, 0, 0);
uint8_t t_3 = f_whole_texture_residency(v0, t_2, v2);
t_1 = t_3;
}
if (!t_1) break;
v3 = (v3 - 1);
}


return v3;
}
static inline int64_t f_key_of(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
int64_t t_1 = (int64_t)((uint64_t)(((int64_t)((uint64_t)((int64_t)((int64_t)v0)) << (16 & 63))) | ((int64_t)((int64_t)v3))) << (20 & 63));
return (((int64_t)((uint64_t)(t_1 | ((int64_t)((int64_t)v2))) << (20 & 63))) | ((int64_t)((int64_t)v1)));
}
static inline int32_t f_level_of(int64_t v0) {
int64_t t_1 = (v0 >> ((16 + (2 * 20)) & 63));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 126500208689, t_1, 4);
return ((int32_t)t_1);
}
static inline int32_t f_layer_of(int64_t v0) {
return ((int32_t)((v0 >> ((2 * 20) & 63)) & INT64_C(65535)));
}
static inline int32_t f_y_of(int64_t v0) {
return ((int32_t)((v0 >> (20 & 63)) & INT64_C(1048575)));
}
static inline int32_t f_x_of(int64_t v0) {
return ((int32_t)(v0 & INT64_C(1048575)));
}
static inline int32_t f_tiles_at(int32_t v0, int32_t v1) {
int64_t t_1 = (((((int64_t)((int64_t)v0)) + ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v1 & 63)))) - INT64_C(1)) >> (v1 & 63));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 126500208698, t_1, 4);
return ((int32_t)t_1);
}
static inline uint8_t f_valid_virtual_pages(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
uint8_t t_1 = (v1 >= 0);
if (t_1) {
int64_t t_2 = (int64_t)2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 126500208701, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 126500208701, t_3, 4);
t_1 = (v1 < ((int32_t)t_3));
}
uint8_t t_4 = t_1;
if (t_4) {
t_4 = (v4 >= 0);
}
uint8_t t_5 = t_4;
if (t_5) {
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 126500208701, t_6, v0->len);
int64_t t_7 = ((int64_t *)v0->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 126500208701, t_7, 4);
t_5 = (v4 < ((int32_t)t_7));
}
uint8_t t_8 = t_5;
if (t_8) {
t_8 = (v2 >= 0);
}
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (v3 >= 0);
}
uint8_t t_10 = t_9;
if (t_10) {
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 126500208702, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 126500208702, t_12, 4);
int32_t t_13 = f_tiles_at(((int32_t)t_12), v1);
t_10 = (v2 < t_13);
}
uint8_t t_14 = t_10;
if (t_14) {
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 126500208702, t_15, v0->len);
int64_t t_16 = ((int64_t *)v0->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 126500208702, t_16, 4);
int32_t t_17 = f_tiles_at(((int32_t)t_16), v1);
t_14 = (v3 < t_17);
}
return t_14;
}
static void f_clear_virtual_pages(S_virtual_pages_Pages * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f1; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_3; v1++) { 
int64_t t_5 = (int64_t)v1;
((S_virtual_pages_PageSlot *)d_4)[t_5] = ((S_virtual_pages_PageSlot){ .f0 = INT64_C(-1), .f1 = INT64_C(0), .f2 = INT64_C(0), .f3 = 0, .f4 = 0 });
}
} else {
for (v1 = 0; v1 < t_3; v1++) { 
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 126500208707, t_7, t_6->len);
((S_virtual_pages_PageSlot *)t_6->p)[t_7] = ((S_virtual_pages_PageSlot){ .f0 = INT64_C(-1), .f1 = INT64_C(0), .f2 = INT64_C(0), .f3 = 0, .f4 = 0 });
}

}

tn_arr * t_8 = v0->f2;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) { 
int64_t t_12 = (int64_t)v2;
((int32_t *)d_11)[t_12] = 0;
}
} else {
for (v2 = 0; v2 < t_10; v2++) { 
tn_arr * t_13 = v0->f2;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 126500208708, t_14, t_13->len);
((int32_t *)t_13->p)[t_14] = 0;
}

}

tn_arr * t_15 = tn_arr_new(6, 4, 126500208709);
((int32_t *)t_15->p)[0] = 0;
((int32_t *)t_15->p)[1] = 1;
((int32_t *)t_15->p)[2] = 2;
((int32_t *)t_15->p)[3] = 3;
((int32_t *)t_15->p)[4] = 4;
((int32_t *)t_15->p)[5] = 6;
tn_arr * t_16 = t_15;
int32_t t_17 = t_16->len;
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { 
v3 = ((int32_t *)t_16->p)[it_16];
tn_arr * t_18 = v0->f0;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 126500208709, t_19, t_18->len);
((int64_t *)t_18->p)[t_19] = INT64_C(0);
}


tn_arr * t_20 = v0->f0;
int64_t t_21 = (int64_t)7;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 126500208710, t_21, t_20->len);
int64_t t_22 = ((int64_t *)t_20->p)[t_21];
((int64_t *)t_20->p)[t_21] = (t_22 + INT64_C(1));
tn_arr * t_23 = v0->f0;
int64_t t_24 = (int64_t)8;
tn_arr * t_25 = v0->f0;
int64_t t_26 = (int64_t)7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 126500208711, t_26, t_25->len);
int64_t t_27 = ((int64_t *)t_25->p)[t_26];
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 126500208711, t_24, t_23->len);
((int64_t *)t_23->p)[t_24] = t_27;
}
static inline int32_t f__place_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1) {
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = f__hashed_virtual_pages(v1, t_2);
return t_3;
}
static inline int32_t f__hashed_virtual_pages(int64_t v0, int32_t v1) {
int64_t t_1 = ((((v0 ^ (v0 >> (29 & 63))) * INT64_C(2177342782468422677)) >> (32 & 63)) & ((int64_t)(((int64_t)v1) - INT64_C(1))));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 126500208716, t_1, 4);
return ((int32_t)t_1);
}
static inline int32_t f_slot_of(S_virtual_pages_Pages * v0, int64_t v1) {
tn_arr * t_1 = v0->f1;
tn_arr * t_2 = v0->f2;
int32_t t_3 = f_find_virtual_pages(t_1, t_2, v1);
return t_3;
}
static inline int32_t f_find_virtual_pages(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1 = v1->len;
v3 = t_1;
if ((v3 == 0)) {
return (-1);
}
int32_t t_2 = f__hashed_virtual_pages(v2, v3);
v4 = t_2;
int64_t l_3 = v1->len; void *d_3 = v1->p;
int64_t l_4 = v0->len; void *d_4 = v0->p;
for (;;) { 
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 126500208724, t_5, l_3);
int32_t t_6 = ((int32_t *)d_3)[t_5];
if (!(t_6 != 0)) break;
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 126500208725, t_7, l_3);
int32_t t_8 = ((int32_t *)d_3)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 126500208725, 0, 0);
v5 = t_9;
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 126500208726, t_10, l_4);
int64_t t_11 = ((S_virtual_pages_PageSlot *)d_4)[t_10].f0;
if ((t_11 == v2)) {
return v5;
}
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_12), 0)) tn_panic(217, 126500208727, 0, 0);
v4 = (t_12 & (v3 - 1));
}


return (-1);
}
static void f__enter_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = f__place_virtual_pages(v0, v1);
v3 = t_1;
for (;;) { 
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 126500208734, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
if (!(t_4 != 0)) break;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_5), 0)) tn_panic(217, 126500208734, 0, 0);
tn_arr * t_6 = v0->f2;
int32_t t_7 = t_6->len;
v3 = (t_5 & (t_7 - 1));
}


tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_10), 0)) tn_panic(217, 126500208735, 0, 0);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 126500208735, t_9, t_8->len);
((int32_t *)t_8->p)[t_9] = t_10;
}
static void f__leave_virtual_pages(S_virtual_pages_Pages * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
v2 = (t_2 - 1);
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 126500208741, t_4, t_3->len);
int64_t t_5 = ((S_virtual_pages_PageSlot *)t_3->p)[t_4].f0;
int32_t t_6 = f__place_virtual_pages(v0, t_5);
v3 = t_6;
for (;;) { 
tn_arr * t_7 = v0->f2;
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 126500208742, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_10), 0)) tn_panic(217, 126500208742, 0, 0);
if (!(t_9 != t_10)) break;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 126500208742, 0, 0);
v3 = (t_11 & v2);
}


int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_12), 0)) tn_panic(217, 126500208743, 0, 0);
v4 = (t_12 & v2);
for (;;) { 
tn_arr * t_13 = v0->f2;
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 126500208744, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
if (!(t_15 != 0)) break;
tn_arr * t_16 = v0->f1;
tn_arr * t_17 = v0->f2;
int64_t t_18 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 126500208745, t_18, t_17->len);
int32_t t_19 = ((int32_t *)t_17->p)[t_18];
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 126500208745, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_16->len, 0)) tn_panic(1, 126500208745, t_21, t_16->len);
int64_t t_22 = ((S_virtual_pages_PageSlot *)t_16->p)[t_21].f0;
int32_t t_23 = f__place_virtual_pages(v0, t_22);
v5 = t_23;
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(v4, v5, &t_24), 0)) tn_panic(217, 126500208746, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(v4, v3, &t_25), 0)) tn_panic(217, 126500208746, 0, 0);
if (((t_24 & v2) >= (t_25 & v2))) {
tn_arr * t_26 = v0->f2;
int64_t t_27 = (int64_t)v3;
tn_arr * t_28 = v0->f2;
int64_t t_29 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 126500208747, t_29, t_28->len);
int32_t t_30 = ((int32_t *)t_28->p)[t_29];
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 126500208747, t_27, t_26->len);
((int32_t *)t_26->p)[t_27] = t_30;
v3 = v4;
}
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_31), 0)) tn_panic(217, 126500208750, 0, 0);
v4 = (t_31 & v2);
}


tn_arr * t_32 = v0->f2;
int64_t t_33 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 126500208752, t_33, t_32->len);
((int32_t *)t_32->p)[t_33] = 0;
}
static void f__changed_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)7;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 126500208756, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
tn_arr * t_4 = v0->f3;
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 126500208757, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
int64_t t_8 = ((int64_t)INT64_C(512));
int64_t t_9 = (int64_t)((int32_t)(t_7 % t_8));
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_4->len, 0)) tn_panic(1, 126500208757, t_9, t_4->len);
((int64_t *)t_4->p)[t_9] = v1;
}
static inline int64_t f__now_virtual_pages(S_virtual_pages_Pages * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 126500208761, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 126500208762, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
return t_6;
}
static inline int32_t f__take_virtual_pages(S_virtual_pages_Pages * v0) {
int32_t v1;
int64_t v2;
int32_t v3;
S_virtual_pages_PageSlot v4;
v1 = (-1);
v2 = INT64_C(9223372036854775807);
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f1; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) { 
S_virtual_pages_PageSlot t_5 = ((S_virtual_pages_PageSlot *)d_4)[(int64_t)v3];
v4 = t_5;
int64_t t_6 = v4.f0;
if ((t_6 == INT64_C(-1))) {
return v3;
}
uint8_t t_7 = v4.f3;
uint8_t t_8 = t_7;
if (t_8) {
uint8_t t_9 = v4.f4;
t_8 = (!t_9);
}
uint8_t t_10 = t_8;
if (t_10) {
int64_t t_11 = v4.f2;
t_10 = (t_11 < v2);
}
if (t_10) {
int64_t t_12 = v4.f2;
v2 = t_12;
v1 = v3;
}
}
} else {
for (v3 = 0; v3 < t_3; v3++) { 
tn_arr * t_13 = v0->f1;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 126500208770, t_14, t_13->len);
S_virtual_pages_PageSlot t_15 = ((S_virtual_pages_PageSlot *)t_13->p)[t_14];
v4 = t_15;
int64_t t_16 = v4.f0;
if ((t_16 == INT64_C(-1))) {
return v3;
}
uint8_t t_17 = v4.f3;
uint8_t t_18 = t_17;
if (t_18) {
uint8_t t_19 = v4.f4;
t_18 = (!t_19);
}
uint8_t t_20 = t_18;
if (t_20) {
int64_t t_21 = v4.f2;
t_20 = (t_21 < v2);
}
if (t_20) {
int64_t t_22 = v4.f2;
v2 = t_22;
v1 = v3;
}
}

}

return v1;
}
static inline S_virtual_pages_Allocation f_reserve_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1, uint8_t v2) {
int32_t v3;
S_virtual_pages_PageSlot v4;
int32_t v5;
int64_t v6;
int64_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_slot_of(v0, v1);
v3 = t_1;
if ((v3 >= 0)) {
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 126500208784, t_3, t_2->len);
S_virtual_pages_PageSlot t_4 = ((S_virtual_pages_PageSlot *)t_2->p)[t_3];
v4 = t_4;
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)v3;
int64_t t_7 = v4.f1;
int64_t t_8 = f__now_virtual_pages(v0);
uint8_t t_9 = v4.f3;
uint8_t t_10 = v4.f4;
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = v2;
}
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 126500208785, t_6, t_5->len);
((S_virtual_pages_PageSlot *)t_5->p)[t_6] = ((S_virtual_pages_PageSlot){ .f0 = v1, .f1 = t_7, .f2 = t_8, .f3 = t_9, .f4 = t_11 });
int64_t t_12 = v4.f1;
uint8_t t_13 = v4.f3;
return ((S_virtual_pages_Allocation){ .f0 = v3, .f1 = t_12, .f2 = t_13, .f3 = 0 });
}
int32_t t_14 = f__take_virtual_pages(v0);
v5 = t_14;
if ((v5 < 0)) {
return ((S_virtual_pages_Allocation){ .f0 = v5, .f1 = INT64_C(0), .f2 = 0, .f3 = 0 });
}
tn_arr * t_15 = v0->f1;
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 126500208790, t_16, t_15->len);
int64_t t_17 = ((S_virtual_pages_PageSlot *)t_15->p)[t_16].f0;
v6 = t_17;
if ((v6 != INT64_C(-1))) {
f__leave_virtual_pages(v0, v5);
tn_arr * t_18 = v0->f0;
int64_t t_19 = (int64_t)6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 126500208793, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
((int64_t *)t_18->p)[t_19] = (t_20 + INT64_C(1));
f__changed_virtual_pages(v0, v6);
}
tn_arr * t_21 = v0->f0;
int64_t t_22 = (int64_t)5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 126500208796, t_22, t_21->len);
int64_t t_23 = ((int64_t *)t_21->p)[t_22];
((int64_t *)t_21->p)[t_22] = (t_23 + INT64_C(1));
tn_arr * t_24 = v0->f0;
int64_t t_25 = (int64_t)5;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 126500208797, t_25, t_24->len);
int64_t t_26 = ((int64_t *)t_24->p)[t_25];
v7 = t_26;
tn_arr * t_27 = v0->f1;
int64_t t_28 = (int64_t)v5;
int64_t t_29 = f__now_virtual_pages(v0);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 126500208798, t_28, t_27->len);
((S_virtual_pages_PageSlot *)t_27->p)[t_28] = ((S_virtual_pages_PageSlot){ .f0 = v1, .f1 = v7, .f2 = t_29, .f3 = 0, .f4 = v2 });
f__enter_virtual_pages(v0, v1, v5);
f__changed_virtual_pages(v0, v1);
return ((S_virtual_pages_Allocation){ .f0 = v5, .f1 = v7, .f2 = 0, .f3 = 1 });
}
static void f__drop_virtual_pages(S_virtual_pages_Pages * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f__leave_virtual_pages(v0, v1);
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 126500208806, t_2, t_1->len);
((S_virtual_pages_PageSlot *)t_1->p)[t_2] = ((S_virtual_pages_PageSlot){ .f0 = INT64_C(-1), .f1 = INT64_C(0), .f2 = INT64_C(0), .f3 = 0, .f4 = 0 });
}
static inline uint8_t f_complete_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1, int32_t v2, int64_t v3, uint8_t v4) {
S_virtual_pages_PageSlot v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = (v3 == INT64_C(0));
if (!t_1) {
t_1 = (v2 < 0);
}
uint8_t t_2 = t_1;
if (!t_2) {
int32_t t_3 = f_slot_of(v0, v1);
t_2 = (t_3 != v2);
}
if (t_2) {
return 0;
}
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 126500208812, t_5, t_4->len);
S_virtual_pages_PageSlot t_6 = ((S_virtual_pages_PageSlot *)t_4->p)[t_5];
v5 = t_6;
uint8_t t_7 = v5.f3;
uint8_t t_8 = t_7;
if (!t_8) {
int64_t t_9 = v5.f1;
t_8 = (t_9 != v3);
}
if (t_8) {
return 0;
}
if (v4) {
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)v2;
int64_t t_12 = f__now_virtual_pages(v0);
uint8_t t_13 = v5.f4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 126500208815, t_11, t_10->len);
((S_virtual_pages_PageSlot *)t_10->p)[t_11] = ((S_virtual_pages_PageSlot){ .f0 = v1, .f1 = v3, .f2 = t_12, .f3 = 1, .f4 = t_13 });
} else {
tn_ks = ks; tn_ksd = 0;
f__drop_virtual_pages(v0, v2);
}
f__changed_virtual_pages(v0, v1);
return 1;
}
static inline uint8_t f_touch_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1) {
int32_t v2;
S_virtual_pages_PageSlot v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_slot_of(v0, v1);
v2 = t_1;
uint8_t t_2 = (v2 < 0);
if (!t_2) {
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 126500208825, t_4, t_3->len);
uint8_t t_5 = ((S_virtual_pages_PageSlot *)t_3->p)[t_4].f3;
t_2 = (!t_5);
}
if (t_2) {
return 0;
}
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 126500208826, t_7, t_6->len);
S_virtual_pages_PageSlot t_8 = ((S_virtual_pages_PageSlot *)t_6->p)[t_7];
v3 = t_8;
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)v2;
int64_t t_11 = v3.f1;
int64_t t_12 = f__now_virtual_pages(v0);
uint8_t t_13 = v3.f4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 126500208827, t_10, t_9->len);
((S_virtual_pages_PageSlot *)t_9->p)[t_10] = ((S_virtual_pages_PageSlot){ .f0 = v1, .f1 = t_11, .f2 = t_12, .f3 = 1, .f4 = t_13 });
return 1;
}
static inline uint8_t f_pin(S_virtual_pages_Pages * v0, int64_t v1, uint8_t v2) {
int32_t v3;
S_virtual_pages_PageSlot v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_slot_of(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
return 0;
}
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 126500208834, t_3, t_2->len);
S_virtual_pages_PageSlot t_4 = ((S_virtual_pages_PageSlot *)t_2->p)[t_3];
v4 = t_4;
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)v3;
int64_t t_7 = v4.f1;
int64_t t_8 = v4.f2;
uint8_t t_9 = v4.f3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 126500208835, t_6, t_5->len);
((S_virtual_pages_PageSlot *)t_5->p)[t_6] = ((S_virtual_pages_PageSlot){ .f0 = v1, .f1 = t_7, .f2 = t_8, .f3 = t_9, .f4 = v2 });
return 1;
}
static inline uint8_t f_evict(S_virtual_pages_Pages * v0, int64_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_slot_of(v0, v1);
v2 = t_1;
uint8_t t_2 = (v2 < 0);
if (!t_2) {
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 126500208841, t_4, t_3->len);
uint8_t t_5 = ((S_virtual_pages_PageSlot *)t_3->p)[t_4].f3;
t_2 = (!t_5);
}
uint8_t t_6 = t_2;
if (!t_6) {
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 126500208841, t_8, t_7->len);
uint8_t t_9 = ((S_virtual_pages_PageSlot *)t_7->p)[t_8].f4;
t_6 = t_9;
}
if (t_6) {
return 0;
}
tn_ks = ks; tn_ksd = 0;
f__drop_virtual_pages(v0, v2);
tn_arr * t_10 = v0->f0;
int64_t t_11 = (int64_t)6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 126500208843, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
((int64_t *)t_10->p)[t_11] = (t_12 + INT64_C(1));
f__changed_virtual_pages(v0, v1);
return 1;
}
static inline int32_t f_resolve_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1) {
tn_arr * t_1 = v0->f1;
tn_arr * t_2 = v0->f2;
int32_t t_3 = f_resolve_in(t_1, t_2, v1);
return t_3;
}
static inline int32_t f_resolve_in(tn_arr * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
int32_t t_1 = f_find_virtual_pages(v0, v1, v2);
v3 = t_1;
int32_t t_2;
uint8_t t_3 = (v3 >= 0);
if (t_3) {
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 126500208853, t_4, v0->len);
uint8_t t_5 = ((S_virtual_pages_PageSlot *)v0->p)[t_4].f3;
t_3 = t_5;
}
uint8_t t_6 = t_3;
switch (t_6) {
case INT64_C(1):
{
t_2 = v3;
break;
}
default: {
t_2 = (-1);
break;
}
}
return t_2;
}
static inline int32_t f_resolve_one(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
uint8_t t_1 = (((v3 | v4) >> (20 & 31)) != 0);
if (!t_1) {
t_1 = ((v5 >> (16 & 31)) != 0);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = ((v2 >> (5 & 31)) != 0);
}
if (t_2) {
return (-1);
}
int64_t t_3 = f_key_of(v2, v3, v4, v5);
int32_t t_4 = f_resolve_in(v0, v1, t_3);
return t_4;
}
static inline int32_t f_resolve_up(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
int32_t v7;
int32_t v8;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 126500208864, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 126500208864, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
{
for (v7 = v3; v7 < t_3; v7++) { 
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v7, v3, &t_4), 0)) tn_panic(217, 126500208865, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v7, v3, &t_5), 0)) tn_panic(217, 126500208865, 0, 0);
int64_t t_6 = f_key_of(v7, (v4 >> (t_4 & 31)), (v5 >> (t_5 & 31)), v6);
int32_t t_7 = f_resolve_in(v1, v2, t_6);
v8 = t_7;
if ((v8 >= 0)) {
return v8;
}
}

}

return (-1);
}
static inline int32_t f_changes_since(S_virtual_pages_Pages * v0, int64_t v1, int32_t v2) {
int64_t v3;
int64_t v4;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)7;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 126500208873, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
v3 = t_3;
if ((v1 == v3)) {
return 0;
}
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)8;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 126500208875, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
int64_t t_7 = (v3 - ((int64_t)INT64_C(512)));
int64_t t_8 = t_7 > t_6 ? t_7 : t_6;
v4 = t_8;
uint8_t t_9 = (v1 > v3);
if (!t_9) {
t_9 = (v1 < v4);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = ((v3 - v1) > ((int64_t)((int64_t)v2)));
}
if (t_10) {
return (-1);
}
int64_t t_11 = (v3 - v1);
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 126500208877, t_11, 4);
return ((int32_t)t_11);
}
static inline int32_t f__cell_virtual_pages(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v0 < 0);
if (!t_2) {
t_2 = (v0 > 65535);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
t_1 = (((-16777216) | ((int32_t)((uint32_t)v1 << (16 & 31)))) | v0);
break;
}
}
return t_1;
}
static inline int64_t f__write_row_virtual_pages(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
int32_t v8;
int64_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int64_t v15;
int64_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t t_1 = v4;
int64_t l_2 = v2->len; void *d_2 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v3, t_1, l_2), 1), 1, 1.0)) {
for (v8 = v3; v8 < t_1; v8++) { 
int64_t t_3 = (int64_t)v8;
((int32_t *)d_2)[t_3] = 0;
}
} else {
for (v8 = v3; v8 < t_1; v8++) { 
int64_t t_4 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 126500208896, t_4, l_2);
((int32_t *)d_2)[t_4] = 0;
}

}

v9 = INT64_C(0);
int32_t t_5 = v7;
int64_t l_6 = v2->len; void *d_6 = v2->p;
{
for (v10 = 0; v10 < t_5; v10++) { 
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v7, 1, &t_7), 0)) tn_panic(217, 126500208899, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, v10, &t_8), 0)) tn_panic(217, 126500208899, 0, 0);
v11 = t_8;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_9), 0)) tn_panic(217, 126500208901, 0, 0);
int32_t t_10 = ((t_9 >> (v11 & 31)) + 1);
int32_t t_11 = (v3 >> (v11 & 31));
{
for (v12 = t_11; v12 < t_10; v12++) { 
int64_t t_12 = f_key_of(v11, v12, (v5 >> (v11 & 31)), v6);
int32_t t_13 = f_resolve_virtual_pages(v1, t_12);
v13 = t_13;
if ((v13 < 0)) {
continue;
}
int32_t t_14 = f__cell_virtual_pages(v13, v11);
v14 = t_14;
int64_t t_15 = ((int64_t)((uint64_t)((int64_t)((int64_t)v12)) << (v11 & 63)));
int64_t t_16 = ((int64_t)((int64_t)v3));
int64_t t_17 = t_16 > t_15 ? t_16 : t_15;
v15 = t_17;
int64_t t_18 = ((int64_t)((uint64_t)(((int64_t)((int64_t)v12)) + INT64_C(1)) << (v11 & 63)));
int64_t t_19 = ((int64_t)((int64_t)v4));
int64_t t_20 = t_19 < t_18 ? t_19 : t_18;
v16 = t_20;
if (__builtin_expect((int32_t)v15 != v15, 0)) tn_panic(17, 126500208907, v15, 4);
if (__builtin_expect((int32_t)v16 != v16, 0)) tn_panic(17, 126500208907, v16, 4);
int32_t t_21 = ((int32_t)v16);
int32_t t_22 = ((int32_t)v15);
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_22, t_21, l_6), 1), 1, 1.0)) {
for (v17 = t_22; v17 < t_21; v17++) { 
int64_t t_23 = (int64_t)v17;
((int32_t *)d_6)[t_23] = v14;
}
} else {
for (v17 = t_22; v17 < t_21; v17++) { 
int64_t t_24 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_6, 0)) tn_panic(1, 126500208907, t_24, l_6);
((int32_t *)d_6)[t_24] = v14;
}

}

}

}

int32_t t_25 = v0->f4;
if ((v11 >= t_25)) {
continue;
}
int32_t t_26 = v0->f4;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v6, t_26, &t_27), 0)) tn_panic(217, 126500208910, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v11, &t_28), 0)) tn_panic(217, 126500208910, 0, 0);
int32_t t_29 = v0->f3;
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(t_28, t_29, &t_30), 0)) tn_panic(217, 126500208910, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, v5, &t_31), 0)) tn_panic(217, 126500208910, 0, 0);
v18 = t_31;
int32_t t_32 = v0->f2;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v18, t_32, &t_33), 0)) tn_panic(217, 126500208911, 0, 0);
v19 = t_33;
v20 = 0;
int32_t t_34 = v4;
int64_t t_35 = v19;
int64_t t_36 = INT64_C(0) + t_35;
tn_arr *r_37 = v0->f0; int64_t l_37 = r_37 ? r_37->len : 0; void *d_37 = r_37 ? r_37->p : 0;
int64_t t_38 = v19;
int64_t t_39 = INT64_C(0) + t_38;
tn_arr *r_40 = v0->f0; int64_t l_40 = r_40 ? r_40->len : 0; void *d_40 = r_40 ? r_40->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_36, v3, t_34) && tn_fits(t_36, v3, t_34, l_37) && tn_fits(INT64_C(0), v3, t_34, l_6) && tn_fits_int(t_39, v3, t_34) && tn_fits(t_39, v3, t_34, l_40) && tn_counts_in(v20, INT64_C(1), v3, t_34), 1), 1, 1.0)) {
for (v21 = v3; v21 < t_34; v21++) { 
int32_t t_41 = ((int32_t *)d_37)[((int64_t)v19 + (int64_t)v21)];
int32_t t_42 = ((int32_t *)d_6)[(int64_t)v21];
if ((t_41 != t_42)) {
int64_t t_43 = ((int64_t)v19 + (int64_t)v21);
int32_t t_44 = ((int32_t *)d_6)[(int64_t)v21];
((int32_t *)d_40)[t_43] = t_44;
v20 = (v20 + 1);
}
}
} else {
for (v21 = v3; v21 < t_34; v21++) { 
tn_arr * t_45 = v0->f0;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v19, v21, &t_46), 0)) tn_panic(217, 126500208914, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_45->len, 0)) tn_panic(1, 126500208914, t_47, t_45->len);
int32_t t_48 = ((int32_t *)t_45->p)[t_47];
int64_t t_49 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_6, 0)) tn_panic(1, 126500208914, t_49, l_6);
int32_t t_50 = ((int32_t *)d_6)[t_49];
if ((t_48 != t_50)) {
tn_arr * t_51 = v0->f0;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v19, v21, &t_52), 0)) tn_panic(217, 126500208915, 0, 0);
int64_t t_53 = (int64_t)t_52;
int64_t t_54 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_6, 0)) tn_panic(1, 126500208915, t_54, l_6);
int32_t t_55 = ((int32_t *)d_6)[t_54];
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_51->len, 0)) tn_panic(1, 126500208915, t_53, t_51->len);
((int32_t *)t_51->p)[t_53] = t_55;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v20, 1, &t_56), 0)) tn_panic(217, 126500208916, 0, 0);
v20 = t_56;
}
}

}

if ((v20 > 0)) {
tn_arr * t_57 = v0->f1;
int64_t t_58 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 126500208919, t_58, t_57->len);
((tn_u8 *)t_57->p)[t_58] = 1;
}
v9 = (v9 + ((int64_t)((int64_t)v20)));
}

}

return v9;
}
static inline uint8_t f__few_virtual_pages(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, int64_t v2, int32_t v3, int64_t v4) {
int64_t v5;
int32_t v6;
int64_t v7;
int32_t v8;
int64_t v9;
int64_t v10;
v5 = INT64_C(0);
int32_t t_1 = v3;
{
for (v6 = 0; v6 < t_1; v6++) { 
tn_arr * t_2 = v1->f3;
int64_t t_3 = ((v2 + INT64_C(1)) + ((int64_t)((int64_t)v6)));
int64_t t_4 = ((int64_t)INT64_C(512));
int64_t t_5 = (int64_t)((int32_t)(t_3 % t_4));
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_2->len, 0)) tn_panic(1, 126500208929, t_5, t_2->len);
int64_t t_6 = ((int64_t *)t_2->p)[t_5];
v7 = t_6;
int32_t t_7 = f_level_of(v7);
v8 = t_7;
int32_t t_8 = f_x_of(v7);
int32_t t_9 = v0->f2;
int64_t t_10 = ((int64_t)((uint64_t)(((int64_t)((int64_t)t_8)) + INT64_C(1)) << (v8 & 63)));
int64_t t_11 = ((int64_t)((int64_t)t_9));
int64_t t_12 = t_11 < t_10 ? t_11 : t_10;
int32_t t_13 = f_x_of(v7);
v9 = (t_12 - ((int64_t)((uint64_t)((int64_t)((int64_t)t_13)) << (v8 & 63))));
int32_t t_14 = f_y_of(v7);
int32_t t_15 = v0->f3;
int64_t t_16 = ((int64_t)((uint64_t)(((int64_t)((int64_t)t_14)) + INT64_C(1)) << (v8 & 63)));
int64_t t_17 = ((int64_t)((int64_t)t_15));
int64_t t_18 = t_17 < t_16 ? t_17 : t_16;
int32_t t_19 = f_y_of(v7);
v10 = (t_18 - ((int64_t)((uint64_t)((int64_t)((int64_t)t_19)) << (v8 & 63))));
v5 = (v5 + (v9 * v10));
int64_t t_20 = INT64_C(2);
if ((v5 > (v4 / t_20))) {
return 0;
}
}

}

return 1;
}
static inline int64_t f_rebuild_virtual_pages(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, int64_t v2) {
int32_t v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
int64_t v7;
int32_t v8;
int64_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
char *mark = tn_mark();
tn_arr * t_1 = v1->f0;
int64_t t_2 = (int64_t)7;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 126500208941, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((v2 == t_3)) {
int64_t t_4 = INT64_C(0);
tn_release(mark); return t_4;
}
tn_arr * t_5 = v1->f0;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 126500208942, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 126500208942, t_7, 4);
v3 = ((int32_t)t_7);
tn_arr * t_8 = v1->f0;
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 126500208943, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 126500208943, t_10, 4);
v4 = ((int32_t)t_10);
int32_t t_11 = v0->f2;
tn_arr * t_12 = tn_arr_fill(t_11, &(int32_t){ 0 }, 4, 126500208944);
v5 = t_12;
int32_t t_13;
uint8_t t_14 = (v2 < INT64_C(0));
switch (t_14) {
case INT64_C(1):
{
t_13 = (-1);
break;
}
default: {
int32_t t_15 = f_changes_since(v1, v2, 128);
t_13 = t_15;
break;
}
}
v6 = t_13;
v7 = INT64_C(0);
uint8_t t_16 = (v6 > 0);
if (t_16) {
int32_t t_17 = v0->f2;
int32_t t_18 = v0->f3;
uint8_t t_19 = f__few_virtual_pages(v0, v1, v2, v6, ((((int64_t)((int64_t)t_17)) * ((int64_t)((int64_t)t_18))) * ((int64_t)((int64_t)v4))));
t_16 = t_19;
}
if (t_16) {
int32_t t_20 = v6;
{
for (v8 = 0; v8 < t_20; v8++) { 
tn_arr * t_21 = v1->f3;
int64_t t_22 = ((v2 + INT64_C(1)) + ((int64_t)((int64_t)v8)));
int64_t t_23 = ((int64_t)INT64_C(512));
int64_t t_24 = (int64_t)((int32_t)(t_22 % t_23));
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 126500208949, t_24, t_21->len);
int64_t t_25 = ((int64_t *)t_21->p)[t_24];
v9 = t_25;
int32_t t_26 = f_level_of(v9);
v10 = t_26;
int32_t t_27 = f_x_of(v9);
int64_t t_28 = ((int64_t)((uint64_t)((int64_t)((int64_t)t_27)) << (v10 & 63)));
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 126500208951, t_28, 4);
v11 = ((int32_t)t_28);
int32_t t_29 = f_x_of(v9);
int32_t t_30 = v0->f2;
int64_t t_31 = ((int64_t)((uint64_t)(((int64_t)((int64_t)t_29)) + INT64_C(1)) << (v10 & 63)));
int64_t t_32 = ((int64_t)((int64_t)t_30));
int64_t t_33 = t_32 < t_31 ? t_32 : t_31;
if (__builtin_expect((int32_t)t_33 != t_33, 0)) tn_panic(17, 126500208952, t_33, 4);
v12 = ((int32_t)t_33);
int32_t t_34 = f_y_of(v9);
int64_t t_35 = ((int64_t)((uint64_t)((int64_t)((int64_t)t_34)) << (v10 & 63)));
if (__builtin_expect((int32_t)t_35 != t_35, 0)) tn_panic(17, 126500208953, t_35, 4);
v13 = ((int32_t)t_35);
int32_t t_36 = f_y_of(v9);
int32_t t_37 = v0->f3;
int64_t t_38 = ((int64_t)((uint64_t)(((int64_t)((int64_t)t_36)) + INT64_C(1)) << (v10 & 63)));
int64_t t_39 = ((int64_t)((int64_t)t_37));
int64_t t_40 = t_39 < t_38 ? t_39 : t_38;
if (__builtin_expect((int32_t)t_40 != t_40, 0)) tn_panic(17, 126500208954, t_40, 4);
v14 = ((int32_t)t_40);
int32_t t_41 = v14;
{
for (v15 = v13; v15 < t_41; v15++) { 
int32_t t_42 = f_layer_of(v9);
int64_t t_43 = f__write_row_virtual_pages(v0, v1, v5, v11, v12, v15, t_42, v3);
v7 = (v7 + t_43);
}

}

}

}

int64_t t_44 = v7;
tn_release(mark); return t_44;
}
int32_t t_45 = v4;
{
for (v16 = 0; v16 < t_45; v16++) { 
int32_t t_46 = v0->f3;
int32_t t_47 = t_46;
{
for (v17 = 0; v17 < t_47; v17++) { 
int32_t t_48 = v0->f2;
int64_t t_49 = f__write_row_virtual_pages(v0, v1, v5, 0, t_48, v17, v16, v3);
v7 = (v7 + t_49);
}

}

}

}

int64_t t_50 = v7;
tn_release(mark); return t_50;
}
static inline uint8_t f__finite_virtual_prefetch(double v0) {
return ((v0 - v0) == (0.0));
}
static inline double f__inside_virtual_prefetch(double v0) {
double t_1 = tn_max_f64((0.0), v0);
double t_2 = tn_min_f64((1.0), t_1);
return t_2;
}
static inline double f__part_virtual_prefetch(double v0) {
double t_1 = floor(v0);
return (v0 - t_1);
}
static inline double f_addressed(double v0, int32_t v1) {
if ((v1 == 1)) {
double t_1 = f__part_virtual_prefetch(v0);
return t_1;
}
if ((v1 == 2)) {
double t_2 = f__part_virtual_prefetch((v0 * (0.5)));
double t_3 = ((t_2 * (2.0)) - (1.0));
double t_4 = fabs(t_3);
return ((1.0) - t_4);
}
double t_5 = f__inside_virtual_prefetch(v0);
return t_5;
}
static inline uint8_t f__usable_virtual_prefetch(S_virtual_prefetch_Region v0, S_virtual_prefetch_Limits v1) {
double t_1 = v0.f0;
uint8_t t_2 = f__finite_virtual_prefetch(t_1);
uint8_t t_3 = t_2;
if (t_3) {
double t_4 = v0.f2;
uint8_t t_5 = f__finite_virtual_prefetch(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
double t_7 = v0.f1;
uint8_t t_8 = f__finite_virtual_prefetch(t_7);
t_6 = t_8;
}
uint8_t t_9 = t_6;
if (t_9) {
double t_10 = v0.f3;
uint8_t t_11 = f__finite_virtual_prefetch(t_10);
t_9 = t_11;
}
uint8_t t_12 = t_9;
if (t_12) {
int32_t t_13 = v0.f4;
t_12 = (t_13 >= 0);
}
uint8_t t_14 = t_12;
if (t_14) {
int32_t t_15 = v0.f4;
int32_t t_16 = v1.f3;
t_14 = (t_15 < t_16);
}
uint8_t t_17 = t_14;
if (t_17) {
int32_t t_18 = v0.f5;
t_17 = (t_18 >= 0);
}
uint8_t t_19 = t_17;
if (t_19) {
int32_t t_20 = v0.f5;
int32_t t_21 = v1.f2;
t_19 = (t_20 < t_21);
}
uint8_t t_22 = t_19;
if (t_22) {
double t_23 = v0.f2;
double t_24 = f__inside_virtual_prefetch(t_23);
double t_25 = v0.f0;
double t_26 = f__inside_virtual_prefetch(t_25);
t_22 = ((uint8_t)tn_lt_f64(t_26, t_24));
}
uint8_t t_27 = t_22;
if (t_27) {
double t_28 = v0.f3;
double t_29 = f__inside_virtual_prefetch(t_28);
double t_30 = v0.f1;
double t_31 = f__inside_virtual_prefetch(t_30);
t_27 = ((uint8_t)tn_lt_f64(t_31, t_29));
}
return t_27;
}
static inline int32_t f__first_virtual_prefetch(double v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_1), 0)) tn_panic(217, 83382763601, 0, 0);
double t_2 = f__inside_virtual_prefetch(v0);
double t_3 = floor((t_2 * ((double)v1)));
int32_t t_4 = tn_f2i32(t_3);
int32_t t_5 = t_4 > 0 ? t_4 : 0;
int32_t t_6 = t_5 < t_1 ? t_5 : t_1;
return t_6;
}
static inline int32_t f__last_virtual_prefetch(double v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_1), 0)) tn_panic(217, 83382763603, 0, 0);
double t_2 = f__inside_virtual_prefetch(v0);
int32_t t_3 = tn_f2i32((f_ceil((t_2 * ((double)v1)))));
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 83382763603, 0, 0);
int32_t t_5 = t_4 > 0 ? t_4 : 0;
int32_t t_6 = t_5 < t_1 ? t_5 : t_1;
return t_6;
}
static tn_arr * f_plan_virtual_prefetch(tn_arr * v0, S_virtual_prefetch_Limits v1, void * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
S_virtual_prefetch__Seen v8;
tn_map * v9;
tn_arr * v10;
uint8_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
S_virtual_prefetch__Seen v16;
S_virtual_prefetch_Region v17;
int64_t l_1 = v3->len; void *d_1 = v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 7, l_1), 1), 1, 1.0)) {
for (v4 = 0; v4 < 7; v4++) { 
int64_t t_2 = (int64_t)v4;
((int64_t *)d_1)[t_2] = INT64_C(0);
}
} else {
for (v4 = 0; v4 < 7; v4++) { 
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)l_1, 0)) tn_panic(1, 83382763608, t_3, l_1);
((int64_t *)d_1)[t_3] = INT64_C(0);
}

}

int32_t t_4 = v0->len;
int32_t t_5 = v1.f4;
int32_t t_6 = t_5 < t_4 ? t_5 : t_4;
v5 = t_6;
int64_t t_7 = (int64_t)0;
int32_t t_8 = v0->len;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763610, t_7, v3->len);
((int64_t *)v3->p)[t_7] = ((int64_t)(((int64_t)t_8) - ((int64_t)v5)));
tn_arr * t_9 = tn_arr_new(0, sizeof(S_virtual_prefetch__Seen), 83382763611);
v6 = t_9;
int32_t t_10 = v5;
{
for (v7 = 0; v7 < t_10; v7++) { 
int64_t t_11 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 83382763613, t_11, v0->len);
S_virtual_prefetch_Region t_12 = ((S_virtual_prefetch_Region *)v0->p)[t_11];
uint8_t t_13 = f__usable_virtual_prefetch(t_12, v1);
if (t_13) {
int64_t t_14 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 83382763613, t_14, v0->len);
S_virtual_prefetch_Region t_15 = ((S_virtual_prefetch_Region *)v0->p)[t_14];
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_virtual_prefetch__Seen));
((S_virtual_prefetch__Seen *)v6->p)[v6->len++] = ((S_virtual_prefetch__Seen){ .f0 = t_15, .f1 = v7 });
} else {
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763613, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
((int64_t *)v3->p)[t_16] = (t_17 + INT64_C(1));
}
}

}

tn_arr *x_18 = v6;
int64_t n_18 = x_18->len;
S_virtual_prefetch__Seen *p_18 = x_18->p;
tn_arr *t_18 = tn_arr_new(n_18, 8, 83382763615);
int64_t *o_18 = t_18->p;
struct c_mesh_reduce_242 c_mesh_reduce_242 = { p_18, o_18 };
if (tn_par(w_mesh_reduce_231, &c_mesh_reduce_242, sizeof c_mesh_reduce_242, n_18, 17, 0)) {
} else {
for (int64_t i_18 = 0; i_18 < n_18; i_18++) {
v8 = p_18[i_18];
int32_t t_19 = v8.f0.f6;
int32_t t_20 = v8.f1;
o_18[i_18] = (((- ((int64_t)((int64_t)t_19))) * INT64_C(4096)) + ((int64_t)((int64_t)t_20)));
}
}
tn_sort_keys(x_18, sizeof(S_virtual_prefetch__Seen), t_18, 6);
tn_map * t_21 = tn_map_new(0);
v9 = t_21;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(0, 8, 83382763617);
#else
tn_arr * t_22 = tn_arr_new(0, 4, 83382763617);
#endif
v10 = t_22;
v11 = 0;
int32_t t_23 = v1.f2;
int32_t t_24 = t_23;
{
for (v12 = 0; v12 < t_24; v12++) { 
int32_t t_25 = v1.f2;
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(t_25, 1, &t_26), 0)) tn_panic(217, 83382763620, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_sub_overflow(t_26, v12, &t_27), 0)) tn_panic(217, 83382763620, 0, 0);
v13 = t_27;
int32_t t_28 = v1.f0;
int32_t t_29 = f_tiles_at(t_28, v13);
v14 = t_29;
int32_t t_30 = v1.f1;
int32_t t_31 = f_tiles_at(t_30, v13);
v15 = t_31;
tn_arr * t_32 = v6;
for (int64_t it_32 = 0; it_32 < t_32->len; it_32++) { 
v16 = ((S_virtual_prefetch__Seen *)t_32->p)[it_32];
S_virtual_prefetch_Region t_33 = v16.f0;
v17 = t_33;
if (v11) {
break;
}
int32_t t_34 = v17.f5;
if ((v13 < t_34)) {
continue;
}
double t_35 = v17.f0;
int32_t t_36 = f__first_virtual_prefetch(t_35, v14);
double t_37 = v17.f2;
int32_t t_38 = f__last_virtual_prefetch(t_37, v14);
double t_39 = v17.f1;
int32_t t_40 = f__first_virtual_prefetch(t_39, v15);
double t_41 = v17.f3;
int32_t t_42 = f__last_virtual_prefetch(t_41, v15);
uint8_t t_43 = f__examine(v13, t_36, t_38, t_40, t_42, v17, v1, v2, v9, v10, v3);
v11 = t_43;
}


if (v11) {
break;
}
}

}

int64_t t_44 = (int64_t)6;
int64_t t_45;
uint8_t t_46 = v11;
switch (t_46) {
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
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763631, t_44, v3->len);
((int64_t *)v3->p)[t_44] = t_45;
int64_t t_47 = (int64_t)1;
int32_t t_48 = v10->len;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763632, t_47, v3->len);
((int64_t *)v3->p)[t_47] = ((int64_t)((int64_t)t_48));
tn_arr * t_49 = f__ordered_virtual_prefetch(v10, v1, v3);
return t_49;
}
static inline uint8_t f__examine(int32_t v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, S_virtual_prefetch_Region v5, S_virtual_prefetch_Limits v6, void * v7, tn_map * v8, tn_arr * v9, tn_arr * v10) {
int32_t v11;
int32_t v12;
int64_t v13;
int32_t v14;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_1), 0)) tn_panic(217, 83382763638, 0, 0);
int32_t t_2 = t_1;
{
for (v11 = v3; v11 < t_2; v11++) { 
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_3), 0)) tn_panic(217, 83382763639, 0, 0);
int32_t t_4 = t_3;
{
for (v12 = v1; v12 < t_4; v12++) { 
int32_t t_5 = v5.f4;
int64_t t_6 = f_key_of(v0, v12, v11, t_5);
v13 = t_6;
uint8_t t_7 = tn_map_find(v8, (int64_t)v13, 0) != 0;
if (t_7) {
int32_t t_8 = *(int32_t *)tn_map_at(v8, (int64_t)v13, 0, 83382763642);
v14 = t_8;
uint8_t t_9 = (v14 >= 0);
if (t_9) {
int64_t t_10 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v9->len, 0)) tn_panic(1, 83382763643, t_10, v9->len);
S_virtual_prefetch__Candidate * t_11 = ((S_virtual_prefetch__Candidate * *)v9->p)[t_10];
int32_t t_12 = t_11->f1;
int32_t t_13 = v5.f6;
t_9 = (t_12 < t_13);
}
if (t_9) {
int64_t t_14 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v9->len, 0)) tn_panic(1, 83382763643, t_14, v9->len);
S_virtual_prefetch__Candidate * t_15 = ((S_virtual_prefetch__Candidate * *)v9->p)[t_14];
int32_t t_16 = v5.f6;
t_15->f1 = t_16;
}
continue;
}
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v10->len, 0)) tn_panic(1, 83382763646, t_17, v10->len);
int64_t t_18 = ((int64_t *)v10->p)[t_17];
int32_t t_19 = v6.f6;
if ((t_18 == ((int64_t)((int64_t)t_19)))) {
return 1;
}
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v10->len, 0)) tn_panic(1, 83382763647, t_20, v10->len);
int64_t t_21 = ((int64_t *)v10->p)[t_20];
((int64_t *)v10->p)[t_20] = (t_21 + INT64_C(1));
uint8_t t_22 = ((uint8_t (*)(void *, int64_t))*(void **)v7)(v7, v13);
if (t_22) {
*(int32_t *)tn_map_put(v8, (int64_t)v13, 0) = (-1);
int64_t t_23 = (int64_t)3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v10->len, 0)) tn_panic(1, 83382763650, t_23, v10->len);
int64_t t_24 = ((int64_t *)v10->p)[t_23];
((int64_t *)v10->p)[t_23] = (t_24 + INT64_C(1));
continue;
}
int32_t t_25 = v9->len;
int32_t t_26 = v6.f5;
if ((t_25 == t_26)) {
return 1;
}
int32_t t_27 = v9->len;
*(int32_t *)tn_map_put(v8, (int64_t)v13, 0) = t_27;
int32_t t_28 = v5.f6;
S_virtual_prefetch__Candidate * t_29 = tn_alloc(sizeof(S_virtual_prefetch__Candidate));
t_29->f0 = v13;
t_29->f1 = t_28;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((S_virtual_prefetch__Candidate * *)v9->p)[v9->len++] = t_29;
}

}

}

}

return 0;
}
static tn_arr * f__ordered_virtual_prefetch(tn_arr * v0, S_virtual_prefetch_Limits v1, tn_arr * v2) {
S_virtual_prefetch__Candidate * v3;
S_virtual_prefetch__Candidate * v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
S_virtual_prefetch__Candidate * v8;
int32_t v9;
c_mesh_reduce_243 q_1 = { 0 };
s_mesh_reduce_12(&q_1, v0, 0);
int32_t t_2 = v0->len;
int32_t t_3 = v1.f7;
int32_t t_4 = t_3 < t_2 ? t_3 : t_2;
v5 = t_4;
int64_t t_5 = (int64_t)4;
int32_t t_6 = v0->len;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 83382763664, t_5, v2->len);
((int64_t *)v2->p)[t_5] = ((int64_t)(((int64_t)t_6) - ((int64_t)v5)));
int64_t t_7 = (int64_t)5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 83382763665, t_7, v2->len);
((int64_t *)v2->p)[t_7] = ((int64_t)((int64_t)v5));
tn_arr * t_8 = tn_arr_new(0, sizeof(S_virtual_prefetch_Request), 83382763666);
v6 = t_8;
int32_t t_9 = v5;
{
for (v7 = 0; v7 < t_9; v7++) { 
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 83382763668, t_10, v0->len);
S_virtual_prefetch__Candidate * t_11 = ((S_virtual_prefetch__Candidate * *)v0->p)[t_10];
v8 = t_11;
int64_t t_12 = v8->f0;
int32_t t_13 = f_level_of(t_12);
v9 = t_13;
int64_t t_14 = v8->f0;
int32_t t_15 = f_x_of(t_14);
int64_t t_16 = v8->f0;
int32_t t_17 = f_y_of(t_16);
int64_t t_18 = v8->f0;
int32_t t_19 = f_layer_of(t_18);
uint8_t t_20 = v1.f8;
uint8_t t_21 = t_20;
if (t_21) {
int32_t t_22 = v1.f2;
int32_t t_23; if (__builtin_expect(__builtin_sub_overflow(t_22, 1, &t_23), 0)) tn_panic(217, 83382763675, 0, 0);
t_21 = (v9 == t_23);
}
int32_t t_24 = v8->f1;
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_virtual_prefetch_Request));
((S_virtual_prefetch_Request *)v6->p)[v6->len++] = ((S_virtual_prefetch_Request){ .f0 = v9, .f1 = t_15, .f2 = t_17, .f3 = t_19, .f4 = t_21, .f5 = t_24 });
}

}

return v6;
}
static inline uint8_t f__before_virtual_prefetch(S_virtual_prefetch__Candidate * v0, S_virtual_prefetch__Candidate * v1) {
int32_t v2;
int32_t v3;
int64_t t_1 = v0->f0;
int32_t t_2 = f_level_of(t_1);
v2 = t_2;
int64_t t_3 = v1->f0;
int32_t t_4 = f_level_of(t_3);
v3 = t_4;
uint8_t t_5;
uint8_t t_6 = (v2 != v3);
switch (t_6) {
case INT64_C(1):
{
t_5 = (v2 > v3);
break;
}
default: {
uint8_t t_7;
int32_t t_8 = v0->f1;
int32_t t_9 = v1->f1;
uint8_t t_10 = (t_8 != t_9);
switch (t_10) {
case INT64_C(1):
{
int32_t t_11 = v0->f1;
int32_t t_12 = v1->f1;
t_7 = (t_11 > t_12);
break;
}
default: {
int64_t t_13 = v0->f0;
int64_t t_14 = v1->f0;
t_7 = (t_13 < t_14);
break;
}
}
t_5 = t_7;
break;
}
}
return t_5;
}
static inline uint8_t f__real_virtual_prefetch(int32_t v0, S_virtual_prefetch_Limits v1) {
int32_t v2;
v2 = ((v0 >> (22 & 31)) & 31);
uint8_t t_1 = (v0 < 0);
if (t_1) {
int32_t t_2 = v1.f2;
t_1 = (v2 < t_2);
}
uint8_t t_3 = t_1;
if (t_3) {
int32_t t_4 = v1.f3;
t_3 = (((v0 >> (27 & 31)) & 15) < t_4);
}
uint8_t t_5 = t_3;
if (t_5) {
int32_t t_6 = v1.f0;
int32_t t_7 = f_tiles_at(t_6, v2);
t_5 = ((v0 & 2047) < t_7);
}
uint8_t t_8 = t_5;
if (t_8) {
int32_t t_9 = v1.f1;
int32_t t_10 = f_tiles_at(t_9, v2);
t_8 = (((v0 >> (11 & 31)) & 2047) < t_10);
}
return t_8;
}
static tn_arr * f_decode_virtual_prefetch(tn_arr * v0, S_virtual_prefetch_Limits v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_map * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int64_t v11;
S_virtual_prefetch__Count * v12;
S_virtual_prefetch__Count * v13;
int32_t v14;
tn_arr * v15;
int32_t v16;
int64_t l_1 = v4->len; void *d_1 = v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 6, l_1), 1), 1, 1.0)) {
for (v5 = 0; v5 < 6; v5++) { 
int64_t t_2 = (int64_t)v5;
((int64_t *)d_1)[t_2] = INT64_C(0);
}
} else {
for (v5 = 0; v5 < 6; v5++) { 
int64_t t_3 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)l_1, 0)) tn_panic(1, 83382763719, t_3, l_1);
((int64_t *)d_1)[t_3] = INT64_C(0);
}

}

int64_t t_4 = (int64_t)0;
int32_t t_5 = v0->len;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 83382763720, t_4, v4->len);
((int64_t *)v4->p)[t_4] = ((int64_t)((int64_t)t_5));
tn_map * t_6 = tn_map_new(0);
v6 = t_6;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(0, 8, 83382763722);
#else
tn_arr * t_7 = tn_arr_new(0, 4, 83382763722);
#endif
v7 = t_7;
v8 = 0;
for (;;) { 
int32_t t_8 = v0->len;
if (!(v8 < t_8)) break;
int64_t t_9 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 83382763725, t_9, v0->len);
int32_t t_10 = ((int32_t *)v0->p)[t_9];
v9 = t_10;
v10 = v8;
v8 = (v8 + 1);
for (;;) { 
int32_t t_11 = v0->len;
uint8_t t_12 = (v8 < t_11);
if (t_12) {
int64_t t_13 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 83382763728, t_13, v0->len);
int32_t t_14 = ((int32_t *)v0->p)[t_13];
t_12 = (t_14 == v9);
}
if (!t_12) break;
v8 = (v8 + 1);
}


v11 = ((int64_t)(((int64_t)v8) - ((int64_t)v10)));
uint8_t t_15 = f__real_virtual_prefetch(v9, v1);
if ((!t_15)) {
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 83382763731, t_16, v4->len);
int64_t t_17 = ((int64_t *)v4->p)[t_16];
((int64_t *)v4->p)[t_16] = (t_17 + v11);
} else {
uint8_t t_18 = tn_map_find(v6, (int64_t)v9, 0) != 0;
if (t_18) {
int32_t t_19 = *(int32_t *)tn_map_at(v6, (int64_t)v9, 0, 83382763733);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v7->len, 0)) tn_panic(1, 83382763733, t_20, v7->len);
S_virtual_prefetch__Count * t_21 = ((S_virtual_prefetch__Count * *)v7->p)[t_20];
int64_t t_22 = t_21->f1;
t_21->f1 = (t_22 + v11);
} else {
int32_t t_23 = v7->len;
if ((t_23 < v2)) {
int32_t t_24 = v7->len;
*(int32_t *)tn_map_put(v6, (int64_t)v9, 0) = t_24;
S_virtual_prefetch__Count * t_25 = tn_alloc(sizeof(S_virtual_prefetch__Count));
t_25->f0 = v9;
t_25->f1 = v11;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((S_virtual_prefetch__Count * *)v7->p)[v7->len++] = t_25;
} else {
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v4->len, 0)) tn_panic(1, 83382763738, t_26, v4->len);
int64_t t_27 = ((int64_t *)v4->p)[t_26];
((int64_t *)v4->p)[t_26] = (t_27 + v11);
}
}
}
}


int64_t t_28 = (int64_t)2;
int32_t t_29 = v7->len;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v4->len, 0)) tn_panic(1, 83382763741, t_28, v4->len);
((int64_t *)v4->p)[t_28] = ((int64_t)((int64_t)t_29));
c_mesh_reduce_244 q_30 = { 0 };
s_mesh_reduce_13(&q_30, v7, 1);
int32_t t_31 = v7->len;
int32_t t_32 = v3 < t_31 ? v3 : t_31;
v14 = t_32;
int64_t t_33 = (int64_t)4;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v4->len, 0)) tn_panic(1, 83382763744, t_33, v4->len);
((int64_t *)v4->p)[t_33] = ((int64_t)((int64_t)v14));
int64_t t_34 = (int64_t)5;
int32_t t_35 = v7->len;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v4->len, 0)) tn_panic(1, 83382763745, t_34, v4->len);
((int64_t *)v4->p)[t_34] = ((int64_t)(((int64_t)t_35) - ((int64_t)v14)));
tn_arr * t_36 = tn_arr_new(0, sizeof(S_virtual_prefetch_Region), 83382763746);
v15 = t_36;
int32_t t_37 = v14;
{
for (v16 = 0; v16 < t_37; v16++) { 
int64_t t_38 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v7->len, 0)) tn_panic(1, 83382763747, t_38, v7->len);
S_virtual_prefetch__Count * t_39 = ((S_virtual_prefetch__Count * *)v7->p)[t_38];
S_virtual_prefetch_Region t_40 = f__region_virtual_prefetch(t_39, v1);
if (__builtin_expect(v15->len == v15->cap, 0)) tn_grow(v15, sizeof(S_virtual_prefetch_Region));
((S_virtual_prefetch_Region *)v15->p)[v15->len++] = t_40;
}

}

return v15;
}
static inline S_virtual_prefetch_Region f__region_virtual_prefetch(S_virtual_prefetch__Count * v0, S_virtual_prefetch_Limits v1) {
int32_t v2;
double v3;
double v4;
double v5;
double v6;
int32_t t_1 = v0->f0;
v2 = ((t_1 >> (22 & 31)) & 31);
int32_t t_2 = v0->f0;
v3 = ((double)(t_2 & 2047));
int32_t t_3 = v0->f0;
v4 = ((double)((t_3 >> (11 & 31)) & 2047));
int32_t t_4 = v1.f0;
int32_t t_5 = f_tiles_at(t_4, v2);
v5 = ((double)t_5);
int32_t t_6 = v1.f1;
int32_t t_7 = f_tiles_at(t_6, v2);
v6 = ((double)t_7);
int32_t t_8 = v0->f0;
int64_t t_9 = v0->f1;
int64_t t_10 = INT64_C(2147483647);
int64_t t_11 = t_10 < t_9 ? t_10 : t_9;
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 83382763757, t_11, 4);
S_virtual_prefetch_Region t_12 = (S_virtual_prefetch_Region){ .f0 = (v3 / v5), .f1 = (v4 / v6), .f2 = ((v3 + (1.0)) / v5), .f3 = ((v4 + (1.0)) / v6), .f4 = ((t_8 >> (27 & 31)) & 15), .f5 = v2, .f6 = ((int32_t)t_11) };
return t_12;
}
static inline uint8_t f__more_virtual_prefetch(S_virtual_prefetch__Count * v0, S_virtual_prefetch__Count * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int64_t t_1 = v0->f1;
int64_t t_2 = v1->f1;
if ((t_1 != t_2)) {
int64_t t_3 = v0->f1;
int64_t t_4 = v1->f1;
return (t_3 > t_4);
}
int32_t t_5 = v0->f0;
v2 = ((t_5 >> (22 & 31)) & 31);
int32_t t_6 = v1->f0;
v3 = ((t_6 >> (22 & 31)) & 31);
if ((v2 != v3)) {
return (v2 > v3);
}
int32_t t_7 = v0->f0;
v4 = ((t_7 >> (27 & 31)) & 15);
int32_t t_8 = v1->f0;
v5 = ((t_8 >> (27 & 31)) & 15);
uint8_t t_9;
uint8_t t_10 = (v4 != v5);
switch (t_10) {
case INT64_C(1):
{
t_9 = (v4 < v5);
break;
}
default: {
int32_t t_11 = v0->f0;
int32_t t_12 = v1->f0;
t_9 = ((t_11 & 4194303) < (t_12 & 4194303));
break;
}
}
return t_9;
}
static inline int64_t f_page_at_virtual_prefetch(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
int32_t v8;
int32_t v9;
uint8_t t_1 = f__finite_virtual_prefetch(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__finite_virtual_prefetch(v1);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
t_4 = (v6 < 0);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v6 > 2);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v7 < 0);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v7 > 2);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v2 < 0);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v2 >= 31);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v3 < 0);
}
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v3 >= 16);
}
uint8_t t_12 = t_11;
if (!t_12) {
t_12 = (v4 < 1);
}
uint8_t t_13 = t_12;
if (!t_13) {
t_13 = (v4 > 2048);
}
uint8_t t_14 = t_13;
if (!t_14) {
t_14 = (v5 < 1);
}
uint8_t t_15 = t_14;
if (!t_15) {
t_15 = (v5 > 2048);
}
if (t_15) {
return INT64_C(-1);
}
int32_t t_16 = f_tiles_at(v4, v2);
v8 = t_16;
int32_t t_17 = f_tiles_at(v5, v2);
v9 = t_17;
double t_18 = f_addressed(v0, v6);
int32_t t_19 = tn_f2i32((t_18 * ((double)v8)));
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(v8, 1, &t_20), 0)) tn_panic(217, 83382763776, 0, 0);
int32_t t_21 = t_20 < t_19 ? t_20 : t_19;
double t_22 = f_addressed(v1, v7);
int32_t t_23 = tn_f2i32((t_22 * ((double)v9)));
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(v9, 1, &t_24), 0)) tn_panic(217, 83382763776, 0, 0);
int32_t t_25 = t_24 < t_23 ? t_24 : t_23;
int64_t t_26 = f_key_of(v2, t_21, t_25, v3);
return t_26;
}
static inline int32_t f__split_virtual_prefetch(double v0, double v1, int32_t v2, tn_arr * v3) {
int32_t v4;
double v5;
int32_t v6;
double v7;
double v8;
double v9;
uint8_t t_1 = f__finite_virtual_prefetch(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__finite_virtual_prefetch(v1);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
t_4 = (v1 <= v0);
}
uint8_t t_5 = t_4;
if (!t_5) {
double t_6 = fabs(v0);
t_5 = (t_6 > (100000000.0));
}
uint8_t t_7 = t_5;
if (!t_7) {
double t_8 = fabs(v1);
t_7 = (t_8 > (100000000.0));
}
uint8_t t_9 = t_7;
if (!t_9) {
t_9 = (v2 < 0);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v2 > 2);
}
if (t_10) {
return (-1);
}
if ((v2 == 0)) {
int64_t t_11 = (int64_t)0;
double t_12 = f__inside_virtual_prefetch(v0);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763785, t_11, v3->len);
((double *)v3->p)[t_11] = t_12;
int64_t t_13 = (int64_t)1;
double t_14 = f__inside_virtual_prefetch(v1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763786, t_13, v3->len);
((double *)v3->p)[t_13] = t_14;
int32_t t_15;
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763787, t_16, v3->len);
double t_17 = ((double *)v3->p)[t_16];
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763787, t_18, v3->len);
double t_19 = ((double *)v3->p)[t_18];
uint8_t t_20 = ((uint8_t)tn_lt_f64(t_19, t_17));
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
return t_15;
}
double t_21;
uint8_t t_22 = (v2 == 1);
switch (t_22) {
case INT64_C(1):
{
t_21 = (1.0);
break;
}
default: {
t_21 = (2.0);
break;
}
}
if (((v1 - v0) >= t_21)) {
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763790, t_23, v3->len);
((double *)v3->p)[t_23] = (0.0);
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v3->len, 0)) tn_panic(1, 83382763791, t_24, v3->len);
((double *)v3->p)[t_24] = (1.0);
return 1;
}
v4 = 0;
v5 = v0;
int64_t l_25 = v3->len; void *d_25 = v3->p;
if (__builtin_expect(tn_counts_in(v4, INT64_C(1), 0, 4), 1)) {
for (v6 = 0; v6 < 4; v6++) { 
if ((v5 >= v1)) {
break;
}
double t_26 = floor(v5);
double t_27 = tn_min_f64(v1, (t_26 + (1.0)));
v7 = t_27;
if ((v7 <= v5)) {
return (-1);
}
double t_28 = f_addressed(v5, v2);
v8 = t_28;
double t_29;
uint8_t t_30 = (v2 == 1);
if (t_30) {
double t_31 = floor(v7);
t_30 = (v7 == t_31);
}
uint8_t t_32 = t_30;
switch (t_32) {
case INT64_C(1):
{
t_29 = (1.0);
break;
}
default: {
double t_33 = f_addressed(v7, v2);
t_29 = t_33;
break;
}
}
v9 = t_29;
if ((v8 != v9)) {
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_34), 0)) tn_panic(217, 83382763804, 0, 0);
int64_t t_35 = (int64_t)t_34;
double t_36 = tn_min_f64(v8, v9);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_25, 0)) tn_panic(1, 83382763804, t_35, l_25);
((double *)d_25)[t_35] = t_36;
int32_t t_37; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_37), 0)) tn_panic(217, 83382763805, 0, 0);
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 83382763805, 0, 0);
int64_t t_39 = (int64_t)t_38;
double t_40 = tn_max_f64(v8, v9);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_25, 0)) tn_panic(1, 83382763805, t_39, l_25);
((double *)d_25)[t_39] = t_40;
v4 = (v4 + 1);
}
v5 = v7;
}
} else {
for (v6 = 0; v6 < 4; v6++) { 
if ((v5 >= v1)) {
break;
}
double t_41 = floor(v5);
double t_42 = tn_min_f64(v1, (t_41 + (1.0)));
v7 = t_42;
if ((v7 <= v5)) {
return (-1);
}
double t_43 = f_addressed(v5, v2);
v8 = t_43;
double t_44;
uint8_t t_45 = (v2 == 1);
if (t_45) {
double t_46 = floor(v7);
t_45 = (v7 == t_46);
}
uint8_t t_47 = t_45;
switch (t_47) {
case INT64_C(1):
{
t_44 = (1.0);
break;
}
default: {
double t_48 = f_addressed(v7, v2);
t_44 = t_48;
break;
}
}
v9 = t_44;
if ((v8 != v9)) {
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_49), 0)) tn_panic(217, 83382763804, 0, 0);
int64_t t_50 = (int64_t)t_49;
double t_51 = tn_min_f64(v8, v9);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_25, 0)) tn_panic(1, 83382763804, t_50, l_25);
((double *)d_25)[t_50] = t_51;
int32_t t_52; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_52), 0)) tn_panic(217, 83382763805, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 83382763805, 0, 0);
int64_t t_54 = (int64_t)t_53;
double t_55 = tn_max_f64(v8, v9);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_25, 0)) tn_panic(1, 83382763805, t_54, l_25);
((double *)d_25)[t_54] = t_55;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_56), 0)) tn_panic(217, 83382763806, 0, 0);
v4 = t_56;
}
v5 = v7;
}

}

int32_t t_57;
uint8_t t_58 = (v5 >= v1);
switch (t_58) {
case INT64_C(1):
{
t_57 = v4;
break;
}
default: {
t_57 = (-1);
break;
}
}
return t_57;
}
static inline uint8_t f_wrapped_virtual_prefetch(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
S_virtual_prefetch_Region v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = (v3 < 1);
if (!t_1) {
t_1 = (v3 > 4096);
}
uint8_t t_2 = t_1;
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > v3);
}
uint8_t t_4 = t_2;
if (!t_4) {
t_4 = (v1 < 0);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v1 > 2);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v2 < 0);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v2 > 2);
}
if (t_7) {
return 0;
}
tn_arr * t_8 = tn_arr_fill(8, &(double){ (0.0) }, 8, 83382763816);
v5 = t_8;
tn_arr * t_9 = tn_arr_fill(8, &(double){ (0.0) }, 8, 83382763817);
v6 = t_9;
tn_arr * t_10 = v0;
for (int64_t it_10 = 0; it_10 < t_10->len; it_10++) { 
v7 = ((S_virtual_prefetch_Region *)t_10->p)[it_10];
double t_11 = v7.f0;
double t_12 = v7.f2;
int32_t t_13 = f__split_virtual_prefetch(t_11, t_12, v1, v5);
v8 = t_13;
int32_t t_14;
uint8_t t_15 = (v8 < 0);
switch (t_15) {
case INT64_C(1):
{
t_14 = (-1);
break;
}
default: {
double t_16 = v7.f1;
double t_17 = v7.f3;
int32_t t_18 = f__split_virtual_prefetch(t_16, t_17, v2, v6);
t_14 = t_18;
break;
}
}
v9 = t_14;
uint8_t t_19 = (v9 < 0);
if (!t_19) {
int32_t t_20 = v7.f4;
t_19 = (t_20 < 0);
}
uint8_t t_21 = t_19;
if (!t_21) {
int32_t t_22 = v7.f5;
t_21 = (t_22 < 0);
}
uint8_t t_23 = t_21;
if (!t_23) {
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v8, v9, &t_24), 0)) tn_panic(217, 83382763821, 0, 0);
int32_t t_25 = v4->len;
t_23 = (t_24 > (v3 - t_25));
}
if (t_23) {
return 0;
}
int32_t t_26 = v8;
{
for (v10 = 0; v10 < t_26; v10++) { 
int32_t t_27 = v9;
{
for (v11 = 0; v11 < t_27; v11++) { 
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(2, v10, &t_28), 0)) tn_panic(217, 83382763824, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v5->len, 0)) tn_panic(1, 83382763824, t_29, v5->len);
double t_30 = ((double *)v5->p)[t_29];
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(2, v11, &t_31), 0)) tn_panic(217, 83382763824, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v6->len, 0)) tn_panic(1, 83382763824, t_32, v6->len);
double t_33 = ((double *)v6->p)[t_32];
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(2, v10, &t_34), 0)) tn_panic(217, 83382763824, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 1, &t_35), 0)) tn_panic(217, 83382763824, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v5->len, 0)) tn_panic(1, 83382763824, t_36, v5->len);
double t_37 = ((double *)v5->p)[t_36];
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(2, v11, &t_38), 0)) tn_panic(217, 83382763824, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 83382763824, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 83382763824, t_40, v6->len);
double t_41 = ((double *)v6->p)[t_40];
int32_t t_42 = v7.f4;
int32_t t_43 = v7.f5;
int32_t t_44 = v7.f6;
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_virtual_prefetch_Region), ks);
((S_virtual_prefetch_Region *)v4->p)[v4->len++] = ((S_virtual_prefetch_Region){ .f0 = t_30, .f1 = t_33, .f2 = t_37, .f3 = t_41, .f4 = t_42, .f5 = t_43, .f6 = t_44 });
}

}

}

}

}


return 1;
}
static S_json_Reader * f_reader_json(tn_str * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_arr * t_5 = tn_arr_new(1, 8, 27581743132);
((double *)t_5->p)[0] = (0.0);
tn_arr * t_6 = tn_arr_new(1, 8, 27581743132);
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
for (;;) { 
int32_t t_3 = v0->f2;
if (!(v1 < t_3)) break;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743139, t_4, v2->len);
int32_t t_5 = (uint8_t)v2->d[t_4];
v3 = t_5;
uint8_t t_6 = (v3 != 32);
if (t_6) {
t_6 = (v3 != 10);
}
uint8_t t_7 = t_6;
if (t_7) {
t_7 = (v3 != 13);
}
uint8_t t_8 = t_7;
if (t_8) {
t_8 = (v3 != 9);
}
if (t_8) {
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
for (;;) { tn_release(m_35); tn_side_round(&sv0);
int32_t t_36 = v0->f2;
if (!(v4 < t_36)) break;
int64_t t_37 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743255, t_37, v1->len);
int32_t t_38 = (uint8_t)v1->d[t_37];
v9 = t_38;
if ((v9 == 34)) {
if ((v8 < v4)) {
tn_str * t_39 = tn_slice(v1, v8, (int64_t)v4, 27581743257);
tn_str * t_40 = tn_keep_new(t_39, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_40;
}
v0->f1 = (v4 + 1);
static const struct { int32_t len; char d[1]; } s_41 = { 0, { 0 } };
tn_str * t_42 = tn_join(v7, ((tn_str *)&s_41));
tn_str * t_43 = tn_keep_str(t_42, &sv0);
tn_side_exit(&sv0);
return t_43;
}
if ((v9 < 32)) {
v0->f1 = v4;
static const struct { int32_t len; char d[30]; } s_44 = { 29, { 99,111,110,116,114,111,108,32,99,104,97,114,97,99,116,101,114,32,105,110,32,97,32,115,116,114,105,110,103,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, ((tn_str *)&s_44));
static const struct { int32_t len; char d[1]; } s_45 = { 0, { 0 } };
tn_str * t_46 = tn_keep_str(((tn_str *)&s_45), &sv0);
tn_side_exit(&sv0);
return t_46;
}
if ((v9 == 92)) {
if ((v8 < v4)) {
tn_str * t_47 = tn_slice(v1, v8, (int64_t)v4, 27581743267);
tn_str * t_48 = tn_keep_new(t_47, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_48;
}
int32_t t_49 = v0->f2;
if (((v4 + 1) >= t_49)) {
break;
}
int64_t t_50 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743269, t_50, v1->len);
int32_t t_51 = (uint8_t)v1->d[t_50];
v10 = t_51;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_52), 0)) tn_panic(217, 27581743270, 0, 0);
v4 = t_52;
if ((v10 == 110)) {
static const struct { int32_t len; char d[2]; } s_53 = { 1, { 10,0 } };
tn_str * t_54 = tn_keep_str(((tn_str *)&s_53), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_54;
} else {
if ((v10 == 116)) {
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 9,0 } };
tn_str * t_56 = tn_keep_str(((tn_str *)&s_55), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_56;
} else {
if ((v10 == 114)) {
static const struct { int32_t len; char d[2]; } s_57 = { 1, { 13,0 } };
tn_str * t_58 = tn_keep_str(((tn_str *)&s_57), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_58;
} else {
uint8_t t_59 = (v10 == 34);
if (!t_59) {
t_59 = (v10 == 92);
}
uint8_t t_60 = t_59;
if (!t_60) {
t_60 = (v10 == 47);
}
if (t_60) {
tn_str * t_61 = tn_chr(v10, 27581743278);
tn_str * t_62 = tn_keep_new(t_61, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_62;
} else {
if ((v10 == 98)) {
tn_str * t_63 = tn_chr(8, 27581743280);
tn_str * t_64 = tn_keep_new(t_63, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_64;
} else {
if ((v10 == 102)) {
tn_str * t_65 = tn_chr(12, 27581743282);
tn_str * t_66 = tn_keep_new(t_65, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_66;
} else {
if ((v10 == 117)) {
int32_t t_67 = v0->f2;
int32_t t_68 = f_hex4(v1, v4, t_67);
v11 = t_68;
if ((v11 >= 0)) {
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_69), 0)) tn_panic(217, 27581743286, 0, 0);
v4 = t_69;
uint8_t t_70 = (v11 >= 55296);
if (t_70) {
t_70 = (v11 < 56320);
}
uint8_t t_71 = t_70;
if (t_71) {
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_72), 0)) tn_panic(217, 27581743287, 0, 0);
int32_t t_73 = v0->f2;
t_71 = (t_72 <= t_73);
}
uint8_t t_74 = t_71;
if (t_74) {
int64_t t_75 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743287, t_75, v1->len);
int32_t t_76 = (uint8_t)v1->d[t_75];
t_74 = (t_76 == 92);
}
uint8_t t_77 = t_74;
if (t_77) {
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_78), 0)) tn_panic(217, 27581743287, 0, 0);
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743287, t_79, v1->len);
int32_t t_80 = (uint8_t)v1->d[t_79];
t_77 = (t_80 == 117);
}
if (t_77) {
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_81), 0)) tn_panic(217, 27581743288, 0, 0);
int32_t t_82 = v0->f2;
int32_t t_83 = f_hex4(v1, t_81, t_82);
v12 = t_83;
uint8_t t_84 = (v12 >= 56320);
if (t_84) {
t_84 = (v12 < 57344);
}
if (t_84) {
v11 = ((65536 + ((int32_t)((uint32_t)(v11 - 55296) << (10 & 31)))) + (v12 - 56320));
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_85), 0)) tn_panic(217, 27581743291, 0, 0);
v4 = t_85;
}
}
tn_str * t_86 = f_utf8_json(v11);
tn_str * t_87 = tn_keep_new(t_86, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_87;
} else {
v0->f1 = v4;
static const struct { int32_t len; char d[14]; } s_88 = { 13, { 98,97,100,32,92,117,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, ((tn_str *)&s_88));
static const struct { int32_t len; char d[1]; } s_89 = { 0, { 0 } };
tn_str * t_90 = tn_keep_str(((tn_str *)&s_89), &sv0);
tn_side_exit(&sv0);
return t_90;
}
} else {
v0->f1 = (v4 - 2);
static const struct { int32_t len; char d[14]; } s_91 = { 13, { 98,97,100,32,101,115,99,97,112,101,32,96,92,0 } };
tn_str * t_92 = tn_chr(v10, 27581743302);
static const struct { int32_t len; char d[2]; } s_93 = { 1, { 96,0 } };
tn_str * t_94 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_91), t_92, ((tn_str *)&s_93) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, t_94);
static const struct { int32_t len; char d[1]; } s_95 = { 0, { 0 } };
tn_str * t_96 = tn_keep_str(((tn_str *)&s_95), &sv0);
tn_side_exit(&sv0);
return t_96;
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
tn_release(m_35); tn_side_round(&sv0);
tn_side_exit(&sv0);
int32_t t_97 = v0->f2;
v0->f1 = t_97;
static const struct { int32_t len; char d[33]; } s_98 = { 32, { 115,116,114,105,110,103,32,119,105,116,104,111,117,116,32,105,116,115,32,99,108,111,115,105,110,103,32,113,117,111,116,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_98));
static const struct { int32_t len; char d[1]; } s_99 = { 0, { 0 } };
return ((tn_str *)&s_99);
}
static tn_str * f_utf8_json(int32_t v0) {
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
static S_json_tree_Tree * f_nothing_json_tree(void) {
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
static S_json_tree_Tree * f_flag_json_tree(uint8_t v0) {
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
static S_json_tree_Tree * f_text_json_tree(tn_str * v0) {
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
static S_json_tree_Tree * f_literal_json_tree(tn_str * v0) {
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
static S_json_tree_Tree * f_list_json_tree(tn_arr * v0) {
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
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_42));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_42));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_42 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_42 *)t_6)->f0 = t_5;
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
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
int32_t t_2 = t_1->f0;
uint8_t t_3 = (t_2 == 3);
tn_release(mark); return t_3;
}
static tn_enum * f_list_fs(tn_str * v0) {
int64_t v1;
tn_arr * v2;
int64_t t_1 = f_list_core(v0);
v1 = t_1;
if ((v1 < INT64_C(0))) {
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 108,105,115,116,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_26));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_26));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_26 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_26 *)t_4)->f0 = t_3;
#endif
return t_4;
}
if ((v1 == INT64_C(0))) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 11509170198);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 11509170198);
#endif
v2 = t_5;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_caa9cd69_18));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_9cbc26ad_18));
#endif
t_6->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_18 *)t_6)->f0 = v2;
#else
((V_9cbc26ad_18 *)t_6)->f0 = v2;
#endif
return t_6;
}
tn_str * t_7 = f_text_core_n();
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 47,0 } };
tn_arr * t_9 = tn_split(t_7, ((tn_str *)&s_8), 11509170201);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_caa9cd69_18));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_9cbc26ad_18));
#endif
t_10->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_18 *)t_10)->f0 = t_9;
#else
((V_9cbc26ad_18 *)t_10)->f0 = t_9;
#endif
return t_10;
}
static tn_str * f_join_fs(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 47,0 } };
uint8_t t_4 = tn_starts(v1, ((tn_str *)&s_3));
t_2 = t_4;
}
if (t_2) {
return v1;
}
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_5)))) {
return v0;
}
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 47,0 } };
uint8_t t_7 = tn_ends(v0, ((tn_str *)&s_6));
if (t_7) {
tn_str * t_8 = tn_concat(v0, v1);
return t_8;
}
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 47,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_9), v1 }, 3);
return t_10;
}
static tn_enum * f_info_fs(tn_str * v0) {
tn_arr * v1;
tn_arr * t_1 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 11509170327);
v1 = t_1;
int32_t t_2 = f_stat(v0, v1);
if ((t_2 != 0)) {
static const struct { int32_t len; char d[20]; } s_3 = { 19, { 114,101,97,100,32,116,104,101,32,100,101,116,97,105,108,115,32,111,102,0 } };
tn_str * t_4 = f_why_core(((tn_str *)&s_3), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_211));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_211));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_211 *)t_5)->f0 = t_4;
#else
((V_ea9277c9_211 *)t_5)->f0 = t_4;
#endif
return t_5;
}
S_fs_Info t_6 = f_info_core(v1);
tn_enum * t_7 = tn_alloc(sizeof(V_1a52e676));
t_7->tag = 0;
((V_1a52e676 *)t_7)->f0 = t_6;
return t_7;
}
static inline uint8_t f_exists(tn_str * v0) {
char *mark = tn_mark();
int32_t t_1 = f_kind_core(v0);
uint8_t t_2 = (t_1 > 0);
tn_release(mark); return t_2;
}
static inline uint8_t f_is_dir(tn_str * v0) {
char *mark = tn_mark();
int32_t t_1 = f_kind_core(v0);
uint8_t t_2 = (t_1 == 2);
tn_release(mark); return t_2;
}
static inline uint8_t f_is_link_fs(tn_str * v0) {
char *mark = tn_mark();
int32_t t_1 = f_link_at(v0);
uint8_t t_2 = (t_1 == 1);
tn_release(mark); return t_2;
}
static tn_enum * f_make_dir(tn_str * v0) {
int32_t t_1 = f_mkdir(v0);
if ((t_1 != 0)) {
static const struct { int32_t len; char d[16]; } s_2 = { 15, { 109,97,107,101,32,116,104,101,32,102,111,108,100,101,114,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__6(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t_1 = f_is_link_core(v0);
v1 = t_1;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
uint8_t t_5 = (v1 == 0);
if (t_5) {
uint8_t t_6 = f_is_dir(v0);
t_5 = t_6;
}
if (t_5) {
int32_t t_7 = f_remove_tree(v0);
v2 = t_7;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_9 = f_text_core_n();
tn_str * t_10 = f_why_core(((tn_str *)&s_8), t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_13 *)t_11)->f0 = t_10;
#endif
return t_11;
}
tn_arr * t_12;
tn_enum * t_13 = f_list_fs(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_18 *)t_14)->f0;
#else
v4 = ((V_9cbc26ad_18 *)t_14)->f0;
#endif
t_12 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = v3;
#else
((V_ea9277c9_13 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_16 = t_12;
int32_t t_17 = t_16->len;
char *m_18 = tn_mark();
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { tn_release(m_18);
v5 = ((tn_str * *)t_16->p)[it_16];
tn_str * t_19 = f_join_fs(v0, v5);
tn_enum * t_20 = f_remove(t_19);
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v6;
#else
((V_ea9277c9_13 *)t_22)->f0 = v6;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_18);

int32_t t_23 = f_rmdir(v0);
if ((t_23 != 0)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_25 = f_why_core(((tn_str *)&s_24), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_13 *)t_26)->f0 = t_25;
#endif
return t_26;
}
return ((tn_enum *)&tags[0]);
}
int32_t t_27 = f_unlink(v0);
if ((t_27 != 0)) {
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_29 = f_why_core(((tn_str *)&s_28), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_13 *)t_30)->f0 = t_29;
#endif
return t_30;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__5(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t_1 = f_is_link_core(v0);
v1 = t_1;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
uint8_t t_5 = (v1 == 0);
if (t_5) {
uint8_t t_6 = f_is_dir(v0);
t_5 = t_6;
}
if (t_5) {
int32_t t_7 = f_remove_tree(v0);
v2 = t_7;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_9 = f_text_core_n();
tn_str * t_10 = f_why_core(((tn_str *)&s_8), t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_13 *)t_11)->f0 = t_10;
#endif
return t_11;
}
tn_arr * t_12;
tn_enum * t_13 = f_list_fs(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_18 *)t_14)->f0;
#else
v4 = ((V_9cbc26ad_18 *)t_14)->f0;
#endif
t_12 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = v3;
#else
((V_ea9277c9_13 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_16 = t_12;
int32_t t_17 = t_16->len;
char *m_18 = tn_mark();
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { tn_release(m_18);
v5 = ((tn_str * *)t_16->p)[it_16];
tn_str * t_19 = f_join_fs(v0, v5);
tn_enum * t_20 = f_remove__6(t_19);
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v6;
#else
((V_ea9277c9_13 *)t_22)->f0 = v6;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_18);

int32_t t_23 = f_rmdir(v0);
if ((t_23 != 0)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_25 = f_why_core(((tn_str *)&s_24), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_13 *)t_26)->f0 = t_25;
#endif
return t_26;
}
return ((tn_enum *)&tags[0]);
}
int32_t t_27 = f_unlink(v0);
if ((t_27 != 0)) {
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_29 = f_why_core(((tn_str *)&s_28), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_13 *)t_30)->f0 = t_29;
#endif
return t_30;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__4(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t_1 = f_is_link_core(v0);
v1 = t_1;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
uint8_t t_5 = (v1 == 0);
if (t_5) {
uint8_t t_6 = f_is_dir(v0);
t_5 = t_6;
}
if (t_5) {
int32_t t_7 = f_remove_tree(v0);
v2 = t_7;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_9 = f_text_core_n();
tn_str * t_10 = f_why_core(((tn_str *)&s_8), t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_13 *)t_11)->f0 = t_10;
#endif
return t_11;
}
tn_arr * t_12;
tn_enum * t_13 = f_list_fs(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_18 *)t_14)->f0;
#else
v4 = ((V_9cbc26ad_18 *)t_14)->f0;
#endif
t_12 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = v3;
#else
((V_ea9277c9_13 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_16 = t_12;
int32_t t_17 = t_16->len;
char *m_18 = tn_mark();
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { tn_release(m_18);
v5 = ((tn_str * *)t_16->p)[it_16];
tn_str * t_19 = f_join_fs(v0, v5);
tn_enum * t_20 = f_remove__5(t_19);
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v6;
#else
((V_ea9277c9_13 *)t_22)->f0 = v6;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_18);

int32_t t_23 = f_rmdir(v0);
if ((t_23 != 0)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_25 = f_why_core(((tn_str *)&s_24), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_13 *)t_26)->f0 = t_25;
#endif
return t_26;
}
return ((tn_enum *)&tags[0]);
}
int32_t t_27 = f_unlink(v0);
if ((t_27 != 0)) {
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_29 = f_why_core(((tn_str *)&s_28), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_13 *)t_30)->f0 = t_29;
#endif
return t_30;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__3(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t_1 = f_is_link_core(v0);
v1 = t_1;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
uint8_t t_5 = (v1 == 0);
if (t_5) {
uint8_t t_6 = f_is_dir(v0);
t_5 = t_6;
}
if (t_5) {
int32_t t_7 = f_remove_tree(v0);
v2 = t_7;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_9 = f_text_core_n();
tn_str * t_10 = f_why_core(((tn_str *)&s_8), t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_13 *)t_11)->f0 = t_10;
#endif
return t_11;
}
tn_arr * t_12;
tn_enum * t_13 = f_list_fs(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_18 *)t_14)->f0;
#else
v4 = ((V_9cbc26ad_18 *)t_14)->f0;
#endif
t_12 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = v3;
#else
((V_ea9277c9_13 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_16 = t_12;
int32_t t_17 = t_16->len;
char *m_18 = tn_mark();
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { tn_release(m_18);
v5 = ((tn_str * *)t_16->p)[it_16];
tn_str * t_19 = f_join_fs(v0, v5);
tn_enum * t_20 = f_remove__4(t_19);
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v6;
#else
((V_ea9277c9_13 *)t_22)->f0 = v6;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_18);

int32_t t_23 = f_rmdir(v0);
if ((t_23 != 0)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_25 = f_why_core(((tn_str *)&s_24), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_13 *)t_26)->f0 = t_25;
#endif
return t_26;
}
return ((tn_enum *)&tags[0]);
}
int32_t t_27 = f_unlink(v0);
if ((t_27 != 0)) {
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_29 = f_why_core(((tn_str *)&s_28), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_13 *)t_30)->f0 = t_29;
#endif
return t_30;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__2(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t_1 = f_is_link_core(v0);
v1 = t_1;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
uint8_t t_5 = (v1 == 0);
if (t_5) {
uint8_t t_6 = f_is_dir(v0);
t_5 = t_6;
}
if (t_5) {
int32_t t_7 = f_remove_tree(v0);
v2 = t_7;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_9 = f_text_core_n();
tn_str * t_10 = f_why_core(((tn_str *)&s_8), t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_13 *)t_11)->f0 = t_10;
#endif
return t_11;
}
tn_arr * t_12;
tn_enum * t_13 = f_list_fs(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_18 *)t_14)->f0;
#else
v4 = ((V_9cbc26ad_18 *)t_14)->f0;
#endif
t_12 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = v3;
#else
((V_ea9277c9_13 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_16 = t_12;
int32_t t_17 = t_16->len;
char *m_18 = tn_mark();
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { tn_release(m_18);
v5 = ((tn_str * *)t_16->p)[it_16];
tn_str * t_19 = f_join_fs(v0, v5);
tn_enum * t_20 = f_remove__3(t_19);
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v6;
#else
((V_ea9277c9_13 *)t_22)->f0 = v6;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_18);

int32_t t_23 = f_rmdir(v0);
if ((t_23 != 0)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_25 = f_why_core(((tn_str *)&s_24), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_13 *)t_26)->f0 = t_25;
#endif
return t_26;
}
return ((tn_enum *)&tags[0]);
}
int32_t t_27 = f_unlink(v0);
if ((t_27 != 0)) {
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_29 = f_why_core(((tn_str *)&s_28), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_13 *)t_30)->f0 = t_29;
#endif
return t_30;
}
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f_remove__1(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t_1 = f_is_link_core(v0);
v1 = t_1;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
uint8_t t_5 = (v1 == 0);
if (t_5) {
uint8_t t_6 = f_is_dir(v0);
t_5 = t_6;
}
if (t_5) {
int32_t t_7 = f_remove_tree(v0);
v2 = t_7;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_9 = f_text_core_n();
tn_str * t_10 = f_why_core(((tn_str *)&s_8), t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_13 *)t_11)->f0 = t_10;
#endif
return t_11;
}
tn_arr * t_12;
tn_enum * t_13 = f_list_fs(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_18 *)t_14)->f0;
#else
v4 = ((V_9cbc26ad_18 *)t_14)->f0;
#endif
t_12 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = v3;
#else
((V_ea9277c9_13 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_16 = t_12;
int32_t t_17 = t_16->len;
char *m_18 = tn_mark();
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { tn_release(m_18);
v5 = ((tn_str * *)t_16->p)[it_16];
tn_str * t_19 = f_join_fs(v0, v5);
tn_enum * t_20 = f_remove__2(t_19);
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v6;
#else
((V_ea9277c9_13 *)t_22)->f0 = v6;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_18);

int32_t t_23 = f_rmdir(v0);
if ((t_23 != 0)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_25 = f_why_core(((tn_str *)&s_24), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_13 *)t_26)->f0 = t_25;
#endif
return t_26;
}
return ((tn_enum *)&tags[0]);
}
int32_t t_27 = f_unlink(v0);
if ((t_27 != 0)) {
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_29 = f_why_core(((tn_str *)&s_28), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_13 *)t_30)->f0 = t_29;
#endif
return t_30;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_remove(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
int32_t t_1 = f_is_link_core(v0);
v1 = t_1;
if ((v1 < 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_3 = f_why_core(((tn_str *)&s_2), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
uint8_t t_5 = (v1 == 0);
if (t_5) {
uint8_t t_6 = f_is_dir(v0);
t_5 = t_6;
}
if (t_5) {
int32_t t_7 = f_remove_tree(v0);
v2 = t_7;
if ((v2 == 0)) {
return ((tn_enum *)&tags[0]);
}
if ((v2 < 0)) {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_9 = f_text_core_n();
tn_str * t_10 = f_why_core(((tn_str *)&s_8), t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_13 *)t_11)->f0 = t_10;
#endif
return t_11;
}
tn_arr * t_12;
tn_enum * t_13 = f_list_fs(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_18 *)t_14)->f0;
#else
v4 = ((V_9cbc26ad_18 *)t_14)->f0;
#endif
t_12 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_26 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = v3;
#else
((V_ea9277c9_13 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_16 = t_12;
int32_t t_17 = t_16->len;
char *m_18 = tn_mark();
for (int64_t it_16 = 0; it_16 < t_17; it_16++) { tn_release(m_18);
v5 = ((tn_str * *)t_16->p)[it_16];
tn_str * t_19 = f_join_fs(v0, v5);
tn_enum * t_20 = f_remove__1(t_19);
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v6;
#else
((V_ea9277c9_13 *)t_22)->f0 = v6;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_18);

int32_t t_23 = f_rmdir(v0);
if ((t_23 != 0)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_25 = f_why_core(((tn_str *)&s_24), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_13 *)t_26)->f0 = t_25;
#endif
return t_26;
}
return ((tn_enum *)&tags[0]);
}
int32_t t_27 = f_unlink(v0);
if ((t_27 != 0)) {
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,101,109,111,118,101,0 } };
tn_str * t_29 = f_why_core(((tn_str *)&s_28), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_13 *)t_30)->f0 = t_29;
#endif
return t_30;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_read_fs(tn_str * v0, int64_t v1, int64_t v2) {
tn_str * v3;
tn_str * t_1 = f_read_core(v1, v2, v0);
v3 = t_1;
int32_t t_2 = f_read_failed();
if ((t_2 != 0)) {
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 114,101,97,100,0 } };
tn_str * t_4 = f_why_core(((tn_str *)&s_3), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_18));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_18));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_18 *)t_5)->f0 = t_4;
#else
((V_ea9277c9_18 *)t_5)->f0 = t_4;
#endif
return t_5;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_17));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_17));
#endif
t_6->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_17 *)t_6)->f0 = v3;
#else
((V_ea9277c9_17 *)t_6)->f0 = v3;
#endif
return t_6;
}
static tn_enum * f_write_fs(tn_str * v0, tn_str * v1) {
int32_t t_1 = v1->len;
int32_t t_2 = f_write_core(v0, v1, ((int64_t)t_1), 0);
if ((t_2 != 0)) {
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 119,114,105,116,101,0 } };
tn_str * t_4 = f_why_core(((tn_str *)&s_3), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_5)->f0 = t_4;
#else
((V_ea9277c9_13 *)t_5)->f0 = t_4;
#endif
return t_5;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_rename_fs(tn_str * v0, tn_str * v1) {
int32_t t_1 = f_rename_core(v0, v1);
if ((t_1 != 0)) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 114,101,110,97,109,101,0 } };
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 32,116,111,32,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_3), v1 }, 3);
tn_str * t_5 = f_why_core(((tn_str *)&s_2), t_4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_13 *)t_6)->f0 = t_5;
#endif
return t_6;
}
return ((tn_enum *)&tags[0]);
}
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_arr_new(0, 4, 11744051316);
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
tn_arr * v3;
int64_t v4;
int32_t v5;
char *mark = tn_mark();
int32_t t_1 = v1->f0;
int32_t t_2 = v1->f1;
int32_t t_3 = v1->f2;
int32_t t_4 = v1->f3;
int32_t t_5 = v1->f4;
int32_t t_6 = v1->f5;
int32_t t_7 = v1->f6;
int32_t t_8 = v1->f7;
int32_t t_9 = v1->f8;
tn_arr * t_10 = v1->f9;
int32_t t_11 = t_10->len;
tn_arr * t_12 = tn_arr_new(10, 8, 11744051320);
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
v3 = t_12;
v4 = INT64_C(0);
tn_arr * t_13 = v1->f9;
tn_arr * t_14 = t_13;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) { 
v5 = ((int32_t *)t_14->p)[it_14];
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)v5);
v4 = (v4 + ((int64_t)v5));
}


int32_t t_15 = v2->len;
int64_t t_16 = ((int64_t)((int64_t)t_15));
if (__builtin_expect(!(v4 <= t_16), 0)) tn_assert_cmp(11744051326, tn_str_int(v4), tn_str_int(t_16));
void * t_17 = v0->f0;
int32_t t_18 = v2->len;
tn_str * t_19 = v1->f10;
int64_t t_20 = f_make_of(t_17, 64, INT64_C(0), v3, v2, ((int64_t)t_18), t_19);
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 11744051327, t_20, 4);
int32_t t_21 = ((int32_t)t_20);
tn_release(mark); return t_21;
}
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 66, ((int64_t)v1), INT64_C(0));
}
static void f_update_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, tn_arr * v6, int32_t v7) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(6, 8, 11744051336);
((int64_t *)t_2->p)[0] = INT64_C(0);
((int64_t *)t_2->p)[1] = ((int64_t)v2);
((int64_t *)t_2->p)[2] = ((int64_t)v3);
((int64_t *)t_2->p)[3] = ((int64_t)v4);
((int64_t *)t_2->p)[4] = ((int64_t)v5);
((int64_t *)t_2->p)[5] = ((int64_t)v7);
int32_t t_3 = v6->len;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
int64_t t_5 = f_make_of(t_1, 65, ((int64_t)v1), t_2, v6, ((int64_t)t_3), ((tn_str *)&s_4));
tn_release(mark);
}
static inline uint8_t f_update_region(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_Region v2, tn_arr * v3) {
tn_arr * v4;
char *mark = tn_mark();
int32_t t_1 = v2.f2;
int32_t t_2 = v2.f3;
int32_t t_3 = v2.f5;
int32_t t_4 = v2.f6;
int32_t t_5 = v2.f8;
int32_t t_6 = v2.f0;
int32_t t_7 = v2.f1;
int32_t t_8 = v2.f4;
int32_t t_9 = v2.f7;
int32_t t_10 = v2.f9;
uint8_t t_11 = v2.f10;
int64_t t_12 = f_yes_gpu(t_11);
tn_arr * t_13 = tn_arr_new(12, 8, 11744051354);
((int64_t *)t_13->p)[0] = INT64_C(1);
((int64_t *)t_13->p)[1] = ((int64_t)t_1);
((int64_t *)t_13->p)[2] = ((int64_t)t_2);
((int64_t *)t_13->p)[3] = ((int64_t)t_3);
((int64_t *)t_13->p)[4] = ((int64_t)t_4);
((int64_t *)t_13->p)[5] = ((int64_t)t_5);
((int64_t *)t_13->p)[6] = ((int64_t)t_6);
((int64_t *)t_13->p)[7] = ((int64_t)t_7);
((int64_t *)t_13->p)[8] = ((int64_t)t_8);
((int64_t *)t_13->p)[9] = ((int64_t)t_9);
((int64_t *)t_13->p)[10] = ((int64_t)t_10);
((int64_t *)t_13->p)[11] = t_12;
v4 = t_13;
void * t_14 = v0->f0;
int32_t t_15 = v3->len;
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
int64_t t_17 = f_make_of(t_14, 65, ((int64_t)v1), v4, v3, ((int64_t)t_15), ((tn_str *)&s_16));
uint8_t t_18 = (t_17 != INT64_C(0));
tn_release(mark); return t_18;
}
static E_5baa3b28 f_texture_info(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 11744051367);
v2 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_answer_gpu(t_2, 67, ((int64_t)v1), INT64_C(0), v2, INT64_C(40));
if ((t_3 == INT64_C(0))) {
E_5baa3b28 t_4 = ((E_5baa3b28){ .tag = 1 });
tn_release(mark); return t_4;
}
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 11744051369, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 11744051369, t_6, 4);
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 11744051369, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 11744051369, t_8, 4);
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 11744051369, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 11744051369, t_10, 4);
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 11744051369, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 11744051369, t_12, 4);
int64_t t_13 = (int64_t)4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 11744051369, t_13, v2->len);
int64_t t_14 = ((int64_t *)v2->p)[t_13];
S_gpu_draw_TextureInfo t_15 = (S_gpu_draw_TextureInfo){ .f0 = ((int32_t)t_6), .f1 = ((int32_t)t_8), .f2 = ((int32_t)t_10), .f3 = ((int32_t)t_12), .f4 = (t_14 != INT64_C(0)) };
E_5baa3b28 t_16 = ((E_5baa3b28){ .tag = 0, .v0_0 = t_15 });
tn_release(mark); return t_16;
}
static inline uint8_t f_copy_to_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, uint8_t v7, int32_t v8) {
char *mark = tn_mark();
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v7);
tn_arr * t_3 = tn_arr_new(6, 8, 11744051374);
((int64_t *)t_3->p)[0] = ((int64_t)v3);
((int64_t *)t_3->p)[1] = ((int64_t)v4);
((int64_t *)t_3->p)[2] = v5;
((int64_t *)t_3->p)[3] = v6;
((int64_t *)t_3->p)[4] = t_2;
((int64_t *)t_3->p)[5] = ((int64_t)v8);
int64_t t_4 = f_row_gpu(t_1, 68, ((int64_t)v1), ((int64_t)v2), t_3);
uint8_t t_5 = (t_4 != INT64_C(0));
tn_release(mark); return t_5;
}
static inline uint8_t f_copy_color(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 69, ((int64_t)v1), ((int64_t)v2));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_copy_color_depth(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_3 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
int64_t t_4 = f_ask_gpu(t_1, 70, t_2, t_3);
return (t_4 != INT64_C(0));
}
static inline int32_t f_create_view(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(6, 8, 11744051392);
((int64_t *)t_2->p)[0] = ((int64_t)v2);
((int64_t *)t_2->p)[1] = ((int64_t)v3);
((int64_t *)t_2->p)[2] = ((int64_t)v4);
((int64_t *)t_2->p)[3] = ((int64_t)v5);
((int64_t *)t_2->p)[4] = ((int64_t)v6);
((int64_t *)t_2->p)[5] = ((int64_t)v7);
int64_t t_3 = f_row_gpu(t_1, 71, ((int64_t)v1), INT64_C(0), t_2);
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 11744051392, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
tn_release(mark); return t_4;
}
static void f_destroy_view(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 72, ((int64_t)v1), INT64_C(0));
}
static S_gpu_draw_SamplerDesc * f_sampler_desc(int32_t v0, int32_t v1, int32_t v2) {
S_gpu_draw_SamplerDesc * t_1 = tn_alloc(sizeof(S_gpu_draw_SamplerDesc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
t_1->f3 = v2;
t_1->f4 = v2;
t_1->f5 = v2;
t_1->f6 = (0.0f);
t_1->f7 = (1000.0f);
t_1->f8 = (0.0f);
t_1->f9 = (1.0f);
t_1->f10 = 0;
t_1->f11 = 2;
return t_1;
}
static inline int32_t f_create_sampler(S_gpu_Gpu * v0, S_gpu_draw_SamplerDesc * v1) {
tn_arr * v2;
char *mark = tn_mark();
int32_t t_1 = v1->f0;
int32_t t_2 = v1->f1;
int32_t t_3 = v1->f2;
int32_t t_4 = v1->f3;
int32_t t_5 = v1->f4;
int32_t t_6 = v1->f5;
float t_7 = v1->f6;
int64_t t_8 = f_bits_gpu(t_7);
float t_9 = v1->f7;
int64_t t_10 = f_bits_gpu(t_9);
float t_11 = v1->f8;
int64_t t_12 = f_bits_gpu(t_11);
float t_13 = v1->f9;
int64_t t_14 = f_bits_gpu(t_13);
uint8_t t_15 = v1->f10;
int64_t t_16 = f_yes_gpu(t_15);
int32_t t_17 = v1->f11;
tn_arr * t_18 = tn_arr_new(12, 8, 11744051441);
((int64_t *)t_18->p)[0] = ((int64_t)t_1);
((int64_t *)t_18->p)[1] = ((int64_t)t_2);
((int64_t *)t_18->p)[2] = ((int64_t)t_3);
((int64_t *)t_18->p)[3] = ((int64_t)t_4);
((int64_t *)t_18->p)[4] = ((int64_t)t_5);
((int64_t *)t_18->p)[5] = ((int64_t)t_6);
((int64_t *)t_18->p)[6] = t_8;
((int64_t *)t_18->p)[7] = t_10;
((int64_t *)t_18->p)[8] = t_12;
((int64_t *)t_18->p)[9] = t_14;
((int64_t *)t_18->p)[10] = t_16;
((int64_t *)t_18->p)[11] = ((int64_t)t_17);
v2 = t_18;
void * t_19 = v0->f0;
int64_t t_20 = f_row_gpu(t_19, 73, INT64_C(0), INT64_C(0), v2);
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 11744051442, t_20, 4);
int32_t t_21 = ((int32_t)t_20);
tn_release(mark); return t_21;
}
static void f_destroy_sampler(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 74, ((int64_t)v1), INT64_C(0));
}
static S_gpu_draw_ShaderDesc * f_shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5) {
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
tn_arr * t_9 = tn_arr_new(5, 8, 11744051471);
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
int64_t t_1 = f__shader_gpu_draw(v0, 75, v1);
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 11744051476, t_1, 4);
int32_t t_2 = ((int32_t)t_1);
tn_release(mark); return t_2;
}
static inline int64_t f_shader_later(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1) {
int64_t t_1 = f__shader_gpu_draw(v0, 76, v1);
return t_1;
}
static inline int32_t f_poll(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 80, v1, INT64_C(0));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 11744051486, t_2, 4);
return ((int32_t)t_2);
}
static void f_destroy_shader(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 77, ((int64_t)v1), INT64_C(0));
}
static void f_set_prelude(S_gpu_Gpu * v0, tn_str * v1) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(0, 8, 11744051495);
void * t_3 = f_nothing_gpu();
int64_t t_4 = f_make_gpu(t_1, 84, INT64_C(0), t_2, t_3, INT64_C(0), v1);
tn_release(mark);
}
static S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3) {
tn_arr * t_1 = tn_arr_new(1, 4, 11744051554);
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
static inline int64_t f__pipeline(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_PipelineDesc * v2) {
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
if (__builtin_expect(!t_3, 0)) tn_panic(8, 11744051558, 0, 0);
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
tn_arr * t_35 = tn_arr_new(18, 8, 11744051559);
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
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)v4);
}


tn_arr * t_38 = v2->f1;
tn_arr * t_39 = t_38;
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) { 
v5 = ((S_gpu_draw_Attribute *)t_39->p)[it_39];
int32_t t_40 = v5.f0;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_40);
int32_t t_41 = v5.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_41);
int32_t t_42 = v5.f2;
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
int64_t t_1 = f__pipeline(v0, 78, v1);
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 11744051570, t_1, 4);
int32_t t_2 = ((int32_t)t_1);
tn_release(mark); return t_2;
}
static inline int64_t f_pipeline_later(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1) {
int64_t t_1 = f__pipeline(v0, 79, v1);
return t_1;
}
static void f_destroy_pipeline(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 81, ((int64_t)v1), INT64_C(0));
}
static inline int32_t f_warm_gpu_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 82, ((int64_t)v1), ((int64_t)v2));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 11744051587, t_2, 4);
return ((int32_t)t_2);
}
static inline S_gpu_draw_BuildStats f_build_stats(S_gpu_Gpu * v0) {
tn_arr * v1;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_fill(7, &(int64_t){ INT64_C(0) }, 8, 11744051601);
v1 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_answer_gpu(t_2, 83, INT64_C(0), INT64_C(0), v1, INT64_C(56));
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 11744051603, t_4, v1->len);
int64_t t_5 = ((int64_t *)v1->p)[t_4];
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 11744051603, t_6, v1->len);
int64_t t_7 = ((int64_t *)v1->p)[t_6];
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 11744051603, t_8, v1->len);
int64_t t_9 = ((int64_t *)v1->p)[t_8];
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 11744051603, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 11744051603, t_12, v1->len);
int64_t t_13 = ((int64_t *)v1->p)[t_12];
int64_t t_14 = (int64_t)5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 11744051603, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
int64_t t_16 = (int64_t)6;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 11744051603, t_16, v1->len);
int64_t t_17 = ((int64_t *)v1->p)[t_16];
S_gpu_draw_BuildStats t_18 = (S_gpu_draw_BuildStats){ .f0 = t_5, .f1 = t_7, .f2 = t_9, .f3 = t_11, .f4 = (((double)t_13) * (1e-6)), .f5 = (((double)t_15) * (1e-6)), .f6 = t_17 };
S_gpu_draw_BuildStats t_19 = t_18;
tn_release(mark); return t_19;
}
static S_gpu_draw_PassDesc * f_pass_desc(int32_t v0, int32_t v1) {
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
void * t_1 = v0->f0;
int32_t t_2 = v1->f0;
int32_t t_3 = v1->f1;
uint8_t t_4 = v1->f2;
int64_t t_5 = f_yes_gpu(t_4);
uint8_t t_6 = v1->f3;
int64_t t_7 = f_yes_gpu(t_6);
uint8_t t_8 = v1->f9;
int64_t t_9 = f_yes_gpu(t_8);
float t_10 = v1->f4;
int64_t t_11 = f_bits_gpu(t_10);
float t_12 = v1->f5;
int64_t t_13 = f_bits_gpu(t_12);
float t_14 = v1->f6;
int64_t t_15 = f_bits_gpu(t_14);
float t_16 = v1->f7;
int64_t t_17 = f_bits_gpu(t_16);
float t_18 = v1->f8;
int64_t t_19 = f_bits_gpu(t_18);
tn_arr * t_20 = tn_arr_new(10, 8, 11744051626);
((int64_t *)t_20->p)[0] = ((int64_t)t_2);
((int64_t *)t_20->p)[1] = ((int64_t)t_3);
((int64_t *)t_20->p)[2] = t_5;
((int64_t *)t_20->p)[3] = t_7;
((int64_t *)t_20->p)[4] = t_9;
((int64_t *)t_20->p)[5] = t_11;
((int64_t *)t_20->p)[6] = t_13;
((int64_t *)t_20->p)[7] = t_15;
((int64_t *)t_20->p)[8] = t_17;
((int64_t *)t_20->p)[9] = t_19;
int64_t t_21 = f_row_gpu(t_1, 85, INT64_C(0), INT64_C(0), t_20);
tn_release(mark);
}
static S_gpu_draw_Attachment * f_attachment(int32_t v0, int32_t v1, int32_t v2) {
S_gpu_draw_Attachment * t_1 = tn_alloc(sizeof(S_gpu_draw_Attachment));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = 1;
t_1->f4 = (0.0f);
t_1->f5 = (0.0f);
t_1->f6 = (0.0f);
t_1->f7 = (0.0f);
t_1->f8 = 0;
t_1->f9 = 0;
t_1->f10 = 0;
return t_1;
}
static void f__attach_gpu_draw(tn_arr * v0, S_gpu_draw_Attachment * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = ((int64_t)t_1);
int32_t t_2 = v1->f1;
int32_t t_3 = v1->f2;
int64_t t_4 = f_pair_gpu(((int64_t)t_2), ((int64_t)t_3));
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_4;
uint8_t t_5 = v1->f3;
int64_t t_6 = f_yes_gpu(t_5);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_6;
float t_7 = v1->f4;
int64_t t_8 = f_bits_gpu(t_7);
float t_9 = v1->f5;
int64_t t_10 = f_bits_gpu(t_9);
int64_t t_11 = f_pair_gpu(t_8, t_10);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_11;
float t_12 = v1->f6;
int64_t t_13 = f_bits_gpu(t_12);
float t_14 = v1->f7;
int64_t t_15 = f_bits_gpu(t_14);
int64_t t_16 = f_pair_gpu(t_13, t_15);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_16;
int32_t t_17 = v1->f8;
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = ((int64_t)t_17);
int32_t t_18 = v1->f9;
int32_t t_19 = v1->f10;
int64_t t_20 = f_pair_gpu(((int64_t)t_18), ((int64_t)t_19));
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_20;
}
static inline uint8_t f_begin_targets(S_gpu_Gpu * v0, tn_arr * v1, S_gpu_draw_Attachment * v2, float v3, uint8_t v4) {
tn_arr * v5;
S_gpu_draw_Attachment * v6;
char *mark = tn_mark();
int32_t t_1 = v1->len;
if (__builtin_expect(!(t_1 <= 4), 0)) tn_assert_cmp(11744051660, tn_str_int(t_1), tn_str_int(4));
int32_t t_2 = v1->len;
int64_t t_3 = f_bits_gpu(v3);
int64_t t_4 = f_yes_gpu(v4);
tn_arr * t_5 = tn_arr_new(3, 8, 11744051661);
((int64_t *)t_5->p)[0] = ((int64_t)t_2);
((int64_t *)t_5->p)[1] = t_3;
((int64_t *)t_5->p)[2] = t_4;
v5 = t_5;
f__attach_gpu_draw(v5, v2);
tn_arr * t_6 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
for (int64_t it_6 = 0; it_6 < t_6->len; it_6++) { tn_release(m_7);
v6 = ((S_gpu_draw_Attachment * *)t_6->p)[it_6];
tn_ks = &sv0; tn_ksd = 0;
f__attach_gpu_draw(v5, v6);
}
tn_release(m_7);
tn_side_exit(&sv0);
void * t_8 = v0->f0;
int64_t t_9 = f_row_gpu(t_8, 86, INT64_C(0), INT64_C(0), v5);
uint8_t t_10 = (t_9 != INT64_C(0));
tn_release(mark); return t_10;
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
static void f_scissor(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_3 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
uint8_t t_4 = f_set_gpu_list(t_1, 9, INT64_C(0), t_2, t_3);
if ((!t_4)) {
void * t_5 = v0->f0;
int64_t t_6 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_7 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
int64_t t_8 = f_ask_gpu(t_5, 89, t_6, t_7);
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
static inline uint8_t f_set_pipeline_checked(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 90, ((int64_t)v1), INT64_C(1));
return (t_2 != INT64_C(0));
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
uint8_t t_2 = f_texture(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 93, ((int64_t)v1), ((int64_t)v2));
}
}
static inline uint8_t f_set_view(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 94, ((int64_t)v1), t_2);
return (t_3 != INT64_C(0));
}
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_floats(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int32_t t_4 = v2->len;
int64_t t_5 = f_float_uniforms(t_3, 95, v1, v2, (INT64_C(4) * ((int64_t)((int64_t)t_4))));
}
}
static void f_set_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_words_gpu_list(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int32_t t_4 = v2->len;
int64_t t_5 = f_word_uniforms(t_3, 95, v1, v2, (INT64_C(4) * ((int64_t)((int64_t)t_4))));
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
static void f_draw_canonical(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
char *mark = tn_mark();
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(v1, v4);
int64_t t_3 = f_pair_gpu(v2, v3);
tn_arr * t_4 = tn_arr_new(1, 8, 11744051728);
((int64_t *)t_4->p)[0] = t_3;
void * t_5 = f_nothing_gpu();
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
int64_t t_7 = f_make_gpu(t_1, 97, t_2, t_4, t_5, INT64_C(0), ((tn_str *)&s_6));
tn_release(mark);
}
static inline uint8_t f_draw_checked(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, uint8_t v5) {
char *mark = tn_mark();
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(v1, v4);
int64_t t_3 = f_pair_gpu(v2, v3);
int64_t t_4 = f_yes_gpu(v5);
tn_arr * t_5 = tn_arr_new(1, 8, 11744051733);
((int64_t *)t_5->p)[0] = t_4;
int64_t t_6 = f_row_gpu(t_1, 98, t_2, t_3, t_5);
uint8_t t_7 = (t_6 != INT64_C(0));
tn_release(mark); return t_7;
}
static inline uint8_t f_draw_indirect(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, int32_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), ((int64_t)v3));
int64_t t_3 = f_pair_gpu(v2, ((int64_t)v4));
int64_t t_4 = f_ask_gpu(t_1, 99, t_2, t_3);
return (t_4 != INT64_C(0));
}
static inline uint8_t f_draw_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 100, ((int64_t)v1), v2);
return (t_2 != INT64_C(0));
}
static inline uint8_t f_draw_mesh(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int32_t v5, int32_t v6, int32_t v7) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(5, 8, 11744051748);
((int64_t *)t_2->p)[0] = v2;
((int64_t *)t_2->p)[1] = v3;
((int64_t *)t_2->p)[2] = ((int64_t)v5);
((int64_t *)t_2->p)[3] = ((int64_t)v6);
((int64_t *)t_2->p)[4] = ((int64_t)v7);
int32_t t_3 = v4->len;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
int64_t t_5 = f_make_of(t_1, 101, v1, t_2, v4, ((int64_t)t_3), ((tn_str *)&s_4));
uint8_t t_6 = (t_5 != INT64_C(0));
tn_release(mark); return t_6;
}
static inline int64_t f_mesh_draws(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 102, INT64_C(0), INT64_C(0));
return t_2;
}
static inline int64_t f_meshlet_draws(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 102, INT64_C(1), INT64_C(0));
return t_2;
}
static void f_push_group(S_gpu_Gpu * v0, tn_str * v1) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(0, 8, 11744051761);
void * t_3 = f_nothing_gpu();
int64_t t_4 = f_make_gpu(t_1, 103, INT64_C(0), t_2, t_3, INT64_C(0), v1);
tn_release(mark);
}
static void f_pop_group(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 104, INT64_C(0), INT64_C(0));
}
static inline int64_t f__words_gpu_rays(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f__icb(void * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_two(v0, v1, v2->p, v3->p, v4->p, v5); }
static tn_arr * f__geometries(tn_arr * v0, int32_t v1, int64_t v2) {
tn_arr * v3;
S_gpu_rays_Geometry v4;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_new(3, 8, 11760828459);
((int64_t *)t_2->p)[0] = ((int64_t)t_1);
((int64_t *)t_2->p)[1] = ((int64_t)v1);
((int64_t *)t_2->p)[2] = v2;
v3 = t_2;
tn_arr * t_3 = v0;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { 
v4 = ((S_gpu_rays_Geometry *)t_3->p)[it_3];
int32_t t_4 = v4.f0;
int32_t t_5 = v4.f4;
int64_t t_6 = f_pair_gpu(((int64_t)t_4), ((int64_t)t_5));
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_6;
int64_t t_7 = v4.f1;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_7;
int64_t t_8 = v4.f3;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_8;
int64_t t_9 = v4.f5;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_9;
int64_t t_10 = v4.f7;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_10;
int32_t t_11 = v4.f2;
int32_t t_12 = v4.f6;
int64_t t_13 = f_pair_gpu(((int64_t)t_11), ((int64_t)t_12));
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_13;
uint8_t t_14 = v4.f8;
int64_t t_15 = f_yes_gpu(t_14);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_15;
}


return v3;
}
static inline int32_t f_create_bottom(S_gpu_Gpu * v0, tn_arr * v1, int32_t v2, int64_t v3, tn_str * v4) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = f__geometries(v1, v2, v3);
void * t_3 = f_nothing_gpu();
int64_t t_4 = f_make_gpu(t_1, 128, INT64_C(0), t_2, t_3, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 11760828474, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); return t_5;
}
static inline uint8_t f_refit_bottom(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = f__geometries(v2, v3, INT64_C(0));
int64_t t_3 = f_row_gpu(t_1, 131, ((int64_t)v1), INT64_C(0), t_2);
uint8_t t_4 = (t_3 != INT64_C(0));
tn_release(mark); return t_4;
}
static inline uint8_t f_compact_bottom(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 132, ((int64_t)v1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int32_t f_create_top(S_gpu_Gpu * v0, int64_t v1, int32_t v2, int64_t v3, tn_str * v4) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(3, 8, 11760828488);
((int64_t *)t_2->p)[0] = v1;
((int64_t *)t_2->p)[1] = ((int64_t)v2);
((int64_t *)t_2->p)[2] = v3;
void * t_3 = f_nothing_gpu();
int64_t t_4 = f_make_gpu(t_1, 129, INT64_C(0), t_2, t_3, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 11760828488, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); return t_5;
}
static void f_put_instance(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
int32_t v7;
int32_t v8;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(15, v1, &t_1), 0)) tn_panic(217, 11760828495, 0, 0);
v7 = t_1;
int64_t l_2 = v0->len; void *d_2 = v0->p;
int64_t l_3 = v2->len; void *d_3 = v2->p;
int64_t t_4 = v7;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_5, 0, 12) && tn_fits(t_5, 0, 12, l_2) && tn_fits(INT64_C(0), 0, 12, l_3), 1), 1, 1.0)) {
for (v8 = 0; v8 < 12; v8++) { 
int64_t t_6 = ((int64_t)v7 + (int64_t)v8);
float t_7 = ((float *)d_3)[(int64_t)v8];
int64_t t_8 = f_bits_gpu(t_7);
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 11760828496, t_8, 5);
((uint32_t *)d_2)[t_6] = t_8;
}
} else {
for (v8 = 0; v8 < 12; v8++) { 
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_9), 0)) tn_panic(217, 11760828496, 0, 0);
int64_t t_10 = (int64_t)t_9;
int64_t t_11 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 11760828496, t_11, l_3);
float t_12 = ((float *)d_3)[t_11];
int64_t t_13 = f_bits_gpu(t_12);
if (__builtin_expect((uint32_t)t_13 != t_13, 0)) tn_panic(17, 11760828496, t_13, 5);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_2, 0)) tn_panic(1, 11760828496, t_10, l_2);
((uint32_t *)d_2)[t_10] = t_13;
}

}

int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v7, 12, &t_14), 0)) tn_panic(217, 11760828497, 0, 0);
int64_t t_15 = (int64_t)t_14;
int64_t t_16 = ((int64_t)v3);
if (__builtin_expect((uint32_t)t_16 != t_16, 0)) tn_panic(17, 11760828497, t_16, 5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 11760828497, t_15, v0->len);
((uint32_t *)v0->p)[t_15] = t_16;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v7, 13, &t_17), 0)) tn_panic(217, 11760828498, 0, 0);
int64_t t_18 = (int64_t)t_17;
int64_t t_19 = (((int64_t)v4) | ((int64_t)((uint64_t)((int64_t)v5) << (8 & 63))));
if (__builtin_expect((uint32_t)t_19 != t_19, 0)) tn_panic(17, 11760828498, t_19, 5);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 11760828498, t_18, v0->len);
((uint32_t *)v0->p)[t_18] = t_19;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v7, 14, &t_20), 0)) tn_panic(217, 11760828499, 0, 0);
int64_t t_21 = (int64_t)t_20;
int64_t t_22 = ((int64_t)v6);
if (__builtin_expect((uint32_t)t_22 != t_22, 0)) tn_panic(17, 11760828499, t_22, 5);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 11760828499, t_21, v0->len);
((uint32_t *)v0->p)[t_21] = t_22;
}
static inline uint8_t f_build_top(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, uint8_t v4) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(15, v3, &t_1), 0)) tn_panic(217, 11760828504, 0, 0);
int32_t t_2 = v2->len;
if (__builtin_expect(!(t_1 <= t_2), 0)) tn_assert_cmp(11760828504, tn_str_int(t_1), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f_yes_gpu(v4);
int64_t t_5 = f_pair_gpu(((int64_t)v3), t_4);
int64_t t_6 = f__words_gpu_rays(t_3, 130, ((int64_t)v1), t_5, v2, (INT64_C(4) * ((int64_t)(INT64_C(15) * ((int64_t)v3)))));
return (t_6 != INT64_C(0));
}
static void f_destroy_accel(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 133, ((int64_t)v1), INT64_C(0));
}
static E_a2330f58 f_accel_info(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
char *mark = tn_mark();
tn_arr * t_1 = tn_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 11760828530);
v2 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_answer_gpu(t_2, 134, ((int64_t)v1), INT64_C(0), v2, INT64_C(64));
if ((t_3 == INT64_C(0))) {
E_a2330f58 t_4 = ((E_a2330f58){ .tag = 1 });
tn_release(mark); return t_4;
}
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 11760828532, t_8, 4);
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
int64_t t_13 = (int64_t)4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_13, v2->len);
int64_t t_14 = ((int64_t *)v2->p)[t_13];
int64_t t_15 = (int64_t)5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_15, v2->len);
int64_t t_16 = ((int64_t *)v2->p)[t_15];
int64_t t_17 = (int64_t)6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_17, v2->len);
int64_t t_18 = ((int64_t *)v2->p)[t_17];
int64_t t_19 = (int64_t)7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 11760828532, t_19, v2->len);
int64_t t_20 = ((int64_t *)v2->p)[t_19];
S_gpu_rays_AccelInfo t_21 = (S_gpu_rays_AccelInfo){ .f0 = (t_6 != INT64_C(0)), .f1 = ((int32_t)t_8), .f2 = t_10, .f3 = t_12, .f4 = t_14, .f5 = t_16, .f6 = t_18, .f7 = t_20 };
E_a2330f58 t_22 = ((E_a2330f58){ .tag = 0, .v0_0 = t_21 });
tn_release(mark); return t_22;
}
static tn_arr * f_ray_stats(S_gpu_Gpu * v0) {
tn_arr * v1;
tn_arr * t_1 = tn_arr_fill(11, &(int64_t){ INT64_C(0) }, 8, 11760828538);
v1 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_answer_gpu(t_2, 135, INT64_C(0), INT64_C(0), v1, INT64_C(88));
return v1;
}
static inline uint8_t f_bind_accel(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 136, ((int64_t)v1), ((int64_t)v2));
return (t_2 != INT64_C(0));
}
static inline int32_t f_create_table(S_gpu_Gpu * v0, int32_t v1, tn_str * v2) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(0, 8, 11760828551);
void * t_3 = f_nothing_gpu();
int64_t t_4 = f_make_gpu(t_1, 137, ((int64_t)v1), t_2, t_3, INT64_C(0), v2);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 11760828551, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); return t_5;
}
static inline uint8_t f_write_table(S_gpu_Gpu * v0, int32_t v1, int32_t v2, tn_arr * v3) {
void * t_1 = v0->f0;
int32_t t_2 = v3->len;
int64_t t_3 = f__words_gpu_rays(t_1, 138, ((int64_t)v1), ((int64_t)v2), v3, (INT64_C(4) * ((int64_t)((int64_t)t_2))));
return (t_3 != INT64_C(0));
}
static void f_destroy_table(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 139, ((int64_t)v1), INT64_C(0));
}
static inline uint8_t f_bind_table(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 140, ((int64_t)v1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int64_t f_prepare_icb(S_gpu_Gpu * v0, S_gpu_rays_Icb * v1) {
tn_arr * v2;
int64_t v3;
tn_arr * t_1 = v1->f3;
tn_arr * t_2 = tn_arr_slice(t_1, 0, INT64_MAX, 4, 11760828589);
v2 = t_2;
int32_t t_3 = v1->f5;
if ((t_3 != 0)) {
tn_arr * t_4 = v1->f6;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(56, t_7, &t_8), 0)) tn_panic(217, 11760828591, 0, 0);
if (__builtin_expect(!(t_5 == t_8), 0)) tn_assert_cmp(11760828591, tn_str_int(t_5), tn_str_int(t_8));
tn_arr * t_9 = v1->f6;
tn_arr * t_10 = t_9;
for (int64_t it_10 = 0; it_10 < t_10->len; it_10++) { 
v3 = ((uint32_t *)t_10->p)[it_10];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
((uint32_t *)v2->p)[v2->len++] = v3;
}


}
void * t_11 = v0->f0;
int32_t t_12 = v1->f0;
int32_t t_13 = v1->f1;
int32_t t_14 = v1->f2;
tn_arr * t_15 = v1->f3;
int32_t t_16 = t_15->len;
int32_t t_17 = v1->f5;
tn_arr * t_18 = tn_arr_new(5, 8, 11760828594);
((int64_t *)t_18->p)[0] = ((int64_t)t_12);
((int64_t *)t_18->p)[1] = ((int64_t)t_13);
((int64_t *)t_18->p)[2] = ((int64_t)t_14);
((int64_t *)t_18->p)[3] = ((int64_t)t_16);
((int64_t *)t_18->p)[4] = ((int64_t)t_17);
tn_arr * t_19 = v1->f4;
tn_arr * t_20 = v1->f4;
int32_t t_21 = t_20->len;
int64_t t_22 = f__icb(t_11, 105, t_18, v2, t_19, ((int64_t)t_21));
return t_22;
}
static void f_finish_icb(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 106, INT64_C(0), INT64_C(0));
}
static inline uint8_t f_run_icb(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 107, v1, INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int64_t f_icb_bytes(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 108, INT64_C(0), INT64_C(0));
return t_2;
}
static inline int64_t f__named_gpu_trace(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline double f__ms_gpu_trace(int64_t v0) {
return (((double)v0) * (1e-6));
}
static inline uint8_t f_enable_timeline(S_gpu_Gpu * v0, uint8_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v1);
int64_t t_3 = f_ask_gpu(t_1, 160, t_2, INT64_C(0));
return (t_3 != INT64_C(0));
}
static void f_set_label(S_gpu_Gpu * v0, tn_str * v1) {
char *mark = tn_mark();
void * t_1 = v0->f0;
tn_arr * t_2 = tn_arr_new(0, 8, 11777605677);
void * t_3 = f_nothing_gpu();
int64_t t_4 = f__named_gpu_trace(t_1, 161, INT64_C(0), t_2, t_3, INT64_C(0), v1);
tn_release(mark);
}
static tn_arr * f_take_timeline(S_gpu_Gpu * v0) {
tn_arr * v1;
tn_arr * v2;
S_gpu_trace_FramePasses * v3;
int32_t v4;
int32_t v5;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 11777605682);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 11777605682);
#endif
v1 = t_1;
tn_arr * t_2 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 11777605683);
v2 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
for (;;) { tn_release(m_3);
void * t_4 = v0->f0;
int64_t t_5 = f_answer_gpu(t_4, 162, INT64_C(0), INT64_C(0), v2, INT64_C(40));
if (!(t_5 != INT64_C(0))) break;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605685, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605685, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
double t_10 = f__ms_gpu_trace(t_9);
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605685, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 11777605685, t_12, 4);
int64_t t_13 = (int64_t)3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605685, t_13, v2->len);
int64_t t_14 = ((int64_t *)v2->p)[t_13];
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 11777605685, t_14, 4);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new_in(&sv0, 0, 8, 11777605685);
#else
tn_arr * t_15 = tn_arr_new_in(&sv0, 0, 4, 11777605685);
#endif
S_gpu_trace_FramePasses * t_16 = tn_alloc_in(&sv0, sizeof(S_gpu_trace_FramePasses));
t_16->f0 = t_7;
t_16->f1 = t_10;
t_16->f2 = ((int32_t)t_12);
t_16->f3 = ((int32_t)t_14);
t_16->f4 = t_15;
v3 = t_16;
int64_t t_17 = (int64_t)4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605686, t_17, v2->len);
int64_t t_18 = ((int64_t *)v2->p)[t_17];
if (__builtin_expect((int32_t)t_18 != t_18, 0)) tn_panic(17, 11777605686, t_18, 4);
v4 = ((int32_t)t_18);
int32_t t_19 = v4;
tn_side sv1; tn_side_enter(&sv1);
char *m_20 = tn_mark();
{
for (v5 = 0; v5 < t_19; v5++) { tn_release(m_20);
void * t_21 = v0->f0;
int64_t t_22 = f_answer_gpu(t_21, 163, ((int64_t)v5), INT64_C(0), v2, INT64_C(16));
tn_arr * t_23 = v3->f4;
void * t_24 = v0->f0;
tn_str * t_25 = f_pass_name(t_24, 164, ((int64_t)v5), INT64_C(0));
tn_str * t_26 = tn_keep_str(t_25, &sv0);
int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605689, t_27, v2->len);
int64_t t_28 = ((int64_t *)v2->p)[t_27];
double t_29 = f__ms_gpu_trace(t_28);
int64_t t_30 = (int64_t)1;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605689, t_30, v2->len);
int64_t t_31 = ((int64_t *)v2->p)[t_30];
double t_32 = f__ms_gpu_trace(t_31);
S_gpu_trace_PassTime * t_33 = tn_alloc_in(&sv0, sizeof(S_gpu_trace_PassTime));
t_33->f0 = t_26;
t_33->f1 = t_29;
t_33->f2 = t_32;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, 8, &sv0);
#else
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, 4, &sv0);
#endif
((S_gpu_trace_PassTime * *)t_23->p)[t_23->len++] = t_33;
}
tn_release(m_20);
}
tn_side_exit(&sv1);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_gpu_trace_FramePasses * *)v1->p)[v1->len++] = v3;
}
tn_release(m_3);
tn_side_exit(&sv0);
return v1;
}
static tn_str * f_pass_name(void * v0, int32_t v1, int64_t v2, int64_t v3) { return tn_from_cstr(x_nemi_gpu_name(v0, v1, v2, v3)); }
static inline uint8_t f_enable_counters(S_gpu_Gpu * v0, uint8_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v1);
int64_t t_3 = f_ask_gpu(t_1, 165, t_2, INT64_C(0));
return (t_3 != INT64_C(0));
}
static inline uint8_t f_sample_model(S_gpu_Gpu * v0, int32_t v1, uint8_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v2);
int64_t t_3 = f_ask_gpu(t_1, 166, ((int64_t)v1), t_2);
return (t_3 != INT64_C(0));
}
static tn_arr * f_take_counters(S_gpu_Gpu * v0) {
tn_arr * v1;
tn_arr * v2;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_gpu_trace_ModelCounter), 11777605714);
v1 = t_1;
tn_arr * t_2 = tn_arr_fill(4, &(int64_t){ INT64_C(0) }, 8, 11777605715);
v2 = t_2;
for (;;) { 
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 167, INT64_C(0), INT64_C(0), v2, INT64_C(32));
if (!(t_4 != INT64_C(0))) break;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605717, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605717, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605717, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 11777605717, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, sizeof(S_gpu_trace_ModelCounter));
((S_gpu_trace_ModelCounter *)v1->p)[v1->len++] = ((S_gpu_trace_ModelCounter){ .f0 = t_6, .f1 = t_8, .f2 = t_10, .f3 = (t_12 != INT64_C(0)) });
}


return v1;
}
static tn_arr * f_textures(S_gpu_Gpu * v0) {
tn_arr * v1;
int32_t v2;
tn_arr * v3;
int32_t v4;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_gpu_trace_TextureResource), 11777605738);
v1 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_ask_gpu(t_2, 168, INT64_C(-1), INT64_C(0));
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 11777605739, t_3, 4);
v2 = ((int32_t)t_3);
tn_arr * t_4 = tn_arr_fill(12, &(int64_t){ INT64_C(0) }, 8, 11777605740);
v3 = t_4;
int32_t t_5 = v2;
{
for (v4 = 0; v4 < t_5; v4++) { 
void * t_6 = v0->f0;
int64_t t_7 = f_answer_gpu(t_6, 168, ((int64_t)v4), INT64_C(0), v3, INT64_C(96));
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_8, v3->len);
int64_t t_9 = ((int64_t *)v3->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 11777605743, t_9, 4);
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_10, v3->len);
int64_t t_11 = ((int64_t *)v3->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 11777605743, t_11, 4);
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_12, v3->len);
int64_t t_13 = ((int64_t *)v3->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 11777605743, t_13, 4);
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_14, v3->len);
int64_t t_15 = ((int64_t *)v3->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 11777605743, t_15, 4);
int64_t t_16 = (int64_t)4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 11777605743, t_17, 4);
int64_t t_18 = (int64_t)5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_18, v3->len);
int64_t t_19 = ((int64_t *)v3->p)[t_18];
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 11777605743, t_19, 4);
int64_t t_20 = (int64_t)6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_20, v3->len);
int64_t t_21 = ((int64_t *)v3->p)[t_20];
if (__builtin_expect((int32_t)t_21 != t_21, 0)) tn_panic(17, 11777605743, t_21, 4);
int64_t t_22 = (int64_t)7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_22, v3->len);
int64_t t_23 = ((int64_t *)v3->p)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 11777605743, t_23, 4);
int64_t t_24 = (int64_t)8;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_24, v3->len);
int64_t t_25 = ((int64_t *)v3->p)[t_24];
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 11777605743, t_25, 4);
int64_t t_26 = (int64_t)9;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_26, v3->len);
int64_t t_27 = ((int64_t *)v3->p)[t_26];
int64_t t_28 = (int64_t)10;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_28, v3->len);
int64_t t_29 = ((int64_t *)v3->p)[t_28];
int64_t t_30 = (int64_t)11;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 11777605743, t_30, v3->len);
int64_t t_31 = ((int64_t *)v3->p)[t_30];
S_gpu_trace_TextureResource t_32 = (S_gpu_trace_TextureResource){ .f0 = ((int32_t)t_9), .f1 = ((int32_t)t_11), .f2 = ((int32_t)t_13), .f3 = ((int32_t)t_15), .f4 = ((int32_t)t_17), .f5 = ((int32_t)t_19), .f6 = ((int32_t)t_21), .f7 = ((int32_t)t_23), .f8 = ((int32_t)t_25), .f9 = (t_27 != INT64_C(0)), .f10 = (t_29 != INT64_C(0)), .f11 = t_31 };
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, sizeof(S_gpu_trace_TextureResource));
((S_gpu_trace_TextureResource *)v1->p)[v1->len++] = t_32;
}

}

return v1;
}
static tn_arr * f_native(S_gpu_Gpu * v0) {
tn_arr * v1;
tn_arr * t_1 = tn_arr_fill(6, &(int64_t){ INT64_C(0) }, 8, 11777605751);
v1 = t_1;
tn_arr * t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 169, INT64_C(0), INT64_C(0), v1, INT64_C(48));
uint8_t t_5 = (t_4 != INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
t_2 = v1;
break;
}
default: {
tn_arr * t_6 = tn_arr_new(0, 8, 11777605752);
t_2 = t_6;
break;
}
}
return t_2;
}
static tn_arr * f_native_image(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_arr_fill(7, &(int64_t){ INT64_C(0) }, 8, 11777605757);
v2 = t_1;
tn_arr * t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 170, ((int64_t)v1), INT64_C(0), v2, INT64_C(56));
uint8_t t_5 = (t_4 != INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
t_2 = v2;
break;
}
default: {
tn_arr * t_6 = tn_arr_new(0, 8, 11777605758);
t_2 = t_6;
break;
}
}
return t_2;
}
static inline uint8_t f_native_barrier(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 171, ((int64_t)v1), t_2);
return (t_3 != INT64_C(0));
}
static tn_arr * f_bytes_c(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_arr_fill(v1, &(uint8_t){ 0 }, 1, 11794382878);
v2 = t_1;
f_copy_in(v2, v0, ((int64_t)((int64_t)v1)));
return v2;
}
static inline int32_t f__texel_page_archive(int32_t v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
if ((v2 == 1)) {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 11811160071, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 11811160071, 0, 0);
v3 = (v0 % v1);
int32_t t_1;
uint8_t t_2 = (v3 < 0);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v3, v1, &t_3), 0)) tn_panic(217, 11811160072, 0, 0);
t_1 = t_3;
break;
}
default: {
t_1 = v3;
break;
}
}
return t_1;
}
if ((v2 == 2)) {
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_4), 0)) tn_panic(217, 11811160075, 0, 0);
if (__builtin_expect(t_4 == 0, 0)) tn_panic(2, 11811160075, 0, 0);
if (__builtin_expect(t_4 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 11811160075, 0, 0);
v4 = (v0 % t_4);
int32_t t_5;
uint8_t t_6 = (v4 < 0);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_7), 0)) tn_panic(217, 11811160076, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, t_7, &t_8), 0)) tn_panic(217, 11811160076, 0, 0);
t_5 = t_8;
break;
}
default: {
t_5 = v4;
break;
}
}
v5 = t_5;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_9), 0)) tn_panic(217, 11811160077, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 11811160077, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, v5, &t_11), 0)) tn_panic(217, 11811160077, 0, 0);
int32_t t_12 = t_11 < v5 ? t_11 : v5;
return t_12;
}
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_13), 0)) tn_panic(217, 11811160079, 0, 0);
int32_t t_14 = v0 > 0 ? v0 : 0;
int32_t t_15 = t_14 < t_13 ? t_14 : t_13;
return t_15;
}
static void f_cut_page_archive(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, int32_t v9) {
int32_t v10;
int32_t v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
char *mark = tn_mark();
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(2, v5, &t_1), 0)) tn_panic(217, 11811160084, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v4, t_1, &t_2), 0)) tn_panic(217, 11811160084, 0, 0);
v10 = t_2;
int64_t a_3 = 0, n_3 = tn_range_len(a_3, v4, 11811160085);
tn_arr *t_3 = tn_arr_new(n_3, 4, 11811160085);
int32_t *o_3 = t_3->p;
struct c_mesh_reduce_854 c_mesh_reduce_854 = { a_3, o_3, v6, v10, v5, v1, v8 };
if (tn_par(w_mesh_reduce_789, &c_mesh_reduce_854, sizeof c_mesh_reduce_854, n_3, 61, 0)) {
} else {
for (int64_t i_3 = 0; i_3 < n_3; i_3++) {
v11 = a_3 + i_3;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v6, v10, &t_4), 0)) tn_panic(217, 11811160085, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, v11, &t_5), 0)) tn_panic(217, 11811160085, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, v5, &t_6), 0)) tn_panic(217, 11811160085, 0, 0);
int32_t t_7 = f__texel_page_archive(t_6, v1, v8);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(t_7, 4, &t_8), 0)) tn_panic(217, 11811160085, 0, 0);
o_3[i_3] = t_8;
}
}
v12 = t_3;
int32_t t_9 = v4;
int64_t l_10 = v12->len; void *d_10 = v12->p;
int64_t l_11 = v3->len; void *d_11 = v3->p;
int64_t l_12 = v0->len; void *d_12 = v0->p;
{
for (v13 = 0; v13 < t_9; v13++) { 
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v7, v10, &t_13), 0)) tn_panic(217, 11811160087, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, v13, &t_14), 0)) tn_panic(217, 11811160087, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(t_14, v5, &t_15), 0)) tn_panic(217, 11811160087, 0, 0);
int32_t t_16 = f__texel_page_archive(t_15, v2, v9);
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(t_16, v1, &t_17), 0)) tn_panic(217, 11811160087, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(t_17, 4, &t_18), 0)) tn_panic(217, 11811160087, 0, 0);
v14 = t_18;
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v13, v4, &t_19), 0)) tn_panic(217, 11811160088, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(t_19, 4, &t_20), 0)) tn_panic(217, 11811160088, 0, 0);
v15 = t_20;
int32_t t_21 = v4;
{
for (v16 = 0; v16 < t_21; v16++) { 
int64_t t_22 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_10, 0)) tn_panic(1, 11811160090, t_22, l_10);
int32_t t_23 = ((int32_t *)d_10)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v14, t_23, &t_24), 0)) tn_panic(217, 11811160090, 0, 0);
v17 = t_24;
int64_t t_25 = v15;
int64_t t_26 = v16;
int64_t t_27 = 4;
int64_t t_28 = t_26 * t_27;
int64_t t_29 = t_25 + t_28;
int64_t t_30 = INT64_C(0) + t_29;
int64_t t_31 = v17;
int64_t t_32 = INT64_C(0) + t_31;
if (__builtin_expect_with_probability(__builtin_expect(t_28 == (int32_t)t_28 && t_29 == (int32_t)t_29 && tn_fits_int(t_30, 0, 4) && tn_fits(t_30, 0, 4, l_11) && tn_fits_int(t_32, 0, 4) && tn_fits(t_32, 0, 4, l_12), 1), 1, 1.0)) {
for (v18 = 0; v18 < 4; v18++) { 
int64_t t_33 = (((int64_t)v15 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
int32_t t_34 = ((tn_u8 *)d_12)[((int64_t)v17 + (int64_t)v18)];
((tn_u8 *)d_11)[t_33] = t_34;
}
} else {
for (v18 = 0; v18 < 4; v18++) { 
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(v16, 4, &t_35), 0)) tn_panic(217, 11811160091, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v15, t_35, &t_36), 0)) tn_panic(217, 11811160091, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, v18, &t_37), 0)) tn_panic(217, 11811160091, 0, 0);
int64_t t_38 = (int64_t)t_37;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v17, v18, &t_39), 0)) tn_panic(217, 11811160091, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_12, 0)) tn_panic(1, 11811160091, t_40, l_12);
int32_t t_41 = ((tn_u8 *)d_12)[t_40];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_11, 0)) tn_panic(1, 11811160091, t_38, l_11);
((tn_u8 *)d_11)[t_38] = t_41;
}

}

}

}

}

}

tn_release(mark);
}
static void f_halve_page_archive(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 11811160098, 0, 0);
v6 = (t_1 / 2);
int32_t t_2 = f__texel_page_archive(v1, v1, v4);
v7 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_3), 0)) tn_panic(217, 11811160100, 0, 0);
int32_t t_4 = (t_3 / 2);
int64_t l_5 = v3->len; void *d_5 = v3->p;
int64_t l_6 = v0->len; void *d_6 = v0->p;
{
for (v8 = 0; v8 < t_4; v8++) { 
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow((v8 * 2), v1, &t_7), 0)) tn_panic(217, 11811160101, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(t_7, 4, &t_8), 0)) tn_panic(217, 11811160101, 0, 0);
v9 = t_8;
int32_t t_9 = f__texel_page_archive(((v8 * 2) + 1), v2, v5);
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 11811160102, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, 4, &t_11), 0)) tn_panic(217, 11811160102, 0, 0);
v10 = t_11;
int32_t t_12 = v6;
{
for (v11 = 0; v11 < t_12; v11++) { 
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v11, 8, &t_13), 0)) tn_panic(217, 11811160104, 0, 0);
v12 = t_13;
int32_t t_14;
uint8_t t_15 = (((v11 * 2) + 1) < v1);
switch (t_15) {
case INT64_C(1):
{
t_14 = ((v11 * 2) + 1);
break;
}
default: {
t_14 = v7;
break;
}
}
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(t_14, 4, &t_16), 0)) tn_panic(217, 11811160105, 0, 0);
v13 = t_16;
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v8, v6, &t_17), 0)) tn_panic(217, 11811160106, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v11, &t_18), 0)) tn_panic(217, 11811160106, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(t_18, 4, &t_19), 0)) tn_panic(217, 11811160106, 0, 0);
v14 = t_19;
int64_t t_20 = v14;
int64_t t_21 = INT64_C(0) + t_20;
int64_t t_22 = v9;
int64_t t_23 = v12;
int64_t t_24 = t_22 + t_23;
int64_t t_25 = INT64_C(0) + t_24;
int64_t t_26 = v9;
int64_t t_27 = v13;
int64_t t_28 = t_26 + t_27;
int64_t t_29 = INT64_C(0) + t_28;
int64_t t_30 = v10;
int64_t t_31 = v12;
int64_t t_32 = t_30 + t_31;
int64_t t_33 = INT64_C(0) + t_32;
int64_t t_34 = v10;
int64_t t_35 = v13;
int64_t t_36 = t_34 + t_35;
int64_t t_37 = INT64_C(0) + t_36;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_21, 0, 4) && tn_fits(t_21, 0, 4, l_5) && t_24 == (int32_t)t_24 && tn_fits_int(t_25, 0, 4) && tn_fits(t_25, 0, 4, l_6) && t_28 == (int32_t)t_28 && tn_fits_int(t_29, 0, 4) && tn_fits(t_29, 0, 4, l_6) && t_32 == (int32_t)t_32 && tn_fits_int(t_33, 0, 4) && tn_fits(t_33, 0, 4, l_6) && t_36 == (int32_t)t_36 && tn_fits_int(t_37, 0, 4) && tn_fits(t_37, 0, 4, l_6), 1), 1, 1.0)) {
for (v15 = 0; v15 < 4; v15++) { 
int64_t t_38 = ((int64_t)v14 + (int64_t)v15);
int32_t t_39 = ((tn_u8 *)d_6)[(((int64_t)v9 + (int64_t)v12) + (int64_t)v15)];
int32_t t_40 = ((tn_u8 *)d_6)[(((int64_t)v9 + (int64_t)v13) + (int64_t)v15)];
int32_t t_41 = ((tn_u8 *)d_6)[(((int64_t)v10 + (int64_t)v12) + (int64_t)v15)];
int32_t t_42 = ((tn_u8 *)d_6)[(((int64_t)v10 + (int64_t)v13) + (int64_t)v15)];
int32_t t_43 = ((((t_39 + t_40) + t_41) + t_42) + 2);
((tn_u8 *)d_5)[t_38] = (t_43 / 4);
}
} else {
for (v15 = 0; v15 < 4; v15++) { 
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v14, v15, &t_44), 0)) tn_panic(217, 11811160107, 0, 0);
int64_t t_45 = (int64_t)t_44;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v9, v12, &t_46), 0)) tn_panic(217, 11811160107, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, v15, &t_47), 0)) tn_panic(217, 11811160107, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_6, 0)) tn_panic(1, 11811160107, t_48, l_6);
int32_t t_49 = ((tn_u8 *)d_6)[t_48];
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v9, v13, &t_50), 0)) tn_panic(217, 11811160107, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(t_50, v15, &t_51), 0)) tn_panic(217, 11811160107, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_6, 0)) tn_panic(1, 11811160107, t_52, l_6);
int32_t t_53 = ((tn_u8 *)d_6)[t_52];
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v10, v12, &t_54), 0)) tn_panic(217, 11811160107, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, v15, &t_55), 0)) tn_panic(217, 11811160107, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_6, 0)) tn_panic(1, 11811160107, t_56, l_6);
int32_t t_57 = ((tn_u8 *)d_6)[t_56];
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v10, v13, &t_58), 0)) tn_panic(217, 11811160107, 0, 0);
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, v15, &t_59), 0)) tn_panic(217, 11811160107, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_6, 0)) tn_panic(1, 11811160107, t_60, l_6);
int32_t t_61 = ((tn_u8 *)d_6)[t_60];
int32_t t_62 = ((((t_49 + t_53) + t_57) + t_61) + 2);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_5, 0)) tn_panic(1, 11811160107, t_45, l_5);
((tn_u8 *)d_5)[t_45] = (t_62 / 4);
}

}

}

}

}

}

}
static inline int64_t f_plain_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_plain((const char *)v0->d, v1, v2); }
static inline uint8_t f_same_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_str * v4, int64_t v5) { return x_fdg_json_same((const char *)v0->d, v1, v2, v3, (const char *)v4->d, v5) != 0; }
static inline int64_t f_slot_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3) { return x_fdg_json_slot((const char *)v0->d, v1, v2, v3); }
static inline int64_t f_closing_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_closing((const char *)v0->d, v1, v2); }
static tn_str * f_unescape_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return tn_from_cstr(x_fdg_json_unescape((const char *)v0->d, v1, v2, v3, v4->p, v5)); }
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 11861491746, t_15, t_14->len);
int32_t t_16 = (uint8_t)t_14->d[t_15];
if ((t_16 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 11861491750, 0, 0);
v3 = t_17;
}
}
} else {
for (v4 = 0; v4 < t_13; v4++) { 
tn_str * t_18 = v0->f0;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 11861491746, t_19, t_18->len);
int32_t t_20 = (uint8_t)t_18->d[t_19];
if ((t_20 == 10)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_21), 0)) tn_panic(217, 11861491747, 0, 0);
v2 = t_21;
v3 = 1;
} else {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_22), 0)) tn_panic(217, 11861491750, 0, 0);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 11861491761, t_10, t_8->len);
int32_t t_11 = (uint8_t)t_8->d[t_10];
tn_str * t_12 = tn_chr(t_11, 11861491761);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 96,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), v1, ((tn_str *)&s_7), t_12, ((tn_str *)&s_13) }, 5);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_14);
}
}
static inline uint8_t f_close_core(S_json_Reader * v0) {
int32_t t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 11861491766, 0, 0);
v0->f1 = t_2;
int32_t t_3 = v0->f4;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 11861491767, 0, 0);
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
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 11861491778, t_4, 4);
v6 = ((int32_t)t_4);
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 11861491779, t_5, v3->len);
tn_str * t_6 = ((tn_str * *)v3->p)[t_5];
v7 = t_6;
int32_t t_7 = v7->len;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_8), 0)) tn_panic(217, 11861491780, 0, 0);
uint8_t t_9 = (t_7 == t_8);
if (t_9) {
int32_t t_10 = v7->len;
uint8_t t_11 = f_same_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))), v7, ((int64_t)((int64_t)t_10)));
t_9 = t_11;
}
if (t_9) {
return v7;
}
tn_str * t_12 = tn_slice(v4, v1, (int64_t)v2, 11861491781);
v8 = t_12;
int32_t t_13 = v7->len;
if ((t_13 == 0)) {
int64_t t_14 = (int64_t)v6;
tn_str * t_15 = tn_keep_ks(v8, ks);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 11861491782, t_14, v3->len);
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
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 11861491787, 0, 0);
if ((t_1 > v2)) {
return (-1);
}
v3 = 0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 11861491789, 0, 0);
int32_t t_3 = t_2;
{
for (v4 = v1; v4 < t_3; v4++) { 
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 11861491790, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
v5 = t_5;
v6 = (-1);
uint8_t t_6 = (v5 >= 48);
if (t_6) {
t_6 = (v5 <= 57);
}
if (t_6) {
v6 = (v5 - 48);
} else {
uint8_t t_7 = (v5 >= 97);
if (t_7) {
t_7 = (v5 <= 102);
}
if (t_7) {
v6 = ((v5 - 97) + 10);
} else {
uint8_t t_8 = (v5 >= 65);
if (t_8) {
t_8 = (v5 <= 70);
}
if (t_8) {
v6 = ((v5 - 65) + 10);
}
}
}
if ((v6 < 0)) {
return (-1);
}
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v3, 16, &t_9), 0)) tn_panic(217, 11861491800, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v6, &t_10), 0)) tn_panic(217, 11861491800, 0, 0);
v3 = t_10;
}

}

return v3;
}
static inline int64_t f_list_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_list(s0); }
static tn_str * f_text_core_n(void) { return tn_from_cstr(x_fdg_fs_text()); }
static tn_str * f_error(void) { return tn_from_cstr(x_fdg_fs_error()); }
static inline int32_t f_stat(tn_str * v0, tn_arr * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_stat(s0, v1->p); }
static inline int32_t f_kind_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_kind(s0); }
static inline int32_t f_mkdir(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_mkdir(s0); }
static inline int32_t f_unlink(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_unlink(s0); }
static inline int32_t f_rmdir(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_rmdir(s0); }
static inline int32_t f_remove_tree(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_remove_tree(s0); }
static inline int32_t f_rename_core(tn_str * v0, tn_str * v1) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); char b1[64]; char *s1 = tn_cstr_at(v1, b1, 1); return x_fdg_fs_rename(s0, s1); }
static inline int32_t f_write_core(tn_str * v0, tn_str * v1, int64_t v2, int32_t v3) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_write(s0, (const char *)v1->d, v2, v3); }
static inline int32_t f_is_link_core(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_is_link(s0); }
static inline int32_t f_link_at(tn_str * v0) { char b0[64]; char *s0 = tn_cstr_at(v0, b0, 0); return x_fdg_fs_link_at(s0); }
static tn_str * f_read_core(int64_t v0, int64_t v1, tn_str * v2) { char b2[64]; char *s2 = tn_cstr_at(v2, b2, 2); return tn_from_cstr(x_fdg_fs_read(v0, v1, s2)); }
static inline int32_t f_read_failed(void) { return x_fdg_fs_read_failed(); }
static tn_str * f_why_core(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 102,115,58,32,99,97,110,110,111,116,32,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 32,0 } };
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 58,32,0 } };
tn_str * t_4 = f_error();
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2), v1, ((tn_str *)&s_3), t_4 }, 6);
return t_5;
}
static inline S_fs_Info f_info_core(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 12851347497, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 12851347497, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 12851347497, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 12851347497, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 12851347497, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 12851347497, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 12851347497, t_12, 4);
S_fs_Info t_13 = (S_fs_Info){ .f0 = t_2, .f1 = (((double)t_4) + (((double)t_6) / (1000000000.0))), .f2 = (t_8 == INT64_C(2)), .f3 = (t_10 == INT64_C(1)), .f4 = ((int32_t)t_12) };
return t_13;
}
static void * f__of_gpu_list(void * v0) { return x_nemi_gpu_list(v0); }
static inline int64_t f__get_gpu_list(void * v0, int32_t v1) { return x_nemi_gpu_get(v0, v1); }
static void f__set_gpu_list(void * v0, int32_t v1, int64_t v2) { x_nemi_gpu_set(v0, v1, v2); }
static void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2) { x_nemi_gpu_fill(v0, v1->p, v2); }
static void f__fill_words(int64_t v0, tn_arr * v1, int64_t v2) { x_nemi_gpu_fill(v0, v1->p, v2); }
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
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 12884901924, v1, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)v1), &t_1), 0)) tn_panic(217, 12884901924, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(8, t_1, &t_2), 0)) tn_panic(217, 12884901924, 0, 0);
v6 = t_2;
f__set_gpu_list(v0, v6, (((int64_t)((int64_t)v2)) | ((int64_t)((uint64_t)v3 << (32 & 63)))));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_3), 0)) tn_panic(217, 12884901926, 0, 0);
f__set_gpu_list(v0, t_3, v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_4), 0)) tn_panic(217, 12884901927, 0, 0);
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
static inline uint8_t f_texture(void * v0, int32_t v1, int32_t v2) {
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
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 12884901955, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_6), &t_7), 0)) tn_panic(217, 12884901955, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(8, t_7, &t_8), 0)) tn_panic(217, 12884901955, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 12884901955, 0, 0);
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
static inline uint8_t f_floats(void * v0, int32_t v1, tn_arr * v2) {
int64_t v3;
int64_t v4;
int32_t t_1 = v2->len;
v3 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
void * t_2 = f__of_gpu_list(v0);
int64_t t_3 = f__uniforms(t_2, v1, v3);
v4 = t_3;
if ((v4 == INT64_C(0))) {
return 0;
}
f__fill_floats(v4, v2, v3);
return 1;
}
static inline uint8_t f_words_gpu_list(void * v0, int32_t v1, tn_arr * v2) {
int64_t v3;
int64_t v4;
int32_t t_1 = v2->len;
v3 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
void * t_2 = f__of_gpu_list(v0);
int64_t t_3 = f__uniforms(t_2, v1, v3);
v4 = t_3;
if ((v4 == INT64_C(0))) {
return 0;
}
f__fill_words(v4, v2, v3);
return 1;
}
static inline int64_t f__uniforms(void * v0, int32_t v1, int64_t v2) {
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
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 12884901987, t_7, 4);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_7), &t_8), 0)) tn_panic(217, 12884901987, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(8, t_8, &t_9), 0)) tn_panic(217, 12884901987, 0, 0);
v5 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_10), 0)) tn_panic(217, 12884901988, 0, 0);
int64_t t_11 = f__get_gpu_list(v0, t_10);
if ((((t_11 + INT64_C(7)) & INT64_C(-8)) == v3)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_12), 0)) tn_panic(217, 12884901989, 0, 0);
f__set_gpu_list(v0, t_12, v2);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_13), 0)) tn_panic(217, 12884901990, 0, 0);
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
static void f_copy_in(tn_arr * v0, void * v1, int64_t v2) { x_fdg_c_copy(v0->p, v1, v2); }
static void f__write_layer_parallel_for(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
tn_arr * v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 24);
#else
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 16);
#endif
v5 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = *(tn_arr * *)((char *)v0 + 32);
#else
tn_arr * t_2 = *(tn_arr * *)((char *)v0 + 20);
#endif
v6 = t_2;
#if __SIZEOF_POINTER__ == 8
int32_t t_3 = *(int32_t *)((char *)v0 + 40);
#else
int32_t t_3 = *(int32_t *)((char *)v0 + 24);
#endif
v7 = t_3;
#if __SIZEOF_POINTER__ == 8
int32_t t_4 = *(int32_t *)((char *)v0 + 44);
#else
int32_t t_4 = *(int32_t *)((char *)v0 + 28);
#endif
v8 = t_4;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 64609058954, v1, 4);
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 64609058954, v2, 4);
int32_t t_5 = ((int32_t)v2);
tn_side sv0; tn_side_enter_f(&sv0);
char *m_6 = tn_mark();
int32_t t_7 = ((int32_t)v1);
{
for (v4 = t_7; v4 < t_5; v4++) { tn_release(m_6); tn_side_round(&sv0);
tn_arr * t_8 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_9 = (int64_t)v4;
#if __SIZEOF_POINTER__ == 8
tn_str * t_10 = *(tn_str * *)((char *)v0 + 16);
#else
tn_str * t_10 = *(tn_str * *)((char *)v0 + 12);
#endif
tn_str * t_11 = f__write_row_page_store(t_10, v5, v6, v7, v8, v4);
tn_str * t_12 = tn_keep_new(t_11, &sv0);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 64609058954, t_9, t_8->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv0, (void *)(((tn_str * *)t_8->p)[t_9]), D); }
((tn_str * *)t_8->p)[t_9] = t_12;
}
tn_release(m_6); tn_side_round(&sv0);
}
tn_side_exit(&sv0);
}
typedef struct PageSlot { int64_t key; int64_t generation; int64_t used; bool ready; bool pinned; } PageSlot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PageSlot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(PageSlot) == 8);
FL_STATIC_ASSERT(offsetof(PageSlot, key) == 0);
FL_STATIC_ASSERT(offsetof(PageSlot, generation) == 8);
FL_STATIC_ASSERT(offsetof(PageSlot, used) == 16);
FL_STATIC_ASSERT(offsetof(PageSlot, ready) == 24);
FL_STATIC_ASSERT(offsetof(PageSlot, pinned) == 25);
typedef struct Allocation { int64_t generation; int32_t slot; bool ready; bool upload; } Allocation; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Allocation) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Allocation) == 8);
FL_STATIC_ASSERT(offsetof(Allocation, generation) == 0);
FL_STATIC_ASSERT(offsetof(Allocation, slot) == 8);
FL_STATIC_ASSERT(offsetof(Allocation, ready) == 12);
FL_STATIC_ASSERT(offsetof(Allocation, upload) == 13);
typedef struct Request { int32_t level; int32_t x; int32_t y; int32_t layer; int32_t priority; bool pin; } Request; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Request) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Request) == 4);
FL_STATIC_ASSERT(offsetof(Request, level) == 0);
FL_STATIC_ASSERT(offsetof(Request, x) == 4);
FL_STATIC_ASSERT(offsetof(Request, y) == 8);
FL_STATIC_ASSERT(offsetof(Request, layer) == 12);
FL_STATIC_ASSERT(offsetof(Request, priority) == 16);
FL_STATIC_ASSERT(offsetof(Request, pin) == 20);
typedef struct Region { double u0; double v0; double u1; double v1; int32_t layer; int32_t level; int32_t priority; } Region; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Region) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Region) == 8);
FL_STATIC_ASSERT(offsetof(Region, u0) == 0);
FL_STATIC_ASSERT(offsetof(Region, v0) == 8);
FL_STATIC_ASSERT(offsetof(Region, u1) == 16);
FL_STATIC_ASSERT(offsetof(Region, v1) == 24);
FL_STATIC_ASSERT(offsetof(Region, layer) == 32);
FL_STATIC_ASSERT(offsetof(Region, level) == 36);
FL_STATIC_ASSERT(offsetof(Region, priority) == 40);
typedef struct ComputeTwin { double cpu; double gpu; double gpu_host; int64_t switched; int64_t probed; int64_t elements; int32_t confirm; uint8_t mode; uint8_t path; uint8_t probe_return; bool available; bool live; bool probing; } ComputeTwin; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ComputeTwin) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ComputeTwin) == 8);
FL_STATIC_ASSERT(offsetof(ComputeTwin, cpu) == 0);
FL_STATIC_ASSERT(offsetof(ComputeTwin, gpu) == 8);
FL_STATIC_ASSERT(offsetof(ComputeTwin, gpu_host) == 16);
FL_STATIC_ASSERT(offsetof(ComputeTwin, switched) == 24);
FL_STATIC_ASSERT(offsetof(ComputeTwin, probed) == 32);
FL_STATIC_ASSERT(offsetof(ComputeTwin, elements) == 40);
FL_STATIC_ASSERT(offsetof(ComputeTwin, confirm) == 48);
FL_STATIC_ASSERT(offsetof(ComputeTwin, mode) == 52);
FL_STATIC_ASSERT(offsetof(ComputeTwin, path) == 53);
FL_STATIC_ASSERT(offsetof(ComputeTwin, probe_return) == 54);
FL_STATIC_ASSERT(offsetof(ComputeTwin, available) == 55);
FL_STATIC_ASSERT(offsetof(ComputeTwin, live) == 56);
FL_STATIC_ASSERT(offsetof(ComputeTwin, probing) == 57);
typedef struct ComputeSwitch { int64_t frame; float cpu_ms; float gpu_ms; uint16_t twin; uint8_t from; uint8_t to; uint8_t reason; } ComputeSwitch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ComputeSwitch) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ComputeSwitch) == 8);
FL_STATIC_ASSERT(offsetof(ComputeSwitch, frame) == 0);
FL_STATIC_ASSERT(offsetof(ComputeSwitch, cpu_ms) == 8);
FL_STATIC_ASSERT(offsetof(ComputeSwitch, gpu_ms) == 12);
FL_STATIC_ASSERT(offsetof(ComputeSwitch, twin) == 16);
FL_STATIC_ASSERT(offsetof(ComputeSwitch, from) == 18);
FL_STATIC_ASSERT(offsetof(ComputeSwitch, to) == 19);
FL_STATIC_ASSERT(offsetof(ComputeSwitch, reason) == 20);
typedef struct ComputeStats { uint64_t cpu_ns; uint64_t gpu_host_ns; uint64_t gpu_ns; uint64_t upload; uint64_t readback; uint32_t cpu_calls; uint32_t gpu_calls; uint32_t gpu_timed; uint32_t gpu_untimed; } ComputeStats; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ComputeStats) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ComputeStats) == 8);
FL_STATIC_ASSERT(offsetof(ComputeStats, cpu_ns) == 0);
FL_STATIC_ASSERT(offsetof(ComputeStats, gpu_host_ns) == 8);
FL_STATIC_ASSERT(offsetof(ComputeStats, gpu_ns) == 16);
FL_STATIC_ASSERT(offsetof(ComputeStats, upload) == 24);
FL_STATIC_ASSERT(offsetof(ComputeStats, readback) == 32);
FL_STATIC_ASSERT(offsetof(ComputeStats, cpu_calls) == 40);
FL_STATIC_ASSERT(offsetof(ComputeStats, gpu_calls) == 44);
FL_STATIC_ASSERT(offsetof(ComputeStats, gpu_timed) == 48);
FL_STATIC_ASSERT(offsetof(ComputeStats, gpu_untimed) == 52);
typedef struct SortPlan { int32_t groups; int32_t levels; int32_t words; } SortPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SortPlan) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SortPlan) == 4);
FL_STATIC_ASSERT(offsetof(SortPlan, groups) == 0);
FL_STATIC_ASSERT(offsetof(SortPlan, levels) == 4);
FL_STATIC_ASSERT(offsetof(SortPlan, words) == 8);
typedef struct FrameTag { int64_t raw; int64_t client; int64_t tag; } FrameTag; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FrameTag) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FrameTag) == 8);
FL_STATIC_ASSERT(offsetof(FrameTag, raw) == 0);
FL_STATIC_ASSERT(offsetof(FrameTag, client) == 8);
FL_STATIC_ASSERT(offsetof(FrameTag, tag) == 16);
typedef struct GpuTime { int64_t tag; double ms; int64_t client; bool valid; } GpuTime; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GpuTime) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(GpuTime) == 8);
FL_STATIC_ASSERT(offsetof(GpuTime, tag) == 0);
FL_STATIC_ASSERT(offsetof(GpuTime, ms) == 8);
FL_STATIC_ASSERT(offsetof(GpuTime, client) == 16);
FL_STATIC_ASSERT(offsetof(GpuTime, valid) == 24);
typedef struct ScopeTag { int64_t raw; int64_t fence; double ms; int32_t state; } ScopeTag; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScopeTag) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ScopeTag) == 8);
FL_STATIC_ASSERT(offsetof(ScopeTag, raw) == 0);
FL_STATIC_ASSERT(offsetof(ScopeTag, fence) == 8);
FL_STATIC_ASSERT(offsetof(ScopeTag, ms) == 16);
FL_STATIC_ASSERT(offsetof(ScopeTag, state) == 24);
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
#ifndef FL_TYPE_fl_arr_bool
#define FL_TYPE_fl_arr_bool
typedef struct { bool *ptr; int64_t len; } fl_arr_bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_bool) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PageSlot
#define FL_TYPE_fl_arr_PageSlot
typedef struct { PageSlot *ptr; int64_t len; } fl_arr_PageSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PageSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Request
#define FL_TYPE_fl_arr_Request
typedef struct { Request *ptr; int64_t len; } fl_arr_Request;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Request) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Region
#define FL_TYPE_fl_arr_Region
typedef struct { Region *ptr; int64_t len; } fl_arr_Region;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Region) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long__bool
#define FL_TYPE_fl_fn_long__bool
typedef struct { bool (*fn)(void *ctx, int64_t); void *ctx; } fl_fn_long__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__ptr
#define FL_TYPE_fl_fn_int__ptr
typedef struct { void * (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_ComputeTwin
#define FL_TYPE_fl_arr_ComputeTwin
typedef struct { ComputeTwin *ptr; int64_t len; } fl_arr_ComputeTwin;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ComputeTwin) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ComputeSwitch
#define FL_TYPE_fl_arr_ComputeSwitch
typedef struct { ComputeSwitch *ptr; int64_t len; } fl_arr_ComputeSwitch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ComputeSwitch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ComputeStats
#define FL_TYPE_fl_arr_ComputeStats
typedef struct { ComputeStats *ptr; int64_t len; } fl_arr_ComputeStats;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ComputeStats) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FrameTag
#define FL_TYPE_fl_arr_FrameTag
typedef struct { FrameTag *ptr; int64_t len; } fl_arr_FrameTag;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FrameTag) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GpuTime
#define FL_TYPE_fl_arr_GpuTime
typedef struct { GpuTime *ptr; int64_t len; } fl_arr_GpuTime;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GpuTime) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScopeTag
#define FL_TYPE_fl_arr_ScopeTag
typedef struct { ScopeTag *ptr; int64_t len; } fl_arr_ScopeTag;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScopeTag) == FL_ALIGNOF(int64_t));
#endif
fl_str nemi_fdg_glsl_translated(fl_str body, fl_str head, bool vertex, fl_arr_long shadow);
fl_str nemi_fdg_glsl_scaled_bytes(fl_str body, int64_t places);
fl_str nemi_fdg_gles_compute(fl_str source, bool mixed, int32_t buffers, int32_t textures, bool image);
uint64_t nemi_fdg_glsl_hash(fl_arr_u8 text);
void nemi_fdg_pages_clear(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes);
Allocation nemi_fdg_pages_reserve(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int32_t level, int32_t x, int32_t y, int32_t layer, bool pin);
bool nemi_fdg_pages_complete(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int32_t level, int32_t x, int32_t y, int32_t layer, int32_t slot, int64_t generation, bool ok);
bool nemi_fdg_pages_mark(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int32_t level, int32_t x, int32_t y, int32_t layer, int32_t what);
int32_t nemi_fdg_pages_resolve(fl_arr_PageSlot slots, fl_arr_int index, int32_t level, int32_t x, int32_t y, int32_t layer);
int32_t nemi_fdg_pages_resolve_up(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, int32_t level, int32_t x, int32_t y, int32_t layer);
int32_t nemi_fdg_pages_changes(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int64_t revision, int32_t most);
int64_t nemi_fdg_pages_table(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, fl_arr_int cells, fl_arr_bool dirty, int32_t width, int32_t height, int32_t selectors, int64_t since);
int64_t nemi_fdg_page_mip_bytes(int32_t side, int32_t levels);
void nemi_fdg_page_mips(fl_arr_u8 a0, int32_t side, int32_t levels, bool srgb);
fl_arr_Request nemi_fdg_prefetch_plan(fl_arr_Region regions, int32_t tiles_x, int32_t tiles_y, int32_t levels, int32_t layers, int32_t most_regions, int32_t candidates, int32_t examined, int32_t requests, bool pin_coarsest, fl_fn_long__bool resident, fl_arr_long numbers);
fl_arr_Region nemi_fdg_feedback_decode(fl_arr_int texels, int32_t tiles_x, int32_t tiles_y, int32_t levels, int32_t layers, int32_t unique, int32_t most, fl_arr_long numbers);
int64_t nemi_fdg_feedback_page_at(double u, double v, int32_t level, int32_t layer, int32_t tiles_x, int32_t tiles_y, int32_t mode_u, int32_t mode_v);
fl_arr_Region nemi_fdg_prefetch_wrapped(fl_arr_Region regions, int32_t mode_u, int32_t mode_v, int32_t most);
int32_t nemi_fdg_residency_next(fl_arr_u8 states, int32_t levels, int32_t layers);
bool nemi_fdg_residency_whole(fl_arr_u8 states, int32_t level, int32_t layers);
int32_t nemi_fdg_residency_finest(fl_arr_u8 states, int32_t levels, int32_t layers);
fl_str nemi_fdg_page_store_pack(fl_str root, fl_arr_long a, fl_arr_long sizes, fl_arr_long limits, fl_fn_int__ptr image);
fl_str nemi_fdg_page_store_load(fl_str dir, fl_arr_long a, fl_arr_long limits);
fl_str nemi_fdg_page_store_check(fl_str manifest, fl_str dir, fl_arr_long a, fl_arr_long limits);
void nemi_fdg_compute_apply(fl_arr_ComputeTwin rows, fl_arr_ComputeSwitch log, fl_arr_long counts, int32_t at);
void nemi_fdg_compute_frame(fl_arr_ComputeTwin rows, fl_arr_ComputeSwitch log, fl_arr_long counts, fl_arr_ComputeStats seen, fl_arr_ComputeStats late, double cpu_ms, double gpu_ms, bool throttled);
void nemi_fdg_compute_averages(fl_arr_ComputeStats seen, fl_arr_bool ran, fl_arr_f64 all, fl_arr_f32 sums);
void nemi_fdg_compute_add(fl_arr_ComputeStats sum, fl_arr_ComputeStats one);
int32_t nemi_fdg_gpu_sort(void *door, fl_arr_u32 kernels, int32_t a, int32_t b, int32_t scratch, int64_t count, int32_t bits, int64_t most);
SortPlan nemi_fdg_gpu_sort_plan(int64_t count, int64_t most, fl_arr_int starts, fl_arr_int sizes);
fl_str nemi_fdg_gpu_calls(void *door, void *kernel);
int64_t nemi_fdg_gpu_picture(void *door, int32_t size);
int64_t nemi_fdg_gpu_read(void *door, int64_t ticket, fl_arr_u32 to);
int32_t nemi_fdg_gpu_steps(void *door, fl_arr_long rows);
int64_t nemi_fdg_gpu_draws(void *door, int32_t n);
bool nemi_fdg_gpu_reserve(fl_arr_long s, int64_t bytes, int64_t most);
bool nemi_fdg_gpu_retire(fl_arr_long s, fl_arr_long held, int64_t bytes, int64_t fence);
void nemi_fdg_gpu_collect(fl_arr_long s, fl_arr_long held, int64_t done);
int32_t nemi_fdg_gpu_background(fl_arr_long s, int64_t frame, int64_t fence, int64_t done, int64_t work, int64_t bytes);
int32_t nemi_fdg_gpu_picture_work(fl_arr_long s, int64_t frame, int64_t fence, int64_t done, int64_t items, int64_t slots, int64_t nodes, int64_t pairs);
int64_t nemi_fdg_times_subscribe(fl_arr_long h);
void nemi_fdg_times_unsubscribe(fl_arr_long h, fl_arr_FrameTag tags, fl_arr_GpuTime times, int64_t client);
void nemi_fdg_times_cancel(fl_arr_long h, fl_arr_FrameTag tags, int64_t client, int64_t tag);
int64_t nemi_fdg_times_ask(fl_arr_long h, fl_arr_FrameTag tags, int64_t client, int64_t tag);
void nemi_fdg_times_arrive(fl_arr_long h, fl_arr_FrameTag tags, fl_arr_GpuTime times, int64_t raw, double ms, bool valid);
int32_t nemi_fdg_times_take(fl_arr_long h, fl_arr_GpuTime times, fl_arr_GpuTime to, int64_t client);
int64_t nemi_fdg_scope_begin(fl_arr_long h, fl_arr_ScopeTag parts, int64_t fence);
void nemi_fdg_scope_drop(fl_arr_long h, fl_arr_ScopeTag parts, int64_t raw);
void nemi_fdg_scope_arrive(fl_arr_long h, fl_arr_ScopeTag parts, fl_arr_GpuTime old, int64_t raw, double ms, bool valid);
void nemi_fdg_scope_expire(fl_arr_long h, fl_arr_ScopeTag parts, int64_t done);
bool nemi_fdg_scope_take(fl_arr_long h, fl_arr_ScopeTag parts, fl_arr_GpuTime to, int64_t raw);
int32_t nemi_fdg_scope_old(fl_arr_long h, fl_arr_GpuTime old, fl_arr_GpuTime to);
static inline Allocation fl_out_Allocation(S_virtual_pages_Allocation v) { Allocation r; memcpy(&r, &v, sizeof r); return r; }
static inline SortPlan fl_out_SortPlan(S_gpu_sort_SortPlan v) { SortPlan r; memcpy(&r, &v, sizeof r); return r; }
static uint8_t fl_tramp_aaecaf39(void *self, int64_t b0) {
	bool r = ((bool (*)(void *, int64_t))((void **)self)[1])(((void **)self)[2], (int64_t)(b0));
	return (uint8_t)((r) != 0);
}
static void * fl_tramp_285edf99(void *self, int32_t b0) {
	void * r = ((void * (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (void *)(r);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_glsl_translated(fl_str fl_a0, fl_str fl_a1, bool fl_a2, fl_arr_long fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_str * x = f_glsl_translated(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_glsl_scaled_bytes(fl_str fl_a0, int64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int64_t q1 = (int64_t)(fl_a1);
		tn_str * x = f_glsl_scaled_bytes(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_gles_compute(fl_str fl_a0, bool fl_a1, int32_t fl_a2, int32_t fl_a3, bool fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		tn_str * x = f_gles_compute_text(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) uint64_t nemi_fdg_glsl_hash(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		uint64_t x = f_glsl_hash(q0);
		tn_lib_ok();
		uint64_t r = (uint64_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	uint64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_pages_clear(fl_arr_long fl_a0, fl_arr_PageSlot fl_a1, fl_arr_int fl_a2, fl_arr_long fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		f_pages_clear(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) Allocation nemi_fdg_pages_reserve(fl_arr_long fl_a0, fl_arr_PageSlot fl_a1, fl_arr_int fl_a2, fl_arr_long fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, int32_t fl_a7, bool fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		S_virtual_pages_Allocation x = f_pages_reserve(q0, q1, q2, q3, q4, q5, q6, q7, q8);
		tn_lib_ok();
		Allocation r = fl_out_Allocation(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	Allocation r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_pages_complete(fl_arr_long fl_a0, fl_arr_PageSlot fl_a1, fl_arr_int fl_a2, fl_arr_long fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, int32_t fl_a7, int32_t fl_a8, int64_t fl_a9, bool fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		int64_t q9 = (int64_t)(fl_a9);
		uint8_t q10 = (uint8_t)((fl_a10) != 0);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		uint8_t x = f_pages_complete(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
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
__attribute__((visibility("default"))) bool nemi_fdg_pages_mark(fl_arr_long fl_a0, fl_arr_PageSlot fl_a1, fl_arr_int fl_a2, fl_arr_long fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, int32_t fl_a7, int32_t fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		uint8_t x = f_pages_mark(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_pages_resolve(fl_arr_PageSlot fl_a0, fl_arr_int fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		int32_t x = f_pages_resolve(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_pages_resolve_up(fl_arr_long fl_a0, fl_arr_PageSlot fl_a1, fl_arr_int fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		int32_t x = f_pages_resolve_up(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_pages_changes(fl_arr_long fl_a0, fl_arr_PageSlot fl_a1, fl_arr_int fl_a2, fl_arr_long fl_a3, int64_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q4 = (int64_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		int32_t x = f_pages_changes(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_pages_table(fl_arr_long fl_a0, fl_arr_PageSlot fl_a1, fl_arr_int fl_a2, fl_arr_long fl_a3, fl_arr_int fl_a4, fl_arr_bool fl_a5, int32_t fl_a6, int32_t fl_a7, int32_t fl_a8, int64_t fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		int64_t q9 = (int64_t)(fl_a9);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_virtual_pages_PageSlot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(bool));
		int64_t x = f_pages_table(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_page_mip_bytes(int32_t fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int64_t x = f_page_mip_bytes(q0, q1);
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
__attribute__((visibility("default"))) void nemi_fdg_page_mips(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		f_page_mips_build(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_Request nemi_fdg_prefetch_plan(fl_arr_Region fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, int32_t fl_a7, int32_t fl_a8, bool fl_a9, fl_fn_long__bool fl_a10, fl_arr_long fl_a11) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		uint8_t q9 = (uint8_t)((fl_a9) != 0);
		void * q10 = tn_lib_closure((void *)fl_tramp_aaecaf39, (void *)(fl_a10).fn, (fl_a10).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_virtual_prefetch_Region));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(int64_t));
		tn_arr * x = f_prefetch_plan(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		fl_arr_Request r = (fl_arr_Request){ (Request *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_Request r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_Region nemi_fdg_feedback_decode(fl_arr_int fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, fl_arr_long fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int64_t));
		tn_arr * x = f_feedback_decode(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		fl_arr_Region r = (fl_arr_Region){ (Region *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_Region r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_fdg_feedback_page_at(double fl_a0, double fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, int32_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		double q1 = (double)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int64_t x = f_feedback_page_at(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) fl_arr_Region nemi_fdg_prefetch_wrapped(fl_arr_Region fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_virtual_prefetch_Region));
		tn_arr * x = f_prefetch_wrapped(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_Region r = (fl_arr_Region){ (Region *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_Region r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_residency_next(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		int32_t x = f_residency_next(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_residency_whole(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		uint8_t x = f_residency_whole(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_residency_finest(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		int32_t x = f_residency_finest(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_page_store_pack(fl_str fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, fl_arr_long fl_a3, fl_fn_int__ptr fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		void * q4 = tn_lib_closure((void *)fl_tramp_285edf99, (void *)(fl_a4).fn, (fl_a4).ctx);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_str * x = f_page_store_pack(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_page_store_load(fl_str fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_str * x = f_page_store_load(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_page_store_check(fl_str fl_a0, fl_str fl_a1, fl_arr_long fl_a2, fl_arr_long fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_str * x = f_page_store_check(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_compute_apply(fl_arr_ComputeTwin fl_a0, fl_arr_ComputeSwitch fl_a1, fl_arr_long fl_a2, int32_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_compute_policy_ComputeTwin));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_compute_policy_ComputeSwitch));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		f_compute_apply(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_compute_frame(fl_arr_ComputeTwin fl_a0, fl_arr_ComputeSwitch fl_a1, fl_arr_long fl_a2, fl_arr_ComputeStats fl_a3, fl_arr_ComputeStats fl_a4, double fl_a5, double fl_a6, bool fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q5 = (double)(fl_a5);
		double q6 = (double)(fl_a6);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_compute_policy_ComputeTwin));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_compute_policy_ComputeSwitch));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_compute_policy_ComputeStats));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_compute_policy_ComputeStats));
		f_compute_frame(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_compute_averages(fl_arr_ComputeStats fl_a0, fl_arr_bool fl_a1, fl_arr_f64 fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_compute_policy_ComputeStats));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(bool));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		f_compute_averages(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_compute_add(fl_arr_ComputeStats fl_a0, fl_arr_ComputeStats fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_compute_policy_ComputeStats));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_compute_policy_ComputeStats));
		f_compute_add(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_gpu_sort(void *fl_a0, fl_arr_u32 fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int64_t fl_a5, int32_t fl_a6, int64_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int64_t q7 = (int64_t)(fl_a7);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		int32_t x = f_gpu_sort_pairs(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) SortPlan nemi_fdg_gpu_sort_plan(int64_t fl_a0, int64_t fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		S_gpu_sort_SortPlan x = f_gpu_sort_plan(q0, q1, q2, q3);
		tn_lib_ok();
		SortPlan r = fl_out_SortPlan(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SortPlan r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_gpu_calls(void *fl_a0, void *fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q1 = (void *)(fl_a1);
		tn_str * x = f_gpu_calls(q0, q1);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_gpu_picture(void *fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int64_t x = f_gpu_picture(q0, q1);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_gpu_read(void *fl_a0, int64_t fl_a1, fl_arr_u32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(uint32_t));
		int64_t x = f_gpu_read(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_gpu_steps(void *fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		int32_t x = f_gpu_steps(q0, q1);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_gpu_draws(void *fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int64_t x = f_gpu_draws(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_gpu_reserve(fl_arr_long fl_a0, int64_t fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t x = f_gpu_reserve(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_gpu_retire(fl_arr_long fl_a0, fl_arr_long fl_a1, int64_t fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		uint8_t x = f_gpu_retire(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_gpu_collect(fl_arr_long fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_gpu_collect(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_gpu_background(fl_arr_long fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3, int64_t fl_a4, int64_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_gpu_background(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_gpu_picture_work(fl_arr_long fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3, int64_t fl_a4, int64_t fl_a5, int64_t fl_a6, int64_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		int64_t q7 = (int64_t)(fl_a7);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_gpu_picture_work(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_times_subscribe(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int64_t x = f_times_subscribe(q0);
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
__attribute__((visibility("default"))) void nemi_fdg_times_unsubscribe(fl_arr_long fl_a0, fl_arr_FrameTag fl_a1, fl_arr_GpuTime fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_FrameTag));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_gpu_times_GpuTime));
		f_times_unsubscribe(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_times_cancel(fl_arr_long fl_a0, fl_arr_FrameTag fl_a1, int64_t fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_FrameTag));
		f_times_cancel(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_times_ask(fl_arr_long fl_a0, fl_arr_FrameTag fl_a1, int64_t fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_FrameTag));
		int64_t x = f_times_ask(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_times_arrive(fl_arr_long fl_a0, fl_arr_FrameTag fl_a1, fl_arr_GpuTime fl_a2, int64_t fl_a3, double fl_a4, bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		double q4 = (double)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_FrameTag));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_gpu_times_GpuTime));
		f_times_arrive(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_times_take(fl_arr_long fl_a0, fl_arr_GpuTime fl_a1, fl_arr_GpuTime fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_GpuTime));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_gpu_times_GpuTime));
		int32_t x = f_times_take(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_scope_begin(fl_arr_long fl_a0, fl_arr_ScopeTag fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_ScopeTag));
		int64_t x = f_scope_begin(q0, q1, q2);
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
__attribute__((visibility("default"))) void nemi_fdg_scope_drop(fl_arr_long fl_a0, fl_arr_ScopeTag fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_ScopeTag));
		f_scope_drop(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_scope_arrive(fl_arr_long fl_a0, fl_arr_ScopeTag fl_a1, fl_arr_GpuTime fl_a2, int64_t fl_a3, double fl_a4, bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		double q4 = (double)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_ScopeTag));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_gpu_times_GpuTime));
		f_scope_arrive_gfx(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_scope_expire(fl_arr_long fl_a0, fl_arr_ScopeTag fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_ScopeTag));
		f_scope_expire_gfx(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_scope_take(fl_arr_long fl_a0, fl_arr_ScopeTag fl_a1, fl_arr_GpuTime fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_ScopeTag));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_gpu_times_GpuTime));
		uint8_t x = f_scope_take_gfx(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_scope_old(fl_arr_long fl_a0, fl_arr_GpuTime fl_a1, fl_arr_GpuTime fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_gpu_times_GpuTime));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_gpu_times_GpuTime));
		int32_t x = f_scope_old(q0, q1, q2);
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
