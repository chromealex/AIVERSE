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
#else
struct S_gpu_rays_Icb { int32_t f0; int32_t f1; int32_t f2; tn_arr * f3; tn_arr * f4; int32_t f5; tn_arr * f6; };
struct S_gpu_trace_PassTime { double f1; double f2; tn_str * f0; };
struct S_gpu_trace_FramePasses { int64_t f0; double f1; int32_t f2; int32_t f3; tn_arr * f4; };
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_pow pow
#define x_ceil ceil
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static tn_str * f_glsl_translated(tn_str * v0, tn_str * v1, uint8_t v2, tn_arr * v3);
static tn_str * f_glsl_scaled_bytes(tn_str * v0, int64_t v1);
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
static void f_page_cut(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, int32_t v9);
static void f_page_halve(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5);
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
static void f__draws_gpu_check(S_gpu_Gpu * v0, tn_arr * v1);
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
static inline int32_t f__texel_page_archive(int32_t v0, int32_t v1, int32_t v2);
static void f_cut_page_archive(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, int32_t v9);
static void f_halve_page_archive(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5);
static inline int64_t f_chain_bytes(int32_t v0, int32_t v1);
static tn_arr * f__lights_page_mips(void);
static tn_arr * f__guesses_page_mips(tn_arr * v0);
static inline int32_t f__rounded_page_mips(double v0);
static inline int32_t f__nearest_page_mips(tn_arr * v0, tn_arr * v1, double v2);
static void f_build_page_mips(tn_arr * v0, int32_t v1, int32_t v2, uint8_t v3);
static void f__light_row(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7);
static void f__even_row(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline int32_t f__half_way(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8);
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
static inline int64_t f__write_row(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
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
struct c_mesh_reduce_274 { int64_t * p_5; tn_str * *o_5; };
static void w_mesh_reduce_261(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_274 *c = c_;
int64_t * p_5 = c->p_5; tn_str * *o_5 = c->o_5;
int64_t v5;
for (int64_t i_5 = lo; i_5 < hi; i_5++) {
v5 = p_5[i_5];
tn_str * t_6 = tn_str_int(v5);
o_5[i_5] = t_6;
}
}
struct c_mesh_reduce_275 { uint32_t * p_7; tn_str * *o_7; };
static void w_mesh_reduce_262(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_275 *c = c_;
uint32_t * p_7 = c->p_7; tn_str * *o_7 = c->o_7;
int64_t v5;
for (int64_t i_7 = lo; i_7 < hi; i_7++) {
v5 = p_7[i_7];
tn_str * t_8 = tn_str_int(v5);
o_7[i_7] = t_8;
}
}
struct c_mesh_reduce_276 { tn_u8 * p_9; tn_str * *o_9; };
static void w_mesh_reduce_263(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_276 *c = c_;
tn_u8 * p_9 = c->p_9; tn_str * *o_9 = c->o_9;
int32_t v8;
for (int64_t i_9 = lo; i_9 < hi; i_9++) {
v8 = p_9[i_9];
tn_str * t_10 = tn_str_int(v8);
o_9[i_9] = t_10;
}
}
struct c_mesh_reduce_277 { int64_t * p_11; tn_str * *o_11; };
static void w_mesh_reduce_264(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_277 *c = c_;
int64_t * p_11 = c->p_11; tn_str * *o_11 = c->o_11;
int64_t v7;
for (int64_t i_11 = lo; i_11 < hi; i_11++) {
v7 = p_11[i_11];
tn_str * t_12 = tn_str_int(v7);
o_11[i_11] = t_12;
}
}
struct c_mesh_reduce_278 { S_gpu_trace_PassTime * * p_13; tn_str * *o_13; };
static void w_mesh_reduce_265(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_278 *c = c_;
S_gpu_trace_PassTime * * p_13 = c->p_13; tn_str * *o_13 = c->o_13;
S_gpu_trace_PassTime * v3;
for (int64_t i_13 = lo; i_13 < hi; i_13++) {
v3 = p_13[i_13];
tn_str * t_14 = v3->f0;
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 32,0 } };
double t_16 = v3->f1;
_Alignas(8) char b_17[72];
tn_str * t_18 = tn_str_float_at(b_17, t_16);
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 32,0 } };
double t_20 = v3->f2;
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_float_at(b_21, t_20);
tn_str * t_23 = tn_concat_n((tn_str *[]){ t_14, ((tn_str *)&s_15), t_18, ((tn_str *)&s_19), t_22 }, 5);
o_13[i_13] = t_23;
}
}
struct c_mesh_reduce_279 { int64_t * p_24; tn_str * *o_24; };
static void w_mesh_reduce_266(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_279 *c = c_;
int64_t * p_24 = c->p_24; tn_str * *o_24 = c->o_24;
int64_t v5;
for (int64_t i_24 = lo; i_24 < hi; i_24++) {
v5 = p_24[i_24];
tn_str * t_25 = tn_str_int(v5);
o_24[i_24] = t_25;
}
}
struct c_mesh_reduce_280 { int64_t * p_26; tn_str * *o_26; };
static void w_mesh_reduce_267(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_280 *c = c_;
int64_t * p_26 = c->p_26; tn_str * *o_26 = c->o_26;
int64_t v6;
for (int64_t i_26 = lo; i_26 < hi; i_26++) {
v6 = p_26[i_26];
tn_str * t_27 = tn_str_int(v6);
o_26[i_26] = t_27;
}
}
struct c_mesh_reduce_281 { int64_t a_28; int32_t *o_28; int32_t v6; int32_t v10; int32_t v5; int32_t v1; int32_t v8; };
static void w_mesh_reduce_268(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_281 *c = c_;
int64_t a_28 = c->a_28; int32_t *o_28 = c->o_28;
int32_t v6 = c->v6;
int32_t v10 = c->v10;
int32_t v5 = c->v5;
int32_t v1 = c->v1;
int32_t v8 = c->v8;
int32_t v11;
for (int64_t i_28 = lo; i_28 < hi; i_28++) {
v11 = a_28 + i_28;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v6, v10, &t_29), 0)) tn_panic(217, 4781506581, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, v11, &t_30), 0)) tn_panic(217, 4781506581, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_sub_overflow(t_30, v5, &t_31), 0)) tn_panic(217, 4781506581, 0, 0);
int32_t t_32 = f__texel_page_archive(t_31, v1, v8);
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(t_32, 4, &t_33), 0)) tn_panic(217, 4781506581, 0, 0);
o_28[i_28] = t_33;
}
}
struct c_mesh_reduce_282 { int64_t a_34; double *o_34; };
static void w_mesh_reduce_269(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_282 *c = c_;
int64_t a_34 = c->a_34; double *o_34 = c->o_34;
int32_t v4;
for (int64_t i_34 = lo; i_34 < hi; i_34++) {
v4 = a_34 + i_34;
o_34[i_34] = (((double)v4) / (255.0));
}
}
struct c_mesh_reduce_283 { S_virtual_prefetch__Seen * p_35; int64_t *o_35; };
static void w_mesh_reduce_270(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_283 *c = c_;
S_virtual_prefetch__Seen * p_35 = c->p_35; int64_t *o_35 = c->o_35;
S_virtual_prefetch__Seen v8;
for (int64_t i_35 = lo; i_35 < hi; i_35++) {
v8 = p_35[i_35];
int32_t t_36 = v8.f0.f6;
int32_t t_37 = v8.f1;
o_35[i_35] = (((- ((int64_t)((int64_t)t_36))) * INT64_C(4096)) + ((int64_t)((int64_t)t_37)));
}
}
typedef struct { int64_t none; } c_mesh_reduce_284;
static inline uint8_t l_mesh_reduce_14(c_mesh_reduce_284 *c, S_virtual_prefetch__Candidate * v3, S_virtual_prefetch__Candidate * v4) {
uint8_t t_1 = f__before_virtual_prefetch(v3, v4);
uint8_t r = t_1;
return r;
}
TN_SORT_BY(s_mesh_reduce_14, S_virtual_prefetch__Candidate *, c_mesh_reduce_284, l_mesh_reduce_14)
typedef struct { int64_t none; } c_mesh_reduce_285;
static inline uint8_t l_mesh_reduce_15(c_mesh_reduce_285 *c, S_virtual_prefetch__Count * v12, S_virtual_prefetch__Count * v13) {
uint8_t t_1 = f__more_virtual_prefetch(v12, v13);
uint8_t r = t_1;
return r;
}
TN_SORT_BY(s_mesh_reduce_15, S_virtual_prefetch__Count *, c_mesh_reduce_285, l_mesh_reduce_15)
static tn_str * f_glsl_translated(tn_str * v0, tn_str * v1, uint8_t v2, tn_arr * v3) {
tn_str * t_1 = f_translated(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_glsl_scaled_bytes(tn_str * v0, int64_t v1) {
tn_str * t_1 = f_scaled_bytes(v0, v1);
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
tn_arr * t_1 = tn_arr_new(0, sizeof(S_virtual_prefetch_Region), 33319551109);
v4 = t_1;
uint8_t t_2 = f_wrapped_virtual_prefetch(v0, v1, v2, v3, v4);
if (t_2) {
return v4;
}
tn_arr * t_3 = tn_arr_new(1, sizeof(S_virtual_prefetch_Region), 33319551111);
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
static void f_page_cut(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, int32_t v9) {
f_cut_page_archive(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9);
}
static void f_page_halve(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5) {
f_halve_page_archive(v0, v1, v2, v3, v4, v5);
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
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
int64_t t_9 = INT64_C(0) * 2;
int64_t t_10 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6) && tn_fits_int(t_9, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1) && tn_fits(t_9, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1, l_8) && tn_fits_int(t_10, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1) && tn_fits(t_10, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1, l_8), 1, 1.0)) {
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
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1, 1.0)) {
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
int64_t l_7 = v0->len; void *d_7 = (void *)v0->d;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->d;
{
for (v3 = 0; v3 < t_6; v3++) { 
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_9), 0)) tn_panic(217, 90999619622, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 90999619622, t_10, l_7);
int32_t t_11 = (uint8_t)((char *)d_7)[t_10];
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619622, t_12, l_8);
int32_t t_13 = (uint8_t)((char *)d_8)[t_12];
if ((t_11 != t_13)) {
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
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 3773, 90999619629);
v2 = t_1;
v3 = 0;
tn_str * t_2 = v0;
tn_str * t_3 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
int64_t att_2 = 0;
for (;;) { tn_release(m_4); tn_del_round(dr_5);
tn_str *pt_2 = tn_split_next(t_2, t_3, &att_2, 90999619631);
if (!pt_2) break;
v4 = pt_2;
int32_t t_6 = v4->len;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v3, t_6, &t_7), 0)) tn_panic(217, 90999619632, 0, 0);
v3 = t_7;
int32_t t_8 = v1->len;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, t_8, &t_9), 0)) tn_panic(217, 90999619633, 0, 0);
v5 = t_9;
int32_t t_10 = v0->len;
uint8_t t_11 = (v5 <= t_10);
if (t_11) {
uint8_t t_12 = (v3 > 0);
if (t_12) {
int64_t t_13 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619634, t_13, v0->len);
int32_t t_14 = (uint8_t)v0->d[t_13];
uint8_t t_15 = f__name_glsl_text(t_14);
t_12 = t_15;
}
uint8_t t_16 = t_12;
if (!t_16) {
int32_t t_17 = v0->len;
uint8_t t_18 = (v5 < t_17);
if (t_18) {
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619634, t_19, v0->len);
int32_t t_20 = (uint8_t)v0->d[t_19];
uint8_t t_21 = f__name_glsl_text(t_20);
t_18 = t_21;
}
t_16 = t_18;
}
t_11 = (!t_16);
}
if (t_11) {
tn_del_alive(v2, 0, 90999619634);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((int32_t *)v2->p)[v2->len++] = v3;
}
v3 = v5;
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
return v2;
}
static inline int32_t f__byte_glsl_text(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->d;
{
for (v3 = v1; v3 < t_2; v3++) { 
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 90999619642, t_4, l_3);
int32_t t_5 = (uint8_t)((char *)d_3)[t_4];
if ((t_5 == v2)) {
return v3;
}
}

}

return (-1);
}
static inline tn_str * f__blanks(int32_t v0) {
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
int64_t dr_6 = tn_del_in();
int64_t att_2 = 0;
for (;;) { tn_release(m_5); tn_del_round(dr_6);
tn_str *pt_2 = tn_split_next(t_2, t_4, &att_2, 90999619658);
if (!pt_2) break;
v4 = pt_2;
int32_t t_7 = v4->len;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 90999619659, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, t_8, &t_9), 0)) tn_panic(217, 90999619659, 0, 0);
v3 = t_9;
uint8_t t_10 = (v3 < v2);
if (!t_10) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 90999619660, 0, 0);
int32_t t_12 = v0->len;
t_10 = (t_11 >= t_12);
}
uint8_t t_13 = t_10;
if (!t_13) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_14), 0)) tn_panic(217, 90999619660, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619660, t_15, v0->len);
int32_t t_16 = (uint8_t)v0->d[t_15];
uint8_t t_17 = (t_16 != 47);
if (t_17) {
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_18), 0)) tn_panic(217, 90999619660, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619660, t_19, v0->len);
int32_t t_20 = (uint8_t)v0->d[t_19];
t_17 = (t_20 != 42);
}
t_13 = t_17;
}
if (t_13) {
continue;
}
tn_str * t_21 = tn_slice(v0, v2, (int64_t)v3, 90999619661);
v1 = tn_append_in(v1, own1, t_21, &sv0); own1 = 1;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_22), 0)) tn_panic(217, 90999619662, 0, 0);
v2 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_23), 0)) tn_panic(217, 90999619663, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619663, t_24, v0->len);
int32_t t_25 = (uint8_t)v0->d[t_24];
if ((t_25 == 47)) {
for (;;) { 
int32_t t_26 = v0->len;
uint8_t t_27 = (v2 < t_26);
if (t_27) {
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 90999619664, t_28, v0->len);
int32_t t_29 = (uint8_t)v0->d[t_28];
t_27 = (t_29 != 10);
}
if (!t_27) break;
v2 = (v2 + 1);
}


