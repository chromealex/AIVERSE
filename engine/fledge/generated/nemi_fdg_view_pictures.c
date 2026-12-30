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
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_draw_TextureInfo S_gpu_draw_TextureInfo;
typedef struct S_gpu_draw_Attachment S_gpu_draw_Attachment;
typedef struct S_flame_quality_Shown S_flame_quality_Shown;
typedef struct S_flame_quality_Choice S_flame_quality_Choice;
typedef struct S_flame_rows_Stand S_flame_rows_Stand;
typedef struct S_flame_rows_Packed S_flame_rows_Packed;
typedef struct S_flame_rows_Target S_flame_rows_Target;
typedef struct S_records_Row S_records_Row;
typedef struct S_volume_pictures_Account S_volume_pictures_Account;
typedef struct S_volume_pictures_Owner S_volume_pictures_Owner;
typedef struct S_volume_pictures_Frame S_volume_pictures_Frame;
typedef struct S_volume_pictures_Wish S_volume_pictures_Wish;
typedef struct S_volume_pictures_Drawing S_volume_pictures_Drawing;
typedef struct S_volume_pictures_Slot S_volume_pictures_Slot;
typedef struct S_volume_pictures_Box S_volume_pictures_Box;
typedef struct S_volume_pictures_Gas S_volume_pictures_Gas;
typedef struct S_volume_pictures_Fineness S_volume_pictures_Fineness;
typedef struct S_volume_pictures_Bounds S_volume_pictures_Bounds;
typedef struct S_volume_times_Views S_volume_times_Views;
typedef struct S_volume_times_Clock S_volume_times_Clock;
typedef struct S_volume_times_Policy S_volume_times_Policy;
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
struct S_flame_quality_Shown { float f1; float f2; float f3; float f4; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flame_quality_Shown) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Shown, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Shown, f2) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Shown, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Shown, f4) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Shown, f0) == 16, "layout");
_Static_assert(sizeof(struct S_flame_quality_Shown) == 20, "layout");
#endif
struct S_flame_quality_Choice { int32_t f0; int32_t f1; int32_t f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flame_quality_Choice) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Choice, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Choice, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Choice, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_quality_Choice, f3) == 12, "layout");
_Static_assert(sizeof(struct S_flame_quality_Choice) == 16, "layout");
#endif
struct S_flame_rows_Stand { float f0; float f1; float f2; float f3; float f4; float f5; float f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flame_rows_Stand) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Stand, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Stand, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Stand, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Stand, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Stand, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Stand, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Stand, f6) == 24, "layout");
_Static_assert(sizeof(struct S_flame_rows_Stand) == 28, "layout");
#endif
struct S_flame_rows_Packed { int32_t f1; int32_t f2; uint32_t f3; float f4; float f5; S_vec3 f6; S_vec3 f7; float f8; uint8_t f0; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_flame_rows_Packed) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f2) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f4) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f6) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f0) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Packed, f9) == 49, "layout");
_Static_assert(sizeof(struct S_flame_rows_Packed) == 52, "layout");
#endif
struct S_volume_pictures_Bounds { S_vec3 f0; S_vec3 f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_pictures_Bounds) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Bounds, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Bounds, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Bounds, f2) == 24, "layout");
_Static_assert(sizeof(struct S_volume_pictures_Bounds) == 28, "layout");
#endif
struct S_volume_times_Policy { double f0; int32_t f1; int32_t f2; int32_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_times_Policy) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Policy, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Policy, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Policy, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Policy, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Policy, f4) == 20, "layout");
_Static_assert(sizeof(struct S_volume_times_Policy) == 24, "layout");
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
struct S_flame_rows_Target { tn_arr * f0; tn_arr * f2; tn_arr * f4; int32_t f1; int32_t f3; uint8_t f5; };
_Static_assert((sizeof(struct S_flame_rows_Target) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Target, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Target, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Target, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Target, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Target, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_flame_rows_Target, f5) == 32, "layout");
#else
struct S_flame_rows_Target { tn_arr * f0; int32_t f1; tn_arr * f2; int32_t f3; tn_arr * f4; uint8_t f5; };
#endif
struct S_records_Row { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_records_Row) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_records_Row, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_records_Row, f1) == 8, "layout");
#endif
struct S_volume_pictures_Account { void * f0; void * f1; void * f2; void * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_pictures_Account) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Account, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Account, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Account, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Account, f3) == 24, "layout");
#endif
struct S_volume_pictures_Owner { S_gpu_Gpu * f0; tn_arr * f1; S_volume_pictures_Account * f2; S_volume_times_Clock * f3; S_volume_times_Views * f4; void * f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_pictures_Owner) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Owner, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Owner, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Owner, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Owner, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Owner, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Owner, f5) == 40, "layout");
struct S_volume_pictures_Frame { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f4; tn_arr * f5; S_vec3 f3; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
_Static_assert((sizeof(struct S_volume_pictures_Frame) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f3) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f6) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f8) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Frame, f9) == 64, "layout");
struct S_volume_pictures_Wish { S_records_Row * f13; int64_t f15; S_volume_times_Policy f16; float f0; float f1; float f2; float f3; float f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f14; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; };
_Static_assert((sizeof(struct S_volume_pictures_Wish) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f13) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f15) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f16) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f0) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f1) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f2) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f3) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f4) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f5) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f6) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f7) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f8) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f14) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f9) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f10) == 81, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f11) == 82, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Wish, f12) == 83, "layout");
#else
struct S_volume_pictures_Frame { tn_arr * f0; tn_arr * f1; tn_arr * f2; S_vec3 f3; tn_arr * f4; tn_arr * f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
struct S_volume_pictures_Wish { int64_t f15; S_volume_times_Policy f16; float f0; float f1; float f2; float f3; float f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; S_records_Row * f13; int32_t f14; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; };
#endif
struct S_volume_pictures_Drawing { tn_str * f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_pictures_Drawing) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Drawing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Drawing, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Drawing, f2) == 12, "layout");
struct S_volume_pictures_Slot { tn_str * f1; int32_t f0; };
_Static_assert((sizeof(struct S_volume_pictures_Slot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Slot, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Slot, f0) == 8, "layout");
struct S_volume_pictures_Box { tn_arr * f4; int32_t f0; S_vec3 f1; float f2; int32_t f3; float f5; float f6; };
_Static_assert((sizeof(struct S_volume_pictures_Box) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Box, f4) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Box, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Box, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Box, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Box, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Box, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Box, f6) == 36, "layout");
struct S_volume_pictures_Gas { tn_arr * f4; S_vec3 f0; float f1; int32_t f2; int32_t f3; float f5; };
_Static_assert((sizeof(struct S_volume_pictures_Gas) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Gas, f4) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Gas, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Gas, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Gas, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Gas, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Gas, f5) == 32, "layout");
#else
struct S_volume_pictures_Slot { int32_t f0; tn_str * f1; };
struct S_volume_pictures_Box { int32_t f0; S_vec3 f1; float f2; int32_t f3; tn_arr * f4; float f5; float f6; };
struct S_volume_pictures_Gas { S_vec3 f0; float f1; int32_t f2; int32_t f3; tn_arr * f4; float f5; };
#endif
struct S_volume_pictures_Fineness { int32_t f0; int32_t f1; float f2; int32_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_pictures_Fineness) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Fineness, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Fineness, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Fineness, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Fineness, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_pictures_Fineness, f4) == 16, "layout");
#endif
struct S_volume_times_Views { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_times_Views) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Views, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Views, f1) == 8, "layout");
#endif
struct S_volume_times_Clock { void * f0; void * f1; void * f2; void * f3; void * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_times_Clock) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Clock, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Clock, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Clock, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Clock, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_times_Clock, f4) == 32, "layout");
typedef struct { int32_t tag; S_volume_pictures_Gas * f0; } V_67d16f15;
_Static_assert((sizeof(V_67d16f15) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_67d16f15, f0) == 8, "layout");
#else
typedef struct { int32_t tag; S_volume_pictures_Gas * f0; } V_c7802dc6;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_ceilf ceilf
#define x_fmodf fmodf
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static S_volume_pictures_Owner * f__owner_view_pictures(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6);
static void f__tell_view_pictures(void * v0, int32_t v1, int64_t v2, int64_t v3);
static S_volume_pictures_Frame * f__frame_view_pictures(tn_arr * v0, tn_arr * v1);
static S_volume_pictures_Wish * f__wish_view_pictures(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4);
static S_volume_pictures_Gas * f__gas(tn_arr * v0, int32_t v1, float v2);
static tn_str * f__give_view_pictures(S_volume_pictures_Drawing * v0, tn_arr * v1);
static inline uint8_t f_volume_lamp_fits(tn_arr * v0);
static inline uint8_t f_volume_wish_fits(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, tn_arr * v5);
static inline uint8_t f_volume_can_draw(void * v0);
static void f_volume_tint(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_volume_show_gas(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int64_t v10, double v11, tn_arr * v12, tn_arr * v13, int32_t v14, float v15, tn_arr * v16);
static tn_str * f_volume_show_shapes(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int64_t v10, double v11, tn_arr * v12, tn_arr * v13, int32_t v14, tn_arr * v15, tn_arr * v16, float v17, float v18, tn_arr * v19);
static tn_str * f_volume_many_fault(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, double v6, tn_arr * v7, uint8_t v8);
static tn_str * f_volume_show_many(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int64_t v10, double v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17);
static void f_volume_shut(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6);
static tn_str * f_volume_draw_over(void * v0, tn_arr * v1, void * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, void * v7, tn_arr * v8);
static void f_volume_drop_over(void * v0, tn_arr * v1, void * v2);
static void f_volume_release_times(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, int64_t v7);
static inline uint8_t f_volume_undoes(tn_arr * v0, tn_arr * v1, float v2);
static inline float f_ceilf(float v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline int64_t f__floats_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static tn_str * f__text_gpu(void * v0, int32_t v1);
static inline int64_t f_bits_gpu(float v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_update_storage_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0);
static inline int64_t f_done_fence(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static tn_str * f_last_error(S_gpu_Gpu * v0);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static E_5baa3b28 f_texture_info(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_copy_color(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static S_gpu_draw_Attachment * f_attachment(int32_t v0, int32_t v1, int32_t v2);
static void f__attach_gpu_draw(tn_arr * v0, S_gpu_draw_Attachment * v1);
static inline uint8_t f_begin_targets(S_gpu_Gpu * v0, tn_arr * v1, S_gpu_draw_Attachment * v2, float v3, uint8_t v4);
static void f_end_pass(S_gpu_Gpu * v0);
static void f_viewport(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static inline int32_t f_cells_flame_batch(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4);
static inline float f__most_flame_batch(S_vec3 v0);
static inline int32_t f__cell_flame_batch(float v0, float v1, double v2, double v3);
static inline int32_t f__touch_flame_batch(tn_arr * v0, int32_t v1, int32_t v2, float v3, float v4, float v5, double v6);
static inline uint8_t f_worth_flame_batch(int32_t v0, int32_t v1);
static inline uint8_t f__in_flame_quality(float v0, float v1, float v2);
static inline uint8_t f_fits_flame_quality(tn_arr * v0, tn_arr * v1);
static inline S_flame_quality_Shown f_shown_flame_quality(S_vec3 v0, S_vec3 v1, tn_arr * v2);
static inline uint8_t f__far_flame_quality(S_vec3 v0);
static inline float f_pixels_flame_quality(S_vec3 v0, S_vec3 v1, tn_arr * v2, int32_t v3, int32_t v4);
static inline int32_t f__round_flame_quality(float v0);
static inline S_flame_quality_Choice f_choose_flame_quality(tn_arr * v0, tn_arr * v1, float v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6);
static void f_forget_flame_quality(tn_arr * v0);
static inline uint8_t f_policy_fits(double v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_observe_flame_quality(tn_arr * v0, double v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, int64_t v7, double v8);
static inline S_flame_quality_Choice f_within_time(int32_t v0, int32_t v1, int32_t v2, float v3);
static inline float f_fmodf_flame_rows(float v0, float v1);
static inline S_flame_rows_Stand f_stand_of(tn_arr * v0);
static inline float f_ease_flame_rows(float v0);
static inline float f_curve_flame_rows(tn_arr * v0, int32_t v1, float v2);
static inline float f_age_flame_rows(tn_arr * v0, int32_t v1, float v2);
static inline uint8_t f__near_flame_rows(S_vec3 v0, S_vec3 v1);
static inline float f_time_of(tn_arr * v0, float v1);
static void f__pack_mask(tn_arr * v0, tn_arr * v1, int32_t v2, float v3, float v4, float v5, float v6, float v7, tn_arr * v8, int32_t v9);
static inline S_flame_rows_Packed f_pack_flame_rows(S_records_Row * v0, S_flame_rows_Stand v1, float v2, float v3, S_flame_rows_Target * v4);
static void f_pack_flow(tn_arr * v0, S_flame_rows_Stand v1, float v2, tn_arr * v3, int32_t v4);
static inline S_flame_rows_Packed f_pack_all(S_records_Row * v0, float v1, float v2, uint8_t v3, tn_arr * v4, tn_arr * v5, int32_t v6, int32_t v7, tn_arr * v8);
static inline int64_t f__bits_volume_draw(float v0);
static inline uint8_t f_undoes(tn_arr * v0, tn_arr * v1, float v2);
static inline int64_t f__byte_volume_draw(float v0);
static tn_arr * f_numbers_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6);
static inline int32_t f_head_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6);
static inline int32_t f_draw_volume_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, int32_t v7, int32_t v8);
static S_volume_pictures_Drawing * f__failed_volume_pictures(tn_str * v0);
static inline uint8_t f_is_able(S_gpu_Gpu * v0);
static inline uint8_t f_is_ready_volume_pictures(S_gpu_Gpu * v0);
static inline uint8_t f__is_size(S_volume_pictures_Frame * v0);
static inline uint8_t f__is_picture_volume_pictures(S_gpu_Gpu * v0, S_volume_pictures_Frame * v1, int32_t v2, int32_t v3);
static inline uint8_t f_are_pictures(S_volume_pictures_Owner * v0, S_volume_pictures_Frame * v1);
static void f__retire_target(S_volume_pictures_Owner * v0);
static inline uint8_t f__make_target(S_volume_pictures_Owner * v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int64_t f__part_bytes(int32_t v0);
static inline int64_t f__mask_bytes(int32_t v0);
static inline int32_t f__slot_volume_pictures(int32_t v0, int32_t v1);
static S_volume_pictures_Slot * f__take_slot(S_volume_pictures_Owner * v0, int32_t v1);
static S_volume_pictures_Slot * f__make_slot(S_volume_pictures_Owner * v0, int32_t v1, int32_t v2, int64_t v3);
static void f__retire_slots(S_volume_pictures_Owner * v0);
static void f_drop_picture(S_volume_pictures_Owner * v0);
static void f_shut_down(S_volume_pictures_Owner * v0);
static tn_arr * f__names_volume_pictures(int32_t v0);
static inline uint8_t f__in_volume_pictures(float v0, float v1, float v2);
static inline uint8_t f__is_bounded(tn_arr * v0, int32_t v1, float v2);
static tn_str * f__kernel_volume_pictures(S_volume_pictures_Owner * v0, int32_t v1);
static tn_arr * f__view_row(S_volume_pictures_Box * v0, S_volume_pictures_Frame * v1, S_volume_pictures_Wish * v2, tn_arr * v3);
static S_volume_pictures_Drawing * f__draw_volume_pictures(S_volume_pictures_Owner * v0, S_volume_pictures_Box * v1, S_volume_pictures_Frame * v2, S_volume_pictures_Wish * v3, tn_arr * v4, tn_arr * v5, int32_t v6);
static S_volume_pictures_Drawing * f_draw_gas(S_volume_pictures_Owner * v0, S_volume_pictures_Gas * v1, S_volume_pictures_Frame * v2, S_volume_pictures_Wish * v3, tn_arr * v4, tn_arr * v5, uint8_t v6);
static S_volume_pictures_Fineness * f__by_size(S_vec3 v0, S_vec3 v1, S_volume_pictures_Frame * v2, S_volume_pictures_Wish * v3, float v4);
static S_volume_pictures_Fineness * f__by_time(S_volume_pictures_Owner * v0, int32_t v1, S_volume_pictures_Fineness * v2, S_volume_pictures_Wish * v3, S_flame_rows_Packed v4, tn_arr * v5, uint8_t v6);
static inline S_vec3 f__wide_volume_pictures(float v0);
static S_volume_pictures_Wish * f__with_volume_pictures(S_volume_pictures_Wish * v0, S_volume_pictures_Fineness * v1);
static inline int32_t f__write_volume_pictures(tn_arr * v0, tn_arr * v1, S_flame_rows_Packed v2, tn_enum * v3, tn_arr * v4, S_volume_pictures_Wish * v5, float v6, S_vec3 v7, S_vec3 v8);
static tn_arr * f__masks_volume_pictures(tn_arr * v0, int32_t v1);
static inline uint8_t f__is_box(S_vec3 v0, S_vec3 v1);
static inline float f__side_volume_pictures(S_vec3 v0, S_vec3 v1);
static S_volume_pictures_Drawing * f_draw_shapes(S_volume_pictures_Owner * v0, S_records_Row * v1, float v2, float v3, tn_enum * v4, S_volume_pictures_Frame * v5, S_volume_pictures_Wish * v6, tn_arr * v7, tn_arr * v8, uint8_t v9);
static inline S_volume_pictures_Bounds f__together_volume_pictures(S_flame_rows_Packed v0, tn_enum * v1);
static inline S_volume_pictures_Bounds f__around_volume_pictures(S_flame_rows_Packed v0, S_volume_pictures_Gas * v1);
static inline uint8_t f__upload_volume_pictures(S_volume_pictures_Owner * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_arr * v4);
static tn_arr * f__without_grain(tn_arr * v0);
static tn_str * f_many_fault(S_volume_pictures_Owner * v0, S_volume_pictures_Frame * v1, uint8_t v2, uint8_t v3);
static S_volume_pictures_Drawing * f_draw_many(S_volume_pictures_Owner * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_volume_pictures_Frame * v5, S_volume_pictures_Wish * v6, tn_arr * v7, tn_arr * v8);
static S_volume_pictures_Drawing * f_draw_over(S_volume_pictures_Owner * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, void * v5);
static inline uint8_t f_is_lamp(tn_arr * v0, int32_t v1);
static inline uint8_t f_is_wish(S_volume_pictures_Wish * v0, tn_arr * v1);
static void f_tint_volume_pictures(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_is_policy(S_volume_times_Policy v0);
static inline int32_t f_find_volume_times(S_volume_times_Views * v0, int64_t v1);
static tn_arr * f__state_volume_times(S_volume_times_Views * v0, int32_t v1);
static void f__keep_volume_times(S_volume_times_Views * v0, int32_t v1, tn_arr * v2);
static void f__forget_volume_times(S_volume_times_Views * v0, int32_t v1);
static void f__begin_new(S_volume_times_Views * v0, int32_t v1);
static void f__clear_volume_times(S_volume_times_Views * v0, int32_t v1);
static void f__drop_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2);
static inline uint8_t f__is_same_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Policy v2);
static inline int32_t f_prepare_volume_times(S_volume_times_Views * v0, S_volume_times_Clock * v1, int64_t v2, S_volume_times_Policy v3, int64_t v4, int64_t v5, int32_t v6, int32_t v7);
static void f__listen(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2, S_volume_times_Policy v3, int64_t v4, int64_t v5);
static inline uint8_t f_start_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2, int64_t v3);
static void f_stop_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2, uint8_t v3);
static void f_release_volume_times(S_volume_times_Views * v0, int64_t v1, S_volume_times_Clock * v2);
static void f_reset_volume_times(S_volume_times_Views * v0, S_volume_times_Clock * v1);
static inline S_flame_quality_Choice f_within_volume_times(S_volume_times_Views * v0, int32_t v1, int32_t v2, int32_t v3, float v4);
static void * f__of_gpu_list(void * v0);
static inline int64_t f__get_gpu_list(void * v0, int32_t v1);
static void f__set_gpu_list(void * v0, int32_t v1, int64_t v2);
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2);
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline int64_t f_shader_x_bcu_float(float v0);
static inline S_vec3 f_shader_swz_vec4_xyz(S_vec4 v0);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec4 f_shader_new_vec4_float(float v0);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_new_vec3_float(float v0);
static inline int64_t f_shader_cvt_u32_float(float v0);
static inline S_vec3 f_shader_mul_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline float f_shader_fn_sin_float(float v0);
static inline S_vec3 f_shader_fn_normalize_vec3(S_vec3 v0);
static inline float f_shader_fn_length_vec3(S_vec3 v0);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_fn_min_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_fn_max_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline float f_shader_fn_cos_float(float v0);
static tn_arr * f_shader_fill_vec4(int32_t v0, S_vec4 v1);
static tn_arr * f_shader_fill_vec3(int32_t v0, S_vec3 v1);
static inline int64_t f_shader_cvt_u32_int(int32_t v0);
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline uint8_t f__owner_lambda_view_pictures(void * v0);
static inline uint8_t f__owner_lambda_view_pictures_n(void * v0, int64_t v1);
static void f__owner_lambda_view_pictures_n_2(void * v0, int64_t v1, int64_t v2);
static void f__owner_lambda_view_pictures_n_3(void * v0, int64_t v1);
static void f__owner_lambda_view_pictures_n_4(void * v0);
static inline int64_t f__owner_lambda_view_pictures_n_5(void * v0);
static void f__owner_lambda_view_pictures_n_6(void * v0);
static void f__owner_lambda_view_pictures_n_7(void * v0, int64_t v1);
static inline int64_t f_volume_many_fault_lambda_view_pictures(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline double f_volume_many_fault_lambda_view_pictures_n(void * v0, int64_t v1);
static void * f_volume_many_fault_lambda_view_pictures_n_2(void * v0, int32_t v1);
static inline double f_volume_draw_over_lambda_view_pictures(void * v0, int64_t v1);
static void * f_volume_draw_over_lambda_view_pictures_n(void * v0, int32_t v1);
static inline double f_volume_drop_over_lambda_view_pictures(void * v0, int64_t v1);
static void * f_volume_drop_over_lambda_view_pictures_n(void * v0, int32_t v1);
struct c_mesh_reduce_939 { int64_t a_296; tn_u8 *o_296; tn_arr * v1; };
static void w_mesh_reduce_845(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_939 *c = c_;
int64_t a_296 = c->a_296; tn_u8 *o_296 = c->o_296;
tn_arr * v1 = c->v1;
int32_t v2;
for (int64_t i_296 = lo; i_296 < hi; i_296++) {
v2 = a_296 + i_296;
int32_t t_297; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_297), 0)) tn_panic(217, 16642998808, 0, 0);
uint8_t t_298 = f_is_lamp(v1, t_297);
if (!t_298) { *acc = 1; return; }
}
}
static S_volume_pictures_Owner * f__owner_view_pictures(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6) {
int64_t v7;
int64_t v8;
int64_t v9;
int64_t v10;
int64_t v11;
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f__owner_lambda_view_pictures;
*(void * *)((char *)t_2 + 8) = v4;
#if __SIZEOF_POINTER__ == 8
void * t_3 = tn_alloc(16);
#else
void * t_3 = tn_alloc(12);
#endif
*(void **)t_3 = (void *)f__owner_lambda_view_pictures_n;
*(void * *)((char *)t_3 + 8) = v4;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f__owner_lambda_view_pictures_n_2;
*(void * *)((char *)t_4 + 8) = v4;
#if __SIZEOF_POINTER__ == 8
void * t_5 = tn_alloc(16);
#else
void * t_5 = tn_alloc(12);
#endif
*(void **)t_5 = (void *)f__owner_lambda_view_pictures_n_3;
*(void * *)((char *)t_5 + 8) = v4;
S_volume_pictures_Account * t_6 = tn_alloc(sizeof(S_volume_pictures_Account));
t_6->f0 = t_2;
t_6->f1 = t_3;
t_6->f2 = t_4;
t_6->f3 = t_5;
#if __SIZEOF_POINTER__ == 8
void * t_7 = tn_alloc(16);
#else
void * t_7 = tn_alloc(12);
#endif
*(void **)t_7 = (void *)f__owner_lambda_view_pictures_n_4;
*(void * *)((char *)t_7 + 8) = v4;
#if __SIZEOF_POINTER__ == 8
void * t_8 = tn_alloc(16);
#else
void * t_8 = tn_alloc(12);
#endif
*(void **)t_8 = (void *)f__owner_lambda_view_pictures_n_5;
*(void * *)((char *)t_8 + 8) = v4;
#if __SIZEOF_POINTER__ == 8
void * t_9 = tn_alloc(16);
#else
void * t_9 = tn_alloc(12);
#endif
*(void **)t_9 = (void *)f__owner_lambda_view_pictures_n_6;
*(void * *)((char *)t_9 + 8) = v4;
#if __SIZEOF_POINTER__ == 8
void * t_10 = tn_alloc(16);
#else
void * t_10 = tn_alloc(12);
#endif
*(void **)t_10 = (void *)f__owner_lambda_view_pictures_n_7;
*(void * *)((char *)t_10 + 8) = v4;
S_volume_times_Clock * t_11 = tn_alloc(sizeof(S_volume_times_Clock));
t_11->f0 = t_7;
t_11->f1 = t_8;
t_11->f2 = t_9;
t_11->f3 = t_10;
t_11->f4 = v5;
S_volume_times_Views * t_12 = tn_alloc(sizeof(S_volume_times_Views));
t_12->f0 = v2;
t_12->f1 = v3;
S_volume_pictures_Owner * t_13 = tn_alloc(sizeof(S_volume_pictures_Owner));
t_13->f0 = t_1;
t_13->f1 = v1;
t_13->f2 = t_6;
t_13->f3 = t_11;
t_13->f4 = t_12;
t_13->f5 = v6;
return t_13;
}
static inline void f__tell_view_pictures(void * v0, int32_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t t_1 = ((int64_t (*)(void *, int32_t, int64_t, int64_t))*(void **)v0)(v0, v1, v2, v3);
v4 = t_1;
}
static S_volume_pictures_Frame * f__frame_view_pictures(tn_arr * v0, tn_arr * v1) {
tn_arr * t_1 = tn_arr_slice(v0, 0, (int64_t)16, 4, 5166, 52999225384);
tn_arr * t_2 = tn_arr_slice(v0, 16, (int64_t)32, 4, 5166, 52999225384);
tn_arr * t_3 = tn_arr_slice(v0, 32, (int64_t)48, 4, 5166, 52999225384);
int64_t t_4 = (int64_t)48;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225384, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int64_t t_6 = ((int64_t)48 + (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225384, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int64_t t_8 = ((int64_t)48 + (int64_t)2);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225384, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
S_vec3 t_10 = f_shader_new_vec3_float_float_float(t_5, t_7, t_9);
tn_arr * t_11 = tn_arr_slice(v0, 51, (int64_t)58, 4, 5166, 52999225384);
tn_arr * t_12 = tn_arr_slice(v0, 58, (int64_t)61, 4, 5166, 52999225384);
int64_t t_13 = (int64_t)61;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 52999225385, t_13, v1->len);
int32_t t_14 = ((int32_t *)v1->p)[t_13];
int64_t t_15 = ((int64_t)61 + (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 52999225385, t_15, v1->len);
int32_t t_16 = ((int32_t *)v1->p)[t_15];
int64_t t_17 = ((int64_t)61 + (int64_t)2);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 52999225385, t_17, v1->len);
int32_t t_18 = ((int32_t *)v1->p)[t_17];
int64_t t_19 = ((int64_t)61 + (int64_t)3);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 52999225385, t_19, v1->len);
int32_t t_20 = ((int32_t *)v1->p)[t_19];
S_volume_pictures_Frame * t_21 = tn_alloc(sizeof(S_volume_pictures_Frame));
t_21->f0 = t_1;
t_21->f1 = t_2;
t_21->f2 = t_3;
t_21->f3 = t_10;
t_21->f4 = t_11;
t_21->f5 = t_12;
t_21->f6 = t_14;
t_21->f7 = t_16;
t_21->f8 = t_18;
t_21->f9 = t_20;
return t_21;
}
static S_volume_pictures_Wish * f__wish_view_pictures(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4) {
int64_t t_1 = (int64_t)65;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225391, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int64_t t_3 = ((int64_t)65 + (int64_t)1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225391, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
int64_t t_5 = ((int64_t)65 + (int64_t)2);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225391, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
int64_t t_7 = ((int64_t)65 + (int64_t)3);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225391, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
int64_t t_9 = ((int64_t)65 + (int64_t)4);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225391, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
int64_t t_11 = (int64_t)70;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225391, t_11, v2->len);
int32_t t_12 = ((int32_t *)v2->p)[t_11];
int64_t t_13 = ((int64_t)70 + (int64_t)1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225391, t_13, v2->len);
int32_t t_14 = ((int32_t *)v2->p)[t_13];
int64_t t_15 = ((int64_t)70 + (int64_t)2);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225391, t_15, v2->len);
int32_t t_16 = ((int32_t *)v2->p)[t_15];
int64_t t_17 = ((int64_t)70 + (int64_t)3);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225392, t_17, v2->len);
int32_t t_18 = ((int32_t *)v2->p)[t_17];
int64_t t_19 = ((int64_t)70 + (int64_t)4);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225392, t_19, v2->len);
int32_t t_20 = ((int32_t *)v2->p)[t_19];
int64_t t_21 = ((int64_t)70 + (int64_t)5);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225392, t_21, v2->len);
int32_t t_22 = ((int32_t *)v2->p)[t_21];
int64_t t_23 = ((int64_t)70 + (int64_t)6);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225392, t_23, v2->len);
int32_t t_24 = ((int32_t *)v2->p)[t_23];
int64_t t_25 = ((int64_t)70 + (int64_t)7);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225392, t_25, v2->len);
int32_t t_26 = ((int32_t *)v2->p)[t_25];
int64_t t_27 = ((int64_t)70 + (int64_t)8);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225392, t_27, v2->len);
int32_t t_28 = ((int32_t *)v2->p)[t_27];
tn_arr * t_29 = tn_arr_slice(v0, 79, (int64_t)90, 4, 5166, 52999225393);
tn_arr * t_30 = tn_arr_slice(v1, 79, (int64_t)90, 4, -1, 52999225393);
S_records_Row * t_31 = tn_alloc(sizeof(S_records_Row));
t_31->f0 = t_29;
t_31->f1 = t_30;
int64_t t_32 = (int64_t)90;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225394, t_32, v2->len);
int32_t t_33 = ((int32_t *)v2->p)[t_32];
int64_t t_34 = ((int64_t)90 + (int64_t)1);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225394, t_34, v2->len);
int32_t t_35 = ((int32_t *)v2->p)[t_34];
int64_t t_36 = ((int64_t)90 + (int64_t)2);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225394, t_36, v2->len);
int32_t t_37 = ((int32_t *)v2->p)[t_36];
int64_t t_38 = ((int64_t)90 + (int64_t)3);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 52999225394, t_38, v2->len);
int32_t t_39 = ((int32_t *)v2->p)[t_38];
S_volume_pictures_Wish * t_40 = tn_alloc(sizeof(S_volume_pictures_Wish));
t_40->f0 = t_2;
t_40->f1 = t_4;
t_40->f2 = t_6;
t_40->f3 = t_8;
t_40->f4 = t_10;
t_40->f5 = t_12;
t_40->f6 = t_14;
t_40->f7 = t_16;
t_40->f8 = t_18;
t_40->f9 = (t_20 != 0);
t_40->f10 = (t_22 != 0);
t_40->f11 = (t_24 != 0);
t_40->f12 = (t_26 != 0);
t_40->f14 = t_28;
t_40->f13 = t_31;
t_40->f15 = v3;
t_40->f16 = ((S_volume_times_Policy){ .f0 = v4, .f4 = (t_33 != 0), .f1 = t_35, .f2 = t_37, .f3 = t_39 });
return t_40;
}
static S_volume_pictures_Gas * f__gas(tn_arr * v0, int32_t v1, float v2) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225401, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225401, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225401, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
S_vec3 t_7 = f_shader_new_vec3_float_float_float(t_2, t_4, t_6);
int64_t t_8 = (int64_t)3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225401, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
int64_t t_10 = (int64_t)4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 52999225401, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int32_t t_12 = tn_f2i32(t_11);
tn_arr * t_13 = tn_arr_slice(v0, 5, (int64_t)13, 4, 5166, 52999225401);
S_volume_pictures_Gas * t_14 = tn_alloc(sizeof(S_volume_pictures_Gas));
t_14->f0 = t_7;
t_14->f1 = t_9;
t_14->f2 = t_12;
t_14->f3 = v1;
t_14->f4 = t_13;
t_14->f5 = v2;
return t_14;
}
static inline tn_str * f__give_view_pictures(S_volume_pictures_Drawing * v0, tn_arr * v1) {
int64_t t_1 = (int64_t)0;
int32_t t_2 = v0->f1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 52999225407, t_1, v1->len);
((int32_t *)v1->p)[t_1] = t_2;
int64_t t_3 = (int64_t)1;
int32_t t_4 = v0->f2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 52999225408, t_3, v1->len);
((int32_t *)v1->p)[t_3] = t_4;
tn_str * t_5 = v0->f0;
return t_5;
}
static inline uint8_t f_volume_lamp_fits(tn_arr * v0) {
uint8_t t_1 = f_is_lamp(v0, 0);
return t_1;
}
static inline uint8_t f_volume_wish_fits(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, double v4, tn_arr * v5) {
S_volume_pictures_Wish * t_1 = f__wish_view_pictures(v0, v1, v2, v3, v4);
uint8_t t_2 = f_is_wish(t_1, v5);
return t_2;
}
static inline uint8_t f_volume_can_draw(void * v0) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
uint8_t t_2 = f_is_able(t_1);
return t_2;
}
static void f_volume_tint(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
f_tint_volume_pictures(v0, v1, v2);
}
static tn_str * f_volume_show_gas(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int64_t v10, double v11, tn_arr * v12, tn_arr * v13, int32_t v14, float v15, tn_arr * v16) {
S_volume_pictures_Owner * v17;
S_volume_pictures_Wish * v18;
S_volume_pictures_Owner * t_1 = f__owner_view_pictures(v0, v1, v2, v3, v4, v5, v6);
v17 = t_1;
S_volume_pictures_Wish * t_2 = f__wish_view_pictures(v7, v8, v9, v10, v11);
v18 = t_2;
S_volume_pictures_Gas * t_3 = f__gas(v13, v14, v15);
S_volume_pictures_Frame * t_4 = f__frame_view_pictures(v7, v9);
tn_arr * t_5 = tn_arr_slice(v7, 94, (int64_t)108, 4, 5166, 52999225423);
int64_t t_6 = (int64_t)108;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v9->len, 0)) tn_panic(1, 52999225423, t_6, v9->len);
int32_t t_7 = ((int32_t *)v9->p)[t_6];
uint8_t t_8 = (t_7 != 0);
if (t_8) {
uint8_t t_9 = f_is_wish(v18, v12);
t_8 = t_9;
}
S_volume_pictures_Drawing * t_10 = f_draw_gas(v17, t_3, t_4, v18, t_5, v12, t_8);
tn_str * t_11 = f__give_view_pictures(t_10, v16);
return t_11;
}
static tn_str * f_volume_show_shapes(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int64_t v10, double v11, tn_arr * v12, tn_arr * v13, int32_t v14, tn_arr * v15, tn_arr * v16, float v17, float v18, tn_arr * v19) {
S_volume_pictures_Owner * v20;
S_volume_pictures_Wish * v21;
uint8_t v22;
S_records_Row * v23;
tn_arr * v24;
S_volume_pictures_Owner * t_1 = f__owner_view_pictures(v0, v1, v2, v3, v4, v5, v6);
v20 = t_1;
S_volume_pictures_Wish * t_2 = f__wish_view_pictures(v7, v8, v9, v10, v11);
v21 = t_2;
int64_t t_3 = (int64_t)108;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v9->len, 0)) tn_panic(1, 52999225433, t_3, v9->len);
int32_t t_4 = ((int32_t *)v9->p)[t_3];
uint8_t t_5 = (t_4 != 0);
if (t_5) {
uint8_t t_6 = f_is_wish(v21, v12);
t_5 = t_6;
}
v22 = t_5;
S_records_Row * t_7 = tn_alloc(sizeof(S_records_Row));
t_7->f0 = v15;
t_7->f1 = v16;
v23 = t_7;
tn_arr * t_8 = tn_arr_slice(v7, 94, (int64_t)108, 4, 5166, 52999225435);
v24 = t_8;
int64_t t_9 = (int64_t)4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v13->len, 0)) tn_panic(1, 52999225436, t_9, v13->len);
float t_10 = ((float *)v13->p)[t_9];
if ((t_10 == (0.0f))) {
S_volume_pictures_Frame * t_11 = f__frame_view_pictures(v7, v9);
S_volume_pictures_Drawing * t_12 = f_draw_shapes(v20, v23, v17, v18, ((tn_enum *)&tags[1]), t_11, v21, v24, v12, v22);
tn_str * t_13 = f__give_view_pictures(t_12, v19);
return t_13;
}
S_volume_pictures_Gas * t_14 = f__gas(v13, v14, (0.0f));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_67d16f15));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_c7802dc6));
#endif
t_15->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_67d16f15 *)t_15)->f0 = t_14;
#else
((V_c7802dc6 *)t_15)->f0 = t_14;
#endif
S_volume_pictures_Frame * t_16 = f__frame_view_pictures(v7, v9);
S_volume_pictures_Drawing * t_17 = f_draw_shapes(v20, v23, v17, v18, t_15, t_16, v21, v24, v12, v22);
tn_str * t_18 = f__give_view_pictures(t_17, v19);
return t_18;
}
static tn_str * f_volume_many_fault(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, double v6, tn_arr * v7, uint8_t v8) {
int32_t v9;
int64_t v10;
int64_t v11;
int64_t v12;
int32_t v13;
S_volume_pictures_Owner * v14;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5167, 52999225442);
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5168, 52999225442);
static void *const k_3 = (void *)f_volume_many_fault_lambda_view_pictures;
static void *const k_4 = (void *)f_volume_many_fault_lambda_view_pictures_n;
#if __SIZEOF_POINTER__ == 8
void * t_5 = tn_alloc(16);
#else
void * t_5 = tn_alloc(12);
#endif
*(void **)t_5 = (void *)f_volume_many_fault_lambda_view_pictures_n_2;
*(void * *)((char *)t_5 + 8) = v0;
S_volume_pictures_Owner * t_6 = f__owner_view_pictures(v0, v1, t_1, t_2, ((void *)&k_3), ((void *)&k_4), t_5);
v14 = t_6;
S_volume_pictures_Frame * t_7 = f__frame_view_pictures(v2, v4);
int64_t t_8 = (int64_t)108;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 52999225443, t_8, v4->len);
int32_t t_9 = ((int32_t *)v4->p)[t_8];
uint8_t t_10 = (t_9 != 0);
if (t_10) {
S_volume_pictures_Wish * t_11 = f__wish_view_pictures(v2, v3, v4, v5, v6);
uint8_t t_12 = f_is_wish(t_11, v7);
t_10 = t_12;
}
tn_str * t_13 = f_many_fault(v14, t_7, t_10, v8);
return t_13;
}
static tn_str * f_volume_show_many(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int64_t v10, double v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17) {
S_volume_pictures_Owner * v18;
S_volume_pictures_Owner * t_1 = f__owner_view_pictures(v0, v1, v2, v3, v4, v5, v6);
v18 = t_1;
S_volume_pictures_Frame * t_2 = f__frame_view_pictures(v7, v9);
S_volume_pictures_Wish * t_3 = f__wish_view_pictures(v7, v8, v9, v10, v11);
tn_arr * t_4 = tn_arr_slice(v7, 94, (int64_t)108, 4, 5166, 52999225452);
S_volume_pictures_Drawing * t_5 = f_draw_many(v18, v13, v14, v15, v16, t_2, t_3, t_4, v12);
tn_str * t_6 = f__give_view_pictures(t_5, v17);
return t_6;
}
static void f_volume_shut(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6) {
S_volume_pictures_Owner * t_1 = f__owner_view_pictures(v0, v1, v2, v3, v4, v5, v6);
f_shut_down(t_1);
}
static tn_str * f_volume_draw_over(void * v0, tn_arr * v1, void * v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, void * v7, tn_arr * v8) {
int64_t v9;
int32_t v10;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5167, 52999225464);
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5168, 52999225464);
static void *const k_3 = (void *)f_volume_draw_over_lambda_view_pictures;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f_volume_draw_over_lambda_view_pictures_n;
*(void * *)((char *)t_4 + 8) = v0;
S_volume_pictures_Owner * t_5 = f__owner_view_pictures(v0, v1, t_1, t_2, v2, ((void *)&k_3), t_4);
S_volume_pictures_Drawing * t_6 = f_draw_over(t_5, v3, v4, v5, v6, v7);
tn_str * t_7 = f__give_view_pictures(t_6, v8);
return t_7;
}
static void f_volume_drop_over(void * v0, tn_arr * v1, void * v2) {
int64_t v3;
int32_t v4;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5167, 52999225467);
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5168, 52999225467);
static void *const k_3 = (void *)f_volume_drop_over_lambda_view_pictures;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f_volume_drop_over_lambda_view_pictures_n;
*(void * *)((char *)t_4 + 8) = v0;
S_volume_pictures_Owner * t_5 = f__owner_view_pictures(v0, v1, t_1, t_2, v2, ((void *)&k_3), t_4);
f_drop_picture(t_5);
}
static void f_volume_release_times(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4, void * v5, void * v6, int64_t v7) {
S_volume_pictures_Owner * v8;
S_volume_pictures_Owner * t_1 = f__owner_view_pictures(v0, v1, v2, v3, v4, v5, v6);
v8 = t_1;
S_volume_times_Views * t_2 = v8->f4;
S_volume_times_Clock * t_3 = v8->f3;
f_release_volume_times(t_2, v7, t_3);
}
static inline uint8_t f_volume_undoes(tn_arr * v0, tn_arr * v1, float v2) {
uint8_t t_1 = f_undoes(v0, v1, v2);
return t_1;
}
static inline float f_ceilf(float v0) { return x_ceilf(v0); }
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4) { return x_nemi_gpu_row(v0, v1, v2, v3, v4->p); }
static inline int64_t f__floats_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline tn_str * f__text_gpu(void * v0, int32_t v1) { return tn_from_cstr(x_nemi_gpu_text(v0, v1)); }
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
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5167, 92073361553);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361553, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 5, ((int64_t)v1), INT64_C(0));
}
static inline uint8_t f_update_storage_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361612, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__floats_gpu(t_3, 3, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
return (t_4 != INT64_C(0));
}
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_address_gpu(v1);
tn_arr * t_4 = tn_del_arr_new(0, 1, 8, 5167, 92073361656);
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
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5163, 95126814836);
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
tn_arr * t_12 = tn_del_arr_new(0, 10, 8, 5167, 95126814858);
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
tn_arr * t_2 = tn_del_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 5167, 95126814950);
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
static inline uint8_t f_copy_color(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 69, ((int64_t)v1), ((int64_t)v2));
return (t_2 != INT64_C(0));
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
tn_del_alive(v0, 0, 95126815232);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = ((int64_t)t_1);
int32_t t_2 = v1->f1;
int32_t t_3 = v1->f2;
int64_t t_4 = f_pair_gpu(((int64_t)t_2), ((int64_t)t_3));
tn_del_alive(v0, 0, 95126815233);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_4;
uint8_t t_5 = v1->f3;
int64_t t_6 = f_yes_gpu(t_5);
tn_del_alive(v0, 0, 95126815234);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_6;
float t_7 = v1->f4;
int64_t t_8 = f_bits_gpu(t_7);
float t_9 = v1->f5;
int64_t t_10 = f_bits_gpu(t_9);
int64_t t_11 = f_pair_gpu(t_8, t_10);
tn_del_alive(v0, 0, 95126815235);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_11;
float t_12 = v1->f6;
int64_t t_13 = f_bits_gpu(t_12);
float t_14 = v1->f7;
int64_t t_15 = f_bits_gpu(t_14);
int64_t t_16 = f_pair_gpu(t_13, t_15);
tn_del_alive(v0, 0, 95126815236);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_16;
int32_t t_17 = v1->f8;
tn_del_alive(v0, 0, 95126815237);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = ((int64_t)t_17);
int32_t t_18 = v1->f9;
int32_t t_19 = v1->f10;
int64_t t_20 = f_pair_gpu(((int64_t)t_18), ((int64_t)t_19));
tn_del_alive(v0, 0, 95126815238);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
((int64_t *)v0->p)[v0->len++] = t_20;
}
static inline uint8_t f_begin_targets(S_gpu_Gpu * v0, tn_arr * v1, S_gpu_draw_Attachment * v2, float v3, uint8_t v4) {
tn_arr * v5;
S_gpu_draw_Attachment * v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->len;
if (__builtin_expect(!(t_2 <= 4), 0)) tn_assert_cmp(95126815243, tn_str_int(t_2), tn_str_int(4));
int32_t t_3 = v1->len;
int64_t t_4 = f_bits_gpu(v3);
int64_t t_5 = f_yes_gpu(v4);
tn_arr * t_6 = tn_del_arr_new(0, 3, 8, 5167, 95126815244);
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
static inline int32_t f_cells_flame_batch(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4) {
S_vec3 v5;
S_vec3 v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
S_vec3 v10;
S_vec4 v11;
S_vec3 v12;
float v13;
float v14;
S_vec3 v15;
S_vec3 v16;
tn_arr * v17;
int32_t v18;
double v19;
double v20;
double v21;
int32_t v22;
int32_t v23;
int32_t v24;
int64_t v25;
int32_t v26;
int32_t v27;
int64_t v28;
float v29;
float v30;
uint8_t t_1 = (v2 < 1);
if (!t_1) {
t_1 = (v2 > 64);
}
if (t_1) {
return 0;
}
S_vec3 t_2 = f_shader_new_vec3_float((0.0f));
v5 = t_2;
S_vec3 t_3 = f_shader_new_vec3_float((0.0f));
v6 = t_3;
S_vec3 t_4 = f_shader_new_vec3_float((0.0f));
tn_arr * t_5 = f_shader_fill_vec3((2 * v2), t_4);
v7 = t_5;
int32_t t_6 = v2;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
int64_t l_8 = v7->len; void *d_8 = (void *)v7->p;
int64_t t_9 = INT64_C(0) * 2;
int64_t t_10 = INT64_C(0) * 2;
int64_t t_11 = 1;
int64_t t_12 = t_10 + t_11;
int64_t t_13 = INT64_C(0) * 2;
int64_t t_14 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_9, (int64_t)(0) * 2, ((int64_t)(t_6) - 1) * 2 + 1, l_8) && tn_fits(t_12, (int64_t)(0) * 2, ((int64_t)(t_6) - 1) * 2 + 1, l_8) && tn_fits(t_13, (int64_t)(0) * 2, ((int64_t)(t_6) - 1) * 2 + 1, l_8) && tn_fits(t_14, (int64_t)(0) * 2, ((int64_t)(t_6) - 1) * 2 + 1, l_8), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_6; v8++) {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v1, (v8 * 8), &t_15), 0)) tn_panic(217, 15468593176, 0, 0);
v9 = t_15;
int64_t t_16 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_7, 0)) tn_panic(1, 15468593177, t_16, l_7);
S_vec4 t_17 = ((S_vec4 *)d_7)[t_16];
S_vec3 t_18 = f_shader_swz_vec4_xyz(t_17);
v10 = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v9, 7, &t_19), 0)) tn_panic(217, 15468593178, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_7, 0)) tn_panic(1, 15468593178, t_20, l_7);
S_vec4 t_21 = ((S_vec4 *)d_7)[t_20];
v11 = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_22), 0)) tn_panic(217, 15468593179, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_7, 0)) tn_panic(1, 15468593179, t_23, l_7);
S_vec4 t_24 = ((S_vec4 *)d_7)[t_23];
S_vec3 t_25 = f_shader_swz_vec4_xyz(t_24);
float t_26 = v11.f1;
float t_27 = v11.f2;
S_vec3 t_28 = f_shader_new_vec3_float_float_float(t_26, (1.0f), t_27);
S_vec3 t_29 = f_shader_mul_vec3_vec3(t_25, t_28);
v12 = t_29;
float t_30 = f__most_flame_batch(v10);
v13 = t_30;
float t_31 = f__most_flame_batch(v12);
v14 = t_31;
uint8_t t_32 = (v13 <= (10000000.0f));
if (t_32) {
t_32 = (v14 <= (10000000.0f));
}
uint8_t t_33 = t_32;
if (t_33) {
float t_34 = v12.f0;
t_33 = ((uint8_t)tn_lt_f32((0.0f), t_34));
}
uint8_t t_35 = t_33;
if (t_35) {
float t_36 = v12.f1;
t_35 = ((uint8_t)tn_lt_f32((0.0f), t_36));
}
uint8_t t_37 = t_35;
if (t_37) {
float t_38 = v12.f2;
t_37 = ((uint8_t)tn_lt_f32((0.0f), t_38));
}
if ((!t_37)) {
return 0;
}
float t_39 = tn_max_f32(v13, v14);
float t_40 = tn_max_f32((1.0f), t_39);
S_vec3 t_41 = f_shader_new_vec3_float((((16.0f) * (1.1920929e-7f)) * t_40));
v15 = t_41;
int64_t t_42 = ((int64_t)2 * (int64_t)v8);
S_vec3 t_43 = f_shader_sub_vec3_vec3(v10, v12);
S_vec3 t_44 = f_shader_sub_vec3_vec3(t_43, v15);
((S_vec3 *)d_8)[t_42] = t_44;
int64_t t_45 = (((int64_t)2 * (int64_t)v8) + (int64_t)1);
S_vec3 t_46 = f_shader_add_vec3_vec3(v10, v12);
S_vec3 t_47 = f_shader_add_vec3_vec3(t_46, v15);
((S_vec3 *)d_8)[t_45] = t_47;
S_vec3 t_48;
uint8_t t_49 = (v8 == 0);
switch (t_49) {
case INT64_C(1):
{
S_vec3 t_50 = ((S_vec3 *)d_8)[((int64_t)2 * (int64_t)v8)];
t_48 = t_50;
break;
}
default: {
S_vec3 t_51 = ((S_vec3 *)d_8)[((int64_t)2 * (int64_t)v8)];
S_vec3 t_52 = f_shader_fn_min_vec3_vec3(v5, t_51);
t_48 = t_52;
break;
}
}
v5 = t_48;
S_vec3 t_53;
uint8_t t_54 = (v8 == 0);
switch (t_54) {
case INT64_C(1):
{
int64_t t_55 = (((int64_t)2 * (int64_t)v8) + (int64_t)1);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593187, t_55, l_8);
S_vec3 t_56 = ((S_vec3 *)d_8)[t_55];
t_53 = t_56;
break;
}
default: {
int64_t t_57 = (((int64_t)2 * (int64_t)v8) + (int64_t)1);
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593187, t_57, l_8);
S_vec3 t_58 = ((S_vec3 *)d_8)[t_57];
S_vec3 t_59 = f_shader_fn_max_vec3_vec3(v6, t_58);
t_53 = t_59;
break;
}
}
v6 = t_53;
}
} else {
for (v8 = 0; v8 < t_6; v8++) {
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v1, (v8 * 8), &t_60), 0)) tn_panic(217, 15468593176, 0, 0);
v9 = t_60;
int64_t t_61 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_7, 0)) tn_panic(1, 15468593177, t_61, l_7);
S_vec4 t_62 = ((S_vec4 *)d_7)[t_61];
S_vec3 t_63 = f_shader_swz_vec4_xyz(t_62);
v10 = t_63;
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v9, 7, &t_64), 0)) tn_panic(217, 15468593178, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_7, 0)) tn_panic(1, 15468593178, t_65, l_7);
S_vec4 t_66 = ((S_vec4 *)d_7)[t_65];
v11 = t_66;
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_67), 0)) tn_panic(217, 15468593179, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_7, 0)) tn_panic(1, 15468593179, t_68, l_7);
S_vec4 t_69 = ((S_vec4 *)d_7)[t_68];
S_vec3 t_70 = f_shader_swz_vec4_xyz(t_69);
float t_71 = v11.f1;
float t_72 = v11.f2;
S_vec3 t_73 = f_shader_new_vec3_float_float_float(t_71, (1.0f), t_72);
S_vec3 t_74 = f_shader_mul_vec3_vec3(t_70, t_73);
v12 = t_74;
float t_75 = f__most_flame_batch(v10);
v13 = t_75;
float t_76 = f__most_flame_batch(v12);
v14 = t_76;
uint8_t t_77 = (v13 <= (10000000.0f));
if (t_77) {
t_77 = (v14 <= (10000000.0f));
}
uint8_t t_78 = t_77;
if (t_78) {
float t_79 = v12.f0;
t_78 = ((uint8_t)tn_lt_f32((0.0f), t_79));
}
uint8_t t_80 = t_78;
if (t_80) {
float t_81 = v12.f1;
t_80 = ((uint8_t)tn_lt_f32((0.0f), t_81));
}
uint8_t t_82 = t_80;
if (t_82) {
float t_83 = v12.f2;
t_82 = ((uint8_t)tn_lt_f32((0.0f), t_83));
}
if ((!t_82)) {
return 0;
}
float t_84 = tn_max_f32(v13, v14);
float t_85 = tn_max_f32((1.0f), t_84);
S_vec3 t_86 = f_shader_new_vec3_float((((16.0f) * (1.1920929e-7f)) * t_85));
v15 = t_86;
int64_t t_87 = ((int64_t)2 * (int64_t)v8);
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593184, t_87, l_8);
S_vec3 t_88 = f_shader_sub_vec3_vec3(v10, v12);
S_vec3 t_89 = f_shader_sub_vec3_vec3(t_88, v15);
((S_vec3 *)d_8)[t_87] = t_89;
int64_t t_90 = (((int64_t)2 * (int64_t)v8) + (int64_t)1);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593185, t_90, l_8);
S_vec3 t_91 = f_shader_add_vec3_vec3(v10, v12);
S_vec3 t_92 = f_shader_add_vec3_vec3(t_91, v15);
((S_vec3 *)d_8)[t_90] = t_92;
S_vec3 t_93;
uint8_t t_94 = (v8 == 0);
switch (t_94) {
case INT64_C(1):
{
int64_t t_95 = ((int64_t)2 * (int64_t)v8);
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593186, t_95, l_8);
S_vec3 t_96 = ((S_vec3 *)d_8)[t_95];
t_93 = t_96;
break;
}
default: {
int64_t t_97 = ((int64_t)2 * (int64_t)v8);
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593186, t_97, l_8);
S_vec3 t_98 = ((S_vec3 *)d_8)[t_97];
S_vec3 t_99 = f_shader_fn_min_vec3_vec3(v5, t_98);
t_93 = t_99;
break;
}
}
v5 = t_93;
S_vec3 t_100;
uint8_t t_101 = (v8 == 0);
switch (t_101) {
case INT64_C(1):
{
int64_t t_102 = (((int64_t)2 * (int64_t)v8) + (int64_t)1);
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593187, t_102, l_8);
S_vec3 t_103 = ((S_vec3 *)d_8)[t_102];
t_100 = t_103;
break;
}
default: {
int64_t t_104 = (((int64_t)2 * (int64_t)v8) + (int64_t)1);
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)l_8, 0)) tn_panic(1, 15468593187, t_104, l_8);
S_vec3 t_105 = ((S_vec3 *)d_8)[t_104];
S_vec3 t_106 = f_shader_fn_max_vec3_vec3(v6, t_105);
t_100 = t_106;
break;
}
}
v6 = t_100;
}

}

S_vec3 t_107 = f_shader_sub_vec3_vec3(v6, v5);
v16 = t_107;
float t_108 = v16.f0;
uint8_t t_109 = ((uint8_t)tn_lt_f32((0.0f), t_108));
if (t_109) {
float t_110 = v16.f1;
t_109 = ((uint8_t)tn_lt_f32((0.0f), t_110));
}
uint8_t t_111 = t_109;
if (t_111) {
float t_112 = v16.f2;
t_111 = ((uint8_t)tn_lt_f32((0.0f), t_112));
}
if ((!t_111)) {
return 0;
}
tn_arr * t_113 = tn_del_arr_fill(12, &(int64_t){ INT64_C(0) }, 8, 5167, 15468593192);
v17 = t_113;
v18 = 0;
float t_114 = v16.f0;
v19 = ((4.0) / ((double)t_114));
float t_115 = v16.f1;
v20 = ((4.0) / ((double)t_115));
float t_116 = v16.f2;
v21 = ((4.0) / ((double)t_116));
int32_t t_117 = v2;
int64_t l_118 = v7->len; void *d_118 = (void *)v7->p;
int64_t t_119 = INT64_C(0) * 2;
int64_t t_120 = INT64_C(0) * 2;
int64_t t_121 = 1;
int64_t t_122 = t_120 + t_121;
int64_t t_123 = INT64_C(0) * 2;
int64_t t_124 = INT64_C(0) * 2;
int64_t t_125 = 1;
int64_t t_126 = t_124 + t_125;
int64_t t_127 = INT64_C(0) * 2;
int64_t t_128 = INT64_C(0) * 2;
int64_t t_129 = 1;
int64_t t_130 = t_128 + t_129;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_119, (int64_t)(0) * 2, ((int64_t)(t_117) - 1) * 2 + 1, l_118) && tn_fits(t_122, (int64_t)(0) * 2, ((int64_t)(t_117) - 1) * 2 + 1, l_118) && tn_fits(t_123, (int64_t)(0) * 2, ((int64_t)(t_117) - 1) * 2 + 1, l_118) && tn_fits(t_126, (int64_t)(0) * 2, ((int64_t)(t_117) - 1) * 2 + 1, l_118) && tn_fits(t_127, (int64_t)(0) * 2, ((int64_t)(t_117) - 1) * 2 + 1, l_118) && tn_fits(t_130, (int64_t)(0) * 2, ((int64_t)(t_117) - 1) * 2 + 1, l_118), 1), 1, 1.0)) {
for (v22 = 0; v22 < t_117; v22++) {
int64_t t_131 = ((int64_t)2 * (int64_t)v22);
float t_132 = ((S_vec3 *)d_118)[t_131].f0;
int64_t t_133 = (((int64_t)2 * (int64_t)v22) + (int64_t)1);
float t_134 = ((S_vec3 *)d_118)[t_133].f0;
float t_135 = v5.f0;
int32_t t_136 = f__touch_flame_batch(v17, 0, v22, t_132, t_134, t_135, v19);
int64_t t_137 = ((int64_t)2 * (int64_t)v22);
float t_138 = ((S_vec3 *)d_118)[t_137].f1;
int64_t t_139 = (((int64_t)2 * (int64_t)v22) + (int64_t)1);
float t_140 = ((S_vec3 *)d_118)[t_139].f1;
float t_141 = v5.f1;
int32_t t_142 = f__touch_flame_batch(v17, 4, v22, t_138, t_140, t_141, v20);
int32_t t_143; if (__builtin_expect(__builtin_mul_overflow(t_136, t_142, &t_143), 0)) tn_panic(217, 15468593198, 0, 0);
int64_t t_144 = ((int64_t)2 * (int64_t)v22);
float t_145 = ((S_vec3 *)d_118)[t_144].f2;
int64_t t_146 = (((int64_t)2 * (int64_t)v22) + (int64_t)1);
float t_147 = ((S_vec3 *)d_118)[t_146].f2;
float t_148 = v5.f2;
int32_t t_149 = f__touch_flame_batch(v17, 8, v22, t_145, t_147, t_148, v21);
int32_t t_150; if (__builtin_expect(__builtin_mul_overflow(t_143, t_149, &t_150), 0)) tn_panic(217, 15468593198, 0, 0);
int32_t t_151; if (__builtin_expect(__builtin_add_overflow(v18, t_150, &t_151), 0)) tn_panic(217, 15468593198, 0, 0);
v18 = t_151;
}
} else {
for (v22 = 0; v22 < t_117; v22++) {
int64_t t_152 = ((int64_t)2 * (int64_t)v22);
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_118, 0)) tn_panic(1, 15468593198, t_152, l_118);
float t_153 = ((S_vec3 *)d_118)[t_152].f0;
int64_t t_154 = (((int64_t)2 * (int64_t)v22) + (int64_t)1);
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)l_118, 0)) tn_panic(1, 15468593198, t_154, l_118);
float t_155 = ((S_vec3 *)d_118)[t_154].f0;
float t_156 = v5.f0;
int32_t t_157 = f__touch_flame_batch(v17, 0, v22, t_153, t_155, t_156, v19);
int64_t t_158 = ((int64_t)2 * (int64_t)v22);
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)l_118, 0)) tn_panic(1, 15468593198, t_158, l_118);
float t_159 = ((S_vec3 *)d_118)[t_158].f1;
int64_t t_160 = (((int64_t)2 * (int64_t)v22) + (int64_t)1);
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)l_118, 0)) tn_panic(1, 15468593198, t_160, l_118);
float t_161 = ((S_vec3 *)d_118)[t_160].f1;
float t_162 = v5.f1;
int32_t t_163 = f__touch_flame_batch(v17, 4, v22, t_159, t_161, t_162, v20);
int32_t t_164; if (__builtin_expect(__builtin_mul_overflow(t_157, t_163, &t_164), 0)) tn_panic(217, 15468593198, 0, 0);
int64_t t_165 = ((int64_t)2 * (int64_t)v22);
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)l_118, 0)) tn_panic(1, 15468593198, t_165, l_118);
float t_166 = ((S_vec3 *)d_118)[t_165].f2;
int64_t t_167 = (((int64_t)2 * (int64_t)v22) + (int64_t)1);
if (__builtin_expect((uint64_t)t_167 >= (uint64_t)l_118, 0)) tn_panic(1, 15468593198, t_167, l_118);
float t_168 = ((S_vec3 *)d_118)[t_167].f2;
float t_169 = v5.f2;
int32_t t_170 = f__touch_flame_batch(v17, 8, v22, t_166, t_168, t_169, v21);
int32_t t_171; if (__builtin_expect(__builtin_mul_overflow(t_164, t_170, &t_171), 0)) tn_panic(217, 15468593198, 0, 0);
int32_t t_172; if (__builtin_expect(__builtin_add_overflow(v18, t_171, &t_172), 0)) tn_panic(217, 15468593198, 0, 0);
v18 = t_172;
}

}

int64_t t_173 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)v3->len, 0)) tn_panic(1, 15468593200, t_173, v3->len);
S_vec4 t_174 = f_shader_new_vec4_vec3_float(v5, (0.0f));
((S_vec4 *)v3->p)[t_173] = t_174;
int32_t t_175; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_175), 0)) tn_panic(217, 15468593201, 0, 0);
int64_t t_176 = (int64_t)t_175;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v3->len, 0)) tn_panic(1, 15468593201, t_176, v3->len);
S_vec4 t_177 = f_shader_new_vec4_vec3_float(v16, (0.0f));
((S_vec4 *)v3->p)[t_176] = t_177;
int64_t l_178 = v17->len; void *d_178 = (void *)v17->p;
int64_t l_179 = v3->len; void *d_179 = (void *)v3->p;
{
for (v23 = 0; v23 < 4; v23++) {
{
for (v24 = 0; v24 < 4; v24++) {
int64_t t_180 = ((int64_t)8 + (int64_t)v23);
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)l_178, 0)) tn_panic(1, 15468593204, t_180, l_178);
int64_t t_181 = ((int64_t *)d_178)[t_180];
int64_t t_182 = ((int64_t)4 + (int64_t)v24);
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)l_178, 0)) tn_panic(1, 15468593204, t_182, l_178);
int64_t t_183 = ((int64_t *)d_178)[t_182];
v25 = (t_181 & t_183);
int32_t t_184; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_184), 0)) tn_panic(217, 15468593205, 0, 0);
int32_t t_185; if (__builtin_expect(__builtin_add_overflow(t_184, (4 * (v24 + (4 * v23))), &t_185), 0)) tn_panic(217, 15468593205, 0, 0);
v26 = t_185;
int64_t t_186 = v26;
int64_t t_187 = INT64_C(0) + t_186;
int64_t t_188 = v26;
int64_t t_189 = INT64_C(0) + t_188;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_178) && tn_fits_int(t_187, 0, 4) && tn_fits(t_187, 0, 4, l_179) && tn_fits_int(t_189, 0, 4) && tn_fits(t_189, 0, 4, l_179), 1), 1, 1.0)) {
for (v27 = 0; v27 < 4; v27++) {
int64_t t_190 = ((int64_t *)d_178)[(int64_t)v27];
v28 = (v25 & t_190);
v29 = ((float)(v28 & INT64_C(65535)));
v30 = ((float)((v28 >> (16 & 63)) & INT64_C(65535)));
if ((v2 <= 32)) {
int64_t t_191 = ((int64_t)v26 + (int64_t)v27);
S_vec4 t_192 = f_shader_new_vec4_float_float_float_float(v29, v30, (0.0f), (0.0f));
((S_vec4 *)d_179)[t_191] = t_192;
} else {
int64_t t_193 = ((int64_t)v26 + (int64_t)v27);
S_vec4 t_194 = f_shader_new_vec4_float_float_float_float(v29, v30, ((float)((v28 >> (32 & 63)) & INT64_C(65535))), ((float)((v28 >> (48 & 63)) & INT64_C(65535))));
((S_vec4 *)d_179)[t_193] = t_194;
}
}
} else {
for (v27 = 0; v27 < 4; v27++) {
int64_t t_195 = (int64_t)v27;
if (__builtin_expect((uint64_t)t_195 >= (uint64_t)l_178, 0)) tn_panic(1, 15468593207, t_195, l_178);
int64_t t_196 = ((int64_t *)d_178)[t_195];
v28 = (v25 & t_196);
v29 = ((float)(v28 & INT64_C(65535)));
v30 = ((float)((v28 >> (16 & 63)) & INT64_C(65535)));
if ((v2 <= 32)) {
int32_t t_197; if (__builtin_expect(__builtin_add_overflow(v26, v27, &t_197), 0)) tn_panic(217, 15468593210, 0, 0);
int64_t t_198 = (int64_t)t_197;
if (__builtin_expect((uint64_t)t_198 >= (uint64_t)l_179, 0)) tn_panic(1, 15468593210, t_198, l_179);
S_vec4 t_199 = f_shader_new_vec4_float_float_float_float(v29, v30, (0.0f), (0.0f));
((S_vec4 *)d_179)[t_198] = t_199;
} else {
int32_t t_200; if (__builtin_expect(__builtin_add_overflow(v26, v27, &t_200), 0)) tn_panic(217, 15468593210, 0, 0);
int64_t t_201 = (int64_t)t_200;
if (__builtin_expect((uint64_t)t_201 >= (uint64_t)l_179, 0)) tn_panic(1, 15468593210, t_201, l_179);
S_vec4 t_202 = f_shader_new_vec4_float_float_float_float(v29, v30, ((float)((v28 >> (32 & 63)) & INT64_C(65535))), ((float)((v28 >> (48 & 63)) & INT64_C(65535))));
((S_vec4 *)d_179)[t_201] = t_202;
}
}

}

}

}

}

}

int32_t t_203;
uint8_t t_204 = f_worth_flame_batch(v18, v2);
uint8_t t_205 = t_204;
switch (t_205) {
case INT64_C(1):
{
t_203 = v18;
break;
}
default: {
int32_t t_206; if (__builtin_expect(__builtin_sub_overflow(0, v18, &t_206), 0)) tn_panic(217, 15468593214, 0, 0);
t_203 = t_206;
break;
}
}
return t_203;
}
static inline float f__most_flame_batch(S_vec3 v0) {
float t_1 = v0.f0;
float t_2 = fabsf(t_1);
float t_3 = v0.f1;
float t_4 = fabsf(t_3);
float t_5 = tn_max_f32(t_2, t_4);
float t_6 = v0.f2;
float t_7 = fabsf(t_6);
float t_8 = tn_max_f32(t_5, t_7);
return t_8;
}
static inline int32_t f__cell_flame_batch(float v0, float v1, double v2, double v3) {
double t_1 = tn_max_f64((((((double)v0) - ((double)v1)) * v2) + v3), (0.0));
double t_2 = tn_min_f64(t_1, (3.0));
int32_t t_3 = tn_f2i32(t_2);
return t_3;
}
static inline int32_t f__touch_flame_batch(tn_arr * v0, int32_t v1, int32_t v2, float v3, float v4, float v5, double v6) {
int32_t v7;
int32_t v8;
int64_t v9;
int32_t v10;
int32_t t_1 = f__cell_flame_batch(v3, v5, v6, (-0.0001));
v7 = t_1;
int32_t t_2 = f__cell_flame_batch(v4, v5, v6, (0.0001));
v8 = t_2;
v9 = ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (v2 & 63)));
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t t_4 = v1;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_5, 0, 4) && tn_fits(t_5, 0, 4, l_3), 1), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_6 = ((int64_t)v1 + (int64_t)v10);
int64_t t_7 = ((int64_t *)d_3)[t_6];
int64_t t_8;
uint8_t t_9 = (v10 >= v7);
if (t_9) {
t_9 = (v10 <= v8);
}
uint8_t t_10 = t_9;
switch (t_10) {
case INT64_C(1):
{
t_8 = v9;
break;
}
default: {
t_8 = ((int64_t)INT64_C(0));
break;
}
}
((int64_t *)d_3)[t_6] = (t_7 | t_8);
}
} else {
for (v10 = 0; v10 < 4; v10++) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, v10, &t_11), 0)) tn_panic(217, 15468593226, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 15468593226, t_12, l_3);
int64_t t_13 = ((int64_t *)d_3)[t_12];
int64_t t_14;
uint8_t t_15 = (v10 >= v7);
if (t_15) {
t_15 = (v10 <= v8);
}
uint8_t t_16 = t_15;
switch (t_16) {
case INT64_C(1):
{
t_14 = v9;
break;
}
default: {
t_14 = ((int64_t)INT64_C(0));
break;
}
}
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 15468593226, t_12, l_3);
((int64_t *)d_3)[t_12] = (t_13 | t_14);
}

}

int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v8, v7, &t_17), 0)) tn_panic(217, 15468593227, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 1, &t_18), 0)) tn_panic(217, 15468593227, 0, 0);
return t_18;
}
static inline uint8_t f_worth_flame_batch(int32_t v0, int32_t v1) {
uint8_t t_1 = (v0 > 0);
if (t_1) {
t_1 = (v1 >= 24);
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v1 <= 64);
}
uint8_t t_3 = t_2;
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v0, &t_4), 0)) tn_panic(217, 15468593231, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v1, 64, &t_5), 0)) tn_panic(217, 15468593231, 0, 0);
t_3 = (t_4 <= t_5);
}
return t_3;
}
static inline uint8_t f__in_flame_quality(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f_fits_flame_quality(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = (int64_t)3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147598, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
uint8_t t_3 = f__in_flame_quality(t_2, (1.0f), (4096.0f));
uint8_t t_4 = t_3;
if (t_4) {
int64_t t_5 = ((int64_t)3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147598, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147598, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
uint8_t t_9 = f__in_flame_quality(t_6, (t_8 + (1.0f)), (8192.0f));
t_4 = t_9;
}
uint8_t t_10 = t_4;
if (t_10) {
int64_t t_11 = ((int64_t)3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147598, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
int64_t t_13 = ((int64_t)3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147598, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
uint8_t t_15 = f__in_flame_quality(t_12, (t_14 + (1.0f)), (16384.0f));
t_10 = t_15;
}
uint8_t t_16 = t_10;
if (t_16) {
int64_t t_17 = (int64_t)6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147598, t_17, v0->len);
float t_18 = ((float *)v0->p)[t_17];
uint8_t t_19 = f__in_flame_quality(t_18, (0.0f), (0.4f));
t_16 = t_19;
}
uint8_t t_20 = t_16;
if (t_20) {
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147598, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
uint8_t t_23 = f__in_flame_quality(t_22, (0.01f), (0.4f));
t_20 = t_23;
}
uint8_t t_24 = t_20;
if (t_24) {
int64_t t_25 = (int64_t)7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147598, t_25, v1->len);
int64_t t_26 = ((uint32_t *)v1->p)[t_25];
t_24 = (t_26 >= INT64_C(1));
}
uint8_t t_27 = t_24;
if (t_27) {
int64_t t_28 = (int64_t)7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147598, t_28, v1->len);
int64_t t_29 = ((uint32_t *)v1->p)[t_28];
int64_t t_30 = (int64_t)8;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147598, t_30, v1->len);
int64_t t_31 = ((uint32_t *)v1->p)[t_30];
t_27 = (t_29 <= t_31);
}
uint8_t t_32 = t_27;
if (t_32) {
int64_t t_33 = (int64_t)8;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147598, t_33, v1->len);
int64_t t_34 = ((uint32_t *)v1->p)[t_33];
t_32 = (t_34 <= INT64_C(128));
}
uint8_t t_35 = t_32;
if (t_35) {
int64_t t_36 = (int64_t)9;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147598, t_36, v1->len);
int64_t t_37 = ((uint32_t *)v1->p)[t_36];
t_35 = (t_37 <= INT64_C(8));
}
uint8_t t_38 = t_35;
if (t_38) {
int64_t t_39 = (int64_t)10;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147598, t_39, v1->len);
int64_t t_40 = ((uint32_t *)v1->p)[t_39];
t_38 = (t_40 <= INT64_C(3));
}
return t_38;
}
static inline S_flame_quality_Shown f_shown_flame_quality(S_vec3 v0, S_vec3 v1, tn_arr * v2) {
float v3;
float v4;
float v5;
float v6;
int32_t v7;
float v8;
float v9;
float v10;
float v11;
int32_t v12;
float v13;
float v14;
float v15;
float v16;
int32_t v17;
float v18;
float v19;
float v20;
float v21;
v3 = (1e30f);
v4 = (1e30f);
v5 = (-1e30f);
v6 = (-1e30f);
int64_t l_1 = v2->len; void *d_1 = (void *)v2->p;
{
for (v7 = 0; v7 < 2; v7++) {
float t_2;
uint8_t t_3 = (v7 != 0);
switch (t_3) {
case INT64_C(1):
{
float t_4 = v1.f2;
t_2 = t_4;
break;
}
default: {
float t_5 = v0.f2;
t_2 = t_5;
break;
}
}
v8 = t_2;
int64_t t_6 = (int64_t)8;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147618, t_6, l_1);
float t_7 = ((float *)d_1)[t_6];
v9 = (t_7 * v8);
int64_t t_8 = (int64_t)9;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147619, t_8, l_1);
float t_9 = ((float *)d_1)[t_8];
v10 = (t_9 * v8);
int64_t t_10 = (int64_t)11;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147620, t_10, l_1);
float t_11 = ((float *)d_1)[t_10];
v11 = (t_11 * v8);
{
for (v12 = 0; v12 < 2; v12++) {
float t_12;
uint8_t t_13 = (v12 != 0);
switch (t_13) {
case INT64_C(1):
{
float t_14 = v1.f1;
t_12 = t_14;
break;
}
default: {
float t_15 = v0.f1;
t_12 = t_15;
break;
}
}
v13 = t_12;
int64_t t_16 = (int64_t)4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147623, t_16, l_1);
float t_17 = ((float *)d_1)[t_16];
v14 = (t_17 * v13);
int64_t t_18 = (int64_t)5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147624, t_18, l_1);
float t_19 = ((float *)d_1)[t_18];
v15 = (t_19 * v13);
int64_t t_20 = (int64_t)7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147625, t_20, l_1);
float t_21 = ((float *)d_1)[t_20];
v16 = (t_21 * v13);
{
for (v17 = 0; v17 < 2; v17++) {
float t_22;
uint8_t t_23 = (v17 != 0);
switch (t_23) {
case INT64_C(1):
{
float t_24 = v1.f0;
t_22 = t_24;
break;
}
default: {
float t_25 = v0.f0;
t_22 = t_25;
break;
}
}
v18 = t_22;
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147628, t_26, l_1);
float t_27 = ((float *)d_1)[t_26];
int64_t t_28 = (int64_t)15;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147628, t_28, l_1);
float t_29 = ((float *)d_1)[t_28];
v19 = ((((t_27 * v18) + v16) + v11) + t_29);
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147629, t_30, l_1);
float t_31 = ((float *)d_1)[t_30];
int64_t t_32 = (int64_t)12;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147629, t_32, l_1);
float t_33 = ((float *)d_1)[t_32];
v20 = (((((t_31 * v18) + v14) + v9) + t_33) / v19);
int64_t t_34 = (int64_t)1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147630, t_34, l_1);
float t_35 = ((float *)d_1)[t_34];
int64_t t_36 = (int64_t)13;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_1, 0)) tn_panic(1, 15502147630, t_36, l_1);
float t_37 = ((float *)d_1)[t_36];
v21 = (((((t_35 * v18) + v15) + v10) + t_37) / v19);
uint8_t t_38 = (v19 > (1e-5f));
if (t_38) {
float t_39 = fabsf(v20);
t_38 = (t_39 <= (1e30f));
}
uint8_t t_40 = t_38;
if (t_40) {
float t_41 = fabsf(v21);
t_40 = (t_41 <= (1e30f));
}
if ((!t_40)) {
return ((S_flame_quality_Shown){ .f0 = 0, .f1 = v3, .f2 = v4, .f3 = v5, .f4 = v6 });
}
float t_42;
uint8_t t_43 = ((uint8_t)tn_lt_f32(v20, v3));
switch (t_43) {
case INT64_C(1):
{
t_42 = v20;
break;
}
default: {
t_42 = v3;
break;
}
}
v3 = t_42;
float t_44;
uint8_t t_45 = ((uint8_t)tn_lt_f32(v5, v20));
switch (t_45) {
case INT64_C(1):
{
t_44 = v20;
break;
}
default: {
t_44 = v5;
break;
}
}
v5 = t_44;
float t_46;
uint8_t t_47 = ((uint8_t)tn_lt_f32(v21, v4));
switch (t_47) {
case INT64_C(1):
{
t_46 = v21;
break;
}
default: {
t_46 = v4;
break;
}
}
v4 = t_46;
float t_48;
uint8_t t_49 = ((uint8_t)tn_lt_f32(v6, v21));
switch (t_49) {
case INT64_C(1):
{
t_48 = v21;
break;
}
default: {
t_48 = v6;
break;
}
}
v6 = t_48;
}

}

}

}

}

}

return ((S_flame_quality_Shown){ .f0 = 1, .f1 = v3, .f2 = v4, .f3 = v5, .f4 = v6 });
}
static inline uint8_t f__far_flame_quality(S_vec3 v0) {
float t_1 = v0.f0;
float t_2 = fabsf(t_1);
float t_3 = v0.f1;
float t_4 = fabsf(t_3);
float t_5 = tn_max_f32(t_2, t_4);
float t_6 = v0.f2;
float t_7 = fabsf(t_6);
float t_8 = tn_max_f32(t_5, t_7);
return (!(t_8 <= (10000000.0f)));
}
static inline float f_pixels_flame_quality(S_vec3 v0, S_vec3 v1, tn_arr * v2, int32_t v3, int32_t v4) {
float v5;
float v6;
S_flame_quality_Shown v7;
int32_t t_1 = v4 > v3 ? v4 : v3;
v5 = ((4.0f) * ((float)t_1));
float t_2 = tn_max_f32(v5, (32768.0f));
v6 = t_2;
uint8_t t_3 = (v3 <= 0);
if (!t_3) {
t_3 = (v4 <= 0);
}
uint8_t t_4 = t_3;
if (!t_4) {
uint8_t t_5 = f__far_flame_quality(v0);
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f__far_flame_quality(v1);
t_6 = t_7;
}
uint8_t t_8 = t_6;
if (!t_8) {
float t_9 = v1.f0;
float t_10 = v0.f0;
t_8 = ((uint8_t)tn_lt_f32(t_9, t_10));
}
uint8_t t_11 = t_8;
if (!t_11) {
float t_12 = v1.f1;
float t_13 = v0.f1;
t_11 = ((uint8_t)tn_lt_f32(t_12, t_13));
}
uint8_t t_14 = t_11;
if (!t_14) {
float t_15 = v1.f2;
float t_16 = v0.f2;
t_14 = ((uint8_t)tn_lt_f32(t_15, t_16));
}
if (t_14) {
return v6;
}
S_flame_quality_Shown t_17 = f_shown_flame_quality(v0, v1, v2);
v7 = t_17;
float t_18;
uint8_t t_19 = v7.f0;
uint8_t t_20 = t_19;
switch (t_20) {
case INT64_C(1):
{
float t_21 = v7.f3;
float t_22 = v7.f1;
float t_23 = v7.f4;
float t_24 = v7.f2;
float t_25 = tn_max_f32((((t_21 - t_22) * (0.5f)) * ((float)v3)), (((t_23 - t_24) * (0.5f)) * ((float)v4)));
float t_26 = tn_min_f32(v5, t_25);
t_18 = t_26;
break;
}
default: {
t_18 = v6;
break;
}
}
return t_18;
}
static inline int32_t f__round_flame_quality(float v0) {
float t_1 = floorf((v0 + (0.5f)));
int32_t t_2 = tn_f2i32(t_1);
return t_2;
}
static inline S_flame_quality_Choice f_choose_flame_quality(tn_arr * v0, tn_arr * v1, float v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6) {
int32_t v7;
int32_t v8;
float v9;
int32_t v10;
int32_t v11;
float v12;
int32_t v13;
float v14;
int32_t v15;
float v16;
float v17;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147664, t_1, v1->len);
int64_t t_2 = ((uint32_t *)v1->p)[t_1];
if ((t_2 == INT64_C(0))) {
return ((S_flame_quality_Choice){ .f0 = v3, .f1 = v4, .f2 = v5, .f3 = ((float)v3) });
}
int64_t t_3 = (int64_t)10;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147665, t_3, v1->len);
int64_t t_4 = ((uint32_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 15502147665, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
int32_t t_6 = t_5 < v3 ? t_5 : v3;
v7 = t_6;
int32_t t_7 = 0 > v6 ? 0 : v6;
int32_t t_8 = v7 < t_7 ? v7 : t_7;
v8 = t_8;
float t_9;
uint8_t t_10 = (v6 >= 0);
switch (t_10) {
case INT64_C(1):
{
int64_t t_11 = (int64_t)6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147667, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
t_9 = ((1.0f) + t_12);
break;
}
default: {
t_9 = (1.0f);
break;
}
}
v9 = t_9;
int64_t l_13 = v0->len; void *d_13 = (void *)v0->p;
for (;;) {
if (!(v8 < v7)) break;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(3, v8, &t_14), 0)) tn_panic(217, 15502147669, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_13, 0)) tn_panic(1, 15502147669, t_15, l_13);
float t_16 = ((float *)d_13)[t_15];
if (((uint8_t)tn_lt_f32(v2, (t_16 * v9)))) {
break;
}
v8 = (v8 + 1);
}


int64_t l_17 = v0->len; void *d_17 = (void *)v0->p;
for (;;) {
if (!(v8 > 0)) break;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(3, v8, &t_18), 0)) tn_panic(217, 15502147673, 0, 0);
int64_t t_19 = ((int64_t)t_18 - (int64_t)1);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_17, 0)) tn_panic(1, 15502147673, t_19, l_17);
float t_20 = ((float *)d_17)[t_19];
int64_t t_21 = (int64_t)6;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_17, 0)) tn_panic(1, 15502147673, t_21, l_17);
float t_22 = ((float *)d_17)[t_21];
if ((v2 >= (t_20 * ((1.0f) - t_22)))) {
break;
}
v8 = (v8 - 1);
}


int64_t t_23 = (int64_t)8;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147676, t_23, v1->len);
int64_t t_24 = ((uint32_t *)v1->p)[t_23];
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 15502147676, t_24, 4);
int32_t t_25 = ((int32_t)t_24);
int32_t t_26 = t_25 < v4 ? t_25 : v4;
v10 = t_26;
int64_t t_27 = (int64_t)7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147677, t_27, v1->len);
int64_t t_28 = ((uint32_t *)v1->p)[t_27];
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 15502147677, t_28, 4);
int32_t t_29 = ((int32_t)t_28);
int32_t t_30 = t_29 < v10 ? t_29 : v10;
v11 = t_30;
int64_t t_31 = ((int64_t)3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147678, t_31, v0->len);
float t_32 = ((float *)v0->p)[t_31];
float t_33 = f_ease_flame_rows((v2 / t_32));
v12 = t_33;
int64_t t_34 = (int64_t)9;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147679, t_34, v1->len);
int64_t t_35 = ((uint32_t *)v1->p)[t_34];
if (__builtin_expect((int32_t)t_35 != t_35, 0)) tn_panic(17, 15502147679, t_35, 4);
int32_t t_36 = ((int32_t)t_35);
int32_t t_37 = t_36 < v5 ? t_36 : v5;
v13 = t_37;
if ((v13 > 1)) {
int32_t t_38 = f__round_flame_quality((((float)(v13 - 1)) * v12));
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(1, t_38, &t_39), 0)) tn_panic(217, 15502147680, 0, 0);
v13 = t_39;
}
v14 = ((float)v8);
int64_t t_40 = (int64_t)1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 15502147682, t_40, v1->len);
int64_t t_41 = ((uint32_t *)v1->p)[t_40];
if ((t_41 != INT64_C(0))) {
v14 = (0.0f);
int32_t t_42 = v7;
int64_t l_43 = v0->len; void *d_43 = (void *)v0->p;
int64_t t_44 = 3;
int64_t t_45 = INT64_C(0) + t_44;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_45, 0, t_42) && tn_fits(t_45, 0, t_42, l_43), 1), 1, 1.0)) {
for (v15 = 0; v15 < t_42; v15++) {
float t_46 = ((float *)d_43)[((int64_t)3 + (int64_t)v15)];
v16 = t_46;
int64_t t_47 = (int64_t)2;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_43, 0)) tn_panic(1, 15502147687, t_47, l_43);
float t_48 = ((float *)d_43)[t_47];
v17 = (v16 * t_48);
float t_49 = f_ease_flame_rows((((v2 - v16) + v17) / ((2.0f) * v17)));
v14 = (v14 + t_49);
}
} else {
for (v15 = 0; v15 < t_42; v15++) {
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(3, v15, &t_50), 0)) tn_panic(217, 15502147686, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_43, 0)) tn_panic(1, 15502147686, t_51, l_43);
float t_52 = ((float *)d_43)[t_51];
v16 = t_52;
int64_t t_53 = (int64_t)2;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_43, 0)) tn_panic(1, 15502147687, t_53, l_43);
float t_54 = ((float *)d_43)[t_53];
v17 = (v16 * t_54);
float t_55 = f_ease_flame_rows((((v2 - v16) + v17) / ((2.0f) * v17)));
v14 = (v14 + t_55);
}

}

float t_56 = tn_min_f32(((float)v7), v14);
v14 = t_56;
int32_t t_57 = tn_f2i32((f_ceilf(v14)));
v8 = t_57;
}
int32_t t_58; if (__builtin_expect(__builtin_sub_overflow(v10, v11, &t_58), 0)) tn_panic(217, 15502147693, 0, 0);
int32_t t_59 = f__round_flame_quality((((float)t_58) * v12));
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v11, t_59, &t_60), 0)) tn_panic(217, 15502147693, 0, 0);
int32_t t_61 = t_60 < v10 ? t_60 : v10;
return ((S_flame_quality_Choice){ .f0 = v8, .f1 = t_61, .f2 = v13, .f3 = v14 });
}
static inline void f_forget_flame_quality(tn_arr * v0) {
int64_t t_1 = (int64_t)7;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147704, t_1, v0->len);
((double *)v0->p)[t_1] = (0.0);
int64_t t_2 = (int64_t)8;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147705, t_2, v0->len);
((double *)v0->p)[t_2] = (0.0);
int64_t t_3 = (int64_t)4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147706, t_3, v0->len);
((double *)v0->p)[t_3] = (0.0);
}
static inline uint8_t f_policy_fits(double v0, int32_t v1, int32_t v2, int32_t v3) {
uint8_t t_1 = (v0 >= (0.05));
if (t_1) {
t_1 = (v0 <= (100.0));
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v1 >= 2);
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v1 <= 120);
}
uint8_t t_4 = t_3;
if (t_4) {
t_4 = (v2 >= 1);
}
uint8_t t_5 = t_4;
if (t_5) {
t_5 = (v2 <= 32);
}
uint8_t t_6 = t_5;
if (t_6) {
t_6 = (v3 >= 1);
}
uint8_t t_7 = t_6;
if (t_7) {
t_7 = (v3 <= 64);
}
return t_7;
}
static inline uint8_t f_observe_flame_quality(tn_arr * v0, double v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, int64_t v7, double v8) {
int64_t v9;
double v10;
double v11;
uint8_t v12;
uint8_t v13;
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147713, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int64_t t_3 = tn_f2i(t_2);
v9 = t_3;
uint8_t t_4 = ((uint8_t)tn_lt_f64((0.0), v8));
if (t_4) {
t_4 = (v8 <= (10000.0));
}
uint8_t t_5 = (!t_4);
if (!t_5) {
t_5 = (v5 <= INT64_C(0));
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v5 <= v9);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v5 > v6);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v5 > v7);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = ((v7 - v5) > ((int64_t)v2));
}
if (t_9) {
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147715, t_10, v0->len);
double t_11 = ((double *)v0->p)[t_10];
((double *)v0->p)[t_10] = (t_11 + (1.0));
return 0;
}
uint8_t t_12 = (v9 != INT64_C(0));
if (t_12) {
t_12 = ((v5 - v9) > ((int64_t)v2));
}
if (t_12) {
f_forget_flame_quality(v0);
}
int64_t t_13 = (int64_t)6;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147719, t_13, v0->len);
((double *)v0->p)[t_13] = ((double)v5);
int64_t t_14 = (int64_t)5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147720, t_14, v0->len);
((double *)v0->p)[t_14] = v8;
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147721, t_15, v0->len);
double t_16 = ((double *)v0->p)[t_15];
((double *)v0->p)[t_15] = (t_16 + (1.0));
double t_17;
int64_t t_18 = (int64_t)4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147722, t_18, v0->len);
double t_19 = ((double *)v0->p)[t_18];
uint8_t t_20 = ((uint8_t)tn_lt_f64((0.0), t_19));
switch (t_20) {
case INT64_C(1):
{
int64_t t_21 = (int64_t)4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147722, t_21, v0->len);
double t_22 = ((double *)v0->p)[t_21];
t_17 = (((0.75) * t_22) + ((0.25) * v8));
break;
}
default: {
t_17 = v8;
break;
}
}
v10 = t_17;
int64_t t_23 = (int64_t)4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147723, t_23, v0->len);
((double *)v0->p)[t_23] = v10;
int64_t t_24 = (int64_t)7;
double t_25;
uint8_t t_26 = ((uint8_t)tn_lt_f64((v1 * (1.12)), v10));
switch (t_26) {
case INT64_C(1):
{
int64_t t_27 = (int64_t)7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147724, t_27, v0->len);
double t_28 = ((double *)v0->p)[t_27];
t_25 = (t_28 + (1.0));
break;
}
default: {
t_25 = (0.0);
break;
}
}
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147724, t_24, v0->len);
((double *)v0->p)[t_24] = t_25;
int64_t t_29 = (int64_t)8;
double t_30;
uint8_t t_31 = ((uint8_t)tn_lt_f64(v10, (v1 * (0.78))));
switch (t_31) {
case INT64_C(1):
{
int64_t t_32 = (int64_t)8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147725, t_32, v0->len);
double t_33 = ((double *)v0->p)[t_32];
t_30 = (t_33 + (1.0));
break;
}
default: {
t_30 = (0.0);
break;
}
}
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147725, t_29, v0->len);
((double *)v0->p)[t_29] = t_30;
int64_t t_34 = (int64_t)0;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147726, t_34, v0->len);
double t_35 = ((double *)v0->p)[t_34];
v11 = t_35;
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147727, t_36, v0->len);
double t_37 = ((double *)v0->p)[t_36];
v12 = (t_37 >= ((double)v3));
int64_t t_38 = (int64_t)8;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147728, t_38, v0->len);
double t_39 = ((double *)v0->p)[t_38];
v13 = (t_39 >= ((double)v4));
uint8_t t_40 = v12;
if (t_40) {
t_40 = ((uint8_t)tn_lt_f64((0.0), v11));
}
if (t_40) {
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147729, t_41, v0->len);
((double *)v0->p)[t_41] = (v11 - (1.0));
} else {
uint8_t t_42 = v13;
if (t_42) {
t_42 = (v11 < (4.0));
}
if (t_42) {
int64_t t_43 = (int64_t)0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147729, t_43, v0->len);
((double *)v0->p)[t_43] = (v11 + (1.0));
}
}
int64_t t_44 = (int64_t)0;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147730, t_44, v0->len);
double t_45 = ((double *)v0->p)[t_44];
if ((t_45 != v11)) {
int64_t t_46 = (int64_t)3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147731, t_46, v0->len);
double t_47 = ((double *)v0->p)[t_46];
((double *)v0->p)[t_46] = (t_47 + (1.0));
f_forget_flame_quality(v0);
} else {
uint8_t t_48 = v12;
if (!t_48) {
t_48 = v13;
}
if (t_48) {
int64_t t_49 = (int64_t)7;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147734, t_49, v0->len);
((double *)v0->p)[t_49] = (0.0);
int64_t t_50 = (int64_t)8;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v0->len, 0)) tn_panic(1, 15502147735, t_50, v0->len);
((double *)v0->p)[t_50] = (0.0);
}
}
return 1;
}
static inline S_flame_quality_Choice f_within_time(int32_t v0, int32_t v1, int32_t v2, float v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(0):
{
t_1 = 2;
break;
}
case INT64_C(1):
{
t_1 = 3;
break;
}
case INT64_C(2):
{
t_1 = 4;
break;
}
case INT64_C(3):
{
t_1 = 6;
break;
}
default: {
t_1 = 8;
break;
}
}
v4 = t_1;
int32_t t_3;
int32_t t_4 = v0;
switch (t_4) {
case INT64_C(0):
{
t_3 = 0;
break;
}
case INT64_C(1):
{
t_3 = 1;
break;
}
case INT64_C(2):
{
t_3 = 2;
break;
}
case INT64_C(3):
{
t_3 = 4;
break;
}
default: {
t_3 = 8;
break;
}
}
v5 = t_3;
int32_t t_5;
uint8_t t_6 = (v1 > 0);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v1, v4, &t_7), 0)) tn_panic(217, 15502147744, 0, 0);
int32_t t_8 = (t_7 / 8);
int32_t t_9 = t_8 > 1 ? t_8 : 1;
t_5 = t_9;
break;
}
default: {
t_5 = 0;
break;
}
}
v6 = t_5;
int32_t t_10 = v5 < v2 ? v5 : v2;
int32_t t_11 = 3 < v0 ? 3 : v0;
float t_12 = tn_min_f32(v3, ((float)t_11));
return ((S_flame_quality_Choice){ .f0 = 0, .f1 = v6, .f2 = t_10, .f3 = t_12 });
}
static inline float f_fmodf_flame_rows(float v0, float v1) { return x_fmodf(v0, v1); }
static inline S_flame_rows_Stand f_stand_of(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924839, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924839, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924839, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924839, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924839, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924839, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
int64_t t_13 = (int64_t)5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924839, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
S_flame_rows_Stand t_15 = (S_flame_rows_Stand){ .f0 = t_2, .f1 = t_4, .f2 = t_6, .f3 = t_8, .f4 = t_10, .f5 = t_12, .f6 = t_14 };
return t_15;
}
static inline float f_ease_flame_rows(float v0) {
float v1;
float t_1 = tn_max_f32(v0, (0.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
v1 = t_2;
return ((v1 * v1) * ((3.0f) - ((2.0f) * v1)));
}
static inline float f_curve_flame_rows(tn_arr * v0, int32_t v1, float v2) {
float v3;
float v4;
float t_1 = tn_max_f32(v2, (0.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
v3 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_3), 0)) tn_panic(217, 15518924862, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924862, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
v4 = t_5;
if (((uint8_t)tn_lt_f32(v3, v4))) {
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924863, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_8), 0)) tn_panic(217, 15518924863, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924863, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924863, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
float t_13 = f_ease_flame_rows((v3 / v4));
return (t_7 + ((t_10 - t_12) * t_13));
}
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_14), 0)) tn_panic(217, 15518924864, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924864, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_17), 0)) tn_panic(217, 15518924864, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924864, t_18, v0->len);
float t_19 = ((float *)v0->p)[t_18];
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_20), 0)) tn_panic(217, 15518924864, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924864, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
float t_23 = f_ease_flame_rows(((v3 - v4) / ((1.0f) - v4)));
return (t_16 + ((t_19 - t_22) * t_23));
}
static inline float f_age_flame_rows(tn_arr * v0, int32_t v1, float v2) {
float v3;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924869, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
v3 = (v2 - t_2);
uint8_t t_3 = ((uint8_t)tn_lt_f32(v3, (0.0f)));
if (!t_3) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_4), 0)) tn_panic(217, 15518924870, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924870, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
t_3 = (t_6 <= (0.0f));
}
uint8_t t_7 = t_3;
if (!t_7) {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 15518924870, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924870, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
t_7 = ((uint8_t)tn_lt_f32(v3, t_10));
}
if (t_7) {
return v3;
}
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_11), 0)) tn_panic(217, 15518924871, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924871, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
float t_14 = f_fmodf_flame_rows(v3, t_13);
return t_14;
}
static inline uint8_t f__near_flame_rows(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = tn_min_f32(t_1, t_2);
float t_4 = v0.f2;
float t_5 = tn_min_f32(t_3, t_4);
uint8_t t_6 = (t_5 >= (- (10000000.0f)));
if (t_6) {
float t_7 = v1.f0;
float t_8 = v1.f1;
float t_9 = tn_max_f32(t_7, t_8);
float t_10 = v1.f2;
float t_11 = tn_max_f32(t_9, t_10);
t_6 = (t_11 <= (10000000.0f));
}
return t_6;
}
static inline float f_time_of(tn_arr * v0, float v1) {
int64_t t_1 = (int64_t)7;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924876, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int64_t t_3 = (int64_t)8;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924876, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
return ((v1 * t_2) + t_4);
}
static void f__pack_mask(tn_arr * v0, tn_arr * v1, int32_t v2, float v3, float v4, float v5, float v6, float v7, tn_arr * v8, int32_t v9) {
float v10;
uint8_t v11;
float v12;
float v13;
float v14;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v2, 10, &t_1), 0)) tn_panic(217, 15518924879, 0, 0);
float t_2 = f_age_flame_rows(v0, t_1, v3);
v10 = t_2;
uint8_t t_3 = (v10 >= (0.0f));
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, 11, &t_4), 0)) tn_panic(217, 15518924880, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924880, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
t_3 = ((uint8_t)tn_lt_f32(v10, t_6));
}
v11 = t_3;
float t_7 = tn_max_f32(v10, (0.0f));
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, 11, &t_8), 0)) tn_panic(217, 15518924881, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924881, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
float t_11 = tn_min_f32(t_7, t_10);
v12 = t_11;
int64_t t_12 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v8->len, 0)) tn_panic(1, 15518924882, t_12, v8->len);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_13), 0)) tn_panic(217, 15518924882, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924882, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v2, 7, &t_16), 0)) tn_panic(217, 15518924882, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924882, t_17, v0->len);
float t_18 = ((float *)v0->p)[t_17];
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_19), 0)) tn_panic(217, 15518924882, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924882, t_20, v0->len);
float t_21 = ((float *)v0->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v2, 8, &t_22), 0)) tn_panic(217, 15518924882, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924882, t_23, v0->len);
float t_24 = ((float *)v0->p)[t_23];
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_25), 0)) tn_panic(217, 15518924882, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924882, t_26, v0->len);
float t_27 = ((float *)v0->p)[t_26];
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v2, 9, &t_28), 0)) tn_panic(217, 15518924882, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924882, t_29, v0->len);
float t_30 = ((float *)v0->p)[t_29];
int64_t t_31 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 15518924882, t_31, v1->len);
int64_t t_32 = ((uint32_t *)v1->p)[t_31];
S_vec4 t_33 = f_shader_new_vec4_float_float_float_float((v4 + ((t_15 + (t_18 * v12)) * v7)), (v5 + ((t_21 + (t_24 * v12)) * v7)), (v6 + ((t_27 + (t_30 * v12)) * v7)), ((float)t_32));
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v8->len, 0)) tn_panic(1, 15518924882, t_12, v8->len);
((S_vec4 *)v8->p)[t_12] = t_33;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_34), 0)) tn_panic(217, 15518924883, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v8->len, 0)) tn_panic(1, 15518924883, t_35, v8->len);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v2, 4, &t_36), 0)) tn_panic(217, 15518924883, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924883, t_37, v0->len);
float t_38 = ((float *)v0->p)[t_37];
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v2, 5, &t_39), 0)) tn_panic(217, 15518924883, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924883, t_40, v0->len);
float t_41 = ((float *)v0->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v2, 6, &t_42), 0)) tn_panic(217, 15518924883, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924883, t_43, v0->len);
float t_44 = ((float *)v0->p)[t_43];
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v2, 17, &t_45), 0)) tn_panic(217, 15518924883, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924883, t_46, v0->len);
float t_47 = ((float *)v0->p)[t_46];
S_vec4 t_48 = f_shader_new_vec4_float_float_float_float((t_38 * v7), (t_41 * v7), (t_44 * v7), t_47);
((S_vec4 *)v8->p)[t_35] = t_48;
v13 = (0.0f);
if (v11) {
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v2, 13, &t_49), 0)) tn_panic(217, 15518924885, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v2, 11, &t_50), 0)) tn_panic(217, 15518924885, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518924885, t_51, v0->len);
float t_52 = ((float *)v0->p)[t_51];
float t_53 = f_curve_flame_rows(v0, t_49, (v10 / t_52));
v13 = t_53;
}
float t_54;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v2, 18, &t_55), 0)) tn_panic(217, 15518924886, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v1->len, 0)) tn_panic(1, 15518924886, t_56, v1->len);
int64_t t_57 = ((uint32_t *)v1->p)[t_56];
uint8_t t_58 = (t_57 != INT64_C(0));
switch (t_58) {
case INT64_C(1):
{
t_54 = (1.0f);
break;
}
default: {
t_54 = (0.0f);
break;
}
}
v14 = t_54;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_59), 0)) tn_panic(217, 15518924887, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v8->len, 0)) tn_panic(1, 15518924887, t_60, v8->len);
S_vec4 t_61 = f_shader_new_vec4_float_float_float_float(v13, v14, (0.0f), (0.0f));
((S_vec4 *)v8->p)[t_60] = t_61;
}
static inline S_flame_rows_Packed f_pack_flame_rows(S_records_Row * v0, S_flame_rows_Stand v1, float v2, float v3, S_flame_rows_Target * v4) {
tn_arr * v5;
tn_arr * v6;
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
int64_t v14;
int32_t v15;
int32_t v16;
float v17;
float v18;
float v19;
float v20;
float v21;
float v22;
float v23;
uint8_t v24;
uint8_t v25;
int32_t v26;
int32_t v27;
int32_t v28;
float v29;
float v30;
float v31;
float v32;
float v33;
float v34;
float v35;
float v36;
float v37;
float v38;
float v39;
float v40;
int32_t v41;
float v42;
float v43;
float v44;
float v45;
float v46;
float v47;
float v48;
float v49;
float v50;
float v51;
float v52;
float v53;
int32_t v54;
tn_arr * v55;
float v56;
float v57;
float v58;
float v59;
S_vec3 v60;
S_vec3 v61;
tn_arr * t_1 = v0->f0;
v5 = t_1;
tn_arr * t_2 = v0->f1;
v6 = t_2;
float t_3 = f_time_of(v5, v2);
v7 = t_3;
v8 = (f_ceilf(v3));
float t_4 = v1.f3;
v9 = t_4;
float t_5 = v1.f0;
float t_6 = v1.f4;
v10 = (t_5 + (t_6 * v7));
float t_7 = v1.f1;
float t_8 = v1.f5;
v11 = (t_7 + (t_8 * v7));
float t_9 = v1.f2;
float t_10 = v1.f6;
v12 = (t_9 + (t_10 * v7));
int64_t t_11 = (int64_t)13;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v5->len, 0)) tn_panic(1, 15518924910, t_11, v5->len);
float t_12 = ((float *)v5->p)[t_11];
float t_13 = f_curve_flame_rows(v5, 9, (v7 / t_12));
v13 = t_13;
int64_t t_14 = (int64_t)22;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v6->len, 0)) tn_panic(1, 15518924911, t_14, v6->len);
int64_t t_15 = ((uint32_t *)v6->p)[t_14];
v14 = t_15;
int64_t t_16 = (int64_t)3288;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v6->len, 0)) tn_panic(1, 15518924912, t_16, v6->len);
int64_t t_17 = ((uint32_t *)v6->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 15518924912, t_17, 4);
v15 = ((int32_t)t_17);
v16 = 0;
v17 = (0.0f);
v18 = (0.0f);
v19 = (0.0f);
v20 = (0.0f);
v21 = (0.0f);
v22 = (0.0f);
v23 = (0.0f);
v24 = 0;
v25 = 1;
uint8_t t_18 = v4->f5;
if (t_18) {
int32_t t_19 = v15;
{
for (v26 = 0; v26 < t_19; v26++) {
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v26, 19, &t_20), 0)) tn_panic(217, 15518924923, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow((3288 + 1), t_20, &t_21), 0)) tn_panic(217, 15518924923, 0, 0);
tn_arr * t_22 = v4->f2;
int32_t t_23 = v4->f3;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v26, 3, &t_24), 0)) tn_panic(217, 15518924923, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_23, t_24, &t_25), 0)) tn_panic(217, 15518924923, 0, 0);
f__pack_mask(v5, v6, t_21, v7, v10, v11, v12, v9, t_22, t_25);
}

}

}
int64_t t_26 = ((int64_t)24 - (int64_t)1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v6->len, 0)) tn_panic(1, 15518924924, t_26, v6->len);
int64_t t_27 = ((uint32_t *)v6->p)[t_26];
if (__builtin_expect((int32_t)t_27 != t_27, 0)) tn_panic(17, 15518924924, t_27, 4);
int32_t t_28 = ((int32_t)t_27);
int64_t l_29 = v6->len; void *d_29 = (void *)v6->p;
int64_t l_30 = v5->len; void *d_30 = (void *)v5->p;
{
for (v27 = 0; v27 < t_28; v27++) {
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v27, 51, &t_31), 0)) tn_panic(217, 15518924925, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(24, t_31, &t_32), 0)) tn_panic(217, 15518924925, 0, 0);
v28 = t_32;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v28, 49, &t_33), 0)) tn_panic(217, 15518924926, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_29, 0)) tn_panic(1, 15518924926, t_34, l_29);
int64_t t_35 = ((uint32_t *)d_29)[t_34];
if (((uint8_t)tn_lt_f32(v8, ((float)t_35)))) {
continue;
}
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v28, 12, &t_36), 0)) tn_panic(217, 15518924927, 0, 0);
float t_37 = f_age_flame_rows(v5, t_36, v7);
v29 = t_37;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v28, 13, &t_38), 0)) tn_panic(217, 15518924928, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924928, t_39, l_30);
float t_40 = ((float *)d_30)[t_39];
v30 = t_40;
uint8_t t_41 = ((uint8_t)tn_lt_f32(v29, (0.0f)));
if (!t_41) {
t_41 = (v29 >= v30);
}
if (t_41) {
continue;
}
v31 = (v29 / v30);
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v28, 15, &t_42), 0)) tn_panic(217, 15518924931, 0, 0);
float t_43 = f_curve_flame_rows(v5, t_42, v31);
v32 = (t_43 * v13);
if ((v32 <= (0.0f))) {
continue;
}
v33 = (((0.5f) * v29) * v29);
int64_t t_44 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924934, t_44, l_30);
float t_45 = ((float *)d_30)[t_44];
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v28, 6, &t_46), 0)) tn_panic(217, 15518924934, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924934, t_47, l_30);
float t_48 = ((float *)d_30)[t_47];
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v28, 9, &t_49), 0)) tn_panic(217, 15518924934, 0, 0);
int64_t t_50 = (int64_t)t_49;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924934, t_50, l_30);
float t_51 = ((float *)d_30)[t_50];
v34 = (v10 + (((t_45 + (t_48 * v29)) + (t_51 * v33)) * v9));
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v28, 1, &t_52), 0)) tn_panic(217, 15518924935, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924935, t_53, l_30);
float t_54 = ((float *)d_30)[t_53];
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v28, 7, &t_55), 0)) tn_panic(217, 15518924935, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924935, t_56, l_30);
float t_57 = ((float *)d_30)[t_56];
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v28, 10, &t_58), 0)) tn_panic(217, 15518924935, 0, 0);
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924935, t_59, l_30);
float t_60 = ((float *)d_30)[t_59];
v35 = (v11 + (((t_54 + (t_57 * v29)) + (t_60 * v33)) * v9));
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v28, 2, &t_61), 0)) tn_panic(217, 15518924936, 0, 0);
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924936, t_62, l_30);
float t_63 = ((float *)d_30)[t_62];
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v28, 8, &t_64), 0)) tn_panic(217, 15518924936, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924936, t_65, l_30);
float t_66 = ((float *)d_30)[t_65];
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v28, 11, &t_67), 0)) tn_panic(217, 15518924936, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924936, t_68, l_30);
float t_69 = ((float *)d_30)[t_68];
v36 = (v12 + (((t_63 + (t_66 * v29)) + (t_69 * v33)) * v9));
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v28, 19, &t_70), 0)) tn_panic(217, 15518924937, 0, 0);
float t_71 = f_curve_flame_rows(v5, t_70, v31);
v37 = (t_71 * v9);
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v28, 3, &t_72), 0)) tn_panic(217, 15518924938, 0, 0);
int64_t t_73 = (int64_t)t_72;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924938, t_73, l_30);
float t_74 = ((float *)d_30)[t_73];
v38 = (t_74 * v37);
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v28, 4, &t_75), 0)) tn_panic(217, 15518924939, 0, 0);
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924939, t_76, l_30);
float t_77 = ((float *)d_30)[t_76];
v39 = (t_77 * v37);
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v28, 5, &t_78), 0)) tn_panic(217, 15518924940, 0, 0);
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924940, t_79, l_30);
float t_80 = ((float *)d_30)[t_79];
v40 = (t_80 * v37);
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v28, 30, &t_81), 0)) tn_panic(217, 15518924941, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_29, 0)) tn_panic(1, 15518924941, t_82, l_29);
int64_t t_83 = ((uint32_t *)d_29)[t_82];
if (__builtin_expect((int32_t)t_83 != t_83, 0)) tn_panic(17, 15518924941, t_83, 4);
v41 = ((int32_t)t_83);
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v28, 38, &t_84), 0)) tn_panic(217, 15518924942, 0, 0);
int64_t t_85 = (int64_t)t_84;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924942, t_85, l_30);
float t_86 = ((float *)d_30)[t_85];
v42 = t_86;
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(v28, 39, &t_87), 0)) tn_panic(217, 15518924943, 0, 0);
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924943, t_88, l_30);
float t_89 = ((float *)d_30)[t_88];
v43 = t_89;
int32_t t_90; if (__builtin_expect(__builtin_add_overflow(v28, 32, &t_90), 0)) tn_panic(217, 15518924944, 0, 0);
int64_t t_91 = (int64_t)t_90;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924944, t_91, l_30);
float t_92 = ((float *)d_30)[t_91];
v44 = t_92;
v45 = (1.0f);
v46 = (1.0f);
float t_93 = tn_min_f32(v38, v39);
float t_94 = tn_min_f32(t_93, v40);
v47 = t_94;
uint8_t t_95 = (v41 == 2);
if (!t_95) {
t_95 = (v41 == 4);
}
if (t_95) {
v48 = (1.24f);
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v28, 33, &t_96), 0)) tn_panic(217, 15518924951, 0, 0);
int64_t t_97 = (int64_t)t_96;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924951, t_97, l_30);
float t_98 = ((float *)d_30)[t_97];
float t_99;
uint8_t t_100 = ((uint8_t)tn_lt_f32((0.0f), v8));
switch (t_100) {
case INT64_C(1):
{
t_99 = (0.55f);
break;
}
default: {
t_99 = (0.0f);
break;
}
}
float t_101;
uint8_t t_102 = (v8 > (1.0f));
switch (t_102) {
case INT64_C(1):
{
t_101 = (0.22f);
break;
}
default: {
t_101 = (0.0f);
break;
}
}
float t_103;
uint8_t t_104 = (v8 > (2.0f));
switch (t_104) {
case INT64_C(1):
{
t_103 = (0.09f);
break;
}
default: {
t_103 = (0.0f);
break;
}
}
v49 = ((t_98 * ((((1.0f) + t_99) + t_101) + t_103)) + v44);
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(v28, 36, &t_105), 0)) tn_panic(217, 15518924952, 0, 0);
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924952, t_106, l_30);
float t_107 = ((float *)d_30)[t_106];
uint8_t t_108 = (t_107 != (0.0f));
if (!t_108) {
uint8_t t_109 = ((uint8_t)tn_lt_f32((0.0f), v43));
if (t_109) {
t_109 = ((uint8_t)tn_lt_f32((0.0f), v8));
}
t_108 = t_109;
}
uint8_t t_110 = t_108;
if (!t_110) {
t_110 = (v41 == 4);
}
if (t_110) {
float t_111 = sqrtf(((v48 * v48) + (v49 * v49)));
v45 = t_111;
if ((v41 == 4)) {
v45 = (v45 + (0.48f));
}
v46 = v45;
} else {
int32_t t_112; if (__builtin_expect(__builtin_add_overflow(v28, 31, &t_112), 0)) tn_panic(217, 15518924957, 0, 0);
int64_t t_113 = (int64_t)t_112;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924957, t_113, l_30);
float t_114 = ((float *)d_30)[t_113];
float t_115 = f_shader_fn_cos_float(t_114);
float t_116 = fabsf(t_115);
v50 = t_116;
int32_t t_117; if (__builtin_expect(__builtin_add_overflow(v28, 31, &t_117), 0)) tn_panic(217, 15518924958, 0, 0);
int64_t t_118 = (int64_t)t_117;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924958, t_118, l_30);
float t_119 = ((float *)d_30)[t_118];
float t_120 = f_shader_fn_sin_float(t_119);
float t_121 = fabsf(t_120);
v51 = t_121;
v45 = ((v50 * v48) + (v51 * v49));
v46 = ((v51 * v48) + (v50 * v49));
}
int32_t t_122; if (__builtin_expect(__builtin_add_overflow(v28, 34, &t_122), 0)) tn_panic(217, 15518924962, 0, 0);
int64_t t_123 = (int64_t)t_122;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924962, t_123, l_30);
float t_124 = ((float *)d_30)[t_123];
float t_125;
uint8_t t_126 = ((uint8_t)tn_lt_f32((0.0f), v8));
switch (t_126) {
case INT64_C(1):
{
t_125 = ((0.58f) * v43);
break;
}
default: {
t_125 = (0.0f);
break;
}
}
v47 = (v47 * (((v44 * (0.5f)) * ((1.0f) - ((0.65f) * t_124))) * ((1.0f) - t_125)));
} else {
if ((v41 != 0)) {
if ((v41 == 3)) {
float t_127;
uint8_t t_128 = ((uint8_t)tn_lt_f32((0.0f), v8));
switch (t_128) {
case INT64_C(1):
{
int32_t t_129; if (__builtin_expect(__builtin_add_overflow(v28, 44, &t_129), 0)) tn_panic(217, 15518924964, 0, 0);
int64_t t_130 = (int64_t)t_129;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924964, t_130, l_30);
float t_131 = ((float *)d_30)[t_130];
t_127 = ((0.65f) * t_131);
break;
}
default: {
t_127 = (0.0f);
break;
}
}
v45 = (((1.0f) + v42) + t_127);
} else {
float t_132;
uint8_t t_133 = (v41 == 5);
switch (t_133) {
case INT64_C(1):
{
t_132 = ((1.0f) + v42);
break;
}
default: {
t_132 = (((1.0f) + v42) + v43);
break;
}
}
v45 = t_132;
}
v46 = v45;
if ((v41 == 5)) {
v47 = (v47 * ((v44 * (0.55f)) / ((4.0f) + ((8.0f) * v43))));
}
}
}
v52 = (v38 * v45);
v53 = (v40 * v46);
S_vec3 t_134 = f_shader_new_vec3_float_float_float((v34 - v52), (v35 - v39), (v36 - v53));
S_vec3 t_135 = f_shader_new_vec3_float_float_float((v34 + v52), (v35 + v39), (v36 + v53));
uint8_t t_136 = f__near_flame_rows(t_134, t_135);
if ((!t_136)) {
v25 = 0;
}
if ((v16 == 0)) {
v17 = (v34 - v52);
v18 = (v35 - v39);
v19 = (v36 - v53);
v20 = (v34 + v52);
v21 = (v35 + v39);
v22 = (v36 + v53);
v23 = v47;
} else {
float t_137 = tn_min_f32(v17, (v34 - v52));
v17 = t_137;
float t_138 = tn_min_f32(v18, (v35 - v39));
v18 = t_138;
float t_139 = tn_min_f32(v19, (v36 - v53));
v19 = t_139;
float t_140 = tn_max_f32(v20, (v34 + v52));
v20 = t_140;
float t_141 = tn_max_f32(v21, (v35 + v39));
v21 = t_141;
float t_142 = tn_max_f32(v22, (v36 + v53));
v22 = t_142;
float t_143 = tn_min_f32(v23, v47);
v23 = t_143;
}
uint8_t t_144 = v4->f5;
if (t_144) {
int32_t t_145 = v4->f1;
int32_t t_146; if (__builtin_expect(__builtin_mul_overflow(v16, 8, &t_146), 0)) tn_panic(217, 15518924989, 0, 0);
int32_t t_147; if (__builtin_expect(__builtin_add_overflow(t_145, t_146, &t_147), 0)) tn_panic(217, 15518924989, 0, 0);
v54 = t_147;
tn_arr * t_148 = v4->f0;
v55 = t_148;
int64_t t_149 = (int64_t)v54;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518924991, t_149, v55->len);
S_vec4 t_150 = f_shader_new_vec4_float_float_float_float(v34, v35, v36, ((float)v41));
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518924991, t_149, v55->len);
((S_vec4 *)v55->p)[t_149] = t_150;
int32_t t_151; if (__builtin_expect(__builtin_add_overflow(v54, 1, &t_151), 0)) tn_panic(217, 15518924992, 0, 0);
int64_t t_152 = (int64_t)t_151;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518924992, t_152, v55->len);
S_vec4 t_153 = f_shader_new_vec4_float_float_float_float(v38, v39, v40, v32);
((S_vec4 *)v55->p)[t_152] = t_153;
int32_t t_154; if (__builtin_expect(__builtin_add_overflow(v54, 2, &t_154), 0)) tn_panic(217, 15518924993, 0, 0);
int64_t t_155 = (int64_t)t_154;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518924993, t_155, v55->len);
int32_t t_156; if (__builtin_expect(__builtin_add_overflow(v28, 23, &t_156), 0)) tn_panic(217, 15518924993, 0, 0);
int64_t t_157 = (int64_t)t_156;
if (__builtin_expect((uint64_t)t_157 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924993, t_157, l_30);
float t_158 = ((float *)d_30)[t_157];
int32_t t_159; if (__builtin_expect(__builtin_add_overflow(v28, 47, &t_159), 0)) tn_panic(217, 15518924993, 0, 0);
int64_t t_160 = (int64_t)t_159;
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924993, t_160, l_30);
float t_161 = ((float *)d_30)[t_160];
int32_t t_162; if (__builtin_expect(__builtin_add_overflow(v28, 42, &t_162), 0)) tn_panic(217, 15518924993, 0, 0);
int64_t t_163 = (int64_t)t_162;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924993, t_163, l_30);
float t_164 = ((float *)d_30)[t_163];
int32_t t_165; if (__builtin_expect(__builtin_add_overflow(v28, 45, &t_165), 0)) tn_panic(217, 15518924993, 0, 0);
int64_t t_166 = (int64_t)t_165;
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924993, t_166, l_30);
float t_167 = ((float *)d_30)[t_166];
S_vec4 t_168 = f_shader_new_vec4_float_float_float_float(t_158, t_161, t_164, t_167);
((S_vec4 *)v55->p)[t_155] = t_168;
int32_t t_169; if (__builtin_expect(__builtin_add_overflow(v54, 3, &t_169), 0)) tn_panic(217, 15518924994, 0, 0);
int64_t t_170 = (int64_t)t_169;
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518924994, t_170, v55->len);
int32_t t_171; if (__builtin_expect(__builtin_add_overflow(v28, 25, &t_171), 0)) tn_panic(217, 15518924994, 0, 0);
int64_t t_172 = (int64_t)t_171;
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924994, t_172, l_30);
float t_173 = ((float *)d_30)[t_172];
int32_t t_174; if (__builtin_expect(__builtin_add_overflow(v28, 26, &t_174), 0)) tn_panic(217, 15518924994, 0, 0);
int64_t t_175 = (int64_t)t_174;
if (__builtin_expect((uint64_t)t_175 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924994, t_175, l_30);
float t_176 = ((float *)d_30)[t_175];
int32_t t_177; if (__builtin_expect(__builtin_add_overflow(v28, 27, &t_177), 0)) tn_panic(217, 15518924994, 0, 0);
int64_t t_178 = (int64_t)t_177;
if (__builtin_expect((uint64_t)t_178 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924994, t_178, l_30);
float t_179 = ((float *)d_30)[t_178];
int32_t t_180; if (__builtin_expect(__builtin_add_overflow(v28, 41, &t_180), 0)) tn_panic(217, 15518924994, 0, 0);
int64_t t_181 = (int64_t)t_180;
if (__builtin_expect((uint64_t)t_181 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924994, t_181, l_30);
float t_182 = ((float *)d_30)[t_181];
S_vec4 t_183 = f_shader_new_vec4_float_float_float_float(t_173, t_176, t_179, t_182);
((S_vec4 *)v55->p)[t_170] = t_183;
float t_184;
uint8_t t_185 = (v41 == 2);
if (!t_185) {
t_185 = (v41 == 4);
}
uint8_t t_186 = t_185;
switch (t_186) {
case INT64_C(1):
{
int32_t t_187; if (__builtin_expect(__builtin_add_overflow(v28, 36, &t_187), 0)) tn_panic(217, 15518924995, 0, 0);
int64_t t_188 = (int64_t)t_187;
if (__builtin_expect((uint64_t)t_188 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924995, t_188, l_30);
float t_189 = ((float *)d_30)[t_188];
t_184 = t_189;
break;
}
default: {
t_184 = v42;
break;
}
}
v56 = t_184;
float t_190;
uint8_t t_191 = (v41 == 3);
switch (t_191) {
case INT64_C(1):
{
int32_t t_192; if (__builtin_expect(__builtin_add_overflow(v28, 36, &t_192), 0)) tn_panic(217, 15518924996, 0, 0);
int64_t t_193 = (int64_t)t_192;
if (__builtin_expect((uint64_t)t_193 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924996, t_193, l_30);
float t_194 = ((float *)d_30)[t_193];
t_190 = t_194;
break;
}
default: {
float t_195;
uint8_t t_196 = (v41 == 5);
switch (t_196) {
case INT64_C(1):
{
int32_t t_197; if (__builtin_expect(__builtin_add_overflow(v28, 43, &t_197), 0)) tn_panic(217, 15518924996, 0, 0);
int64_t t_198 = (int64_t)t_197;
if (__builtin_expect((uint64_t)t_198 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924996, t_198, l_30);
float t_199 = ((float *)d_30)[t_198];
t_195 = t_199;
break;
}
default: {
int32_t t_200; if (__builtin_expect(__builtin_add_overflow(v28, 31, &t_200), 0)) tn_panic(217, 15518924996, 0, 0);
int64_t t_201 = (int64_t)t_200;
if (__builtin_expect((uint64_t)t_201 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924996, t_201, l_30);
float t_202 = ((float *)d_30)[t_201];
t_195 = t_202;
break;
}
}
t_190 = t_195;
break;
}
}
v57 = t_190;
float t_203;
uint8_t t_204 = (v41 == 3);
switch (t_204) {
case INT64_C(1):
{
int32_t t_205; if (__builtin_expect(__builtin_add_overflow(v28, 44, &t_205), 0)) tn_panic(217, 15518924997, 0, 0);
int64_t t_206 = (int64_t)t_205;
if (__builtin_expect((uint64_t)t_206 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924997, t_206, l_30);
float t_207 = ((float *)d_30)[t_206];
t_203 = t_207;
break;
}
default: {
int32_t t_208; if (__builtin_expect(__builtin_add_overflow(v28, 33, &t_208), 0)) tn_panic(217, 15518924997, 0, 0);
int64_t t_209 = (int64_t)t_208;
if (__builtin_expect((uint64_t)t_209 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924997, t_209, l_30);
float t_210 = ((float *)d_30)[t_209];
t_203 = t_210;
break;
}
}
v58 = t_203;
int32_t t_211; if (__builtin_expect(__builtin_add_overflow(v54, 4, &t_211), 0)) tn_panic(217, 15518924998, 0, 0);
int64_t t_212 = (int64_t)t_211;
if (__builtin_expect((uint64_t)t_212 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518924998, t_212, v55->len);
int32_t t_213; if (__builtin_expect(__builtin_add_overflow(v28, 37, &t_213), 0)) tn_panic(217, 15518924998, 0, 0);
int64_t t_214 = (int64_t)t_213;
if (__builtin_expect((uint64_t)t_214 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924998, t_214, l_30);
float t_215 = ((float *)d_30)[t_214];
int32_t t_216; if (__builtin_expect(__builtin_add_overflow(v28, 40, &t_216), 0)) tn_panic(217, 15518924998, 0, 0);
int64_t t_217 = (int64_t)t_216;
if (__builtin_expect((uint64_t)t_217 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924998, t_217, l_30);
float t_218 = ((float *)d_30)[t_217];
S_vec4 t_219 = f_shader_new_vec4_float_float_float_float(t_215, v56, v43, t_218);
((S_vec4 *)v55->p)[t_212] = t_219;
int32_t t_220; if (__builtin_expect(__builtin_add_overflow(v54, 5, &t_220), 0)) tn_panic(217, 15518924999, 0, 0);
int64_t t_221 = (int64_t)t_220;
if (__builtin_expect((uint64_t)t_221 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518924999, t_221, v55->len);
int32_t t_222; if (__builtin_expect(__builtin_add_overflow(v28, 34, &t_222), 0)) tn_panic(217, 15518924999, 0, 0);
int64_t t_223 = (int64_t)t_222;
if (__builtin_expect((uint64_t)t_223 >= (uint64_t)l_30, 0)) tn_panic(1, 15518924999, t_223, l_30);
float t_224 = ((float *)d_30)[t_223];
S_vec4 t_225 = f_shader_new_vec4_float_float_float_float(v57, v44, v58, t_224);
((S_vec4 *)v55->p)[t_221] = t_225;
int32_t t_226; if (__builtin_expect(__builtin_add_overflow(v54, 6, &t_226), 0)) tn_panic(217, 15518925000, 0, 0);
int64_t t_227 = (int64_t)t_226;
if (__builtin_expect((uint64_t)t_227 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518925000, t_227, v55->len);
int32_t t_228; if (__builtin_expect(__builtin_add_overflow(v28, 35, &t_228), 0)) tn_panic(217, 15518925000, 0, 0);
int64_t t_229 = (int64_t)t_228;
if (__builtin_expect((uint64_t)t_229 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925000, t_229, l_30);
float t_230 = ((float *)d_30)[t_229];
int32_t t_231; if (__builtin_expect(__builtin_add_overflow(v28, 28, &t_231), 0)) tn_panic(217, 15518925000, 0, 0);
int64_t t_232 = (int64_t)t_231;
if (__builtin_expect((uint64_t)t_232 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925000, t_232, l_30);
float t_233 = ((float *)d_30)[t_232];
int32_t t_234; if (__builtin_expect(__builtin_add_overflow(v28, 29, &t_234), 0)) tn_panic(217, 15518925000, 0, 0);
int64_t t_235 = (int64_t)t_234;
if (__builtin_expect((uint64_t)t_235 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925000, t_235, l_30);
float t_236 = ((float *)d_30)[t_235];
int32_t t_237; if (__builtin_expect(__builtin_add_overflow(v28, 48, &t_237), 0)) tn_panic(217, 15518925000, 0, 0);
int64_t t_238 = (int64_t)t_237;
if (__builtin_expect((uint64_t)t_238 >= (uint64_t)l_29, 0)) tn_panic(1, 15518925000, t_238, l_29);
int64_t t_239 = ((uint32_t *)d_29)[t_238];
S_vec4 t_240 = f_shader_new_vec4_float_float_float_float(t_230, t_233, t_236, (((float)(t_239 & INT64_C(4095))) * (0.173f)));
if (__builtin_expect((uint64_t)t_227 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518925000, t_227, v55->len);
((S_vec4 *)v55->p)[t_227] = t_240;
int32_t t_241; if (__builtin_expect(__builtin_add_overflow(v54, 7, &t_241), 0)) tn_panic(217, 15518925001, 0, 0);
int64_t t_242 = (int64_t)t_241;
if (__builtin_expect((uint64_t)t_242 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518925001, t_242, v55->len);
int32_t t_243; if (__builtin_expect(__builtin_add_overflow(v28, 50, &t_243), 0)) tn_panic(217, 15518925001, 0, 0);
int64_t t_244 = (int64_t)t_243;
if (__builtin_expect((uint64_t)t_244 >= (uint64_t)l_29, 0)) tn_panic(1, 15518925001, t_244, l_29);
int64_t t_245 = ((uint32_t *)d_29)[t_244];
int32_t t_246; if (__builtin_expect(__builtin_add_overflow(v28, 49, &t_246), 0)) tn_panic(217, 15518925001, 0, 0);
int64_t t_247 = (int64_t)t_246;
if (__builtin_expect((uint64_t)t_247 >= (uint64_t)l_29, 0)) tn_panic(1, 15518925001, t_247, l_29);
int64_t t_248 = ((uint32_t *)d_29)[t_247];
int32_t t_249; if (__builtin_expect(__builtin_add_overflow(v28, 46, &t_249), 0)) tn_panic(217, 15518925001, 0, 0);
int64_t t_250 = (int64_t)t_249;
if (__builtin_expect((uint64_t)t_250 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925001, t_250, l_30);
float t_251 = ((float *)d_30)[t_250];
S_vec4 t_252 = f_shader_new_vec4_float_float_float_float(((float)((t_245 & (~v14)) | ((int64_t)((uint64_t)t_248 << (16 & 63))))), v45, v46, t_251);
if (__builtin_expect((uint64_t)t_242 >= (uint64_t)v55->len, 0)) tn_panic(1, 15518925001, t_242, v55->len);
((S_vec4 *)v55->p)[t_242] = t_252;
tn_arr * t_253 = v4->f4;
int32_t t_254 = t_253->len;
if ((t_254 > 0)) {
tn_arr * t_255 = v4->f4;
int64_t t_256 = (int64_t)v16;
int64_t t_257 = f_shader_cvt_u32_int(v27);
if (__builtin_expect((uint32_t)t_257 != t_257, 0)) tn_panic(17, 15518925002, t_257, 5);
if (__builtin_expect((uint64_t)t_256 >= (uint64_t)t_255->len, 0)) tn_panic(1, 15518925002, t_256, t_255->len);
((uint32_t *)t_255->p)[t_256] = t_257;
}
}
uint8_t t_258 = v24;
if (!t_258) {
int32_t t_259; if (__builtin_expect(__builtin_add_overflow(v28, 42, &t_259), 0)) tn_panic(217, 15518925004, 0, 0);
int64_t t_260 = (int64_t)t_259;
if (__builtin_expect((uint64_t)t_260 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925004, t_260, l_30);
float t_261 = ((float *)d_30)[t_260];
uint8_t t_262 = ((uint8_t)tn_lt_f32((0.0f), t_261));
if (t_262) {
int32_t t_263; if (__builtin_expect(__builtin_add_overflow(v28, 45, &t_263), 0)) tn_panic(217, 15518925004, 0, 0);
int64_t t_264 = (int64_t)t_263;
if (__builtin_expect((uint64_t)t_264 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925004, t_264, l_30);
float t_265 = ((float *)d_30)[t_264];
t_262 = ((uint8_t)tn_lt_f32((0.0f), t_265));
}
t_258 = t_262;
}
uint8_t t_266 = t_258;
if (!t_266) {
int32_t t_267; if (__builtin_expect(__builtin_add_overflow(v28, 25, &t_267), 0)) tn_panic(217, 15518925004, 0, 0);
int64_t t_268 = (int64_t)t_267;
if (__builtin_expect((uint64_t)t_268 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925004, t_268, l_30);
float t_269 = ((float *)d_30)[t_268];
t_266 = ((uint8_t)tn_lt_f32((0.0f), t_269));
}
uint8_t t_270 = t_266;
if (!t_270) {
int32_t t_271; if (__builtin_expect(__builtin_add_overflow(v28, 26, &t_271), 0)) tn_panic(217, 15518925004, 0, 0);
int64_t t_272 = (int64_t)t_271;
if (__builtin_expect((uint64_t)t_272 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925004, t_272, l_30);
float t_273 = ((float *)d_30)[t_272];
t_270 = ((uint8_t)tn_lt_f32((0.0f), t_273));
}
uint8_t t_274 = t_270;
if (!t_274) {
int32_t t_275; if (__builtin_expect(__builtin_add_overflow(v28, 27, &t_275), 0)) tn_panic(217, 15518925004, 0, 0);
int64_t t_276 = (int64_t)t_275;
if (__builtin_expect((uint64_t)t_276 >= (uint64_t)l_30, 0)) tn_panic(1, 15518925004, t_276, l_30);
float t_277 = ((float *)d_30)[t_276];
t_274 = ((uint8_t)tn_lt_f32((0.0f), t_277));
}
v24 = t_274;
int32_t t_278; if (__builtin_expect(__builtin_add_overflow(v16, 1, &t_278), 0)) tn_panic(217, 15518925005, 0, 0);
v16 = t_278;
}

}

uint8_t t_279 = (v16 > 0);
if (t_279) {
t_279 = ((uint8_t)tn_lt_f32((0.0f), v8));
}
if (t_279) {
int64_t t_280 = (int64_t)14;
if (__builtin_expect((uint64_t)t_280 >= (uint64_t)v5->len, 0)) tn_panic(1, 15518925008, t_280, v5->len);
float t_281 = ((float *)v5->p)[t_280];
v59 = (t_281 * v9);
v17 = (v17 - v59);
v19 = (v19 - v59);
v20 = (v20 + v59);
v22 = (v22 + v59);
}
S_vec3 t_282 = f_shader_new_vec3_float_float_float(v17, v18, v19);
v60 = t_282;
S_vec3 t_283 = f_shader_new_vec3_float_float_float(v20, v21, v22);
v61 = t_283;
uint8_t t_284 = v25;
if (t_284) {
uint8_t t_285 = f__near_flame_rows(v60, v61);
t_284 = t_285;
}
S_flame_rows_Packed t_286 = (S_flame_rows_Packed){ .f0 = t_284, .f1 = v16, .f2 = v15, .f3 = v14, .f4 = v7, .f5 = v13, .f6 = v60, .f7 = v61, .f8 = v23, .f9 = v24 };
return t_286;
}
static void f_pack_flow(tn_arr * v0, S_flame_rows_Stand v1, float v2, tn_arr * v3, int32_t v4) {
int64_t t_1 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 15518925021, t_1, v3->len);
float t_2 = v1.f0;
float t_3 = v1.f4;
float t_4 = v1.f1;
float t_5 = v1.f5;
float t_6 = v1.f2;
float t_7 = v1.f6;
float t_8 = v1.f3;
S_vec4 t_9 = f_shader_new_vec4_float_float_float_float((t_2 + (t_3 * v2)), (t_4 + (t_5 * v2)), (t_6 + (t_7 * v2)), t_8);
((S_vec4 *)v3->p)[t_1] = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_10), 0)) tn_panic(217, 15518925022, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 15518925022, t_11, v3->len);
int64_t t_12 = (int64_t)14;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925022, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
int64_t t_14 = ((int64_t)14 + (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925022, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
int64_t t_16 = ((int64_t)14 + (int64_t)2);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925022, t_16, v0->len);
float t_17 = ((float *)v0->p)[t_16];
int64_t t_18 = ((int64_t)14 + (int64_t)3);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925022, t_18, v0->len);
float t_19 = ((float *)v0->p)[t_18];
S_vec4 t_20 = f_shader_new_vec4_float_float_float_float(t_13, t_15, t_17, t_19);
((S_vec4 *)v3->p)[t_11] = t_20;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_21), 0)) tn_panic(217, 15518925023, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 15518925023, t_22, v3->len);
int64_t t_23 = ((int64_t)14 + (int64_t)4);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925023, t_23, v0->len);
float t_24 = ((float *)v0->p)[t_23];
int64_t t_25 = ((int64_t)14 + (int64_t)5);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925023, t_25, v0->len);
float t_26 = ((float *)v0->p)[t_25];
int64_t t_27 = ((int64_t)14 + (int64_t)6);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925023, t_27, v0->len);
float t_28 = ((float *)v0->p)[t_27];
int64_t t_29 = ((int64_t)14 + (int64_t)7);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 15518925023, t_29, v0->len);
float t_30 = ((float *)v0->p)[t_29];
S_vec4 t_31 = f_shader_new_vec4_float_float_float_float(t_24, t_26, t_28, t_30);
((S_vec4 *)v3->p)[t_22] = t_31;
}
static inline S_flame_rows_Packed f_pack_all(S_records_Row * v0, float v1, float v2, uint8_t v3, tn_arr * v4, tn_arr * v5, int32_t v6, int32_t v7, tn_arr * v8) {
S_flame_rows_Stand v9;
S_flame_rows_Packed v10;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f0;
S_flame_rows_Stand t_3 = f_stand_of(t_2);
v9 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 5, &t_4), 0)) tn_panic(217, 15518925029, 0, 0);
S_flame_rows_Target * t_5 = tn_alloc(sizeof(S_flame_rows_Target));
t_5->f0 = v4;
t_5->f1 = t_4;
t_5->f2 = v5;
t_5->f3 = v7;
t_5->f4 = v8;
t_5->f5 = 1;
S_flame_rows_Packed t_6 = f_pack_flame_rows(v0, v9, v1, v2, t_5);
v10 = t_6;
int64_t t_7 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 15518925030, t_7, v4->len);
int32_t t_8 = v10.f1;
int32_t t_9 = v10.f2;
int64_t t_10 = v10.f3;
int64_t t_11;
uint8_t t_12 = v3;
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = f_shader_cvt_u32_int(65536);
t_11 = t_13;
break;
}
default: {
int64_t t_14 = f_shader_cvt_u32_int(0);
t_11 = t_14;
break;
}
}
float t_15 = v10.f4;
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(((float)t_8), ((float)t_9), ((float)(t_10 | t_11)), t_15);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 15518925030, t_7, v4->len);
((S_vec4 *)v4->p)[t_7] = t_16;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_17), 0)) tn_panic(217, 15518925031, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v4->len, 0)) tn_panic(1, 15518925031, t_18, v4->len);
float t_19 = v10.f7.f0;
float t_20 = v10.f6.f0;
float t_21 = v10.f7.f1;
float t_22 = v10.f6.f1;
float t_23 = v10.f7.f2;
float t_24 = v10.f6.f2;
S_vec4 t_25 = f_shader_new_vec4_float_float_float_float(v2, (t_19 - t_20), (t_21 - t_22), (t_23 - t_24));
((S_vec4 *)v4->p)[t_18] = t_25;
tn_arr * t_26 = v0->f0;
float t_27 = v10.f4;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_28), 0)) tn_panic(217, 15518925032, 0, 0);
f_pack_flow(t_26, v9, t_27, v4, t_28);
S_flame_rows_Packed t_29 = v10;
tn_release(mark); tn_del_out(dr_1); return t_29;
}
static inline int64_t f__bits_volume_draw(float v0) {
int64_t t_1 = f_shader_x_bcu_float(v0);
return t_1;
}
static inline uint8_t f_undoes(tn_arr * v0, tn_arr * v1, float v2) {
int32_t v3;
int32_t v4;
float v5;
int32_t v6;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
{
for (v3 = 0; v3 < 4; v3++) {
{
for (v4 = 0; v4 < 4; v4++) {
v5 = (0.0f);
int64_t t_3 = INT64_C(0) * 4;
int64_t t_4 = v4;
int64_t t_5 = t_3 + t_4;
int64_t t_6 = v3;
int64_t t_7 = 4;
int64_t t_8 = t_6 * t_7;
int64_t t_9 = INT64_C(0) + t_8;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_5, (int64_t)(0) * 4, ((int64_t)(4) - 1) * 4 + 1, l_1) && tn_fits(t_9, 0, 4, l_2), 1), 1, 1.0)) {
for (v6 = 0; v6 < 4; v6++) {
float t_10 = ((float *)d_1)[(((int64_t)v6 * (int64_t)4) + (int64_t)v4)];
float t_11 = ((float *)d_2)[(((int64_t)v3 * (int64_t)4) + (int64_t)v6)];
v5 = (v5 + (t_10 * t_11));
}
} else {
for (v6 = 0; v6 < 4; v6++) {
int64_t t_12 = (((int64_t)v6 * (int64_t)4) + (int64_t)v4);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 16626221096, t_12, l_1);
float t_13 = ((float *)d_1)[t_12];
int64_t t_14 = (((int64_t)v3 * (int64_t)4) + (int64_t)v6);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_2, 0)) tn_panic(1, 16626221096, t_14, l_2);
float t_15 = ((float *)d_2)[t_14];
v5 = (v5 + (t_13 * t_15));
}

}

float t_16;
uint8_t t_17 = (v4 == v3);
switch (t_17) {
case INT64_C(1):
{
t_16 = (1.0f);
break;
}
default: {
t_16 = (0.0f);
break;
}
}
float t_18 = (v5 - t_16);
float t_19 = fabsf(t_18);
if ((!(t_19 <= v2))) {
return 0;
}
}

}

}

}

return 1;
}
static inline int64_t f__byte_volume_draw(float v0) {
double t_1 = tn_max_f64(((double)v0), (0.0));
double t_2 = tn_min_f64(t_1, (1.0));
double t_3 = floor(((t_2 * (255.0)) + (0.5)));
int64_t t_4 = tn_f2i(t_3);
return t_4;
}
static tn_arr * f_numbers_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6) {
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
S_vec3 v11;
uint8_t v12;
S_vec3 v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
tn_arr * t_1 = tn_arr_fill(88, &(uint32_t){ INT64_C(0) }, 4, 16626221107);
v7 = t_1;
int64_t l_2 = v7->len; void *d_2 = (void *)v7->p;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_2) && tn_fits(INT64_C(0), 0, 16, l_3), 1), 1, 1.0)) {
for (v8 = 0; v8 < 16; v8++) {
int64_t t_4 = (int64_t)v8;
float t_5 = ((float *)d_3)[(int64_t)v8];
int64_t t_6 = f__bits_volume_draw(t_5);
if (__builtin_expect((uint32_t)t_6 != t_6, 0)) tn_panic(17, 16626221108, t_6, 5);
((uint32_t *)d_2)[t_4] = t_6;
}
} else {
for (v8 = 0; v8 < 16; v8++) {
int64_t t_7 = (int64_t)v8;
int64_t t_8 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 16626221108, t_8, l_3);
float t_9 = ((float *)d_3)[t_8];
int64_t t_10 = f__bits_volume_draw(t_9);
if (__builtin_expect((uint32_t)t_10 != t_10, 0)) tn_panic(17, 16626221108, t_10, 5);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_2, 0)) tn_panic(1, 16626221108, t_7, l_2);
((uint32_t *)d_2)[t_7] = t_10;
}

}

int64_t l_11 = v7->len; void *d_11 = (void *)v7->p;
int64_t l_12 = v1->len; void *d_12 = (void *)v1->p;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
int64_t t_14 = 16;
int64_t t_15 = INT64_C(0) + t_14;
int64_t t_16 = 20;
int64_t t_17 = INT64_C(0) + t_16;
int64_t t_18 = 0;
int64_t t_19 = INT64_C(0) + t_18;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_15, 0, 4, l_11) && tn_fits(INT64_C(0), 0, 4, l_12) && tn_fits(t_17, 0, 4, l_11) && tn_fits(t_19, 0, 4, l_13), 1), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_20 = ((int64_t)16 + (int64_t)v9);
int64_t t_21 = ((uint32_t *)d_12)[(int64_t)v9];
((uint32_t *)d_11)[t_20] = t_21;
int64_t t_22 = ((int64_t)20 + (int64_t)v9);
float t_23 = ((float *)d_13)[((int64_t)0 + (int64_t)v9)];
int64_t t_24 = f__bits_volume_draw(t_23);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 16626221111, t_24, 5);
((uint32_t *)d_11)[t_22] = t_24;
}
} else {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_25 = ((int64_t)16 + (int64_t)v9);
int64_t t_26 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_12, 0)) tn_panic(1, 16626221110, t_26, l_12);
int64_t t_27 = ((uint32_t *)d_12)[t_26];
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_11, 0)) tn_panic(1, 16626221110, t_25, l_11);
((uint32_t *)d_11)[t_25] = t_27;
int64_t t_28 = ((int64_t)20 + (int64_t)v9);
int64_t t_29 = ((int64_t)0 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_13, 0)) tn_panic(1, 16626221111, t_29, l_13);
float t_30 = ((float *)d_13)[t_29];
int64_t t_31 = f__bits_volume_draw(t_30);
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 16626221111, t_31, 5);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_11, 0)) tn_panic(1, 16626221111, t_28, l_11);
((uint32_t *)d_11)[t_28] = t_31;
}

}

int64_t t_32 = (int64_t)24;
float t_33;
uint8_t t_34 = v5;
switch (t_34) {
case INT64_C(1):
{
t_33 = (1.0f);
break;
}
default: {
t_33 = (0.0f);
break;
}
}
int64_t t_35 = f__bits_volume_draw(t_33);
if (__builtin_expect((uint32_t)t_35 != t_35, 0)) tn_panic(17, 16626221113, t_35, 5);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221113, t_32, v7->len);
((uint32_t *)v7->p)[t_32] = t_35;
int64_t t_36 = (int64_t)25;
float t_37;
uint8_t t_38 = v6;
switch (t_38) {
case INT64_C(1):
{
t_37 = (1.0f);
break;
}
default: {
t_37 = (2.0f);
break;
}
}
int64_t t_39 = f__bits_volume_draw(t_37);
if (__builtin_expect((uint32_t)t_39 != t_39, 0)) tn_panic(17, 16626221114, t_39, 5);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221114, t_36, v7->len);
((uint32_t *)v7->p)[t_36] = t_39;
int64_t t_40 = (int64_t)26;
int64_t t_41 = (int64_t)4;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221115, t_41, v2->len);
float t_42 = ((float *)v2->p)[t_41];
int64_t t_43 = f__bits_volume_draw(t_42);
if (__builtin_expect((uint32_t)t_43 != t_43, 0)) tn_panic(17, 16626221115, t_43, 5);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221115, t_40, v7->len);
((uint32_t *)v7->p)[t_40] = t_43;
int64_t t_44 = (int64_t)27;
int64_t t_45 = (int64_t)5;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221116, t_45, v2->len);
float t_46 = ((float *)v2->p)[t_45];
int64_t t_47 = f__bits_volume_draw(t_46);
if (__builtin_expect((uint32_t)t_47 != t_47, 0)) tn_panic(17, 16626221116, t_47, 5);
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221116, t_44, v7->len);
((uint32_t *)v7->p)[t_44] = t_47;
int64_t l_48 = v7->len; void *d_48 = (void *)v7->p;
int64_t l_49 = v3->len; void *d_49 = (void *)v3->p;
int64_t l_50 = v2->len; void *d_50 = (void *)v2->p;
int64_t t_51 = 28;
int64_t t_52 = INT64_C(0) + t_51;
int64_t t_53 = 32;
int64_t t_54 = INT64_C(0) + t_53;
int64_t t_55 = 3;
int64_t t_56 = INT64_C(0) + t_55;
int64_t t_57 = 52;
int64_t t_58 = INT64_C(0) + t_57;
int64_t t_59 = 11;
int64_t t_60 = INT64_C(0) + t_59;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_52, 0, 3, l_48) && tn_fits(INT64_C(0), 0, 3, l_49) && tn_fits(t_54, 0, 3, l_48) && tn_fits(t_56, 0, 3, l_49) && tn_fits(t_58, 0, 3, l_48) && tn_fits(t_60, 0, 3, l_49), 1), 1, 1.0)) {
for (v10 = 0; v10 < 3; v10++) {
int64_t t_61 = ((int64_t)28 + (int64_t)v10);
float t_62 = ((float *)d_49)[(int64_t)v10];
int64_t t_63 = f__bits_volume_draw(t_62);
if (__builtin_expect((uint32_t)t_63 != t_63, 0)) tn_panic(17, 16626221118, t_63, 5);
((uint32_t *)d_48)[t_61] = t_63;
int64_t t_64 = ((int64_t)32 + (int64_t)v10);
float t_65 = ((float *)d_49)[((int64_t)3 + (int64_t)v10)];
int64_t t_66 = f__bits_volume_draw(t_65);
if (__builtin_expect((uint32_t)t_66 != t_66, 0)) tn_panic(17, 16626221119, t_66, 5);
((uint32_t *)d_48)[t_64] = t_66;
int64_t t_67 = ((int64_t)52 + (int64_t)v10);
float t_68 = ((float *)d_49)[((int64_t)11 + (int64_t)v10)];
int64_t t_69 = (int64_t)11;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_50, 0)) tn_panic(1, 16626221120, t_69, l_50);
float t_70 = ((float *)d_50)[t_69];
int64_t t_71 = f__bits_volume_draw((t_68 * t_70));
if (__builtin_expect((uint32_t)t_71 != t_71, 0)) tn_panic(17, 16626221120, t_71, 5);
((uint32_t *)d_48)[t_67] = t_71;
}
} else {
for (v10 = 0; v10 < 3; v10++) {
int64_t t_72 = ((int64_t)28 + (int64_t)v10);
int64_t t_73 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_49, 0)) tn_panic(1, 16626221118, t_73, l_49);
float t_74 = ((float *)d_49)[t_73];
int64_t t_75 = f__bits_volume_draw(t_74);
if (__builtin_expect((uint32_t)t_75 != t_75, 0)) tn_panic(17, 16626221118, t_75, 5);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_48, 0)) tn_panic(1, 16626221118, t_72, l_48);
((uint32_t *)d_48)[t_72] = t_75;
int64_t t_76 = ((int64_t)32 + (int64_t)v10);
int64_t t_77 = ((int64_t)3 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_49, 0)) tn_panic(1, 16626221119, t_77, l_49);
float t_78 = ((float *)d_49)[t_77];
int64_t t_79 = f__bits_volume_draw(t_78);
if (__builtin_expect((uint32_t)t_79 != t_79, 0)) tn_panic(17, 16626221119, t_79, 5);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_48, 0)) tn_panic(1, 16626221119, t_76, l_48);
((uint32_t *)d_48)[t_76] = t_79;
int64_t t_80 = ((int64_t)52 + (int64_t)v10);
int64_t t_81 = ((int64_t)11 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_49, 0)) tn_panic(1, 16626221120, t_81, l_49);
float t_82 = ((float *)d_49)[t_81];
int64_t t_83 = (int64_t)11;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_50, 0)) tn_panic(1, 16626221120, t_83, l_50);
float t_84 = ((float *)d_50)[t_83];
int64_t t_85 = f__bits_volume_draw((t_82 * t_84));
if (__builtin_expect((uint32_t)t_85 != t_85, 0)) tn_panic(17, 16626221120, t_85, 5);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_48, 0)) tn_panic(1, 16626221120, t_80, l_48);
((uint32_t *)d_48)[t_80] = t_85;
}

}

int64_t t_86 = (int64_t)31;
int64_t t_87 = (int64_t)6;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221122, t_87, v3->len);
float t_88 = ((float *)v3->p)[t_87];
int64_t t_89 = f__bits_volume_draw(t_88);
if (__builtin_expect((uint32_t)t_89 != t_89, 0)) tn_panic(17, 16626221122, t_89, 5);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221122, t_86, v7->len);
((uint32_t *)v7->p)[t_86] = t_89;
int64_t t_90 = (int64_t)35;
int64_t t_91 = (int64_t)7;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221123, t_91, v3->len);
float t_92 = ((float *)v3->p)[t_91];
int64_t t_93 = f__bits_volume_draw(t_92);
if (__builtin_expect((uint32_t)t_93 != t_93, 0)) tn_panic(17, 16626221123, t_93, 5);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221123, t_90, v7->len);
((uint32_t *)v7->p)[t_90] = t_93;
int64_t t_94 = (int64_t)36;
int64_t t_95 = (int64_t)6;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221124, t_95, v2->len);
float t_96 = ((float *)v2->p)[t_95];
int64_t t_97 = f__bits_volume_draw(t_96);
if (__builtin_expect((uint32_t)t_97 != t_97, 0)) tn_panic(17, 16626221124, t_97, 5);
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221124, t_94, v7->len);
((uint32_t *)v7->p)[t_94] = t_97;
int64_t t_98 = (int64_t)37;
int64_t t_99 = (int64_t)7;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221125, t_99, v2->len);
float t_100 = ((float *)v2->p)[t_99];
int64_t t_101 = f__bits_volume_draw(t_100);
if (__builtin_expect((uint32_t)t_101 != t_101, 0)) tn_panic(17, 16626221125, t_101, 5);
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221125, t_98, v7->len);
((uint32_t *)v7->p)[t_98] = t_101;
int64_t t_102 = (int64_t)38;
int64_t t_103 = (int64_t)8;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221126, t_103, v2->len);
float t_104 = ((float *)v2->p)[t_103];
int64_t t_105 = f__bits_volume_draw(t_104);
if (__builtin_expect((uint32_t)t_105 != t_105, 0)) tn_panic(17, 16626221126, t_105, 5);
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221126, t_102, v7->len);
((uint32_t *)v7->p)[t_102] = t_105;
int64_t t_106 = (int64_t)39;
int64_t t_107 = (int64_t)9;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221127, t_107, v2->len);
float t_108 = ((float *)v2->p)[t_107];
int64_t t_109 = f__bits_volume_draw(t_108);
if (__builtin_expect((uint32_t)t_109 != t_109, 0)) tn_panic(17, 16626221127, t_109, 5);
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221127, t_106, v7->len);
((uint32_t *)v7->p)[t_106] = t_109;
int64_t t_110 = (int64_t)13;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221128, t_110, v2->len);
float t_111 = ((float *)v2->p)[t_110];
int64_t t_112 = ((int64_t)13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221128, t_112, v2->len);
float t_113 = ((float *)v2->p)[t_112];
int64_t t_114 = ((int64_t)13 + (int64_t)2);
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221128, t_114, v2->len);
float t_115 = ((float *)v2->p)[t_114];
S_vec3 t_116 = f_shader_new_vec3_float_float_float(t_111, t_113, t_115);
v11 = t_116;
float t_117 = f_shader_fn_length_vec3(v11);
v12 = (t_117 > (1e-6f));
S_vec3 t_118;
uint8_t t_119 = v12;
switch (t_119) {
case INT64_C(1):
{
S_vec3 t_120 = f_shader_fn_normalize_vec3(v11);
t_118 = t_120;
break;
}
default: {
S_vec3 t_121 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
t_118 = t_121;
break;
}
}
v13 = t_118;
int64_t t_122 = (int64_t)40;
float t_123 = v13.f0;
int64_t t_124 = f__bits_volume_draw(t_123);
if (__builtin_expect((uint32_t)t_124 != t_124, 0)) tn_panic(17, 16626221131, t_124, 5);
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221131, t_122, v7->len);
((uint32_t *)v7->p)[t_122] = t_124;
int64_t t_125 = (int64_t)41;
float t_126 = v13.f1;
int64_t t_127 = f__bits_volume_draw(t_126);
if (__builtin_expect((uint32_t)t_127 != t_127, 0)) tn_panic(17, 16626221132, t_127, 5);
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221132, t_125, v7->len);
((uint32_t *)v7->p)[t_125] = t_127;
int64_t t_128 = (int64_t)42;
float t_129 = v13.f2;
int64_t t_130 = f__bits_volume_draw(t_129);
if (__builtin_expect((uint32_t)t_130 != t_130, 0)) tn_panic(17, 16626221133, t_130, 5);
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221133, t_128, v7->len);
((uint32_t *)v7->p)[t_128] = t_130;
int64_t t_131 = (int64_t)43;
float t_132;
uint8_t t_133 = v12;
switch (t_133) {
case INT64_C(1):
{
int64_t t_134 = ((int64_t)13 + (int64_t)3);
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221134, t_134, v2->len);
float t_135 = ((float *)v2->p)[t_134];
t_132 = t_135;
break;
}
default: {
t_132 = (0.0f);
break;
}
}
int64_t t_136 = f__bits_volume_draw(t_132);
if (__builtin_expect((uint32_t)t_136 != t_136, 0)) tn_panic(17, 16626221134, t_136, 5);
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221134, t_131, v7->len);
((uint32_t *)v7->p)[t_131] = t_136;
int64_t l_137 = v7->len; void *d_137 = (void *)v7->p;
int64_t l_138 = v2->len; void *d_138 = (void *)v2->p;
int64_t t_139 = 44;
int64_t t_140 = INT64_C(0) + t_139;
int64_t t_141 = 13;
int64_t t_142 = 4;
int64_t t_143 = t_141 + t_142;
int64_t t_144 = INT64_C(0) + t_143;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_140, 0, 3, l_137) && tn_fits(t_144, 0, 3, l_138), 1), 1, 1.0)) {
for (v14 = 0; v14 < 3; v14++) {
int64_t t_145 = ((int64_t)44 + (int64_t)v14);
float t_146 = ((float *)d_138)[(((int64_t)13 + (int64_t)4) + (int64_t)v14)];
float t_147 = tn_max_f32(t_146, (0.0f));
int64_t t_148 = f__bits_volume_draw(t_147);
if (__builtin_expect((uint32_t)t_148 != t_148, 0)) tn_panic(17, 16626221135, t_148, 5);
((uint32_t *)d_137)[t_145] = t_148;
}
} else {
for (v14 = 0; v14 < 3; v14++) {
int64_t t_149 = ((int64_t)44 + (int64_t)v14);
int64_t t_150 = (((int64_t)13 + (int64_t)4) + (int64_t)v14);
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)l_138, 0)) tn_panic(1, 16626221135, t_150, l_138);
float t_151 = ((float *)d_138)[t_150];
float t_152 = tn_max_f32(t_151, (0.0f));
int64_t t_153 = f__bits_volume_draw(t_152);
if (__builtin_expect((uint32_t)t_153 != t_153, 0)) tn_panic(17, 16626221135, t_153, 5);
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)l_137, 0)) tn_panic(1, 16626221135, t_149, l_137);
((uint32_t *)d_137)[t_149] = t_153;
}

}

int64_t t_154 = (int64_t)47;
int64_t t_155 = (int64_t)20;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221137, t_155, v2->len);
float t_156 = ((float *)v2->p)[t_155];
int64_t t_157 = f__byte_volume_draw(t_156);
int64_t t_158 = ((int64_t)20 + (int64_t)1);
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221137, t_158, v2->len);
float t_159 = ((float *)v2->p)[t_158];
int64_t t_160 = f__byte_volume_draw(t_159);
int64_t t_161 = ((int64_t)20 + (int64_t)2);
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221137, t_161, v2->len);
float t_162 = ((float *)v2->p)[t_161];
int64_t t_163 = f__byte_volume_draw(t_162);
int64_t t_164 = f__bits_volume_draw(((float)((t_157 + (t_160 * INT64_C(256))) + (t_163 * INT64_C(65536)))));
if (__builtin_expect((uint32_t)t_164 != t_164, 0)) tn_panic(17, 16626221137, t_164, 5);
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221137, t_154, v7->len);
((uint32_t *)v7->p)[t_154] = t_164;
int32_t t_165 = v4->len;
v15 = (t_165 / 8);
int64_t t_166 = (int64_t)48;
int64_t t_167 = (int64_t)10;
if (__builtin_expect((uint64_t)t_167 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221139, t_167, v2->len);
float t_168 = ((float *)v2->p)[t_167];
int64_t t_169 = f__bits_volume_draw(t_168);
if (__builtin_expect((uint32_t)t_169 != t_169, 0)) tn_panic(17, 16626221139, t_169, 5);
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221139, t_166, v7->len);
((uint32_t *)v7->p)[t_166] = t_169;
int64_t t_170 = (int64_t)49;
int64_t t_171 = f__bits_volume_draw(((float)v15));
if (__builtin_expect((uint32_t)t_171 != t_171, 0)) tn_panic(17, 16626221140, t_171, 5);
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221140, t_170, v7->len);
((uint32_t *)v7->p)[t_170] = t_171;
int64_t t_172 = (int64_t)50;
int64_t t_173 = (int64_t)9;
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221141, t_173, v3->len);
float t_174 = ((float *)v3->p)[t_173];
int64_t t_175 = f__bits_volume_draw(t_174);
if (__builtin_expect((uint32_t)t_175 != t_175, 0)) tn_panic(17, 16626221141, t_175, 5);
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221141, t_172, v7->len);
((uint32_t *)v7->p)[t_172] = t_175;
int64_t t_176 = (int64_t)51;
int64_t t_177 = (int64_t)10;
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221142, t_177, v3->len);
float t_178 = ((float *)v3->p)[t_177];
int64_t t_179 = f__bits_volume_draw(t_178);
if (__builtin_expect((uint32_t)t_179 != t_179, 0)) tn_panic(17, 16626221142, t_179, 5);
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221142, t_176, v7->len);
((uint32_t *)v7->p)[t_176] = t_179;
int64_t t_180 = (int64_t)55;
int64_t t_181 = (int64_t)12;
if (__builtin_expect((uint64_t)t_181 >= (uint64_t)v2->len, 0)) tn_panic(1, 16626221143, t_181, v2->len);
float t_182 = ((float *)v2->p)[t_181];
int64_t t_183 = f__bits_volume_draw(t_182);
if (__builtin_expect((uint32_t)t_183 != t_183, 0)) tn_panic(17, 16626221143, t_183, 5);
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)v7->len, 0)) tn_panic(1, 16626221143, t_180, v7->len);
((uint32_t *)v7->p)[t_180] = t_183;
int32_t t_184 = 4 < v15 ? 4 : v15;
int32_t t_185 = t_184;
int64_t l_186 = v7->len; void *d_186 = (void *)v7->p;
int64_t l_187 = v4->len; void *d_187 = (void *)v4->p;
{
for (v16 = 0; v16 < t_185; v16++) {
v17 = (v16 * 8);
int64_t t_188 = 56;
int64_t t_189 = v16;
int64_t t_190 = 4;
int64_t t_191 = t_189 * t_190;
int64_t t_192 = t_188 + t_191;
int64_t t_193 = INT64_C(0) + t_192;
int64_t t_194 = v17;
int64_t t_195 = INT64_C(0) + t_194;
int64_t t_196 = 72;
int64_t t_197 = v16;
int64_t t_198 = 4;
int64_t t_199 = t_197 * t_198;
int64_t t_200 = t_196 + t_199;
int64_t t_201 = INT64_C(0) + t_200;
int64_t t_202 = v17;
int64_t t_203 = 3;
int64_t t_204 = t_202 + t_203;
int64_t t_205 = INT64_C(0) + t_204;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_193, 0, 3, l_186) && tn_fits(t_195, 0, 3, l_187) && tn_fits(t_201, 0, 3, l_186) && tn_fits(t_205, 0, 3, l_187), 1), 1, 1.0)) {
for (v18 = 0; v18 < 3; v18++) {
int64_t t_206 = (((int64_t)56 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
float t_207 = ((float *)d_187)[((int64_t)v17 + (int64_t)v18)];
int64_t t_208 = f__bits_volume_draw(t_207);
if (__builtin_expect((uint32_t)t_208 != t_208, 0)) tn_panic(17, 16626221147, t_208, 5);
((uint32_t *)d_186)[t_206] = t_208;
int64_t t_209 = (((int64_t)72 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
float t_210 = ((float *)d_187)[(((int64_t)v17 + (int64_t)3) + (int64_t)v18)];
int64_t t_211 = f__bits_volume_draw(t_210);
if (__builtin_expect((uint32_t)t_211 != t_211, 0)) tn_panic(17, 16626221148, t_211, 5);
((uint32_t *)d_186)[t_209] = t_211;
}
} else {
for (v18 = 0; v18 < 3; v18++) {
int64_t t_212 = (((int64_t)56 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
int64_t t_213 = ((int64_t)v17 + (int64_t)v18);
if (__builtin_expect((uint64_t)t_213 >= (uint64_t)l_187, 0)) tn_panic(1, 16626221147, t_213, l_187);
float t_214 = ((float *)d_187)[t_213];
int64_t t_215 = f__bits_volume_draw(t_214);
if (__builtin_expect((uint32_t)t_215 != t_215, 0)) tn_panic(17, 16626221147, t_215, 5);
if (__builtin_expect((uint64_t)t_212 >= (uint64_t)l_186, 0)) tn_panic(1, 16626221147, t_212, l_186);
((uint32_t *)d_186)[t_212] = t_215;
int64_t t_216 = (((int64_t)72 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
int64_t t_217 = (((int64_t)v17 + (int64_t)3) + (int64_t)v18);
if (__builtin_expect((uint64_t)t_217 >= (uint64_t)l_187, 0)) tn_panic(1, 16626221148, t_217, l_187);
float t_218 = ((float *)d_187)[t_217];
int64_t t_219 = f__bits_volume_draw(t_218);
if (__builtin_expect((uint32_t)t_219 != t_219, 0)) tn_panic(17, 16626221148, t_219, 5);
if (__builtin_expect((uint64_t)t_216 >= (uint64_t)l_186, 0)) tn_panic(1, 16626221148, t_216, l_186);
((uint32_t *)d_186)[t_216] = t_219;
}

}

int64_t t_220 = ((int64_t)59 + ((int64_t)v16 * (int64_t)4));
int64_t t_221 = ((int64_t)v17 + (int64_t)6);
if (__builtin_expect((uint64_t)t_221 >= (uint64_t)l_187, 0)) tn_panic(1, 16626221150, t_221, l_187);
float t_222 = ((float *)d_187)[t_221];
int64_t t_223 = f__bits_volume_draw(t_222);
if (__builtin_expect((uint32_t)t_223 != t_223, 0)) tn_panic(17, 16626221150, t_223, 5);
if (__builtin_expect((uint64_t)t_220 >= (uint64_t)l_186, 0)) tn_panic(1, 16626221150, t_220, l_186);
((uint32_t *)d_186)[t_220] = t_223;
int64_t t_224 = ((int64_t)75 + ((int64_t)v16 * (int64_t)4));
int64_t t_225 = ((int64_t)v17 + (int64_t)7);
if (__builtin_expect((uint64_t)t_225 >= (uint64_t)l_187, 0)) tn_panic(1, 16626221151, t_225, l_187);
float t_226 = ((float *)d_187)[t_225];
int64_t t_227 = f__bits_volume_draw(t_226);
if (__builtin_expect((uint32_t)t_227 != t_227, 0)) tn_panic(17, 16626221151, t_227, 5);
if (__builtin_expect((uint64_t)t_224 >= (uint64_t)l_186, 0)) tn_panic(1, 16626221151, t_224, l_186);
((uint32_t *)d_186)[t_224] = t_227;
}

}

return v7;
}
static inline int32_t f_head_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6) {
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 8, l_1) && tn_fits(INT64_C(0), 0, 8, l_2), 1), 1, 1.0)) {
for (v7 = 0; v7 < 8; v7++) {
int64_t t_3 = (int64_t)v7;
float t_4 = ((float *)d_2)[(int64_t)v7];
((float *)d_1)[t_3] = t_4;
}
} else {
for (v7 = 0; v7 < 8; v7++) {
int64_t t_5 = (int64_t)v7;
int64_t t_6 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 16626221160, t_6, l_2);
float t_7 = ((float *)d_2)[t_6];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_1, 0)) tn_panic(1, 16626221160, t_5, l_1);
((float *)d_1)[t_5] = t_7;
}

}

int64_t t_8 = (int64_t)2;
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16626221161, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int64_t t_11 = tn_f2i(t_10);
int64_t t_12;
uint8_t t_13 = v5;
switch (t_13) {
case INT64_C(1):
{
t_12 = INT64_C(131072);
break;
}
default: {
t_12 = INT64_C(0);
break;
}
}
int64_t t_14;
uint8_t t_15 = v6;
switch (t_15) {
case INT64_C(1):
{
t_14 = INT64_C(65536);
break;
}
default: {
t_14 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221161, t_8, v0->len);
((float *)v0->p)[t_8] = ((float)((t_11 | t_12) | t_14));
v8 = 8;
int32_t t_16 = v3->len;
if ((t_16 > 0)) {
int64_t l_17 = v0->len; void *d_17 = (void *)v0->p;
int64_t l_18 = v3->len; void *d_18 = (void *)v3->p;
int64_t t_19 = 8;
int64_t t_20 = INT64_C(0) + t_19;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_20, 0, 4, l_17) && tn_fits(INT64_C(0), 0, 4, l_18), 1), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_21 = ((int64_t)8 + (int64_t)v9);
float t_22 = ((float *)d_18)[(int64_t)v9];
((float *)d_17)[t_21] = t_22;
}
} else {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_23 = ((int64_t)8 + (int64_t)v9);
int64_t t_24 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_18, 0)) tn_panic(1, 16626221164, t_24, l_18);
float t_25 = ((float *)d_18)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_17, 0)) tn_panic(1, 16626221164, t_23, l_17);
((float *)d_17)[t_23] = t_25;
}

}

int64_t t_26 = (int64_t)12;
int64_t t_27 = (int64_t)4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221165, t_27, v3->len);
float t_28 = ((float *)v3->p)[t_27];
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221165, t_26, v0->len);
((float *)v0->p)[t_26] = t_28;
int64_t t_29 = (int64_t)13;
int64_t t_30 = (int64_t)5;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221166, t_30, v3->len);
float t_31 = ((float *)v3->p)[t_30];
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221166, t_29, v0->len);
((float *)v0->p)[t_29] = t_31;
int64_t t_32 = (int64_t)14;
int64_t t_33 = (int64_t)6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221167, t_33, v3->len);
float t_34 = ((float *)v3->p)[t_33];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221167, t_32, v0->len);
((float *)v0->p)[t_32] = t_34;
int64_t t_35 = (int64_t)15;
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221168, t_36, v3->len);
float t_37 = ((float *)v3->p)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221168, t_35, v0->len);
((float *)v0->p)[t_35] = t_37;
int64_t t_38 = (int64_t)16;
int64_t t_39 = (int64_t)8;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221169, t_39, v3->len);
float t_40 = ((float *)v3->p)[t_39];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221169, t_38, v0->len);
((float *)v0->p)[t_38] = t_40;
int64_t t_41 = (int64_t)17;
int64_t t_42 = (int64_t)9;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221170, t_42, v3->len);
float t_43 = ((float *)v3->p)[t_42];
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221170, t_41, v0->len);
((float *)v0->p)[t_41] = t_43;
int64_t t_44 = (int64_t)18;
int64_t t_45 = (int64_t)8;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v4->len, 0)) tn_panic(1, 16626221171, t_45, v4->len);
float t_46 = ((float *)v4->p)[t_45];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221171, t_44, v0->len);
((float *)v0->p)[t_44] = t_46;
int64_t t_47 = (int64_t)19;
int64_t t_48 = (int64_t)10;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221172, t_48, v3->len);
float t_49 = ((float *)v3->p)[t_48];
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221172, t_47, v0->len);
((float *)v0->p)[t_47] = t_49;
int64_t l_50 = v0->len; void *d_50 = (void *)v0->p;
int64_t l_51 = v4->len; void *d_51 = (void *)v4->p;
int64_t t_52 = 20;
int64_t t_53 = INT64_C(0) + t_52;
int64_t t_54 = 3;
int64_t t_55 = INT64_C(0) + t_54;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_53, 0, 3, l_50) && tn_fits(t_55, 0, 3, l_51), 1), 1, 1.0)) {
for (v10 = 0; v10 < 3; v10++) {
int64_t t_56 = ((int64_t)20 + (int64_t)v10);
float t_57 = ((float *)d_51)[((int64_t)3 + (int64_t)v10)];
((float *)d_50)[t_56] = t_57;
}
} else {
for (v10 = 0; v10 < 3; v10++) {
int64_t t_58 = ((int64_t)20 + (int64_t)v10);
int64_t t_59 = ((int64_t)3 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_51, 0)) tn_panic(1, 16626221173, t_59, l_51);
float t_60 = ((float *)d_51)[t_59];
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_50, 0)) tn_panic(1, 16626221173, t_58, l_50);
((float *)d_50)[t_58] = t_60;
}

}

int64_t t_61 = (int64_t)23;
int64_t t_62 = (int64_t)7;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v4->len, 0)) tn_panic(1, 16626221174, t_62, v4->len);
float t_63 = ((float *)v4->p)[t_62];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221174, t_61, v0->len);
((float *)v0->p)[t_61] = t_63;
int64_t t_64 = (int64_t)24;
int64_t t_65 = (int64_t)11;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221175, t_65, v3->len);
float t_66 = ((float *)v3->p)[t_65];
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221175, t_64, v0->len);
((float *)v0->p)[t_64] = t_66;
int64_t t_67 = (int64_t)25;
int64_t t_68 = (int64_t)12;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v3->len, 0)) tn_panic(1, 16626221176, t_68, v3->len);
float t_69 = ((float *)v3->p)[t_68];
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221176, t_67, v0->len);
((float *)v0->p)[t_67] = t_69;
int64_t t_70 = (int64_t)26;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221177, t_70, v0->len);
((float *)v0->p)[t_70] = (0.0f);
int64_t t_71 = (int64_t)27;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v0->len, 0)) tn_panic(1, 16626221178, t_71, v0->len);
((float *)v0->p)[t_71] = (0.0f);
v8 = 28;
}
int64_t l_72 = v0->len; void *d_72 = (void *)v0->p;
int64_t l_73 = v2->len; void *d_73 = (void *)v2->p;
int64_t t_74 = v8;
int64_t t_75 = INT64_C(0) + t_74;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_75, 0, 12, l_72) && tn_fits(INT64_C(0), 0, 12, l_73), 1), 1, 1.0)) {
for (v11 = 0; v11 < 12; v11++) {
int64_t t_76 = ((int64_t)v8 + (int64_t)v11);
float t_77 = ((float *)d_73)[(int64_t)v11];
((float *)d_72)[t_76] = t_77;
}
} else {
for (v11 = 0; v11 < 12; v11++) {
int64_t t_78 = ((int64_t)v8 + (int64_t)v11);
int64_t t_79 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_73, 0)) tn_panic(1, 16626221181, t_79, l_73);
float t_80 = ((float *)d_73)[t_79];
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_72, 0)) tn_panic(1, 16626221181, t_78, l_72);
((float *)d_72)[t_78] = t_80;
}

}

return ((v8 / 4) + 3);
}
static inline int32_t f_draw_volume_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, int32_t v7, int32_t v8) {
int32_t v9;
uint8_t v10;
int32_t v11;
uint8_t v12;
uint8_t t_1 = f_begin_compute(v0, v1);
if ((!t_1)) {
return 0;
}
int32_t t_2 = v5->len;
int32_t t_3 = t_2;
int64_t l_4 = v5->len; void *d_4 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_3; v9++) {
int32_t t_5 = ((int32_t *)d_4)[(int64_t)v9];
f_compute_buffer(v0, v9, t_5);
}
} else {
for (v9 = 0; v9 < t_3; v9++) {
int64_t t_6 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 16626221191, t_6, l_4);
int32_t t_7 = ((int32_t *)d_4)[t_6];
f_compute_buffer(v0, v9, t_7);
}

}

uint8_t t_8 = f_compute_image(v0, 0, v4);
v10 = t_8;
int32_t t_9;
int64_t t_10 = f_fact_gpu(v0, 0);
uint8_t t_11 = (t_10 == INT64_C(0));
switch (t_11) {
case INT64_C(1):
{
t_9 = 1;
break;
}
default: {
t_9 = 0;
break;
}
}
v11 = t_9;
f_compute_texture(v0, v11, v2);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_12), 0)) tn_panic(217, 16626221195, 0, 0);
f_compute_texture(v0, t_12, v3);
f_compute_words(v0, v6);
uint8_t t_13 = v10;
if (t_13) {
uint8_t t_14 = f_dispatch_gpu(v0, ((int64_t)v7), ((int64_t)v8));
t_13 = t_14;
}
v12 = t_13;
f_end_compute(v0);
int32_t t_15;
uint8_t t_16 = v12;
switch (t_16) {
case INT64_C(1):
{
t_15 = 2;
break;
}
default: {
t_15 = 1;
break;
}
}
return t_15;
}
static inline S_volume_pictures_Drawing * f__failed_volume_pictures(tn_str * v0) {
S_volume_pictures_Drawing * t_1 = tn_alloc(sizeof(S_volume_pictures_Drawing));
t_1->f0 = v0;
t_1->f1 = 0;
t_1->f2 = (-1);
return t_1;
}
static inline uint8_t f_is_able(S_gpu_Gpu * v0) {
int64_t v1;
uint8_t t_1 = f_can_gpu(v0, 0);
if ((!t_1)) {
return 0;
}
int64_t t_2 = f_fact_gpu(v0, 0);
v1 = t_2;
uint8_t t_3 = (v1 == INT64_C(0));
if (!t_3) {
uint8_t t_4 = (v1 == INT64_C(3));
if (t_4) {
uint8_t t_5 = f_can_with(v0, 2, 9, 0);
t_4 = t_5;
}
t_3 = t_4;
}
uint8_t t_6 = t_3;
if (t_6) {
uint8_t t_7 = f_can_with(v0, 12, 12, 1);
t_6 = t_7;
}
return t_6;
}
static inline uint8_t f_is_ready_volume_pictures(S_gpu_Gpu * v0) {
uint8_t t_1 = f_is_able(v0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f_healthy_gpu(v0);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
uint8_t t_5 = f_can_update_shared(v0);
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (t_6) {
int64_t t_7 = f_fence_gpu(v0);
t_6 = (t_7 != INT64_C(0));
}
return t_6;
}
static inline uint8_t f__is_size(S_volume_pictures_Frame * v0) {
int32_t t_1 = v0->f6;
uint8_t t_2 = (t_1 > 0);
if (t_2) {
int32_t t_3 = v0->f7;
t_2 = (t_3 > 0);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0->f6;
t_4 = (t_5 <= 4096);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v0->f7;
t_6 = (t_7 <= 4096);
}
uint8_t t_8 = t_6;
if (t_8) {
int32_t t_9 = v0->f6;
int32_t t_10 = v0->f7;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 16642998377, 0, 0);
t_8 = (t_11 <= 4194304);
}
return t_8;
}
static inline uint8_t f__is_picture_volume_pictures(S_gpu_Gpu * v0, S_volume_pictures_Frame * v1, int32_t v2, int32_t v3) {
S_gpu_draw_TextureInfo v4;
E_5baa3b28 t_1 = f_texture_info(v0, v2);
E_5baa3b28 t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v4 = t_2.v0_0;
int32_t t_3 = v4.f2;
uint8_t t_4 = (t_3 == v3);
if (t_4) {
int32_t t_5 = v4.f0;
int32_t t_6 = v1->f6;
t_4 = (t_5 == t_6);
}
uint8_t t_7 = t_4;
if (t_7) {
int32_t t_8 = v4.f1;
int32_t t_9 = v1->f7;
t_7 = (t_8 == t_9);
}
return t_7;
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
static inline uint8_t f_are_pictures(S_volume_pictures_Owner * v0, S_volume_pictures_Frame * v1) {
int32_t t_1 = v1->f8;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int32_t t_3 = v1->f9;
t_2 = (t_3 == 0);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v1->f8;
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16642998386, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
t_4 = (((int64_t)t_5) == t_8);
}
uint8_t t_9 = t_4;
if (!t_9) {
int32_t t_10 = v1->f8;
int32_t t_11 = v1->f9;
t_9 = (t_10 == t_11);
}
if (t_9) {
return 0;
}
S_gpu_Gpu * t_12 = v0->f0;
int32_t t_13 = v1->f8;
uint8_t t_14 = f__is_picture_volume_pictures(t_12, v1, t_13, 12);
uint8_t t_15 = t_14;
if (t_15) {
S_gpu_Gpu * t_16 = v0->f0;
int32_t t_17 = v1->f9;
uint8_t t_18 = f__is_picture_volume_pictures(t_16, v1, t_17, 2);
t_15 = t_18;
}
return t_15;
}
static void f__retire_target(S_volume_pictures_Owner * v0) {
tn_arr * v1;
int32_t v2;
tn_arr * t_1 = v0->f1;
v1 = t_1;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16642998394, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
if ((t_3 != INT64_C(0))) {
S_gpu_Gpu * t_4 = v0->f0;
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16642998394, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16642998394, t_6, 4);
f_destroy_texture(t_4, ((int32_t)t_6));
}
int64_t t_7 = (int64_t)8;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16642998395, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
if ((t_8 != INT64_C(0))) {
S_volume_pictures_Account * t_9 = v0->f2;
void * t_10 = t_9->f2;
int64_t t_11 = (int64_t)8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16642998396, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
int64_t t_13 = (int64_t)7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16642998396, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
((void (*)(void *, int64_t, int64_t))*(void **)t_10)(t_10, t_12, t_14);
S_volume_pictures_Account * t_15 = v0->f2;
void * t_16 = t_15->f3;
S_gpu_Gpu * t_17 = v0->f0;
int64_t t_18 = f_done_fence(t_17);
((void (*)(void *, int64_t))*(void **)t_16)(t_16, t_18);
}
tn_arr * t_19 = tn_del_arr_new(0, 5, 4, 5163, 16642998399);
((int32_t *)t_19->p)[0] = 4;
((int32_t *)t_19->p)[1] = 8;
((int32_t *)t_19->p)[2] = 7;
((int32_t *)t_19->p)[3] = 5;
((int32_t *)t_19->p)[4] = 6;
tn_arr * t_20 = t_19;
int32_t t_21 = t_20->len;
int64_t l_22 = v1->len; void *d_22 = (void *)v1->p;
for (int64_t it_20 = 0; it_20 < t_21; it_20++) {
v2 = ((int32_t *)t_20->p)[it_20];
int64_t t_23 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_22, 0)) tn_panic(1, 16642998399, t_23, l_22);
((int64_t *)d_22)[t_23] = INT64_C(0);
}


}
static inline uint8_t f__make_target(S_volume_pictures_Owner * v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * v5;
int64_t v6;
int32_t v7;
tn_arr * t_1 = v0->f1;
v5 = t_1;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v5->len, 0)) tn_panic(1, 16642998404, t_2, v5->len);
int64_t t_3 = ((int64_t *)v5->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
int64_t t_5 = (int64_t)5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v5->len, 0)) tn_panic(1, 16642998404, t_5, v5->len);
int64_t t_6 = ((int64_t *)v5->p)[t_5];
t_4 = (t_6 == ((int64_t)v1));
}
uint8_t t_7 = t_4;
if (t_7) {
int64_t t_8 = (int64_t)6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v5->len, 0)) tn_panic(1, 16642998404, t_8, v5->len);
int64_t t_9 = ((int64_t *)v5->p)[t_8];
t_7 = (t_9 == ((int64_t)v2));
}
if (t_7) {
return 1;
}
S_volume_pictures_Account * t_10 = v0->f2;
void * t_11 = t_10->f3;
S_gpu_Gpu * t_12 = v0->f0;
int64_t t_13 = f_done_fence(t_12);
((void (*)(void *, int64_t))*(void **)t_11)(t_11, t_13);
v6 = ((((int64_t)((int64_t)v1)) * ((int64_t)v2)) * INT64_C(8));
S_volume_pictures_Account * t_14 = v0->f2;
void * t_15 = t_14->f1;
uint8_t t_16 = ((uint8_t (*)(void *, int64_t))*(void **)t_15)(t_15, v6);
if ((!t_16)) {
return 0;
}
S_gpu_Gpu * t_17 = v0->f0;
S_gpu_draw_TextureDesc * t_18 = f_texture_desc(v1, v2, 12, v3, v4);
tn_arr * t_19 = tn_del_arr_new(0, 0, 1, 5158, 16642998408);
int32_t t_20 = f_create_texture(t_17, t_18, t_19);
v7 = t_20;
if ((v7 == 0)) {
S_volume_pictures_Account * t_21 = v0->f2;
void * t_22 = t_21->f2;
((void (*)(void *, int64_t, int64_t))*(void **)t_22)(t_22, v6, INT64_C(0));
return 0;
}
f__retire_target(v0);
int64_t t_23 = (int64_t)4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v5->len, 0)) tn_panic(1, 16642998414, t_23, v5->len);
((int64_t *)v5->p)[t_23] = ((int64_t)v7);
int64_t t_24 = (int64_t)8;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v5->len, 0)) tn_panic(1, 16642998415, t_24, v5->len);
((int64_t *)v5->p)[t_24] = v6;
int64_t t_25 = (int64_t)5;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v5->len, 0)) tn_panic(1, 16642998416, t_25, v5->len);
((int64_t *)v5->p)[t_25] = ((int64_t)v1);
int64_t t_26 = (int64_t)6;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 16642998417, t_26, v5->len);
((int64_t *)v5->p)[t_26] = ((int64_t)v2);
return 1;
}
static inline int64_t f__part_bytes(int32_t v0) {
int64_t t_1;
uint8_t t_2 = (v0 == 1);
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(1154);
break;
}
default: {
t_1 = INT64_C(588);
break;
}
}
return (((int64_t)t_1) * INT64_C(16));
}
static inline int64_t f__mask_bytes(int32_t v0) {
int64_t t_1;
uint8_t t_2 = (v0 == 1);
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(64);
break;
}
default: {
t_1 = INT64_C(16);
break;
}
}
return (((int64_t)t_1) * INT64_C(48));
}
static inline int32_t f__slot_volume_pictures(int32_t v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v0, 3, &t_1), 0)) tn_panic(217, 16642998425, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v1, &t_2), 0)) tn_panic(217, 16642998425, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_2, 3, &t_3), 0)) tn_panic(217, 16642998425, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(14, t_3, &t_4), 0)) tn_panic(217, 16642998425, 0, 0);
return t_4;
}
static S_volume_pictures_Slot * f__take_slot(S_volume_pictures_Owner * v0, int32_t v1) {
tn_arr * v2;
int64_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_arr * t_1 = v0->f1;
v2 = t_1;
S_gpu_Gpu * t_2 = v0->f0;
int64_t t_3 = f_done_fence(t_2);
v3 = t_3;
S_volume_pictures_Account * t_4 = v0->f2;
void * t_5 = t_4->f3;
((void (*)(void *, int64_t))*(void **)t_5)(t_5, v3);
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < 3; v4++) { tn_release(m_7); tn_del_round(dr_8);
int32_t t_9 = f__slot_volume_pictures(v1, v4);
v5 = t_9;
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 16642998436, t_10, l_6);
int64_t t_11 = ((int64_t *)d_6)[t_10];
uint8_t t_12 = (t_11 != INT64_C(0));
if (t_12) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_13), 0)) tn_panic(217, 16642998436, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_6, 0)) tn_panic(1, 16642998436, t_14, l_6);
int64_t t_15 = ((int64_t *)d_6)[t_14];
t_12 = (t_15 <= v3);
}
if (t_12) {
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
S_volume_pictures_Slot * t_17 = tn_alloc(sizeof(S_volume_pictures_Slot));
t_17->f0 = v5;
t_17->f1 = ((tn_str *)&s_16);
S_volume_pictures_Slot * t_18 = t_17;
tn_del_out(dr_8);
return t_18;
}
}
tn_release(m_7); tn_del_round(dr_8);
}
 tn_del_out(dr_8);
{
for (v6 = 0; v6 < 3; v6++) {
int32_t t_19 = f__slot_volume_pictures(v1, v6);
v7 = t_19;
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16642998440, t_20, v2->len);
int64_t t_21 = ((int64_t *)v2->p)[t_20];
if ((t_21 == INT64_C(0))) {
S_volume_pictures_Slot * t_22 = f__make_slot(v0, v1, v7, v3);
return t_22;
}
}

}

int64_t t_23 = (int64_t)11;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16642998442, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
((int64_t *)v2->p)[t_23] = (t_24 + INT64_C(1));
static const struct { int32_t len; char d[29]; } s_25 = { 28, { 70,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,115,108,111,116,115,32,98,117,115,121,0 } };
S_volume_pictures_Slot * t_26 = tn_alloc(sizeof(S_volume_pictures_Slot));
t_26->f0 = 0;
t_26->f1 = ((tn_str *)&s_25);
return t_26;
}
static S_volume_pictures_Slot * f__make_slot(S_volume_pictures_Owner * v0, int32_t v1, int32_t v2, int64_t v3) {
int64_t v4;
int32_t v5;
int32_t v6;
int64_t t_1 = f__part_bytes(v1);
int64_t t_2 = f__mask_bytes(v1);
v4 = (t_1 + t_2);
S_volume_pictures_Account * t_3 = v0->f2;
void * t_4 = t_3->f1;
uint8_t t_5 = ((uint8_t (*)(void *, int64_t))*(void **)t_4)(t_4, v4);
if ((!t_5)) {
static const struct { int32_t len; char d[40]; } s_6 = { 39, { 70,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,115,108,111,116,32,98,117,100,103,101,116,32,101,120,104,97,117,115,116,101,100,0 } };
S_volume_pictures_Slot * t_7 = tn_alloc(sizeof(S_volume_pictures_Slot));
t_7->f0 = 0;
t_7->f1 = ((tn_str *)&s_6);
return t_7;
}
S_gpu_Gpu * t_8 = v0->f0;
int64_t t_9 = f__part_bytes(v1);
static const struct { int32_t len; char d[38]; } s_10 = { 37, { 83,112,101,99,116,114,97,70,88,32,102,117,110,99,116,105,111,110,97,108,32,112,97,114,116,115,32,112,101,114,115,105,115,116,101,110,116,0 } };
int32_t t_11 = f_create_buffer(t_8, 2, t_9, 0, ((tn_str *)&s_10));
v5 = t_11;
S_gpu_Gpu * t_12 = v0->f0;
int64_t t_13 = f__mask_bytes(v1);
static const struct { int32_t len; char d[38]; } s_14 = { 37, { 83,112,101,99,116,114,97,70,88,32,102,117,110,99,116,105,111,110,97,108,32,109,97,115,107,115,32,112,101,114,115,105,115,116,101,110,116,0 } };
int32_t t_15 = f_create_buffer(t_12, 2, t_13, 0, ((tn_str *)&s_14));
v6 = t_15;
uint8_t t_16 = (v5 == 0);
if (!t_16) {
t_16 = (v6 == 0);
}
if (t_16) {
if ((v5 != 0)) {
S_gpu_Gpu * t_17 = v0->f0;
f_destroy_buffer(t_17, v5);
}
if ((v6 != 0)) {
S_gpu_Gpu * t_18 = v0->f0;
f_destroy_buffer(t_18, v6);
}
S_volume_pictures_Account * t_19 = v0->f2;
void * t_20 = t_19->f2;
S_gpu_Gpu * t_21 = v0->f0;
int64_t t_22 = f_fence_gpu(t_21);
((void (*)(void *, int64_t, int64_t))*(void **)t_20)(t_20, v4, t_22);
S_volume_pictures_Account * t_23 = v0->f2;
void * t_24 = t_23->f3;
((void (*)(void *, int64_t))*(void **)t_24)(t_24, v3);
static const struct { int32_t len; char d[41]; } s_25 = { 40, { 70,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,115,108,111,116,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
S_volume_pictures_Slot * t_26 = tn_alloc(sizeof(S_volume_pictures_Slot));
t_26->f0 = 0;
t_26->f1 = ((tn_str *)&s_25);
return t_26;
}
tn_arr * t_27 = v0->f1;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16642998458, t_28, t_27->len);
((int64_t *)t_27->p)[t_28] = ((int64_t)v5);
tn_arr * t_29 = v0->f1;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_30), 0)) tn_panic(217, 16642998459, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16642998459, t_31, t_29->len);
((int64_t *)t_29->p)[t_31] = ((int64_t)v6);
tn_arr * t_32 = v0->f1;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_33), 0)) tn_panic(217, 16642998460, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16642998460, t_34, t_32->len);
((int64_t *)t_32->p)[t_34] = INT64_C(0);
tn_arr * t_35 = v0->f1;
int64_t t_36 = (int64_t)9;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16642998461, t_36, t_35->len);
int64_t t_37 = ((int64_t *)t_35->p)[t_36];
((int64_t *)t_35->p)[t_36] = (t_37 + v4);
static const struct { int32_t len; char d[1]; } s_38 = { 0, { 0 } };
S_volume_pictures_Slot * t_39 = tn_alloc(sizeof(S_volume_pictures_Slot));
t_39->f0 = v2;
t_39->f1 = ((tn_str *)&s_38);
return t_39;
}
static void f__retire_slots(S_volume_pictures_Owner * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
{
for (v1 = 0; v1 < 2; v1++) {
{
for (v2 = 0; v2 < 3; v2++) {
int32_t t_1 = f__slot_volume_pictures(v1, v2);
v3 = t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16642998469, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
if ((t_4 == INT64_C(0))) {
continue;
}
S_gpu_Gpu * t_5 = v0->f0;
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16642998470, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 16642998470, t_8, 4);
f_destroy_buffer(t_5, ((int32_t)t_8));
S_gpu_Gpu * t_9 = v0->f0;
tn_arr * t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 16642998471, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16642998471, t_12, t_10->len);
int64_t t_13 = ((int64_t *)t_10->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16642998471, t_13, 4);
f_destroy_buffer(t_9, ((int32_t)t_13));
S_volume_pictures_Account * t_14 = v0->f2;
void * t_15 = t_14->f2;
int64_t t_16 = f__part_bytes(v1);
int64_t t_17 = f__mask_bytes(v1);
tn_arr * t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_19), 0)) tn_panic(217, 16642998472, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16642998472, t_20, t_18->len);
int64_t t_21 = ((int64_t *)t_18->p)[t_20];
((void (*)(void *, int64_t, int64_t))*(void **)t_15)(t_15, (t_16 + t_17), t_21);
int64_t t_22 = v3;
int64_t t_23 = INT64_C(0) + t_22;
tn_arr *r_24 = v0->f1; int64_t l_24 = r_24 ? r_24->len : 0; void *d_24 = r_24 ? r_24->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_23, 0, 3) && tn_fits(t_23, 0, 3, l_24), 1), 1, 1.0)) {
for (v4 = 0; v4 < 3; v4++) {
int64_t t_25 = ((int64_t)v3 + (int64_t)v4);
((int64_t *)d_24)[t_25] = INT64_C(0);
}
} else {
for (v4 = 0; v4 < 3; v4++) {
tn_arr * t_26 = v0->f1;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_27), 0)) tn_panic(217, 16642998473, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16642998473, t_28, t_26->len);
((int64_t *)t_26->p)[t_28] = INT64_C(0);
}

}

}

}

}

}

S_volume_pictures_Account * t_29 = v0->f2;
void * t_30 = t_29->f0;
uint8_t t_31 = ((uint8_t (*)(void *))*(void **)t_30)(t_30);
if (t_31) {
S_volume_pictures_Account * t_32 = v0->f2;
void * t_33 = t_32->f3;
S_gpu_Gpu * t_34 = v0->f0;
int64_t t_35 = f_done_fence(t_34);
((void (*)(void *, int64_t))*(void **)t_33)(t_33, t_35);
}
tn_arr * t_36 = v0->f1;
int64_t t_37 = (int64_t)9;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16642998477, t_37, t_36->len);
((int64_t *)t_36->p)[t_37] = INT64_C(0);
}
static void f_drop_picture(S_volume_pictures_Owner * v0) {
f__retire_target(v0);
}
static void f_shut_down(S_volume_pictures_Owner * v0) {
int32_t v1;
int32_t v2;
S_volume_times_Views * t_1 = v0->f4;
S_volume_times_Clock * t_2 = v0->f3;
f_reset_volume_times(t_1, t_2);
f__retire_target(v0);
f__retire_slots(v0);
int64_t t_3 = 0;
int64_t t_4 = INT64_C(0) + t_3;
{
for (v1 = 0; v1 < 4; v1++) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = ((int64_t)0 + (int64_t)v1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16642998486, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
if ((t_7 != INT64_C(0))) {
S_gpu_Gpu * t_8 = v0->f0;
tn_arr * t_9 = v0->f1;
int64_t t_10 = ((int64_t)0 + (int64_t)v1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16642998486, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 16642998486, t_11, 4);
f_destroy_compute(t_8, ((int32_t)t_11));
}
}

}

tn_arr *r_12 = v0->f1; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 32, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < 32; v2++) {
int64_t t_13 = (int64_t)v2;
((int64_t *)d_12)[t_13] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 32; v2++) {
tn_arr * t_14 = v0->f1;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16642998487, t_15, t_14->len);
((int64_t *)t_14->p)[t_15] = INT64_C(0);
}

}

}
static inline tn_arr * f__names_volume_pictures(int32_t v0) {
tn_arr * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(0):
{
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 103,97,115,0 } };
static const struct { int32_t len; char d[27]; } s_4 = { 26, { 83,112,101,99,116,114,97,70,88,32,119,111,114,108,100,32,118,111,108,117,109,101,32,72,68,82,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(2, 8, 16642998503);
#else
tn_arr * t_5 = tn_arr_new(2, 4, 16642998503);
#endif
((tn_str * *)t_5->p)[0] = ((tn_str *)&s_3);
((tn_str * *)t_5->p)[1] = ((tn_str *)&s_4);
t_1 = t_5;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s_6 = { 10, { 102,117,110,99,116,105,111,110,97,108,0 } };
static const struct { int32_t len; char d[32]; } s_7 = { 31, { 83,112,101,99,116,114,97,70,88,32,102,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,72,68,82,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(2, 8, 16642998503);
#else
tn_arr * t_8 = tn_arr_new(2, 4, 16642998503);
#endif
((tn_str * *)t_8->p)[0] = ((tn_str *)&s_6);
((tn_str * *)t_8->p)[1] = ((tn_str *)&s_7);
t_1 = t_8;
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 104,121,98,114,105,100,0 } };
static const struct { int32_t len; char d[28]; } s_10 = { 27, { 83,112,101,99,116,114,97,70,88,32,104,121,98,114,105,100,32,118,111,108,117,109,101,32,72,68,82,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(2, 8, 16642998503);
#else
tn_arr * t_11 = tn_arr_new(2, 4, 16642998503);
#endif
((tn_str * *)t_11->p)[0] = ((tn_str *)&s_9);
((tn_str * *)t_11->p)[1] = ((tn_str *)&s_10);
t_1 = t_11;
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 98,97,116,99,104,0 } };
static const struct { int32_t len; char d[27]; } s_13 = { 26, { 83,112,101,99,116,114,97,70,88,32,98,97,116,99,104,32,118,111,108,117,109,101,32,72,68,82,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_14 = tn_arr_new(2, 8, 16642998504);
#else
tn_arr * t_14 = tn_arr_new(2, 4, 16642998504);
#endif
((tn_str * *)t_14->p)[0] = ((tn_str *)&s_12);
((tn_str * *)t_14->p)[1] = ((tn_str *)&s_13);
t_1 = t_14;
break;
}
}
return t_1;
}
static inline uint8_t f__in_volume_pictures(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f__is_bounded(tn_arr * v0, int32_t v1, float v2) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998509, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
uint8_t t_3 = f__in_volume_pictures(t_2, (- v2), v2);
uint8_t t_4 = t_3;
if (t_4) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 16642998509, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998509, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
uint8_t t_8 = f__in_volume_pictures(t_7, (- v2), v2);
t_4 = t_8;
}
uint8_t t_9 = t_4;
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_10), 0)) tn_panic(217, 16642998509, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998509, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
uint8_t t_13 = f__in_volume_pictures(t_12, (- v2), v2);
t_9 = t_13;
}
return t_9;
}
static tn_str * f__kernel_volume_pictures(S_volume_pictures_Owner * v0, int32_t v1) {
tn_arr * v2;
tn_str * v3;
tn_str * v4;
tn_arr * t_1 = v0->f1;
int64_t t_2 = ((int64_t)0 + (int64_t)v1);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16642998514, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 != INT64_C(0))) {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
return ((tn_str *)&s_4);
}
tn_arr * t_5 = f__names_volume_pictures(v1);
v2 = t_5;
tn_arr * t_6 = v0->f1;
int64_t t_7 = ((int64_t)0 + (int64_t)v1);
S_gpu_Gpu * t_8 = v0->f0;
void * t_9 = v0->f5;
void * t_10 = ((void * (*)(void *, int32_t))*(void **)t_9)(t_9, v1);
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16642998516, t_11, v2->len);
tn_str * t_12 = ((tn_str * *)v2->p)[t_11];
int32_t t_13 = f_create_kernel(t_8, t_10, 0, t_12);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16642998516, t_7, t_6->len);
((int64_t *)t_6->p)[t_7] = ((int64_t)t_13);
tn_arr * t_14 = v0->f1;
int64_t t_15 = ((int64_t)0 + (int64_t)v1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16642998517, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
if ((t_16 != INT64_C(0))) {
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
return ((tn_str *)&s_17);
}
S_gpu_Gpu * t_18 = v0->f0;
tn_str * t_19 = f_last_error(t_18);
v3 = t_19;
tn_str * t_20;
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
uint8_t t_22 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_21)));
switch (t_22) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
t_20 = ((tn_str *)&s_23);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s_24 = { 2, { 58,32,0 } };
tn_str * t_25;
int32_t t_26 = v3->len;
uint8_t t_27 = (t_26 > 800);
switch (t_27) {
case INT64_C(1):
{
tn_str * t_28 = tn_slice(v3, 0, (int64_t)800, 16642998519);
t_25 = t_28;
break;
}
default: {
t_25 = v3;
break;
}
}
tn_str * t_29 = tn_concat(((tn_str *)&s_24), t_25);
t_20 = t_29;
break;
}
}
v4 = t_20;
static const struct { int32_t len; char d[37]; } s_30 = { 36, { 86,111,108,117,109,101,32,114,101,110,100,101,114,32,112,105,112,101,108,105,110,101,32,117,110,97,118,97,105,108,97,98,108,101,32,40,0 } };
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 16642998520, t_31, v2->len);
tn_str * t_32 = ((tn_str * *)v2->p)[t_31];
static const struct { int32_t len; char d[10]; } s_33 = { 9, { 32,118,97,114,105,97,110,116,41,0 } };
tn_str * t_34 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_30), t_32, ((tn_str *)&s_33), v4 }, 4);
return t_34;
}
static tn_arr * f__view_row(S_volume_pictures_Box * v0, S_volume_pictures_Frame * v1, S_volume_pictures_Wish * v2, tn_arr * v3) {
float v4;
float t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 == 0);
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = (int64_t)8;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 16642998524, t_4, v3->len);
float t_5 = ((float *)v3->p)[t_4];
t_1 = t_5;
break;
}
default: {
int32_t t_6 = v2->f7;
t_1 = ((float)t_6);
break;
}
}
v4 = t_1;
float t_7 = v0->f1.f0;
float t_8 = v0->f1.f1;
float t_9 = v0->f1.f2;
float t_10 = v0->f2;
float t_11 = v2->f0;
float t_12 = v2->f4;
float t_13 = v2->f1;
float t_14 = v2->f2;
float t_15 = v2->f3;
int32_t t_16 = v2->f6;
float t_17 = v0->f5;
float t_18 = v0->f6;
tn_arr * t_19 = v1->f4;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16642998526, t_20, t_19->len);
float t_21 = ((float *)t_19->p)[t_20];
tn_arr * t_22 = v1->f4;
int64_t t_23 = (int64_t)1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16642998526, t_23, t_22->len);
float t_24 = ((float *)t_22->p)[t_23];
tn_arr * t_25 = v1->f4;
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16642998526, t_26, t_25->len);
float t_27 = ((float *)t_25->p)[t_26];
tn_arr * t_28 = v1->f4;
int64_t t_29 = (int64_t)3;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16642998527, t_29, t_28->len);
float t_30 = ((float *)t_28->p)[t_29];
tn_arr * t_31 = v1->f4;
int64_t t_32 = (int64_t)4;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16642998527, t_32, t_31->len);
float t_33 = ((float *)t_31->p)[t_32];
tn_arr * t_34 = v1->f4;
int64_t t_35 = (int64_t)5;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16642998527, t_35, t_34->len);
float t_36 = ((float *)t_34->p)[t_35];
tn_arr * t_37 = v1->f4;
int64_t t_38 = (int64_t)6;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16642998527, t_38, t_37->len);
float t_39 = ((float *)t_37->p)[t_38];
tn_arr * t_40 = v1->f5;
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16642998527, t_41, t_40->len);
float t_42 = ((float *)t_40->p)[t_41];
tn_arr * t_43 = v1->f5;
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16642998527, t_44, t_43->len);
float t_45 = ((float *)t_43->p)[t_44];
tn_arr * t_46 = v1->f5;
int64_t t_47 = (int64_t)2;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 16642998527, t_47, t_46->len);
float t_48 = ((float *)t_46->p)[t_47];
tn_arr * t_49 = tn_del_arr_new(0, 23, 4, 5166, 16642998525);
((float *)t_49->p)[0] = t_7;
((float *)t_49->p)[1] = t_8;
((float *)t_49->p)[2] = t_9;
((float *)t_49->p)[3] = t_10;
((float *)t_49->p)[4] = t_11;
((float *)t_49->p)[5] = t_12;
((float *)t_49->p)[6] = v4;
((float *)t_49->p)[7] = t_13;
((float *)t_49->p)[8] = t_14;
((float *)t_49->p)[9] = t_15;
((float *)t_49->p)[10] = ((float)t_16);
((float *)t_49->p)[11] = t_17;
((float *)t_49->p)[12] = t_18;
((float *)t_49->p)[13] = t_21;
((float *)t_49->p)[14] = t_24;
((float *)t_49->p)[15] = t_27;
((float *)t_49->p)[16] = t_30;
((float *)t_49->p)[17] = t_33;
((float *)t_49->p)[18] = t_36;
((float *)t_49->p)[19] = t_39;
((float *)t_49->p)[20] = t_42;
((float *)t_49->p)[21] = t_45;
((float *)t_49->p)[22] = t_48;
return t_49;
}
static S_volume_pictures_Drawing * f__draw_volume_pictures(S_volume_pictures_Owner * v0, S_volume_pictures_Box * v1, S_volume_pictures_Frame * v2, S_volume_pictures_Wish * v3, tn_arr * v4, tn_arr * v5, int32_t v6) {
S_gpu_Gpu * v7;
tn_arr * v8;
tn_str * v9;
uint8_t v10;
tn_arr * v11;
int32_t v12;
S_gpu_Gpu * t_1 = v0->f0;
v7 = t_1;
tn_arr * t_2 = v0->f1;
v8 = t_2;
tn_arr * t_3 = v2->f0;
tn_arr * t_4 = v2->f1;
uint8_t t_5 = f_undoes(t_3, t_4, (0.02f));
if ((!t_5)) {
static const struct { int32_t len; char d[31]; } s_6 = { 30, { 73,110,118,97,108,105,100,32,118,111,108,117,109,101,32,118,105,101,119,32,112,114,111,106,101,99,116,105,111,110,0 } };
S_volume_pictures_Drawing * t_7 = f__failed_volume_pictures(((tn_str *)&s_6));
return t_7;
}
tn_arr * t_8 = v2->f4;
uint8_t t_9 = f__is_bounded(t_8, 0, (1000000.0f));
uint8_t t_10 = (!t_9);
if (!t_10) {
tn_arr * t_11 = v2->f4;
uint8_t t_12 = f__is_bounded(t_11, 4, (64.0f));
t_10 = (!t_12);
}
uint8_t t_13 = t_10;
if (!t_13) {
tn_arr * t_14 = v2->f4;
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16642998535, t_15, t_14->len);
float t_16 = ((float *)t_14->p)[t_15];
uint8_t t_17 = f__in_volume_pictures(t_16, (0.0f), (100.0f));
t_13 = (!t_17);
}
if (t_13) {
static const struct { int32_t len; char d[18]; } s_18 = { 17, { 73,110,118,97,108,105,100,32,115,99,101,110,101,32,115,117,110,0 } };
S_volume_pictures_Drawing * t_19 = f__failed_volume_pictures(((tn_str *)&s_18));
return t_19;
}
int64_t t_20 = (int64_t)13;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v8->len, 0)) tn_panic(1, 16642998536, t_20, v8->len);
((int64_t *)v8->p)[t_20] = INT64_C(1);
S_volume_pictures_Account * t_21 = v0->f2;
void * t_22 = t_21->f0;
uint8_t t_23 = ((uint8_t (*)(void *))*(void **)t_22)(t_22);
if ((!t_23)) {
static const struct { int32_t len; char d[33]; } s_24 = { 32, { 86,111,108,117,109,101,32,114,101,110,100,101,114,32,108,101,100,103,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
S_volume_pictures_Drawing * t_25 = f__failed_volume_pictures(((tn_str *)&s_24));
return t_25;
}
int32_t t_26 = v1->f0;
tn_str * t_27 = f__kernel_volume_pictures(v0, t_26);
v9 = t_27;
static const struct { int32_t len; char d[1]; } s_28 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v9, ((tn_str *)&s_28)))) {
S_volume_pictures_Drawing * t_29 = f__failed_volume_pictures(v9);
return t_29;
}
int32_t t_30 = v2->f6;
int32_t t_31 = v2->f7;
static const struct { int32_t len; char d[34]; } s_32 = { 33, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,72,68,82,32,99,111,110,116,114,105,98,117,116,105,111,110,0 } };
uint8_t t_33 = f__make_target(v0, t_30, t_31, 32, ((tn_str *)&s_32));
if ((!t_33)) {
static const struct { int32_t len; char d[38]; } s_34 = { 37, { 86,111,108,117,109,101,32,114,101,110,100,101,114,32,116,97,114,103,101,116,32,97,100,109,105,115,115,105,111,110,32,102,97,105,108,101,100,0 } };
S_volume_pictures_Drawing * t_35 = f__failed_volume_pictures(((tn_str *)&s_34));
return t_35;
}
S_volume_times_Views * t_36 = v0->f4;
S_volume_times_Clock * t_37 = v0->f3;
int64_t t_38 = f_fence_gpu(v7);
uint8_t t_39 = f_start_volume_times(t_36, v6, t_37, t_38);
v10 = t_39;
tn_arr * t_40 = v2->f1;
int32_t t_41 = v2->f6;
int64_t t_42 = f_shader_cvt_u32_int(t_41);
if (__builtin_expect((uint32_t)t_42 != t_42, 0)) tn_panic(17, 16642998543, t_42, 5);
int32_t t_43 = v2->f7;
int64_t t_44 = f_shader_cvt_u32_int(t_43);
if (__builtin_expect((uint32_t)t_44 != t_44, 0)) tn_panic(17, 16642998543, t_44, 5);
int32_t t_45 = v1->f3;
int64_t t_46 = f_shader_cvt_u32_int(t_45);
if (__builtin_expect((uint32_t)t_46 != t_46, 0)) tn_panic(17, 16642998543, t_46, 5);
int32_t t_47 = v3->f5;
int64_t t_48 = f_shader_cvt_u32_int(t_47);
if (__builtin_expect((uint32_t)t_48 != t_48, 0)) tn_panic(17, 16642998543, t_48, 5);
tn_arr * t_49 = tn_arr_new(4, 4, 16642998543);
((uint32_t *)t_49->p)[0] = t_42;
((uint32_t *)t_49->p)[1] = t_44;
((uint32_t *)t_49->p)[2] = t_46;
((uint32_t *)t_49->p)[3] = t_48;
tn_arr * t_50 = f__view_row(v1, v2, v3, v4);
int64_t t_51 = f_fact_gpu(v7, 2);
int64_t t_52 = f_fact_gpu(v7, 1);
tn_arr * t_53 = f_numbers_volume_draw(t_40, t_49, t_50, v4, v5, (t_51 != INT64_C(0)), (t_52 != INT64_C(0)));
v11 = t_53;
int32_t t_54 = v1->f0;
int64_t t_55 = ((int64_t)0 + (int64_t)t_54);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v8->len, 0)) tn_panic(1, 16642998546, t_55, v8->len);
int64_t t_56 = ((int64_t *)v8->p)[t_55];
if (__builtin_expect((int32_t)t_56 != t_56, 0)) tn_panic(17, 16642998546, t_56, 4);
int32_t t_57 = v2->f8;
int32_t t_58 = v2->f9;
int64_t t_59 = (int64_t)4;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v8->len, 0)) tn_panic(1, 16642998546, t_59, v8->len);
int64_t t_60 = ((int64_t *)v8->p)[t_59];
if (__builtin_expect((int32_t)t_60 != t_60, 0)) tn_panic(17, 16642998546, t_60, 4);
tn_arr * t_61 = v1->f4;
int32_t t_62 = v2->f6;
int32_t t_63 = v2->f7;
int32_t t_64 = f_draw_volume_draw(v7, ((int32_t)t_56), t_57, t_58, ((int32_t)t_60), t_61, v11, t_62, t_63);
v12 = t_64;
if (v10) {
S_volume_times_Views * t_65 = v0->f4;
S_volume_times_Clock * t_66 = v0->f3;
f_stop_volume_times(t_65, v6, t_66, (v12 == 2));
}
if ((v12 == 0)) {
static const struct { int32_t len; char d[35]; } s_67 = { 34, { 86,111,108,117,109,101,32,114,101,110,100,101,114,32,99,111,109,112,117,116,101,32,98,101,103,105,110,32,102,97,105,108,101,100,0 } };
S_volume_pictures_Drawing * t_68 = f__failed_volume_pictures(((tn_str *)&s_67));
return t_68;
}
int64_t t_69 = (int64_t)7;
int64_t t_70 = (int64_t)7;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v8->len, 0)) tn_panic(1, 16642998549, t_70, v8->len);
int64_t t_71 = ((int64_t *)v8->p)[t_70];
int64_t t_72 = f_fence_gpu(v7);
int64_t t_73 = t_72 > t_71 ? t_72 : t_71;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v8->len, 0)) tn_panic(1, 16642998549, t_69, v8->len);
((int64_t *)v8->p)[t_69] = t_73;
if ((v12 != 2)) {
static const struct { int32_t len; char d[29]; } s_74 = { 28, { 86,111,108,117,109,101,32,72,68,82,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,0 } };
S_volume_pictures_Drawing * t_75 = f__failed_volume_pictures(((tn_str *)&s_74));
return t_75;
}
int64_t t_76 = (int64_t)12;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v8->len, 0)) tn_panic(1, 16642998551, t_76, v8->len);
int64_t t_77 = ((int64_t *)v8->p)[t_76];
((int64_t *)v8->p)[t_76] = (t_77 + INT64_C(1));
static const struct { int32_t len; char d[1]; } s_78 = { 0, { 0 } };
int64_t t_79 = (int64_t)4;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v8->len, 0)) tn_panic(1, 16642998552, t_79, v8->len);
int64_t t_80 = ((int64_t *)v8->p)[t_79];
if (__builtin_expect((int32_t)t_80 != t_80, 0)) tn_panic(17, 16642998552, t_80, 4);
S_volume_pictures_Drawing * t_81 = tn_alloc(sizeof(S_volume_pictures_Drawing));
t_81->f0 = ((tn_str *)&s_78);
t_81->f1 = ((int32_t)t_80);
t_81->f2 = (-1);
return t_81;
}
static S_volume_pictures_Drawing * f_draw_gas(S_volume_pictures_Owner * v0, S_volume_pictures_Gas * v1, S_volume_pictures_Frame * v2, S_volume_pictures_Wish * v3, tn_arr * v4, tn_arr * v5, uint8_t v6) {
S_gpu_Gpu * t_1 = v0->f0;
uint8_t t_2 = f_is_ready_volume_pictures(t_1);
uint8_t t_3 = (!t_2);
if (!t_3) {
t_3 = (!v6);
}
uint8_t t_4 = t_3;
if (!t_4) {
tn_arr * t_5 = v2->f5;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16642998566, t_6, t_5->len);
float t_7 = ((float *)t_5->p)[t_6];
uint8_t t_8 = f__in_volume_pictures(t_7, (0.0f), (1.0f));
t_4 = (!t_8);
}
uint8_t t_9 = t_4;
if (!t_9) {
tn_arr * t_10 = v2->f5;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16642998566, t_11, t_10->len);
float t_12 = ((float *)t_10->p)[t_11];
uint8_t t_13 = f__in_volume_pictures(t_12, (0.0f), (1.0f));
t_9 = (!t_13);
}
uint8_t t_14 = t_9;
if (!t_14) {
tn_arr * t_15 = v2->f5;
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16642998566, t_16, t_15->len);
float t_17 = ((float *)t_15->p)[t_16];
uint8_t t_18 = f__in_volume_pictures(t_17, (0.0f), (1.0f));
t_14 = (!t_18);
}
uint8_t t_19 = t_14;
if (!t_19) {
uint8_t t_20 = f__is_size(v2);
t_19 = (!t_20);
}
if (t_19) {
static const struct { int32_t len; char d[49]; } s_21 = { 48, { 85,110,115,117,112,112,111,114,116,101,100,32,111,114,32,105,110,118,97,108,105,100,32,72,68,82,32,118,111,108,117,109,101,32,114,101,110,100,101,114,32,114,101,113,117,101,115,116,0 } };
S_volume_pictures_Drawing * t_22 = f__failed_volume_pictures(((tn_str *)&s_21));
return t_22;
}
uint8_t t_23 = f_are_pictures(v0, v2);
if ((!t_23)) {
static const struct { int32_t len; char d[70]; } s_24 = { 69, { 86,111,108,117,109,101,32,114,101,110,100,101,114,32,114,101,113,117,105,114,101,115,32,109,97,116,99,104,105,110,103,32,115,101,112,97,114,97,116,101,32,72,68,82,32,115,99,101,110,101,32,97,110,100,32,100,101,112,116,104,32,116,101,120,116,117,114,101,115,0 } };
S_volume_pictures_Drawing * t_25 = f__failed_volume_pictures(((tn_str *)&s_24));
return t_25;
}
int32_t t_26 = v1->f2;
if ((t_26 == 0)) {
static const struct { int32_t len; char d[39]; } s_27 = { 38, { 78,111,32,112,117,98,108,105,115,104,101,100,32,71,80,85,32,118,111,108,117,109,101,32,111,110,32,116,104,105,115,32,68,101,118,105,99,101,0 } };
S_volume_pictures_Drawing * t_28 = f__failed_volume_pictures(((tn_str *)&s_27));
return t_28;
}
S_vec3 t_29 = v1->f0;
float t_30 = v1->f1;
int32_t t_31 = v1->f2;
int32_t t_32 = v1->f3;
tn_arr * t_33 = tn_del_arr_new(0, 1, 4, 5163, 16642998571);
((int32_t *)t_33->p)[0] = t_32;
float t_34 = v1->f5;
S_volume_pictures_Box * t_35 = tn_alloc(sizeof(S_volume_pictures_Box));
t_35->f0 = 0;
t_35->f1 = t_29;
t_35->f2 = t_30;
t_35->f3 = t_31;
t_35->f4 = t_33;
t_35->f5 = t_34;
t_35->f6 = (0.0f);
S_volume_pictures_Drawing * t_36 = f__draw_volume_pictures(v0, t_35, v2, v3, v4, v5, (-1));
return t_36;
}
static S_volume_pictures_Fineness * f__by_size(S_vec3 v0, S_vec3 v1, S_volume_pictures_Frame * v2, S_volume_pictures_Wish * v3, float v4) {
float v5;
S_flame_quality_Choice v6;
S_vec3 t_1 = v2->f3;
S_vec3 t_2 = f_shader_sub_vec3_vec3(v0, t_1);
S_vec3 t_3 = v2->f3;
S_vec3 t_4 = f_shader_sub_vec3_vec3(v1, t_3);
tn_arr * t_5 = v2->f2;
int32_t t_6 = v2->f6;
int32_t t_7 = v2->f7;
float t_8 = f_pixels_flame_quality(t_2, t_4, t_5, t_6, t_7);
v5 = t_8;
S_records_Row * t_9 = v3->f13;
tn_arr * t_10 = t_9->f0;
S_records_Row * t_11 = v3->f13;
tn_arr * t_12 = t_11->f1;
int32_t t_13 = tn_f2i32((f_ceilf(v4)));
int32_t t_14 = v3->f5;
int32_t t_15 = v3->f6;
int32_t t_16 = v3->f14;
S_flame_quality_Choice t_17 = f_choose_flame_quality(t_10, t_12, v5, t_13, t_14, t_15, t_16);
v6 = t_17;
int32_t t_18 = v6.f1;
int32_t t_19 = v6.f2;
float t_20 = v6.f3;
float t_21 = tn_min_f32(v4, t_20);
int32_t t_22 = v6.f0;
S_records_Row * t_23 = v3->f13;
tn_arr * t_24 = t_23->f0;
S_records_Row * t_25 = v3->f13;
tn_arr * t_26 = t_25->f1;
uint8_t t_27 = f_fits_flame_quality(t_24, t_26);
uint8_t t_28 = t_27;
if (t_28) {
t_28 = (v5 >= (0.0f));
}
uint8_t t_29 = t_28;
if (t_29) {
t_29 = ((v5 - v5) == (0.0f));
}
S_volume_pictures_Fineness * t_30 = tn_alloc(sizeof(S_volume_pictures_Fineness));
t_30->f0 = t_18;
t_30->f1 = t_19;
t_30->f2 = t_21;
t_30->f3 = t_22;
t_30->f4 = t_29;
return t_30;
}
static S_volume_pictures_Fineness * f__by_time(S_volume_pictures_Owner * v0, int32_t v1, S_volume_pictures_Fineness * v2, S_volume_pictures_Wish * v3, S_flame_rows_Packed v4, tn_arr * v5, uint8_t v6) {
S_flame_quality_Choice v7;
uint8_t v8;
float v9;
int32_t v10;
int32_t v11;
if ((v1 < 0)) {
return v2;
}
S_volume_times_Views * t_1 = v0->f4;
int32_t t_2 = v2->f0;
int32_t t_3 = v2->f1;
float t_4 = v2->f2;
S_flame_quality_Choice t_5 = f_within_volume_times(t_1, v1, t_2, t_3, t_4);
v7 = t_5;
S_records_Row * t_6 = v3->f13;
tn_arr * t_7 = t_6->f1;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16642998594, t_8, t_7->len);
int64_t t_9 = ((uint32_t *)t_7->p)[t_8];
v8 = (t_9 != INT64_C(0));
v9 = (0.0f);
uint8_t t_10 = v6;
if (t_10) {
int32_t t_11 = v4.f1;
t_10 = (t_11 > 0);
}
if (t_10) {
v10 = 3;
int32_t t_12 = v4.f1;
int32_t t_13 = t_12;
int64_t l_14 = v5->len; void *d_14 = (void *)v5->p;
int64_t t_15 = INT64_C(0) * 8;
int64_t t_16 = 5;
int64_t t_17 = t_15 + t_16;
int64_t t_18 = 7;
int64_t t_19 = t_17 + t_18;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_15, (int64_t)(0) * 8, ((int64_t)(t_13) - 1) * 8 + 1) && tn_fits_int(t_17, (int64_t)(0) * 8, ((int64_t)(t_13) - 1) * 8 + 1) && tn_fits_int(t_19, (int64_t)(0) * 8, ((int64_t)(t_13) - 1) * 8 + 1) && tn_fits(t_19, (int64_t)(0) * 8, ((int64_t)(t_13) - 1) * 8 + 1, l_14), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_13; v11++) {
int64_t t_20 = (((int64_t)5 + ((int64_t)v11 * (int64_t)8)) + (int64_t)7);
float t_21 = ((S_vec4 *)d_14)[t_20].f0;
int64_t t_22 = f_shader_cvt_u32_float(t_21);
int64_t t_23 = (t_22 >> (16 & 63));
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 16642998598, t_23, 4);
int32_t t_24 = ((int32_t)t_23);
int32_t t_25 = t_24 < v10 ? t_24 : v10;
v10 = t_25;
}
} else {
for (v11 = 0; v11 < t_13; v11++) {
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v11, 8, &t_26), 0)) tn_panic(217, 16642998598, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(5, t_26, &t_27), 0)) tn_panic(217, 16642998598, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, 7, &t_28), 0)) tn_panic(217, 16642998598, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_14, 0)) tn_panic(1, 16642998598, t_29, l_14);
float t_30 = ((S_vec4 *)d_14)[t_29].f0;
int64_t t_31 = f_shader_cvt_u32_float(t_30);
int64_t t_32 = (t_31 >> (16 & 63));
if (__builtin_expect((int32_t)t_32 != t_32, 0)) tn_panic(17, 16642998598, t_32, 4);
int32_t t_33 = ((int32_t)t_32);
int32_t t_34 = t_33 < v10 ? t_33 : v10;
v10 = t_34;
}

}

v9 = ((float)v10);
}
int32_t t_35;
uint8_t t_36 = v8;
switch (t_36) {
case INT64_C(1):
{
int32_t t_37 = v2->f0;
int32_t t_38 = v7.f1;
S_records_Row * t_39 = v3->f13;
tn_arr * t_40 = t_39->f1;
int64_t t_41 = (int64_t)7;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16642998602, t_41, t_40->len);
int64_t t_42 = ((uint32_t *)t_40->p)[t_41];
if (__builtin_expect((int32_t)t_42 != t_42, 0)) tn_panic(17, 16642998602, t_42, 4);
int32_t t_43 = ((int32_t)t_42);
int32_t t_44 = t_43 > t_38 ? t_43 : t_38;
int32_t t_45 = t_44 < t_37 ? t_44 : t_37;
t_35 = t_45;
break;
}
default: {
int32_t t_46 = v7.f1;
t_35 = t_46;
break;
}
}
int32_t t_47 = v7.f2;
float t_48 = v2->f2;
float t_49 = v7.f3;
float t_50 = tn_max_f32(t_49, v9);
float t_51 = tn_min_f32(t_48, t_50);
int32_t t_52 = v2->f3;
S_volume_pictures_Fineness * t_53 = tn_alloc(sizeof(S_volume_pictures_Fineness));
t_53->f0 = t_35;
t_53->f1 = t_47;
t_53->f2 = t_51;
t_53->f3 = t_52;
t_53->f4 = 1;
return t_53;
}
static inline S_vec3 f__wide_volume_pictures(float v0) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float(v0, v0, v0);
return t_1;
}
static inline S_volume_pictures_Wish * f__with_volume_pictures(S_volume_pictures_Wish * v0, S_volume_pictures_Fineness * v1) {
float t_1 = v0->f0;
float t_2 = v0->f1;
float t_3 = v0->f2;
float t_4 = v0->f3;
float t_5 = v0->f4;
int32_t t_6 = v1->f0;
int32_t t_7 = v1->f1;
int32_t t_8 = v0->f7;
int32_t t_9 = v0->f8;
uint8_t t_10 = v0->f9;
uint8_t t_11 = v0->f10;
uint8_t t_12 = v0->f11;
uint8_t t_13 = v0->f12;
S_records_Row * t_14 = v0->f13;
int32_t t_15 = v0->f14;
int64_t t_16 = v0->f15;
S_volume_times_Policy t_17 = v0->f16;
S_volume_pictures_Wish * t_18 = tn_alloc(sizeof(S_volume_pictures_Wish));
t_18->f0 = t_1;
t_18->f1 = t_2;
t_18->f2 = t_3;
t_18->f3 = t_4;
t_18->f4 = t_5;
t_18->f5 = t_6;
t_18->f6 = t_7;
t_18->f7 = t_8;
t_18->f8 = t_9;
t_18->f9 = t_10;
t_18->f10 = t_11;
t_18->f11 = t_12;
t_18->f12 = t_13;
t_18->f13 = t_14;
t_18->f14 = t_15;
t_18->f15 = t_16;
t_18->f16 = t_17;
return t_18;
}
static inline int32_t f__write_volume_pictures(tn_arr * v0, tn_arr * v1, S_flame_rows_Packed v2, tn_enum * v3, tn_arr * v4, S_volume_pictures_Wish * v5, float v6, S_vec3 v7, S_vec3 v8) {
tn_arr * v9;
int32_t v10;
uint8_t v11;
S_vec3 v12;
tn_arr * v13;
S_volume_pictures_Gas * v14;
tn_arr * v15;
tn_arr * v16;
int32_t v17;
int32_t v18;
tn_arr * v19;
int32_t v20;
int32_t v21;
int32_t v22;
S_vec4 v23;
int32_t v24;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_vec4 t_2 = f_shader_new_vec4_float((0.0f));
tn_arr * t_3 = f_shader_fill_vec4(66, t_2);
v9 = t_3;
int32_t t_4;
uint8_t t_5 = v5->f9;
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
int32_t t_7 = v2.f1;
int32_t t_8 = f_cells_flame_batch(v1, 5, t_7, v9, 0);
t_4 = t_8;
break;
}
default: {
t_4 = 0;
break;
}
}
v10 = t_4;
uint8_t t_9 = (v10 != 0);
if (t_9) {
uint8_t t_10 = v5->f10;
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v10 > 0);
}
t_9 = t_11;
}
v11 = t_9;
S_vec3 t_12 = f_shader_sub_vec3_vec3(v8, v7);
v12 = t_12;
tn_arr * t_13 = tn_del_arr_new(0, 0, 4, 5166, 16642998623);
v13 = t_13;
tn_enum * t_14 = v3;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_67d16f15 *)t_14)->f0;
#else
v14 = ((V_c7802dc6 *)t_14)->f0;
#endif
tn_arr * t_15 = v14->f4;
v15 = t_15;
float t_16 = v14->f0.f0;
float t_17 = v14->f0.f1;
float t_18 = v14->f0.f2;
float t_19 = v14->f1;
int32_t t_20 = v14->f2;
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_21, v15->len);
float t_22 = ((float *)v15->p)[t_21];
int64_t t_23 = (int64_t)1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_23, v15->len);
float t_24 = ((float *)v15->p)[t_23];
int64_t t_25 = (int64_t)2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_25, v15->len);
float t_26 = ((float *)v15->p)[t_25];
int64_t t_27 = (int64_t)3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_27, v15->len);
float t_28 = ((float *)v15->p)[t_27];
int64_t t_29 = (int64_t)4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_29, v15->len);
float t_30 = ((float *)v15->p)[t_29];
int64_t t_31 = (int64_t)5;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_31, v15->len);
float t_32 = ((float *)v15->p)[t_31];
int64_t t_33 = (int64_t)6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_33, v15->len);
float t_34 = ((float *)v15->p)[t_33];
int64_t t_35 = (int64_t)7;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v15->len, 0)) tn_panic(1, 16642998626, t_35, v15->len);
float t_36 = ((float *)v15->p)[t_35];
tn_arr * t_37 = tn_del_arr_new(0, 13, 4, 5166, 16642998626);
((float *)t_37->p)[0] = t_16;
((float *)t_37->p)[1] = t_17;
((float *)t_37->p)[2] = t_18;
((float *)t_37->p)[3] = t_19;
((float *)t_37->p)[4] = ((float)t_20);
((float *)t_37->p)[5] = t_22;
((float *)t_37->p)[6] = t_24;
((float *)t_37->p)[7] = t_26;
((float *)t_37->p)[8] = t_28;
((float *)t_37->p)[9] = t_30;
((float *)t_37->p)[10] = t_32;
((float *)t_37->p)[11] = t_34;
((float *)t_37->p)[12] = t_36;
v13 = t_37;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
tn_arr * t_38 = tn_del_arr_fill(12, &(float){ (0.0f) }, 4, 5166, 16642998628);
v16 = t_38;
int64_t l_39 = v16->len; void *d_39 = (void *)v16->p;
int64_t l_40 = v1->len; void *d_40 = (void *)v1->p;
{
for (v17 = 0; v17 < 3; v17++) {
int64_t t_41 = v17;
int64_t t_42 = 4;
int64_t t_43 = t_41 * t_42;
int64_t t_44 = INT64_C(0) + t_43;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_44, 0, 4, l_39), 1), 1, 1.0)) {
for (v18 = 0; v18 < 4; v18++) {
int64_t t_45 = (((int64_t)v17 * (int64_t)4) + (int64_t)v18);
int64_t t_46 = ((int64_t)2 + (int64_t)v17);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_40, 0)) tn_panic(1, 16642998629, t_46, l_40);
S_vec4 t_47 = ((S_vec4 *)d_40)[t_46];
static const struct { int32_t len; char d[5]; } s_48 = { 4, { 0,1,2,3,0 } };
int64_t t_49 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)((tn_str *)&s_48)->len, 0)) tn_panic(1, 16642998629, t_49, ((tn_str *)&s_48)->len);
int32_t t_50 = (uint8_t)((tn_str *)&s_48)->d[t_49];
float t_51 = f_shader_at_vec4(t_47, t_50);
((float *)d_39)[t_45] = t_51;
}
} else {
for (v18 = 0; v18 < 4; v18++) {
int64_t t_52 = (((int64_t)v17 * (int64_t)4) + (int64_t)v18);
int64_t t_53 = ((int64_t)2 + (int64_t)v17);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_40, 0)) tn_panic(1, 16642998629, t_53, l_40);
S_vec4 t_54 = ((S_vec4 *)d_40)[t_53];
static const struct { int32_t len; char d[5]; } s_55 = { 4, { 0,1,2,3,0 } };
int64_t t_56 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)((tn_str *)&s_55)->len, 0)) tn_panic(1, 16642998629, t_56, ((tn_str *)&s_55)->len);
int32_t t_57 = (uint8_t)((tn_str *)&s_55)->d[t_56];
float t_58 = f_shader_at_vec4(t_54, t_57);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_39, 0)) tn_panic(1, 16642998629, t_52, l_39);
((float *)d_39)[t_52] = t_58;
}

}

}

}

int32_t t_59 = v2.f1;
int32_t t_60 = v2.f2;
int64_t t_61 = v2.f3;
float t_62 = v2.f4;
float t_63 = v12.f0;
float t_64 = v12.f1;
float t_65 = v12.f2;
tn_arr * t_66 = tn_del_arr_new(0, 8, 4, 5166, 16642998630);
((float *)t_66->p)[0] = ((float)t_59);
((float *)t_66->p)[1] = ((float)t_60);
((float *)t_66->p)[2] = ((float)t_61);
((float *)t_66->p)[3] = t_62;
((float *)t_66->p)[4] = v6;
((float *)t_66->p)[5] = t_63;
((float *)t_66->p)[6] = t_64;
((float *)t_66->p)[7] = t_65;
v19 = t_66;
uint8_t t_67 = v5->f11;
uint8_t t_68 = t_67;
if (t_68) {
uint8_t t_69 = (v6 >= (1.0f));
if (!t_69) {
uint8_t t_70 = v5->f12;
t_69 = t_70;
}
t_68 = t_69;
}
int32_t t_71 = f_head_volume_draw(v0, v19, v16, v13, v4, v11, t_68);
v20 = t_71;
int32_t t_72 = v2.f1;
int32_t t_73; if (__builtin_expect(__builtin_mul_overflow(t_72, 8, &t_73), 0)) tn_panic(217, 16642998632, 0, 0);
int32_t t_74 = t_73;
int64_t l_75 = v0->len; void *d_75 = (void *)v0->p;
int64_t l_76 = v1->len; void *d_76 = (void *)v1->p;
{
for (v21 = 0; v21 < t_74; v21++) {
int64_t t_77 = v20;
int64_t t_78 = 4;
int64_t t_79 = t_77 * t_78;
int64_t t_80 = INT64_C(0) + t_79;
if (__builtin_expect_with_probability(__builtin_expect(t_79 == (int32_t)t_79 && tn_fits_int(t_80, 0, 4) && tn_fits(t_80, 0, 4, l_75), 1), 1, 1.0)) {
for (v22 = 0; v22 < 4; v22++) {
int64_t t_81 = (((int64_t)v20 * (int64_t)4) + (int64_t)v22);
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(5, v21, &t_82), 0)) tn_panic(217, 16642998633, 0, 0);
int64_t t_83 = (int64_t)t_82;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_76, 0)) tn_panic(1, 16642998633, t_83, l_76);
S_vec4 t_84 = ((S_vec4 *)d_76)[t_83];
static const struct { int32_t len; char d[5]; } s_85 = { 4, { 0,1,2,3,0 } };
int64_t t_86 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)((tn_str *)&s_85)->len, 0)) tn_panic(1, 16642998633, t_86, ((tn_str *)&s_85)->len);
int32_t t_87 = (uint8_t)((tn_str *)&s_85)->d[t_86];
float t_88 = f_shader_at_vec4(t_84, t_87);
((float *)d_75)[t_81] = t_88;
}
} else {
for (v22 = 0; v22 < 4; v22++) {
int32_t t_89; if (__builtin_expect(__builtin_mul_overflow(v20, 4, &t_89), 0)) tn_panic(217, 16642998633, 0, 0);
int32_t t_90; if (__builtin_expect(__builtin_add_overflow(t_89, v22, &t_90), 0)) tn_panic(217, 16642998633, 0, 0);
int64_t t_91 = (int64_t)t_90;
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(5, v21, &t_92), 0)) tn_panic(217, 16642998633, 0, 0);
int64_t t_93 = (int64_t)t_92;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_76, 0)) tn_panic(1, 16642998633, t_93, l_76);
S_vec4 t_94 = ((S_vec4 *)d_76)[t_93];
static const struct { int32_t len; char d[5]; } s_95 = { 4, { 0,1,2,3,0 } };
int64_t t_96 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)((tn_str *)&s_95)->len, 0)) tn_panic(1, 16642998633, t_96, ((tn_str *)&s_95)->len);
int32_t t_97 = (uint8_t)((tn_str *)&s_95)->d[t_96];
float t_98 = f_shader_at_vec4(t_94, t_97);
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_75, 0)) tn_panic(1, 16642998633, t_91, l_75);
((float *)d_75)[t_91] = t_98;
}

}

int32_t t_99; if (__builtin_expect(__builtin_add_overflow(v20, 1, &t_99), 0)) tn_panic(217, 16642998634, 0, 0);
v20 = t_99;
}

}

if ((!v11)) {
int32_t t_100 = v20;
tn_release(mark); tn_del_out(dr_1); return t_100;
}
tn_arr * t_101 = v9;
int32_t t_102 = t_101->len;
int64_t l_103 = v0->len; void *d_103 = (void *)v0->p;
for (int64_t it_101 = 0; it_101 < t_102; it_101++) {
v23 = ((S_vec4 *)t_101->p)[it_101];
int64_t t_104 = v20;
int64_t t_105 = 4;
int64_t t_106 = t_104 * t_105;
int64_t t_107 = INT64_C(0) + t_106;
if (__builtin_expect_with_probability(__builtin_expect(t_106 == (int32_t)t_106 && tn_fits_int(t_107, 0, 4) && tn_fits(t_107, 0, 4, l_103), 1), 1, 1.0)) {
for (v24 = 0; v24 < 4; v24++) {
int64_t t_108 = (((int64_t)v20 * (int64_t)4) + (int64_t)v24);
static const struct { int32_t len; char d[5]; } s_109 = { 4, { 0,1,2,3,0 } };
int64_t t_110 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)((tn_str *)&s_109)->len, 0)) tn_panic(1, 16642998638, t_110, ((tn_str *)&s_109)->len);
int32_t t_111 = (uint8_t)((tn_str *)&s_109)->d[t_110];
float t_112 = f_shader_at_vec4(v23, t_111);
((float *)d_103)[t_108] = t_112;
}
} else {
for (v24 = 0; v24 < 4; v24++) {
int32_t t_113; if (__builtin_expect(__builtin_mul_overflow(v20, 4, &t_113), 0)) tn_panic(217, 16642998638, 0, 0);
int32_t t_114; if (__builtin_expect(__builtin_add_overflow(t_113, v24, &t_114), 0)) tn_panic(217, 16642998638, 0, 0);
int64_t t_115 = (int64_t)t_114;
static const struct { int32_t len; char d[5]; } s_116 = { 4, { 0,1,2,3,0 } };
int64_t t_117 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)((tn_str *)&s_116)->len, 0)) tn_panic(1, 16642998638, t_117, ((tn_str *)&s_116)->len);
int32_t t_118 = (uint8_t)((tn_str *)&s_116)->d[t_117];
float t_119 = f_shader_at_vec4(v23, t_118);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)l_103, 0)) tn_panic(1, 16642998638, t_115, l_103);
((float *)d_103)[t_115] = t_119;
}

}

int32_t t_120; if (__builtin_expect(__builtin_add_overflow(v20, 1, &t_120), 0)) tn_panic(217, 16642998639, 0, 0);
v20 = t_120;
}


int32_t t_121 = v20;
tn_release(mark); tn_del_out(dr_1); return t_121;
}
static tn_arr * f__masks_volume_pictures(tn_arr * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t t_1 = v1 > 1 ? v1 : 1;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(t_1, 12, &t_2), 0)) tn_panic(217, 16642998645, 0, 0);
tn_arr * t_3 = tn_del_arr_fill(t_2, &(float){ (0.0f) }, 4, 5166, 16642998645);
v2 = t_3;
int32_t t_4 = v2->len;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_5; v3++) {
int64_t t_8 = (int64_t)v3;
int64_t t_9 = (int64_t)(v3 / 4);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_7, 0)) tn_panic(1, 16642998646, t_9, l_7);
S_vec4 t_10 = ((S_vec4 *)d_7)[t_9];
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 0,1,2,3,0 } };
int64_t t_12 = (int64_t)(v3 % 4);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)((tn_str *)&s_11)->len, 0)) tn_panic(1, 16642998646, t_12, ((tn_str *)&s_11)->len);
int32_t t_13 = (uint8_t)((tn_str *)&s_11)->d[t_12];
float t_14 = f_shader_at_vec4(t_10, t_13);
((float *)d_6)[t_8] = t_14;
}
} else {
for (v3 = 0; v3 < t_5; v3++) {
int64_t t_15 = (int64_t)v3;
int64_t t_16 = (int64_t)(v3 / 4);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_7, 0)) tn_panic(1, 16642998646, t_16, l_7);
S_vec4 t_17 = ((S_vec4 *)d_7)[t_16];
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 0,1,2,3,0 } };
int64_t t_19 = (int64_t)(v3 % 4);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)((tn_str *)&s_18)->len, 0)) tn_panic(1, 16642998646, t_19, ((tn_str *)&s_18)->len);
int32_t t_20 = (uint8_t)((tn_str *)&s_18)->d[t_19];
float t_21 = f_shader_at_vec4(t_17, t_20);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 16642998646, t_15, l_6);
((float *)d_6)[t_15] = t_21;
}

}

return v2;
}
static inline uint8_t f__is_box(S_vec3 v0, S_vec3 v1) {
S_vec3 v2;
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
v2 = t_1;
float t_2 = v2.f0;
float t_3 = v2.f1;
float t_4 = tn_max_f32(t_2, t_3);
float t_5 = v2.f2;
float t_6 = tn_max_f32(t_4, t_5);
uint8_t t_7 = f__in_volume_pictures(t_6, (1e-6f), (20000000.0f));
return t_7;
}
static inline float f__side_volume_pictures(S_vec3 v0, S_vec3 v1) {
S_vec3 v2;
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
v2 = t_1;
float t_2 = v2.f0;
float t_3 = v2.f1;
float t_4 = tn_max_f32(t_2, t_3);
float t_5 = v2.f2;
float t_6 = tn_max_f32(t_4, t_5);
return (t_6 / ((float)128));
}
static S_volume_pictures_Drawing * f_draw_shapes(S_volume_pictures_Owner * v0, S_records_Row * v1, float v2, float v3, tn_enum * v4, S_volume_pictures_Frame * v5, S_volume_pictures_Wish * v6, tn_arr * v7, tn_arr * v8, uint8_t v9) {
tn_arr * v10;
tn_arr * v11;
tn_arr * v12;
S_flame_rows_Packed v13;
uint8_t v14;
S_volume_pictures_Fineness * v15;
S_volume_pictures_Bounds v16;
int32_t v17;
S_volume_pictures_Bounds v18;
tn_arr * v19;
int32_t v20;
S_volume_pictures_Slot * v21;
tn_arr * v22;
S_volume_pictures_Box * v23;
S_volume_pictures_Gas * v24;
S_volume_pictures_Drawing * v25;
tn_arr * t_1 = tn_arr_new(0, 4, 16642998663);
v10 = t_1;
S_vec4 t_2 = f_shader_new_vec4_float((0.0f));
tn_arr * t_3 = f_shader_fill_vec4((5 + (64 * 8)), t_2);
v11 = t_3;
S_vec4 t_4 = f_shader_new_vec4_float((0.0f));
tn_arr * t_5 = f_shader_fill_vec4((16 * 3), t_4);
v12 = t_5;
uint8_t t_6 = (!v9);
if (!t_6) {
uint8_t t_7 = f__in_volume_pictures(v2, (0.0f), (86400.0f));
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__in_volume_pictures(v3, (0.0f), (3.0f));
t_8 = (!t_9);
}
if (t_8) {
static const struct { int32_t len; char d[41]; } s_10 = { 40, { 73,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,102,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,0 } };
S_volume_pictures_Drawing * t_11 = f__failed_volume_pictures(((tn_str *)&s_10));
return t_11;
}
S_flame_rows_Packed t_12 = f_pack_all(v1, v2, v3, 0, v11, v12, 0, 0, v10);
v13 = t_12;
uint8_t t_13 = v13.f0;
uint8_t t_14 = (!t_13);
if (!t_14) {
S_gpu_Gpu * t_15 = v0->f0;
uint8_t t_16 = f_is_ready_volume_pictures(t_15);
t_14 = (!t_16);
}
if (t_14) {
static const struct { int32_t len; char d[41]; } s_17 = { 40, { 73,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,102,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,0 } };
S_volume_pictures_Drawing * t_18 = f__failed_volume_pictures(((tn_str *)&s_17));
return t_18;
}
uint8_t t_19 = f__is_size(v5);
uint8_t t_20 = (!t_19);
if (!t_20) {
uint8_t t_21 = f_are_pictures(v0, v5);
t_20 = (!t_21);
}
if (t_20) {
static const struct { int32_t len; char d[74]; } s_22 = { 73, { 70,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,114,101,113,117,105,114,101,115,32,109,97,116,99,104,105,110,103,32,115,101,112,97,114,97,116,101,32,72,68,82,32,115,99,101,110,101,32,97,110,100,32,100,101,112,116,104,32,116,101,120,116,117,114,101,115,0 } };
S_volume_pictures_Drawing * t_23 = f__failed_volume_pictures(((tn_str *)&s_22));
return t_23;
}
S_records_Row * t_24 = v6->f13;
tn_arr * t_25 = t_24->f1;
int64_t t_26 = (int64_t)0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16642998670, t_26, t_25->len);
int64_t t_27 = ((uint32_t *)t_25->p)[t_26];
v14 = (t_27 != INT64_C(0));
int32_t t_28 = v6->f5;
int32_t t_29 = v6->f6;
S_volume_pictures_Fineness * t_30 = tn_alloc(sizeof(S_volume_pictures_Fineness));
t_30->f0 = t_28;
t_30->f1 = t_29;
t_30->f2 = v3;
t_30->f3 = (-1);
t_30->f4 = 1;
v15 = t_30;
uint8_t t_31 = v14;
if (t_31) {
int32_t t_32 = v13.f1;
uint8_t t_33 = (t_32 > 0);
if (!t_33) {
uint8_t t_34;
tn_enum * t_35 = v4;
switch (t_35->tag) {
case INT64_C(0):
{
t_34 = 1;
break;
}
case INT64_C(1):
{
t_34 = 0;
break;
}
default: __builtin_unreachable();
}
t_33 = t_34;
}
t_31 = t_33;
}
if (t_31) {
S_volume_pictures_Bounds t_36 = f__together_volume_pictures(v13, v4);
v16 = t_36;
S_vec3 t_37 = v16.f0;
S_vec3 t_38 = v16.f1;
S_volume_pictures_Fineness * t_39 = f__by_size(t_37, t_38, v5, v6, v3);
v15 = t_39;
uint8_t t_40 = v15->f4;
if ((!t_40)) {
static const struct { int32_t len; char d[36]; } s_41 = { 35, { 73,110,118,97,108,105,100,32,115,99,114,101,101,110,45,115,112,97,99,101,32,118,111,108,117,109,101,32,113,117,97,108,105,116,121,0 } };
S_volume_pictures_Drawing * t_42 = f__failed_volume_pictures(((tn_str *)&s_41));
return t_42;
}
}
tn_arr * t_43 = v0->f1;
int64_t t_44 = (int64_t)13;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16642998677, t_44, t_43->len);
((int64_t *)t_43->p)[t_44] = INT64_C(1);
S_volume_times_Views * t_45 = v0->f4;
S_volume_times_Clock * t_46 = v0->f3;
int64_t t_47 = v6->f15;
S_volume_times_Policy t_48 = v6->f16;
S_gpu_Gpu * t_49 = v0->f0;
int64_t t_50 = f_fence_gpu(t_49);
S_gpu_Gpu * t_51 = v0->f0;
int64_t t_52 = f_done_fence(t_51);
int32_t t_53 = v5->f6;
int32_t t_54 = v5->f7;
int32_t t_55 = f_prepare_volume_times(t_45, t_46, t_47, t_48, t_50, t_52, t_53, t_54);
v17 = t_55;
uint8_t t_56;
tn_enum * t_57 = v4;
switch (t_57->tag) {
case INT64_C(0):
{
t_56 = 0;
break;
}
case INT64_C(1):
{
t_56 = 1;
break;
}
default: __builtin_unreachable();
}
S_volume_pictures_Fineness * t_58 = f__by_time(v0, v17, v15, v6, v13, v11, t_56);
v15 = t_58;
float t_59 = v15->f2;
if ((t_59 != v3)) {
float t_60 = v15->f2;
S_flame_rows_Packed t_61 = f_pack_all(v1, v2, t_60, 0, v11, v12, 0, 0, v10);
v13 = t_61;
uint8_t t_62 = v13.f0;
if ((!t_62)) {
static const struct { int32_t len; char d[37]; } s_63 = { 36, { 65,100,97,112,116,105,118,101,32,102,117,110,99,116,105,111,110,97,108,32,112,114,111,103,114,97,109,32,114,101,106,101,99,116,101,100,0 } };
S_volume_pictures_Drawing * t_64 = f__failed_volume_pictures(((tn_str *)&s_63));
return t_64;
}
}
int32_t t_65 = v13.f1;
uint8_t t_66 = (t_65 == 0);
if (t_66) {
uint8_t t_67;
tn_enum * t_68 = v4;
switch (t_68->tag) {
case INT64_C(0):
{
t_67 = 0;
break;
}
case INT64_C(1):
{
t_67 = 1;
break;
}
default: __builtin_unreachable();
}
t_66 = t_67;
}
if (t_66) {
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
int32_t t_70 = v5->f8;
int32_t t_71 = v15->f3;
S_volume_pictures_Drawing * t_72 = tn_alloc(sizeof(S_volume_pictures_Drawing));
t_72->f0 = ((tn_str *)&s_69);
t_72->f1 = t_70;
t_72->f2 = t_71;
return t_72;
}
S_volume_pictures_Bounds t_73 = f__together_volume_pictures(v13, v4);
v18 = t_73;
S_vec3 t_74 = v18.f0;
S_vec3 t_75 = v18.f1;
uint8_t t_76 = f__is_box(t_74, t_75);
if ((!t_76)) {
static const struct { int32_t len; char d[33]; } s_77 = { 32, { 73,110,118,97,108,105,100,32,102,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,98,111,117,110,100,115,0 } };
S_volume_pictures_Drawing * t_78 = f__failed_volume_pictures(((tn_str *)&s_77));
return t_78;
}
S_volume_pictures_Account * t_79 = v0->f2;
void * t_80 = t_79->f0;
uint8_t t_81 = ((uint8_t (*)(void *))*(void **)t_80)(t_80);
if ((!t_81)) {
static const struct { int32_t len; char d[37]; } s_82 = { 36, { 70,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,108,101,100,103,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
S_volume_pictures_Drawing * t_83 = f__failed_volume_pictures(((tn_str *)&s_82));
return t_83;
}
tn_arr * t_84 = tn_del_arr_fill((588 * 4), &(float){ (0.0f) }, 4, 5166, 16642998688);
v19 = t_84;
float t_85 = v15->f2;
S_vec3 t_86 = v18.f0;
S_vec3 t_87 = v18.f1;
int32_t t_88 = f__write_volume_pictures(v19, v11, v13, v4, v7, v6, t_85, t_86, t_87);
v20 = t_88;
S_volume_pictures_Slot * t_89 = f__take_slot(v0, 0);
v21 = t_89;
int32_t t_90 = v21->f0;
if ((t_90 == 0)) {
tn_str * t_91 = v21->f1;
S_volume_pictures_Drawing * t_92 = f__failed_volume_pictures(t_91);
return t_92;
}
int32_t t_93 = v21->f0;
int32_t t_94 = v13.f2;
tn_arr * t_95 = f__masks_volume_pictures(v12, t_94);
uint8_t t_96 = f__upload_volume_pictures(v0, t_93, v19, v20, t_95);
if ((!t_96)) {
static const struct { int32_t len; char d[42]; } s_97 = { 41, { 70,117,110,99,116,105,111,110,97,108,32,118,111,108,117,109,101,32,115,116,111,114,97,103,101,32,117,112,108,111,97,100,32,114,101,106,101,99,116,101,100,0 } };
S_volume_pictures_Drawing * t_98 = f__failed_volume_pictures(((tn_str *)&s_97));
return t_98;
}
tn_arr * t_99 = v0->f1;
int32_t t_100 = v21->f0;
int64_t t_101 = (int64_t)t_100;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_99->len, 0)) tn_panic(1, 16642998693, t_101, t_99->len);
int64_t t_102 = ((int64_t *)t_99->p)[t_101];
if (__builtin_expect((int32_t)t_102 != t_102, 0)) tn_panic(17, 16642998693, t_102, 4);
tn_arr * t_103 = v0->f1;
int32_t t_104 = v21->f0;
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(t_104, 1, &t_105), 0)) tn_panic(217, 16642998693, 0, 0);
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16642998693, t_106, t_103->len);
int64_t t_107 = ((int64_t *)t_103->p)[t_106];
if (__builtin_expect((int32_t)t_107 != t_107, 0)) tn_panic(17, 16642998693, t_107, 4);
tn_arr * t_108 = tn_del_arr_new(0, 2, 4, 5163, 16642998693);
((int32_t *)t_108->p)[0] = ((int32_t)t_102);
((int32_t *)t_108->p)[1] = ((int32_t)t_107);
v22 = t_108;
int32_t t_109;
uint8_t t_110;
tn_enum * t_111 = v4;
switch (t_111->tag) {
case INT64_C(0):
{
t_110 = 0;
break;
}
case INT64_C(1):
{
t_110 = 1;
break;
}
default: __builtin_unreachable();
}
uint8_t t_112 = t_110;
switch (t_112) {
case INT64_C(1):
{
t_109 = 1;
break;
}
default: {
t_109 = 2;
break;
}
}
S_vec3 t_113 = v18.f0;
S_vec3 t_114 = v18.f0;
S_vec3 t_115 = v18.f1;
float t_116 = f__side_volume_pictures(t_114, t_115);
float t_117 = v18.f2;
S_volume_pictures_Box * t_118 = tn_alloc(sizeof(S_volume_pictures_Box));
t_118->f0 = t_109;
t_118->f1 = t_113;
t_118->f2 = t_116;
t_118->f3 = 128;
t_118->f4 = v22;
t_118->f5 = v2;
t_118->f6 = t_117;
v23 = t_118;
tn_enum * t_119 = v4;
switch (t_119->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v24 = ((V_67d16f15 *)t_119)->f0;
#else
v24 = ((V_c7802dc6 *)t_119)->f0;
#endif
int32_t t_120 = v24->f3;
int64_t t_121 = (int64_t)0;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v22->len, 0)) tn_panic(1, 16642998697, t_121, v22->len);
int32_t t_122 = ((int32_t *)v22->p)[t_121];
int64_t t_123 = (int64_t)1;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v22->len, 0)) tn_panic(1, 16642998697, t_123, v22->len);
int32_t t_124 = ((int32_t *)v22->p)[t_123];
tn_arr * t_125 = tn_del_arr_new(0, 3, 4, 5163, 16642998697);
((int32_t *)t_125->p)[0] = t_120;
((int32_t *)t_125->p)[1] = t_122;
((int32_t *)t_125->p)[2] = t_124;
v23->f4 = t_125;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_volume_pictures_Wish * t_126 = f__with_volume_pictures(v6, v15);
tn_arr * t_127 = f__without_grain(v7);
S_volume_pictures_Drawing * t_128 = f__draw_volume_pictures(v0, v23, v5, t_126, t_127, v8, v17);
v25 = t_128;
tn_str * t_129 = v25->f0;
static const struct { int32_t len; char d[1]; } s_130 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_129, ((tn_str *)&s_130)))) {
int32_t t_131 = v15->f3;
v25->f2 = t_131;
}
return v25;
}
static inline S_volume_pictures_Bounds f__together_volume_pictures(S_flame_rows_Packed v0, tn_enum * v1) {
S_volume_pictures_Bounds v2;
S_volume_pictures_Gas * v3;
S_vec3 t_1 = v0.f6;
S_vec3 t_2 = v0.f7;
float t_3 = v0.f8;
v2 = ((S_volume_pictures_Bounds){ .f0 = t_1, .f1 = t_2, .f2 = t_3 });
tn_enum * t_4 = v1;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_67d16f15 *)t_4)->f0;
#else
v3 = ((V_c7802dc6 *)t_4)->f0;
#endif
S_volume_pictures_Bounds t_5 = f__around_volume_pictures(v0, v3);
v2 = t_5;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return v2;
}
static inline S_volume_pictures_Bounds f__around_volume_pictures(S_flame_rows_Packed v0, S_volume_pictures_Gas * v1) {
S_vec3 v2;
S_vec3 v3;
S_vec3 t_1 = v1->f0;
float t_2 = v1->f1;
int32_t t_3 = v1->f2;
S_vec3 t_4 = f__wide_volume_pictures((t_2 * ((float)t_3)));
S_vec3 t_5 = f_shader_add_vec3_vec3(t_1, t_4);
v2 = t_5;
int32_t t_6 = v0.f1;
if ((t_6 == 0)) {
S_vec3 t_7 = v1->f0;
float t_8 = v1->f1;
return ((S_volume_pictures_Bounds){ .f0 = t_7, .f1 = v2, .f2 = t_8 });
}
float t_9;
tn_arr * t_10 = v1->f4;
int64_t t_11 = (int64_t)6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16642998718, t_11, t_10->len);
float t_12 = ((float *)t_10->p)[t_11];
uint8_t t_13 = ((uint8_t)tn_lt_f32((0.0f), t_12));
switch (t_13) {
case INT64_C(1):
{
tn_arr * t_14 = v1->f4;
int64_t t_15 = (int64_t)7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16642998718, t_15, t_14->len);
float t_16 = ((float *)t_14->p)[t_15];
t_9 = t_16;
break;
}
default: {
t_9 = (0.0f);
break;
}
}
S_vec3 t_17 = f__wide_volume_pictures(t_9);
v3 = t_17;
S_vec3 t_18 = v0.f6;
S_vec3 t_19 = f_shader_sub_vec3_vec3(t_18, v3);
S_vec3 t_20 = v1->f0;
S_vec3 t_21 = f_shader_fn_min_vec3_vec3(t_19, t_20);
S_vec3 t_22 = v0.f7;
S_vec3 t_23 = f_shader_add_vec3_vec3(t_22, v3);
S_vec3 t_24 = f_shader_fn_max_vec3_vec3(t_23, v2);
float t_25 = v0.f8;
float t_26 = v1->f1;
float t_27 = tn_min_f32(t_25, t_26);
return ((S_volume_pictures_Bounds){ .f0 = t_21, .f1 = t_24, .f2 = t_27 });
}
static inline uint8_t f__upload_volume_pictures(S_volume_pictures_Owner * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_arr * v4) {
tn_arr * t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_2), 0)) tn_panic(217, 16642998724, 0, 0);
int64_t t_3 = (int64_t)t_2;
S_gpu_Gpu * t_4 = v0->f0;
int64_t t_5 = f_fence_gpu(t_4);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16642998724, t_3, t_1->len);
((int64_t *)t_1->p)[t_3] = t_5;
S_gpu_Gpu * t_6 = v0->f0;
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16642998725, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16642998725, t_9, 4);
uint8_t t_10 = f_update_storage_floats(t_6, ((int32_t)t_9), v2, (((int64_t)((int64_t)v3)) * INT64_C(4)), INT64_C(0));
uint8_t t_11 = (!t_10);
if (!t_11) {
S_gpu_Gpu * t_12 = v0->f0;
tn_arr * t_13 = v0->f1;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_14), 0)) tn_panic(217, 16642998725, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16642998725, t_15, t_13->len);
int64_t t_16 = ((int64_t *)t_13->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 16642998725, t_16, 4);
int32_t t_17 = v4->len;
uint8_t t_18 = f_update_storage_floats(t_12, ((int32_t)t_16), v4, ((int64_t)t_17), INT64_C(0));
t_11 = (!t_18);
}
if (t_11) {
return 0;
}
tn_arr * t_19 = v0->f1;
int64_t t_20 = (int64_t)10;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16642998726, t_20, t_19->len);
int64_t t_21 = ((int64_t *)t_19->p)[t_20];
((int64_t *)t_19->p)[t_20] = (t_21 + INT64_C(1));
return 1;
}
static inline tn_arr * f__without_grain(tn_arr * v0) {
tn_arr * v1;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_slice(v0, 0, (int64_t)t_1, 4, 5166, 16642998732);
v1 = t_2;
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16642998733, t_3, v1->len);
((float *)v1->p)[t_3] = (0.0f);
int64_t t_4 = (int64_t)10;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16642998734, t_4, v1->len);
((float *)v1->p)[t_4] = (0.0f);
return v1;
}
static tn_str * f_many_fault(S_volume_pictures_Owner * v0, S_volume_pictures_Frame * v1, uint8_t v2, uint8_t v3) {
uint8_t t_1 = (!v2);
if (!t_1) {
S_gpu_Gpu * t_2 = v0->f0;
uint8_t t_3 = f_is_ready_volume_pictures(t_2);
t_1 = (!t_3);
}
if (t_1) {
static const struct { int32_t len; char d[40]; } s_4 = { 39, { 73,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,102,117,110,99,116,105,111,110,97,108,32,98,97,116,99,104,0 } };
return ((tn_str *)&s_4);
}
if (v3) {
static const struct { int32_t len; char d[71]; } s_5 = { 70, { 66,97,116,99,104,32,114,101,113,117,105,114,101,115,32,112,101,114,45,101,102,102,101,99,116,32,102,105,108,116,101,114,32,115,101,116,116,105,110,103,115,32,97,110,100,32,115,116,97,116,101,108,101,115,115,32,115,99,114,101,101,110,32,113,117,97,108,105,116,121,0 } };
return ((tn_str *)&s_5);
}
uint8_t t_6 = f__is_size(v1);
uint8_t t_7 = (!t_6);
if (!t_7) {
uint8_t t_8 = f_are_pictures(v0, v1);
t_7 = (!t_8);
}
if (t_7) {
static const struct { int32_t len; char d[73]; } s_9 = { 72, { 70,117,110,99,116,105,111,110,97,108,32,98,97,116,99,104,32,114,101,113,117,105,114,101,115,32,109,97,116,99,104,105,110,103,32,115,101,112,97,114,97,116,101,32,72,68,82,32,115,99,101,110,101,32,97,110,100,32,100,101,112,116,104,32,116,101,120,116,117,114,101,115,0 } };
return ((tn_str *)&s_9);
}
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
return ((tn_str *)&s_10);
}
static S_volume_pictures_Drawing * f_draw_many(S_volume_pictures_Owner * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_volume_pictures_Frame * v5, S_volume_pictures_Wish * v6, tn_arr * v7, tn_arr * v8) {
S_vec3 v9;
S_vec3 v10;
int32_t v11;
S_volume_pictures_Fineness * v12;
S_flame_quality_Choice v13;
S_volume_pictures_Slot * v14;
S_volume_pictures_Box * v15;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 16642998750, t_1, v3->len);
int64_t t_2 = ((uint32_t *)v3->p)[t_1];
if ((t_2 == INT64_C(0))) {
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
int32_t t_4 = v5->f8;
S_volume_pictures_Drawing * t_5 = tn_alloc(sizeof(S_volume_pictures_Drawing));
t_5->f0 = ((tn_str *)&s_3);
t_5->f1 = t_4;
t_5->f2 = (-1);
return t_5;
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16642998751, t_6, v4->len);
float t_7 = ((float *)v4->p)[t_6];
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 16642998751, t_8, v4->len);
float t_9 = ((float *)v4->p)[t_8];
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 16642998751, t_10, v4->len);
float t_11 = ((float *)v4->p)[t_10];
S_vec3 t_12 = f_shader_new_vec3_float_float_float(t_7, t_9, t_11);
v9 = t_12;
int64_t t_13 = (int64_t)3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 16642998752, t_13, v4->len);
float t_14 = ((float *)v4->p)[t_13];
int64_t t_15 = (int64_t)4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16642998752, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
int64_t t_17 = (int64_t)5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 16642998752, t_17, v4->len);
float t_18 = ((float *)v4->p)[t_17];
S_vec3 t_19 = f_shader_new_vec3_float_float_float(t_14, t_16, t_18);
v10 = t_19;
uint8_t t_20 = f__is_box(v9, v10);
if ((!t_20)) {
static const struct { int32_t len; char d[32]; } s_21 = { 31, { 73,110,118,97,108,105,100,32,102,117,110,99,116,105,111,110,97,108,32,98,97,116,99,104,32,98,111,117,110,100,115,0 } };
S_volume_pictures_Drawing * t_22 = f__failed_volume_pictures(((tn_str *)&s_21));
return t_22;
}
tn_arr * t_23 = v0->f1;
int64_t t_24 = (int64_t)13;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16642998754, t_24, t_23->len);
((int64_t *)t_23->p)[t_24] = INT64_C(1);
S_volume_pictures_Account * t_25 = v0->f2;
void * t_26 = t_25->f0;
uint8_t t_27 = ((uint8_t (*)(void *))*(void **)t_26)(t_26);
if ((!t_27)) {
static const struct { int32_t len; char d[36]; } s_28 = { 35, { 70,117,110,99,116,105,111,110,97,108,32,98,97,116,99,104,32,108,101,100,103,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
S_volume_pictures_Drawing * t_29 = f__failed_volume_pictures(((tn_str *)&s_28));
return t_29;
}
S_volume_times_Views * t_30 = v0->f4;
S_volume_times_Clock * t_31 = v0->f3;
int64_t t_32 = v6->f15;
S_volume_times_Policy t_33 = v6->f16;
S_gpu_Gpu * t_34 = v0->f0;
int64_t t_35 = f_fence_gpu(t_34);
S_gpu_Gpu * t_36 = v0->f0;
int64_t t_37 = f_done_fence(t_36);
int32_t t_38 = v5->f6;
int32_t t_39 = v5->f7;
int32_t t_40 = f_prepare_volume_times(t_30, t_31, t_32, t_33, t_35, t_37, t_38, t_39);
v11 = t_40;
int32_t t_41 = v6->f5;
int32_t t_42 = v6->f6;
S_volume_pictures_Fineness * t_43 = tn_alloc(sizeof(S_volume_pictures_Fineness));
t_43->f0 = t_41;
t_43->f1 = t_42;
t_43->f2 = (3.0f);
t_43->f3 = (-1);
t_43->f4 = 1;
v12 = t_43;
if ((v11 >= 0)) {
S_volume_times_Views * t_44 = v0->f4;
int32_t t_45 = v6->f5;
int32_t t_46 = v6->f6;
S_flame_quality_Choice t_47 = f_within_volume_times(t_44, v11, t_45, t_46, (3.0f));
v13 = t_47;
int32_t t_48 = v6->f5;
int32_t t_49 = v13.f1;
int32_t t_50 = v6->f8;
int32_t t_51;
S_records_Row * t_52 = v6->f13;
tn_arr * t_53 = t_52->f1;
int64_t t_54 = (int64_t)0;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16642998760, t_54, t_53->len);
int64_t t_55 = ((uint32_t *)t_53->p)[t_54];
uint8_t t_56 = (t_55 != INT64_C(0));
switch (t_56) {
case INT64_C(1):
{
S_records_Row * t_57 = v6->f13;
tn_arr * t_58 = t_57->f1;
int64_t t_59 = (int64_t)7;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16642998760, t_59, t_58->len);
int64_t t_60 = ((uint32_t *)t_58->p)[t_59];
if (__builtin_expect((int32_t)t_60 != t_60, 0)) tn_panic(17, 16642998760, t_60, 4);
t_51 = ((int32_t)t_60);
break;
}
default: {
t_51 = 1;
break;
}
}
int32_t t_61 = t_51 > t_50 ? t_51 : t_50;
int32_t t_62 = t_61 > t_49 ? t_61 : t_49;
int32_t t_63 = t_62 < t_48 ? t_62 : t_48;
v12->f0 = t_63;
int32_t t_64 = v13.f2;
v12->f1 = t_64;
}
S_volume_pictures_Slot * t_65 = f__take_slot(v0, 1);
v14 = t_65;
int32_t t_66 = v14->f0;
if ((t_66 == 0)) {
tn_str * t_67 = v14->f1;
S_volume_pictures_Drawing * t_68 = f__failed_volume_pictures(t_67);
return t_68;
}
int32_t t_69 = v14->f0;
int64_t t_70 = (int64_t)3;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v3->len, 0)) tn_panic(1, 16642998765, t_70, v3->len);
int64_t t_71 = ((uint32_t *)v3->p)[t_70];
if (__builtin_expect((int32_t)t_71 != t_71, 0)) tn_panic(17, 16642998765, t_71, 4);
int64_t t_72 = (int64_t)2;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v3->len, 0)) tn_panic(1, 16642998765, t_72, v3->len);
int64_t t_73 = ((uint32_t *)v3->p)[t_72];
if (__builtin_expect((int32_t)t_73 != t_73, 0)) tn_panic(17, 16642998765, t_73, 4);
int32_t t_74 = ((int32_t)t_73);
int32_t t_75 = t_74 > 1 ? t_74 : 1;
int32_t t_76; if (__builtin_expect(__builtin_mul_overflow(12, t_75, &t_76), 0)) tn_panic(217, 16642998765, 0, 0);
tn_arr * t_77 = tn_arr_slice(v2, 0, (int64_t)t_76, 4, 5166, 16642998765);
uint8_t t_78 = f__upload_volume_pictures(v0, t_69, v1, ((int32_t)t_71), t_77);
if ((!t_78)) {
static const struct { int32_t len; char d[41]; } s_79 = { 40, { 70,117,110,99,116,105,111,110,97,108,32,98,97,116,99,104,32,115,116,111,114,97,103,101,32,117,112,108,111,97,100,32,114,101,106,101,99,116,101,100,0 } };
S_volume_pictures_Drawing * t_80 = f__failed_volume_pictures(((tn_str *)&s_79));
return t_80;
}
float t_81 = f__side_volume_pictures(v9, v10);
tn_arr * t_82 = v0->f1;
int32_t t_83 = v14->f0;
int64_t t_84 = (int64_t)t_83;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)t_82->len, 0)) tn_panic(1, 16642998766, t_84, t_82->len);
int64_t t_85 = ((int64_t *)t_82->p)[t_84];
if (__builtin_expect((int32_t)t_85 != t_85, 0)) tn_panic(17, 16642998766, t_85, 4);
tn_arr * t_86 = v0->f1;
int32_t t_87 = v14->f0;
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(t_87, 1, &t_88), 0)) tn_panic(217, 16642998766, 0, 0);
int64_t t_89 = (int64_t)t_88;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)t_86->len, 0)) tn_panic(1, 16642998766, t_89, t_86->len);
int64_t t_90 = ((int64_t *)t_86->p)[t_89];
if (__builtin_expect((int32_t)t_90 != t_90, 0)) tn_panic(17, 16642998766, t_90, 4);
tn_arr * t_91 = tn_del_arr_new(0, 2, 4, 5163, 16642998766);
((int32_t *)t_91->p)[0] = ((int32_t)t_85);
((int32_t *)t_91->p)[1] = ((int32_t)t_90);
int64_t t_92 = (int64_t)6;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v4->len, 0)) tn_panic(1, 16642998766, t_92, v4->len);
float t_93 = ((float *)v4->p)[t_92];
S_volume_pictures_Box * t_94 = tn_alloc(sizeof(S_volume_pictures_Box));
t_94->f0 = 3;
t_94->f1 = v9;
t_94->f2 = t_81;
t_94->f3 = 128;
t_94->f4 = t_91;
t_94->f5 = (0.0f);
t_94->f6 = t_93;
v15 = t_94;
S_volume_pictures_Wish * t_95 = f__with_volume_pictures(v6, v12);
tn_arr * t_96 = f__without_grain(v7);
S_volume_pictures_Drawing * t_97 = f__draw_volume_pictures(v0, v15, v5, t_95, t_96, v8, v11);
return t_97;
}
static S_volume_pictures_Drawing * f_draw_over(S_volume_pictures_Owner * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, void * v5) {
S_gpu_Gpu * v6;
S_volume_pictures_Drawing * v7;
S_gpu_draw_TextureInfo v8;
int32_t v9;
S_gpu_draw_Attachment * v10;
uint8_t v11;
S_gpu_Gpu * t_1 = v0->f0;
v6 = t_1;
static const struct { int32_t len; char d[47]; } s_2 = { 46, { 86,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,32,72,68,82,32,115,99,101,110,101,32,99,111,112,121,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
S_volume_pictures_Drawing * t_3 = f__failed_volume_pictures(((tn_str *)&s_2));
v7 = t_3;
uint8_t t_4 = (v3 == 0);
if (!t_4) {
t_4 = (v4 == 0);
}
if (t_4) {
return v7;
}
E_5baa3b28 t_5 = f_texture_info(v6, v3);
E_5baa3b28 t_6 = t_5;
switch (t_6.tag) {
case INT64_C(0):
{
v8 = t_6.v0_0;
int32_t t_7 = v8.f2;
uint8_t t_8 = (t_7 != 12);
if (!t_8) {
int32_t t_9 = v8.f0;
t_8 = (t_9 != v1);
}
uint8_t t_10 = t_8;
if (!t_10) {
int32_t t_11 = v8.f1;
t_10 = (t_11 != v2);
}
if (t_10) {
return v7;
}
break;
}
case INT64_C(1):
{
return v7;
break;
}
default: __builtin_unreachable();
}
S_volume_pictures_Account * t_12 = v0->f2;
void * t_13 = t_12->f0;
uint8_t t_14 = ((uint8_t (*)(void *))*(void **)t_13)(t_13);
uint8_t t_15 = (!t_14);
if (!t_15) {
static const struct { int32_t len; char d[35]; } s_16 = { 34, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,115,32,72,68,82,0 } };
uint8_t t_17 = f__make_target(v0, v1, v2, (4 | 1), ((tn_str *)&s_16));
t_15 = (!t_17);
}
if (t_15) {
return v7;
}
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16642998783, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16642998783, t_20, 4);
v9 = ((int32_t)t_20);
uint8_t t_21 = f_copy_color(v6, v3, v9);
if ((!t_21)) {
return v7;
}
S_gpu_draw_Attachment * t_22 = f_attachment(v9, 0, 0);
v10 = t_22;
v10->f3 = 0;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_23 = tn_arr_new(1, 8, 16642998787);
#else
tn_arr * t_23 = tn_arr_new(1, 4, 16642998787);
#endif
((S_gpu_draw_Attachment * *)t_23->p)[0] = v10;
S_gpu_draw_Attachment * t_24 = f_attachment(0, 0, 0);
uint8_t t_25 = f_begin_targets(v6, t_23, t_24, (1.0f), 0);
if ((!t_25)) {
static const struct { int32_t len; char d[48]; } s_26 = { 47, { 86,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,32,72,68,82,32,116,97,114,103,101,116,32,112,97,115,115,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
S_volume_pictures_Drawing * t_27 = f__failed_volume_pictures(((tn_str *)&s_26));
return t_27;
}
f_viewport(v6, 0, 0, v1, v2);
uint8_t t_28 = ((uint8_t (*)(void *, int32_t))*(void **)v5)(v5, v4);
v11 = t_28;
f_end_pass(v6);
tn_arr * t_29 = v0->f1;
int64_t t_30 = (int64_t)7;
tn_arr * t_31 = v0->f1;
int64_t t_32 = (int64_t)7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16642998791, t_32, t_31->len);
int64_t t_33 = ((int64_t *)t_31->p)[t_32];
int64_t t_34 = f_fence_gpu(v6);
int64_t t_35 = t_34 > t_33 ? t_34 : t_33;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16642998791, t_30, t_29->len);
((int64_t *)t_29->p)[t_30] = t_35;
S_volume_pictures_Drawing * t_36;
uint8_t t_37 = v11;
switch (t_37) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_38 = { 0, { 0 } };
S_volume_pictures_Drawing * t_39 = tn_alloc(sizeof(S_volume_pictures_Drawing));
t_39->f0 = ((tn_str *)&s_38);
t_39->f1 = v9;
t_39->f2 = (-1);
t_36 = t_39;
break;
}
default: {
static const struct { int32_t len; char d[38]; } s_40 = { 37, { 86,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,32,100,101,112,116,104,32,100,114,97,119,32,102,97,105,108,101,100,0 } };
S_volume_pictures_Drawing * t_41 = f__failed_volume_pictures(((tn_str *)&s_40));
t_36 = t_41;
break;
}
}
return t_36;
}
static inline uint8_t f_is_lamp(tn_arr * v0, int32_t v1) {
uint8_t t_1 = f__is_bounded(v0, v1, (1000000.0f));
uint8_t t_2 = t_1;
if (t_2) {
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_3), 0)) tn_panic(217, 16642998801, 0, 0);
uint8_t t_4 = f__is_bounded(v0, t_3, (64.0f));
t_2 = t_4;
}
uint8_t t_5 = t_2;
if (t_5) {
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_6), 0)) tn_panic(217, 16642998801, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998801, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
t_5 = (t_8 >= (0.0f));
}
uint8_t t_9 = t_5;
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_10), 0)) tn_panic(217, 16642998801, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998801, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
t_9 = (t_12 >= (0.0f));
}
uint8_t t_13 = t_9;
if (t_13) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_14), 0)) tn_panic(217, 16642998801, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998801, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
t_13 = (t_16 >= (0.0f));
}
uint8_t t_17 = t_13;
if (t_17) {
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v1, 6, &t_18), 0)) tn_panic(217, 16642998801, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998801, t_19, v0->len);
float t_20 = ((float *)v0->p)[t_19];
uint8_t t_21 = f__in_volume_pictures(t_20, (0.01f), (1000.0f));
t_17 = t_21;
}
uint8_t t_22 = t_17;
if (t_22) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_23), 0)) tn_panic(217, 16642998801, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 16642998801, t_24, v0->len);
float t_25 = ((float *)v0->p)[t_24];
uint8_t t_26 = f__in_volume_pictures(t_25, (0.0f), (100.0f));
t_22 = t_26;
}
return t_22;
}
static inline uint8_t f_is_wish(S_volume_pictures_Wish * v0, tn_arr * v1) {
int32_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->f5;
uint8_t t_3 = (t_2 < 1);
if (!t_3) {
int32_t t_4 = v0->f5;
t_3 = (t_4 > 128);
}
uint8_t t_5 = t_3;
if (!t_5) {
int32_t t_6 = v0->f6;
t_5 = (t_6 < 0);
}
uint8_t t_7 = t_5;
if (!t_7) {
int32_t t_8 = v0->f6;
t_7 = (t_8 > 8);
}
uint8_t t_9 = t_7;
if (!t_9) {
int32_t t_10 = v1->len;
t_9 = (t_10 > (4 * 8));
}
uint8_t t_11 = t_9;
if (!t_11) {
int32_t t_12 = v0->f7;
t_11 = (t_12 < 0);
}
uint8_t t_13 = t_11;
if (!t_13) {
int32_t t_14 = v0->f7;
t_13 = (t_14 > 8);
}
uint8_t t_15 = t_13;
if (!t_15) {
int32_t t_16 = v0->f8;
t_15 = (t_16 < 1);
}
uint8_t t_17 = t_15;
if (!t_17) {
int32_t t_18 = v0->f8;
t_17 = (t_18 > 128);
}
if (t_17) {
uint8_t t_19 = 0;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
float t_20 = v0->f0;
uint8_t t_21 = f__in_volume_pictures(t_20, (0.01f), (100000.0f));
uint8_t t_22 = (!t_21);
if (!t_22) {
float t_23 = v0->f1;
uint8_t t_24 = f__in_volume_pictures(t_23, (0.0f), (10.0f));
t_22 = (!t_24);
}
uint8_t t_25 = t_22;
if (!t_25) {
float t_26 = v0->f2;
uint8_t t_27 = f__in_volume_pictures(t_26, (0.0f), (1000.0f));
t_25 = (!t_27);
}
uint8_t t_28 = t_25;
if (!t_28) {
float t_29 = v0->f3;
uint8_t t_30 = f__in_volume_pictures(t_29, (-0.9f), (0.9f));
t_28 = (!t_30);
}
uint8_t t_31 = t_28;
if (!t_31) {
float t_32 = v0->f4;
uint8_t t_33 = f__in_volume_pictures(t_32, (0.0f), (1.0f));
t_31 = (!t_33);
}
if (t_31) {
uint8_t t_34 = 0;
tn_release(mark); tn_del_out(dr_1); return t_34;
}
S_records_Row * t_35 = v0->f13;
tn_arr * t_36 = t_35->f0;
S_records_Row * t_37 = v0->f13;
tn_arr * t_38 = t_37->f1;
uint8_t t_39 = f_fits_flame_quality(t_36, t_38);
uint8_t t_40 = (!t_39);
if (!t_40) {
double t_41 = v0->f16.f0;
int32_t t_42 = v0->f16.f1;
int32_t t_43 = v0->f16.f2;
int32_t t_44 = v0->f16.f3;
uint8_t t_45 = f_policy_fits(t_41, t_42, t_43, t_44);
t_40 = (!t_45);
}
if (t_40) {
uint8_t t_46 = 0;
tn_release(mark); tn_del_out(dr_1); return t_46;
}
int32_t t_47 = v1->len;
int64_t a_48 = 0, n_48 = tn_range_len(a_48, (t_47 / 8), 16642998808);
uint8_t t_48 = 1;
struct c_mesh_reduce_939 c_mesh_reduce_939 = { a_48, 0, v1 };
if (tn_par(w_mesh_reduce_845, &c_mesh_reduce_939, sizeof c_mesh_reduce_939, n_48, 166, 1)) {
t_48 = !tn_par_any();
} else {
for (int64_t i_48 = 0; i_48 < n_48; i_48++) {
v2 = a_48 + i_48;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_49), 0)) tn_panic(217, 16642998808, 0, 0);
uint8_t t_50 = f_is_lamp(v1, t_49);
if (!t_50) { t_48 = 0; break; }
}
}
uint8_t t_51 = t_48;
tn_release(mark); tn_del_out(dr_1); return t_51;
}
static void f_tint_volume_pictures(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_fits(INT64_C(0), 0, t_3, l_5), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_6 = (int64_t)v3;
float t_7 = ((float *)d_5)[(int64_t)v3];
((float *)d_4)[t_6] = t_7;
}
} else {
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_8 = (int64_t)v3;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 16642998813, t_9, l_5);
float t_10 = ((float *)d_5)[t_9];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 16642998813, t_8, l_4);
((float *)d_4)[t_8] = t_10;
}

}

int64_t l_11 = v2->len; void *d_11 = (void *)v2->p;
int64_t l_12 = v1->len; void *d_12 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 6, l_11), 1), 1, 1.0)) {
for (v4 = 0; v4 < 6; v4++) {
int64_t t_13 = (int64_t)v4;
float t_14 = ((float *)d_11)[t_13];
int64_t t_15 = (int64_t)(v4 % 3);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_12, 0)) tn_panic(1, 16642998814, t_15, l_12);
float t_16 = ((float *)d_12)[t_15];
((float *)d_11)[t_13] = (t_14 * t_16);
}
} else {
for (v4 = 0; v4 < 6; v4++) {
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_11, 0)) tn_panic(1, 16642998814, t_17, l_11);
float t_18 = ((float *)d_11)[t_17];
int64_t t_19 = (int64_t)(v4 % 3);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_12, 0)) tn_panic(1, 16642998814, t_19, l_12);
float t_20 = ((float *)d_12)[t_19];
((float *)d_11)[t_17] = (t_18 * t_20);
}

}

tn_arr * t_21 = tn_del_arr_new(0, 3, 4, 5163, 16642998815);
((int32_t *)t_21->p)[0] = 6;
((int32_t *)t_21->p)[1] = 7;
((int32_t *)t_21->p)[2] = 10;
tn_arr * t_22 = t_21;
int32_t t_23 = t_22->len;
int64_t l_24 = v2->len; void *d_24 = (void *)v2->p;
int64_t l_25 = v1->len; void *d_25 = (void *)v1->p;
for (int64_t it_22 = 0; it_22 < t_23; it_22++) {
v5 = ((int32_t *)t_22->p)[it_22];
int64_t t_26 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_24, 0)) tn_panic(1, 16642998815, t_26, l_24);
float t_27 = ((float *)d_24)[t_26];
int64_t t_28 = (int64_t)3;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_25, 0)) tn_panic(1, 16642998815, t_28, l_25);
float t_29 = ((float *)d_25)[t_28];
((float *)d_24)[t_26] = (t_27 * t_29);
}


tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_is_policy(S_volume_times_Policy v0) {
uint8_t t_1 = v0.f4;
uint8_t t_2 = t_1;
if (t_2) {
double t_3 = v0.f0;
int32_t t_4 = v0.f1;
int32_t t_5 = v0.f2;
int32_t t_6 = v0.f3;
uint8_t t_7 = f_policy_fits(t_3, t_4, t_5, t_6);
t_2 = t_7;
}
return t_2;
}
static inline int32_t f_find_volume_times(S_volume_times_Views * v0, int64_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = (t_2 / 22);
int64_t t_4 = INT64_C(0) * 22;
int64_t t_5 = 0;
int64_t t_6 = t_4 + t_5;
tn_arr *r_7 = v0->f0; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_6, (int64_t)(0) * 22, ((int64_t)(t_3) - 1) * 22 + 1, l_7), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
int64_t t_8 = ((int64_t *)d_7)[(((int64_t)v2 * (int64_t)22) + (int64_t)0)];
if ((t_8 == v1)) {
return (v2 * 22);
}
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_9 = v0->f0;
int64_t t_10 = (((int64_t)v2 * (int64_t)22) + (int64_t)0);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16659775536, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
if ((t_11 == v1)) {
return (v2 * 22);
}
}

}

return (-1);
}
static inline tn_arr * f__state_volume_times(S_volume_times_Views * v0, int32_t v1) {
tn_arr * t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 13, &t_2), 0)) tn_panic(217, 16659775540, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 22, &t_3), 0)) tn_panic(217, 16659775540, 0, 0);
tn_arr * t_4 = tn_arr_slice(t_1, t_2, (int64_t)t_3, 8, 5168, 16659775540);
return t_4;
}
static void f__keep_volume_times(S_volume_times_Views * v0, int32_t v1, tn_arr * v2) {
int32_t v3;
int32_t t_1 = v2->len;
int32_t t_2 = t_1;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t t_4 = v1;
int64_t t_5 = 13;
int64_t t_6 = t_4 + t_5;
int64_t t_7 = INT64_C(0) + t_6;
tn_arr *r_8 = v0->f1; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_6 == (int32_t)t_6 && tn_fits_int(t_7, 0, t_2) && tn_fits(t_7, 0, t_2, l_8) && tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_9 = (((int64_t)v1 + (int64_t)13) + (int64_t)v3);
double t_10 = ((double *)d_3)[(int64_t)v3];
((double *)d_8)[t_9] = t_10;
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
tn_arr * t_11 = v0->f1;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 13, &t_12), 0)) tn_panic(217, 16659775542, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v3, &t_13), 0)) tn_panic(217, 16659775542, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 16659775542, t_15, l_3);
double t_16 = ((double *)d_3)[t_15];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16659775542, t_14, t_11->len);
((double *)t_11->p)[t_14] = t_16;
}

}

}
static void f__forget_volume_times(S_volume_times_Views * v0, int32_t v1) {
tn_arr * v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = f__state_volume_times(v0, v1);
v2 = t_2;
f_forget_flame_quality(v2);
f__keep_volume_times(v0, v1, v2);
tn_release(mark); tn_del_out(dr_1);
}
static void f__begin_new(S_volume_times_Views * v0, int32_t v1) {
int32_t v2;
int64_t t_1 = v1;
int64_t t_2 = 13;
int64_t t_3 = t_1 + t_2;
int64_t t_4 = INT64_C(0) + t_3;
tn_arr *r_5 = v0->f1; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_3 == (int32_t)t_3 && tn_fits_int(t_4, 0, 9) && tn_fits(t_4, 0, 9, l_5), 1), 1, 1.0)) {
for (v2 = 0; v2 < 9; v2++) {
int64_t t_6 = (((int64_t)v1 + (int64_t)13) + (int64_t)v2);
double t_7;
uint8_t t_8 = (v2 == 0);
switch (t_8) {
case INT64_C(1):
{
t_7 = (4.0);
break;
}
default: {
t_7 = (0.0);
break;
}
}
((double *)d_5)[t_6] = t_7;
}
} else {
for (v2 = 0; v2 < 9; v2++) {
tn_arr * t_9 = v0->f1;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 13, &t_10), 0)) tn_panic(217, 16659775551, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v2, &t_11), 0)) tn_panic(217, 16659775551, 0, 0);
int64_t t_12 = (int64_t)t_11;
double t_13;
uint8_t t_14 = (v2 == 0);
switch (t_14) {
case INT64_C(1):
{
t_13 = (4.0);
break;
}
default: {
t_13 = (0.0);
break;
}
}
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16659775551, t_12, t_9->len);
((double *)t_9->p)[t_12] = t_13;
}

}

}
static void f__clear_volume_times(S_volume_times_Views * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int64_t t_1 = v1;
int64_t t_2 = INT64_C(0) + t_1;
tn_arr *r_3 = v0->f0; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_2, 0, 22) && tn_fits(t_2, 0, 22, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < 22; v2++) {
int64_t t_4 = ((int64_t)v1 + (int64_t)v2);
((int64_t *)d_3)[t_4] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 22; v2++) {
tn_arr * t_5 = v0->f0;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_6), 0)) tn_panic(217, 16659775555, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16659775555, t_7, t_5->len);
((int64_t *)t_5->p)[t_7] = INT64_C(0);
}

}

int64_t t_8 = v1;
int64_t t_9 = INT64_C(0) + t_8;
tn_arr *r_10 = v0->f1; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_9, 12, 22) && tn_fits(t_9, 12, 22, l_10), 1), 1, 1.0)) {
for (v3 = 12; v3 < 22; v3++) {
int64_t t_11 = ((int64_t)v1 + (int64_t)v3);
((double *)d_10)[t_11] = (0.0);
}
} else {
for (v3 = 12; v3 < 22; v3++) {
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_13), 0)) tn_panic(217, 16659775556, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16659775556, t_14, t_12->len);
((double *)t_12->p)[t_14] = (0.0);
}

}

}
static inline void f__drop_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2) {
tn_arr * t_1 = v0->f0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 16659775560, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16659775560, t_3, t_1->len);
int64_t t_4 = ((int64_t *)t_1->p)[t_3];
if ((t_4 != INT64_C(0))) {
void * t_5 = v2->f3;
tn_arr * t_6 = v0->f0;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_7), 0)) tn_panic(217, 16659775560, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16659775560, t_8, t_6->len);
int64_t t_9 = ((int64_t *)t_6->p)[t_8];
((void (*)(void *, int64_t))*(void **)t_5)(t_5, t_9);
}
}
static inline uint8_t f__is_same_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Policy v2) {
tn_arr * t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 12, &t_2), 0)) tn_panic(217, 16659775563, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16659775563, t_3, t_1->len);
double t_4 = ((double *)t_1->p)[t_3];
double t_5 = v2.f0;
uint8_t t_6 = (t_4 == t_5);
if (t_6) {
tn_arr * t_7 = v0->f0;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 8, &t_8), 0)) tn_panic(217, 16659775563, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16659775563, t_9, t_7->len);
int64_t t_10 = ((int64_t *)t_7->p)[t_9];
int32_t t_11 = v2.f1;
t_6 = (t_10 == ((int64_t)t_11));
}
uint8_t t_12 = t_6;
if (t_12) {
tn_arr * t_13 = v0->f0;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v1, 9, &t_14), 0)) tn_panic(217, 16659775563, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16659775563, t_15, t_13->len);
int64_t t_16 = ((int64_t *)t_13->p)[t_15];
int32_t t_17 = v2.f2;
t_12 = (t_16 == ((int64_t)t_17));
}
uint8_t t_18 = t_12;
if (t_18) {
tn_arr * t_19 = v0->f0;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, 10, &t_20), 0)) tn_panic(217, 16659775563, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16659775563, t_21, t_19->len);
int64_t t_22 = ((int64_t *)t_19->p)[t_21];
int32_t t_23 = v2.f3;
t_18 = (t_22 == ((int64_t)t_23));
}
return t_18;
}
static inline int32_t f_prepare_volume_times(S_volume_times_Views * v0, S_volume_times_Clock * v1, int64_t v2, S_volume_times_Policy v3, int64_t v4, int64_t v5, int32_t v6, int32_t v7) {
int32_t v8;
int32_t v9;
tn_arr * v10;
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
t_1 = (v4 == INT64_C(0));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v6 == 0);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v7 == 0);
}
uint8_t t_4 = t_3;
if (!t_4) {
uint8_t t_5 = f_is_policy(v3);
t_4 = (!t_5);
}
if (t_4) {
return (-1);
}
void * t_6 = v1->f0;
((void (*)(void *))*(void **)t_6)(t_6);
int32_t t_7 = f_find_volume_times(v0, v2);
v8 = t_7;
int32_t t_8;
uint8_t t_9 = (v8 >= 0);
switch (t_9) {
case INT64_C(1):
{
t_8 = v8;
break;
}
default: {
int32_t t_10 = f_find_volume_times(v0, INT64_C(0));
t_8 = t_10;
break;
}
}
v9 = t_8;
uint8_t t_11 = (v9 < 0);
if (!t_11) {
tn_arr * t_12 = v0->f0;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v9, 7, &t_13), 0)) tn_panic(217, 16659775571, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16659775571, t_14, t_12->len);
int64_t t_15 = ((int64_t *)t_12->p)[t_14];
t_11 = (t_15 != INT64_C(0));
}
if (t_11) {
return (-1);
}
tn_arr * t_16 = v0->f0;
v10 = t_16;
if ((v8 < 0)) {
f__begin_new(v0, v9);
} else {
uint8_t t_17 = f__is_same_volume_times(v0, v9, v3);
if ((!t_17)) {
f__drop_volume_times(v0, v9, v1);
f__clear_volume_times(v0, v9);
f__begin_new(v0, v9);
} else {
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_18), 0)) tn_panic(217, 16659775579, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775579, t_19, v10->len);
int64_t t_20 = ((int64_t *)v10->p)[t_19];
uint8_t t_21 = (v4 < t_20);
if (!t_21) {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v9, 5, &t_22), 0)) tn_panic(217, 16659775579, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775579, t_23, v10->len);
int64_t t_24 = ((int64_t *)v10->p)[t_23];
t_21 = (t_24 != ((int64_t)v6));
}
uint8_t t_25 = t_21;
if (!t_25) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v9, 6, &t_26), 0)) tn_panic(217, 16659775579, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775579, t_27, v10->len);
int64_t t_28 = ((int64_t *)v10->p)[t_27];
t_25 = (t_28 != ((int64_t)v7));
}
if (t_25) {
f__drop_volume_times(v0, v9, v1);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_29), 0)) tn_panic(217, 16659775581, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775581, t_30, v10->len);
((int64_t *)v10->p)[t_30] = INT64_C(0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_31), 0)) tn_panic(217, 16659775582, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775582, t_32, v10->len);
((int64_t *)v10->p)[t_32] = INT64_C(0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_33), 0)) tn_panic(217, 16659775583, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775583, t_34, v10->len);
((int64_t *)v10->p)[t_34] = INT64_C(0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_35), 0)) tn_panic(217, 16659775584, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775584, t_36, v10->len);
int64_t t_37 = ((int64_t *)v10->p)[t_36];
if ((v4 < t_37)) {
f__begin_new(v0, v9);
} else {
f__forget_volume_times(v0, v9);
}
}
}
}
int64_t t_38 = ((int64_t)v9 + (int64_t)0);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775586, t_38, v10->len);
((int64_t *)v10->p)[t_38] = v2;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v9, 8, &t_39), 0)) tn_panic(217, 16659775587, 0, 0);
int64_t t_40 = (int64_t)t_39;
int32_t t_41 = v3.f1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775587, t_40, v10->len);
((int64_t *)v10->p)[t_40] = ((int64_t)t_41);
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v9, 9, &t_42), 0)) tn_panic(217, 16659775588, 0, 0);
int64_t t_43 = (int64_t)t_42;
int32_t t_44 = v3.f2;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775588, t_43, v10->len);
((int64_t *)v10->p)[t_43] = ((int64_t)t_44);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v9, 10, &t_45), 0)) tn_panic(217, 16659775589, 0, 0);
int64_t t_46 = (int64_t)t_45;
int32_t t_47 = v3.f3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775589, t_46, v10->len);
((int64_t *)v10->p)[t_46] = ((int64_t)t_47);
tn_arr * t_48 = v0->f1;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v9, 12, &t_49), 0)) tn_panic(217, 16659775590, 0, 0);
int64_t t_50 = (int64_t)t_49;
double t_51 = v3.f0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16659775590, t_50, t_48->len);
((double *)t_48->p)[t_50] = t_51;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v9, 5, &t_52), 0)) tn_panic(217, 16659775591, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775591, t_53, v10->len);
((int64_t *)v10->p)[t_53] = ((int64_t)v6);
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v9, 6, &t_54), 0)) tn_panic(217, 16659775592, 0, 0);
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775592, t_55, v10->len);
((int64_t *)v10->p)[t_55] = ((int64_t)v7);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_56), 0)) tn_panic(217, 16659775593, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775593, t_57, v10->len);
((int64_t *)v10->p)[t_57] = v4;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_58), 0)) tn_panic(217, 16659775594, 0, 0);
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v10->len, 0)) tn_panic(1, 16659775594, t_59, v10->len);
int64_t t_60 = ((int64_t *)v10->p)[t_59];
if ((t_60 != INT64_C(0))) {
f__listen(v0, v9, v1, v3, v4, v5);
}
return v9;
}
static void f__listen(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2, S_volume_times_Policy v3, int64_t v4, int64_t v5) {
tn_arr * v6;
int64_t v7;
double v8;
tn_arr * v9;
tn_arr * t_1 = v0->f0;
v6 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_2), 0)) tn_panic(217, 16659775600, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v6->len, 0)) tn_panic(1, 16659775600, t_3, v6->len);
int64_t t_4 = ((int64_t *)v6->p)[t_3];
v7 = t_4;
uint8_t t_5 = (v4 < v7);
if (!t_5) {
int32_t t_6 = v3.f1;
t_5 = ((v4 - v7) > ((int64_t)t_6));
}
if (t_5) {
f__drop_volume_times(v0, v1, v2);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_7), 0)) tn_panic(217, 16659775603, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v6->len, 0)) tn_panic(1, 16659775603, t_8, v6->len);
((int64_t *)v6->p)[t_8] = INT64_C(0);
f__forget_volume_times(v0, v1);
} else {
if ((v5 >= v7)) {
void * t_9 = v2->f4;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_10), 0)) tn_panic(217, 16659775606, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v6->len, 0)) tn_panic(1, 16659775606, t_11, v6->len);
int64_t t_12 = ((int64_t *)v6->p)[t_11];
double t_13 = ((double (*)(void *, int64_t))*(void **)t_9)(t_9, t_12);
v8 = t_13;
if (((uint8_t)tn_lt_f64(v8, (0.0)))) {
return;
}
tn_arr * t_14 = f__state_volume_times(v0, v1);
v9 = t_14;
double t_15 = v3.f0;
int32_t t_16 = v3.f1;
int32_t t_17 = v3.f2;
int32_t t_18 = v3.f3;
uint8_t t_19 = f_observe_flame_quality(v9, t_15, t_16, t_17, t_18, v7, v5, v4, v8);
f__keep_volume_times(v0, v1, v9);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_20), 0)) tn_panic(217, 16659775611, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v6->len, 0)) tn_panic(1, 16659775611, t_21, v6->len);
((int64_t *)v6->p)[t_21] = INT64_C(0);
}
}
}
static inline uint8_t f_start_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2, int64_t v3) {
tn_arr * v4;
int64_t v5;
tn_arr * t_1 = v0->f0;
v4 = t_1;
uint8_t t_2 = (v1 < 0);
if (!t_2) {
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 16659775618, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16659775618, t_4, v4->len);
int64_t t_5 = ((int64_t *)v4->p)[t_4];
t_2 = (t_5 != INT64_C(0));
}
uint8_t t_6 = t_2;
if (!t_6) {
t_6 = (v3 == INT64_C(0));
}
uint8_t t_7 = t_6;
if (!t_7) {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_8), 0)) tn_panic(217, 16659775618, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v4->len, 0)) tn_panic(1, 16659775618, t_9, v4->len);
int64_t t_10 = ((int64_t *)v4->p)[t_9];
t_7 = (t_10 == v3);
}
if (t_7) {
return 0;
}
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_11), 0)) tn_panic(217, 16659775619, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v4->len, 0)) tn_panic(1, 16659775619, t_12, v4->len);
((int64_t *)v4->p)[t_12] = v3;
void * t_13 = v2->f1;
int64_t t_14 = ((int64_t (*)(void *))*(void **)t_13)(t_13);
v5 = t_14;
if ((v5 == INT64_C(0))) {
return 0;
}
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_15), 0)) tn_panic(217, 16659775622, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 16659775622, t_16, v4->len);
((int64_t *)v4->p)[t_16] = v5;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_17), 0)) tn_panic(217, 16659775623, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v4->len, 0)) tn_panic(1, 16659775623, t_18, v4->len);
((int64_t *)v4->p)[t_18] = v3;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_19), 0)) tn_panic(217, 16659775624, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v4->len, 0)) tn_panic(1, 16659775624, t_20, v4->len);
((int64_t *)v4->p)[t_20] = INT64_C(1);
return 1;
}
static void f_stop_volume_times(S_volume_times_Views * v0, int32_t v1, S_volume_times_Clock * v2, uint8_t v3) {
uint8_t t_1 = (v1 < 0);
if (!t_1) {
tn_arr * t_2 = v0->f0;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_3), 0)) tn_panic(217, 16659775629, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16659775629, t_4, t_2->len);
int64_t t_5 = ((int64_t *)t_2->p)[t_4];
t_1 = (t_5 == INT64_C(0));
}
if (t_1) {
return;
}
void * t_6 = v2->f2;
((void (*)(void *))*(void **)t_6)(t_6);
tn_arr * t_7 = v0->f0;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_8), 0)) tn_panic(217, 16659775631, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16659775631, t_9, t_7->len);
((int64_t *)t_7->p)[t_9] = INT64_C(0);
if (v3) {
return;
}
f__drop_volume_times(v0, v1, v2);
tn_arr * t_10 = v0->f0;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_11), 0)) tn_panic(217, 16659775634, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16659775634, t_12, t_10->len);
((int64_t *)t_10->p)[t_12] = INT64_C(0);
}
static void f_release_volume_times(S_volume_times_Views * v0, int64_t v1, S_volume_times_Clock * v2) {
int32_t v3;
int32_t t_1;
uint8_t t_2 = (v1 == INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = (-1);
break;
}
default: {
int32_t t_3 = f_find_volume_times(v0, v1);
t_1 = t_3;
break;
}
}
v3 = t_1;
if ((v3 < 0)) {
return;
}
f__drop_volume_times(v0, v3, v2);
f__clear_volume_times(v0, v3);
}
static void f_reset_volume_times(S_volume_times_Views * v0, S_volume_times_Clock * v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = (t_2 / 22);
{
for (v2 = 0; v2 < t_3; v2++) {
f__drop_volume_times(v0, (v2 * 22), v1);
f__clear_volume_times(v0, (v2 * 22));
}

}

}
static inline S_flame_quality_Choice f_within_volume_times(S_volume_times_Views * v0, int32_t v1, int32_t v2, int32_t v3, float v4) {
tn_arr * t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 13, &t_2), 0)) tn_panic(217, 16659775652, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16659775652, t_3, t_1->len);
double t_4 = ((double *)t_1->p)[t_3];
int32_t t_5 = tn_f2i32(t_4);
S_flame_quality_Choice t_6 = f_within_time(t_5, v2, v3, v4);
return t_6;
}
static inline void * f__of_gpu_list(void * v0) { return x_nemi_gpu_list(v0); }
static inline int64_t f__get_gpu_list(void * v0, int32_t v1) { return x_nemi_gpu_get(v0, v1); }
static inline void f__set_gpu_list(void * v0, int32_t v1, int64_t v2) { x_nemi_gpu_set(v0, v1, v2); }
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
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 20484980772, v1, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)v1), &t_1), 0)) tn_panic(217, 20484980772, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(8, t_1, &t_2), 0)) tn_panic(217, 20484980772, 0, 0);
v6 = t_2;
f__set_gpu_list(v0, v6, (((int64_t)((int64_t)v2)) | ((int64_t)((uint64_t)v3 << (32 & 63)))));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_3), 0)) tn_panic(217, 20484980774, 0, 0);
f__set_gpu_list(v0, t_3, v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_4), 0)) tn_panic(217, 20484980775, 0, 0);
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
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6) });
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
static inline S_vec3 f_shader_new_vec3_float(float v0) {
return ((S_vec3){ .f0 = v0, .f1 = v0, .f2 = v0 });
}
static inline int64_t f_shader_cvt_u32_float(float v0) {
int64_t t_1 = tn_f2i(v0);
return (t_1 & INT64_C(4294967295));
}
static inline S_vec3 f_shader_mul_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 * t_2), .f1 = (t_3 * t_4), .f2 = (t_5 * t_6) });
}
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline float f_shader_fn_sin_float(float v0) { return x_sinf(v0); }
static inline S_vec3 f_shader_fn_normalize_vec3(S_vec3 v0) {
float t_1 = f_shader_fn_length_vec3(v0);
S_vec3 t_2 = f_shader_mul_vec3_float(v0, ((1.0f) / t_1));
return t_2;
}
static inline float f_shader_fn_length_vec3(S_vec3 v0) {
float t_1 = f_shader_fn_dot_vec3_vec3(v0, v0);
float t_2 = sqrtf(t_1);
return t_2;
}
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return (((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6));
}
static inline S_vec3 f_shader_fn_min_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = tn_min_f32(t_1, t_2);
float t_4 = v0.f1;
float t_5 = v1.f1;
float t_6 = tn_min_f32(t_4, t_5);
float t_7 = v0.f2;
float t_8 = v1.f2;
float t_9 = tn_min_f32(t_7, t_8);
return ((S_vec3){ .f0 = t_3, .f1 = t_6, .f2 = t_9 });
}
static inline S_vec3 f_shader_fn_max_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = tn_max_f32(t_1, t_2);
float t_4 = v0.f1;
float t_5 = v1.f1;
float t_6 = tn_max_f32(t_4, t_5);
float t_7 = v0.f2;
float t_8 = v1.f2;
float t_9 = tn_max_f32(t_7, t_8);
return ((S_vec3){ .f0 = t_3, .f1 = t_6, .f2 = t_9 });
}
static inline float f_shader_fn_cos_float(float v0) { return x_cosf(v0); }
static inline tn_arr * f_shader_fill_vec4(int32_t v0, S_vec4 v1) { return tn_arr_fill(v0 > 0 ? v0 : 0, &v1, sizeof(S_vec4), 16777217); }
static inline tn_arr * f_shader_fill_vec3(int32_t v0, S_vec3 v1) { return tn_arr_fill(v0 > 0 ? v0 : 0, &v1, sizeof(S_vec3), 16777217); }
static inline int64_t f_shader_cvt_u32_int(int32_t v0) {
return (((int64_t)((int64_t)v0)) & INT64_C(4294967295));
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
static inline uint8_t f__owner_lambda_view_pictures(void * v0) {
void * t_1 = *(void * *)((char *)v0 + 8);
int64_t t_2 = ((int64_t (*)(void *, int32_t, int64_t, int64_t))*(void **)t_1)(t_1, 0, INT64_C(0), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f__owner_lambda_view_pictures_n(void * v0, int64_t v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
int64_t t_2 = ((int64_t (*)(void *, int32_t, int64_t, int64_t))*(void **)t_1)(t_1, 1, v1, INT64_C(0));
return (t_2 != INT64_C(0));
}
static void f__owner_lambda_view_pictures_n_2(void * v0, int64_t v1, int64_t v2) {
void * t_1 = *(void * *)((char *)v0 + 8);
f__tell_view_pictures(t_1, 2, v1, v2);
}
static void f__owner_lambda_view_pictures_n_3(void * v0, int64_t v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
f__tell_view_pictures(t_1, 3, v1, INT64_C(0));
}
static void f__owner_lambda_view_pictures_n_4(void * v0) {
void * t_1 = *(void * *)((char *)v0 + 8);
f__tell_view_pictures(t_1, 4, INT64_C(0), INT64_C(0));
}
static inline int64_t f__owner_lambda_view_pictures_n_5(void * v0) {
void * t_1 = *(void * *)((char *)v0 + 8);
int64_t t_2 = ((int64_t (*)(void *, int32_t, int64_t, int64_t))*(void **)t_1)(t_1, 5, INT64_C(0), INT64_C(0));
return t_2;
}
static void f__owner_lambda_view_pictures_n_6(void * v0) {
void * t_1 = *(void * *)((char *)v0 + 8);
f__tell_view_pictures(t_1, 6, INT64_C(0), INT64_C(0));
}
static void f__owner_lambda_view_pictures_n_7(void * v0, int64_t v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
f__tell_view_pictures(t_1, 7, v1, INT64_C(0));
}
static inline int64_t f_volume_many_fault_lambda_view_pictures(void * v0, int32_t v1, int64_t v2, int64_t v3) {
return INT64_C(0);
}
static inline double f_volume_many_fault_lambda_view_pictures_n(void * v0, int64_t v1) {
return (0.0);
}
static inline void * f_volume_many_fault_lambda_view_pictures_n_2(void * v0, int32_t v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
return t_1;
}
static inline double f_volume_draw_over_lambda_view_pictures(void * v0, int64_t v1) {
return (0.0);
}
static inline void * f_volume_draw_over_lambda_view_pictures_n(void * v0, int32_t v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
return t_1;
}
static inline double f_volume_drop_over_lambda_view_pictures(void * v0, int64_t v1) {
return (0.0);
}
static inline void * f_volume_drop_over_lambda_view_pictures_n(void * v0, int32_t v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
return t_1;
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
#ifndef FL_TYPE_fl_fn_int__bool
#define FL_TYPE_fl_fn_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__ptr
#define FL_TYPE_fl_fn_int__ptr
typedef struct { void * (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long__f64
#define FL_TYPE_fl_fn_long__f64
typedef struct { double (*fn)(void *ctx, int64_t); void *ctx; } fl_fn_long__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long__f64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_long_long__long
#define FL_TYPE_fl_fn_int_long_long__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, int64_t, int64_t); void *ctx; } fl_fn_int_long_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_long_long__long) == FL_ALIGNOF(void *));
#endif
bool nemi_fdg_volume_lamp_fits(fl_arr_f32 lamp);
bool nemi_fdg_volume_wish_fits(fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps);
bool nemi_fdg_volume_can_draw(void *door);
void nemi_fdg_volume_tint(fl_arr_f32 look, fl_arr_f32 by, fl_arr_f32 to);
fl_str nemi_fdg_volume_show_gas(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, fl_arr_f32 gas, int32_t cells, float seconds, fl_arr_int to);
fl_str nemi_fdg_volume_show_shapes(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, fl_arr_f32 gas, int32_t cells, fl_arr_f32 rf, fl_arr_u32 rw, float seconds, float level, fl_arr_int to);
fl_str nemi_fdg_volume_many_fault(void *door, fl_arr_long s, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, bool own_filters);
fl_str nemi_fdg_volume_show_many(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, fl_arr_f32 rows, fl_arr_f32 masks, fl_arr_u32 counts, fl_arr_f32 box, fl_arr_int to);
void nemi_fdg_volume_shut(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel);
fl_str nemi_fdg_volume_draw_over(void *door, fl_arr_long s, fl_fn_int_long_long__long ask, int32_t width, int32_t height, int32_t light, int32_t depth, fl_fn_int__bool show, fl_arr_int to);
void nemi_fdg_volume_drop_over(void *door, fl_arr_long s, fl_fn_int_long_long__long ask);
void nemi_fdg_volume_release_times(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, int64_t key);
bool nemi_fdg_volume_undoes(fl_arr_f32 a, fl_arr_f32 b, float slack);
static uint8_t fl_tramp_5159a156(void *self, int32_t b0) {
	bool r = ((bool (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (uint8_t)((r) != 0);
}
static void * fl_tramp_285edf99(void *self, int32_t b0) {
	void * r = ((void * (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (void *)(r);
}
static double fl_tramp_0d94df8e(void *self, int64_t b0) {
	double r = ((double (*)(void *, int64_t))((void **)self)[1])(((void **)self)[2], (int64_t)(b0));
	return (double)(r);
}
static int64_t fl_tramp_1499f454(void *self, int32_t b0, int64_t b1, int64_t b2) {
	int64_t r = ((int64_t (*)(void *, int32_t, int64_t, int64_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int64_t)(b1), (int64_t)(b2));
	return (int64_t)(r);
}
__attribute__((visibility("default"))) bool nemi_fdg_volume_lamp_fits(fl_arr_f32 fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_volume_lamp_fits(&s0);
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
		uint8_t x = f_volume_lamp_fits(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_volume_wish_fits(fl_arr_f32 fl_a0, fl_arr_u32 fl_a1, fl_arr_int fl_a2, int64_t fl_a3, double fl_a4, fl_arr_f32 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		double q4 = (double)(fl_a4);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		uint8_t x = f_volume_wish_fits(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_volume_can_draw(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		uint8_t x = f_volume_can_draw(q0);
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
__attribute__((visibility("default"))) void nemi_fdg_volume_tint(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		f_volume_tint(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_volume_show_gas(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, fl_arr_f64 fl_a3, fl_fn_int_long_long__long fl_a4, fl_fn_long__f64 fl_a5, fl_fn_int__ptr fl_a6, fl_arr_f32 fl_a7, fl_arr_u32 fl_a8, fl_arr_int fl_a9, int64_t fl_a10, double fl_a11, fl_arr_f32 fl_a12, fl_arr_f32 fl_a13, int32_t fl_a14, float fl_a15, fl_arr_int fl_a16) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q4 = tn_lib_closure((void *)fl_tramp_1499f454, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_0d94df8e, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp_285edf99, (void *)(fl_a6).fn, (fl_a6).ctx);
		int64_t q10 = (int64_t)(fl_a10);
		double q11 = (double)(fl_a11);
		int32_t q14 = (int32_t)(fl_a14);
		float q15 = (float)(fl_a15);
		int room = tn_lib_room(9);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(float));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(float));
		tn_arr * q16 = tn_lib_view_in(&room, (fl_a16).ptr, (fl_a16).len, sizeof(int32_t));
		tn_str * x = f_volume_show_gas(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_volume_show_shapes(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, fl_arr_f64 fl_a3, fl_fn_int_long_long__long fl_a4, fl_fn_long__f64 fl_a5, fl_fn_int__ptr fl_a6, fl_arr_f32 fl_a7, fl_arr_u32 fl_a8, fl_arr_int fl_a9, int64_t fl_a10, double fl_a11, fl_arr_f32 fl_a12, fl_arr_f32 fl_a13, int32_t fl_a14, fl_arr_f32 fl_a15, fl_arr_u32 fl_a16, float fl_a17, float fl_a18, fl_arr_int fl_a19) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q4 = tn_lib_closure((void *)fl_tramp_1499f454, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_0d94df8e, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp_285edf99, (void *)(fl_a6).fn, (fl_a6).ctx);
		int64_t q10 = (int64_t)(fl_a10);
		double q11 = (double)(fl_a11);
		int32_t q14 = (int32_t)(fl_a14);
		float q17 = (float)(fl_a17);
		float q18 = (float)(fl_a18);
		int room = tn_lib_room(11);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(float));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(float));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(float));
		tn_arr * q16 = tn_lib_view_in(&room, (fl_a16).ptr, (fl_a16).len, sizeof(uint32_t));
		tn_arr * q19 = tn_lib_view_in(&room, (fl_a19).ptr, (fl_a19).len, sizeof(int32_t));
		tn_str * x = f_volume_show_shapes(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18, q19);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_volume_many_fault(void *fl_a0, fl_arr_long fl_a1, fl_arr_f32 fl_a2, fl_arr_u32 fl_a3, fl_arr_int fl_a4, int64_t fl_a5, double fl_a6, fl_arr_f32 fl_a7, bool fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q5 = (int64_t)(fl_a5);
		double q6 = (double)(fl_a6);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int room = tn_lib_room(5);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		tn_str * x = f_volume_many_fault(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_volume_show_many(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, fl_arr_f64 fl_a3, fl_fn_int_long_long__long fl_a4, fl_fn_long__f64 fl_a5, fl_fn_int__ptr fl_a6, fl_arr_f32 fl_a7, fl_arr_u32 fl_a8, fl_arr_int fl_a9, int64_t fl_a10, double fl_a11, fl_arr_f32 fl_a12, fl_arr_f32 fl_a13, fl_arr_f32 fl_a14, fl_arr_u32 fl_a15, fl_arr_f32 fl_a16, fl_arr_int fl_a17) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q4 = tn_lib_closure((void *)fl_tramp_1499f454, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_0d94df8e, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp_285edf99, (void *)(fl_a6).fn, (fl_a6).ctx);
		int64_t q10 = (int64_t)(fl_a10);
		double q11 = (double)(fl_a11);
		int room = tn_lib_room(12);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(float));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(float));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(float));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(uint32_t));
		tn_arr * q16 = tn_lib_view_in(&room, (fl_a16).ptr, (fl_a16).len, sizeof(float));
		tn_arr * q17 = tn_lib_view_in(&room, (fl_a17).ptr, (fl_a17).len, sizeof(int32_t));
		tn_str * x = f_volume_show_many(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17);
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
__attribute__((visibility("default"))) void nemi_fdg_volume_shut(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, fl_arr_f64 fl_a3, fl_fn_int_long_long__long fl_a4, fl_fn_long__f64 fl_a5, fl_fn_int__ptr fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q4 = tn_lib_closure((void *)fl_tramp_1499f454, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_0d94df8e, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp_285edf99, (void *)(fl_a6).fn, (fl_a6).ctx);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		f_volume_shut(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_volume_draw_over(void *fl_a0, fl_arr_long fl_a1, fl_fn_int_long_long__long fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, fl_fn_int__bool fl_a7, fl_arr_int fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q2 = tn_lib_closure((void *)fl_tramp_1499f454, (void *)(fl_a2).fn, (fl_a2).ctx);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		void * q7 = tn_lib_closure((void *)fl_tramp_5159a156, (void *)(fl_a7).fn, (fl_a7).ctx);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(int32_t));
		tn_str * x = f_volume_draw_over(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) void nemi_fdg_volume_drop_over(void *fl_a0, fl_arr_long fl_a1, fl_fn_int_long_long__long fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q2 = tn_lib_closure((void *)fl_tramp_1499f454, (void *)(fl_a2).fn, (fl_a2).ctx);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_volume_drop_over(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_volume_release_times(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, fl_arr_f64 fl_a3, fl_fn_int_long_long__long fl_a4, fl_fn_long__f64 fl_a5, fl_fn_int__ptr fl_a6, int64_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q4 = tn_lib_closure((void *)fl_tramp_1499f454, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_0d94df8e, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp_285edf99, (void *)(fl_a6).fn, (fl_a6).ctx);
		int64_t q7 = (int64_t)(fl_a7);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		f_volume_release_times(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_volume_undoes(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, float fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_volume_undoes(&s0, &s1, (float)(fl_a2));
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
		float q2 = (float)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		uint8_t x = f_volume_undoes(q0, q1, q2);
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