tn_str * t_30 = f__blanks((v2 - v3));
v1 = tn_append_in(v1, own1, t_30, &sv0); own1 = 1;
continue;
}
v5 = v3;
int64_t l_31 = v0->len; void *d_31 = (void *)v0->d;
tn_side sv1; tn_side_enter(&sv1);
char *m_32 = tn_mark();
int64_t dr_33 = tn_del_in();
for (;;) { tn_release(m_32); tn_del_round(dr_33);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_34), 0)) tn_panic(217, 90999619669, 0, 0);
int32_t t_35 = v0->len;
uint8_t t_36 = (t_34 < t_35);
if (t_36) {
int64_t t_37 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_31, 0)) tn_panic(1, 90999619669, t_37, l_31);
int32_t t_38 = (uint8_t)((char *)d_31)[t_37];
uint8_t t_39 = (t_38 == 42);
if (t_39) {
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_40), 0)) tn_panic(217, 90999619669, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_31, 0)) tn_panic(1, 90999619669, t_41, l_31);
int32_t t_42 = (uint8_t)((char *)d_31)[t_41];
t_39 = (t_42 == 47);
}
t_36 = (!t_39);
}
if (!t_36) break;
int64_t t_43 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 90999619670, t_43, l_31);
int32_t t_44 = (uint8_t)((char *)d_31)[t_43];
if ((t_44 == 10)) {
tn_str * t_45 = f__blanks((v2 - v5));
v1 = tn_append_in(v1, own1, t_45, &sv0); own1 = 1;
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 10,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_46), &sv0); own1 = 1;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_47), 0)) tn_panic(217, 90999619673, 0, 0);
v5 = t_47;
}
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_48), 0)) tn_panic(217, 90999619675, 0, 0);
v2 = t_48;
}
tn_release(m_32); tn_del_round(dr_33);
tn_side_exit(&sv1); tn_del_out(dr_33);
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_49), 0)) tn_panic(217, 90999619677, 0, 0);
int32_t t_50 = v0->len;
if ((t_49 < t_50)) {
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_51), 0)) tn_panic(217, 90999619677, 0, 0);
v2 = t_51;
}
tn_str * t_52 = f__blanks((v2 - v5));
v1 = tn_append_in(v1, own1, t_52, &sv0); own1 = 1;
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
tn_str * t_53 = tn_slice(v0, v2, INT64_MAX, 90999619680);
v1 = tn_append(v1, own1, t_53); own1 = 1;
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
int64_t l_8 = v0->len; void *d_8 = (void *)v0->d;
{
for (v5 = t_6; v5 < t_7; v5++) { 
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619703, t_9, l_8);
int32_t t_10 = (uint8_t)((char *)d_8)[t_9];
uint8_t t_11 = (t_10 < 48);
if (!t_11) {
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619703, t_12, l_8);
int32_t t_13 = (uint8_t)((char *)d_8)[t_12];
t_11 = (t_13 > 57);
}
if (t_11) {
return (-1);
}
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v4, 10, &t_14), 0)) tn_panic(217, 90999619704, 0, 0);
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619704, t_15, l_8);
int32_t t_16 = (uint8_t)((char *)d_8)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_14, t_16, &t_17), 0)) tn_panic(217, 90999619704, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(t_17, 48, &t_18), 0)) tn_panic(217, 90999619704, 0, 0);
int32_t t_19 = 1000000 < t_18 ? 1000000 : t_18;
v4 = t_19;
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
int64_t dr_6 = tn_del_in();
int64_t att_2 = 0;
for (;;) { tn_release(m_5); tn_del_round(dr_6);
tn_str *pt_2 = tn_split_next(t_2, t_4, &att_2, 90999619712);
if (!pt_2) break;
v2 = pt_2;
int32_t t_7 = f__skip_glsl_text(v2, 0);
v3 = t_7;
int32_t t_8 = v2->len;
int32_t t_9 = f__back_glsl_text(v2, t_8);
v4 = t_9;
uint8_t t_10 = (v3 >= v4);
if (!t_10) {
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 98,105,110,100,105,110,103,0 } };
uint8_t t_12 = f__is_glsl_text(v2, v3, ((tn_str *)&s_11));
t_10 = t_12;
}
uint8_t t_13 = t_10;
if (!t_13) {
static const struct { int32_t len; char d[4]; } s_14 = { 3, { 115,101,116,0 } };
uint8_t t_15 = f__is_glsl_text(v2, v3, ((tn_str *)&s_14));
t_13 = t_15;
}
if (t_13) {
continue;
}
if (1) {
if (v5) {
static const struct { int32_t len; char d[3]; } s_16 = { 2, { 44,32,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_16), &sv0); own1 = 1;
}
tn_str * t_17 = tn_slice(v2, v3, (int64_t)v4, 90999619716);
v1 = tn_append_in(v1, own1, t_17, &sv0); own1 = 1;
v5 = 1;
}
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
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
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { tn_release(m_7); tn_del_round(dr_8);
v4 = ((int32_t *)t_4->p)[it_4];
S_glsl_text__Declared t_9 = f__declared(v0, v4);
v5 = t_9;
uint8_t t_10 = (v4 < v3);
if (!t_10) {
int32_t t_11 = v5.f0;
int32_t t_12 = v5.f1;
tn_str * t_13 = tn_slice(v0, t_11, (int64_t)t_12, 90999619745);
static const struct { int32_t len; char d[8]; } s_14 = { 7, { 115,97,109,112,108,101,114,0 } };
uint8_t t_15 = tn_find(t_13, ((tn_str *)&s_14)) >= 0;
t_10 = (!t_15);
}
if (t_10) {
continue;
}
int32_t t_16 = v5.f1;
int32_t t_17 = f__byte_glsl_text(v0, t_16, 59);
v3 = t_17;
if ((v3 < 0)) {
break;
}
int32_t t_18 = v5.f1;
int32_t t_19 = v3;
{
for (v6 = t_18; v6 < t_19; v6++) { 
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_6, 0)) tn_panic(1, 90999619749, t_20, l_6);
int32_t t_21 = (uint8_t)((char *)d_6)[t_20];
if ((t_21 != 44)) {
continue;
}
tn_str * t_22 = tn_slice(v0, v2, (int64_t)v6, 90999619750);
v1 = tn_append_in(v1, own1, t_22, &sv0); own1 = 1;
static const struct { int32_t len; char d[3]; } s_23 = { 2, { 59,32,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_23), &sv0); own1 = 1;
int32_t t_24 = v5.f1;
tn_str * t_25 = tn_slice(v0, v4, (int64_t)t_24, 90999619752);
v1 = tn_append_in(v1, own1, t_25, &sv0); own1 = 1;
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 32,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_26), &sv0); own1 = 1;
v2 = (v6 + 1);
}

}

}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
if ((v2 == 0)) {
return v0;
}
tn_str * t_27 = tn_slice(v0, v2, INT64_MAX, 90999619758);
v1 = tn_append(v1, own1, t_27); own1 = 1;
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
tn_arr * t_2 = tn_del_arr_new(0, 2, 4, 3773, 90999619780);
((int32_t *)t_2->p)[0] = 0;
((int32_t *)t_2->p)[1] = 0;
v4 = t_2;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 117,110,105,102,111,114,109,0 } };
tn_arr * t_4 = f__places_glsl_text(v0, ((tn_str *)&s_3));
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->p;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->d;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
for (int64_t it_5 = 0; it_5 < t_6; it_5++) { tn_release(m_10); tn_del_round(dr_11);
v5 = ((int32_t *)t_5->p)[it_5];
S_glsl_text__Declared t_12 = f__declared(v0, v5);
v6 = t_12;
int32_t t_13 = v6.f0;
int32_t t_14 = v6.f1;
if ((t_13 == t_14)) {
continue;
}
int32_t t_15 = v6.f1;
int32_t t_16 = f__skip_glsl_text(v0, t_15);
v7 = t_16;
int32_t t_17 = v6.f0;
int32_t t_18 = v6.f1;
tn_str * t_19 = tn_slice(v0, t_17, (int64_t)t_18, 90999619785);
static const struct { int32_t len; char d[8]; } s_20 = { 7, { 115,97,109,112,108,101,114,0 } };
uint8_t t_21 = tn_find(t_19, ((tn_str *)&s_20)) >= 0;
v8 = t_21;
uint8_t t_22 = (!v8);
if (t_22) {
int32_t t_23 = v0->len;
t_22 = (v7 < t_23);
}
uint8_t t_24 = t_22;
if (t_24) {
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_9, 0)) tn_panic(1, 90999619786, t_25, l_9);
int32_t t_26 = (uint8_t)((char *)d_9)[t_25];
t_24 = (t_26 == 123);
}
v9 = t_24;
v10 = 0;
if (v8) {
int32_t t_27 = f__name_end(v0, v7);
static const struct { int32_t len; char d[4]; } s_28 = { 3, { 116,101,120,0 } };
int32_t t_29 = f__slot_glsl_text(v0, v7, t_27, ((tn_str *)&s_28));
v11 = t_29;
int32_t t_30;
uint8_t t_31 = (v11 >= 0);
if (t_31) {
t_31 = (v11 < 32);
}
uint8_t t_32 = t_31;
switch (t_32) {
case INT64_C(1):
{
t_30 = v11;
break;
}
default: {
t_30 = 0;
break;
}
}
v12 = t_30;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(8, v12, &t_33), 0)) tn_panic(217, 90999619791, 0, 0);
v10 = t_33;
int32_t t_34 = v6.f0;
int32_t t_35 = v6.f1;
tn_str * t_36 = tn_slice(v0, t_34, (int64_t)t_35, 90999619792);
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 83,104,97,100,111,119,0 } };
uint8_t t_38 = tn_find(t_36, ((tn_str *)&s_37)) >= 0;
if (t_38) {
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_7, 0)) tn_panic(1, 90999619792, t_39, l_7);
int64_t t_40 = ((int64_t *)d_7)[t_39];
((int64_t *)d_7)[t_39] = (t_40 | ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v12 & 63))));
}
} else {
if (v9) {
int32_t t_41 = v6.f0;
int32_t t_42 = v6.f1;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 85,0 } };
int32_t t_44 = f__slot_glsl_text(v0, t_41, t_42, ((tn_str *)&s_43));
v13 = t_44;
int32_t t_45;
uint8_t t_46 = (v13 >= 0);
if (t_46) {
t_46 = (v13 < 8);
}
uint8_t t_47 = t_46;
switch (t_47) {
case INT64_C(1):
{
t_45 = v13;
break;
}
default: {
t_45 = (8 - 1);
break;
}
}
v10 = t_45;
} else {
continue;
}
}
int32_t t_48 = f__layout_before(v0, v5, v4);
v14 = t_48;
int32_t t_49;
uint8_t t_50 = (v14 < v3);
switch (t_50) {
case INT64_C(1):
{
t_49 = (-1);
break;
}
default: {
t_49 = v14;
break;
}
}
v15 = t_49;
tn_str * t_51;
uint8_t t_52 = (v15 < 0);
switch (t_52) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_53 = { 0, { 0 } };
t_51 = ((tn_str *)&s_53);
break;
}
default: {
int64_t t_54 = (int64_t)0;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619799, t_54, l_8);
int32_t t_55 = ((int32_t *)d_8)[t_54];
int64_t t_56 = (int64_t)1;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619799, t_56, l_8);
int32_t t_57 = ((int32_t *)d_8)[t_56];
tn_str * t_58 = tn_slice(v0, t_55, (int64_t)t_57, 90999619799);
tn_str * t_59 = f__qualifiers(t_58);
t_51 = t_59;
break;
}
}
v16 = t_51;
uint8_t t_60 = v9;
if (t_60) {
static const struct { int32_t len; char d[7]; } s_61 = { 6, { 115,116,100,49,52,48,0 } };
uint8_t t_62 = tn_find(v16, ((tn_str *)&s_61)) >= 0;
t_60 = (!t_62);
}
uint8_t t_63 = t_60;
if (t_63) {
static const struct { int32_t len; char d[7]; } s_64 = { 6, { 115,116,100,52,51,48,0 } };
uint8_t t_65 = tn_find(v16, ((tn_str *)&s_64)) >= 0;
t_63 = (!t_65);
}
if (t_63) {
tn_str * t_66;
static const struct { int32_t len; char d[1]; } s_67 = { 0, { 0 } };
uint8_t t_68 = ((uint8_t)tn_streq(v16, ((tn_str *)&s_67)));
switch (t_68) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_69 = { 6, { 115,116,100,49,52,48,0 } };
t_66 = ((tn_str *)&s_69);
break;
}
default: {
static const struct { int32_t len; char d[9]; } s_70 = { 8, { 115,116,100,49,52,48,44,32,0 } };
tn_str * t_71 = tn_concat(((tn_str *)&s_70), v16);
t_66 = t_71;
break;
}
}
v16 = t_66;
}
int32_t t_72;
uint8_t t_73 = (v15 < 0);
switch (t_73) {
case INT64_C(1):
{
t_72 = v5;
break;
}
default: {
t_72 = v15;
break;
}
}
tn_str * t_74 = tn_slice(v0, v3, (int64_t)t_72, 90999619803);
v2 = tn_append_in(v2, own2, t_74, &sv0); own2 = 1;
static const struct { int32_t len; char d[8]; } s_75 = { 7, { 108,97,121,111,117,116,40,0 } };
v2 = tn_append_in(v2, own2, ((tn_str *)&s_75), &sv0); own2 = 1;
static const struct { int32_t len; char d[1]; } s_76 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v16, ((tn_str *)&s_76)))) {
static const struct { int32_t len; char d[3]; } s_77 = { 2, { 44,32,0 } };
v2 = tn_append_in(v2, own2, v16, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_77), &sv0); own2 = 1;
}
static const struct { int32_t len; char d[20]; } s_78 = { 19, { 115,101,116,32,61,32,48,44,32,98,105,110,100,105,110,103,32,61,32,0 } };
_Alignas(8) char b_79[72];
tn_str * t_80 = tn_str_int_at(b_79, v10);
static const struct { int32_t len; char d[3]; } s_81 = { 2, { 41,32,0 } };
v2 = tn_append_in(v2, own2, ((tn_str *)&s_78), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_80, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_81), &sv0); own2 = 1;
v3 = v5;
}
tn_release(m_10); tn_del_round(dr_11);
tn_side_exit(&sv0); tn_del_out(dr_11);
tn_str * t_82 = tn_slice(v0, v3, INT64_MAX, 90999619809);
v2 = tn_append(v2, own2, t_82); own2 = 1;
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
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { 
v4 = ((int32_t *)t_4->p)[it_4];
int32_t t_7 = f__back_glsl_text(v0, v4);
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 4, &t_8), 0)) tn_panic(217, 90999619818, 0, 0);
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 118,111,105,100,0 } };
uint8_t t_10 = f__is_glsl_text(v0, t_8, ((tn_str *)&s_9));
if (t_10) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_11), 0)) tn_panic(217, 90999619819, 0, 0);
int32_t t_12 = f__skip_glsl_text(v0, t_11);
v5 = t_12;
int32_t t_13 = v0->len;
uint8_t t_14 = (v5 < t_13);
if (t_14) {
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 90999619820, t_15, l_6);
int32_t t_16 = (uint8_t)((char *)d_6)[t_15];
t_14 = (t_16 == 40);
}
if (t_14) {
tn_str * t_17 = tn_slice(v0, v3, (int64_t)v4, 90999619821);
v2 = tn_append(v2, own2, t_17); own2 = 1;
v2 = tn_append(v2, own2, v1); own2 = 1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_18), 0)) tn_panic(217, 90999619823, 0, 0);
v3 = t_18;
}
}
}


if ((v3 == 0)) {
return v0;
}
tn_str * t_19 = tn_slice(v0, v3, INT64_MAX, 90999619828);
v2 = tn_append(v2, own2, t_19); own2 = 1;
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
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
v1 = ((tn_str *)&s_2);
own1 = 0;
tn_str * t_3 = v0;
int32_t t_4 = t_3->len;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v2 = (uint8_t)t_3->d[it_3];
uint8_t t_5 = f__blank_glsl_text(v2);
if ((!t_5)) {
tn_str * t_6 = tn_chr(v2, 90999619854);
v1 = tn_append(v1, own1, t_6); own1 = 1;
}
}


static const struct { int32_t len; char d[10]; } s_7 = { 9, { 108,111,99,97,116,105,111,110,61,0 } };
uint8_t t_8 = tn_starts(v1, ((tn_str *)&s_7));
if ((!t_8)) {
int32_t t_9 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_9;
}
v3 = 0;
int32_t t_10 = v1->len;
int32_t t_11 = t_10;
int64_t l_12 = v1->len; void *d_12 = (void *)v1->d;
{
for (v4 = 9; v4 < t_11; v4++) { 
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_12, 0)) tn_panic(1, 90999619859, t_13, l_12);
int32_t t_14 = (uint8_t)((char *)d_12)[t_13];
uint8_t t_15 = (t_14 < 48);
if (!t_15) {
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_12, 0)) tn_panic(1, 90999619859, t_16, l_12);
int32_t t_17 = (uint8_t)((char *)d_12)[t_16];
t_15 = (t_17 > 57);
}
if (t_15) {
break;
}
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_18), 0)) tn_panic(217, 90999619860, 0, 0);
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_12, 0)) tn_panic(1, 90999619860, t_19, l_12);
int32_t t_20 = (uint8_t)((char *)d_12)[t_19];
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_18, t_20, &t_21), 0)) tn_panic(217, 90999619860, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(t_21, 48, &t_22), 0)) tn_panic(217, 90999619860, 0, 0);
int32_t t_23 = 1000 < t_22 ? 1000 : t_22;
v3 = t_23;
}

}

int32_t t_24 = v3;
tn_release(mark); tn_del_out(dr_1); return t_24;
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
int64_t l_8 = v2->len; void *d_8 = (void *)v2->d;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
for (int64_t it_6 = 0; it_6 < t_7; it_6++) { tn_release(m_9); tn_del_round(dr_10);
v7 = ((int32_t *)t_6->p)[it_6];
if ((v7 < v5)) {
continue;
}
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v7, 6, &t_11), 0)) tn_panic(217, 90999619876, 0, 0);
int32_t t_12 = f__skip_glsl_text(v2, t_11);
v8 = t_12;
int32_t t_13 = v2->len;
uint8_t t_14 = (v8 >= t_13);
if (!t_14) {
int64_t t_15 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619877, t_15, l_8);
int32_t t_16 = (uint8_t)((char *)d_8)[t_15];
t_14 = (t_16 != 40);
}
if (t_14) {
continue;
}
int32_t t_17 = f__byte_glsl_text(v2, v8, 41);
v9 = t_17;
if ((v9 < 0)) {
continue;
}
tn_str * t_18 = tn_slice(v2, (v8 + 1), (int64_t)v9, 90999619880);
int32_t t_19 = f__location(t_18);
v10 = t_19;
uint8_t t_20 = (v10 < 0);
if (!t_20) {
t_20 = (v10 > 31);
}
uint8_t t_21 = t_20;
if (!t_21) {
t_21 = ((v1 & ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v10 & 63)))) == INT64_C(0));
}
if (t_21) {
continue;
}
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_22), 0)) tn_panic(217, 90999619882, 0, 0);
int32_t t_23 = f__skip_glsl_text(v2, t_22);
v11 = t_23;
int32_t t_24 = f__name_end(v2, v11);
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(t_24, v11, &t_25), 0)) tn_panic(217, 90999619883, 0, 0);
uint8_t t_26 = (t_25 != 2);
if (!t_26) {
static const struct { int32_t len; char d[3]; } s_27 = { 2, { 105,110,0 } };
uint8_t t_28 = f__is_glsl_text(v2, v11, ((tn_str *)&s_27));
t_26 = (!t_28);
}
if (t_26) {
continue;
}
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_29), 0)) tn_panic(217, 90999619884, 0, 0);
int32_t t_30 = f__skip_glsl_text(v2, t_29);
v12 = t_30;
int32_t t_31 = f__name_end(v2, v12);
int32_t t_32; if (__builtin_expect(__builtin_sub_overflow(t_31, v12, &t_32), 0)) tn_panic(217, 90999619885, 0, 0);
uint8_t t_33 = (t_32 != 4);
if (!t_33) {
static const struct { int32_t len; char d[5]; } s_34 = { 4, { 118,101,99,52,0 } };
uint8_t t_35 = f__is_glsl_text(v2, v12, ((tn_str *)&s_34));
t_33 = (!t_35);
}
if (t_33) {
continue;
}
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v12, 4, &t_36), 0)) tn_panic(217, 90999619886, 0, 0);
int32_t t_37 = f__skip_glsl_text(v2, t_36);
v13 = t_37;
int32_t t_38 = f__name_end(v2, v13);
v14 = t_38;
int32_t t_39 = f__skip_glsl_text(v2, v14);
v15 = t_39;
uint8_t t_40 = (v13 == v14);
if (!t_40) {
int32_t t_41 = v2->len;
t_40 = (v15 >= t_41);
}
uint8_t t_42 = t_40;
if (!t_42) {
int64_t t_43 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_8, 0)) tn_panic(1, 90999619889, t_43, l_8);
int32_t t_44 = (uint8_t)((char *)d_8)[t_43];
t_42 = (t_44 != 59);
}
if (t_42) {
continue;
}
tn_str * t_45 = tn_slice(v2, v13, (int64_t)v14, 90999619890);
v16 = t_45;
static const struct { int32_t len; char d[16]; } s_46 = { 15, { 78,69,77,73,95,85,66,52,95,83,67,65,76,69,95,0 } };
_Alignas(8) char b_47[72];
tn_str * t_48 = tn_str_int_at(b_47, v10);
tn_str * t_49 = tn_concat(((tn_str *)&s_46), t_48);
v17 = t_49;
tn_str * t_50 = tn_slice(v2, v5, (int64_t)v7, 90999619892);
v3 = tn_append_in(v3, own3, t_50, &sv0); own3 = 1;
static const struct { int32_t len; char d[19]; } s_51 = { 18, { 108,97,121,111,117,116,40,108,111,99,97,116,105,111,110,32,61,32,0 } };
_Alignas(8) char b_52[72];
tn_str * t_53 = tn_str_int_at(b_52, v10);
static const struct { int32_t len; char d[11]; } s_54 = { 10, { 41,32,105,110,32,118,101,99,52,32,0 } };
static const struct { int32_t len; char d[19]; } s_55 = { 18, { 95,110,101,109,105,95,117,110,111,114,109,59,10,118,101,99,52,32,0 } };
static const struct { int32_t len; char d[11]; } s_56 = { 10, { 59,10,35,100,101,102,105,110,101,32,0 } };
static const struct { int32_t len; char d[2]; } s_57 = { 1, { 32,0 } };
static const struct { int32_t len; char d[4]; } s_58 = { 3, { 32,61,32,0 } };
static const struct { int32_t len; char d[22]; } s_59 = { 21, { 95,110,101,109,105,95,117,110,111,114,109,32,42,32,50,53,53,46,48,59,10,0 } };
v3 = tn_append_in(v3, own3, ((tn_str *)&s_51), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, t_53, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_54), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_55), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_56), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v17, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_57), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_58), &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, v16, &sv0); own3 = 1;
v3 = tn_append_in(v3, own3, ((tn_str *)&s_59), &sv0); own3 = 1;
v5 = (v15 + 1);
if (((v6 & ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v10 & 63)))) == INT64_C(0))) {
static const struct { int32_t len; char d[8]; } s_60 = { 7, { 35,105,102,100,101,102,32,0 } };
static const struct { int32_t len; char d[6]; } s_61 = { 5, { 10,32,32,32,32,0 } };
static const struct { int32_t len; char d[9]; } s_62 = { 8, { 10,35,101,110,100,105,102,10,0 } };
v4 = tn_append_in(v4, own4, ((tn_str *)&s_60), &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, v17, &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, ((tn_str *)&s_61), &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, v17, &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, ((tn_str *)&s_62), &sv0); own4 = 1;
}
v6 = (v6 | ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v10 & 63))));
}
tn_release(m_9); tn_del_round(dr_10);
tn_side_exit(&sv0); tn_del_out(dr_10);
static const struct { int32_t len; char d[1]; } s_63 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_63)))) {
return v2;
}
tn_str * t_64 = tn_slice(v2, v5, INT64_MAX, 90999619899);
v3 = tn_append(v3, own3, t_64); own3 = 1;
own3 = 0;
static const struct { int32_t len; char d[14]; } s_65 = { 13, { 110,101,109,105,95,117,98,52,95,109,97,105,110,0 } };
tn_str * t_66 = f__without_main(v3, ((tn_str *)&s_65));
v18 = t_66;
int32_t t_67 = v18->len;
int32_t t_68 = v3->len;
if ((t_67 == t_68)) {
own3 = 0;
return v3;
}
static const struct { int32_t len; char d[16]; } s_69 = { 15, { 10,118,111,105,100,32,109,97,105,110,40,41,32,123,10,0 } };
static const struct { int32_t len; char d[24]; } s_70 = { 23, { 32,32,32,32,110,101,109,105,95,117,98,52,95,109,97,105,110,40,41,59,10,125,10,0 } };
tn_str * t_71 = tn_concat_n((tn_str *[]){ v18, ((tn_str *)&s_69), v4, ((tn_str *)&s_70) }, 4);
return t_71;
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
static inline tn_str * f__text_gpu(void * v0, int32_t v1) { return tn_from_cstr(x_nemi_gpu_text(v0, v1)); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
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
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 3777, 92073361524);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361524, t_5, 4);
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
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 3777, 92073361529);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f_make_of(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361529, t_5, 4);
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
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 3777, 92073361534);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f__make_words(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361534, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2->len;
v5 = (INT64_C(4) * ((int64_t)((int64_t)t_2)));
void * t_3 = v0->f0;
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 3777, 92073361539);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f__make_floats(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361539, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 3777, 92073361574);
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
tn_arr * t_2 = tn_del_arr_new(0, 3, 8, 3777, 92073361578);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361580, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361580, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361580, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
E_c6174886 t_12 = ((E_c6174886){ .tag = 0, .v0_0 = ((S_gpu_BufferInfo){ .f0 = t_7, .f1 = t_9, .f2 = (t_11 != INT64_C(0)) }) });
tn_release(mark); tn_del_out(dr_1); return t_12;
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
tn_arr * t_6 = tn_del_arr_new(0, 0, 8, 3777, 92073361594);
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_address(v1);
tn_arr * t_4 = tn_del_arr_new(0, 1, 8, 3777, 92073361609);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v2));
void * t_5 = f_nothing_gpu();
int64_t t_6 = f_make_gpu(t_2, 9, t_3, t_4, t_5, INT64_C(0), v3);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 92073361609, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static inline S_gpu_ComputeDesc * f_compute_desc(tn_str * v0, tn_str * v1, tn_str * v2) {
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
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->f3;
int32_t t_3 = v1->f4;
int32_t t_4 = v1->f5;
int32_t t_5 = v1->f6;
int32_t t_6 = v1->f7;
int32_t t_7 = v1->f8;
uint8_t t_8 = v1->f9;
int64_t t_9 = f_yes_gpu(t_8);
int32_t t_10 = v1->f10;
int32_t t_11 = v1->f11;
uint8_t t_12 = v1->f12;
int64_t t_13 = f_yes_gpu(t_12);
uint8_t t_14 = v1->f13;
int64_t t_15 = f_yes_gpu(t_14);
tn_arr * t_16 = tn_del_arr_new(0, 11, 8, 3777, 92073361635);
((int64_t *)t_16->p)[0] = ((int64_t)t_2);
((int64_t *)t_16->p)[1] = ((int64_t)t_3);
((int64_t *)t_16->p)[2] = ((int64_t)t_4);
((int64_t *)t_16->p)[3] = ((int64_t)t_5);
((int64_t *)t_16->p)[4] = ((int64_t)t_6);
((int64_t *)t_16->p)[5] = ((int64_t)t_7);
((int64_t *)t_16->p)[6] = t_9;
((int64_t *)t_16->p)[7] = ((int64_t)t_10);
((int64_t *)t_16->p)[8] = ((int64_t)t_11);
((int64_t *)t_16->p)[9] = t_13;
((int64_t *)t_16->p)[10] = t_15;
v2 = t_16;
void * t_17 = v0->f0;
tn_str * t_18 = v1->f2;
tn_str * t_19 = v1->f0;
tn_str * t_20 = v1->f1;
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_22 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
int64_t t_24 = f_sources_gpu(t_17, 10, v2, t_18, t_19, t_20, ((tn_str *)&s_21), ((tn_str *)&s_22), ((tn_str *)&s_23));
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 92073361636, t_24, 4);
int32_t t_25 = ((int32_t)t_24);
tn_release(mark); tn_del_out(dr_1); return t_25;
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
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_new(0, 4, 8, 3777, 92073361770);
((int64_t *)t_2->p)[0] = INT64_C(0);
((int64_t *)t_2->p)[1] = INT64_C(0);
((int64_t *)t_2->p)[2] = INT64_C(0);
((int64_t *)t_2->p)[3] = INT64_C(0);
v2 = t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 32, v1, INT64_C(0), v2, INT64_C(32));
v3 = t_4;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 92073361772, t_6, 4);
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 92073361772, t_8, 4);
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 92073361772, t_10, 4);
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361772, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
S_gpu_Reading t_13 = ((S_gpu_Reading){ .f0 = v3, .f1 = ((int32_t)t_6), .f2 = ((int32_t)t_8), .f3 = ((int32_t)t_10), .f4 = t_12 });
tn_release(mark); tn_del_out(dr_1); return t_13;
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
int64_t l_28 = v0->len; void *d_28 = (void *)v0->p;
int64_t l_29 = v1->len; void *d_29 = (void *)v1->p;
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
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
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
int64_t l_22 = v1->len; void *d_22 = (void *)v1->p;
int64_t t_23 = 2;
int64_t t_24 = v4;
int64_t t_25 = t_23 * t_24;
int64_t t_26 = INT64_C(0) - t_25;
if (__builtin_expect_with_probability(t_25 == (int32_t)t_25 && tn_fits_int(t_26, t_19, t_21) && tn_fits(t_26, t_19, t_21, l_22) && tn_fits(INT64_C(0), t_19, t_21, l_22), 1, 1.0)) {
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
int64_t l_24 = v0->len; void *d_24 = (void *)v0->p;
int64_t t_25 = 2;
int64_t t_26 = INT64_C(0) + t_25;
if (__builtin_expect_with_probability(tn_fits(t_26, 0, 4, l_24), 1, 1.0)) {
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
tn_arr * t_3 = tn_del_arr_new(0, 4, 1, 3768, 59626225674);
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
tn_arr * t_9 = tn_del_arr_new(0, 2, 4, 3776, 59626225676);
((float *)t_9->p)[0] = (0.5f);
((float *)t_9->p)[1] = (-2.0f);
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 102,108,111,97,116,115,0 } };
int32_t t_11 = f_create_floats(v0, 3, t_9, 0, ((tn_str *)&s_10));
tn_arr * t_12 = tn_del_arr_new(0, 3, 1, 3768, 59626225677);
((tn_u8 *)t_12->p)[0] = 9;
((tn_u8 *)t_12->p)[1] = 8;
((tn_u8 *)t_12->p)[2] = 7;
f_update_bytes(v0, v2, t_12, INT64_C(2), INT64_C(16));
tn_arr * t_13 = tn_arr_new(2, 4, 59626225678);
((uint32_t *)t_13->p)[0] = INT64_C(5);
((uint32_t *)t_13->p)[1] = INT64_C(6);
f_update_words(v0, v2, t_13, INT64_C(2), INT64_C(20));
tn_arr * t_14 = tn_del_arr_new(0, 1, 4, 3776, 59626225679);
((float *)t_14->p)[0] = (1.5f);
f_update_floats(v0, v2, t_14, INT64_C(1), INT64_C(24));
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 115,104,97,114,101,100,32,0 } };
tn_arr * t_16 = tn_del_arr_new(0, 2, 1, 3768, 59626225680);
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
struct c_mesh_reduce_274 c_mesh_reduce_274 = { p_54, o_54 };
if (tn_par(w_mesh_reduce_261, &c_mesh_reduce_274, sizeof c_mesh_reduce_274, n_54, 84, 0)) {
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
tn_arr * t_1 = tn_del_arr_new(0, 3, 4, 3773, 59626225688);
((int32_t *)t_1->p)[0] = 0;
((int32_t *)t_1->p)[1] = 1;
((int32_t *)t_1->p)[2] = 2;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((int32_t *)t_2->p)[it_2];
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 107,101,114,110,101,108,32,0 } };
_Alignas(8) char b_7[72];
tn_str * t_8 = tn_str_int_at(b_7, v3);
tn_str * t_9 = tn_concat(((tn_str *)&s_6), t_8);
int32_t t_10 = f_create_kernel(v0, v1, v3, t_9);
}
tn_release(m_4); tn_del_round(dr_5);
 tn_del_out(dr_5);
static const struct { int32_t len; char d[11]; } s_11 = { 10, { 109,101,116,97,108,32,116,101,120,116,0 } };
static const struct { int32_t len; char d[10]; } s_12 = { 9, { 103,108,115,108,32,116,101,120,116,0 } };
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 116,101,120,116,115,0 } };
S_gpu_ComputeDesc * t_14 = f_compute_desc(((tn_str *)&s_11), ((tn_str *)&s_12), ((tn_str *)&s_13));
v4 = t_14;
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
int32_t t_15 = f_create_compute(v0, v4);
v5 = t_15;
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 114,117,110,32,0 } };
tn_arr * t_17 = tn_del_arr_new(0, 2, 4, 3773, 59626225702);
((int32_t *)t_17->p)[0] = 11;
((int32_t *)t_17->p)[1] = 12;
tn_arr * t_18 = tn_arr_new(3, 4, 59626225702);
((uint32_t *)t_18->p)[0] = INT64_C(1);
((uint32_t *)t_18->p)[1] = INT64_C(2);
((uint32_t *)t_18->p)[2] = INT64_C(3);
uint8_t t_19 = f_run_gpu(v0, v5, t_17, t_18, INT64_C(640), INT64_C(2));
tn_str * t_20 = tn_str_bool(t_19);
tn_str * t_21 = tn_concat(((tn_str *)&s_16), t_20);
tn_str * t_22 = tn_keep_ks(t_21, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_22;
uint8_t t_23 = f_begin_compute(v0, v5);
if (t_23) {
uint8_t t_24 = f_compute_geometry(v0, 3, 14, 1);
uint8_t t_25 = t_24;
if (t_25) {
uint8_t t_26 = f_compute_image(v0, 1, 16);
t_25 = t_26;
}
v6 = t_25;
f_compute_texture(v0, 2, 15);
tn_arr * t_27 = tn_del_arr_new(0, 2, 4, 3776, 59626225706);
((float *)t_27->p)[0] = (0.25f);
((float *)t_27->p)[1] = (4.0f);
f_compute_floats(v0, t_27);
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 98,111,117,110,100,32,0 } };
tn_str * t_29 = tn_str_bool(v6);
static const struct { int32_t len; char d[7]; } s_30 = { 6, { 32,117,115,101,100,32,0 } };
tn_arr * t_31 = tn_arr_new(2, 4, 59626225707);
((uint32_t *)t_31->p)[0] = INT64_C(21);
((uint32_t *)t_31->p)[1] = INT64_C(22);
uint8_t t_32 = f_use_buffers(v0, t_31);
tn_str * t_33 = tn_str_bool(t_32);
static const struct { int32_t len; char d[8]; } s_34 = { 7, { 32,97,99,99,101,108,32,0 } };
uint8_t t_35 = f_bind_accel(v0, 0, 31);
tn_str * t_36 = tn_str_bool(t_35);
static const struct { int32_t len; char d[8]; } s_37 = { 7, { 32,116,97,98,108,101,32,0 } };
uint8_t t_38 = f_bind_table(v0, 32);
tn_str * t_39 = tn_str_bool(t_38);
static const struct { int32_t len; char d[11]; } s_40 = { 10, { 32,105,110,100,105,114,101,99,116,32,0 } };
uint8_t t_41 = f_dispatch_indirect(v0, 13, INT64_C(256));
tn_str * t_42 = tn_str_bool(t_41);
tn_str * t_43 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), t_29, ((tn_str *)&s_30), t_33, ((tn_str *)&s_34), t_36, ((tn_str *)&s_37), t_39, ((tn_str *)&s_40), t_42 }, 10);
tn_str * t_44 = tn_keep_ks(t_43, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_44;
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
tn_arr * t_2 = tn_del_arr_new(0, 1, 4, 3776, 59626225715);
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
tn_arr * t_29 = tn_del_arr_new(0, 8, 8, 3777, 59626225717);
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
struct c_mesh_reduce_275 c_mesh_reduce_275 = { p_42, o_42 };
if (tn_par(w_mesh_reduce_262, &c_mesh_reduce_275, sizeof c_mesh_reduce_275, n_42, 84, 0)) {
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
struct c_mesh_reduce_276 c_mesh_reduce_276 = { p_82, o_82 };
if (tn_par(w_mesh_reduce_263, &c_mesh_reduce_276, sizeof c_mesh_reduce_276, n_82, 84, 0)) {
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
int64_t dr_101 = tn_del_in();
for (int64_t it_99 = 0; it_99 < t_99->len; it_99++) { tn_release(m_100); tn_del_round(dr_101);
v7 = ((tn_u8 *)t_99->p)[it_99];
tn_arr * t_102 = f_take_times(v0, v7);
tn_arr * t_103 = t_102;
for (int64_t it_103 = 0; it_103 < t_103->len; it_103++) { 
v8 = ((S_gpu_Time *)t_103->p)[it_103];
static const struct { int32_t len; char d[6]; } s_104 = { 5, { 116,105,109,101,32,0 } };
int64_t t_105 = v8.f0;
_Alignas(8) char b_106[72];
tn_str * t_107 = tn_str_int_at(b_106, t_105);
static const struct { int32_t len; char d[2]; } s_108 = { 1, { 32,0 } };
double t_109 = v8.f1;
_Alignas(8) char b_110[72];
tn_str * t_111 = tn_str_float_at(b_110, t_109);
static const struct { int32_t len; char d[2]; } s_112 = { 1, { 32,0 } };
uint8_t t_113 = v8.f2;
tn_str * t_114 = tn_str_bool(t_113);
tn_str * t_115 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_104), t_107, ((tn_str *)&s_108), t_111, ((tn_str *)&s_112), t_114 }, 6);
tn_str * t_116 = tn_keep_ks(t_115, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v1->p)[v1->len++] = t_116;
}


}
tn_release(m_100); tn_del_round(dr_101);
tn_side_exit(&sv0); tn_del_out(dr_101);
int32_t t_117 = (5 + 1);
{
for (v9 = 0; v9 < t_117; v9++) { 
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
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 3768, 59626225753);
int32_t t_4 = f_create_texture(v0, v2, t_3);
v3 = t_4;
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 98,108,111,99,107,115,0 } };
S_gpu_draw_TextureDesc * t_6 = f_texture_desc(8, 8, 6, 2, ((tn_str *)&s_5));
v4 = t_6;
tn_arr * t_7 = tn_del_arr_new(0, 2, 4, 3773, 59626225755);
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
tn_arr * t_12 = tn_del_arr_new(0, 0, 1, 3768, 59626225763);
int32_t t_13 = f_create_texture(v0, v5, t_12);
tn_arr * t_14 = tn_del_arr_new(0, 8, 1, 3768, 59626225764);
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
tn_arr * t_16 = tn_del_arr_new(0, 8, 1, 3768, 59626225766);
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
tn_arr * t_29 = tn_del_arr_new(0, 3, 4, 3773, 59626225812);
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
static void f__draws_gpu_check(S_gpu_Gpu * v0, tn_arr * v1) {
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
tn_arr * t_8 = tn_del_arr_new(0, 3, 4, 3776, 59626225835);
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
tn_arr * t_20 = tn_del_arr_new(0, 2, 1, 3768, 59626225840);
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
tn_arr * t_16 = tn_del_arr_new(0, 12, 4, 3776, 59626225860);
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
struct c_mesh_reduce_277 c_mesh_reduce_277 = { p_59, o_59 };
if (tn_par(w_mesh_reduce_264, &c_mesh_reduce_277, sizeof c_mesh_reduce_277, n_59, 84, 0)) {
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
int64_t l_76 = v9->len; void *d_76 = (void *)v9->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_75, l_76), 1, 1.0)) {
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

tn_arr * t_79 = tn_del_arr_new(0, 3, 4, 3773, 59626225870);
((int32_t *)t_79->p)[0] = 0;
((int32_t *)t_79->p)[1] = 1;
((int32_t *)t_79->p)[2] = 2;
tn_arr * t_80 = t_79;
tn_side sv0; tn_side_enter(&sv0);
char *m_81 = tn_mark();
int64_t dr_82 = tn_del_in();
for (int64_t it_80 = 0; it_80 < t_80->len; it_80++) { tn_release(m_81); tn_del_round(dr_82);
v11 = ((int32_t *)t_80->p)[it_80];
tn_arr * t_83 = tn_arr_new(2, 4, 59626225871);
((uint32_t *)t_83->p)[0] = INT64_C(4);
((uint32_t *)t_83->p)[1] = INT64_C(9);
tn_arr * t_84 = tn_del_arr_new(0, 3, 1, 3768, 59626225871);
((tn_u8 *)t_84->p)[0] = 1;
((tn_u8 *)t_84->p)[1] = 2;
((tn_u8 *)t_84->p)[2] = 3;
S_gpu_rays_Icb * t_85 = tn_alloc(sizeof(S_gpu_rays_Icb));
t_85->f0 = 93;
t_85->f1 = 94;
t_85->f2 = 95;
t_85->f3 = t_83;
t_85->f4 = t_84;
t_85->f5 = v11;
t_85->f6 = v9;
int64_t t_86 = f_prepare_icb(v0, t_85);
v12 = t_86;
static const struct { int32_t len; char d[5]; } s_87 = { 4, { 105,99,98,32,0 } };
_Alignas(8) char b_88[72];
tn_str * t_89 = tn_str_int_at(b_88, v12);
static const struct { int32_t len; char d[2]; } s_90 = { 1, { 32,0 } };
uint8_t t_91 = f_run_icb(v0, v12);
tn_str * t_92 = tn_str_bool(t_91);
tn_str * t_93 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_87), t_89, ((tn_str *)&s_90), t_92 }, 4);
tn_str * t_94 = tn_keep_ks(t_93, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v1->p)[v1->len++] = t_94;
}
tn_release(m_81); tn_del_round(dr_82);
tn_side_exit(&sv0); tn_del_out(dr_82);
f_finish_icb(v0);
static const struct { int32_t len; char d[11]; } s_95 = { 10, { 105,99,98,32,98,121,116,101,115,32,0 } };
int64_t t_96 = f_icb_bytes(v0);
_Alignas(8) char b_97[72];
tn_str * t_98 = tn_str_int_at(b_97, t_96);
tn_str * t_99 = tn_concat(((tn_str *)&s_95), t_98);
tn_str * t_100 = tn_keep_ks(t_99, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_100;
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
int64_t dr_16 = tn_del_in();
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) { tn_release(m_15); tn_del_round(dr_16);
v2 = ((S_gpu_trace_FramePasses * *)t_14->p)[it_14];
static const struct { int32_t len; char d[7]; } s_17 = { 6, { 102,114,97,109,101,32,0 } };
int64_t t_18 = v2->f0;
_Alignas(8) char b_19[72];
tn_str * t_20 = tn_str_int_at(b_19, t_18);
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 32,0 } };
double t_22 = v2->f1;
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_float_at(b_23, t_22);
static const struct { int32_t len; char d[2]; } s_25 = { 1, { 32,0 } };
int32_t t_26 = v2->f2;
_Alignas(8) char b_27[72];
tn_str * t_28 = tn_str_int_at(b_27, t_26);
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 32,0 } };
int32_t t_30 = v2->f3;
_Alignas(8) char b_31[72];
tn_str * t_32 = tn_str_int_at(b_31, t_30);
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 32,0 } };
tn_arr * t_34 = v2->f4;
tn_arr *x_35 = t_34;
int64_t n_35 = x_35->len;
S_gpu_trace_PassTime * *p_35 = x_35->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_35 = tn_arr_new(n_35, 8, 59626225882);
#else
tn_arr *t_35 = tn_arr_new(n_35, 4, 59626225882);
#endif
tn_str * *o_35 = t_35->p;
struct c_mesh_reduce_278 c_mesh_reduce_278 = { p_35, o_35 };
if (tn_par(w_mesh_reduce_265, &c_mesh_reduce_278, sizeof c_mesh_reduce_278, n_35, 490, 0)) {
} else {
for (int64_t i_35 = 0; i_35 < n_35; i_35++) {
v3 = p_35[i_35];
tn_str * t_36 = v3->f0;
static const struct { int32_t len; char d[2]; } s_37 = { 1, { 32,0 } };
double t_38 = v3->f1;
_Alignas(8) char b_39[72];
tn_str * t_40 = tn_str_float_at(b_39, t_38);
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 32,0 } };
double t_42 = v3->f2;
_Alignas(8) char b_43[72];
tn_str * t_44 = tn_str_float_at(b_43, t_42);
tn_str * t_45 = tn_concat_n((tn_str *[]){ t_36, ((tn_str *)&s_37), t_40, ((tn_str *)&s_41), t_44 }, 5);
o_35[i_35] = t_45;
}
}
static const struct { int32_t len; char d[3]; } s_46 = { 2, { 44,32,0 } };
tn_str * t_47 = tn_join(t_35, ((tn_str *)&s_46));
tn_str * t_48 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_17), t_20, ((tn_str *)&s_21), t_24, ((tn_str *)&s_25), t_28, ((tn_str *)&s_29), t_32, ((tn_str *)&s_33), t_47 }, 10);
tn_str * t_49 = tn_keep_ks(t_48, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v1->p)[v1->len++] = t_49;
}
tn_release(m_15); tn_del_round(dr_16);
tn_side_exit(&sv0); tn_del_out(dr_16);
tn_arr * t_50 = f_take_counters(v0);
tn_arr * t_51 = t_50;
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) { 
v4 = ((S_gpu_trace_ModelCounter *)t_51->p)[it_51];
static const struct { int32_t len; char d[9]; } s_52 = { 8, { 99,111,117,110,116,101,114,32,0 } };
int64_t t_53 = v4.f0;
_Alignas(8) char b_54[72];
tn_str * t_55 = tn_str_int_at(b_54, t_53);
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 32,0 } };
int64_t t_57 = v4.f1;
_Alignas(8) char b_58[72];
tn_str * t_59 = tn_str_int_at(b_58, t_57);
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 32,0 } };
int64_t t_61 = v4.f2;
_Alignas(8) char b_62[72];
tn_str * t_63 = tn_str_int_at(b_62, t_61);
static const struct { int32_t len; char d[2]; } s_64 = { 1, { 32,0 } };
uint8_t t_65 = v4.f3;
tn_str * t_66 = tn_str_bool(t_65);
tn_str * t_67 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_52), t_55, ((tn_str *)&s_56), t_59, ((tn_str *)&s_60), t_63, ((tn_str *)&s_64), t_66 }, 8);
tn_str * t_68 = tn_keep_ks(t_67, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_68;
}


static const struct { int32_t len; char d[8]; } s_69 = { 7, { 110,97,116,105,118,101,32,0 } };
tn_arr * t_70 = f_native(v0);
tn_arr *x_71 = t_70;
int64_t n_71 = x_71->len;
int64_t *p_71 = x_71->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_71 = tn_arr_new(n_71, 8, 59626225885);
#else
tn_arr *t_71 = tn_arr_new(n_71, 4, 59626225885);
#endif
tn_str * *o_71 = t_71->p;
struct c_mesh_reduce_279 c_mesh_reduce_279 = { p_71, o_71 };
if (tn_par(w_mesh_reduce_266, &c_mesh_reduce_279, sizeof c_mesh_reduce_279, n_71, 84, 0)) {
} else {
for (int64_t i_71 = 0; i_71 < n_71; i_71++) {
v5 = p_71[i_71];
tn_str * t_72 = tn_str_int(v5);
o_71[i_71] = t_72;
}
}
static const struct { int32_t len; char d[2]; } s_73 = { 1, { 32,0 } };
tn_str * t_74 = tn_join(t_71, ((tn_str *)&s_73));
static const struct { int32_t len; char d[8]; } s_75 = { 7, { 32,105,109,97,103,101,32,0 } };
tn_arr * t_76 = f_native_image(v0, 96);
tn_arr *x_77 = t_76;
int64_t n_77 = x_77->len;
int64_t *p_77 = x_77->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_77 = tn_arr_new(n_77, 8, 59626225885);
#else
tn_arr *t_77 = tn_arr_new(n_77, 4, 59626225885);
#endif
tn_str * *o_77 = t_77->p;
struct c_mesh_reduce_280 c_mesh_reduce_280 = { p_77, o_77 };
if (tn_par(w_mesh_reduce_267, &c_mesh_reduce_280, sizeof c_mesh_reduce_280, n_77, 84, 0)) {
} else {
for (int64_t i_77 = 0; i_77 < n_77; i_77++) {
v6 = p_77[i_77];
tn_str * t_78 = tn_str_int(v6);
o_77[i_77] = t_78;
}
}
static const struct { int32_t len; char d[2]; } s_79 = { 1, { 32,0 } };
tn_str * t_80 = tn_join(t_77, ((tn_str *)&s_79));
static const struct { int32_t len; char d[10]; } s_81 = { 9, { 32,98,97,114,114,105,101,114,32,0 } };
uint8_t t_82 = f_native_barrier(v0, 96, 5, 1);
tn_str * t_83 = tn_str_bool(t_82);
tn_str * t_84 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_69), t_74, ((tn_str *)&s_75), t_80, ((tn_str *)&s_81), t_83 }, 6);
tn_str * t_85 = tn_keep_ks(t_84, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_85;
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
f__draws_gpu_check(v0, v2);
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
tn_arr * t_1 = tn_del_arr_new(0, 6, 4, 3776, 59626225915);
((float *)t_1->p)[0] = v1;
((float *)t_1->p)[1] = v2;
((float *)t_1->p)[2] = v3;
((float *)t_1->p)[3] = v4;
((float *)t_1->p)[4] = v5;
((float *)t_1->p)[5] = (1.0f);
tn_arr * t_2 = t_1;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { 
v6 = ((float *)t_2->p)[it_2];
tn_del_alive(v0, 0, 59626225915);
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
tn_arr * t_13 = tn_del_arr_new(0, 0, 1, 3768, 59626225927);
int32_t t_14 = f_create_texture(v0, t_12, t_13);
v6 = t_14;
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 103,114,101,121,0 } };
S_gpu_draw_TextureDesc * t_16 = f_texture_desc(1, 1, 0, 0, ((tn_str *)&s_15));
tn_arr * t_17 = tn_del_arr_new(0, 4, 1, 3768, 59626225928);
((tn_u8 *)t_17->p)[0] = 255;
((tn_u8 *)t_17->p)[1] = 51;
((tn_u8 *)t_17->p)[2] = 0;
((tn_u8 *)t_17->p)[3] = 255;
int32_t t_18 = f_create_texture(v0, t_16, t_17);
v7 = t_18;
tn_arr * t_19 = tn_del_arr_new(0, 0, 4, 3776, 59626225929);
v8 = t_19;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
{
for (v9 = 0; v9 < 2; v9++) { tn_release(m_20); tn_del_round(dr_21);
float t_22;
uint8_t t_23 = (v9 == 0);
switch (t_23) {
case INT64_C(1):
{
t_22 = (-1.5f);
break;
}
default: {
t_22 = (-0.5f);
break;
}
}
v10 = t_22;
float t_24;
uint8_t t_25 = (v9 == 0);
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
v11 = t_24;
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, v10, (-1.0f), v11, ((1.0f) - v11), (0.0f));
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, (v10 + (1.0f)), (-1.0f), v11, ((1.0f) - v11), (0.0f));
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, (v10 + (1.0f)), (1.0f), v11, ((1.0f) - v11), (0.0f));
tn_ks = &sv0; tn_ksd = 0;
f__vertex_gpu_check(v8, v10, (1.0f), v11, ((1.0f) - v11), (0.0f));
}
tn_release(m_20); tn_del_round(dr_21);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
static const struct { int32_t len; char d[8]; } s_26 = { 7, { 99,111,114,110,101,114,115,0 } };
int32_t t_27 = f_create_floats(v0, 0, v8, 0, ((tn_str *)&s_26));
v12 = t_27;
tn_arr * t_28 = tn_del_arr_new(0, 0, 1, 3768, 59626225939);
v13 = t_28;
tn_arr * t_29 = tn_del_arr_new(0, 12, 4, 3773, 59626225940);
((int32_t *)t_29->p)[0] = 0;
((int32_t *)t_29->p)[1] = 1;
((int32_t *)t_29->p)[2] = 2;
((int32_t *)t_29->p)[3] = 0;
((int32_t *)t_29->p)[4] = 2;
((int32_t *)t_29->p)[5] = 3;
((int32_t *)t_29->p)[6] = 4;
((int32_t *)t_29->p)[7] = 5;
((int32_t *)t_29->p)[8] = 6;
((int32_t *)t_29->p)[9] = 4;
((int32_t *)t_29->p)[10] = 6;
((int32_t *)t_29->p)[11] = 7;
tn_arr * t_30 = t_29;
for (int64_t it_30 = 0; it_30 < t_30->len; it_30++) { 
v14 = ((int32_t *)t_30->p)[it_30];
if (__builtin_expect((uint8_t)v14 != v14, 0)) tn_panic(17, 59626225941, v14, 1);
tn_del_alive(v13, 0, 59626225941);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 1);
((tn_u8 *)v13->p)[v13->len++] = v14;
tn_del_alive(v13, 0, 59626225942);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 1);
((tn_u8 *)v13->p)[v13->len++] = 0;
}


static const struct { int32_t len; char d[6]; } s_31 = { 5, { 111,114,100,101,114,0 } };
int32_t t_32 = f_create_bytes(v0, 1, v13, 0, ((tn_str *)&s_31));
v15 = t_32;
uint8_t t_33 = (v2 == 0);
if (!t_33) {
t_33 = (v5 == 0);
}
uint8_t t_34 = t_33;
if (!t_34) {
t_34 = (v6 == 0);
}
uint8_t t_35 = t_34;
if (!t_35) {
t_35 = (v7 == 0);
}
uint8_t t_36 = t_35;
if (!t_36) {
t_36 = (v12 == 0);
}
uint8_t t_37 = t_36;
if (!t_37) {
t_37 = (v15 == 0);
}
if (t_37) {
return INT64_C(0);
}
S_gpu_draw_PassDesc * t_38 = f_pass_desc(v6, 0);
v16 = t_38;
v16->f6 = (1.0f);
f_begin_pass(v0, v16);
f_viewport(v0, 0, 0, v1, v1);
f_set_pipeline(v0, v5);
f_set_vertices(v0, v12, INT64_C(0));
f_set_indices(v0, v15, INT64_C(0));
f_set_texture(v0, 0, v7);
tn_arr * t_39 = tn_del_arr_new(0, 4, 4, 3776, 59626225954);
((float *)t_39->p)[0] = (0.5f);
((float *)t_39->p)[1] = (0.0f);
((float *)t_39->p)[2] = (0.0f);
((float *)t_39->p)[3] = (0.0f);
f_set_floats(v0, 0, t_39);
f_draw_indexed(v0, INT64_C(6), INT64_C(0), INT64_C(0), INT64_C(1));
f_draw_indexed(v0, INT64_C(6), INT64_C(6), INT64_C(0), INT64_C(1));
f_end_pass(v0);
int64_t t_40 = f_read_color(v0, v6);
return t_40;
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
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_fill(16, &(float){ (0.0f) }, 4, 59626225970);
v2 = t_2;
int32_t t_3 = v1;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
{
for (v3 = 0; v3 < t_3; v3++) { 
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 59626225972, t_5, l_4);
((float *)d_4)[t_5] = ((float)v3);
f_set_pipeline(v0, 1);
f_set_vertices(v0, 1, INT64_C(0));
f_set_floats(v0, 0, v2);
f_draw_indexed(v0, INT64_C(6), INT64_C(0), INT64_C(0), INT64_C(1));
}

}

int64_t t_6 = ((int64_t)v1);
tn_release(mark); tn_del_out(dr_1); return t_6;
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
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 3776, 59626225983);
v2 = t_2;
int32_t t_3 = v1->len;
int32_t t_4 = (t_3 / 5);
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v3 = 0; v3 < t_4; v3++) { tn_release(m_5); tn_del_round(dr_6);
int64_t t_7 = (((int64_t)5 * (int64_t)v3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225985, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
v4 = t_8;
int64_t t_9 = (((int64_t)5 * (int64_t)v3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225986, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
v5 = t_10;
int64_t t_11 = (((int64_t)5 * (int64_t)v3) + (int64_t)3);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225987, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 59626225987, t_12, 4);
v6 = ((int32_t)t_12);
int64_t t_13 = (((int64_t)5 * (int64_t)v3) + (int64_t)4);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225988, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 59626225988, t_14, 4);
v7 = ((int32_t)t_14);
int64_t t_15 = ((int64_t)5 * (int64_t)v3);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 59626225989, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 59626225989, t_16, 4);
int32_t t_17 = ((int32_t)t_16);
switch (t_17) {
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
int32_t t_18 = v2->len;
if (!(t_18 > 0)) break;
if (__builtin_expect(v2->len == 0, 0)) tn_panic(4, 59626225993, 0, 0);
float t_19 = ((float *)v2->p)[--v2->len];
}


if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 59626225994, v5, 4);
int32_t t_20 = ((int32_t)v5);
{
for (v8 = 0; v8 < t_20; v8++) { 
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v6, v8, &t_21), 0)) tn_panic(217, 59626225994, 0, 0);
tn_del_alive(v2, 0, 59626225994);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((float *)v2->p)[v2->len++] = ((float)t_21);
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
int64_t t_22 = ((int64_t)((int32_t)v5));
if (__builtin_expect((uint32_t)t_22 != t_22, 0)) tn_panic(17, 59626226005, t_22, 5);
int64_t t_23 = ((int64_t)v6);
if (__builtin_expect((uint32_t)t_23 != t_23, 0)) tn_panic(17, 59626226005, t_23, 5);
int64_t t_24 = ((int64_t)v7);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 59626226005, t_24, 5);
tn_arr * t_25 = tn_arr_new(3, 4, 59626226005);
((uint32_t *)t_25->p)[0] = t_22;
((uint32_t *)t_25->p)[1] = t_23;
((uint32_t *)t_25->p)[2] = t_24;
v9 = t_25;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 59626226006, v4, 4);
f_set_words(v0, ((int32_t)v4), v9);
break;
}
}
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
int32_t t_26 = v1->len;
int32_t t_27 = (t_26 / 5);
tn_release(mark); tn_del_out(dr_1); return t_27;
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
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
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
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_fill(8, &(int32_t){ 0 }, 4, 36171677734);
v8 = t_2;
tn_arr * t_3 = tn_arr_fill(8, &(int32_t){ 0 }, 4, 36171677735);
v9 = t_3;
S_gpu_sort_SortPlan t_4 = f_plan_gpu_sort(v5, v7, v8, v9);
v10 = t_4;
int32_t t_5 = v10.f2;
uint8_t t_6 = (t_5 == 0);
if (!t_6) {
t_6 = (v6 < 1);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v6 > 32);
}
uint8_t t_8 = t_7;
if (!t_8) {
int64_t t_9 = f_frame_gpu(v0);
t_8 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_8;
if (!t_10) {
t_10 = (v2 == v3);
}
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v2 == v4);
}
uint8_t t_12 = t_11;
if (!t_12) {
t_12 = (v3 == v4);
}
if (t_12) {
int32_t t_13 = 0;
tn_release(mark); tn_del_out(dr_1); return t_13;
}
uint8_t t_14 = f_fits_gpu(v0, v2, (v5 * INT64_C(8)));
uint8_t t_15 = (!t_14);
if (!t_15) {
uint8_t t_16 = f_fits_gpu(v0, v3, (v5 * INT64_C(8)));
t_15 = (!t_16);
}
uint8_t t_17 = t_15;
if (!t_17) {
int32_t t_18 = v10.f2;
uint8_t t_19 = f_fits_gpu(v0, v4, (((int64_t)((int64_t)t_18)) * INT64_C(4)));
t_17 = (!t_19);
}
if (t_17) {
int32_t t_20 = 0;
tn_release(mark); tn_del_out(dr_1); return t_20;
}
tn_arr * t_21 = v1;
int32_t t_22 = t_21->len;
for (int64_t it_21 = 0; it_21 < t_22; it_21++) { 
v11 = ((uint32_t *)t_21->p)[it_21];
if ((v11 == INT64_C(0))) {
int32_t t_23 = 0;
tn_release(mark); tn_del_out(dr_1); return t_23;
}
}


if (__builtin_expect((uint32_t)v5 != v5, 0)) tn_panic(17, 36171677742, v5, 5);
int32_t t_24 = v10.f0;
int64_t t_25 = ((int64_t)t_24);
if (__builtin_expect((uint32_t)t_25 != t_25, 0)) tn_panic(17, 36171677742, t_25, 5);
tn_arr * t_26 = tn_arr_new(8, 4, 36171677742);
((uint32_t *)t_26->p)[0] = v5;
((uint32_t *)t_26->p)[1] = t_25;
((uint32_t *)t_26->p)[2] = INT64_C(0);
((uint32_t *)t_26->p)[3] = INT64_C(0);
((uint32_t *)t_26->p)[4] = INT64_C(0);
((uint32_t *)t_26->p)[5] = INT64_C(0);
((uint32_t *)t_26->p)[6] = INT64_C(0);
((uint32_t *)t_26->p)[7] = INT64_C(0);
v12 = t_26;
int32_t t_27 = v10.f0;
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(t_27, 64, &t_28), 0)) tn_panic(217, 36171677743, 0, 0);
v13 = t_28;
v14 = v2;
v15 = v3;
int32_t t_29 = (v6 + 3);
int32_t t_30 = (t_29 / 4);
int64_t l_31 = v12->len; void *d_31 = (void *)v12->p;
int64_t l_32 = v1->len; void *d_32 = (void *)v1->p;
int64_t l_33 = v9->len; void *d_33 = (void *)v9->p;
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v16 = 0; v16 < t_30; v16++) { tn_release(m_34); tn_del_round(dr_35);
int64_t t_36 = (int64_t)2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_31, 0)) tn_panic(1, 36171677747, t_36, l_31);
((uint32_t *)d_31)[t_36] = (INT64_C(4) * ((int64_t)v16));
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 4, 7, l_31), 1, 1.0)) {
for (v17 = 4; v17 < 7; v17++) { 
int64_t t_37 = (int64_t)v17;
((uint32_t *)d_31)[t_37] = INT64_C(0);
}
} else {
for (v17 = 4; v17 < 7; v17++) { 
int64_t t_38 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_31, 0)) tn_panic(1, 36171677748, t_38, l_31);
((uint32_t *)d_31)[t_38] = INT64_C(0);
}

}

int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_32, 0)) tn_panic(1, 36171677749, t_39, l_32);
int64_t t_40 = ((uint32_t *)d_32)[t_39];
if (__builtin_expect((int32_t)t_40 != t_40, 0)) tn_panic(17, 36171677749, t_40, 4);
tn_arr * t_41 = tn_del_arr_new(0, 2, 4, 3773, 36171677749);
((int32_t *)t_41->p)[0] = v14;
((int32_t *)t_41->p)[1] = v4;
uint8_t t_42 = f_run_gpu(v0, ((int32_t)t_40), t_41, v12, ((int64_t)v13), INT64_C(1));
if ((!t_42)) {
int32_t t_43 = 0;
tn_release(mark); tn_del_out(dr_1); return t_43;
}
int32_t t_44 = v10.f1;
int32_t t_45 = t_44;
char *m_46 = tn_mark();
int64_t dr_47 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_45, l_33), 1, 1.0)) {
for (v18 = 0; v18 < t_45; v18++) { tn_release(m_46); tn_del_round(dr_47);
int32_t t_48 = v10.f1;
f__level_gpu_sort(v12, v8, v9, v18, t_48);
int64_t t_49 = (int64_t)1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_32, 0)) tn_panic(1, 36171677752, t_49, l_32);
int64_t t_50 = ((uint32_t *)d_32)[t_49];
if (__builtin_expect((int32_t)t_50 != t_50, 0)) tn_panic(17, 36171677752, t_50, 4);
tn_arr * t_51 = tn_del_arr_new(0, 1, 4, 3773, 36171677752);
((int32_t *)t_51->p)[0] = v4;
int32_t t_52 = ((int32_t *)d_33)[(int64_t)v18];
int64_t t_53 = (((int64_t)t_52) + INT64_C(255));
int64_t t_54 = INT64_C(256);
uint8_t t_55 = f_run_gpu(v0, ((int32_t)t_50), t_51, v12, ((t_53 / t_54) * INT64_C(64)), INT64_C(1));
if ((!t_55)) {
int32_t t_56 = 0;
tn_release(mark); tn_del_out(dr_1); return t_56;
}
}
} else {
for (v18 = 0; v18 < t_45; v18++) { tn_release(m_46); tn_del_round(dr_47);
int32_t t_57 = v10.f1;
f__level_gpu_sort(v12, v8, v9, v18, t_57);
int64_t t_58 = (int64_t)1;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_32, 0)) tn_panic(1, 36171677752, t_58, l_32);
int64_t t_59 = ((uint32_t *)d_32)[t_58];
if (__builtin_expect((int32_t)t_59 != t_59, 0)) tn_panic(17, 36171677752, t_59, 4);
tn_arr * t_60 = tn_del_arr_new(0, 1, 4, 3773, 36171677752);
((int32_t *)t_60->p)[0] = v4;
int64_t t_61 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_33, 0)) tn_panic(1, 36171677752, t_61, l_33);
int32_t t_62 = ((int32_t *)d_33)[t_61];
int64_t t_63 = (((int64_t)t_62) + INT64_C(255));
int64_t t_64 = INT64_C(256);
uint8_t t_65 = f_run_gpu(v0, ((int32_t)t_59), t_60, v12, ((t_63 / t_64) * INT64_C(64)), INT64_C(1));
if ((!t_65)) {
int32_t t_66 = 0;
tn_release(mark); tn_del_out(dr_1); return t_66;
}
}
tn_release(m_46); tn_del_round(dr_47);
}
 tn_del_out(dr_47);
int32_t t_67 = v10.f1;
int32_t t_68; if (__builtin_expect(__builtin_sub_overflow(t_67, 1, &t_68), 0)) tn_panic(217, 36171677754, 0, 0);
int32_t t_69 = t_68;
char *m_70 = tn_mark();
int64_t dr_71 = tn_del_in();
{
for (v19 = 0; v19 < t_69; v19++) { tn_release(m_70); tn_del_round(dr_71);
int32_t t_72 = v10.f1;
int32_t t_73; if (__builtin_expect(__builtin_sub_overflow(t_72, 2, &t_73), 0)) tn_panic(217, 36171677755, 0, 0);
int32_t t_74; if (__builtin_expect(__builtin_sub_overflow(t_73, v19, &t_74), 0)) tn_panic(217, 36171677755, 0, 0);
v20 = t_74;
int32_t t_75 = v10.f1;
f__level_gpu_sort(v12, v8, v9, v20, t_75);
int64_t t_76 = (int64_t)2;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_32, 0)) tn_panic(1, 36171677757, t_76, l_32);
int64_t t_77 = ((uint32_t *)d_32)[t_76];
if (__builtin_expect((int32_t)t_77 != t_77, 0)) tn_panic(17, 36171677757, t_77, 4);
tn_arr * t_78 = tn_del_arr_new(0, 1, 4, 3773, 36171677757);
((int32_t *)t_78->p)[0] = v4;
int64_t t_79 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_33, 0)) tn_panic(1, 36171677757, t_79, l_33);
int32_t t_80 = ((int32_t *)d_33)[t_79];
uint8_t t_81 = f_run_gpu(v0, ((int32_t)t_77), t_78, v12, ((int64_t)t_80), INT64_C(1));
if ((!t_81)) {
int32_t t_82 = 0;
tn_release(mark); tn_del_out(dr_1); return t_82;
}
}
tn_release(m_70); tn_del_round(dr_71);
}
 tn_del_out(dr_71);
int64_t t_83 = (int64_t)3;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_32, 0)) tn_panic(1, 36171677759, t_83, l_32);
int64_t t_84 = ((uint32_t *)d_32)[t_83];
if (__builtin_expect((int32_t)t_84 != t_84, 0)) tn_panic(17, 36171677759, t_84, 4);
tn_arr * t_85 = tn_del_arr_new(0, 3, 4, 3773, 36171677759);
((int32_t *)t_85->p)[0] = v14;
((int32_t *)t_85->p)[1] = v15;
((int32_t *)t_85->p)[2] = v4;
uint8_t t_86 = f_run_gpu(v0, ((int32_t)t_84), t_85, v12, ((int64_t)v13), INT64_C(1));
if ((!t_86)) {
int32_t t_87 = 0;
tn_release(mark); tn_del_out(dr_1); return t_87;
}
v21 = v14;
v14 = v15;
v15 = v21;
}
tn_release(m_34); tn_del_round(dr_35);
}
 tn_del_out(dr_35);
int32_t t_88 = v14;
tn_release(mark); tn_del_out(dr_1); return t_88;
}
static inline void f__level_gpu_sort(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4) {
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
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = 6;
int64_t t_6 = 1;
int64_t t_7 = t_5 + t_6;
int64_t t_8 = INT64_C(0) + t_7;
if (__builtin_expect_with_probability(tn_fits_int(t_8, 0, t_3) && tn_fits(t_8, 0, t_3, l_4), 1, 1.0)) {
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
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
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
int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_13, l_14) && tn_counts_in(v5, INT64_C(1), 0, t_13), 1, 1.0)) {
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
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_counts_in(v5, INT64_C(1), 0, t_3), 1, 1.0)) {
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
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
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
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
int64_t l_16 = v2->len; void *d_16 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_15, l_16) && tn_counts_in(v10, INT64_C(1), 0, t_15), 1, 1.0)) {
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
int64_t l_25 = v2->len; void *d_25 = (void *)v2->p;
int32_t t_26 = (v9 + 1);
int64_t t_27 = 1;
int64_t t_28 = INT64_C(0) - t_27;
if (__builtin_expect_with_probability(tn_fits(t_28, t_26, t_24, l_25) && tn_fits(INT64_C(0), t_26, t_24, l_25), 1, 1.0)) {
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
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t l_5 = v2->len; void *d_5 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_counts_in(v4, INT64_C(1), 0, t_3) && tn_counts_in(v5, INT64_C(1), 0, t_3), 1, 1.0)) {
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
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
static inline void f__end_gpu_times(tn_arr * v0, tn_arr * v1, int32_t v2) {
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
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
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
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
static inline int32_t f__texel_page_archive(int32_t v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
if ((v2 == 1)) {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 4781506567, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 4781506567, 0, 0);
v3 = (v0 % v1);
int32_t t_1;
uint8_t t_2 = (v3 < 0);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v3, v1, &t_3), 0)) tn_panic(217, 4781506568, 0, 0);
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
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_4), 0)) tn_panic(217, 4781506571, 0, 0);
if (__builtin_expect(t_4 == 0, 0)) tn_panic(2, 4781506571, 0, 0);
if (__builtin_expect(t_4 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 4781506571, 0, 0);
v4 = (v0 % t_4);
int32_t t_5;
uint8_t t_6 = (v4 < 0);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_7), 0)) tn_panic(217, 4781506572, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, t_7, &t_8), 0)) tn_panic(217, 4781506572, 0, 0);
t_5 = t_8;
break;
}
default: {
t_5 = v4;
break;
}
}
v5 = t_5;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_9), 0)) tn_panic(217, 4781506573, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 4781506573, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, v5, &t_11), 0)) tn_panic(217, 4781506573, 0, 0);
int32_t t_12 = t_11 < v5 ? t_11 : v5;
return t_12;
}
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_13), 0)) tn_panic(217, 4781506575, 0, 0);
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
int64_t dr_1 = tn_del_in();
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(2, v5, &t_2), 0)) tn_panic(217, 4781506580, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v4, t_2, &t_3), 0)) tn_panic(217, 4781506580, 0, 0);
v10 = t_3;
int64_t a_4 = 0, n_4 = tn_range_len(a_4, v4, 4781506581);
tn_arr *t_4 = tn_arr_new(n_4, 4, 4781506581);
int32_t *o_4 = t_4->p;
struct c_mesh_reduce_281 c_mesh_reduce_281 = { a_4, o_4, v6, v10, v5, v1, v8 };
if (tn_par(w_mesh_reduce_268, &c_mesh_reduce_281, sizeof c_mesh_reduce_281, n_4, 61, 0)) {
} else {
for (int64_t i_4 = 0; i_4 < n_4; i_4++) {
v11 = a_4 + i_4;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v6, v10, &t_5), 0)) tn_panic(217, 4781506581, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v11, &t_6), 0)) tn_panic(217, 4781506581, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, v5, &t_7), 0)) tn_panic(217, 4781506581, 0, 0);
int32_t t_8 = f__texel_page_archive(t_7, v1, v8);
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(t_8, 4, &t_9), 0)) tn_panic(217, 4781506581, 0, 0);
o_4[i_4] = t_9;
}
}
v12 = t_4;
int32_t t_10 = v4;
int64_t l_11 = v12->len; void *d_11 = (void *)v12->p;
int64_t l_12 = v3->len; void *d_12 = (void *)v3->p;
int64_t l_13 = v0->len; void *d_13 = (void *)v0->p;
{
for (v13 = 0; v13 < t_10; v13++) { 
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v7, v10, &t_14), 0)) tn_panic(217, 4781506583, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, v13, &t_15), 0)) tn_panic(217, 4781506583, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(t_15, v5, &t_16), 0)) tn_panic(217, 4781506583, 0, 0);
int32_t t_17 = f__texel_page_archive(t_16, v2, v9);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(t_17, v1, &t_18), 0)) tn_panic(217, 4781506583, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(t_18, 4, &t_19), 0)) tn_panic(217, 4781506583, 0, 0);
v14 = t_19;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v13, v4, &t_20), 0)) tn_panic(217, 4781506584, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(t_20, 4, &t_21), 0)) tn_panic(217, 4781506584, 0, 0);
v15 = t_21;
int32_t t_22 = v4;
{
for (v16 = 0; v16 < t_22; v16++) { 
int64_t t_23 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_11, 0)) tn_panic(1, 4781506586, t_23, l_11);
int32_t t_24 = ((int32_t *)d_11)[t_23];
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v14, t_24, &t_25), 0)) tn_panic(217, 4781506586, 0, 0);
v17 = t_25;
int64_t t_26 = v15;
int64_t t_27 = v16;
int64_t t_28 = 4;
int64_t t_29 = t_27 * t_28;
int64_t t_30 = t_26 + t_29;
int64_t t_31 = INT64_C(0) + t_30;
int64_t t_32 = v17;
int64_t t_33 = INT64_C(0) + t_32;
if (__builtin_expect_with_probability(t_29 == (int32_t)t_29 && t_30 == (int32_t)t_30 && tn_fits_int(t_31, 0, 4) && tn_fits(t_31, 0, 4, l_12) && tn_fits_int(t_33, 0, 4) && tn_fits(t_33, 0, 4, l_13), 1, 1.0)) {
for (v18 = 0; v18 < 4; v18++) { 
int64_t t_34 = (((int64_t)v15 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
int32_t t_35 = ((tn_u8 *)d_13)[((int64_t)v17 + (int64_t)v18)];
((tn_u8 *)d_12)[t_34] = t_35;
}
} else {
for (v18 = 0; v18 < 4; v18++) { 
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(v16, 4, &t_36), 0)) tn_panic(217, 4781506587, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v15, t_36, &t_37), 0)) tn_panic(217, 4781506587, 0, 0);
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, v18, &t_38), 0)) tn_panic(217, 4781506587, 0, 0);
int64_t t_39 = (int64_t)t_38;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v17, v18, &t_40), 0)) tn_panic(217, 4781506587, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_13, 0)) tn_panic(1, 4781506587, t_41, l_13);
int32_t t_42 = ((tn_u8 *)d_13)[t_41];
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_12, 0)) tn_panic(1, 4781506587, t_39, l_12);
((tn_u8 *)d_12)[t_39] = t_42;
}

}

}

}

}

}

tn_release(mark); tn_del_out(dr_1);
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
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 4781506594, 0, 0);
v6 = (t_1 / 2);
int32_t t_2 = f__texel_page_archive(v1, v1, v4);
v7 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_3), 0)) tn_panic(217, 4781506596, 0, 0);
int32_t t_4 = (t_3 / 2);
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
{
for (v8 = 0; v8 < t_4; v8++) { 
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow((v8 * 2), v1, &t_7), 0)) tn_panic(217, 4781506597, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(t_7, 4, &t_8), 0)) tn_panic(217, 4781506597, 0, 0);
v9 = t_8;
int32_t t_9 = f__texel_page_archive(((v8 * 2) + 1), v2, v5);
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 4781506598, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, 4, &t_11), 0)) tn_panic(217, 4781506598, 0, 0);
v10 = t_11;
int32_t t_12 = v6;
{
for (v11 = 0; v11 < t_12; v11++) { 
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v11, 8, &t_13), 0)) tn_panic(217, 4781506600, 0, 0);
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
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(t_14, 4, &t_16), 0)) tn_panic(217, 4781506601, 0, 0);
v13 = t_16;
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v8, v6, &t_17), 0)) tn_panic(217, 4781506602, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v11, &t_18), 0)) tn_panic(217, 4781506602, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(t_18, 4, &t_19), 0)) tn_panic(217, 4781506602, 0, 0);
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
if (__builtin_expect_with_probability(tn_fits_int(t_21, 0, 4) && tn_fits(t_21, 0, 4, l_5) && t_24 == (int32_t)t_24 && tn_fits_int(t_25, 0, 4) && tn_fits(t_25, 0, 4, l_6) && t_28 == (int32_t)t_28 && tn_fits_int(t_29, 0, 4) && tn_fits(t_29, 0, 4, l_6) && t_32 == (int32_t)t_32 && tn_fits_int(t_33, 0, 4) && tn_fits(t_33, 0, 4, l_6) && t_36 == (int32_t)t_36 && tn_fits_int(t_37, 0, 4) && tn_fits(t_37, 0, 4, l_6), 1, 1.0)) {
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
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v14, v15, &t_44), 0)) tn_panic(217, 4781506603, 0, 0);
int64_t t_45 = (int64_t)t_44;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v9, v12, &t_46), 0)) tn_panic(217, 4781506603, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, v15, &t_47), 0)) tn_panic(217, 4781506603, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_6, 0)) tn_panic(1, 4781506603, t_48, l_6);
int32_t t_49 = ((tn_u8 *)d_6)[t_48];
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v9, v13, &t_50), 0)) tn_panic(217, 4781506603, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(t_50, v15, &t_51), 0)) tn_panic(217, 4781506603, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_6, 0)) tn_panic(1, 4781506603, t_52, l_6);
int32_t t_53 = ((tn_u8 *)d_6)[t_52];
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v10, v12, &t_54), 0)) tn_panic(217, 4781506603, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, v15, &t_55), 0)) tn_panic(217, 4781506603, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_6, 0)) tn_panic(1, 4781506603, t_56, l_6);
int32_t t_57 = ((tn_u8 *)d_6)[t_56];
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v10, v13, &t_58), 0)) tn_panic(217, 4781506603, 0, 0);
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, v15, &t_59), 0)) tn_panic(217, 4781506603, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_6, 0)) tn_panic(1, 4781506603, t_60, l_6);
int32_t t_61 = ((tn_u8 *)d_6)[t_60];
int32_t t_62 = ((((t_49 + t_53) + t_57) + t_61) + 2);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_5, 0)) tn_panic(1, 4781506603, t_45, l_5);
((tn_u8 *)d_5)[t_45] = (t_62 / 4);
}

}

}

}

}

}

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
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 256, l_2), 1, 1.0)) {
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
static tn_arr * f__guesses_page_mips(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
tn_arr * t_1 = tn_arr_fill((4096 + 1), &(int32_t){ 0 }, 4, 17280532514);
v1 = t_1;
v2 = 0;
int32_t t_2 = (4096 + 1);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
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
int64_t dr_1 = tn_del_in();
if ((v2 < 2)) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
int64_t a_2 = 0, n_2 = tn_range_len(a_2, 256, 17280532538);
tn_arr *t_2 = tn_arr_new(n_2, 8, 17280532538);
double *o_2 = t_2->p;
struct c_mesh_reduce_282 c_mesh_reduce_282 = { a_2, o_2 };
if (tn_par(w_mesh_reduce_269, &c_mesh_reduce_282, sizeof c_mesh_reduce_282, n_2, 7, 0)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v4 = a_2 + i_2;
o_2[i_2] = (((double)v4) / (255.0));
}
}
v5 = t_2;
tn_arr * t_3;
uint8_t t_4 = v3;
switch (t_4) {
case INT64_C(1):
{
tn_arr * t_5 = f__lights_page_mips();
t_3 = t_5;
break;
}
default: {
t_3 = v5;
break;
}
}
v6 = t_3;
tn_arr * t_6;
uint8_t t_7 = v3;
switch (t_7) {
case INT64_C(1):
{
tn_arr * t_8 = f__guesses_page_mips(v6);
t_6 = t_8;
break;
}
default: {
tn_arr * t_9 = tn_del_arr_new(0, 1, 4, 3773, 17280532540);
((int32_t *)t_9->p)[0] = 0;
t_6 = t_9;
break;
}
}
v7 = t_6;
v8 = 0;
v9 = v1;
int32_t t_10 = v2;
{
for (v10 = 1; v10 < t_10; v10++) { 
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v9, v9, &t_11), 0)) tn_panic(217, 17280532544, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(t_11, 4, &t_12), 0)) tn_panic(217, 17280532544, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v8, t_12, &t_13), 0)) tn_panic(217, 17280532544, 0, 0);
v11 = t_13;
int32_t t_14 = (v9 / 2);
int32_t t_15 = t_14 > 1 ? t_14 : 1;
int32_t t_16 = t_15;
{
for (v12 = 0; v12 < t_16; v12++) { 
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow((v12 * 2), v9, &t_17), 0)) tn_panic(217, 17280532546, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(t_17, 4, &t_18), 0)) tn_panic(217, 17280532546, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v8, t_18, &t_19), 0)) tn_panic(217, 17280532546, 0, 0);
v13 = t_19;
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(v9, 1, &t_20), 0)) tn_panic(217, 17280532547, 0, 0);
int32_t t_21 = ((v12 * 2) + 1);
int32_t t_22 = t_21 < t_20 ? t_21 : t_20;
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(t_22, v9, &t_23), 0)) tn_panic(217, 17280532547, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(t_23, 4, &t_24), 0)) tn_panic(217, 17280532547, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v8, t_24, &t_25), 0)) tn_panic(217, 17280532547, 0, 0);
v14 = t_25;
int32_t t_26 = (v9 / 2);
int32_t t_27 = t_26 > 1 ? t_26 : 1;
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v12, t_27, &t_28), 0)) tn_panic(217, 17280532548, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(t_28, 4, &t_29), 0)) tn_panic(217, 17280532548, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v11, t_29, &t_30), 0)) tn_panic(217, 17280532548, 0, 0);
v15 = t_30;
if (v3) {
f__light_row(v0, v13, v14, v15, v9, v6, v7, v5);
} else {
f__even_row(v0, v13, v14, v15, v9, v5);
}
}

}

v8 = v11;
int32_t t_31 = (v9 / 2);
int32_t t_32 = t_31 > 1 ? t_31 : 1;
v9 = t_32;
}

}

tn_release(mark); tn_del_out(dr_1);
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
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v7->len; void *d_5 = (void *)v7->p;
int64_t l_6 = v5->len; void *d_6 = (void *)v5->p;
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
if (__builtin_expect_with_probability(t_38 == (int32_t)t_38 && tn_fits_int(t_39, 0, 3) && tn_fits(t_39, 0, 3, l_4) && t_42 == (int32_t)t_42 && tn_fits_int(t_43, 0, 3) && tn_fits(t_43, 0, 3, l_4) && t_46 == (int32_t)t_46 && tn_fits_int(t_47, 0, 3) && tn_fits(t_47, 0, 3, l_4) && t_50 == (int32_t)t_50 && tn_fits_int(t_51, 0, 3) && tn_fits(t_51, 0, 3, l_4) && t_55 == (int32_t)t_55 && t_56 == (int32_t)t_56 && tn_fits_int(t_57, 0, 3) && tn_fits(t_57, 0, 3, l_4), 1, 1.0)) {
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
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v5->len; void *d_5 = (void *)v5->p;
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
if (__builtin_expect_with_probability(tn_fits_int(t_35, 0, 4) && tn_fits(t_35, 0, 4, l_4), 1, 1.0)) {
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
if (__builtin_expect_with_probability(tn_fits_int(t_40, 0, 3) && tn_fits(t_40, 0, 3, l_4) && tn_fits_int(t_42, 0, 3) && tn_fits(t_42, 0, 3, l_4) && tn_fits_int(t_44, 0, 3) && tn_fits(t_44, 0, 3, l_4) && tn_fits_int(t_46, 0, 3) && tn_fits(t_46, 0, 3, l_4) && tn_fits_int(t_48, 0, 3) && tn_fits(t_48, 0, 3, l_4) && tn_fits_int(t_50, 0, 3) && tn_fits(t_50, 0, 3, l_4) && tn_fits_int(t_52, 0, 3) && tn_fits(t_52, 0, 3, l_4) && tn_fits_int(t_54, 0, 3) && tn_fits(t_54, 0, 3, l_4) && tn_fits_int(t_56, 0, 3) && tn_fits(t_56, 0, 3, l_4), 1, 1.0)) {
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
static inline int32_t f_next_texture_residency(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1 = v1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
{
for (v3 = 0; v3 < t_1; v3++) { 
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_3), 0)) tn_panic(217, 41875931146, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, v3, &t_4), 0)) tn_panic(217, 41875931146, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(t_4, v2, &t_5), 0)) tn_panic(217, 41875931146, 0, 0);
v4 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v4, v2, &t_6), 0)) tn_panic(217, 41875931147, 0, 0);
int32_t t_7 = t_6;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v4, t_7, l_2), 1, 1.0)) {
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
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t_1, t_4, l_5), 1, 1.0)) {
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_10, l_11), 1, 1.0)) {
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

tn_arr * t_15 = tn_del_arr_new(0, 6, 4, 3773, 126500208709);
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
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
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
static inline void f__changed_virtual_pages(S_virtual_pages_Pages * v0, int64_t v1) {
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
static inline int64_t f__write_row(S_virtual_pages_Table * v0, S_virtual_pages_Pages * v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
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
int64_t l_2 = v2->len; void *d_2 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v3, t_1, l_2), 1, 1.0)) {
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
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t_22, t_21, l_6), 1, 1.0)) {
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
if (__builtin_expect_with_probability(tn_fits_int(t_36, v3, t_34) && tn_fits(t_36, v3, t_34, l_37) && tn_fits(INT64_C(0), v3, t_34, l_6) && tn_fits_int(t_39, v3, t_34) && tn_fits(t_39, v3, t_34, l_40) && tn_counts_in(v20, INT64_C(1), v3, t_34), 1, 1.0)) {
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
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v1->f0;
int64_t t_3 = (int64_t)7;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 126500208941, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
if ((v2 == t_4)) {
int64_t t_5 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_5;
}
tn_arr * t_6 = v1->f0;
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 126500208942, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 126500208942, t_8, 4);
v3 = ((int32_t)t_8);
tn_arr * t_9 = v1->f0;
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 126500208943, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 126500208943, t_11, 4);
v4 = ((int32_t)t_11);
int32_t t_12 = v0->f2;
tn_arr * t_13 = tn_arr_fill(t_12, &(int32_t){ 0 }, 4, 126500208944);
v5 = t_13;
int32_t t_14;
uint8_t t_15 = (v2 < INT64_C(0));
switch (t_15) {
case INT64_C(1):
{
t_14 = (-1);
break;
}
default: {
int32_t t_16 = f_changes_since(v1, v2, 128);
t_14 = t_16;
break;
}
}
v6 = t_14;
v7 = INT64_C(0);
uint8_t t_17 = (v6 > 0);
if (t_17) {
int32_t t_18 = v0->f2;
int32_t t_19 = v0->f3;
uint8_t t_20 = f__few_virtual_pages(v0, v1, v2, v6, ((((int64_t)((int64_t)t_18)) * ((int64_t)((int64_t)t_19))) * ((int64_t)((int64_t)v4))));
t_17 = t_20;
}
if (t_17) {
int32_t t_21 = v6;
{
for (v8 = 0; v8 < t_21; v8++) { 
tn_arr * t_22 = v1->f3;
int64_t t_23 = ((v2 + INT64_C(1)) + ((int64_t)((int64_t)v8)));
int64_t t_24 = ((int64_t)INT64_C(512));
int64_t t_25 = (int64_t)((int32_t)(t_23 % t_24));
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_22->len, 0)) tn_panic(1, 126500208949, t_25, t_22->len);
int64_t t_26 = ((int64_t *)t_22->p)[t_25];
v9 = t_26;
int32_t t_27 = f_level_of(v9);
v10 = t_27;
int32_t t_28 = f_x_of(v9);
int64_t t_29 = ((int64_t)((uint64_t)((int64_t)((int64_t)t_28)) << (v10 & 63)));
if (__builtin_expect((int32_t)t_29 != t_29, 0)) tn_panic(17, 126500208951, t_29, 4);
v11 = ((int32_t)t_29);
int32_t t_30 = f_x_of(v9);
int32_t t_31 = v0->f2;
int64_t t_32 = ((int64_t)((uint64_t)(((int64_t)((int64_t)t_30)) + INT64_C(1)) << (v10 & 63)));
int64_t t_33 = ((int64_t)((int64_t)t_31));
int64_t t_34 = t_33 < t_32 ? t_33 : t_32;
if (__builtin_expect((int32_t)t_34 != t_34, 0)) tn_panic(17, 126500208952, t_34, 4);
v12 = ((int32_t)t_34);
int32_t t_35 = f_y_of(v9);
int64_t t_36 = ((int64_t)((uint64_t)((int64_t)((int64_t)t_35)) << (v10 & 63)));
if (__builtin_expect((int32_t)t_36 != t_36, 0)) tn_panic(17, 126500208953, t_36, 4);
v13 = ((int32_t)t_36);
int32_t t_37 = f_y_of(v9);
int32_t t_38 = v0->f3;
int64_t t_39 = ((int64_t)((uint64_t)(((int64_t)((int64_t)t_37)) + INT64_C(1)) << (v10 & 63)));
int64_t t_40 = ((int64_t)((int64_t)t_38));
int64_t t_41 = t_40 < t_39 ? t_40 : t_39;
if (__builtin_expect((int32_t)t_41 != t_41, 0)) tn_panic(17, 126500208954, t_41, 4);
v14 = ((int32_t)t_41);
int32_t t_42 = v14;
{
for (v15 = v13; v15 < t_42; v15++) { 
int32_t t_43 = f_layer_of(v9);
int64_t t_44 = f__write_row(v0, v1, v5, v11, v12, v15, t_43, v3);
v7 = (v7 + t_44);
}

}

}

}

int64_t t_45 = v7;
tn_release(mark); tn_del_out(dr_1); return t_45;
}
int32_t t_46 = v4;
{
for (v16 = 0; v16 < t_46; v16++) { 
int32_t t_47 = v0->f3;
int32_t t_48 = t_47;
{
for (v17 = 0; v17 < t_48; v17++) { 
int32_t t_49 = v0->f2;
int64_t t_50 = f__write_row(v0, v1, v5, 0, t_49, v17, v16, v3);
v7 = (v7 + t_50);
}

}

}

}

int64_t t_51 = v7;
tn_release(mark); tn_del_out(dr_1); return t_51;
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
int64_t l_1 = v3->len; void *d_1 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 7, l_1), 1, 1.0)) {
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
struct c_mesh_reduce_283 c_mesh_reduce_283 = { p_18, o_18 };
if (tn_par(w_mesh_reduce_270, &c_mesh_reduce_283, sizeof c_mesh_reduce_283, n_18, 17, 0)) {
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
c_mesh_reduce_284 q_1 = { 0 };
s_mesh_reduce_14(&q_1, v0, 0);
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
int64_t l_1 = v4->len; void *d_1 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 6, l_1), 1, 1.0)) {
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
c_mesh_reduce_285 q_30 = { 0 };
s_mesh_reduce_15(&q_30, v7, 1);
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
int64_t l_25 = v3->len; void *d_25 = (void *)v3->p;
if (tn_counts_in(v4, INT64_C(1), 0, 4)) {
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
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 3773, 13404995700);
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
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->f0;
int32_t t_3 = v1->f1;
int32_t t_4 = v1->f2;
int32_t t_5 = v1->f3;
int32_t t_6 = v1->f4;
int32_t t_7 = v1->f5;
int32_t t_8 = v1->f6;
int32_t t_9 = v1->f7;
int32_t t_10 = v1->f8;
tn_arr * t_11 = v1->f9;
int32_t t_12 = t_11->len;
tn_arr * t_13 = tn_del_arr_new(0, 10, 8, 3777, 13404995704);
((int64_t *)t_13->p)[0] = ((int64_t)t_2);
((int64_t *)t_13->p)[1] = ((int64_t)t_3);
((int64_t *)t_13->p)[2] = ((int64_t)t_4);
((int64_t *)t_13->p)[3] = ((int64_t)t_5);
((int64_t *)t_13->p)[4] = ((int64_t)t_6);
((int64_t *)t_13->p)[5] = ((int64_t)t_7);
((int64_t *)t_13->p)[6] = ((int64_t)t_8);
((int64_t *)t_13->p)[7] = ((int64_t)t_9);
((int64_t *)t_13->p)[8] = ((int64_t)t_10);
((int64_t *)t_13->p)[9] = ((int64_t)t_12);
v3 = t_13;
v4 = INT64_C(0);
tn_arr * t_14 = v1->f9;
tn_arr * t_15 = t_14;
for (int64_t it_15 = 0; it_15 < t_15->len; it_15++) { 
v5 = ((int32_t *)t_15->p)[it_15];
tn_del_alive(v3, 0, 13404995707);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)v5);
v4 = (v4 + ((int64_t)v5));
}


int32_t t_16 = v2->len;
int64_t t_17 = ((int64_t)((int64_t)t_16));
if (__builtin_expect(!(v4 <= t_17), 0)) tn_assert_cmp(13404995710, tn_str_int(v4), tn_str_int(t_17));
void * t_18 = v0->f0;
int32_t t_19 = v2->len;
tn_str * t_20 = v1->f10;
int64_t t_21 = f_make_of(t_18, 64, INT64_C(0), v3, v2, ((int64_t)t_19), t_20);
if (__builtin_expect((int32_t)t_21 != t_21, 0)) tn_panic(17, 13404995711, t_21, 4);
int32_t t_22 = ((int32_t)t_21);
tn_release(mark); tn_del_out(dr_1); return t_22;
}
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 66, ((int64_t)v1), INT64_C(0));
}
static void f_update_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, tn_arr * v6, int32_t v7) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 6, 8, 3777, 13404995720);
((int64_t *)t_3->p)[0] = INT64_C(0);
((int64_t *)t_3->p)[1] = ((int64_t)v2);
((int64_t *)t_3->p)[2] = ((int64_t)v3);
((int64_t *)t_3->p)[3] = ((int64_t)v4);
((int64_t *)t_3->p)[4] = ((int64_t)v5);
((int64_t *)t_3->p)[5] = ((int64_t)v7);
int32_t t_4 = v6->len;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
int64_t t_6 = f_make_of(t_2, 65, ((int64_t)v1), t_3, v6, ((int64_t)t_4), ((tn_str *)&s_5));
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_update_region(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_Region v2, tn_arr * v3) {
tn_arr * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2.f2;
int32_t t_3 = v2.f3;
int32_t t_4 = v2.f5;
int32_t t_5 = v2.f6;
int32_t t_6 = v2.f8;
int32_t t_7 = v2.f0;
int32_t t_8 = v2.f1;
int32_t t_9 = v2.f4;
int32_t t_10 = v2.f7;
int32_t t_11 = v2.f9;
uint8_t t_12 = v2.f10;
int64_t t_13 = f_yes_gpu(t_12);
tn_arr * t_14 = tn_del_arr_new(0, 12, 8, 3777, 13404995738);
((int64_t *)t_14->p)[0] = INT64_C(1);
((int64_t *)t_14->p)[1] = ((int64_t)t_2);
((int64_t *)t_14->p)[2] = ((int64_t)t_3);
((int64_t *)t_14->p)[3] = ((int64_t)t_4);
((int64_t *)t_14->p)[4] = ((int64_t)t_5);
((int64_t *)t_14->p)[5] = ((int64_t)t_6);
((int64_t *)t_14->p)[6] = ((int64_t)t_7);
((int64_t *)t_14->p)[7] = ((int64_t)t_8);
((int64_t *)t_14->p)[8] = ((int64_t)t_9);
((int64_t *)t_14->p)[9] = ((int64_t)t_10);
((int64_t *)t_14->p)[10] = ((int64_t)t_11);
((int64_t *)t_14->p)[11] = t_13;
v4 = t_14;
void * t_15 = v0->f0;
int32_t t_16 = v3->len;
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
int64_t t_18 = f_make_of(t_15, 65, ((int64_t)v1), v4, v3, ((int64_t)t_16), ((tn_str *)&s_17));
uint8_t t_19 = (t_18 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_19;
}
static E_5baa3b28 f_texture_info(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 13404995751);
v2 = t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 67, ((int64_t)v1), INT64_C(0), v2, INT64_C(40));
if ((t_4 == INT64_C(0))) {
E_5baa3b28 t_5 = ((E_5baa3b28){ .tag = 1 });
tn_release(mark); tn_del_out(dr_1); return t_5;
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 13404995753, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 13404995753, t_7, 4);
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 13404995753, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 13404995753, t_9, 4);
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 13404995753, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 13404995753, t_11, 4);
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 13404995753, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 13404995753, t_13, 4);
int64_t t_14 = (int64_t)4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 13404995753, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
S_gpu_draw_TextureInfo t_16 = (S_gpu_draw_TextureInfo){ .f0 = ((int32_t)t_7), .f1 = ((int32_t)t_9), .f2 = ((int32_t)t_11), .f3 = ((int32_t)t_13), .f4 = (t_15 != INT64_C(0)) };
E_5baa3b28 t_17 = ((E_5baa3b28){ .tag = 0, .v0_0 = t_16 });
tn_release(mark); tn_del_out(dr_1); return t_17;
}
static inline uint8_t f_copy_to_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, uint8_t v7, int32_t v8) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_yes_gpu(v7);
tn_arr * t_4 = tn_del_arr_new(0, 6, 8, 3777, 13404995758);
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 6, 8, 3777, 13404995776);
((int64_t *)t_3->p)[0] = ((int64_t)v2);
((int64_t *)t_3->p)[1] = ((int64_t)v3);
((int64_t *)t_3->p)[2] = ((int64_t)v4);
((int64_t *)t_3->p)[3] = ((int64_t)v5);
((int64_t *)t_3->p)[4] = ((int64_t)v6);
((int64_t *)t_3->p)[5] = ((int64_t)v7);
int64_t t_4 = f_row_gpu(t_2, 71, ((int64_t)v1), INT64_C(0), t_3);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 13404995776, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); tn_del_out(dr_1); return t_5;
}
static void f_destroy_view(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 72, ((int64_t)v1), INT64_C(0));
}
static inline S_gpu_draw_SamplerDesc * f_sampler_desc(int32_t v0, int32_t v1, int32_t v2) {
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
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->f0;
int32_t t_3 = v1->f1;
int32_t t_4 = v1->f2;
int32_t t_5 = v1->f3;
int32_t t_6 = v1->f4;
int32_t t_7 = v1->f5;
float t_8 = v1->f6;
int64_t t_9 = f_bits_gpu(t_8);
float t_10 = v1->f7;
int64_t t_11 = f_bits_gpu(t_10);
float t_12 = v1->f8;
int64_t t_13 = f_bits_gpu(t_12);
float t_14 = v1->f9;
int64_t t_15 = f_bits_gpu(t_14);
uint8_t t_16 = v1->f10;
int64_t t_17 = f_yes_gpu(t_16);
int32_t t_18 = v1->f11;
tn_arr * t_19 = tn_del_arr_new(0, 12, 8, 3777, 13404995825);
((int64_t *)t_19->p)[0] = ((int64_t)t_2);
((int64_t *)t_19->p)[1] = ((int64_t)t_3);
((int64_t *)t_19->p)[2] = ((int64_t)t_4);
((int64_t *)t_19->p)[3] = ((int64_t)t_5);
((int64_t *)t_19->p)[4] = ((int64_t)t_6);
((int64_t *)t_19->p)[5] = ((int64_t)t_7);
((int64_t *)t_19->p)[6] = t_9;
((int64_t *)t_19->p)[7] = t_11;
((int64_t *)t_19->p)[8] = t_13;
((int64_t *)t_19->p)[9] = t_15;
((int64_t *)t_19->p)[10] = t_17;
((int64_t *)t_19->p)[11] = ((int64_t)t_18);
v2 = t_19;
void * t_20 = v0->f0;
int64_t t_21 = f_row_gpu(t_20, 73, INT64_C(0), INT64_C(0), v2);
if (__builtin_expect((int32_t)t_21 != t_21, 0)) tn_panic(17, 13404995826, t_21, 4);
int32_t t_22 = ((int32_t)t_21);
tn_release(mark); tn_del_out(dr_1); return t_22;
}
static void f_destroy_sampler(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 74, ((int64_t)v1), INT64_C(0));
}
static inline S_gpu_draw_ShaderDesc * f_shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5) {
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
tn_arr * t_9 = tn_del_arr_new(0, 5, 8, 3777, 13404995855);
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
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 13404995860, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
static inline int64_t f_shader_later(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1) {
int64_t t_1 = f__shader_gpu_draw(v0, 76, v1);
return t_1;
}
static inline int32_t f_poll(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 80, v1, INT64_C(0));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 13404995870, t_2, 4);
return ((int32_t)t_2);
}
static void f_destroy_shader(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 77, ((int64_t)v1), INT64_C(0));
}
static void f_set_prelude(S_gpu_Gpu * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 3777, 13404995879);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 84, INT64_C(0), t_3, t_4, INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3) {
tn_arr * t_1 = tn_del_arr_new(0, 1, 4, 3773, 13404995938);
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
if (__builtin_expect(!t_3, 0)) tn_panic(8, 13404995942, 0, 0);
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
tn_arr * t_35 = tn_del_arr_new(0, 18, 8, 3777, 13404995943);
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
tn_del_alive(v3, 0, 13404995944);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)v4);
}


tn_arr * t_38 = v2->f1;
tn_arr * t_39 = t_38;
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) { 
v5 = ((S_gpu_draw_Attribute *)t_39->p)[it_39];
int32_t t_40 = v5.f0;
tn_del_alive(v3, 0, 13404995946);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_40);
int32_t t_41 = v5.f1;
tn_del_alive(v3, 0, 13404995947);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_41);
int32_t t_42 = v5.f2;
tn_del_alive(v3, 0, 13404995948);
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
int64_t t_2 = f__pipeline(v0, 78, v1);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 13404995954, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
tn_release(mark); tn_del_out(dr_1); return t_3;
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
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 13404995971, t_2, 4);
return ((int32_t)t_2);
}
static inline S_gpu_draw_BuildStats f_build_stats(S_gpu_Gpu * v0) {
tn_arr * v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_fill(7, &(int64_t){ INT64_C(0) }, 8, 13404995985);
v1 = t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 83, INT64_C(0), INT64_C(0), v1, INT64_C(56));
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 13404995987, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 13404995987, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 13404995987, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 13404995987, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
int64_t t_13 = (int64_t)4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 13404995987, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
int64_t t_15 = (int64_t)5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 13404995987, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
int64_t t_17 = (int64_t)6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 13404995987, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
S_gpu_draw_BuildStats t_19 = (S_gpu_draw_BuildStats){ .f0 = t_6, .f1 = t_8, .f2 = t_10, .f3 = t_12, .f4 = (((double)t_14) * (1e-6)), .f5 = (((double)t_16) * (1e-6)), .f6 = t_18 };
S_gpu_draw_BuildStats t_20 = t_19;
tn_release(mark); tn_del_out(dr_1); return t_20;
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
tn_arr * t_21 = tn_del_arr_new(0, 10, 8, 3777, 13404996010);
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
static inline S_gpu_draw_Attachment * f_attachment(int32_t v0, int32_t v1, int32_t v2) {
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
tn_del_alive(v0, 0, 13404996033);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = ((int64_t)t_1);
int32_t t_2 = v1->f1;
int32_t t_3 = v1->f2;
int64_t t_4 = f_pair_gpu(((int64_t)t_2), ((int64_t)t_3));
tn_del_alive(v0, 0, 13404996034);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_4;
uint8_t t_5 = v1->f3;
int64_t t_6 = f_yes_gpu(t_5);
tn_del_alive(v0, 0, 13404996035);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_6;
float t_7 = v1->f4;
int64_t t_8 = f_bits_gpu(t_7);
float t_9 = v1->f5;
int64_t t_10 = f_bits_gpu(t_9);
int64_t t_11 = f_pair_gpu(t_8, t_10);
tn_del_alive(v0, 0, 13404996036);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_11;
float t_12 = v1->f6;
int64_t t_13 = f_bits_gpu(t_12);
float t_14 = v1->f7;
int64_t t_15 = f_bits_gpu(t_14);
int64_t t_16 = f_pair_gpu(t_13, t_15);
tn_del_alive(v0, 0, 13404996037);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_16;
int32_t t_17 = v1->f8;
tn_del_alive(v0, 0, 13404996038);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = ((int64_t)t_17);
int32_t t_18 = v1->f9;
int32_t t_19 = v1->f10;
int64_t t_20 = f_pair_gpu(((int64_t)t_18), ((int64_t)t_19));
tn_del_alive(v0, 0, 13404996039);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_20;
}
static inline uint8_t f_begin_targets(S_gpu_Gpu * v0, tn_arr * v1, S_gpu_draw_Attachment * v2, float v3, uint8_t v4) {
tn_arr * v5;
S_gpu_draw_Attachment * v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->len;
if (__builtin_expect(!(t_2 <= 4), 0)) tn_assert_cmp(13404996044, tn_str_int(t_2), tn_str_int(4));
int32_t t_3 = v1->len;
int64_t t_4 = f_bits_gpu(v3);
int64_t t_5 = f_yes_gpu(v4);
tn_arr * t_6 = tn_del_arr_new(0, 3, 8, 3777, 13404996045);
((int64_t *)t_6->p)[0] = ((int64_t)t_3);
((int64_t *)t_6->p)[1] = t_4;
((int64_t *)t_6->p)[2] = t_5;
v5 = t_6;
f__attach_gpu_draw(v5, v2);
tn_arr * t_7 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v6 = ((S_gpu_draw_Attachment * *)t_7->p)[it_7];
tn_ks = &sv0; tn_ksd = 0;
f__attach_gpu_draw(v5, v6);
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
void * t_10 = v0->f0;
int64_t t_11 = f_row_gpu(t_10, 86, INT64_C(0), INT64_C(0), v5);
uint8_t t_12 = (t_11 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_12;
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_pair_gpu(v1, v4);
int64_t t_4 = f_pair_gpu(v2, v3);
tn_arr * t_5 = tn_del_arr_new(0, 1, 8, 3777, 13404996112);
((int64_t *)t_5->p)[0] = t_4;
void * t_6 = f_nothing_gpu();
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
int64_t t_8 = f_make_gpu(t_2, 97, t_3, t_5, t_6, INT64_C(0), ((tn_str *)&s_7));
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_draw_checked(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, uint8_t v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_pair_gpu(v1, v4);
int64_t t_4 = f_pair_gpu(v2, v3);
int64_t t_5 = f_yes_gpu(v5);
tn_arr * t_6 = tn_del_arr_new(0, 1, 8, 3777, 13404996117);
((int64_t *)t_6->p)[0] = t_5;
int64_t t_7 = f_row_gpu(t_2, 98, t_3, t_4, t_6);
uint8_t t_8 = (t_7 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_8;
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 5, 8, 3777, 13404996132);
((int64_t *)t_3->p)[0] = v2;
((int64_t *)t_3->p)[1] = v3;
((int64_t *)t_3->p)[2] = ((int64_t)v5);
((int64_t *)t_3->p)[3] = ((int64_t)v6);
((int64_t *)t_3->p)[4] = ((int64_t)v7);
int32_t t_4 = v4->len;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
int64_t t_6 = f_make_of(t_2, 101, v1, t_3, v4, ((int64_t)t_4), ((tn_str *)&s_5));
uint8_t t_7 = (t_6 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_7;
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 3777, 13404996145);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 103, INT64_C(0), t_3, t_4, INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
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
tn_arr * t_2 = tn_del_arr_new(0, 3, 8, 3777, 13421772843);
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
tn_del_alive(v3, 0, 13421772845);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_6;
int64_t t_7 = v4.f1;
tn_del_alive(v3, 0, 13421772846);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_7;
int64_t t_8 = v4.f3;
tn_del_alive(v3, 0, 13421772847);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_8;
int64_t t_9 = v4.f5;
tn_del_alive(v3, 0, 13421772848);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_9;
int64_t t_10 = v4.f7;
tn_del_alive(v3, 0, 13421772849);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_10;
int32_t t_11 = v4.f2;
int32_t t_12 = v4.f6;
int64_t t_13 = f_pair_gpu(((int64_t)t_11), ((int64_t)t_12));
tn_del_alive(v3, 0, 13421772850);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_13;
uint8_t t_14 = v4.f8;
int64_t t_15 = f_yes_gpu(t_14);
tn_del_alive(v3, 0, 13421772851);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = t_15;
}


return v3;
}
static inline int32_t f_create_bottom(S_gpu_Gpu * v0, tn_arr * v1, int32_t v2, int64_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = f__geometries(v1, v2, v3);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 128, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 13421772858, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline uint8_t f_refit_bottom(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = f__geometries(v2, v3, INT64_C(0));
int64_t t_4 = f_row_gpu(t_2, 131, ((int64_t)v1), INT64_C(0), t_3);
uint8_t t_5 = (t_4 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_5;
}
static inline uint8_t f_compact_bottom(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 132, ((int64_t)v1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int32_t f_create_top(S_gpu_Gpu * v0, int64_t v1, int32_t v2, int64_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 3777, 13421772872);
((int64_t *)t_3->p)[0] = v1;
((int64_t *)t_3->p)[1] = ((int64_t)v2);
((int64_t *)t_3->p)[2] = v3;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 129, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 13421772872, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static void f_put_instance(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
int32_t v7;
int32_t v8;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(15, v1, &t_1), 0)) tn_panic(217, 13421772879, 0, 0);
v7 = t_1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t t_4 = v7;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(tn_fits_int(t_5, 0, 12) && tn_fits(t_5, 0, 12, l_2) && tn_fits(INT64_C(0), 0, 12, l_3), 1, 1.0)) {
for (v8 = 0; v8 < 12; v8++) { 
int64_t t_6 = ((int64_t)v7 + (int64_t)v8);
float t_7 = ((float *)d_3)[(int64_t)v8];
int64_t t_8 = f_bits_gpu(t_7);
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 13421772880, t_8, 5);
((uint32_t *)d_2)[t_6] = t_8;
}
} else {
for (v8 = 0; v8 < 12; v8++) { 
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_9), 0)) tn_panic(217, 13421772880, 0, 0);
int64_t t_10 = (int64_t)t_9;
int64_t t_11 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 13421772880, t_11, l_3);
float t_12 = ((float *)d_3)[t_11];
int64_t t_13 = f_bits_gpu(t_12);
if (__builtin_expect((uint32_t)t_13 != t_13, 0)) tn_panic(17, 13421772880, t_13, 5);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_2, 0)) tn_panic(1, 13421772880, t_10, l_2);
((uint32_t *)d_2)[t_10] = t_13;
}

}

int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v7, 12, &t_14), 0)) tn_panic(217, 13421772881, 0, 0);
int64_t t_15 = (int64_t)t_14;
int64_t t_16 = ((int64_t)v3);
if (__builtin_expect((uint32_t)t_16 != t_16, 0)) tn_panic(17, 13421772881, t_16, 5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 13421772881, t_15, v0->len);
((uint32_t *)v0->p)[t_15] = t_16;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v7, 13, &t_17), 0)) tn_panic(217, 13421772882, 0, 0);
int64_t t_18 = (int64_t)t_17;
int64_t t_19 = (((int64_t)v4) | ((int64_t)((uint64_t)((int64_t)v5) << (8 & 63))));
if (__builtin_expect((uint32_t)t_19 != t_19, 0)) tn_panic(17, 13421772882, t_19, 5);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 13421772882, t_18, v0->len);
((uint32_t *)v0->p)[t_18] = t_19;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v7, 14, &t_20), 0)) tn_panic(217, 13421772883, 0, 0);
int64_t t_21 = (int64_t)t_20;
int64_t t_22 = ((int64_t)v6);
if (__builtin_expect((uint32_t)t_22 != t_22, 0)) tn_panic(17, 13421772883, t_22, 5);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 13421772883, t_21, v0->len);
((uint32_t *)v0->p)[t_21] = t_22;
}
static inline uint8_t f_build_top(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, uint8_t v4) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(15, v3, &t_1), 0)) tn_panic(217, 13421772888, 0, 0);
int32_t t_2 = v2->len;
if (__builtin_expect(!(t_1 <= t_2), 0)) tn_assert_cmp(13421772888, tn_str_int(t_1), tn_str_int(t_2));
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
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 13421772914);
v2 = t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 134, ((int64_t)v1), INT64_C(0), v2, INT64_C(64));
if ((t_4 == INT64_C(0))) {
E_a2330f58 t_5 = ((E_a2330f58){ .tag = 1 });
tn_release(mark); tn_del_out(dr_1); return t_5;
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 13421772916, t_9, 4);
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
int64_t t_14 = (int64_t)4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
int64_t t_16 = (int64_t)5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_16, v2->len);
int64_t t_17 = ((int64_t *)v2->p)[t_16];
int64_t t_18 = (int64_t)6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_18, v2->len);
int64_t t_19 = ((int64_t *)v2->p)[t_18];
int64_t t_20 = (int64_t)7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 13421772916, t_20, v2->len);
int64_t t_21 = ((int64_t *)v2->p)[t_20];
S_gpu_rays_AccelInfo t_22 = (S_gpu_rays_AccelInfo){ .f0 = (t_7 != INT64_C(0)), .f1 = ((int32_t)t_9), .f2 = t_11, .f3 = t_13, .f4 = t_15, .f5 = t_17, .f6 = t_19, .f7 = t_21 };
E_a2330f58 t_23 = ((E_a2330f58){ .tag = 0, .v0_0 = t_22 });
tn_release(mark); tn_del_out(dr_1); return t_23;
}
static tn_arr * f_ray_stats(S_gpu_Gpu * v0) {
tn_arr * v1;
tn_arr * t_1 = tn_arr_fill(11, &(int64_t){ INT64_C(0) }, 8, 13421772922);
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 3777, 13421772935);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 137, ((int64_t)v1), t_3, t_4, INT64_C(0), v2);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 13421772935, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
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
tn_arr * t_2 = tn_arr_slice(t_1, 0, INT64_MAX, 4, 13421772973);
v2 = t_2;
int32_t t_3 = v1->f5;
if ((t_3 != 0)) {
tn_arr * t_4 = v1->f6;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(56, t_7, &t_8), 0)) tn_panic(217, 13421772975, 0, 0);
if (__builtin_expect(!(t_5 == t_8), 0)) tn_assert_cmp(13421772975, tn_str_int(t_5), tn_str_int(t_8));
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
tn_arr * t_18 = tn_del_arr_new(0, 5, 8, 3777, 13421772978);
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
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 3777, 13438550061);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f__named_gpu_trace(t_2, 161, INT64_C(0), t_3, t_4, INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static tn_arr * f_take_timeline(S_gpu_Gpu * v0) {
tn_arr * v1;
tn_arr * v2;
S_gpu_trace_FramePasses * v3;
int32_t v4;
int32_t v5;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 13438550066);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 13438550066);
#endif
v1 = t_1;
tn_arr * t_2 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 13438550067);
v2 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (;;) { tn_release(m_3); tn_del_round(dr_4);
void * t_5 = v0->f0;
int64_t t_6 = f_answer_gpu(t_5, 162, INT64_C(0), INT64_C(0), v2, INT64_C(40));
if (!(t_6 != INT64_C(0))) break;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550069, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550069, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
double t_11 = f__ms_gpu_trace(t_10);
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550069, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 13438550069, t_13, 4);
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550069, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 13438550069, t_15, 4);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new_in(&sv0, 0, 8, 13438550069);
#else
tn_arr * t_16 = tn_arr_new_in(&sv0, 0, 4, 13438550069);
#endif
S_gpu_trace_FramePasses * t_17 = tn_alloc_in(&sv0, sizeof(S_gpu_trace_FramePasses));
t_17->f0 = t_8;
t_17->f1 = t_11;
t_17->f2 = ((int32_t)t_13);
t_17->f3 = ((int32_t)t_15);
t_17->f4 = t_16;
v3 = t_17;
int64_t t_18 = (int64_t)4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550070, t_18, v2->len);
int64_t t_19 = ((int64_t *)v2->p)[t_18];
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 13438550070, t_19, 4);
v4 = ((int32_t)t_19);
int32_t t_20 = v4;
tn_side sv1; tn_side_enter(&sv1);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
{
for (v5 = 0; v5 < t_20; v5++) { tn_release(m_21); tn_del_round(dr_22);
void * t_23 = v0->f0;
int64_t t_24 = f_answer_gpu(t_23, 163, ((int64_t)v5), INT64_C(0), v2, INT64_C(16));
tn_arr * t_25 = v3->f4;
void * t_26 = v0->f0;
tn_str * t_27 = f_pass_name(t_26, 164, ((int64_t)v5), INT64_C(0));
tn_str * t_28 = tn_keep_str(t_27, &sv0);
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550073, t_29, v2->len);
int64_t t_30 = ((int64_t *)v2->p)[t_29];
double t_31 = f__ms_gpu_trace(t_30);
int64_t t_32 = (int64_t)1;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550073, t_32, v2->len);
int64_t t_33 = ((int64_t *)v2->p)[t_32];
double t_34 = f__ms_gpu_trace(t_33);
S_gpu_trace_PassTime * t_35 = tn_alloc_in(&sv0, sizeof(S_gpu_trace_PassTime));
t_35->f0 = t_28;
t_35->f1 = t_31;
t_35->f2 = t_34;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_25->len == t_25->cap, 0)) tn_grow_in(t_25, 8, &sv0);
#else
if (__builtin_expect(t_25->len == t_25->cap, 0)) tn_grow_in(t_25, 4, &sv0);
#endif
((S_gpu_trace_PassTime * *)t_25->p)[t_25->len++] = t_35;
}
tn_release(m_21); tn_del_round(dr_22);
}
tn_side_exit(&sv1); tn_del_out(dr_22);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_gpu_trace_FramePasses * *)v1->p)[v1->len++] = v3;
}
tn_release(m_3); tn_del_round(dr_4);
tn_side_exit(&sv0); tn_del_out(dr_4);
return v1;
}
static inline tn_str * f_pass_name(void * v0, int32_t v1, int64_t v2, int64_t v3) { return tn_from_cstr(x_nemi_gpu_name(v0, v1, v2, v3)); }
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
tn_arr * t_1 = tn_arr_new(0, sizeof(S_gpu_trace_ModelCounter), 13438550098);
v1 = t_1;
tn_arr * t_2 = tn_arr_fill(4, &(int64_t){ INT64_C(0) }, 8, 13438550099);
v2 = t_2;
for (;;) { 
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 167, INT64_C(0), INT64_C(0), v2, INT64_C(32));
if (!(t_4 != INT64_C(0))) break;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550101, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550101, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550101, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 13438550101, t_11, v2->len);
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
tn_arr * t_1 = tn_arr_new(0, sizeof(S_gpu_trace_TextureResource), 13438550122);
v1 = t_1;
void * t_2 = v0->f0;
int64_t t_3 = f_ask_gpu(t_2, 168, INT64_C(-1), INT64_C(0));
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 13438550123, t_3, 4);
v2 = ((int32_t)t_3);
tn_arr * t_4 = tn_arr_fill(12, &(int64_t){ INT64_C(0) }, 8, 13438550124);
v3 = t_4;
int32_t t_5 = v2;
{
for (v4 = 0; v4 < t_5; v4++) { 
void * t_6 = v0->f0;
int64_t t_7 = f_answer_gpu(t_6, 168, ((int64_t)v4), INT64_C(0), v3, INT64_C(96));
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_8, v3->len);
int64_t t_9 = ((int64_t *)v3->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 13438550127, t_9, 4);
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_10, v3->len);
int64_t t_11 = ((int64_t *)v3->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 13438550127, t_11, 4);
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_12, v3->len);
int64_t t_13 = ((int64_t *)v3->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 13438550127, t_13, 4);
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_14, v3->len);
int64_t t_15 = ((int64_t *)v3->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 13438550127, t_15, 4);
int64_t t_16 = (int64_t)4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 13438550127, t_17, 4);
int64_t t_18 = (int64_t)5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_18, v3->len);
int64_t t_19 = ((int64_t *)v3->p)[t_18];
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 13438550127, t_19, 4);
int64_t t_20 = (int64_t)6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_20, v3->len);
int64_t t_21 = ((int64_t *)v3->p)[t_20];
if (__builtin_expect((int32_t)t_21 != t_21, 0)) tn_panic(17, 13438550127, t_21, 4);
int64_t t_22 = (int64_t)7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_22, v3->len);
int64_t t_23 = ((int64_t *)v3->p)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 13438550127, t_23, 4);
int64_t t_24 = (int64_t)8;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_24, v3->len);
int64_t t_25 = ((int64_t *)v3->p)[t_24];
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 13438550127, t_25, 4);
int64_t t_26 = (int64_t)9;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_26, v3->len);
int64_t t_27 = ((int64_t *)v3->p)[t_26];
int64_t t_28 = (int64_t)10;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_28, v3->len);
int64_t t_29 = ((int64_t *)v3->p)[t_28];
int64_t t_30 = (int64_t)11;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 13438550127, t_30, v3->len);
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
tn_arr * t_1 = tn_arr_fill(6, &(int64_t){ INT64_C(0) }, 8, 13438550135);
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
tn_arr * t_6 = tn_del_arr_new(0, 0, 8, 3777, 13438550136);
t_2 = t_6;
break;
}
}
return t_2;
}
static tn_arr * f_native_image(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_arr_fill(7, &(int64_t){ INT64_C(0) }, 8, 13438550141);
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
tn_arr * t_6 = tn_del_arr_new(0, 0, 8, 3777, 13438550142);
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
static inline void * f__of_gpu_list(void * v0) { return x_nemi_gpu_list(v0); }
static inline int64_t f__get_gpu_list(void * v0, int32_t v1) { return x_nemi_gpu_get(v0, v1); }
static inline void f__set_gpu_list(void * v0, int32_t v1, int64_t v2) { x_nemi_gpu_set(v0, v1, v2); }
static inline void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2) { x_nemi_gpu_fill(v0, v1->p, v2); }
static inline void f__fill_words(int64_t v0, tn_arr * v1, int64_t v2) { x_nemi_gpu_fill(v0, v1->p, v2); }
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
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 14730395684, v1, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)v1), &t_1), 0)) tn_panic(217, 14730395684, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(8, t_1, &t_2), 0)) tn_panic(217, 14730395684, 0, 0);
v6 = t_2;
f__set_gpu_list(v0, v6, (((int64_t)((int64_t)v2)) | ((int64_t)((uint64_t)v3 << (32 & 63)))));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_3), 0)) tn_panic(217, 14730395686, 0, 0);
f__set_gpu_list(v0, t_3, v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_4), 0)) tn_panic(217, 14730395687, 0, 0);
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
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 14730395715, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_6), &t_7), 0)) tn_panic(217, 14730395715, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(8, t_7, &t_8), 0)) tn_panic(217, 14730395715, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 14730395715, 0, 0);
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
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 14730395747, t_7, 4);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_7), &t_8), 0)) tn_panic(217, 14730395747, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(8, t_8, &t_9), 0)) tn_panic(217, 14730395747, 0, 0);
v5 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_10), 0)) tn_panic(217, 14730395748, 0, 0);
int64_t t_11 = f__get_gpu_list(v0, t_10);
if ((((t_11 + INT64_C(7)) & INT64_C(-8)) == v3)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_12), 0)) tn_panic(217, 14730395749, 0, 0);
f__set_gpu_list(v0, t_12, v2);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_13), 0)) tn_panic(217, 14730395750, 0, 0);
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
void nemi_fdg_page_cut(fl_arr_u8 image, int32_t w, int32_t h, fl_arr_u8 a3, int32_t side, int32_t gutter, int32_t x, int32_t y, int32_t mode_u, int32_t mode_v);
void nemi_fdg_page_halve(fl_arr_u8 image, int32_t w, int32_t h, fl_arr_u8 a3, int32_t mode_u, int32_t mode_v);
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
	tn_lib_enter_num(&fr);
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
		tn_lib_leave_num(&fr);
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
	tn_lib_ok();
	int64_t x = f_page_mip_bytes((int32_t)(fl_a0), (int32_t)(fl_a1));
	return (int64_t)(x);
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
__attribute__((visibility("default"))) void nemi_fdg_page_cut(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2, fl_arr_u8 fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, int32_t fl_a7, int32_t fl_a8, int32_t fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		int32_t q9 = (int32_t)(fl_a9);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		f_page_cut(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_page_halve(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2, fl_arr_u8 fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		f_page_halve(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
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
	tn_lib_enter_num(&fr);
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
		tn_lib_leave_num(&fr);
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
