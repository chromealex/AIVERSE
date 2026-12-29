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
typedef struct S_road_shapes__Vec S_road_shapes__Vec;
typedef struct S_road_shapes__Shape S_road_shapes__Shape;
typedef struct S_model_draft_DraftVertex S_model_draft_DraftVertex;
typedef struct S_view_shore_mesh_ShoreThing S_view_shore_mesh_ShoreThing;
typedef struct S_view_shore_mesh_ShoreBank S_view_shore_mesh_ShoreBank;
typedef struct S_view_shore_mesh_ShoreSegment S_view_shore_mesh_ShoreSegment;
typedef struct S_view_shore_mesh_ShorePart S_view_shore_mesh_ShorePart;
typedef struct S_view_shore_mesh_ShorePlace S_view_shore_mesh_ShorePlace;
typedef struct S_view_shore_mesh_ShoreCorners S_view_shore_mesh_ShoreCorners;
typedef struct S_view_shore_mesh_ShoreTaker S_view_shore_mesh_ShoreTaker;
typedef struct S_view_shore_mesh_Shores S_view_shore_mesh_Shores;
typedef struct S_view_shore_mesh__Pile S_view_shore_mesh__Pile;
typedef struct S_view_shore_mesh__Ball S_view_shore_mesh__Ball;
typedef struct S_view_shore_mesh__Work S_view_shore_mesh__Work;
typedef struct S_view_shore_mesh__Uv S_view_shore_mesh__Uv;
typedef struct S_view_shore_mesh__Way S_view_shore_mesh__Way;
typedef struct S_view_shore_mesh__Cut S_view_shore_mesh__Cut;
typedef struct S_view_shore_mesh__Span S_view_shore_mesh__Span;
typedef struct S_view_shores2_ShorePoint S_view_shores2_ShorePoint;
typedef struct S_view_shores2_ShoreLook S_view_shores2_ShoreLook;
typedef struct S_view_shores2_ShoreMap S_view_shores2_ShoreMap;
typedef struct S_view_shores2_ShoreSpan S_view_shores2_ShoreSpan;
typedef struct S_view_shores2_ShoreTown S_view_shores2_ShoreTown;
typedef struct S_vec3 S_vec3;
typedef struct S_ivec4 S_ivec4;
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_road_shapes__Vec { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_road_shapes__Vec) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_road_shapes__Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_road_shapes__Vec, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_road_shapes__Vec, f2) == 8, "layout");
_Static_assert(sizeof(struct S_road_shapes__Vec) == 12, "layout");
#endif
struct S_ivec4 { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ivec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_ivec4) == 16, "layout");
#endif
struct S_model_draft_DraftVertex { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; int32_t f12; int32_t f13; int32_t f14; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_draft_DraftVertex) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f14) == 56, "layout");
_Static_assert(sizeof(struct S_model_draft_DraftVertex) == 60, "layout");
#endif
struct S_view_shore_mesh_ShoreThing { float f0; float f1; float f2; float f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_ShoreThing) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreThing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreThing, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreThing, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreThing, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreThing, f4) == 16, "layout");
_Static_assert(sizeof(struct S_view_shore_mesh_ShoreThing) == 20, "layout");
#endif
struct S_view_shore_mesh_ShoreBank { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; float f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_ShoreBank) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreBank, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreBank, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreBank, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreBank, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreBank, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreBank, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreBank, f6) == 24, "layout");
_Static_assert(sizeof(struct S_view_shore_mesh_ShoreBank) == 28, "layout");
#endif
struct S_view_shore_mesh_ShoreSegment { float f0; float f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_ShoreSegment) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreSegment, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreSegment, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreSegment, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreSegment, f3) == 12, "layout");
_Static_assert(sizeof(struct S_view_shore_mesh_ShoreSegment) == 16, "layout");
#endif
struct S_view_shore_mesh_ShorePart { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; float f7; float f8; float f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_ShorePart) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePart, f9) == 36, "layout");
_Static_assert(sizeof(struct S_view_shore_mesh_ShorePart) == 40, "layout");
#endif
struct S_view_shore_mesh_ShorePlace { int32_t f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_ShorePlace) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShorePlace, f12) == 48, "layout");
_Static_assert(sizeof(struct S_view_shore_mesh_ShorePlace) == 52, "layout");
#endif
struct S_view_shore_mesh_ShoreCorners { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_ShoreCorners) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f14) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f15) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreCorners, f16) == 64, "layout");
_Static_assert(sizeof(struct S_view_shore_mesh_ShoreCorners) == 68, "layout");
#endif
struct S_view_shore_mesh__Uv { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh__Uv) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Uv, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Uv, f1) == 4, "layout");
_Static_assert(sizeof(struct S_view_shore_mesh__Uv) == 8, "layout");
#endif
struct S_view_shores2_ShorePoint { float f0; float f1; float f2; float f3; float f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shores2_ShorePoint) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShorePoint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShorePoint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShorePoint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShorePoint, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShorePoint, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShorePoint, f5) == 20, "layout");
_Static_assert(sizeof(struct S_view_shores2_ShorePoint) == 24, "layout");
#endif
struct S_view_shores2_ShoreLook { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; int32_t f13; int32_t f14; int32_t f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; int32_t f20; uint8_t f12; uint8_t f21; uint8_t f22; uint8_t f23; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shores2_ShoreLook) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f13) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f14) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f15) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f16) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f17) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f18) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f19) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f20) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f12) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f21) == 81, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f22) == 82, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreLook, f23) == 83, "layout");
_Static_assert(sizeof(struct S_view_shores2_ShoreLook) == 84, "layout");
#endif
struct S_view_shores2_ShoreMap { int32_t f0; int32_t f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shores2_ShoreMap) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreMap, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreMap, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreMap, f2) == 8, "layout");
_Static_assert(sizeof(struct S_view_shores2_ShoreMap) == 12, "layout");
#endif
struct S_view_shores2_ShoreSpan { float f0; float f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shores2_ShoreSpan) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreSpan, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreSpan, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreSpan, f2) == 8, "layout");
_Static_assert(sizeof(struct S_view_shores2_ShoreSpan) == 12, "layout");
struct S_road_shapes__Shape { tn_arr * f1; float f0; };
_Static_assert((sizeof(struct S_road_shapes__Shape) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_road_shapes__Shape, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_road_shapes__Shape, f0) == 8, "layout");
#else
struct S_road_shapes__Shape { float f0; tn_arr * f1; };
#endif
struct S_view_shore_mesh_ShoreTaker { void * f0; void * f1; void * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_ShoreTaker) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreTaker, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreTaker, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_ShoreTaker, f2) == 16, "layout");
#endif
struct S_view_shore_mesh_Shores { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; void * f6; float f8; float f9; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh_Shores) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f9) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh_Shores, f7) == 64, "layout");
#endif
struct S_view_shore_mesh__Pile { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh__Pile) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Pile, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Pile, f1) == 8, "layout");
#endif
struct S_view_shore_mesh__Ball { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh__Ball) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Ball, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Ball, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Ball, f2) == 16, "layout");
struct S_view_shore_mesh__Work { S_view_shore_mesh_Shores * f0; tn_map * f3; tn_arr * f4; tn_arr * f5; S_view_shore_mesh__Pile * f6; int64_t f7; S_view_shore_mesh__Ball * f10; tn_arr * f11; float f1; float f2; int32_t f8; uint8_t f9; };
_Static_assert((sizeof(struct S_view_shore_mesh__Work) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f11) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f1) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f2) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f8) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Work, f9) == 76, "layout");
#else
struct S_view_shore_mesh__Work { int64_t f7; S_view_shore_mesh_Shores * f0; float f1; float f2; tn_map * f3; tn_arr * f4; tn_arr * f5; S_view_shore_mesh__Pile * f6; int32_t f8; S_view_shore_mesh__Ball * f10; tn_arr * f11; uint8_t f9; };
#endif
struct S_view_shore_mesh__Way { tn_arr * f0; int32_t f1; int32_t f2; float f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh__Way) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Way, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Way, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Way, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Way, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Way, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Way, f5) == 24, "layout");
#endif
struct S_view_shore_mesh__Cut { tn_arr * f0; tn_arr * f1; tn_arr * f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shore_mesh__Cut) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Cut, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Cut, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Cut, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Cut, f3) == 24, "layout");
struct S_view_shore_mesh__Span { S_view_shore_mesh__Way * f1; tn_arr * f8; S_view_shores2_ShoreLook f0; float f2; float f3; int32_t f4; int32_t f5; uint8_t f6; uint8_t f7; };
_Static_assert((sizeof(struct S_view_shore_mesh__Span) + 7) / 8 == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f8) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f2) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f3) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f4) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f5) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f6) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shore_mesh__Span, f7) == 117, "layout");
#else
struct S_view_shore_mesh__Span { S_view_shores2_ShoreLook f0; S_view_shore_mesh__Way * f1; float f2; float f3; int32_t f4; int32_t f5; tn_arr * f8; uint8_t f6; uint8_t f7; };
#endif
struct S_view_shores2_ShoreTown { tn_arr * f0; void * f1; S_view_shores2_ShoreMap f2; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_shores2_ShoreTown) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f3) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f4) == 53, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f5) == 54, "layout");
_Static_assert(__builtin_offsetof(struct S_view_shores2_ShoreTown, f6) == 55, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_round round
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
#define x_tanf tanf
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static inline S_view_shores2_ShoreMap f__map_view_shores(int32_t v0, int32_t v1, float v2);
static tn_arr * f_banks_view_shores(tn_arr * v0, uint8_t v1, int32_t v2, int32_t v3, float v4, tn_arr * v5);
static void f_wet_view_shores(tn_arr * v0, uint8_t v1, int32_t v2, int32_t v3, float v4, tn_arr * v5);
static void f_open_view_shores(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f_cliff_cells(tn_arr * v0, S_view_shores2_ShoreLook v1, int32_t v2, int32_t v3, float v4, float v5, int32_t v6, int32_t v7, float v8, tn_arr * v9);
static tn_arr * f_auto_shores(tn_arr * v0, void * v1, int32_t v2, int32_t v3, float v4, uint8_t v5, uint8_t v6, uint8_t v7, uint8_t v8, int32_t v9, int32_t v10, S_ivec4 v11, tn_arr * v12);
static inline float f_cliff(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3, float v4, float v5, uint8_t v6, uint8_t v7);
static inline float f_beach(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3);
static inline float f_footprint_view_shores(S_view_shores2_ShoreLook v0, float v1);
static inline int32_t f_material_view_shores(tn_str * v0);
static tn_arr * f_tile_view_shores(int32_t v0, int32_t v1);
static tn_arr * f_shore_mesh(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, void * v6, uint8_t v7, float v8, float v9, void * v10, void * v11, void * v12);
static inline double f_round(double v0);
static inline float f_sinf_math(float v0);
static inline float f_tanf(float v0);
static inline S_road_shapes__Vec f__vec_road_shapes(float v0, float v1, float v2);
static void f__triangle_road_shapes(S_road_shapes__Shape * v0, int32_t v1, S_road_shapes__Vec v2, S_road_shapes__Vec v3, S_road_shapes__Vec v4);
static void f__quad_road_shapes(S_road_shapes__Shape * v0, int32_t v1, S_road_shapes__Vec v2, S_road_shapes__Vec v3, S_road_shapes__Vec v4, S_road_shapes__Vec v5);
static void f__box_road_shapes(S_road_shapes__Shape * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, float v7);
static void f__post_road_shapes(S_road_shapes__Shape * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7, uint8_t v8);
static void f__ball_road_shapes(S_road_shapes__Shape * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7, int32_t v8);
static tn_arr * f_shape_road_shapes(tn_str * v0, float v1);
static void f__stop_sign(S_road_shapes__Shape * v0);
static void f__shelter(S_road_shapes__Shape * v0);
static inline S_vec3 f_place_model_draft(S_model_draft_DraftVertex v0);
static inline S_vec3 f_normal_model_draft(S_model_draft_DraftVertex v0);
static void f_set_normal(tn_arr * v0, int32_t v1, S_vec3 v2);
static inline S_vec3 f_unit_model_draft(S_vec3 v0);
static void f_tangents(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline int32_t f_material_view_shore_mesh(tn_str * v0);
static S_view_shore_mesh__Pile * f__pile(void);
static inline int32_t f__slot_view_shore_mesh(int32_t v0);
static inline int32_t f__piece_view_shore_mesh(S_view_shore_mesh__Work * v0, float v1, float v2);
static inline int32_t f__byte_view_shore_mesh(float v0);
static inline int32_t f__rgb_view_shore_mesh(float v0, float v1, float v2);
static inline float f__corner_view_shore_mesh(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static inline float f__noise_view_shore_mesh(float v0, float v1, float v2, int32_t v3);
static inline float f__level_view_shore_mesh(int32_t v0, int32_t v1, int32_t v2, int32_t v3, float v4, float v5, uint8_t v6);
static inline int32_t f__tint_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, S_vec3 v2);
static void f__put_view_shore_mesh(S_view_shore_mesh__Pile * v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5);
static void f__six_view_shore_mesh(S_view_shore_mesh__Pile * v0, int32_t v1);
static inline S_vec3 f__front(S_vec3 v0, S_vec3 v1, S_vec3 v2, S_vec3 v3);
static void f__quad_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, int32_t v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, S_vec3 v6, S_view_shore_mesh__Uv v7, S_view_shore_mesh__Uv v8, S_view_shore_mesh__Uv v9, S_view_shore_mesh__Uv v10);
static inline S_view_shore_mesh__Uv f__uv_view_shore_mesh(float v0, float v1);
static void f__box_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, int32_t v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, float v6, float v7, float v8);
static tn_arr * f__faces_view_shore_mesh(void);
static inline int32_t f__middle_view_shore_mesh(S_view_shore_mesh__Ball * v0, tn_map * v1, int32_t v2, int32_t v3);
static S_view_shore_mesh__Ball * f__ball_view_shore_mesh(void);
static void f__stone_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, S_vec3 v2, float v3, float v4, float v5, float v6, int32_t v7);
static inline S_view_shores2_ShorePoint f__spot_view_shore_mesh(S_view_shore_mesh__Way * v0, float v1);
static inline S_view_shores2_ShorePoint f__near_view_shore_mesh(S_view_shore_mesh__Way * v0, float v1);
static tn_arr * f__stations_view_shore_mesh(S_view_shore_mesh__Way * v0, float v1, float v2);
static inline S_vec3 f__at_view_shore_mesh(S_view_shores2_ShorePoint v0, float v1, float v2);
static inline S_vec3 f__along_view_shore_mesh(S_view_shores2_ShorePoint v0);
static inline S_vec3 f__inland(S_view_shores2_ShorePoint v0);
static inline float f__ground_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, float v2);
static inline float f__land_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1);
static S_view_shore_mesh__Cut * f__cut_view_shore_mesh(void);
static void f__add_view_shore_mesh(S_view_shore_mesh__Cut * v0, float v1, float v2, int32_t v3);
static inline float f__coping(S_view_shore_mesh__Work * v0, S_view_shores2_ShoreLook v1, float v2);
static void f__quay(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Cut * v1, S_view_shores2_ShoreLook v2, S_view_shores2_ShorePoint v3);
static void f__cliff_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Cut * v1, S_view_shores2_ShoreLook v2, S_view_shore_mesh__Way * v3, S_view_shores2_ShorePoint v4, float v5, float v6, uint8_t v7, uint8_t v8);
static inline float f__over_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, float v2);
static void f__beach(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Cut * v1, S_view_shores2_ShoreLook v2, S_view_shore_mesh__Way * v3, S_view_shores2_ShorePoint v4);
static void f__loft(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, S_view_shore_mesh__Cut * v2, S_view_shores2_ShorePoint v3, S_view_shore_mesh__Cut * v4);
static void f__close_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, S_view_shore_mesh__Cut * v2, uint8_t v3);
static void f__foam_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, S_view_shores2_ShorePoint v2, float v3, float v4, float v5);
static void f__section_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1, S_view_shores2_ShorePoint v2, S_view_shore_mesh__Cut * v3);
static inline uint8_t f__by_stairs(S_view_shore_mesh__Span * v0, float v1, float v2);
static void f__rail(S_view_shore_mesh__Work * v0, S_view_shores2_ShoreLook v1, S_view_shores2_ShorePoint v2, S_view_shores2_ShorePoint v3, float v4);
static inline uint8_t f__other_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, uint8_t v2);
static void f__span_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1);
static void f__on_quay(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1, S_view_shores2_ShorePoint v2);
static void f__rubble(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1);
static void f__things_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1);
static void f__thing_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, tn_str * v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, float v6);
static void f__umbrella(S_view_shore_mesh__Work * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, float v4);
static void f__tower_view_shore_mesh(S_view_shore_mesh__Work * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3);
static void f__shape_view_shore_mesh(S_view_shore_mesh__Work * v0, tn_arr * v1, S_view_shore_mesh_ShorePlace v2);
static inline int64_t f__step_view_shore_mesh(float v0);
static void f__smooth_view_shore_mesh(tn_arr * v0);
static void f__give_view_shore_mesh(S_view_shore_mesh__Pile * v0, int32_t v1, int32_t v2, tn_arr * v3, S_view_shore_mesh_ShoreTaker * v4);
static tn_arr * f_build_view_shore_mesh(S_view_shore_mesh_Shores * v0, S_view_shore_mesh_ShoreTaker * v1);
static inline float f__cloud_view_shore_mesh(float v0, float v1, int32_t v2, int32_t v3);
static tn_arr * f_tile_view_shore_mesh(int32_t v0, int32_t v1);
static inline S_vec3 f__blocks_view_shore_mesh(float v0, float v1);
static inline S_vec3 f__cracks(float v0, float v1);
static inline S_vec3 f__grains_view_shore_mesh(float v0, float v1, int32_t v2, int32_t v3);
static inline float f_far_view_shores(float v0, float v1);
static inline float f_limit_view_shores(float v0, float v1, float v2);
static inline int32_t f_whole_view_shores(float v0);
static inline int32_t f__up_view_shores(float v0);
static inline float f_wave(float v0, int32_t v1);
static inline float f_cliff_height(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3, float v4, float v5, uint8_t v6, uint8_t v7);
static inline float f_beach_width(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3);
static inline float f_footprint_view_shores_n(S_view_shores2_ShoreLook v0, float v1);
static inline float f__tan(float v0);
static inline float f__bend_view_shores(float v0, float v1, float v2, float v3, float v4);
static tn_arr * f__line_view_shores(tn_arr * v0);
static void f__bank_view_shores(tn_arr * v0, uint8_t v1, int32_t v2, S_view_shores2_ShoreMap v3, tn_arr * v4, tn_arr * v5, int32_t v6);
static tn_arr * f_banks_view_shores_n(tn_arr * v0, uint8_t v1, S_view_shores2_ShoreMap v2, tn_arr * v3);
static void f__wet_sea(tn_arr * v0, uint8_t v1, S_view_shores2_ShoreMap v2, tn_arr * v3);
static void f_wet_view_shores_n(tn_arr * v0, uint8_t v1, S_view_shores2_ShoreMap v2, tn_arr * v3);
static void f_open_view_shores_n(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline uint8_t f__under_view_shores(S_view_shores2_ShorePoint v0, float v1, tn_arr * v2, int32_t v3, int32_t v4);
static void f_under_cliff(tn_arr * v0, S_view_shores2_ShoreLook v1, int32_t v2, int32_t v3, float v4, float v5, S_view_shores2_ShoreMap v6, tn_arr * v7);
static inline int32_t f_part_view_shores(tn_arr * v0, float v1);
static inline uint8_t f__town_view_shores(S_view_shores2_ShoreTown * v0, S_view_shores2_ShorePoint v1);
static inline int32_t f__place_view_shores(S_view_shores2_ShoreTown * v0, float v1, float v2);
static void f__add_view_shores(tn_arr * v0, int32_t v1, float v2, float v3);
static void f__without_view_shores(tn_arr * v0, int32_t v1);
static void f__merge_view_shores(tn_arr * v0);
static tn_arr * f_shores(S_view_shores2_ShoreTown * v0, tn_arr * v1);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static inline float f_chance_tile_noise(int32_t v0, int32_t v1, int32_t v2);
static inline float f_noise_tile_noise(float v0, float v1, int32_t v2, int32_t v3);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_new_vec3_float(float v0);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline float f_shader_fn_length_vec3(S_vec3 v0);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_fn_min_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_fn_max_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_fn_cross_vec3_vec3(S_vec3 v0, S_vec3 v1);
static tn_arr * f_shader_fill_vec3(int32_t v0, S_vec3 v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
struct c_mesh_reduce_649 { int64_t a_333; S_view_shore_mesh__Pile * *o_333; };
static void w_mesh_reduce_607(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_649 *c = c_;
int64_t a_333 = c->a_333; S_view_shore_mesh__Pile * *o_333 = c->o_333;
int32_t v6;
for (int64_t i_333 = lo; i_333 < hi; i_333++) {
v6 = a_333 + i_333;
S_view_shore_mesh__Pile * t_334 = f__pile();
o_333[i_333] = t_334;
}
}
static inline S_view_shores2_ShoreMap f__map_view_shores(int32_t v0, int32_t v1, float v2) {
return ((S_view_shores2_ShoreMap){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static tn_arr * f_banks_view_shores(tn_arr * v0, uint8_t v1, int32_t v2, int32_t v3, float v4, tn_arr * v5) {
S_view_shores2_ShoreMap t_1 = f__map_view_shores(v2, v3, v4);
tn_arr * t_2 = f_banks_view_shores_n(v0, v1, t_1, v5);
return t_2;
}
static void f_wet_view_shores(tn_arr * v0, uint8_t v1, int32_t v2, int32_t v3, float v4, tn_arr * v5) {
S_view_shores2_ShoreMap t_1 = f__map_view_shores(v2, v3, v4);
f_wet_view_shores_n(v0, v1, t_1, v5);
}
static void f_open_view_shores(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
f_open_view_shores_n(v0, v1, v2, v3);
}
static void f_cliff_cells(tn_arr * v0, S_view_shores2_ShoreLook v1, int32_t v2, int32_t v3, float v4, float v5, int32_t v6, int32_t v7, float v8, tn_arr * v9) {
S_view_shores2_ShoreMap t_1 = f__map_view_shores(v6, v7, v8);
f_under_cliff(v0, v1, v2, v3, v4, v5, t_1, v9);
}
static tn_arr * f_auto_shores(tn_arr * v0, void * v1, int32_t v2, int32_t v3, float v4, uint8_t v5, uint8_t v6, uint8_t v7, uint8_t v8, int32_t v9, int32_t v10, S_ivec4 v11, tn_arr * v12) {
S_view_shores2_ShoreMap t_1 = f__map_view_shores(v2, v3, v4);
int32_t t_2 = v11.f0;
int32_t t_3 = v11.f1;
int32_t t_4 = v11.f2;
int32_t t_5 = v11.f3;
S_view_shores2_ShoreTown * t_6 = tn_alloc(sizeof(S_view_shores2_ShoreTown));
t_6->f0 = v0;
t_6->f1 = v1;
t_6->f2 = t_1;
t_6->f3 = v5;
t_6->f4 = v6;
t_6->f5 = v7;
t_6->f6 = v8;
t_6->f7 = v9;
t_6->f8 = v10;
t_6->f9 = t_2;
t_6->f10 = t_3;
t_6->f11 = t_4;
t_6->f12 = t_5;
tn_arr * t_7 = f_shores(t_6, v12);
return t_7;
}
static inline float f_cliff(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3, float v4, float v5, uint8_t v6, uint8_t v7) {
float t_1 = f_cliff_height(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static inline float f_beach(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3) {
float t_1 = f_beach_width(v0, v1, v2, v3);
return t_1;
}
static inline float f_footprint_view_shores(S_view_shores2_ShoreLook v0, float v1) {
float t_1 = f_footprint_view_shores_n(v0, v1);
return t_1;
}
static inline int32_t f_material_view_shores(tn_str * v0) {
int32_t t_1 = f_material_view_shore_mesh(v0);
return t_1;
}
static tn_arr * f_tile_view_shores(int32_t v0, int32_t v1) {
tn_arr * t_1 = f_tile_view_shore_mesh(v0, v1);
return t_1;
}
static tn_arr * f_shore_mesh(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, void * v6, uint8_t v7, float v8, float v9, void * v10, void * v11, void * v12) {
S_view_shore_mesh_Shores * t_1 = tn_alloc(sizeof(S_view_shore_mesh_Shores));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
t_1->f4 = v4;
t_1->f5 = v5;
t_1->f6 = v6;
t_1->f7 = v7;
t_1->f8 = v8;
t_1->f9 = v9;
S_view_shore_mesh_ShoreTaker * t_2 = tn_alloc(sizeof(S_view_shore_mesh_ShoreTaker));
t_2->f0 = v10;
t_2->f1 = v11;
t_2->f2 = v12;
tn_arr * t_3 = f_build_view_shore_mesh(t_1, t_2);
return t_3;
}
static inline double f_round(double v0) { return x_round(v0); }
static inline float f_sinf_math(float v0) { return x_sinf(v0); }
static inline float f_tanf(float v0) { return x_tanf(v0); }
static inline S_road_shapes__Vec f__vec_road_shapes(float v0, float v1, float v2) {
return ((S_road_shapes__Vec){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static void f__triangle_road_shapes(S_road_shapes__Shape * v0, int32_t v1, S_road_shapes__Vec v2, S_road_shapes__Vec v3, S_road_shapes__Vec v4) {
S_road_shapes__Vec v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
((float *)t_1->p)[t_1->len++] = ((float)v1);
tn_arr * t_2 = tn_arr_new(3, sizeof(S_road_shapes__Vec), 121869697059);
((S_road_shapes__Vec *)t_2->p)[0] = v2;
((S_road_shapes__Vec *)t_2->p)[1] = v3;
((S_road_shapes__Vec *)t_2->p)[2] = v4;
tn_arr * t_3 = t_2;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { 
v5 = ((S_road_shapes__Vec *)t_3->p)[it_3];
tn_arr * t_4 = v0->f1;
float t_5 = v5.f0;
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
((float *)t_4->p)[t_4->len++] = t_5;
tn_arr * t_6 = v0->f1;
float t_7 = v5.f1;
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
((float *)t_6->p)[t_6->len++] = t_7;
tn_arr * t_8 = v0->f1;
float t_9 = v5.f2;
if (__builtin_expect(t_8->len == t_8->cap, 0)) tn_grow_in(t_8, 4, ks);
((float *)t_8->p)[t_8->len++] = t_9;
}


}
static void f__quad_road_shapes(S_road_shapes__Shape * v0, int32_t v1, S_road_shapes__Vec v2, S_road_shapes__Vec v3, S_road_shapes__Vec v4, S_road_shapes__Vec v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__triangle_road_shapes(v0, v1, v2, v3, v4);
tn_ks = ks; tn_ksd = 0;
f__triangle_road_shapes(v0, v1, v2, v4, v5);
}
static void f__box_road_shapes(S_road_shapes__Shape * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, float v7) {
S_road_shapes__Vec v8;
S_road_shapes__Vec v9;
tn_arr * v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f0;
float t_2 = v0->f0;
float t_3 = v0->f0;
S_road_shapes__Vec t_4 = f__vec_road_shapes((v2 * t_1), (v3 * t_2), (v4 * t_3));
v8 = t_4;
float t_5 = v0->f0;
float t_6 = v0->f0;
float t_7 = v0->f0;
S_road_shapes__Vec t_8 = f__vec_road_shapes((v5 * t_5), (v6 * t_6), (v7 * t_7));
v9 = t_8;
float t_9 = v9.f0;
float t_10 = v8.f1;
float t_11 = v8.f2;
S_road_shapes__Vec t_12 = f__vec_road_shapes(t_9, t_10, t_11);
float t_13 = v9.f0;
float t_14 = v9.f1;
float t_15 = v8.f2;
S_road_shapes__Vec t_16 = f__vec_road_shapes(t_13, t_14, t_15);
float t_17 = v8.f0;
float t_18 = v9.f1;
float t_19 = v8.f2;
S_road_shapes__Vec t_20 = f__vec_road_shapes(t_17, t_18, t_19);
float t_21 = v8.f0;
float t_22 = v8.f1;
float t_23 = v9.f2;
S_road_shapes__Vec t_24 = f__vec_road_shapes(t_21, t_22, t_23);
float t_25 = v9.f0;
float t_26 = v8.f1;
float t_27 = v9.f2;
S_road_shapes__Vec t_28 = f__vec_road_shapes(t_25, t_26, t_27);
float t_29 = v8.f0;
float t_30 = v9.f1;
float t_31 = v9.f2;
S_road_shapes__Vec t_32 = f__vec_road_shapes(t_29, t_30, t_31);
tn_arr * t_33 = tn_arr_new(8, sizeof(S_road_shapes__Vec), 121869697074);
((S_road_shapes__Vec *)t_33->p)[0] = v8;
((S_road_shapes__Vec *)t_33->p)[1] = t_12;
((S_road_shapes__Vec *)t_33->p)[2] = t_16;
((S_road_shapes__Vec *)t_33->p)[3] = t_20;
((S_road_shapes__Vec *)t_33->p)[4] = t_24;
((S_road_shapes__Vec *)t_33->p)[5] = t_28;
((S_road_shapes__Vec *)t_33->p)[6] = v9;
((S_road_shapes__Vec *)t_33->p)[7] = t_32;
v10 = t_33;
int64_t t_34 = (int64_t)4;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697078, t_34, v10->len);
S_road_shapes__Vec t_35 = ((S_road_shapes__Vec *)v10->p)[t_34];
int64_t t_36 = (int64_t)5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697078, t_36, v10->len);
S_road_shapes__Vec t_37 = ((S_road_shapes__Vec *)v10->p)[t_36];
int64_t t_38 = (int64_t)6;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697078, t_38, v10->len);
S_road_shapes__Vec t_39 = ((S_road_shapes__Vec *)v10->p)[t_38];
int64_t t_40 = (int64_t)7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697078, t_40, v10->len);
S_road_shapes__Vec t_41 = ((S_road_shapes__Vec *)v10->p)[t_40];
tn_ks = ks; tn_ksd = 0;
f__quad_road_shapes(v0, v1, t_35, t_37, t_39, t_41);
int64_t t_42 = (int64_t)1;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697079, t_42, v10->len);
S_road_shapes__Vec t_43 = ((S_road_shapes__Vec *)v10->p)[t_42];
int64_t t_44 = (int64_t)0;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697079, t_44, v10->len);
S_road_shapes__Vec t_45 = ((S_road_shapes__Vec *)v10->p)[t_44];
int64_t t_46 = (int64_t)3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697079, t_46, v10->len);
S_road_shapes__Vec t_47 = ((S_road_shapes__Vec *)v10->p)[t_46];
int64_t t_48 = (int64_t)2;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697079, t_48, v10->len);
S_road_shapes__Vec t_49 = ((S_road_shapes__Vec *)v10->p)[t_48];
tn_ks = ks; tn_ksd = 0;
f__quad_road_shapes(v0, v1, t_43, t_45, t_47, t_49);
int64_t t_50 = (int64_t)5;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697080, t_50, v10->len);
S_road_shapes__Vec t_51 = ((S_road_shapes__Vec *)v10->p)[t_50];
int64_t t_52 = (int64_t)1;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697080, t_52, v10->len);
S_road_shapes__Vec t_53 = ((S_road_shapes__Vec *)v10->p)[t_52];
int64_t t_54 = (int64_t)2;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697080, t_54, v10->len);
S_road_shapes__Vec t_55 = ((S_road_shapes__Vec *)v10->p)[t_54];
int64_t t_56 = (int64_t)6;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697080, t_56, v10->len);
S_road_shapes__Vec t_57 = ((S_road_shapes__Vec *)v10->p)[t_56];
tn_ks = ks; tn_ksd = 0;
f__quad_road_shapes(v0, v1, t_51, t_53, t_55, t_57);
int64_t t_58 = (int64_t)0;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697081, t_58, v10->len);
S_road_shapes__Vec t_59 = ((S_road_shapes__Vec *)v10->p)[t_58];
int64_t t_60 = (int64_t)4;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697081, t_60, v10->len);
S_road_shapes__Vec t_61 = ((S_road_shapes__Vec *)v10->p)[t_60];
int64_t t_62 = (int64_t)7;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697081, t_62, v10->len);
S_road_shapes__Vec t_63 = ((S_road_shapes__Vec *)v10->p)[t_62];
int64_t t_64 = (int64_t)3;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697081, t_64, v10->len);
S_road_shapes__Vec t_65 = ((S_road_shapes__Vec *)v10->p)[t_64];
tn_ks = ks; tn_ksd = 0;
f__quad_road_shapes(v0, v1, t_59, t_61, t_63, t_65);
int64_t t_66 = (int64_t)3;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697082, t_66, v10->len);
S_road_shapes__Vec t_67 = ((S_road_shapes__Vec *)v10->p)[t_66];
int64_t t_68 = (int64_t)7;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697082, t_68, v10->len);
S_road_shapes__Vec t_69 = ((S_road_shapes__Vec *)v10->p)[t_68];
int64_t t_70 = (int64_t)6;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697082, t_70, v10->len);
S_road_shapes__Vec t_71 = ((S_road_shapes__Vec *)v10->p)[t_70];
int64_t t_72 = (int64_t)2;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697082, t_72, v10->len);
S_road_shapes__Vec t_73 = ((S_road_shapes__Vec *)v10->p)[t_72];
tn_ks = ks; tn_ksd = 0;
f__quad_road_shapes(v0, v1, t_67, t_69, t_71, t_73);
int64_t t_74 = (int64_t)0;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697083, t_74, v10->len);
S_road_shapes__Vec t_75 = ((S_road_shapes__Vec *)v10->p)[t_74];
int64_t t_76 = (int64_t)1;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697083, t_76, v10->len);
S_road_shapes__Vec t_77 = ((S_road_shapes__Vec *)v10->p)[t_76];
int64_t t_78 = (int64_t)5;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697083, t_78, v10->len);
S_road_shapes__Vec t_79 = ((S_road_shapes__Vec *)v10->p)[t_78];
int64_t t_80 = (int64_t)4;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v10->len, 0)) tn_panic(1, 121869697083, t_80, v10->len);
S_road_shapes__Vec t_81 = ((S_road_shapes__Vec *)v10->p)[t_80];
tn_ks = ks; tn_ksd = 0;
f__quad_road_shapes(v0, v1, t_75, t_77, t_79, t_81);
}
static void f__post_road_shapes(S_road_shapes__Shape * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7, uint8_t v8) {
S_road_shapes__Vec v9;
int32_t v10;
float v11;
float v12;
S_road_shapes__Vec v13;
S_road_shapes__Vec v14;
S_road_shapes__Vec v15;
S_road_shapes__Vec v16;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f0;
float t_2 = v0->f0;
float t_3 = v0->f0;
S_road_shapes__Vec t_4 = f__vec_road_shapes((v2 * t_1), (v6 * t_2), (v3 * t_3));
v9 = t_4;
int32_t t_5 = v7;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v10 = 0; v10 < t_5; v10++) { tn_release(m_6); tn_del_round(dr_7);
v11 = (((6.2831855f) * ((float)v10)) / ((float)v7));
v12 = (((6.2831855f) * ((float)(v10 + 1))) / ((float)v7));
float t_8 = v9.f0;
float t_9 = v0->f0;
float t_10 = v9.f1;
float t_11 = v9.f2;
float t_12 = v0->f0;
S_road_shapes__Vec t_13 = f__vec_road_shapes((t_8 + ((f_cos2f(v11)) * (v5 * t_9))), t_10, (t_11 + ((f_sin2f(v11)) * (v5 * t_12))));
v13 = t_13;
float t_14 = v9.f0;
float t_15 = v0->f0;
float t_16 = v9.f1;
float t_17 = v9.f2;
float t_18 = v0->f0;
S_road_shapes__Vec t_19 = f__vec_road_shapes((t_14 + ((f_cos2f(v12)) * (v5 * t_15))), t_16, (t_17 + ((f_sin2f(v12)) * (v5 * t_18))));
v14 = t_19;
float t_20 = v9.f0;
float t_21 = v0->f0;
float t_22 = v9.f2;
float t_23 = v0->f0;
S_road_shapes__Vec t_24 = f__vec_road_shapes((t_20 + ((f_cos2f(v11)) * (v4 * t_21))), (0.0f), (t_22 + ((f_sin2f(v11)) * (v4 * t_23))));
v15 = t_24;
float t_25 = v9.f0;
float t_26 = v0->f0;
float t_27 = v9.f2;
float t_28 = v0->f0;
S_road_shapes__Vec t_29 = f__vec_road_shapes((t_25 + ((f_cos2f(v12)) * (v4 * t_26))), (0.0f), (t_27 + ((f_sin2f(v12)) * (v4 * t_28))));
v16 = t_29;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_road_shapes(v0, v1, v16, v15, v13, v14);
if (v8) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle_road_shapes(v0, v1, v9, v14, v13);
}
}
tn_release(m_6); tn_del_round(dr_7);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
}
static void f__ball_road_shapes(S_road_shapes__Shape * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7, int32_t v8) {
tn_arr * v9;
int32_t v10;
float v11;
int32_t v12;
float v13;
float v14;
float v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_road_shapes__Vec), 121869697105);
v9 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_2), 0)) tn_panic(217, 121869697106, 0, 0);
int32_t t_3 = t_2;
{
for (v10 = 0; v10 < t_3; v10++) { 
v11 = (((3.1415927f) * ((float)v10)) / ((float)v7));
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_4), 0)) tn_panic(217, 121869697108, 0, 0);
int32_t t_5 = t_4;
{
for (v12 = 0; v12 < t_5; v12++) { 
v13 = (((6.2831855f) * ((float)v12)) / ((float)v8));
float t_6 = v0->f0;
float t_7 = v0->f0;
v14 = ((v2 * t_6) + (((f_sin2f(v11)) * (f_cos2f(v13))) * (v5 * t_7)));
float t_8 = v0->f0;
float t_9 = v0->f0;
v15 = ((v4 * t_8) + (((f_sin2f(v11)) * (f_sin2f(v13))) * (v5 * t_9)));
float t_10 = v0->f0;
float t_11 = v0->f0;
S_road_shapes__Vec t_12 = f__vec_road_shapes(v14, ((v3 * t_10) + ((f_cos2f(v11)) * (v6 * t_11))), v15);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, sizeof(S_road_shapes__Vec));
((S_road_shapes__Vec *)v9->p)[v9->len++] = t_12;
}

}

}

}

int32_t t_13 = v7;
tn_side sv0; tn_side_enter(&sv0);
char *m_14 = tn_mark();
int64_t dr_15 = tn_del_in();
{
for (v16 = 0; v16 < t_13; v16++) { tn_release(m_14); tn_del_round(dr_15);
int32_t t_16 = v8;
tn_side sv1; tn_side_enter(&sv1);
char *m_17 = tn_mark();
int64_t dr_18 = tn_del_in();
{
for (v17 = 0; v17 < t_16; v17++) { tn_release(m_17); tn_del_round(dr_18);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_19), 0)) tn_panic(217, 121869697117, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v16, t_19, &t_20), 0)) tn_panic(217, 121869697117, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, v17, &t_21), 0)) tn_panic(217, 121869697117, 0, 0);
v18 = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v18, v8, &t_22), 0)) tn_panic(217, 121869697118, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 1, &t_23), 0)) tn_panic(217, 121869697118, 0, 0);
v19 = t_23;
if ((v16 > 0)) {
int64_t t_24 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v9->len, 0)) tn_panic(1, 121869697119, t_24, v9->len);
S_road_shapes__Vec t_25 = ((S_road_shapes__Vec *)v9->p)[t_24];
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_26), 0)) tn_panic(217, 121869697119, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v9->len, 0)) tn_panic(1, 121869697119, t_27, v9->len);
S_road_shapes__Vec t_28 = ((S_road_shapes__Vec *)v9->p)[t_27];
int64_t t_29 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v9->len, 0)) tn_panic(1, 121869697119, t_29, v9->len);
S_road_shapes__Vec t_30 = ((S_road_shapes__Vec *)v9->p)[t_29];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle_road_shapes(v0, v1, t_25, t_28, t_30);
}
if (((v16 + 1) < v7)) {
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_31), 0)) tn_panic(217, 121869697120, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v9->len, 0)) tn_panic(1, 121869697120, t_32, v9->len);
S_road_shapes__Vec t_33 = ((S_road_shapes__Vec *)v9->p)[t_32];
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v19, 1, &t_34), 0)) tn_panic(217, 121869697120, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v9->len, 0)) tn_panic(1, 121869697120, t_35, v9->len);
S_road_shapes__Vec t_36 = ((S_road_shapes__Vec *)v9->p)[t_35];
int64_t t_37 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v9->len, 0)) tn_panic(1, 121869697120, t_37, v9->len);
S_road_shapes__Vec t_38 = ((S_road_shapes__Vec *)v9->p)[t_37];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle_road_shapes(v0, v1, t_33, t_36, t_38);
}
}
tn_release(m_17); tn_del_round(dr_18);
}
tn_side_exit(&sv1); tn_del_out(dr_18);
}
tn_release(m_14); tn_del_round(dr_15);
}
tn_side_exit(&sv0); tn_del_out(dr_15);
}
static tn_arr * f_shape_road_shapes(tn_str * v0, float v1) {
S_road_shapes__Shape * v2;
float v3;
int32_t v4;
int32_t v5;
tn_arr * t_1 = tn_arr_new(0, 4, 121869697127);
S_road_shapes__Shape * t_2 = tn_alloc(sizeof(S_road_shapes__Shape));
t_2->f0 = v1;
t_2->f1 = t_1;
v2 = t_2;
tn_str * t_3 = v0;
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 108,97,109,112,0 } };
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 116,114,101,101,0 } };
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 116,114,101,101,95,112,105,116,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 98,117,115,104,0 } };
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 102,108,111,119,101,114,98,101,100,0 } };
static const struct { int32_t len; char d[8]; } s_9 = { 7, { 98,111,108,108,97,114,100,0 } };
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 112,111,108,101,0 } };
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 98,101,110,99,104,0 } };
static const struct { int32_t len; char d[10]; } s_12 = { 9, { 115,116,111,112,95,115,105,103,110,0 } };
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 115,104,101,108,116,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 115,105,103,110,0 } };
if (tn_streq(t_3, ((tn_str *)&s_4))) {
f__post_road_shapes(v2, 10, (0.0f), (0.0f), (0.11f), (0.07f), (8.0f), 8, 0);
f__box_road_shapes(v2, 10, (-0.05f), (7.7f), (-1.6f), (0.05f), (7.85f), (0.0f));
f__box_road_shapes(v2, 18, (-0.18f), (7.55f), (-1.9f), (0.18f), (7.75f), (-1.2f));
f__box_road_shapes(v2, 14, (-0.14f), (7.5f), (-1.85f), (0.14f), (7.56f), (-1.25f));
f__post_road_shapes(v2, 18, (0.0f), (0.0f), (0.2f), (0.16f), (0.6f), 8, 1);
} else
if (tn_streq(t_3, ((tn_str *)&s_5))) {
f__post_road_shapes(v2, 13, (0.0f), (0.0f), (0.18f), (0.12f), (3.2f), 7, 0);
f__ball_road_shapes(v2, 12, (0.0f), (4.4f), (0.0f), (2.0f), (1.9f), 5, 9);
f__ball_road_shapes(v2, 12, (0.6f), (5.6f), (0.3f), (1.3f), (1.2f), 4, 8);
} else
if (tn_streq(t_3, ((tn_str *)&s_6))) {
v3 = ((0.9f) - (0.14f));
f__box_road_shapes(v2, 7, (-0.9f), (0.0f), (-0.9f), (0.9f), (0.1f), (- v3));
f__box_road_shapes(v2, 7, (-0.9f), (0.0f), v3, (0.9f), (0.1f), (0.9f));
f__box_road_shapes(v2, 7, (-0.9f), (0.0f), (- v3), (- v3), (0.1f), v3);
f__box_road_shapes(v2, 7, v3, (0.0f), (- v3), (0.9f), (0.1f), v3);
f__box_road_shapes(v2, 15, (- v3), (0.0f), (- v3), v3, (0.05f), v3);
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
{
for (v4 = 0; v4 < 7; v4++) { tn_release(m_15); tn_del_round(dr_16);
tn_ks = &sv0; tn_ksd = 0;
f__ball_road_shapes(v2, 12, ((-0.55f) + ((0.18f) * ((float)v4))), (0.06f), (((float)((v4 % 3) - 1)) * (0.35f)), (0.16f), (0.07f), 2, 5);
}
tn_release(m_15); tn_del_round(dr_16);
}
tn_side_exit(&sv0); tn_del_out(dr_16);
} else
if (tn_streq(t_3, ((tn_str *)&s_7))) {
f__ball_road_shapes(v2, 12, (0.0f), (0.55f), (0.0f), (0.9f), (0.65f), 4, 8);
} else
if (tn_streq(t_3, ((tn_str *)&s_8))) {
f__box_road_shapes(v2, 7, (-1.2f), (0.0f), (-0.6f), (1.2f), (0.35f), (0.6f));
f__box_road_shapes(v2, 15, (-1.1f), (0.35f), (-0.5f), (1.1f), (0.4f), (0.5f));
tn_side sv1; tn_side_enter(&sv1);
char *m_17 = tn_mark();
int64_t dr_18 = tn_del_in();
{
for (v5 = 0; v5 < 6; v5++) { tn_release(m_17); tn_del_round(dr_18);
float t_19;
uint8_t t_20 = ((v5 % 2) == 1);
switch (t_20) {
case INT64_C(1):
{
t_19 = (0.18f);
break;
}
default: {
t_19 = (-0.18f);
break;
}
}
tn_ks = &sv1; tn_ksd = 0;
f__ball_road_shapes(v2, 12, ((-0.9f) + ((0.36f) * ((float)v5))), (0.55f), t_19, (0.28f), (0.22f), 3, 6);
}
tn_release(m_17); tn_del_round(dr_18);
}
tn_side_exit(&sv1); tn_del_out(dr_18);
} else
if (tn_streq(t_3, ((tn_str *)&s_9))) {
f__post_road_shapes(v2, 18, (0.0f), (0.0f), (0.1f), (0.09f), (0.9f), 8, 1);
} else
if (tn_streq(t_3, ((tn_str *)&s_10))) {
f__post_road_shapes(v2, 11, (0.0f), (0.0f), (0.15f), (0.12f), (9.0f), 7, 1);
f__box_road_shapes(v2, 11, (-0.08f), (8.3f), (-1.1f), (0.08f), (8.45f), (1.1f));
} else
if (tn_streq(t_3, ((tn_str *)&s_11))) {
f__box_road_shapes(v2, 11, (-0.9f), (0.42f), (-0.22f), (0.9f), (0.48f), (0.22f));
f__box_road_shapes(v2, 11, (-0.9f), (0.55f), (0.18f), (0.9f), (0.9f), (0.24f));
f__box_road_shapes(v2, 10, (-0.8f), (0.0f), (-0.2f), (-0.72f), (0.42f), (0.2f));
f__box_road_shapes(v2, 10, (0.72f), (0.0f), (-0.2f), (0.8f), (0.42f), (0.2f));
} else
if (tn_streq(t_3, ((tn_str *)&s_12))) {
f__stop_sign(v2);
} else
if (tn_streq(t_3, ((tn_str *)&s_13))) {
f__shelter(v2);
} else
if (tn_streq(t_3, ((tn_str *)&s_14))) {
f__post_road_shapes(v2, 10, (0.0f), (0.0f), (0.04f), (0.04f), (2.6f), 6, 1);
f__box_road_shapes(v2, 8, (-0.03f), (2.0f), (-0.35f), (0.03f), (2.7f), (0.35f));
} else
if (1) {
} else
__builtin_unreachable();
tn_arr * t_21 = v2->f1;
return t_21;
}
static void f__stop_sign(S_road_shapes__Shape * v0) {
float v1;
float v2;
float v3;
int32_t v4;
float v5;
float v6;
S_road_shapes__Vec v7;
S_road_shapes__Vec v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__post_road_shapes(v0, 10, (0.0f), (0.0f), (0.04f), (0.04f), (2.3f), 6, 1);
float t_1 = v0->f0;
v1 = ((0.38f) * t_1);
float t_2 = v0->f0;
v2 = ((2.25f) * t_2);
float t_3 = v0->f0;
v3 = ((-0.03f) * t_3);
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < 8; v4++) { tn_release(m_4); tn_del_round(dr_5);
v5 = ((0.3927f) + ((0.7854f) * ((float)v4)));
v6 = (v5 + (0.7854f));
S_road_shapes__Vec t_6 = f__vec_road_shapes(v3, (v2 + ((f_sin2f(v5)) * v1)), ((f_cos2f(v5)) * v1));
v7 = t_6;
S_road_shapes__Vec t_7 = f__vec_road_shapes(v3, (v2 + ((f_sin2f(v6)) * v1)), ((f_cos2f(v6)) * v1));
v8 = t_7;
S_road_shapes__Vec t_8 = f__vec_road_shapes(v3, v2, (0.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle_road_shapes(v0, 22, t_8, v8, v7);
S_road_shapes__Vec t_9 = f__vec_road_shapes((0.0f), v2, (0.0f));
float t_10 = v7.f1;
float t_11 = v7.f2;
S_road_shapes__Vec t_12 = f__vec_road_shapes((0.0f), t_10, t_11);
float t_13 = v8.f1;
float t_14 = v8.f2;
S_road_shapes__Vec t_15 = f__vec_road_shapes((0.0f), t_13, t_14);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__triangle_road_shapes(v0, 8, t_9, t_12, t_15);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
}
static void f__shelter(S_road_shapes__Shape * v0) {
float v1;
float v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(2, 4, 121869697196);
((float *)t_1->p)[0] = (-1.75f);
((float *)t_1->p)[1] = (1.75f);
tn_arr * t_2 = t_1;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { tn_release(m_3); tn_del_round(dr_4);
v1 = ((float *)t_2->p)[it_2];
tn_arr * t_5 = tn_arr_new(2, 4, 121869697197);
((float *)t_5->p)[0] = (0.05f);
((float *)t_5->p)[1] = (1.45f);
tn_arr * t_6 = t_5;
tn_side sv1; tn_side_enter(&sv1);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (int64_t it_6 = 0; it_6 < t_6->len; it_6++) { tn_release(m_7); tn_del_round(dr_8);
v2 = ((float *)t_6->p)[it_6];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__box_road_shapes(v0, 10, (v1 - (0.05f)), (0.0f), (v2 - (0.05f)), (v1 + (0.05f)), (2.5f), (v2 + (0.05f)));
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv1); tn_del_out(dr_8);
}
tn_release(m_3); tn_del_round(dr_4);
tn_side_exit(&sv0); tn_del_out(dr_4);
tn_ks = ks; tn_ksd = 0;
f__box_road_shapes(v0, 10, (-1.9f), (2.5f), (-0.15f), (1.9f), (2.58f), (1.6f));
tn_ks = ks; tn_ksd = 0;
f__box_road_shapes(v0, 23, (-1.75f), (0.15f), (1.47f), (1.75f), (2.4f), (1.49f));
tn_ks = ks; tn_ksd = 0;
f__box_road_shapes(v0, 23, (-1.81f), (0.15f), (0.3f), (-1.79f), (2.4f), (1.45f));
tn_ks = ks; tn_ksd = 0;
f__box_road_shapes(v0, 11, (-1.26f), (0.42f), (1.0f), (1.26f), (0.48f), (1.4f));
tn_ks = ks; tn_ksd = 0;
f__box_road_shapes(v0, 10, (-1.08f), (0.0f), (1.2f), (-0.98f), (0.42f), (1.3f));
tn_ks = ks; tn_ksd = 0;
f__box_road_shapes(v0, 10, (0.98f), (0.0f), (1.2f), (1.08f), (0.42f), (1.3f));
tn_ks = ks; tn_ksd = 0;
f__post_road_shapes(v0, 10, (2.2f), (0.1f), (0.04f), (0.04f), (2.8f), 6, 1);
tn_ks = ks; tn_ksd = 0;
f__box_road_shapes(v0, 21, (2.17f), (2.3f), (-0.15f), (2.23f), (2.8f), (0.35f));
}
static inline S_vec3 f_place_model_draft(S_model_draft_DraftVertex v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
return t_4;
}
static inline S_vec3 f_normal_model_draft(S_model_draft_DraftVertex v0) {
float t_1 = v0.f3;
float t_2 = v0.f4;
float t_3 = v0.f5;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
return t_4;
}
static inline void f_set_normal(tn_arr * v0, int32_t v1, S_vec3 v2) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 48972693757, t_1, v0->len);
float t_2 = v2.f0;
((S_model_draft_DraftVertex *)v0->p)[t_1].f3 = t_2;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 48972693758, t_3, v0->len);
float t_4 = v2.f1;
((S_model_draft_DraftVertex *)v0->p)[t_3].f4 = t_4;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 48972693759, t_5, v0->len);
float t_6 = v2.f2;
((S_model_draft_DraftVertex *)v0->p)[t_5].f5 = t_6;
}
static inline S_vec3 f_unit_model_draft(S_vec3 v0) {
float v1;
float t_1 = f_shader_fn_dot_vec3_vec3(v0, v0);
float t_2 = sqrtf(t_1);
v1 = t_2;
S_vec3 t_3;
uint8_t t_4 = (v1 > (1e-8f));
switch (t_4) {
case INT64_C(1):
{
S_vec3 t_5 = f_shader_mul_vec3_float(v0, ((1.0f) / v1));
t_3 = t_5;
break;
}
default: {
S_vec3 t_6 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
t_3 = t_6;
break;
}
}
return t_3;
}
static void f_tangents(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
S_model_draft_DraftVertex v7;
S_model_draft_DraftVertex v8;
S_model_draft_DraftVertex v9;
S_vec3 v10;
S_vec3 v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
S_vec3 v18;
S_vec3 v19;
int32_t v20;
int32_t v21;
int32_t v22;
S_vec3 v23;
S_vec3 v24;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
S_vec3 t_3 = f_shader_new_vec3_float((0.0f));
tn_arr * t_4 = f_shader_fill_vec3(t_2, t_3);
v4 = t_4;
int32_t t_5 = v0->len;
S_vec3 t_6 = f_shader_new_vec3_float((0.0f));
tn_arr * t_7 = f_shader_fill_vec3(t_5, t_6);
v5 = t_7;
v6 = v2;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->p;
int64_t l_10 = v4->len; void *d_10 = (void *)v4->p;
int64_t l_11 = v5->len; void *d_11 = (void *)v5->p;
for (;;) { 
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_12), 0)) tn_panic(217, 48972693804, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_13), 0)) tn_panic(217, 48972693804, 0, 0);
if (!(t_12 < t_13)) break;
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_8, 0)) tn_panic(1, 48972693805, t_14, l_8);
int32_t t_15 = ((int32_t *)d_8)[t_14];
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_9, 0)) tn_panic(1, 48972693805, t_16, l_9);
S_model_draft_DraftVertex t_17 = ((S_model_draft_DraftVertex *)d_9)[t_16];
v7 = t_17;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_18), 0)) tn_panic(217, 48972693806, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_8, 0)) tn_panic(1, 48972693806, t_19, l_8);
int32_t t_20 = ((int32_t *)d_8)[t_19];
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_9, 0)) tn_panic(1, 48972693806, t_21, l_9);
S_model_draft_DraftVertex t_22 = ((S_model_draft_DraftVertex *)d_9)[t_21];
v8 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_23), 0)) tn_panic(217, 48972693807, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_8, 0)) tn_panic(1, 48972693807, t_24, l_8);
int32_t t_25 = ((int32_t *)d_8)[t_24];
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_9, 0)) tn_panic(1, 48972693807, t_26, l_9);
S_model_draft_DraftVertex t_27 = ((S_model_draft_DraftVertex *)d_9)[t_26];
v9 = t_27;
S_vec3 t_28 = f_place_model_draft(v8);
S_vec3 t_29 = f_place_model_draft(v7);
S_vec3 t_30 = f_shader_sub_vec3_vec3(t_28, t_29);
v10 = t_30;
S_vec3 t_31 = f_place_model_draft(v9);
S_vec3 t_32 = f_place_model_draft(v7);
S_vec3 t_33 = f_shader_sub_vec3_vec3(t_31, t_32);
v11 = t_33;
float t_34 = v8.f6;
float t_35 = v7.f6;
v12 = (t_34 - t_35);
float t_36 = v8.f7;
float t_37 = v7.f7;
v13 = (t_36 - t_37);
float t_38 = v9.f6;
float t_39 = v7.f6;
v14 = (t_38 - t_39);
float t_40 = v9.f7;
float t_41 = v7.f7;
v15 = (t_40 - t_41);
v16 = ((v12 * v15) - (v14 * v13));
float t_42 = fabsf(v16);
if ((!(t_42 < (1e-12f)))) {
v17 = ((1.0f) / v16);
S_vec3 t_43 = f_shader_mul_vec3_float(v10, v15);
S_vec3 t_44 = f_shader_mul_vec3_float(v11, v13);
S_vec3 t_45 = f_shader_sub_vec3_vec3(t_43, t_44);
S_vec3 t_46 = f_shader_mul_vec3_float(t_45, v17);
v18 = t_46;
S_vec3 t_47 = f_shader_mul_vec3_float(v11, v12);
S_vec3 t_48 = f_shader_mul_vec3_float(v10, v14);
S_vec3 t_49 = f_shader_sub_vec3_vec3(t_47, t_48);
S_vec3 t_50 = f_shader_mul_vec3_float(t_49, v17);
v19 = t_50;
int64_t t_51 = v6;
int64_t t_52 = INT64_C(0) + t_51;
int64_t t_53 = v6;
int64_t t_54 = INT64_C(0) + t_53;
int64_t t_55 = v6;
int64_t t_56 = INT64_C(0) + t_55;
int64_t t_57 = v6;
int64_t t_58 = INT64_C(0) + t_57;
if (__builtin_expect_with_probability(tn_fits_int(t_52, 0, 3) && tn_fits(t_52, 0, 3, l_8) && tn_fits_int(t_54, 0, 3) && tn_fits(t_54, 0, 3, l_8) && tn_fits_int(t_56, 0, 3) && tn_fits(t_56, 0, 3, l_8) && tn_fits_int(t_58, 0, 3) && tn_fits(t_58, 0, 3, l_8), 1, 1.0)) {
for (v20 = 0; v20 < 3; v20++) { 
int32_t t_59 = ((int32_t *)d_8)[((int64_t)v6 + (int64_t)v20)];
int64_t t_60 = (int64_t)t_59;
int32_t t_61 = ((int32_t *)d_8)[((int64_t)v6 + (int64_t)v20)];
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_10, 0)) tn_panic(1, 48972693820, t_62, l_10);
S_vec3 t_63 = ((S_vec3 *)d_10)[t_62];
S_vec3 t_64 = f_shader_add_vec3_vec3(t_63, v18);
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_10, 0)) tn_panic(1, 48972693820, t_60, l_10);
((S_vec3 *)d_10)[t_60] = t_64;
int32_t t_65 = ((int32_t *)d_8)[((int64_t)v6 + (int64_t)v20)];
int64_t t_66 = (int64_t)t_65;
int32_t t_67 = ((int32_t *)d_8)[((int64_t)v6 + (int64_t)v20)];
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_11, 0)) tn_panic(1, 48972693821, t_68, l_11);
S_vec3 t_69 = ((S_vec3 *)d_11)[t_68];
S_vec3 t_70 = f_shader_add_vec3_vec3(t_69, v19);
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_11, 0)) tn_panic(1, 48972693821, t_66, l_11);
((S_vec3 *)d_11)[t_66] = t_70;
}
} else {
for (v20 = 0; v20 < 3; v20++) { 
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v6, v20, &t_71), 0)) tn_panic(217, 48972693820, 0, 0);
int64_t t_72 = (int64_t)t_71;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_8, 0)) tn_panic(1, 48972693820, t_72, l_8);
int32_t t_73 = ((int32_t *)d_8)[t_72];
int64_t t_74 = (int64_t)t_73;
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v6, v20, &t_75), 0)) tn_panic(217, 48972693820, 0, 0);
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_8, 0)) tn_panic(1, 48972693820, t_76, l_8);
int32_t t_77 = ((int32_t *)d_8)[t_76];
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_10, 0)) tn_panic(1, 48972693820, t_78, l_10);
S_vec3 t_79 = ((S_vec3 *)d_10)[t_78];
S_vec3 t_80 = f_shader_add_vec3_vec3(t_79, v18);
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_10, 0)) tn_panic(1, 48972693820, t_74, l_10);
((S_vec3 *)d_10)[t_74] = t_80;
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v6, v20, &t_81), 0)) tn_panic(217, 48972693821, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_8, 0)) tn_panic(1, 48972693821, t_82, l_8);
int32_t t_83 = ((int32_t *)d_8)[t_82];
int64_t t_84 = (int64_t)t_83;
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(v6, v20, &t_85), 0)) tn_panic(217, 48972693821, 0, 0);
int64_t t_86 = (int64_t)t_85;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_8, 0)) tn_panic(1, 48972693821, t_86, l_8);
int32_t t_87 = ((int32_t *)d_8)[t_86];
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_11, 0)) tn_panic(1, 48972693821, t_88, l_11);
S_vec3 t_89 = ((S_vec3 *)d_11)[t_88];
S_vec3 t_90 = f_shader_add_vec3_vec3(t_89, v19);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_11, 0)) tn_panic(1, 48972693821, t_84, l_11);
((S_vec3 *)d_11)[t_84] = t_90;
}

}

}
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_91), 0)) tn_panic(217, 48972693824, 0, 0);
v6 = t_91;
}


int32_t t_92; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_92), 0)) tn_panic(217, 48972693826, 0, 0);
int32_t t_93 = t_92;
int64_t l_94 = v1->len; void *d_94 = (void *)v1->p;
int64_t l_95 = v0->len; void *d_95 = (void *)v0->p;
int64_t l_96 = v4->len; void *d_96 = (void *)v4->p;
int64_t l_97 = v5->len; void *d_97 = (void *)v5->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t_93, l_94), 1, 1.0)) {
for (v21 = v2; v21 < t_93; v21++) { 
int32_t t_98 = ((int32_t *)d_94)[(int64_t)v21];
v22 = t_98;
int64_t t_99 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693828, t_99, l_95);
S_model_draft_DraftVertex t_100 = ((S_model_draft_DraftVertex *)d_95)[t_99];
S_vec3 t_101 = f_normal_model_draft(t_100);
v23 = t_101;
int64_t t_102 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_96, 0)) tn_panic(1, 48972693829, t_102, l_96);
S_vec3 t_103 = ((S_vec3 *)d_96)[t_102];
int64_t t_104 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)l_96, 0)) tn_panic(1, 48972693829, t_104, l_96);
S_vec3 t_105 = ((S_vec3 *)d_96)[t_104];
float t_106 = f_shader_fn_dot_vec3_vec3(v23, t_105);
S_vec3 t_107 = f_shader_mul_vec3_float(v23, t_106);
S_vec3 t_108 = f_shader_sub_vec3_vec3(t_103, t_107);
v24 = t_108;
float t_109 = f_shader_fn_dot_vec3_vec3(v24, v24);
if ((t_109 < (1e-12f))) {
S_vec3 t_110;
float t_111 = v23.f0;
float t_112 = fabsf(t_111);
uint8_t t_113 = (t_112 < (0.9f));
switch (t_113) {
case INT64_C(1):
{
S_vec3 t_114 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_vec3 t_115 = f_shader_fn_cross_vec3_vec3(v23, t_114);
t_110 = t_115;
break;
}
default: {
S_vec3 t_116 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec3 t_117 = f_shader_fn_cross_vec3_vec3(v23, t_116);
t_110 = t_117;
break;
}
}
v24 = t_110;
}
S_vec3 t_118 = f_unit_model_draft(v24);
v24 = t_118;
int64_t t_119 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693832, t_119, l_95);
float t_120 = v24.f0;
((S_model_draft_DraftVertex *)d_95)[t_119].f8 = t_120;
int64_t t_121 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693833, t_121, l_95);
float t_122 = v24.f1;
((S_model_draft_DraftVertex *)d_95)[t_121].f9 = t_122;
int64_t t_123 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693834, t_123, l_95);
float t_124 = v24.f2;
((S_model_draft_DraftVertex *)d_95)[t_123].f10 = t_124;
int64_t t_125 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693835, t_125, l_95);
float t_126;
S_vec3 t_127 = f_shader_fn_cross_vec3_vec3(v23, v24);
int64_t t_128 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)l_97, 0)) tn_panic(1, 48972693835, t_128, l_97);
S_vec3 t_129 = ((S_vec3 *)d_97)[t_128];
float t_130 = f_shader_fn_dot_vec3_vec3(t_127, t_129);
uint8_t t_131 = ((uint8_t)tn_lt_f32(t_130, (0.0f)));
switch (t_131) {
case INT64_C(1):
{
t_126 = (-1.0f);
break;
}
default: {
t_126 = (1.0f);
break;
}
}
((S_model_draft_DraftVertex *)d_95)[t_125].f11 = t_126;
}
} else {
for (v21 = v2; v21 < t_93; v21++) { 
int64_t t_132 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_94, 0)) tn_panic(1, 48972693827, t_132, l_94);
int32_t t_133 = ((int32_t *)d_94)[t_132];
v22 = t_133;
int64_t t_134 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693828, t_134, l_95);
S_model_draft_DraftVertex t_135 = ((S_model_draft_DraftVertex *)d_95)[t_134];
S_vec3 t_136 = f_normal_model_draft(t_135);
v23 = t_136;
int64_t t_137 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_137 >= (uint64_t)l_96, 0)) tn_panic(1, 48972693829, t_137, l_96);
S_vec3 t_138 = ((S_vec3 *)d_96)[t_137];
int64_t t_139 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)l_96, 0)) tn_panic(1, 48972693829, t_139, l_96);
S_vec3 t_140 = ((S_vec3 *)d_96)[t_139];
float t_141 = f_shader_fn_dot_vec3_vec3(v23, t_140);
S_vec3 t_142 = f_shader_mul_vec3_float(v23, t_141);
S_vec3 t_143 = f_shader_sub_vec3_vec3(t_138, t_142);
v24 = t_143;
float t_144 = f_shader_fn_dot_vec3_vec3(v24, v24);
if ((t_144 < (1e-12f))) {
S_vec3 t_145;
float t_146 = v23.f0;
float t_147 = fabsf(t_146);
uint8_t t_148 = (t_147 < (0.9f));
switch (t_148) {
case INT64_C(1):
{
S_vec3 t_149 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_vec3 t_150 = f_shader_fn_cross_vec3_vec3(v23, t_149);
t_145 = t_150;
break;
}
default: {
S_vec3 t_151 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec3 t_152 = f_shader_fn_cross_vec3_vec3(v23, t_151);
t_145 = t_152;
break;
}
}
v24 = t_145;
}
S_vec3 t_153 = f_unit_model_draft(v24);
v24 = t_153;
int64_t t_154 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693832, t_154, l_95);
float t_155 = v24.f0;
((S_model_draft_DraftVertex *)d_95)[t_154].f8 = t_155;
int64_t t_156 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693833, t_156, l_95);
float t_157 = v24.f1;
((S_model_draft_DraftVertex *)d_95)[t_156].f9 = t_157;
int64_t t_158 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693834, t_158, l_95);
float t_159 = v24.f2;
((S_model_draft_DraftVertex *)d_95)[t_158].f10 = t_159;
int64_t t_160 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)l_95, 0)) tn_panic(1, 48972693835, t_160, l_95);
float t_161;
S_vec3 t_162 = f_shader_fn_cross_vec3_vec3(v23, v24);
int64_t t_163 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_97, 0)) tn_panic(1, 48972693835, t_163, l_97);
S_vec3 t_164 = ((S_vec3 *)d_97)[t_163];
float t_165 = f_shader_fn_dot_vec3_vec3(t_162, t_164);
uint8_t t_166 = ((uint8_t)tn_lt_f32(t_165, (0.0f)));
switch (t_166) {
case INT64_C(1):
{
t_161 = (-1.0f);
break;
}
default: {
t_161 = (1.0f);
break;
}
}
((S_model_draft_DraftVertex *)d_95)[t_160].f11 = t_161;
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline int32_t f_material_view_shore_mesh(tn_str * v0) {
int32_t t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 114,111,99,107,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 115,97,110,100,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 112,97,118,105,110,103,0 } };
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 99,111,110,99,114,101,116,101,0 } };
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 99,111,98,98,108,101,0 } };
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 103,114,97,115,115,0 } };
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 115,111,105,108,0 } };
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 100,105,114,116,0 } };
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 103,114,97,118,101,108,0 } };
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 97,115,112,104,97,108,116,0 } };
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 119,111,111,100,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
t_1 = 101;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
t_1 = 102;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
t_1 = 3;
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
t_1 = 1;
} else
if (tn_streq(t_2, ((tn_str *)&s_7))) {
t_1 = 2;
} else
if (tn_streq(t_2, ((tn_str *)&s_8))) {
t_1 = 6;
} else
if (tn_streq(t_2, ((tn_str *)&s_9)) || tn_streq(t_2, ((tn_str *)&s_10))) {
t_1 = 15;
} else
if (tn_streq(t_2, ((tn_str *)&s_11))) {
t_1 = 4;
} else
if (tn_streq(t_2, ((tn_str *)&s_12))) {
t_1 = 0;
} else
if (tn_streq(t_2, ((tn_str *)&s_13))) {
t_1 = 11;
} else
if (1) {
t_1 = 100;
} else
__builtin_unreachable();
return t_1;
}
static inline S_view_shore_mesh__Pile * f__pile(void) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_model_draft_DraftVertex), 10250879099);
tn_arr * t_2 = tn_arr_new(0, 4, 10250879099);
S_view_shore_mesh__Pile * t_3 = tn_alloc(sizeof(S_view_shore_mesh__Pile));
t_3->f0 = t_1;
t_3->f1 = t_2;
return t_3;
}
static inline int32_t f__slot_view_shore_mesh(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 < 100);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v0, 70, &t_3), 0)) tn_panic(217, 10250879101, 0, 0);
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int32_t f__piece_view_shore_mesh(S_view_shore_mesh__Work * v0, float v1, float v2) {
int64_t v3;
int64_t v4;
int64_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_whole_view_shores((v1 / (32.0f)));
v3 = ((int64_t)((int64_t)t_1));
int32_t t_2 = f_whole_view_shores((v2 / (32.0f)));
v4 = ((int64_t)((int64_t)t_2));
v5 = (((int64_t)((uint64_t)v3 << (32 & 63))) ^ (v4 & INT64_C(4294967295)));
int32_t t_3 = v0->f8;
uint8_t t_4 = (t_3 >= 0);
if (t_4) {
int64_t t_5 = v0->f7;
t_4 = (v5 == t_5);
}
if (t_4) {
int32_t t_6 = v0->f8;
return t_6;
}
v0->f7 = v5;
tn_map * t_7 = v0->f3;
int32_t *p_8 = tn_map_find(t_7, (int64_t)v5, 0);
int32_t t_9 = p_8 ? *p_8 : (-1);
v0->f8 = t_9;
int32_t t_10 = v0->f8;
if ((t_10 >= 0)) {
int32_t t_11 = v0->f8;
return t_11;
}
tn_arr * t_12 = v0->f5;
int32_t t_13 = t_12->len;
v0->f8 = t_13;
tn_map * t_14 = v0->f3;
int32_t t_15 = v0->f8;
*(int32_t *)tn_map_put_in(t_14, (int64_t)v5, 0, ks) = t_15;
tn_arr * t_16 = v0->f4;
tn_del_alive(t_16, 0, 10250879113);
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow_in(t_16, 8, ks);
((int64_t *)t_16->p)[t_16->len++] = v5;
tn_arr * t_17 = v0->f5;
int64_t a_18 = 0, n_18 = tn_range_len(a_18, 36, 10250879114);
#if __SIZEOF_POINTER__ == 8
tn_arr *t_18 = tn_arr_new(n_18, 8, 10250879114);
#else
tn_arr *t_18 = tn_arr_new(n_18, 4, 10250879114);
#endif
S_view_shore_mesh__Pile * *o_18 = t_18->p;
struct c_mesh_reduce_649 c_mesh_reduce_649 = { a_18, o_18 };
if (tn_par(w_mesh_reduce_607, &c_mesh_reduce_649, sizeof c_mesh_reduce_649, n_18, 72, 0)) {
} else {
for (int64_t i_18 = 0; i_18 < n_18; i_18++) {
v6 = a_18 + i_18;
S_view_shore_mesh__Pile * t_19 = f__pile();
o_18[i_18] = t_19;
}
}
#if __SIZEOF_POINTER__ == 8
static const int32_t D_20[] = { 0, 2, 8, 4, 3, 16, 2, 0, 11, 8, 14, 2, 60, 0, 2, 4, 0 };
#else
static const int32_t D_20[] = { 0, 2, 4, 4, 3, 8, 2, 0, 11, 4, 14, 2, 60, 0, 2, 4, 0 };
#endif
tn_arr * t_21 = tn_keep_made(t_18, ks, D_20);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow_in(t_17, 8, ks);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow_in(t_17, 4, ks);
#endif
((tn_arr * *)t_17->p)[t_17->len++] = t_21;
int32_t t_22 = v0->f8;
return t_22;
}
static inline int32_t f__byte_view_shore_mesh(float v0) {
int32_t t_1;
uint8_t t_2 = (v0 <= (0.0f));
switch (t_2) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 >= (1.0f));
switch (t_4) {
case INT64_C(1):
{
t_3 = 255;
break;
}
default: {
int32_t t_5 = tn_f2i32(((v0 * (255.0f)) + (0.5f)));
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
static inline int32_t f__rgb_view_shore_mesh(float v0, float v1, float v2) {
int32_t t_1 = f__byte_view_shore_mesh(v0);
int32_t t_2 = f__byte_view_shore_mesh(v1);
int32_t t_3 = f__byte_view_shore_mesh(v2);
return (((t_1 | ((int32_t)((uint32_t)t_2 << (8 & 31)))) | ((int32_t)((uint32_t)t_3 << (16 & 31)))) | (-16777216));
}
static inline float f__corner_view_shore_mesh(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v3, 131, &t_1), 0)) tn_panic(217, 10250879123, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v0, t_1, &t_2), 0)) tn_panic(217, 10250879123, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v1, 7, &t_3), 0)) tn_panic(217, 10250879123, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v2, 13, &t_4), 0)) tn_panic(217, 10250879123, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_3, t_4, &t_5), 0)) tn_panic(217, 10250879123, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_6), 0)) tn_panic(217, 10250879123, 0, 0);
float t_7 = f_chance_tile_noise(t_2, t_5, t_6);
return t_7;
}
static inline float f__noise_view_shore_mesh(float v0, float v1, float v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
int32_t t_1 = f_whole_view_shores(v0);
v4 = t_1;
int32_t t_2 = f_whole_view_shores(v1);
v5 = t_2;
int32_t t_3 = f_whole_view_shores(v2);
v6 = t_3;
v7 = (v0 - ((float)v4));
v8 = (v1 - ((float)v5));
v9 = (v2 - ((float)v6));
v10 = ((v7 * v7) * ((3.0f) - ((2.0f) * v7)));
v11 = ((v8 * v8) * ((3.0f) - ((2.0f) * v8)));
float t_4 = f__level_view_shore_mesh(v4, v5, v6, v3, v10, v11, (v8 == (0.0f)));
v12 = t_4;
if ((v9 == (0.0f))) {
return v12;
}
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_5), 0)) tn_panic(217, 10250879136, 0, 0);
float t_6 = f__level_view_shore_mesh(v4, v5, t_5, v3, v10, v11, (v8 == (0.0f)));
return (v12 + ((t_6 - v12) * ((v9 * v9) * ((3.0f) - ((2.0f) * v9)))));
}
static inline float f__level_view_shore_mesh(int32_t v0, int32_t v1, int32_t v2, int32_t v3, float v4, float v5, uint8_t v6) {
float v7;
float v8;
float v9;
float t_1 = f__corner_view_shore_mesh(v0, v1, v2, v3);
v7 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v0, 1, &t_2), 0)) tn_panic(217, 10250879141, 0, 0);
float t_3 = f__corner_view_shore_mesh(t_2, v1, v2, v3);
v8 = (v7 + ((t_3 - v7) * v4));
if (v6) {
return v8;
}
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 10250879143, 0, 0);
float t_5 = f__corner_view_shore_mesh(v0, t_4, v2, v3);
v9 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v0, 1, &t_6), 0)) tn_panic(217, 10250879144, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_7), 0)) tn_panic(217, 10250879144, 0, 0);
float t_8 = f__corner_view_shore_mesh(t_6, t_7, v2, v3);
return (v8 + (((v9 + ((t_8 - v9) * v4)) - v8) * v5));
}
static inline int32_t f__tint_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, S_vec3 v2) {
float v3;
float v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
float v14;
float v15;
if ((v1 == 101)) {
float t_1 = v2.f0;
float t_2 = v0->f1;
v3 = (t_1 / t_2);
float t_3 = v2.f1;
float t_4 = v0->f1;
v4 = (t_3 / t_4);
float t_5 = v2.f2;
float t_6 = v0->f1;
v5 = (t_5 / t_6);
float t_7 = f__noise_view_shore_mesh((v3 / (23.0f)), (v4 / (9.0f)), (v5 / (23.0f)), 3);
v6 = t_7;
float t_8 = f__noise_view_shore_mesh((v3 / (6.0f)), (v4 / (3.0f)), (v5 / (6.0f)), 5);
v7 = t_8;
v8 = (f_sinf_math(((v4 * (1.7f)) + (v7 * (3.0f)))));
v9 = ((0.5f) + ((0.5f) * v8));
v10 = ((((0.62f) + ((0.55f) * v6)) + ((0.18f) * (v7 - (0.5f)))) + ((0.08f) * (v9 - (0.5f))));
float t_9 = f__noise_view_shore_mesh((v3 / (40.0f)), (0.0f), (v5 / (40.0f)), 9);
v11 = t_9;
int32_t t_10 = f__rgb_view_shore_mesh((v10 * ((1.0f) + ((0.1f) * v11))), (v10 * ((1.0f) + ((0.03f) * v11))), (v10 * ((1.0f) - ((0.08f) * v11))));
return t_10;
}
uint8_t t_11 = (v1 == 102);
if (!t_11) {
t_11 = (v1 == 15);
}
if (t_11) {
float t_12 = v0->f2;
float t_13 = v2.f1;
float t_14 = tn_max_f32((0.0f), (t_12 - t_13));
float t_15 = v0->f1;
v12 = (t_14 / t_15);
float t_16 = f_limit_view_shores((v12 / (1.6f)), (0.0f), (1.0f));
v13 = ((1.0f) - ((0.55f) * t_16));
float t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f32((0.0f), v12));
switch (t_18) {
case INT64_C(1):
{
t_17 = (1.0f);
break;
}
default: {
float t_19 = v2.f1;
float t_20 = v0->f2;
float t_21 = v0->f1;
float t_22 = f_limit_view_shores(((1.0f) - (((t_19 - t_20) / t_21) / (0.35f))), (0.0f), (1.0f));
t_17 = t_22;
break;
}
}
v14 = t_17;
float t_23 = v2.f0;
float t_24 = v0->f1;
float t_25 = v2.f2;
float t_26 = v0->f1;
float t_27 = f__noise_view_shore_mesh(((t_23 / t_24) / (9.0f)), (0.0f), ((t_25 / t_26) / (9.0f)), 4);
v15 = ((v13 * ((1.0f) - ((0.18f) * v14))) * ((0.92f) + ((0.16f) * t_27)));
int32_t t_28 = f__rgb_view_shore_mesh((v15 * (0.97f)), v15, (v15 * (1.02f)));
return t_28;
}
return (-1);
}
static inline void f__put_view_shore_mesh(S_view_shore_mesh__Pile * v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
float t_2 = v1.f0;
float t_3 = v1.f1;
float t_4 = v1.f2;
float t_5 = v2.f0;
float t_6 = v2.f1;
float t_7 = v2.f2;
S_model_draft_DraftVertex t_8 = (S_model_draft_DraftVertex){ .f0 = t_2, .f1 = t_3, .f2 = t_4, .f3 = t_5, .f4 = t_6, .f5 = t_7, .f6 = v3, .f7 = v4, .f8 = (1.0f), .f9 = (0.0f), .f10 = (0.0f), .f11 = (1.0f), .f12 = v5, .f13 = 0, .f14 = 0 };
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, sizeof(S_model_draft_DraftVertex), ks);
((S_model_draft_DraftVertex *)t_1->p)[t_1->len++] = t_8;
}
static inline void f__six_view_shore_mesh(S_view_shore_mesh__Pile * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
((int32_t *)t_1->p)[t_1->len++] = v1;
tn_arr * t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 10250879180, 0, 0);
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 4, ks);
((int32_t *)t_2->p)[t_2->len++] = t_3;
tn_arr * t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_5), 0)) tn_panic(217, 10250879181, 0, 0);
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
((int32_t *)t_4->p)[t_4->len++] = t_5;
tn_arr * t_6 = v0->f1;
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
((int32_t *)t_6->p)[t_6->len++] = v1;
tn_arr * t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 10250879183, 0, 0);
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow_in(t_7, 4, ks);
((int32_t *)t_7->p)[t_7->len++] = t_8;
tn_arr * t_9 = v0->f1;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_10), 0)) tn_panic(217, 10250879184, 0, 0);
if (__builtin_expect(t_9->len == t_9->cap, 0)) tn_grow_in(t_9, 4, ks);
((int32_t *)t_9->p)[t_9->len++] = t_10;
}
static inline S_vec3 f__front(S_vec3 v0, S_vec3 v1, S_vec3 v2, S_vec3 v3) {
S_vec3 v4;
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
S_vec3 t_2 = f_shader_sub_vec3_vec3(v3, v0);
S_vec3 t_3 = f_shader_fn_cross_vec3_vec3(t_1, t_2);
v4 = t_3;
float t_4 = f_shader_fn_dot_vec3_vec3(v4, v4);
if ((t_4 < (1e-18f))) {
S_vec3 t_5 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t_6 = f_shader_sub_vec3_vec3(v0, v1);
S_vec3 t_7 = f_shader_fn_cross_vec3_vec3(t_5, t_6);
S_vec3 t_8 = f_unit_model_draft(t_7);
return t_8;
}
S_vec3 t_9 = f_unit_model_draft(v4);
return t_9;
}
static void f__quad_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, int32_t v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, S_vec3 v6, S_view_shore_mesh__Uv v7, S_view_shore_mesh__Uv v8, S_view_shore_mesh__Uv v9, S_view_shore_mesh__Uv v10) {
S_view_shore_mesh__Pile * v11;
S_vec3 v12;
S_vec3 v13;
S_view_shore_mesh__Uv v14;
S_view_shore_mesh__Uv v15;
S_vec3 v16;
int32_t v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f5;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 10250879198, t_2, t_1->len);
tn_arr * t_3 = ((tn_arr * *)t_1->p)[t_2];
int32_t t_4 = f__slot_view_shore_mesh(v2);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 10250879198, t_5, t_3->len);
S_view_shore_mesh__Pile * t_6 = ((S_view_shore_mesh__Pile * *)t_3->p)[t_5];
v11 = t_6;
S_vec3 t_7;
uint8_t t_8 = v0->f9;
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
t_7 = v6;
break;
}
default: {
t_7 = v4;
break;
}
}
v12 = t_7;
S_vec3 t_10;
uint8_t t_11 = v0->f9;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = v4;
break;
}
default: {
t_10 = v6;
break;
}
}
v13 = t_10;
S_view_shore_mesh__Uv t_13;
uint8_t t_14 = v0->f9;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = v10;
break;
}
default: {
t_13 = v8;
break;
}
}
v14 = t_13;
S_view_shore_mesh__Uv t_16;
uint8_t t_17 = v0->f9;
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
t_16 = v8;
break;
}
default: {
t_16 = v10;
break;
}
}
v15 = t_16;
S_vec3 t_19 = f__front(v3, v12, v5, v13);
v16 = t_19;
tn_arr * t_20 = v11->f0;
int32_t t_21 = t_20->len;
v17 = t_21;
float t_22 = v7.f0;
float t_23 = v7.f1;
int32_t t_24 = f__tint_view_shore_mesh(v0, v2, v3);
tn_ks = ks; tn_ksd = 0;
f__put_view_shore_mesh(v11, v3, v16, t_22, t_23, t_24);
float t_25 = v14.f0;
float t_26 = v14.f1;
int32_t t_27 = f__tint_view_shore_mesh(v0, v2, v12);
tn_ks = ks; tn_ksd = 0;
f__put_view_shore_mesh(v11, v12, v16, t_25, t_26, t_27);
float t_28 = v9.f0;
float t_29 = v9.f1;
int32_t t_30 = f__tint_view_shore_mesh(v0, v2, v5);
tn_ks = ks; tn_ksd = 0;
f__put_view_shore_mesh(v11, v5, v16, t_28, t_29, t_30);
float t_31 = v15.f0;
float t_32 = v15.f1;
int32_t t_33 = f__tint_view_shore_mesh(v0, v2, v13);
tn_ks = ks; tn_ksd = 0;
f__put_view_shore_mesh(v11, v13, v16, t_31, t_32, t_33);
tn_ks = ks; tn_ksd = 0;
f__six_view_shore_mesh(v11, v17);
}
static inline S_view_shore_mesh__Uv f__uv_view_shore_mesh(float v0, float v1) {
return ((S_view_shore_mesh__Uv){ .f0 = v0, .f1 = v1 });
}
static void f__box_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, int32_t v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, float v6, float v7, float v8) {
S_vec3 v9;
S_vec3 v10;
S_vec3 v11;
float v12;
float v13;
S_view_shore_mesh__Uv v14;
S_view_shore_mesh__Uv v15;
S_view_shore_mesh__Uv v16;
S_view_shore_mesh__Uv v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t_1 = f_shader_mul_vec3_float(v4, (v6 * (0.5f)));
v9 = t_1;
S_vec3 t_2 = f_shader_mul_vec3_float(v5, (v8 * (0.5f)));
v10 = t_2;
S_vec3 t_3 = f_shader_new_vec3_float_float_float((0.0f), v7, (0.0f));
S_vec3 t_4 = f_shader_add_vec3_vec3(v3, t_3);
v11 = t_4;
float t_5 = v0->f1;
v12 = ((v6 / t_5) / (4.0f));
float t_6 = v0->f1;
v13 = ((v7 / t_6) / (4.0f));
S_view_shore_mesh__Uv t_7 = f__uv_view_shore_mesh((0.0f), (0.0f));
v14 = t_7;
S_view_shore_mesh__Uv t_8 = f__uv_view_shore_mesh(v12, (0.0f));
v15 = t_8;
S_view_shore_mesh__Uv t_9 = f__uv_view_shore_mesh(v12, v13);
v16 = t_9;
S_view_shore_mesh__Uv t_10 = f__uv_view_shore_mesh((0.0f), v13);
v17 = t_10;
S_vec3 t_11 = f_shader_sub_vec3_vec3(v11, v9);
S_vec3 t_12 = f_shader_sub_vec3_vec3(t_11, v10);
S_vec3 t_13 = f_shader_sub_vec3_vec3(v11, v9);
S_vec3 t_14 = f_shader_add_vec3_vec3(t_13, v10);
S_vec3 t_15 = f_shader_add_vec3_vec3(v11, v9);
S_vec3 t_16 = f_shader_add_vec3_vec3(t_15, v10);
S_vec3 t_17 = f_shader_add_vec3_vec3(v11, v9);
S_vec3 t_18 = f_shader_sub_vec3_vec3(t_17, v10);
tn_ks = ks; tn_ksd = 0;
f__quad_view_shore_mesh(v0, v1, v2, t_12, t_14, t_16, t_18, v14, v15, v16, v17);
S_vec3 t_19 = f_shader_sub_vec3_vec3(v3, v9);
S_vec3 t_20 = f_shader_sub_vec3_vec3(t_19, v10);
S_vec3 t_21 = f_shader_add_vec3_vec3(v3, v9);
S_vec3 t_22 = f_shader_sub_vec3_vec3(t_21, v10);
S_vec3 t_23 = f_shader_add_vec3_vec3(v11, v9);
S_vec3 t_24 = f_shader_sub_vec3_vec3(t_23, v10);
S_vec3 t_25 = f_shader_sub_vec3_vec3(v11, v9);
S_vec3 t_26 = f_shader_sub_vec3_vec3(t_25, v10);
tn_ks = ks; tn_ksd = 0;
f__quad_view_shore_mesh(v0, v1, v2, t_20, t_22, t_24, t_26, v14, v15, v16, v17);
S_vec3 t_27 = f_shader_add_vec3_vec3(v3, v9);
S_vec3 t_28 = f_shader_add_vec3_vec3(t_27, v10);
S_vec3 t_29 = f_shader_sub_vec3_vec3(v3, v9);
S_vec3 t_30 = f_shader_add_vec3_vec3(t_29, v10);
S_vec3 t_31 = f_shader_sub_vec3_vec3(v11, v9);
S_vec3 t_32 = f_shader_add_vec3_vec3(t_31, v10);
S_vec3 t_33 = f_shader_add_vec3_vec3(v11, v9);
S_vec3 t_34 = f_shader_add_vec3_vec3(t_33, v10);
tn_ks = ks; tn_ksd = 0;
f__quad_view_shore_mesh(v0, v1, v2, t_28, t_30, t_32, t_34, v14, v15, v16, v17);
S_vec3 t_35 = f_shader_sub_vec3_vec3(v3, v9);
S_vec3 t_36 = f_shader_add_vec3_vec3(t_35, v10);
S_vec3 t_37 = f_shader_sub_vec3_vec3(v3, v9);
S_vec3 t_38 = f_shader_sub_vec3_vec3(t_37, v10);
S_vec3 t_39 = f_shader_sub_vec3_vec3(v11, v9);
S_vec3 t_40 = f_shader_sub_vec3_vec3(t_39, v10);
S_vec3 t_41 = f_shader_sub_vec3_vec3(v11, v9);
S_vec3 t_42 = f_shader_add_vec3_vec3(t_41, v10);
tn_ks = ks; tn_ksd = 0;
f__quad_view_shore_mesh(v0, v1, v2, t_36, t_38, t_40, t_42, v14, v15, v16, v17);
S_vec3 t_43 = f_shader_add_vec3_vec3(v3, v9);
S_vec3 t_44 = f_shader_sub_vec3_vec3(t_43, v10);
S_vec3 t_45 = f_shader_add_vec3_vec3(v3, v9);
S_vec3 t_46 = f_shader_add_vec3_vec3(t_45, v10);
S_vec3 t_47 = f_shader_add_vec3_vec3(v11, v9);
S_vec3 t_48 = f_shader_add_vec3_vec3(t_47, v10);
S_vec3 t_49 = f_shader_add_vec3_vec3(v11, v9);
S_vec3 t_50 = f_shader_sub_vec3_vec3(t_49, v10);
tn_ks = ks; tn_ksd = 0;
f__quad_view_shore_mesh(v0, v1, v2, t_44, t_46, t_48, t_50, v14, v15, v16, v17);
}
static tn_arr * f__faces_view_shore_mesh(void) {
tn_arr * t_1 = tn_arr_new(60, 4, 10250879232);
((int32_t *)t_1->p)[0] = 0;
((int32_t *)t_1->p)[1] = 11;
((int32_t *)t_1->p)[2] = 5;
((int32_t *)t_1->p)[3] = 0;
((int32_t *)t_1->p)[4] = 5;
((int32_t *)t_1->p)[5] = 1;
((int32_t *)t_1->p)[6] = 0;
((int32_t *)t_1->p)[7] = 1;
((int32_t *)t_1->p)[8] = 7;
((int32_t *)t_1->p)[9] = 0;
((int32_t *)t_1->p)[10] = 7;
((int32_t *)t_1->p)[11] = 10;
((int32_t *)t_1->p)[12] = 0;
((int32_t *)t_1->p)[13] = 10;
((int32_t *)t_1->p)[14] = 11;
((int32_t *)t_1->p)[15] = 1;
((int32_t *)t_1->p)[16] = 5;
((int32_t *)t_1->p)[17] = 9;
((int32_t *)t_1->p)[18] = 5;
((int32_t *)t_1->p)[19] = 11;
((int32_t *)t_1->p)[20] = 4;
((int32_t *)t_1->p)[21] = 11;
((int32_t *)t_1->p)[22] = 10;
((int32_t *)t_1->p)[23] = 2;
((int32_t *)t_1->p)[24] = 10;
((int32_t *)t_1->p)[25] = 7;
((int32_t *)t_1->p)[26] = 6;
((int32_t *)t_1->p)[27] = 7;
((int32_t *)t_1->p)[28] = 1;
((int32_t *)t_1->p)[29] = 8;
((int32_t *)t_1->p)[30] = 3;
((int32_t *)t_1->p)[31] = 9;
((int32_t *)t_1->p)[32] = 4;
((int32_t *)t_1->p)[33] = 3;
((int32_t *)t_1->p)[34] = 4;
((int32_t *)t_1->p)[35] = 2;
((int32_t *)t_1->p)[36] = 3;
((int32_t *)t_1->p)[37] = 2;
((int32_t *)t_1->p)[38] = 6;
((int32_t *)t_1->p)[39] = 3;
((int32_t *)t_1->p)[40] = 6;
((int32_t *)t_1->p)[41] = 8;
((int32_t *)t_1->p)[42] = 3;
((int32_t *)t_1->p)[43] = 8;
((int32_t *)t_1->p)[44] = 9;
((int32_t *)t_1->p)[45] = 4;
((int32_t *)t_1->p)[46] = 9;
((int32_t *)t_1->p)[47] = 5;
((int32_t *)t_1->p)[48] = 2;
((int32_t *)t_1->p)[49] = 4;
((int32_t *)t_1->p)[50] = 11;
((int32_t *)t_1->p)[51] = 6;
((int32_t *)t_1->p)[52] = 2;
((int32_t *)t_1->p)[53] = 10;
((int32_t *)t_1->p)[54] = 8;
((int32_t *)t_1->p)[55] = 6;
((int32_t *)t_1->p)[56] = 7;
((int32_t *)t_1->p)[57] = 9;
((int32_t *)t_1->p)[58] = 8;
((int32_t *)t_1->p)[59] = 1;
return t_1;
}
static inline int32_t f__middle_view_shore_mesh(S_view_shore_mesh__Ball * v0, tn_map * v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v3 < v2 ? v3 : v2;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(t_1, 64, &t_2), 0)) tn_panic(217, 10250879238, 0, 0);
int32_t t_3 = v3 > v2 ? v3 : v2;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_2, t_3, &t_4), 0)) tn_panic(217, 10250879238, 0, 0);
v4 = t_4;
int32_t *p_5 = tn_map_find(v1, (int64_t)v4, 0);
int32_t t_6 = p_5 ? *p_5 : (-1);
v5 = t_6;
if ((v5 >= 0)) {
return v5;
}
tn_arr * t_7 = v0->f0;
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 10250879241, t_9, t_8->len);
S_vec3 t_10 = ((S_vec3 *)t_8->p)[t_9];
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 10250879241, t_12, t_11->len);
S_vec3 t_13 = ((S_vec3 *)t_11->p)[t_12];
S_vec3 t_14 = f_shader_add_vec3_vec3(t_10, t_13);
S_vec3 t_15 = f_shader_mul_vec3_float(t_14, (0.5f));
S_vec3 t_16 = f_unit_model_draft(t_15);
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow_in(t_7, sizeof(S_vec3), ks);
((S_vec3 *)t_7->p)[t_7->len++] = t_16;
tn_arr * t_17 = v0->f0;
int32_t t_18 = t_17->len;
*(int32_t *)tn_map_put_in(v1, (int64_t)v4, 0, ks) = (t_18 - 1);
tn_arr * t_19 = v0->f0;
int32_t t_20 = t_19->len;
return (t_20 - 1);
}
static S_view_shore_mesh__Ball * f__ball_view_shore_mesh(void) {
float v0;
float v1;
S_view_shore_mesh__Ball * v2;
S_vec3 v3;
tn_map * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_vec3 v14;
float v15;
float t_1 = sqrtf((5.0f));
v0 = t_1;
v1 = (((1.0f) + v0) * (0.5f));
tn_arr * t_2 = tn_arr_new(0, sizeof(S_vec3), 10250879249);
tn_arr * t_3 = tn_arr_new(0, 4, 10250879249);
tn_arr * t_4 = tn_arr_new(0, 4, 10250879249);
S_view_shore_mesh__Ball * t_5 = tn_alloc(sizeof(S_view_shore_mesh__Ball));
t_5->f0 = t_2;
t_5->f1 = t_3;
t_5->f2 = t_4;
v2 = t_5;
S_vec3 t_6 = f_shader_new_vec3_float_float_float((-1.0f), v1, (0.0f));
S_vec3 t_7 = f_shader_new_vec3_float_float_float((1.0f), v1, (0.0f));
S_vec3 t_8 = f_shader_new_vec3_float_float_float((-1.0f), ((0.0f) - v1), (0.0f));
S_vec3 t_9 = f_shader_new_vec3_float_float_float((1.0f), ((0.0f) - v1), (0.0f));
S_vec3 t_10 = f_shader_new_vec3_float_float_float((0.0f), (-1.0f), v1);
S_vec3 t_11 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), v1);
S_vec3 t_12 = f_shader_new_vec3_float_float_float((0.0f), (-1.0f), ((0.0f) - v1));
S_vec3 t_13 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), ((0.0f) - v1));
S_vec3 t_14 = f_shader_new_vec3_float_float_float(v1, (0.0f), (-1.0f));
S_vec3 t_15 = f_shader_new_vec3_float_float_float(v1, (0.0f), (1.0f));
S_vec3 t_16 = f_shader_new_vec3_float_float_float(((0.0f) - v1), (0.0f), (-1.0f));
S_vec3 t_17 = f_shader_new_vec3_float_float_float(((0.0f) - v1), (0.0f), (1.0f));
tn_arr * t_18 = tn_arr_new(12, sizeof(S_vec3), 10250879250);
((S_vec3 *)t_18->p)[0] = t_6;
((S_vec3 *)t_18->p)[1] = t_7;
((S_vec3 *)t_18->p)[2] = t_8;
((S_vec3 *)t_18->p)[3] = t_9;
((S_vec3 *)t_18->p)[4] = t_10;
((S_vec3 *)t_18->p)[5] = t_11;
((S_vec3 *)t_18->p)[6] = t_12;
((S_vec3 *)t_18->p)[7] = t_13;
((S_vec3 *)t_18->p)[8] = t_14;
((S_vec3 *)t_18->p)[9] = t_15;
((S_vec3 *)t_18->p)[10] = t_16;
((S_vec3 *)t_18->p)[11] = t_17;
tn_arr * t_19 = t_18;
for (int64_t it_19 = 0; it_19 < t_19->len; it_19++) { 
v3 = ((S_vec3 *)t_19->p)[it_19];
tn_arr * t_20 = v2->f0;
S_vec3 t_21 = f_unit_model_draft(v3);
if (__builtin_expect(t_20->len == t_20->cap, 0)) tn_grow(t_20, sizeof(S_vec3));
((S_vec3 *)t_20->p)[t_20->len++] = t_21;
}


tn_map * t_22 = tn_map_new(0);
v4 = t_22;
tn_arr * t_23 = f__faces_view_shore_mesh();
v5 = t_23;
tn_side sv0; tn_side_enter(&sv0);
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
{
for (v6 = 0; v6 < 20; v6++) { tn_release(m_24); tn_del_round(dr_25);
int64_t t_26 = ((int64_t)v6 * (int64_t)3);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 10250879257, t_26, v5->len);
int32_t t_27 = ((int32_t *)v5->p)[t_26];
v7 = t_27;
int64_t t_28 = (((int64_t)v6 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v5->len, 0)) tn_panic(1, 10250879258, t_28, v5->len);
int32_t t_29 = ((int32_t *)v5->p)[t_28];
v8 = t_29;
int64_t t_30 = (((int64_t)v6 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v5->len, 0)) tn_panic(1, 10250879259, t_30, v5->len);
int32_t t_31 = ((int32_t *)v5->p)[t_30];
v9 = t_31;
tn_ks = &sv0; tn_ksd = 0;
int32_t t_32 = f__middle_view_shore_mesh(v2, v4, v7, v8);
v10 = t_32;
tn_ks = &sv0; tn_ksd = 0;
int32_t t_33 = f__middle_view_shore_mesh(v2, v4, v8, v9);
v11 = t_33;
tn_ks = &sv0; tn_ksd = 0;
int32_t t_34 = f__middle_view_shore_mesh(v2, v4, v9, v7);
v12 = t_34;
tn_arr * t_35 = tn_arr_new(12, 4, 10250879263);
((int32_t *)t_35->p)[0] = v7;
((int32_t *)t_35->p)[1] = v10;
((int32_t *)t_35->p)[2] = v12;
((int32_t *)t_35->p)[3] = v8;
((int32_t *)t_35->p)[4] = v11;
((int32_t *)t_35->p)[5] = v10;
((int32_t *)t_35->p)[6] = v9;
((int32_t *)t_35->p)[7] = v12;
((int32_t *)t_35->p)[8] = v11;
((int32_t *)t_35->p)[9] = v10;
((int32_t *)t_35->p)[10] = v11;
((int32_t *)t_35->p)[11] = v12;
tn_arr * t_36 = t_35;
for (int64_t it_36 = 0; it_36 < t_36->len; it_36++) { 
v13 = ((int32_t *)t_36->p)[it_36];
tn_arr * t_37 = v2->f1;
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, &sv0);
((int32_t *)t_37->p)[t_37->len++] = v13;
}


}
tn_release(m_24); tn_del_round(dr_25);
}
tn_side_exit(&sv0); tn_del_out(dr_25);
tn_arr * t_38 = v2->f0;
tn_arr * t_39 = t_38;
tn_side sv1; tn_side_enter(&sv1);
char *m_40 = tn_mark();
int64_t dr_41 = tn_del_in();
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) { tn_release(m_40); tn_del_round(dr_41);
v14 = ((S_vec3 *)t_39->p)[it_39];
float t_42 = v14.f0;
float t_43 = v14.f1;
float t_44 = v14.f2;
tn_arr * t_45 = tn_arr_new(3, 4, 10250879265);
((float *)t_45->p)[0] = t_42;
((float *)t_45->p)[1] = t_43;
((float *)t_45->p)[2] = t_44;
tn_arr * t_46 = t_45;
for (int64_t it_46 = 0; it_46 < t_46->len; it_46++) { 
v15 = ((float *)t_46->p)[it_46];
tn_arr * t_47 = v2->f2;
int32_t t_48 = tn_f2i32((f_round(((double)(v15 * (7.0f))))));
if (__builtin_expect(t_47->len == t_47->cap, 0)) tn_grow_in(t_47, 4, &sv1);
((int32_t *)t_47->p)[t_47->len++] = t_48;
}


}
tn_release(m_40); tn_del_round(dr_41);
tn_side_exit(&sv1); tn_del_out(dr_41);
return v2;
}
static void f__stone_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, S_vec3 v2, float v3, float v4, float v5, float v6, int32_t v7) {
S_view_shore_mesh__Pile * v8;
S_view_shore_mesh__Ball * v9;
float v10;
float v11;
int32_t v12;
int32_t v13;
S_vec3 v14;
float v15;
float v16;
float v17;
S_vec3 v18;
tn_arr * v19;
int32_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
S_vec3 v24;
S_vec3 v25;
int32_t v26;
uint8_t v27;
int32_t v28;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f5;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 10250879271, t_2, t_1->len);
tn_arr * t_3 = ((tn_arr * *)t_1->p)[t_2];
int32_t t_4 = f__slot_view_shore_mesh(101);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 10250879271, t_5, t_3->len);
S_view_shore_mesh__Pile * t_6 = ((S_view_shore_mesh__Pile * *)t_3->p)[t_5];
v8 = t_6;
S_view_shore_mesh__Ball * t_7 = v0->f10;
v9 = t_7;
v10 = (f_cos2f(v6));
v11 = (f_sin2f(v6));
tn_arr * t_8 = v8->f0;
int32_t t_9 = t_8->len;
v12 = t_9;
tn_arr * t_10 = v9->f0;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
tn_side sv0; tn_side_enter(&sv0);
char *m_13 = tn_mark();
int64_t dr_14 = tn_del_in();
{
for (v13 = 0; v13 < t_12; v13++) { tn_release(m_13); tn_del_round(dr_14);
tn_arr * t_15 = v9->f0;
int64_t t_16 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 10250879277, t_16, t_15->len);
S_vec3 t_17 = ((S_vec3 *)t_15->p)[t_16];
v14 = t_17;
tn_arr * t_18 = v9->f2;
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v13, 3, &t_19), 0)) tn_panic(217, 10250879278, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_18->len, 0)) tn_panic(1, 10250879278, t_20, t_18->len);
int32_t t_21 = ((int32_t *)t_18->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, v7, &t_22), 0)) tn_panic(217, 10250879278, 0, 0);
tn_arr * t_23 = v9->f2;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v13, 3, &t_24), 0)) tn_panic(217, 10250879278, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 10250879278, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_23->len, 0)) tn_panic(1, 10250879278, t_26, t_23->len);
int32_t t_27 = ((int32_t *)t_23->p)[t_26];
tn_arr * t_28 = v9->f2;
int64_t t_29 = (int64_t)((int32_t)(((((int64_t)v13) * INT64_C(3)) + INT64_C(2))));
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 10250879278, t_29, t_28->len);
int32_t t_30 = ((int32_t *)t_28->p)[t_29];
float t_31 = f_chance_tile_noise(t_22, t_27, ((int32_t)((((int64_t)t_30) + (((int64_t)v7) * INT64_C(3))))));
v15 = ((0.78f) + ((0.32f) * t_31));
float t_32 = v14.f1;
if ((t_32 < (-0.35f))) {
v15 = (v15 * (0.85f));
}
float t_33 = v14.f0;
v16 = ((t_33 * v3) * v15);
float t_34 = v14.f2;
v17 = ((t_34 * v5) * v15);
float t_35 = v2.f0;
float t_36 = v2.f1;
float t_37 = v14.f1;
float t_38 = v2.f2;
S_vec3 t_39 = f_shader_new_vec3_float_float_float(((t_35 + (v16 * v10)) - (v17 * v11)), (t_36 + ((t_37 * v4) * v15)), ((t_38 + (v16 * v11)) + (v17 * v10)));
v18 = t_39;
S_vec3 t_40 = f_shader_new_vec3_float((0.0f));
float t_41 = v18.f0;
float t_42 = v18.f2;
float t_43 = v0->f1;
float t_44 = v18.f1;
float t_45 = v0->f1;
int32_t t_46 = f__tint_view_shore_mesh(v0, 101, v18);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_view_shore_mesh(v8, v18, t_40, (((t_41 + t_42) / t_43) / (3.0f)), ((t_44 / t_45) / (3.0f)), t_46);
}
tn_release(m_13); tn_del_round(dr_14);
}
tn_side_exit(&sv0); tn_del_out(dr_14);
tn_arr * t_47 = v8->f0;
v19 = t_47;
tn_arr * t_48 = v9->f1;
int32_t t_49 = t_48->len;
int32_t t_50 = (t_49 / 3);
tn_side sv1; tn_side_enter(&sv1);
char *m_51 = tn_mark();
int64_t dr_52 = tn_del_in();
{
for (v20 = 0; v20 < t_50; v20++) { tn_release(m_51); tn_del_round(dr_52);
tn_arr * t_53 = v9->f1;
int64_t t_54 = ((int64_t)v20 * (int64_t)3);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 10250879287, t_54, t_53->len);
int32_t t_55 = ((int32_t *)t_53->p)[t_54];
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v12, t_55, &t_56), 0)) tn_panic(217, 10250879287, 0, 0);
v21 = t_56;
tn_arr * t_57 = v9->f1;
int64_t t_58 = (((int64_t)v20 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 10250879288, t_58, t_57->len);
int32_t t_59 = ((int32_t *)t_57->p)[t_58];
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v12, t_59, &t_60), 0)) tn_panic(217, 10250879288, 0, 0);
v22 = t_60;
tn_arr * t_61 = v9->f1;
int64_t t_62 = (((int64_t)v20 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 10250879289, t_62, t_61->len);
int32_t t_63 = ((int32_t *)t_61->p)[t_62];
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v12, t_63, &t_64), 0)) tn_panic(217, 10250879289, 0, 0);
v23 = t_64;
int64_t t_65 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v19->len, 0)) tn_panic(1, 10250879290, t_65, v19->len);
S_model_draft_DraftVertex t_66 = ((S_model_draft_DraftVertex *)v19->p)[t_65];
S_vec3 t_67 = f_place_model_draft(t_66);
v24 = t_67;
int64_t t_68 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v19->len, 0)) tn_panic(1, 10250879291, t_68, v19->len);
S_model_draft_DraftVertex t_69 = ((S_model_draft_DraftVertex *)v19->p)[t_68];
S_vec3 t_70 = f_place_model_draft(t_69);
S_vec3 t_71 = f_shader_sub_vec3_vec3(t_70, v24);
int64_t t_72 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v19->len, 0)) tn_panic(1, 10250879291, t_72, v19->len);
S_model_draft_DraftVertex t_73 = ((S_model_draft_DraftVertex *)v19->p)[t_72];
S_vec3 t_74 = f_place_model_draft(t_73);
S_vec3 t_75 = f_shader_sub_vec3_vec3(t_74, v24);
S_vec3 t_76 = f_shader_fn_cross_vec3_vec3(t_71, t_75);
v25 = t_76;
tn_arr * t_77 = tn_arr_new(3, 4, 10250879292);
((int32_t *)t_77->p)[0] = v21;
((int32_t *)t_77->p)[1] = v22;
((int32_t *)t_77->p)[2] = v23;
tn_arr * t_78 = t_77;
int32_t t_79 = t_78->len;
int64_t l_80 = v19->len; void *d_80 = (void *)v19->p;
for (int64_t it_78 = 0; it_78 < t_79; it_78++) { 
v26 = ((int32_t *)t_78->p)[it_78];
int64_t t_81 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_80, 0)) tn_panic(1, 10250879292, t_81, l_80);
S_model_draft_DraftVertex t_82 = ((S_model_draft_DraftVertex *)d_80)[t_81];
S_vec3 t_83 = f_normal_model_draft(t_82);
S_vec3 t_84 = f_shader_add_vec3_vec3(t_83, v25);
f_set_normal(v19, v26, t_84);
}


S_vec3 t_85 = f_shader_sub_vec3_vec3(v24, v2);
float t_86 = f_shader_fn_dot_vec3_vec3(v25, t_85);
v27 = (t_86 >= (0.0f));
tn_arr * t_87 = v8->f1;
if (__builtin_expect(t_87->len == t_87->cap, 0)) tn_grow_in(t_87, 4, (ks ? ks : &sv1));
((int32_t *)t_87->p)[t_87->len++] = v21;
tn_arr * t_88 = v8->f1;
int32_t t_89;
uint8_t t_90 = v27;
switch (t_90) {
case INT64_C(1):
{
t_89 = v22;
break;
}
default: {
t_89 = v23;
break;
}
}
if (__builtin_expect(t_88->len == t_88->cap, 0)) tn_grow_in(t_88, 4, (ks ? ks : &sv1));
((int32_t *)t_88->p)[t_88->len++] = t_89;
tn_arr * t_91 = v8->f1;
int32_t t_92;
uint8_t t_93 = v27;
switch (t_93) {
case INT64_C(1):
{
t_92 = v23;
break;
}
default: {
t_92 = v22;
break;
}
}
if (__builtin_expect(t_91->len == t_91->cap, 0)) tn_grow_in(t_91, 4, (ks ? ks : &sv1));
((int32_t *)t_91->p)[t_91->len++] = t_92;
}
tn_release(m_51); tn_del_round(dr_52);
}
tn_side_exit(&sv1); tn_del_out(dr_52);
int32_t t_94 = v19->len;
int32_t t_95 = t_94;
int64_t l_96 = v19->len; void *d_96 = (void *)v19->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v12, t_95, l_96), 1, 1.0)) {
for (v28 = v12; v28 < t_95; v28++) { 
S_model_draft_DraftVertex t_97 = ((S_model_draft_DraftVertex *)d_96)[(int64_t)v28];
S_vec3 t_98 = f_normal_model_draft(t_97);
S_vec3 t_99 = f_unit_model_draft(t_98);
f_set_normal(v19, v28, t_99);
}
} else {
for (v28 = v12; v28 < t_95; v28++) { 
int64_t t_100 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_96, 0)) tn_panic(1, 10250879298, t_100, l_96);
S_model_draft_DraftVertex t_101 = ((S_model_draft_DraftVertex *)d_96)[t_100];
S_vec3 t_102 = f_normal_model_draft(t_101);
S_vec3 t_103 = f_unit_model_draft(t_102);
f_set_normal(v19, v28, t_103);
}

}

}
static inline S_view_shores2_ShorePoint f__spot_view_shore_mesh(S_view_shore_mesh__Way * v0, float v1) {
int32_t v2;
int32_t v3;
int32_t v4;
S_view_shores2_ShorePoint v5;
S_view_shores2_ShorePoint v6;
float v7;
float v8;
float v9;
float v10;
v2 = 0;
int32_t t_1 = v0->f2;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(t_1, 2, &t_2), 0)) tn_panic(217, 10250879313, 0, 0);
v3 = t_2;
for (;;) { 
if (!(v2 < v3)) break;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_3), 0)) tn_panic(217, 10250879315, 0, 0);
v4 = (t_3 / 2);
tn_arr * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v4, &t_6), 0)) tn_panic(217, 10250879316, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 10250879316, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_4->len, 0)) tn_panic(1, 10250879316, t_8, t_4->len);
float t_9 = ((S_view_shores2_ShorePoint *)t_4->p)[t_8].f4;
if (((uint8_t)tn_lt_f32(t_9, v1))) {
v2 = (v4 + 1);
} else {
v3 = v4;
}
}


tn_arr * t_10 = v0->f0;
int32_t t_11 = v0->f1;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v2, &t_12), 0)) tn_panic(217, 10250879318, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_10->len, 0)) tn_panic(1, 10250879318, t_13, t_10->len);
S_view_shores2_ShorePoint t_14 = ((S_view_shores2_ShorePoint *)t_10->p)[t_13];
v5 = t_14;
tn_arr * t_15 = v0->f0;
int32_t t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v2, &t_17), 0)) tn_panic(217, 10250879319, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 1, &t_18), 0)) tn_panic(217, 10250879319, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_15->len, 0)) tn_panic(1, 10250879319, t_19, t_15->len);
S_view_shores2_ShorePoint t_20 = ((S_view_shores2_ShorePoint *)t_15->p)[t_19];
v6 = t_20;
float t_21;
float t_22 = v6.f4;
float t_23 = v5.f4;
uint8_t t_24 = ((uint8_t)tn_lt_f32(t_23, t_22));
switch (t_24) {
case INT64_C(1):
{
float t_25 = v5.f4;
float t_26 = v6.f4;
float t_27 = v5.f4;
float t_28 = f_limit_view_shores(((v1 - t_25) / (t_26 - t_27)), (0.0f), (1.0f));
t_21 = t_28;
break;
}
default: {
t_21 = (0.0f);
break;
}
}
v7 = t_21;
float t_29 = v5.f2;
float t_30 = v6.f2;
float t_31 = v5.f2;
v8 = (t_29 + ((t_30 - t_31) * v7));
float t_32 = v5.f3;
float t_33 = v6.f3;
float t_34 = v5.f3;
v9 = (t_32 + ((t_33 - t_34) * v7));
float t_35 = f_far_view_shores(v8, v9);
v10 = t_35;
float t_36 = v5.f0;
float t_37 = v6.f0;
float t_38 = v5.f0;
float t_39 = v5.f1;
float t_40 = v6.f1;
float t_41 = v5.f1;
uint8_t t_42;
uint8_t t_43 = (v7 < (0.5f));
switch (t_43) {
case INT64_C(1):
{
uint8_t t_44 = v5.f5;
t_42 = t_44;
break;
}
default: {
uint8_t t_45 = v6.f5;
t_42 = t_45;
break;
}
}
S_view_shores2_ShorePoint t_46 = (S_view_shores2_ShorePoint){ .f0 = (t_36 + ((t_37 - t_38) * v7)), .f1 = (t_39 + ((t_40 - t_41) * v7)), .f2 = (v8 / v10), .f3 = (v9 / v10), .f4 = v1, .f5 = t_42 };
return t_46;
}
static inline S_view_shores2_ShorePoint f__near_view_shore_mesh(S_view_shore_mesh__Way * v0, float v1) {
float v2;
float t_1 = tn_max_f32((0.0f), (v1 - (0.2f)));
v2 = t_1;
float t_2 = v0->f3;
float t_3 = tn_min_f32(t_2, (v1 + (0.2f)));
if (((t_3 - v2) < (0.1f))) {
return ((S_view_shores2_ShorePoint){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f), .f4 = (0.0f), .f5 = 1 });
}
S_view_shores2_ShorePoint t_4 = f__spot_view_shore_mesh(v0, v2);
return t_4;
}
static tn_arr * f__stations_view_shore_mesh(S_view_shore_mesh__Way * v0, float v1, float v2) {
float v3;
float v4;
tn_arr * v5;
int32_t v6;
S_view_shores2_ShorePoint v7;
float t_1 = tn_max_f32((0.0f), v1);
v3 = t_1;
float t_2 = v0->f3;
float t_3 = tn_min_f32(t_2, v2);
v4 = t_3;
if (((v4 - v3) < (0.1f))) {
tn_arr * t_4 = tn_arr_new(0, sizeof(S_view_shores2_ShorePoint), 10250879336);
return t_4;
}
S_view_shores2_ShorePoint t_5 = f__spot_view_shore_mesh(v0, v3);
tn_arr * t_6 = tn_arr_new(1, sizeof(S_view_shores2_ShorePoint), 10250879337);
((S_view_shores2_ShorePoint *)t_6->p)[0] = t_5;
v5 = t_6;
int32_t t_7 = v0->f1;
int32_t t_8 = v0->f1;
int32_t t_9 = v0->f2;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_8, t_9, &t_10), 0)) tn_panic(217, 10250879338, 0, 0);
int32_t t_11 = t_10;
{
for (v6 = t_7; v6 < t_11; v6++) { 
tn_arr * t_12 = v0->f0;
int64_t t_13 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 10250879339, t_13, t_12->len);
S_view_shores2_ShorePoint t_14 = ((S_view_shores2_ShorePoint *)t_12->p)[t_13];
v7 = t_14;
float t_15 = v7.f4;
uint8_t t_16 = ((uint8_t)tn_lt_f32((v3 + (0.05f)), t_15));
if (t_16) {
float t_17 = v7.f4;
t_16 = ((uint8_t)tn_lt_f32(t_17, (v4 - (0.05f))));
}
if (t_16) {
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_view_shores2_ShorePoint));
((S_view_shores2_ShorePoint *)v5->p)[v5->len++] = v7;
}
}

}

S_view_shores2_ShorePoint t_18 = f__spot_view_shore_mesh(v0, v4);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_view_shores2_ShorePoint));
((S_view_shores2_ShorePoint *)v5->p)[v5->len++] = t_18;
return v5;
}
static inline S_vec3 f__at_view_shore_mesh(S_view_shores2_ShorePoint v0, float v1, float v2) {
float t_1 = v0.f0;
float t_2 = v0.f2;
float t_3 = v0.f1;
float t_4 = v0.f3;
S_vec3 t_5 = f_shader_new_vec3_float_float_float((t_1 + (t_2 * v1)), v2, (t_3 + (t_4 * v1)));
return t_5;
}
static inline S_vec3 f__along_view_shore_mesh(S_view_shores2_ShorePoint v0) {
float t_1 = v0.f3;
float t_2 = v0.f2;
S_vec3 t_3 = f_shader_new_vec3_float_float_float(t_1, (0.0f), ((0.0f) - t_2));
return t_3;
}
static inline S_vec3 f__inland(S_view_shores2_ShorePoint v0) {
float t_1 = v0.f2;
float t_2 = v0.f3;
S_vec3 t_3 = f_shader_new_vec3_float_float_float(t_1, (0.0f), t_2);
return t_3;
}
static inline float f__ground_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, float v2) {
void * v3;
float v4;
S_view_shore_mesh_Shores * t_1 = v0->f0;
uint8_t t_2 = t_1->f7;
if ((!t_2)) {
return (0.0f);
}
S_view_shore_mesh_Shores * t_3 = v0->f0;
void * t_4 = t_3->f6;
v3 = t_4;
float t_5 = v1.f0;
float t_6 = v1.f2;
float t_7 = v1.f1;
float t_8 = v1.f3;
float t_9 = ((float (*)(void *, float, float))*(void **)v3)(v3, (t_5 + (t_6 * v2)), (t_7 + (t_8 * v2)));
v4 = t_9;
return v4;
}
static inline float f__land_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1) {
float t_1 = f__ground_view_shore_mesh(v0, v1, (1.6f));
float t_2 = v0->f2;
float t_3 = v0->f1;
float t_4 = tn_max_f32(t_1, (t_2 + ((0.05f) * t_3)));
return t_4;
}
static inline S_view_shore_mesh__Cut * f__cut_view_shore_mesh(void) {
tn_arr * t_1 = tn_arr_fill(10, &(float){ (0.0f) }, 4, 10250879368);
tn_arr * t_2 = tn_arr_fill(10, &(float){ (0.0f) }, 4, 10250879368);
tn_arr * t_3 = tn_arr_fill(10, &(int32_t){ 0 }, 4, 10250879368);
S_view_shore_mesh__Cut * t_4 = tn_alloc(sizeof(S_view_shore_mesh__Cut));
t_4->f0 = t_1;
t_4->f1 = t_2;
t_4->f2 = t_3;
t_4->f3 = 0;
return t_4;
}
static inline void f__add_view_shore_mesh(S_view_shore_mesh__Cut * v0, float v1, float v2, int32_t v3) {
tn_arr * t_1 = v0->f0;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 10250879371, t_3, t_1->len);
((float *)t_1->p)[t_3] = v1;
tn_arr * t_4 = v0->f1;
int32_t t_5 = v0->f3;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 10250879372, t_6, t_4->len);
((float *)t_4->p)[t_6] = v2;
tn_arr * t_7 = v0->f2;
int32_t t_8 = v0->f3;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 10250879373, t_9, t_7->len);
((int32_t *)t_7->p)[t_9] = v3;
int32_t t_10 = v0->f3;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 10250879374, 0, 0);
v0->f3 = t_11;
}
static inline float f__coping(S_view_shore_mesh__Work * v0, S_view_shores2_ShoreLook v1, float v2) {
float t_1 = v0->f1;
float t_2 = v0->f1;
float t_3 = v0->f2;
float t_4 = v1.f0;
float t_5 = v0->f1;
float t_6 = tn_max_f32((((v2 + ((0.03f) * t_1)) + (0.004f)) + ((0.15f) * t_2)), (t_3 + (t_4 * t_5)));
return t_6;
}
static void f__quay(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Cut * v1, S_view_shores2_ShoreLook v2, S_view_shores2_ShorePoint v3) {
float v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float t_1 = v0->f1;
v4 = t_1;
float t_2 = f__land_view_shore_mesh(v0, v3);
v5 = t_2;
v6 = ((v5 + ((0.03f) * v4)) + (0.004f));
float t_3 = f__coping(v0, v2, v5);
v7 = t_3;
v8 = ((0.55f) * v4);
float t_4 = v2.f3;
float t_5 = tn_max_f32((t_4 * v4), (v8 + ((0.5f) * v4)));
float t_6 = tn_max_f32(t_5, (1.5f));
v9 = t_6;
float t_7 = v0->f2;
float t_8 = v2.f0;
float t_9 = tn_min_f32((t_8 + (2.0f)), (3.0f));
int32_t t_10 = v2.f14;
f__add_view_shore_mesh(v1, ((-0.02f) * v4), (t_7 - (t_9 * v4)), t_10);
int32_t t_11 = v2.f13;
if ((t_11 == 2)) {
float t_12 = v2.f1;
v10 = (v7 + (t_12 * v4));
int32_t t_13 = v2.f14;
f__add_view_shore_mesh(v1, (0.0f), v7, t_13);
f__add_view_shore_mesh(v1, (0.0f), v10, 1);
int32_t t_14 = v2.f14;
f__add_view_shore_mesh(v1, ((0.45f) * v4), v10, t_14);
int32_t t_15 = v2.f15;
f__add_view_shore_mesh(v1, ((0.45f) * v4), v6, t_15);
} else {
f__add_view_shore_mesh(v1, (0.0f), v7, 1);
f__add_view_shore_mesh(v1, v8, v7, 1);
int32_t t_16 = v2.f15;
f__add_view_shore_mesh(v1, v8, v6, t_16);
}
f__add_view_shore_mesh(v1, v9, v6, 7);
f__add_view_shore_mesh(v1, (v9 + ((0.12f) * v4)), (v5 + (0.001f)), 7);
}
static void f__cliff_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Cut * v1, S_view_shores2_ShoreLook v2, S_view_shore_mesh__Way * v3, S_view_shores2_ShorePoint v4, float v5, float v6, uint8_t v7, uint8_t v8) {
float v9;
float v10;
float v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
float v18;
float t_1 = v0->f1;
v9 = t_1;
float t_2 = f__land_view_shore_mesh(v0, v4);
v10 = t_2;
int32_t t_3 = v3->f4;
int32_t t_4 = v3->f5;
float t_5 = v4.f4;
float t_6 = f_cliff_height(v2, t_3, t_4, t_5, v5, v6, v7, v8);
v11 = (t_6 * v9);
float t_7 = v2.f7;
float t_8 = v2.f8;
float t_9 = v2.f7;
float t_10 = v4.f4;
int32_t t_11 = v3->f4;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(t_11, 7, &t_12), 0)) tn_panic(217, 10250879408, 0, 0);
int32_t t_13 = v3->f5;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_12, t_13, &t_14), 0)) tn_panic(217, 10250879408, 0, 0);
float t_15 = f_wave((t_10 / (17.0f)), t_14);
v12 = (((t_7 + ((t_8 - t_9) * t_15)) * (3.1415927f)) / (180.0f));
v13 = (f_tanf(v12));
v14 = (((v11 / v9) / v13) * v9);
float t_16 = v4.f4;
int32_t t_17 = v3->f4;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 3, &t_18), 0)) tn_panic(217, 10250879411, 0, 0);
float t_19 = f_wave((t_16 / (3.0f)), t_18);
v15 = (((t_19 - (0.5f)) * (0.9f)) * v9);
float t_20 = v4.f4;
int32_t t_21 = v3->f4;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 9, &t_22), 0)) tn_panic(217, 10250879412, 0, 0);
float t_23 = f_wave((t_20 / (2.3f)), t_22);
v16 = (((t_23 - (0.5f)) * (1.1f)) * v9);
float t_24 = v2.f9;
v17 = (v14 + (t_24 * v9));
v18 = (v11 * (1.4f));
float t_25 = v0->f2;
int32_t t_26 = v2.f16;
f__add_view_shore_mesh(v1, ((-1.6f) * v9), (t_25 - ((1.6f) * v9)), t_26);
float t_27 = v0->f2;
int32_t t_28 = v2.f16;
f__add_view_shore_mesh(v1, (((-0.25f) * v9) + (v15 * (0.3f))), (t_27 - ((0.05f) * v9)), t_28);
int32_t t_29 = v2.f16;
f__add_view_shore_mesh(v1, ((v14 * (0.3f)) + v15), (v10 + (v11 * (0.35f))), t_29);
int32_t t_30 = v2.f16;
f__add_view_shore_mesh(v1, ((v14 * (0.65f)) + v16), (v10 + (v11 * (0.72f))), t_30);
int32_t t_31 = v2.f16;
f__add_view_shore_mesh(v1, v14, (v10 + v11), t_31);
int32_t t_32 = v2.f17;
f__add_view_shore_mesh(v1, (v14 + ((0.6f) * v9)), ((v10 + v11) + ((0.12f) * v9)), t_32);
int32_t t_33 = v2.f17;
f__add_view_shore_mesh(v1, v17, (v10 + (v11 * (0.95f))), t_33);
float t_34 = f__ground_view_shore_mesh(v0, v4, (v17 + (v18 * (0.5f))));
float t_35 = tn_max_f32((v10 + (v11 * (0.45f))), (t_34 + (0.01f)));
int32_t t_36 = v2.f17;
f__add_view_shore_mesh(v1, (v17 + (v18 * (0.5f))), t_35, t_36);
float t_37 = f__ground_view_shore_mesh(v0, v4, (v17 + v18));
int32_t t_38 = v2.f17;
f__add_view_shore_mesh(v1, (v17 + v18), (t_37 + (0.004f)), t_38);
float t_39 = f__ground_view_shore_mesh(v0, v4, ((v17 + v18) + ((0.5f) * v9)));
int32_t t_40 = v2.f17;
f__add_view_shore_mesh(v1, ((v17 + v18) + ((0.5f) * v9)), (t_39 - ((0.04f) * v9)), t_40);
}
static inline float f__over_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, float v2) {
float t_1 = f__ground_view_shore_mesh(v0, v1, v2);
float t_2 = v0->f2;
float t_3 = tn_max_f32(t_1, t_2);
float t_4 = v0->f1;
return (t_3 + ((0.05f) * t_4));
}
static void f__beach(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Cut * v1, S_view_shores2_ShoreLook v2, S_view_shore_mesh__Way * v3, S_view_shores2_ShorePoint v4) {
float v5;
float v6;
double v7;
float t_1 = v0->f1;
v5 = t_1;
int32_t t_2 = v3->f4;
int32_t t_3 = v3->f5;
float t_4 = v4.f4;
float t_5 = f_beach_width(v2, t_2, t_3, t_4);
v6 = (t_5 * v5);
uint8_t t_6 = v2.f12;
if ((t_6 == 3)) {
float t_7 = v0->f2;
int32_t t_8 = v2.f18;
f__add_view_shore_mesh(v1, ((-1.0f) * v5), (t_7 - ((0.14f) * v5)), t_8);
float t_9 = v0->f2;
int32_t t_10 = v2.f18;
f__add_view_shore_mesh(v1, (0.0f), (t_9 + (0.004f)), t_10);
float t_11 = f__over_view_shore_mesh(v0, v4, (v6 * (0.35f)));
int32_t t_12 = v2.f18;
f__add_view_shore_mesh(v1, (v6 * (0.35f)), t_11, t_12);
float t_13 = f__over_view_shore_mesh(v0, v4, (v6 * (0.7f)));
int32_t t_14 = v2.f18;
f__add_view_shore_mesh(v1, (v6 * (0.7f)), t_13, t_14);
float t_15 = f__ground_view_shore_mesh(v0, v4, ((v6 * (0.7f)) + ((0.6f) * v5)));
int32_t t_16 = v2.f18;
f__add_view_shore_mesh(v1, ((v6 * (0.7f)) + ((0.6f) * v5)), (t_15 - ((0.06f) * v5)), t_16);
return;
}
float t_17 = v0->f2;
int32_t t_18 = v2.f18;
f__add_view_shore_mesh(v1, ((-1.2f) * v5), (t_17 - ((0.15f) * v5)), t_18);
float t_19 = v0->f2;
int32_t t_20 = v2.f18;
f__add_view_shore_mesh(v1, (0.0f), (t_19 + (0.004f)), t_20);
tn_arr * t_21 = tn_del_arr_new(0, 3, 8, 3680, 10250879443);
((double *)t_21->p)[0] = (0.15);
((double *)t_21->p)[1] = (0.4);
((double *)t_21->p)[2] = (0.7);
tn_arr * t_22 = t_21;
for (int64_t it_22 = 0; it_22 < t_22->len; it_22++) { 
v7 = ((double *)t_22->p)[it_22];
float t_23 = f__over_view_shore_mesh(v0, v4, (v6 * ((float)v7)));
int32_t t_24 = v2.f18;
f__add_view_shore_mesh(v1, (v6 * ((float)v7)), t_23, t_24);
}


float t_25 = f__over_view_shore_mesh(v0, v4, v6);
int32_t t_26 = v2.f18;
f__add_view_shore_mesh(v1, v6, t_25, t_26);
float t_27 = f__ground_view_shore_mesh(v0, v4, (v6 + ((0.8f) * v5)));
int32_t t_28 = v2.f18;
f__add_view_shore_mesh(v1, (v6 + ((0.8f) * v5)), (t_27 - ((0.05f) * v5)), t_28);
}
static void f__loft(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, S_view_shore_mesh__Cut * v2, S_view_shores2_ShorePoint v3, S_view_shore_mesh__Cut * v4) {
int32_t v5;
float v6;
float v7;
int32_t v8;
int32_t v9;
float v10;
S_vec3 v11;
S_vec3 v12;
S_vec3 v13;
S_vec3 v14;
float v15;
float v16;
float v17;
float v18;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
float t_2 = v3.f0;
float t_3 = v1.f1;
float t_4 = v3.f1;
tn_ks = ks; tn_ksd = 0;
int32_t t_5 = f__piece_view_shore_mesh(v0, ((t_1 + t_2) * (0.5f)), ((t_3 + t_4) * (0.5f)));
v5 = t_5;
v6 = (0.0f);
v7 = (0.0f);
int32_t t_6 = v2->f3;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 10250879453, 0, 0);
int32_t t_8 = t_7;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v8 = 0; v8 < t_8; v8++) { tn_release(m_9); tn_del_round(dr_10);
tn_arr * t_11 = v2->f2;
int64_t t_12 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 10250879454, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
v9 = t_13;
float t_14;
uint8_t t_15 = (v9 == 101);
switch (t_15) {
case INT64_C(1):
{
t_14 = (11.0f);
break;
}
default: {
float t_16;
uint8_t t_17 = (v9 == 102);
switch (t_17) {
case INT64_C(1):
{
t_16 = (7.0f);
break;
}
default: {
t_16 = (4.0f);
break;
}
}
t_14 = t_16;
break;
}
}
v10 = t_14;
tn_arr * t_18 = v2->f0;
int64_t t_19 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 10250879456, t_19, t_18->len);
float t_20 = ((float *)t_18->p)[t_19];
tn_arr * t_21 = v2->f1;
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 10250879456, t_22, t_21->len);
float t_23 = ((float *)t_21->p)[t_22];
S_vec3 t_24 = f__at_view_shore_mesh(v1, t_20, t_23);
v11 = t_24;
tn_arr * t_25 = v2->f0;
int64_t t_26 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 10250879457, t_26, t_25->len);
float t_27 = ((float *)t_25->p)[t_26];
tn_arr * t_28 = v2->f1;
int64_t t_29 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 10250879457, t_29, t_28->len);
float t_30 = ((float *)t_28->p)[t_29];
S_vec3 t_31 = f__at_view_shore_mesh(v1, t_27, t_30);
v12 = t_31;
tn_arr * t_32 = v4->f0;
int64_t t_33 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 10250879458, t_33, t_32->len);
float t_34 = ((float *)t_32->p)[t_33];
tn_arr * t_35 = v4->f1;
int64_t t_36 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 10250879458, t_36, t_35->len);
float t_37 = ((float *)t_35->p)[t_36];
S_vec3 t_38 = f__at_view_shore_mesh(v3, t_34, t_37);
v13 = t_38;
tn_arr * t_39 = v4->f0;
int64_t t_40 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 10250879459, t_40, t_39->len);
float t_41 = ((float *)t_39->p)[t_40];
tn_arr * t_42 = v4->f1;
int64_t t_43 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 10250879459, t_43, t_42->len);
float t_44 = ((float *)t_42->p)[t_43];
S_vec3 t_45 = f__at_view_shore_mesh(v3, t_41, t_44);
v14 = t_45;
S_vec3 t_46 = f_shader_sub_vec3_vec3(v12, v11);
float t_47 = f_shader_fn_length_vec3(t_46);
float t_48 = v0->f1;
v15 = ((t_47 / t_48) / v10);
S_vec3 t_49 = f_shader_sub_vec3_vec3(v14, v13);
float t_50 = f_shader_fn_length_vec3(t_49);
float t_51 = v0->f1;
v16 = ((t_50 / t_51) / v10);
uint8_t t_52 = (v15 < (1e-5f));
if (t_52) {
t_52 = (v16 < (1e-5f));
}
if (t_52) {
continue;
}
float t_53 = v1.f4;
v17 = (t_53 / v10);
float t_54 = v3.f4;
v18 = (t_54 / v10);
S_view_shore_mesh__Uv t_55 = f__uv_view_shore_mesh(v17, v6);
S_view_shore_mesh__Uv t_56 = f__uv_view_shore_mesh(v18, v7);
S_view_shore_mesh__Uv t_57 = f__uv_view_shore_mesh(v18, (v7 + v16));
S_view_shore_mesh__Uv t_58 = f__uv_view_shore_mesh(v17, (v6 + v15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_view_shore_mesh(v0, v5, v9, v11, v13, v14, v12, t_55, t_56, t_57, t_58);
v6 = (v6 + v15);
v7 = (v7 + v16);
}
tn_release(m_9); tn_del_round(dr_10);
}
tn_side_exit(&sv0); tn_del_out(dr_10);
}
static void f__close_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, S_view_shore_mesh__Cut * v2, uint8_t v3) {
int32_t v4;
float v5;
int32_t v6;
float v7;
float v8;
S_vec3 v9;
S_vec3 v10;
S_vec3 v11;
S_vec3 v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
float t_2 = v1.f1;
tn_ks = ks; tn_ksd = 0;
int32_t t_3 = f__piece_view_shore_mesh(v0, t_1, t_2);
v4 = t_3;
float t_4 = v0->f2;
v5 = (t_4 - (0.5f));
int32_t t_5 = v2->f3;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 10250879475, 0, 0);
int32_t t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
{
for (v6 = 0; v6 < t_7; v6++) { tn_release(m_8); tn_del_round(dr_9);
tn_arr * t_10 = v2->f0;
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 10250879476, t_11, t_10->len);
float t_12 = ((float *)t_10->p)[t_11];
v7 = t_12;
tn_arr * t_13 = v2->f0;
int64_t t_14 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 10250879477, t_14, t_13->len);
float t_15 = ((float *)t_13->p)[t_14];
v8 = t_15;
tn_arr * t_16 = v2->f1;
int64_t t_17 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 10250879478, t_17, t_16->len);
float t_18 = ((float *)t_16->p)[t_17];
S_vec3 t_19 = f__at_view_shore_mesh(v1, v7, t_18);
v9 = t_19;
tn_arr * t_20 = v2->f1;
int64_t t_21 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 10250879479, t_21, t_20->len);
float t_22 = ((float *)t_20->p)[t_21];
S_vec3 t_23 = f__at_view_shore_mesh(v1, v8, t_22);
v10 = t_23;
tn_arr * t_24 = v2->f1;
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 10250879480, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
float t_27 = tn_min_f32(v5, t_26);
S_vec3 t_28 = f__at_view_shore_mesh(v1, v7, t_27);
v11 = t_28;
tn_arr * t_29 = v2->f1;
int64_t t_30 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 10250879481, t_30, t_29->len);
float t_31 = ((float *)t_29->p)[t_30];
float t_32 = tn_min_f32(v5, t_31);
S_vec3 t_33 = f__at_view_shore_mesh(v1, v8, t_32);
v12 = t_33;
if (v3) {
tn_arr * t_34 = v2->f2;
int64_t t_35 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 10250879483, t_35, t_34->len);
int32_t t_36 = ((int32_t *)t_34->p)[t_35];
S_view_shore_mesh__Uv t_37 = f__uv_view_shore_mesh(v7, (0.0f));
S_view_shore_mesh__Uv t_38 = f__uv_view_shore_mesh(v8, (0.0f));
S_view_shore_mesh__Uv t_39 = f__uv_view_shore_mesh(v8, (1.0f));
S_view_shore_mesh__Uv t_40 = f__uv_view_shore_mesh(v7, (1.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_view_shore_mesh(v0, v4, t_36, v11, v12, v10, v9, t_37, t_38, t_39, t_40);
} else {
tn_arr * t_41 = v2->f2;
int64_t t_42 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 10250879485, t_42, t_41->len);
int32_t t_43 = ((int32_t *)t_41->p)[t_42];
S_view_shore_mesh__Uv t_44 = f__uv_view_shore_mesh(v8, (0.0f));
S_view_shore_mesh__Uv t_45 = f__uv_view_shore_mesh(v7, (0.0f));
S_view_shore_mesh__Uv t_46 = f__uv_view_shore_mesh(v7, (1.0f));
S_view_shore_mesh__Uv t_47 = f__uv_view_shore_mesh(v8, (1.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_view_shore_mesh(v0, v4, t_43, v12, v11, v9, v10, t_44, t_45, t_46, t_47);
}
}
tn_release(m_8); tn_del_round(dr_9);
}
tn_side_exit(&sv0); tn_del_out(dr_9);
}
static void f__foam_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shores2_ShorePoint v1, S_view_shores2_ShorePoint v2, float v3, float v4, float v5) {
S_view_shores2_ShorePoint v6;
S_view_shores2_ShorePoint v7;
float v8;
int32_t v9;
int32_t v10;
float v11;
S_view_shore_mesh__Pile * v12;
int32_t v13;
float v14;
float v15;
S_vec3 v16;
S_vec3 v17;
S_vec3 v18;
S_vec3 v19;
S_vec3 v20;
float v21;
int32_t v22;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_shores2_ShorePoint t_1;
uint8_t t_2 = v0->f9;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v2;
break;
}
default: {
t_1 = v1;
break;
}
}
v6 = t_1;
S_view_shores2_ShorePoint t_4;
uint8_t t_5 = v0->f9;
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = v1;
break;
}
default: {
t_4 = v2;
break;
}
}
v7 = t_4;
float t_7 = v0->f2;
v8 = (t_7 + (0.012f));
v9 = 16777215;
int32_t t_8 = f__byte_view_shore_mesh(v5);
v10 = (16777215 | ((int32_t)((uint32_t)t_8 << (24 & 31))));
v11 = ((v3 + v4) * (0.5f));
S_view_shore_mesh__Pile * t_9 = v0->f6;
v12 = t_9;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v13 = 0; v13 < 2; v13++) { tn_release(m_10); tn_del_round(dr_11);
float t_12;
uint8_t t_13 = (v13 == 0);
switch (t_13) {
case INT64_C(1):
{
t_12 = v3;
break;
}
default: {
t_12 = v11;
break;
}
}
v14 = t_12;
float t_14;
uint8_t t_15 = (v13 == 0);
switch (t_15) {
case INT64_C(1):
{
t_14 = v11;
break;
}
default: {
t_14 = v4;
break;
}
}
v15 = t_14;
S_vec3 t_16 = f__at_view_shore_mesh(v6, v14, v8);
v16 = t_16;
S_vec3 t_17 = f__at_view_shore_mesh(v7, v14, v8);
v17 = t_17;
S_vec3 t_18 = f__at_view_shore_mesh(v7, v15, v8);
v18 = t_18;
S_vec3 t_19 = f__at_view_shore_mesh(v6, v15, v8);
v19 = t_19;
S_vec3 t_20 = f__front(v16, v17, v18, v19);
v20 = t_20;
v21 = (((float)v13) * (0.5f));
tn_arr * t_21 = v12->f0;
int32_t t_22 = t_21->len;
v22 = t_22;
float t_23 = v6.f4;
int32_t t_24;
uint8_t t_25 = (v13 == 0);
switch (t_25) {
case INT64_C(1):
{
t_24 = v9;
break;
}
default: {
t_24 = v10;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_view_shore_mesh(v12, v16, v20, (t_23 / (6.0f)), v21, t_24);
float t_26 = v7.f4;
int32_t t_27;
uint8_t t_28 = (v13 == 0);
switch (t_28) {
case INT64_C(1):
{
t_27 = v9;
break;
}
default: {
t_27 = v10;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_view_shore_mesh(v12, v17, v20, (t_26 / (6.0f)), v21, t_27);
float t_29 = v7.f4;
int32_t t_30;
uint8_t t_31 = (v13 == 0);
switch (t_31) {
case INT64_C(1):
{
t_30 = v10;
break;
}
default: {
t_30 = v9;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_view_shore_mesh(v12, v18, v20, (t_29 / (6.0f)), (v21 + (0.5f)), t_30);
float t_32 = v6.f4;
int32_t t_33;
uint8_t t_34 = (v13 == 0);
switch (t_34) {
case INT64_C(1):
{
t_33 = v10;
break;
}
default: {
t_33 = v9;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_view_shore_mesh(v12, v19, v20, (t_32 / (6.0f)), (v21 + (0.5f)), t_33);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__six_view_shore_mesh(v12, v22);
}
tn_release(m_10); tn_del_round(dr_11);
}
tn_side_exit(&sv0); tn_del_out(dr_11);
}
static void f__section_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1, S_view_shores2_ShorePoint v2, S_view_shore_mesh__Cut * v3) {
v3->f3 = 0;
uint8_t t_1 = v1->f0.f12;
if ((t_1 == 0)) {
S_view_shores2_ShoreLook t_2 = v1->f0;
f__quay(v0, v3, t_2, v2);
} else {
uint8_t t_3 = v1->f0.f12;
if ((t_3 == 1)) {
S_view_shores2_ShoreLook t_4 = v1->f0;
S_view_shore_mesh__Way * t_5 = v1->f1;
float t_6 = v1->f2;
float t_7 = v1->f3;
uint8_t t_8 = v1->f6;
uint8_t t_9 = v1->f7;
f__cliff_view_shore_mesh(v0, v3, t_4, t_5, v2, t_6, t_7, t_8, t_9);
} else {
S_view_shores2_ShoreLook t_10 = v1->f0;
S_view_shore_mesh__Way * t_11 = v1->f1;
f__beach(v0, v3, t_10, t_11, v2);
}
}
}
static inline uint8_t f__by_stairs(S_view_shore_mesh__Span * v0, float v1, float v2) {
float v3;
tn_arr * t_1 = v0->f8;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v3 = ((float *)t_2->p)[it_2];
float t_4 = (v1 - v3);
float t_5 = fabsf(t_4);
if (((uint8_t)tn_lt_f32(t_5, v2))) {
return 1;
}
}


return 0;
}
static void f__rail(S_view_shore_mesh__Work * v0, S_view_shores2_ShoreLook v1, S_view_shores2_ShorePoint v2, S_view_shores2_ShorePoint v3, float v4) {
int32_t v5;
float v6;
float v7;
float v8;
float v9;
S_view_shore_mesh__Uv v10;
S_view_shore_mesh__Uv v11;
S_view_shore_mesh__Uv v12;
S_view_shore_mesh__Uv v13;
int32_t v14;
float v15;
float v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v2.f0;
float t_2 = v2.f1;
tn_ks = ks; tn_ksd = 0;
int32_t t_3 = f__piece_view_shore_mesh(v0, t_1, t_2);
v5 = t_3;
float t_4 = v0->f1;
v6 = t_4;
v7 = ((0.03f) * v6);
v8 = (((0.27f) * v6) - v7);
v9 = (((0.27f) * v6) + v7);
S_view_shore_mesh__Uv t_5 = f__uv_view_shore_mesh((0.0f), (0.0f));
v10 = t_5;
S_view_shore_mesh__Uv t_6 = f__uv_view_shore_mesh((1.0f), (0.0f));
v11 = t_6;
S_view_shore_mesh__Uv t_7 = f__uv_view_shore_mesh((1.0f), (1.0f));
v12 = t_7;
S_view_shore_mesh__Uv t_8 = f__uv_view_shore_mesh((0.0f), (1.0f));
v13 = t_8;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v14 = 0; v14 < 2; v14++) { tn_release(m_9); tn_del_round(dr_10);
float t_11;
uint8_t t_12 = (v14 == 0);
switch (t_12) {
case INT64_C(1):
{
float t_13 = v1.f1;
t_11 = (t_13 * v6);
break;
}
default: {
float t_14 = v1.f1;
t_11 = ((t_14 * v6) * (0.5f));
break;
}
}
v15 = t_11;
v16 = (v4 + v15);
v17 = (v16 - ((2.0f) * v7));
S_vec3 t_15 = f__at_view_shore_mesh(v2, v8, v16);
S_vec3 t_16 = f__at_view_shore_mesh(v3, v8, v16);
S_vec3 t_17 = f__at_view_shore_mesh(v3, v9, v16);
S_vec3 t_18 = f__at_view_shore_mesh(v2, v9, v16);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_view_shore_mesh(v0, v5, 10, t_15, t_16, t_17, t_18, v10, v11, v12, v13);
S_vec3 t_19 = f__at_view_shore_mesh(v2, v8, v17);
S_vec3 t_20 = f__at_view_shore_mesh(v3, v8, v17);
S_vec3 t_21 = f__at_view_shore_mesh(v3, v8, v16);
S_vec3 t_22 = f__at_view_shore_mesh(v2, v8, v16);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_view_shore_mesh(v0, v5, 10, t_19, t_20, t_21, t_22, v10, v11, v12, v13);
S_vec3 t_23 = f__at_view_shore_mesh(v3, v9, v17);
S_vec3 t_24 = f__at_view_shore_mesh(v2, v9, v17);
S_vec3 t_25 = f__at_view_shore_mesh(v2, v9, v16);
S_vec3 t_26 = f__at_view_shore_mesh(v3, v9, v16);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_view_shore_mesh(v0, v5, 10, t_23, t_24, t_25, t_26, v10, v11, v12, v13);
}
tn_release(m_9); tn_del_round(dr_10);
}
tn_side_exit(&sv0); tn_del_out(dr_10);
}
static inline uint8_t f__other_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, uint8_t v2) {
uint8_t t_1 = (v1 >= 0);
if (t_1) {
S_view_shore_mesh_Shores * t_2 = v0->f0;
tn_arr * t_3 = t_2->f3;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 10250879561, t_4, t_3->len);
uint8_t t_5 = ((S_view_shores2_ShoreLook *)t_3->p)[t_4].f12;
t_1 = (t_5 != v2);
}
return t_1;
}
static void f__span_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1) {
S_view_shores2_ShoreLook v2;
float v3;
tn_arr * v4;
S_view_shores2_ShorePoint v5;
S_view_shores2_ShorePoint v6;
S_view_shores2_ShorePoint v7;
uint8_t v8;
uint8_t v9;
uint8_t v10;
S_view_shore_mesh__Cut * v11;
S_view_shore_mesh__Cut * v12;
float v13;
int32_t v14;
S_view_shores2_ShorePoint v15;
S_view_shores2_ShorePoint v16;
S_view_shore_mesh__Cut * v17;
S_view_shores2_ShoreLook t_1 = v1->f0;
v2 = t_1;
float t_2 = v0->f1;
v3 = t_2;
S_view_shore_mesh__Way * t_3 = v1->f1;
float t_4 = v1->f2;
float t_5 = v1->f3;
tn_arr * t_6 = f__stations_view_shore_mesh(t_3, t_4, t_5);
v4 = t_6;
int32_t t_7 = v4->len;
if ((t_7 < 2)) {
return;
}
S_view_shore_mesh__Way * t_8 = v1->f1;
tn_arr * t_9 = t_8->f0;
S_view_shore_mesh__Way * t_10 = v1->f1;
int32_t t_11 = t_10->f1;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 10250879568, t_12, t_9->len);
S_view_shores2_ShorePoint t_13 = ((S_view_shores2_ShorePoint *)t_9->p)[t_12];
v5 = t_13;
S_view_shore_mesh__Way * t_14 = v1->f1;
tn_arr * t_15 = t_14->f0;
S_view_shore_mesh__Way * t_16 = v1->f1;
int32_t t_17 = t_16->f1;
S_view_shore_mesh__Way * t_18 = v1->f1;
int32_t t_19 = t_18->f2;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_17, t_19, &t_20), 0)) tn_panic(217, 10250879569, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_sub_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 10250879569, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_15->len, 0)) tn_panic(1, 10250879569, t_22, t_15->len);
S_view_shores2_ShorePoint t_23 = ((S_view_shores2_ShorePoint *)t_15->p)[t_22];
v6 = t_23;
S_view_shore_mesh__Way * t_24 = v1->f1;
tn_arr * t_25 = t_24->f0;
S_view_shore_mesh__Way * t_26 = v1->f1;
int32_t t_27 = t_26->f1;
S_view_shore_mesh__Way * t_28 = v1->f1;
int32_t t_29 = t_28->f2;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_27, (t_29 / 2), &t_30), 0)) tn_panic(217, 10250879570, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_25->len, 0)) tn_panic(1, 10250879570, t_31, t_25->len);
S_view_shores2_ShorePoint t_32 = ((S_view_shores2_ShorePoint *)t_25->p)[t_31];
v7 = t_32;
float t_33 = v6.f0;
float t_34 = v5.f0;
float t_35 = v7.f3;
float t_36 = v6.f1;
float t_37 = v5.f1;
float t_38 = v7.f2;
v0->f9 = ((uint8_t)tn_lt_f32((0.0f), (((t_33 - t_34) * t_35) - ((t_36 - t_37) * t_38))));
uint8_t t_39 = v2.f12;
v8 = (t_39 == 0);
uint8_t t_40 = v2.f12;
v9 = (t_40 == 1);
uint8_t t_41 = v8;
if (!t_41) {
t_41 = v9;
}
v10 = t_41;
S_view_shore_mesh__Cut * t_42 = f__cut_view_shore_mesh();
v11 = t_42;
S_view_shore_mesh__Cut * t_43 = f__cut_view_shore_mesh();
v12 = t_43;
int64_t t_44 = (int64_t)0;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v4->len, 0)) tn_panic(1, 10250879577, t_44, v4->len);
S_view_shores2_ShorePoint t_45 = ((S_view_shores2_ShorePoint *)v4->p)[t_44];
f__section_view_shore_mesh(v0, v1, t_45, v11);
uint8_t t_46 = v10;
if (t_46) {
int32_t t_47 = v1->f4;
uint8_t t_48 = v2.f12;
uint8_t t_49 = f__other_view_shore_mesh(v0, t_47, t_48);
t_46 = t_49;
}
if (t_46) {
int64_t t_50 = (int64_t)0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v4->len, 0)) tn_panic(1, 10250879578, t_50, v4->len);
S_view_shores2_ShorePoint t_51 = ((S_view_shores2_ShorePoint *)v4->p)[t_50];
f__close_view_shore_mesh(v0, t_51, v11, 1);
}
uint8_t t_52 = v8;
if (t_52) {
float t_53 = v2.f4;
t_52 = ((uint8_t)tn_lt_f32((0.0f), t_53));
}
if (t_52) {
float t_54 = v1->f2;
float t_55 = v2.f4;
v13 = (t_54 + (t_55 * (0.5f)));
for (;;) { 
float t_56 = v1->f3;
if (!((uint8_t)tn_lt_f32(v13, (t_56 - (12.0f))))) break;
tn_arr * t_57 = v1->f8;
if (__builtin_expect(t_57->len == t_57->cap, 0)) tn_grow(t_57, 4);
((float *)t_57->p)[t_57->len++] = v13;
float t_58 = v2.f4;
v13 = (v13 + t_58);
}


}
int32_t t_59 = v4->len;
int32_t t_60 = t_59;
{
for (v14 = 1; v14 < t_60; v14++) { 
int64_t t_61 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v4->len, 0)) tn_panic(1, 10250879587, t_61, v4->len);
S_view_shores2_ShorePoint t_62 = ((S_view_shores2_ShorePoint *)v4->p)[t_61];
f__section_view_shore_mesh(v0, v1, t_62, v12);
int64_t t_63 = ((int64_t)v14 - (int64_t)1);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v4->len, 0)) tn_panic(1, 10250879588, t_63, v4->len);
S_view_shores2_ShorePoint t_64 = ((S_view_shores2_ShorePoint *)v4->p)[t_63];
v15 = t_64;
int64_t t_65 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v4->len, 0)) tn_panic(1, 10250879589, t_65, v4->len);
S_view_shores2_ShorePoint t_66 = ((S_view_shores2_ShorePoint *)v4->p)[t_65];
v16 = t_66;
uint8_t t_67 = v15.f5;
uint8_t t_68 = t_67;
if (!t_68) {
uint8_t t_69 = v16.f5;
t_68 = t_69;
}
if (t_68) {
uint8_t t_70 = v10;
if (t_70) {
uint8_t t_71 = v15.f5;
t_70 = (!t_71);
}
if (t_70) {
f__close_view_shore_mesh(v0, v15, v11, 0);
}
uint8_t t_72 = v10;
if (t_72) {
uint8_t t_73 = v16.f5;
t_72 = (!t_73);
}
if (t_72) {
f__close_view_shore_mesh(v0, v16, v12, 1);
}
} else {
f__loft(v0, v15, v11, v16, v12);
uint8_t t_74 = v8;
if (t_74) {
int32_t t_75 = v2.f13;
t_74 = (t_75 == 1);
}
uint8_t t_76 = t_74;
if (t_76) {
float t_77 = v15.f4;
float t_78 = v16.f4;
uint8_t t_79 = f__by_stairs(v1, ((t_77 + t_78) * (0.5f)), (2.2f));
t_76 = (!t_79);
}
if (t_76) {
tn_arr * t_80 = v11->f1;
int64_t t_81 = (int64_t)1;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 10250879595, t_81, t_80->len);
float t_82 = ((float *)t_80->p)[t_81];
f__rail(v0, v2, v15, v16, t_82);
}
uint8_t t_83 = v9;
if (t_83) {
uint8_t t_84 = v2.f22;
t_83 = t_84;
}
if (t_83) {
f__foam_view_shore_mesh(v0, v15, v16, ((-2.6f) * v3), ((0.1f) * v3), (0.55f));
}
uint8_t t_85 = v2.f12;
uint8_t t_86 = (t_85 == 2);
if (t_86) {
uint8_t t_87 = v2.f23;
t_86 = t_87;
}
if (t_86) {
f__foam_view_shore_mesh(v0, v15, v16, ((-1.6f) * v3), ((0.25f) * v3), (0.35f));
}
}
v17 = v11;
v11 = v12;
v12 = v17;
}

}

uint8_t t_88 = v10;
if (t_88) {
int32_t t_89 = v1->f5;
uint8_t t_90 = v2.f12;
uint8_t t_91 = f__other_view_shore_mesh(v0, t_89, t_90);
t_88 = t_91;
}
if (t_88) {
int32_t t_92 = v4->len;
int64_t t_93 = ((int64_t)t_92 - (int64_t)1);
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v4->len, 0)) tn_panic(1, 10250879603, t_93, v4->len);
S_view_shores2_ShorePoint t_94 = ((S_view_shores2_ShorePoint *)v4->p)[t_93];
f__close_view_shore_mesh(v0, t_94, v11, 0);
}
v0->f9 = 0;
if (v8) {
int64_t t_95 = (int64_t)0;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v4->len, 0)) tn_panic(1, 10250879605, t_95, v4->len);
S_view_shores2_ShorePoint t_96 = ((S_view_shores2_ShorePoint *)v4->p)[t_95];
f__on_quay(v0, v1, t_96);
}
uint8_t t_97 = v9;
if (t_97) {
uint8_t t_98 = v2.f21;
t_97 = t_98;
}
if (t_97) {
f__rubble(v0, v1);
}
f__things_view_shore_mesh(v0, v1);
}
static void f__on_quay(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1, S_view_shores2_ShorePoint v2) {
S_view_shores2_ShoreLook v3;
float v4;
float v5;
float v6;
S_view_shores2_ShorePoint v7;
float v8;
S_view_shores2_ShorePoint v9;
S_vec3 v10;
float v11;
int32_t v12;
float v13;
int32_t v14;
int32_t v15;
float v16;
S_view_shores2_ShorePoint v17;
S_view_shores2_ShorePoint v18;
S_vec3 v19;
float v20;
float v21;
int32_t v22;
float v23;
S_view_shores2_ShoreLook t_1 = v1->f0;
v3 = t_1;
float t_2 = v0->f1;
v4 = t_2;
float t_3 = f__land_view_shore_mesh(v0, v2);
float t_4 = f__coping(v0, v3, t_3);
v5 = t_4;
int32_t t_5 = v3.f13;
if ((t_5 == 1)) {
float t_6 = v1->f2;
v6 = (t_6 + (0.5f));
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (;;) { tn_release(m_7); tn_del_round(dr_8);
float t_9 = v1->f3;
if (!((uint8_t)tn_lt_f32(v6, t_9))) break;
uint8_t t_10 = f__by_stairs(v1, v6, (2.2f));
if ((!t_10)) {
S_view_shore_mesh__Way * t_11 = v1->f1;
S_view_shores2_ShorePoint t_12 = f__near_view_shore_mesh(t_11, v6);
v7 = t_12;
uint8_t t_13 = v7.f5;
if ((!t_13)) {
float t_14 = v7.f0;
float t_15 = v7.f1;
tn_ks = &sv0; tn_ksd = 0;
int32_t t_16 = f__piece_view_shore_mesh(v0, t_14, t_15);
S_vec3 t_17 = f__at_view_shore_mesh(v7, ((0.27f) * v4), v5);
S_vec3 t_18 = f__along_view_shore_mesh(v7);
S_vec3 t_19 = f__inland(v7);
float t_20 = v3.f1;
tn_ks = &sv0; tn_ksd = 0;
f__box_view_shore_mesh(v0, t_16, 10, t_17, t_18, t_19, ((0.07f) * v4), (t_20 * v4), ((0.07f) * v4));
}
}
float t_21 = v3.f2;
v6 = (v6 + t_21);
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
}
tn_arr * t_22 = v1->f8;
tn_arr * t_23 = t_22;
tn_side sv1; tn_side_enter(&sv1);
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
for (int64_t it_23 = 0; it_23 < t_23->len; it_23++) { tn_release(m_24); tn_del_round(dr_25);
v8 = ((float *)t_23->p)[it_23];
S_view_shore_mesh__Way * t_26 = v1->f1;
S_view_shores2_ShorePoint t_27 = f__near_view_shore_mesh(t_26, v8);
v9 = t_27;
uint8_t t_28 = v9.f5;
if (t_28) {
continue;
}
S_vec3 t_29 = f__along_view_shore_mesh(v9);
v10 = t_29;
float t_30 = v0->f2;
v11 = (t_30 - ((0.2f) * v4));
tn_side sv2; tn_side_enter(&sv2);
char *m_31 = tn_mark();
int64_t dr_32 = tn_del_in();
{
for (v12 = 0; v12 < 8; v12++) { tn_release(m_31); tn_del_round(dr_32);
v13 = (v5 - (((v5 - v11) * ((float)v12)) / (8.0f)));
float t_33 = v9.f0;
float t_34 = v9.f1;
tn_ks = &sv1; tn_ksd = 0;
int32_t t_35 = f__piece_view_shore_mesh(v0, t_33, t_34);
int32_t t_36 = v3.f14;
S_vec3 t_37 = f__at_view_shore_mesh(v9, ((-0.6f) * v4), v11);
S_vec3 t_38 = f_shader_mul_vec3_float(v10, (((((float)v12) - (4.0f)) * (0.45f)) * v4));
S_vec3 t_39 = f_shader_add_vec3_vec3(t_37, t_38);
S_vec3 t_40 = f__inland(v9);
tn_ks = &sv1; tn_ksd = 0;
f__box_view_shore_mesh(v0, t_35, t_36, t_39, v10, t_40, ((0.45f) * v4), (v13 - v11), ((1.2f) * v4));
}
tn_release(m_31); tn_del_round(dr_32);
}
tn_side_exit(&sv2); tn_del_out(dr_32);
}
tn_release(m_24); tn_del_round(dr_25);
tn_side_exit(&sv1); tn_del_out(dr_25);
{
for (v14 = 0; v14 < 2; v14++) { 
int32_t t_41;
uint8_t t_42 = (v14 == 1);
switch (t_42) {
case INT64_C(1):
{
int32_t t_43 = v1->f5;
t_41 = t_43;
break;
}
default: {
int32_t t_44 = v1->f4;
t_41 = t_44;
break;
}
}
v15 = t_41;
uint8_t t_45 = f__other_view_shore_mesh(v0, v15, 0);
uint8_t t_46 = (!t_45);
if (!t_46) {
uint8_t t_47 = f__other_view_shore_mesh(v0, v15, 1);
t_46 = (!t_47);
}
if (t_46) {
continue;
}
float t_48;
uint8_t t_49 = (v14 == 1);
switch (t_49) {
case INT64_C(1):
{
float t_50 = v1->f3;
t_48 = t_50;
break;
}
default: {
float t_51 = v1->f2;
t_48 = t_51;
break;
}
}
v16 = t_48;
S_view_shore_mesh__Way * t_52 = v1->f1;
S_view_shores2_ShorePoint t_53 = f__near_view_shore_mesh(t_52, v16);
v17 = t_53;
uint8_t t_54 = v17.f5;
if (t_54) {
continue;
}
S_view_shore_mesh__Way * t_55 = v1->f1;
float t_56;
uint8_t t_57 = (v14 == 1);
switch (t_57) {
case INT64_C(1):
{
t_56 = (1.0f);
break;
}
default: {
t_56 = (-1.0f);
break;
}
}
S_view_shores2_ShorePoint t_58 = f__near_view_shore_mesh(t_55, (v16 + t_56));
v18 = t_58;
S_vec3 t_59 = f__along_view_shore_mesh(v17);
v19 = t_59;
float t_60 = v18.f0;
float t_61 = v17.f0;
float t_62 = v19.f0;
float t_63 = v18.f1;
float t_64 = v17.f1;
float t_65 = v19.f2;
if (((uint8_t)tn_lt_f32((((t_60 - t_61) * t_62) + ((t_63 - t_64) * t_65)), (0.0f)))) {
S_vec3 t_66 = f_shader_mul_vec3_float(v19, (-1.0f));
v19 = t_66;
}
float t_67 = f__land_view_shore_mesh(v0, v17);
v20 = (t_67 + ((0.03f) * v4));
float t_68 = v3.f3;
v21 = (t_68 * v4);
tn_side sv3; tn_side_enter(&sv3);
char *m_69 = tn_mark();
int64_t dr_70 = tn_del_in();
{
for (v22 = 0; v22 < 5; v22++) { tn_release(m_69); tn_del_round(dr_70);
float t_71 = v0->f2;
v23 = ((v20 - (t_71 + (0.02f))) * ((1.0f) - (((float)v22) / (5.0f))));
if ((v23 <= (0.0f))) {
continue;
}
float t_72 = v17.f0;
float t_73 = v17.f1;
tn_ks = &sv3; tn_ksd = 0;
int32_t t_74 = f__piece_view_shore_mesh(v0, t_72, t_73);
float t_75 = v0->f2;
S_vec3 t_76 = f__at_view_shore_mesh(v17, (v21 * (0.5f)), (t_75 + (0.02f)));
S_vec3 t_77 = f_shader_mul_vec3_float(v19, (((((float)v22) + (0.5f)) * (0.5f)) * v4));
S_vec3 t_78 = f_shader_add_vec3_vec3(t_76, t_77);
S_vec3 t_79 = f__inland(v17);
tn_ks = &sv3; tn_ksd = 0;
f__box_view_shore_mesh(v0, t_74, 1, t_78, v19, t_79, ((0.5f) * v4), v23, v21);
}
tn_release(m_69); tn_del_round(dr_70);
}
tn_side_exit(&sv3); tn_del_out(dr_70);
}

}

}
static void f__rubble(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1) {
float v2;
int32_t v3;
float v4;
int32_t v5;
float v6;
S_view_shores2_ShorePoint v7;
int32_t v8;
int32_t v9;
float v10;
float v11;
float v12;
S_vec3 v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v0->f1;
v2 = t_1;
S_view_shore_mesh__Way * t_2 = v1->f1;
int32_t t_3 = t_2->f4;
v3 = t_3;
float t_4 = v1->f2;
v4 = (t_4 + (1.0f));
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (;;) { tn_release(m_5); tn_del_round(dr_6);
float t_7 = v1->f3;
if (!((uint8_t)tn_lt_f32(v4, (t_7 - (1.0f))))) break;
int32_t t_8 = tn_f2i32((v4 * (10.0f)));
v5 = t_8;
float t_9 = f_chance_tile_noise(v3, v5, 13);
v6 = t_9;
S_view_shore_mesh__Way * t_10 = v1->f1;
S_view_shores2_ShorePoint t_11 = f__near_view_shore_mesh(t_10, v4);
v7 = t_11;
v4 = (v4 + (3.5f));
uint8_t t_12 = (v6 < (0.35f));
if (!t_12) {
uint8_t t_13 = v7.f5;
t_12 = t_13;
}
if (t_12) {
continue;
}
float t_14 = f_chance_tile_noise(v3, v5, 29);
int32_t t_15 = tn_f2i32((t_14 * (2.99f)));
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(1, t_15, &t_16), 0)) tn_panic(217, 10250879664, 0, 0);
int32_t t_17 = t_16;
tn_side sv1; tn_side_enter(&sv1);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v8 = 0; v8 < t_17; v8++) { tn_release(m_18); tn_del_round(dr_19);
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v5, 7, &t_20), 0)) tn_panic(217, 10250879665, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, v8, &t_21), 0)) tn_panic(217, 10250879665, 0, 0);
v9 = t_21;
float t_22 = f_chance_tile_noise(v3, v9, 17);
float t_23;
uint8_t t_24 = (v8 > 0);
switch (t_24) {
case INT64_C(1):
{
t_23 = (0.7f);
break;
}
default: {
t_23 = (1.3f);
break;
}
}
v10 = (((0.5f) + (t_22 * t_23)) * v2);
float t_25 = f_chance_tile_noise(v3, v9, 19);
v11 = ((0.0f) - (((0.3f) + (t_25 * (2.4f))) * v2));
float t_26 = f_chance_tile_noise(v3, v9, 31);
v12 = (((t_26 - (0.5f)) * (2.4f)) * v2);
float t_27 = v0->f2;
float t_28 = f_chance_tile_noise(v3, v9, 37);
S_vec3 t_29 = f__at_view_shore_mesh(v7, v11, (t_27 - (v10 * ((0.25f) + ((0.3f) * t_28)))));
S_vec3 t_30 = f__along_view_shore_mesh(v7);
S_vec3 t_31 = f_shader_mul_vec3_float(t_30, v12);
S_vec3 t_32 = f_shader_add_vec3_vec3(t_29, t_31);
v13 = t_32;
float t_33 = v7.f0;
float t_34 = v7.f1;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int32_t t_35 = f__piece_view_shore_mesh(v0, t_33, t_34);
float t_36 = f_chance_tile_noise(v3, v9, 41);
float t_37 = f_chance_tile_noise(v3, v9, 23);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__stone_view_shore_mesh(v0, t_35, v13, v10, (v10 * ((0.55f) + (v6 * (0.35f)))), (v10 * ((0.7f) + ((0.3f) * t_36))), ((t_37 * (2.0f)) * (3.1415927f)), ((int32_t)(((((int64_t)v3) * INT64_C(1000)) + ((int64_t)v9)))));
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv1); tn_del_out(dr_19);
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
}
static void f__things_view_shore_mesh(S_view_shore_mesh__Work * v0, S_view_shore_mesh__Span * v1) {
S_view_shores2_ShoreLook v2;
float v3;
int32_t v4;
S_view_shore_mesh_ShoreThing v5;
tn_str * v6;
uint8_t v7;
float v8;
float v9;
S_view_shores2_ShorePoint v10;
float v11;
float v12;
float v13;
float v14;
S_view_shores2_ShoreLook t_1 = v1->f0;
v2 = t_1;
float t_2 = v0->f1;
v3 = t_2;
int32_t t_3 = v2.f19;
int32_t t_4 = v2.f19;
int32_t t_5 = v2.f20;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 10250879679, 0, 0);
int32_t t_7 = t_6;
{
for (v4 = t_3; v4 < t_7; v4++) { 
S_view_shore_mesh_Shores * t_8 = v0->f0;
tn_arr * t_9 = t_8->f4;
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 10250879680, t_10, t_9->len);
S_view_shore_mesh_ShoreThing t_11 = ((S_view_shore_mesh_ShoreThing *)t_9->p)[t_10];
v5 = t_11;
S_view_shore_mesh_Shores * t_12 = v0->f0;
tn_arr * t_13 = t_12->f5;
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 10250879681, t_14, t_13->len);
tn_str * t_15 = ((tn_str * *)t_13->p)[t_14];
v6 = t_15;
float t_16 = v5.f2;
v7 = ((uint8_t)tn_lt_f32(t_16, (0.0f)));
float t_17 = v1->f2;
float t_18 = v5.f1;
v8 = (t_17 + t_18);
for (;;) { 
float t_19 = v1->f3;
if (!((uint8_t)tn_lt_f32(v8, (t_19 - (1.0f))))) break;
v9 = v8;
float t_20 = v5.f0;
v8 = (v8 + t_20);
uint8_t t_21 = f__by_stairs(v1, v9, (3.0f));
if (t_21) {
continue;
}
S_view_shore_mesh__Way * t_22 = v1->f1;
S_view_shores2_ShorePoint t_23 = f__near_view_shore_mesh(t_22, v9);
v10 = t_23;
uint8_t t_24 = v10.f5;
if (t_24) {
continue;
}
float t_25 = f__land_view_shore_mesh(v0, v10);
v11 = t_25;
float t_26;
uint8_t t_27 = v7;
switch (t_27) {
case INT64_C(1):
{
t_26 = (0.0f);
break;
}
default: {
float t_28 = v5.f2;
t_26 = (t_28 * v3);
break;
}
}
v12 = t_26;
v13 = (v11 + ((0.03f) * v3));
uint8_t t_29 = v7;
if (t_29) {
uint8_t t_30 = v2.f12;
t_29 = (t_30 == 0);
}
if (t_29) {
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 108,97,109,112,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_31)))) {
float t_32 = v2.f3;
v12 = ((t_32 * v3) - ((0.5f) * v3));
} else {
static const struct { int32_t len; char d[6]; } s_33 = { 5, { 98,101,110,99,104,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_33)))) {
float t_34 = v2.f3;
v12 = ((t_34 * v3) - ((1.1f) * v3));
} else {
static const struct { int32_t len; char d[8]; } s_35 = { 7, { 98,111,108,108,97,114,100,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_35)))) {
v12 = ((0.27f) * v3);
float t_36 = f__coping(v0, v2, v11);
v13 = t_36;
} else {
float t_37 = v2.f3;
v12 = ((t_37 * v3) * (0.5f));
}
}
}
}
uint8_t t_38 = v7;
if (t_38) {
uint8_t t_39 = v2.f12;
t_38 = (t_39 == 2);
}
if (t_38) {
S_view_shore_mesh__Way * t_40 = v1->f1;
int32_t t_41 = t_40->f4;
S_view_shore_mesh__Way * t_42 = v1->f1;
int32_t t_43 = t_42->f5;
float t_44 = f_beach_width(v2, t_41, t_43, v9);
v14 = (t_44 * v3);
float t_45;
static const struct { int32_t len; char d[10]; } s_46 = { 9, { 108,105,102,101,103,117,97,114,100,0 } };
uint8_t t_47 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_46)));
switch (t_47) {
case INT64_C(1):
{
t_45 = (v14 * (0.3f));
break;
}
default: {
t_45 = (v14 * (0.55f));
break;
}
}
v12 = t_45;
float t_48 = v0->f2;
float t_49 = tn_max_f32(t_48, (v11 - ((0.02f) * v3)));
v13 = t_49;
}
S_vec3 t_50 = f__at_view_shore_mesh(v10, v12, v13);
S_vec3 t_51 = f__along_view_shore_mesh(v10);
S_vec3 t_52 = f__inland(v10);
f__thing_view_shore_mesh(v0, v4, v6, t_50, t_51, t_52, v9);
}


}

}

}
static void f__thing_view_shore_mesh(S_view_shore_mesh__Work * v0, int32_t v1, tn_str * v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, float v6) {
S_view_shore_mesh_ShoreThing v7;
float v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_shore_mesh_Shores * t_1 = v0->f0;
tn_arr * t_2 = t_1->f4;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 10250879712, t_3, t_2->len);
S_view_shore_mesh_ShoreThing t_4 = ((S_view_shore_mesh_ShoreThing *)t_2->p)[t_3];
v7 = t_4;
float t_5 = v0->f1;
v8 = t_5;
float t_6 = v7.f3;
v9 = t_6;
uint8_t t_7 = v7.f4;
if ((!t_7)) {
static const struct { int32_t len; char d[9]; } s_8 = { 8, { 117,109,98,114,101,108,108,97,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_8)))) {
tn_ks = ks; tn_ksd = 0;
f__umbrella(v0, v3, v4, v5, v9);
return;
}
static const struct { int32_t len; char d[10]; } s_9 = { 9, { 108,105,102,101,103,117,97,114,100,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_9)))) {
tn_ks = ks; tn_ksd = 0;
f__tower_view_shore_mesh(v0, v3, v4, v5);
return;
}
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 108,111,117,110,103,101,114,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_10)))) {
float t_11 = v3.f0;
float t_12 = v3.f2;
tn_ks = ks; tn_ksd = 0;
int32_t t_13 = f__piece_view_shore_mesh(v0, t_11, t_12);
S_vec3 t_14 = f_shader_mul_vec3_float(v4, ((0.9f) * v8));
S_vec3 t_15 = f_shader_add_vec3_vec3(v3, t_14);
tn_ks = ks; tn_ksd = 0;
f__box_view_shore_mesh(v0, t_13, 105, t_15, v5, v4, ((0.65f) * v8), ((0.32f) * v8), ((1.9f) * v8));
float t_16 = v3.f0;
float t_17 = v3.f2;
tn_ks = ks; tn_ksd = 0;
int32_t t_18 = f__piece_view_shore_mesh(v0, t_16, t_17);
S_vec3 t_19 = f_shader_mul_vec3_float(v4, ((0.9f) * v8));
S_vec3 t_20 = f_shader_sub_vec3_vec3(v3, t_19);
tn_ks = ks; tn_ksd = 0;
f__box_view_shore_mesh(v0, t_18, 105, t_20, v5, v4, ((0.65f) * v8), ((0.32f) * v8), ((1.9f) * v8));
return;
}
static const struct { int32_t len; char d[8]; } s_21 = { 7, { 98,111,117,108,100,101,114,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_21)))) {
float t_22 = v3.f0;
float t_23 = v3.f2;
tn_ks = ks; tn_ksd = 0;
int32_t t_24 = f__piece_view_shore_mesh(v0, t_22, t_23);
S_vec3 t_25 = f_shader_new_vec3_float_float_float((0.0f), ((0.4f) * v8), (0.0f));
S_vec3 t_26 = f_shader_add_vec3_vec3(v3, t_25);
int32_t t_27 = tn_f2i32((v6 * (10.0f)));
tn_ks = ks; tn_ksd = 0;
f__stone_view_shore_mesh(v0, t_24, t_26, (((0.8f) * v8) * v9), (((0.55f) * v8) * v9), (((0.7f) * v8) * v9), v6, t_27);
return;
}
}
tn_arr * t_28 = v0->f11;
float t_29 = v4.f0;
float t_30 = v4.f2;
float t_31 = v5.f0;
float t_32 = v5.f2;
float t_33 = v3.f0;
float t_34 = v3.f1;
float t_35 = v3.f2;
S_view_shore_mesh_ShorePlace t_36 = (S_view_shore_mesh_ShorePlace){ .f0 = v1, .f1 = (t_29 * v9), .f2 = (0.0f), .f3 = (t_30 * v9), .f4 = (0.0f), .f5 = v9, .f6 = (0.0f), .f7 = (t_31 * v9), .f8 = (0.0f), .f9 = (t_32 * v9), .f10 = t_33, .f11 = t_34, .f12 = t_35 };
if (__builtin_expect(t_28->len == t_28->cap, 0)) tn_grow_in(t_28, sizeof(S_view_shore_mesh_ShorePlace), ks);
((S_view_shore_mesh_ShorePlace *)t_28->p)[t_28->len++] = t_36;
}
static void f__umbrella(S_view_shore_mesh__Work * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, float v4) {
int32_t v5;
float v6;
float v7;
float v8;
S_vec3 v9;
int32_t v10;
float v11;
float v12;
float v13;
float v14;
float v15;
float v16;
S_vec3 v17;
S_vec3 v18;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
float t_2 = v1.f2;
tn_ks = ks; tn_ksd = 0;
int32_t t_3 = f__piece_view_shore_mesh(v0, t_1, t_2);
v5 = t_3;
float t_4 = v0->f1;
v6 = t_4;
v7 = (((2.3f) * v6) * v4);
v8 = (((1.3f) * v6) * v4);
tn_ks = ks; tn_ksd = 0;
f__box_view_shore_mesh(v0, v5, 10, v1, v2, v3, ((0.06f) * v6), v7, ((0.06f) * v6));
S_vec3 t_5 = f_shader_new_vec3_float_float_float((0.0f), (v7 + ((0.25f) * v6)), (0.0f));
S_vec3 t_6 = f_shader_add_vec3_vec3(v1, t_5);
v9 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v10 = 0; v10 < 8; v10++) { tn_release(m_7); tn_del_round(dr_8);
v11 = (((((float)v10) / (8.0f)) * (2.0f)) * (3.1415927f));
v12 = (((((float)(v10 + 1)) / (8.0f)) * (2.0f)) * (3.1415927f));
v13 = (f_cos2f(v11));
v14 = (f_sin2f(v11));
v15 = (f_cos2f(v12));
v16 = (f_sin2f(v12));
S_vec3 t_9 = f_shader_new_vec3_float_float_float((v13 * v8), (v7 - ((0.15f) * v6)), (v14 * v8));
S_vec3 t_10 = f_shader_add_vec3_vec3(v1, t_9);
v17 = t_10;
S_vec3 t_11 = f_shader_new_vec3_float_float_float((v15 * v8), (v7 - ((0.15f) * v6)), (v16 * v8));
S_vec3 t_12 = f_shader_add_vec3_vec3(v1, t_11);
v18 = t_12;
int32_t t_13;
uint8_t t_14 = ((v10 % 2) == 1);
switch (t_14) {
case INT64_C(1):
{
t_13 = 104;
break;
}
default: {
t_13 = 105;
break;
}
}
S_view_shore_mesh__Uv t_15 = f__uv_view_shore_mesh((0.0f), (0.0f));
S_view_shore_mesh__Uv t_16 = f__uv_view_shore_mesh((0.5f), (1.0f));
S_view_shore_mesh__Uv t_17 = f__uv_view_shore_mesh((0.5f), (1.0f));
S_view_shore_mesh__Uv t_18 = f__uv_view_shore_mesh((1.0f), (0.0f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__quad_view_shore_mesh(v0, v5, t_13, v17, v9, v9, v18, t_15, t_16, t_17, t_18);
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
}
static void f__tower_view_shore_mesh(S_view_shore_mesh__Work * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3) {
int32_t v4;
float v5;
float v6;
float v7;
int32_t v8;
float v9;
float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
float t_2 = v1.f2;
tn_ks = ks; tn_ksd = 0;
int32_t t_3 = f__piece_view_shore_mesh(v0, t_1, t_2);
v4 = t_3;
float t_4 = v0->f1;
v5 = t_4;
v6 = ((2.2f) * v5);
v7 = ((1.8f) * v5);
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v8 = 0; v8 < 4; v8++) { tn_release(m_5); tn_del_round(dr_6);
v9 = ((((float)(((v8 / 2) * 2) - 1)) * v7) * (0.42f));
v10 = ((((float)(((v8 % 2) * 2) - 1)) * v7) * (0.42f));
S_vec3 t_7 = f_shader_mul_vec3_float(v2, v9);
S_vec3 t_8 = f_shader_add_vec3_vec3(v1, t_7);
S_vec3 t_9 = f_shader_mul_vec3_float(v3, v10);
S_vec3 t_10 = f_shader_add_vec3_vec3(t_8, t_9);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__box_view_shore_mesh(v0, v4, 11, t_10, v2, v3, ((0.12f) * v5), v6, ((0.12f) * v5));
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
S_vec3 t_11 = f_shader_new_vec3_float_float_float((0.0f), v6, (0.0f));
S_vec3 t_12 = f_shader_add_vec3_vec3(v1, t_11);
tn_ks = ks; tn_ksd = 0;
f__box_view_shore_mesh(v0, v4, 105, t_12, v2, v3, v7, ((1.3f) * v5), v7);
S_vec3 t_13 = f_shader_new_vec3_float_float_float((0.0f), (v6 + ((1.3f) * v5)), (0.0f));
S_vec3 t_14 = f_shader_add_vec3_vec3(v1, t_13);
tn_ks = ks; tn_ksd = 0;
f__box_view_shore_mesh(v0, v4, 104, t_14, v2, v3, (v7 * (1.2f)), ((0.18f) * v5), (v7 * (1.2f)));
}
static void f__shape_view_shore_mesh(S_view_shore_mesh__Work * v0, tn_arr * v1, S_view_shore_mesh_ShorePlace v2) {
tn_arr * v3;
int32_t v4;
S_view_shore_mesh__Pile * v5;
int32_t v6;
int32_t v7;
float v8;
float v9;
float v10;
S_vec3 v11;
S_vec3 v12;
S_vec3 v13;
int32_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f5;
float t_2 = v2.f10;
float t_3 = v2.f12;
tn_ks = ks; tn_ksd = 0;
int32_t t_4 = f__piece_view_shore_mesh(v0, t_2, t_3);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_1->len, 0)) tn_panic(1, 10250879772, t_5, t_1->len);
tn_arr * t_6 = ((tn_arr * *)t_1->p)[t_5];
v3 = t_6;
int32_t t_7 = v1->len;
int32_t t_8 = (t_7 / 10);
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v4 = 0; v4 < t_8; v4++) { tn_release(m_9); tn_del_round(dr_10);
int64_t t_11 = ((int64_t)v4 * (int64_t)10);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 10250879774, t_11, v1->len);
float t_12 = ((float *)v1->p)[t_11];
int32_t t_13 = tn_f2i32(t_12);
int32_t t_14 = f__slot_view_shore_mesh(t_13);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 10250879774, t_15, v3->len);
S_view_shore_mesh__Pile * t_16 = ((S_view_shore_mesh__Pile * *)v3->p)[t_15];
v5 = t_16;
tn_arr * t_17 = v5->f0;
int32_t t_18 = t_17->len;
v6 = t_18;
tn_side sv1; tn_side_enter(&sv1);
char *m_19 = tn_mark();
int64_t dr_20 = tn_del_in();
{
for (v7 = 0; v7 < 3; v7++) { tn_release(m_19); tn_del_round(dr_20);
int64_t t_21 = ((((int64_t)v4 * (int64_t)10) + ((int64_t)v7 * (int64_t)3)) + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 10250879777, t_21, v1->len);
float t_22 = ((float *)v1->p)[t_21];
v8 = t_22;
int64_t t_23 = ((((int64_t)v4 * (int64_t)10) + ((int64_t)v7 * (int64_t)3)) + (int64_t)2);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 10250879778, t_23, v1->len);
float t_24 = ((float *)v1->p)[t_23];
v9 = t_24;
int64_t t_25 = ((((int64_t)v4 * (int64_t)10) + ((int64_t)v7 * (int64_t)3)) + (int64_t)3);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 10250879779, t_25, v1->len);
float t_26 = ((float *)v1->p)[t_25];
v10 = t_26;
float t_27 = v2.f1;
float t_28 = v2.f7;
float t_29 = v2.f10;
float t_30 = v2.f5;
float t_31 = v2.f11;
float t_32 = v2.f3;
float t_33 = v2.f9;
float t_34 = v2.f12;
S_vec3 t_35 = f_shader_new_vec3_float_float_float((((t_27 * v8) + (t_28 * v10)) + t_29), ((t_30 * v9) + t_31), (((t_32 * v8) + (t_33 * v10)) + t_34));
v11 = t_35;
S_vec3 t_36 = f_shader_new_vec3_float((0.0f));
float t_37 = v11.f0;
float t_38 = v11.f2;
float t_39 = v11.f1;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_view_shore_mesh(v5, v11, t_36, (t_37 + t_38), t_39, (-1));
tn_arr * t_40 = v5->f1;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v6, v7, &t_41), 0)) tn_panic(217, 10250879782, 0, 0);
if (__builtin_expect(t_40->len == t_40->cap, 0)) tn_grow_in(t_40, 4, (ks ? ks : &sv0));
((int32_t *)t_40->p)[t_40->len++] = t_41;
}
tn_release(m_19); tn_del_round(dr_20);
}
tn_side_exit(&sv1); tn_del_out(dr_20);
tn_arr * t_42 = v5->f0;
int64_t t_43 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 10250879784, t_43, t_42->len);
S_model_draft_DraftVertex t_44 = ((S_model_draft_DraftVertex *)t_42->p)[t_43];
S_vec3 t_45 = f_place_model_draft(t_44);
v12 = t_45;
tn_arr * t_46 = v5->f0;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_47), 0)) tn_panic(217, 10250879785, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_46->len, 0)) tn_panic(1, 10250879785, t_48, t_46->len);
S_model_draft_DraftVertex t_49 = ((S_model_draft_DraftVertex *)t_46->p)[t_48];
S_vec3 t_50 = f_place_model_draft(t_49);
S_vec3 t_51 = f_shader_sub_vec3_vec3(t_50, v12);
tn_arr * t_52 = v5->f0;
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_53), 0)) tn_panic(217, 10250879785, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_52->len, 0)) tn_panic(1, 10250879785, t_54, t_52->len);
S_model_draft_DraftVertex t_55 = ((S_model_draft_DraftVertex *)t_52->p)[t_54];
S_vec3 t_56 = f_place_model_draft(t_55);
S_vec3 t_57 = f_shader_sub_vec3_vec3(t_56, v12);
S_vec3 t_58 = f_shader_fn_cross_vec3_vec3(t_51, t_57);
S_vec3 t_59 = f_unit_model_draft(t_58);
v13 = t_59;
{
for (v14 = 0; v14 < 3; v14++) { 
tn_arr * t_60 = v5->f0;
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v6, v14, &t_61), 0)) tn_panic(217, 10250879786, 0, 0);
f_set_normal(t_60, t_61, v13);
}

}

}
tn_release(m_9); tn_del_round(dr_10);
}
tn_side_exit(&sv0); tn_del_out(dr_10);
}
static inline int64_t f__step_view_shore_mesh(float v0) {
int64_t t_1 = tn_f2i((f_round(((double)(v0 * (512.0f))))));
return (t_1 & INT64_C(2097151));
}
static void f__smooth_view_shore_mesh(tn_arr * v0) {
int32_t v1;
int32_t v2;
tn_arr * v3;
tn_arr * v4;
tn_arr * v5;
int32_t v6;
S_model_draft_DraftVertex v7;
int64_t v8;
int32_t v9;
int32_t v10;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
v1 = t_2;
v2 = 16;
for (;;) { 
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_3), 0)) tn_panic(217, 10250879798, 0, 0);
if (!(v2 < t_3)) break;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v2, 2, &t_4), 0)) tn_panic(217, 10250879798, 0, 0);
v2 = t_4;
}


tn_arr * t_5 = tn_arr_fill(v2, &(int64_t){ INT64_C(-1) }, 8, 10250879799);
v3 = t_5;
S_vec3 t_6 = f_shader_new_vec3_float((0.0f));
tn_arr * t_7 = f_shader_fill_vec3(v2, t_6);
v4 = t_7;
tn_arr * t_8 = tn_arr_fill(v1, &(int32_t){ 0 }, 4, 10250879801);
v5 = t_8;
int32_t t_9 = v1;
int64_t l_10 = v0->len; void *d_10 = (void *)v0->p;
int64_t l_11 = v3->len; void *d_11 = (void *)v3->p;
int64_t l_12 = v4->len; void *d_12 = (void *)v4->p;
int64_t l_13 = v5->len; void *d_13 = (void *)v5->p;
{
for (v6 = 0; v6 < t_9; v6++) { 
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 10250879803, t_14, l_10);
S_model_draft_DraftVertex t_15 = ((S_model_draft_DraftVertex *)d_10)[t_14];
v7 = t_15;
float t_16 = v7.f0;
int64_t t_17 = f__step_view_shore_mesh(t_16);
float t_18 = v7.f1;
int64_t t_19 = f__step_view_shore_mesh(t_18);
float t_20 = v7.f2;
int64_t t_21 = f__step_view_shore_mesh(t_20);
v8 = ((t_17 | ((int64_t)((uint64_t)t_19 << (21 & 63)))) | ((int64_t)((uint64_t)t_21 << (42 & 63))));
v9 = ((int32_t)((((v8 * INT64_C(2177342782468422677)) >> (40 & 63)) & ((int64_t)(((int64_t)v2) - INT64_C(1))))));
for (;;) { 
int64_t t_22 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_11, 0)) tn_panic(1, 10250879806, t_22, l_11);
int64_t t_23 = ((int64_t *)d_11)[t_22];
uint8_t t_24 = (t_23 != v8);
if (t_24) {
int64_t t_25 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_11, 0)) tn_panic(1, 10250879806, t_25, l_11);
int64_t t_26 = ((int64_t *)d_11)[t_25];
t_24 = (t_26 != INT64_C(-1));
}
if (!t_24) break;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_27), 0)) tn_panic(217, 10250879806, 0, 0);
v9 = (t_27 & (v2 - 1));
}


int64_t t_28 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_11, 0)) tn_panic(1, 10250879807, t_28, l_11);
((int64_t *)d_11)[t_28] = v8;
int64_t t_29 = (int64_t)v9;
int64_t t_30 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_12, 0)) tn_panic(1, 10250879808, t_30, l_12);
S_vec3 t_31 = ((S_vec3 *)d_12)[t_30];
float t_32 = v7.f3;
float t_33 = v7.f4;
float t_34 = v7.f5;
S_vec3 t_35 = f_shader_new_vec3_float_float_float(t_32, t_33, t_34);
S_vec3 t_36 = f_shader_add_vec3_vec3(t_31, t_35);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_12, 0)) tn_panic(1, 10250879808, t_29, l_12);
((S_vec3 *)d_12)[t_29] = t_36;
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_13, 0)) tn_panic(1, 10250879809, t_37, l_13);
((int32_t *)d_13)[t_37] = v9;
}

}

int32_t t_38 = v1;
int64_t l_39 = v5->len; void *d_39 = (void *)v5->p;
int64_t l_40 = v4->len; void *d_40 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_38, l_39), 1, 1.0)) {
for (v10 = 0; v10 < t_38; v10++) { 
int32_t t_41 = ((int32_t *)d_39)[(int64_t)v10];
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_40, 0)) tn_panic(1, 10250879811, t_42, l_40);
S_vec3 t_43 = ((S_vec3 *)d_40)[t_42];
S_vec3 t_44 = f_unit_model_draft(t_43);
f_set_normal(v0, v10, t_44);
}
} else {
for (v10 = 0; v10 < t_38; v10++) { 
int64_t t_45 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_39, 0)) tn_panic(1, 10250879811, t_45, l_39);
int32_t t_46 = ((int32_t *)d_39)[t_45];
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_40, 0)) tn_panic(1, 10250879811, t_47, l_40);
S_vec3 t_48 = ((S_vec3 *)d_40)[t_47];
S_vec3 t_49 = f_unit_model_draft(t_48);
f_set_normal(v0, v10, t_49);
}

}

tn_release(mark); tn_del_out(dr_1);
}
static void f__give_view_shore_mesh(S_view_shore_mesh__Pile * v0, int32_t v1, int32_t v2, tn_arr * v3, S_view_shore_mesh_ShoreTaker * v4) {
tn_arr * v5;
S_vec3 v6;
S_vec3 v7;
S_model_draft_DraftVertex v8;
tn_arr * v9;
int32_t v10;
void * v11;
void * v12;
int32_t v13;
int32_t v14;
tn_arr * t_1 = v0->f0;
v5 = t_1;
uint8_t t_2 = (v2 == 101);
if (!t_2) {
t_2 = (v2 == 102);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v2 == 6);
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v2 == 15);
}
if (t_4) {
f__smooth_view_shore_mesh(v5);
}
tn_arr * t_5 = v0->f1;
tn_arr * t_6 = v0->f1;
int32_t t_7 = t_6->len;
f_tangents(v5, t_5, 0, t_7);
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v5->len, 0)) tn_panic(1, 10250879818, t_8, v5->len);
S_model_draft_DraftVertex t_9 = ((S_model_draft_DraftVertex *)v5->p)[t_8];
S_vec3 t_10 = f_place_model_draft(t_9);
v6 = t_10;
v7 = v6;
tn_arr * t_11 = v5;
for (int64_t it_11 = 0; it_11 < t_11->len; it_11++) { 
v8 = ((S_model_draft_DraftVertex *)t_11->p)[it_11];
float t_12 = v8.f0;
float t_13 = v8.f1;
float t_14 = v8.f2;
S_vec3 t_15 = f_shader_new_vec3_float_float_float(t_12, t_13, t_14);
S_vec3 t_16 = f_shader_fn_min_vec3_vec3(v6, t_15);
v6 = t_16;
float t_17 = v8.f0;
float t_18 = v8.f1;
float t_19 = v8.f2;
S_vec3 t_20 = f_shader_new_vec3_float_float_float(t_17, t_18, t_19);
S_vec3 t_21 = f_shader_fn_max_vec3_vec3(v7, t_20);
v7 = t_21;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_model_draft_DraftVertex));
((S_model_draft_DraftVertex *)v3->p)[v3->len++] = v8;
}


tn_arr * t_22 = v0->f1;
v9 = t_22;
int32_t t_23 = v9->len;
v10 = t_23;
void * t_24 = v4->f0;
v11 = t_24;
void * t_25 = v4->f1;
v12 = t_25;
int32_t t_26 = v5->len;
float t_27 = v6.f0;
float t_28 = v6.f1;
float t_29 = v6.f2;
float t_30 = v7.f0;
float t_31 = v7.f1;
float t_32 = v7.f2;
S_view_shore_mesh_ShorePart t_33 = (S_view_shore_mesh_ShorePart){ .f0 = v1, .f1 = v2, .f2 = t_26, .f3 = v10, .f4 = t_27, .f5 = t_28, .f6 = t_29, .f7 = t_30, .f8 = t_31, .f9 = t_32 };
((void (*)(void *, S_view_shore_mesh_ShorePart))*(void **)v11)(v11, t_33);
int32_t t_34 = (16 - (v10 % 16));
int32_t t_35 = (t_34 % 16);
{
for (v13 = 0; v13 < t_35; v13++) { 
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
((int32_t *)v9->p)[v9->len++] = 0;
}

}

v14 = 0;
for (;;) { 
if (!(v14 < v10)) break;
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(v10, v14, &t_36), 0)) tn_panic(217, 10250879833, 0, 0);
int32_t t_37 = t_36 < 16 ? t_36 : 16;
int64_t t_38 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_38, v9->len);
int32_t t_39 = ((int32_t *)v9->p)[t_38];
int64_t t_40 = ((int64_t)v14 + (int64_t)1);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_40, v9->len);
int32_t t_41 = ((int32_t *)v9->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v14, 2, &t_42), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_43, v9->len);
int32_t t_44 = ((int32_t *)v9->p)[t_43];
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v14, 3, &t_45), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_46, v9->len);
int32_t t_47 = ((int32_t *)v9->p)[t_46];
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v14, 4, &t_48), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_49 = (int64_t)t_48;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_49, v9->len);
int32_t t_50 = ((int32_t *)v9->p)[t_49];
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v14, 5, &t_51), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_52, v9->len);
int32_t t_53 = ((int32_t *)v9->p)[t_52];
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v14, 6, &t_54), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_55, v9->len);
int32_t t_56 = ((int32_t *)v9->p)[t_55];
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v14, 7, &t_57), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879833, t_58, v9->len);
int32_t t_59 = ((int32_t *)v9->p)[t_58];
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v14, 8, &t_60), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_61, v9->len);
int32_t t_62 = ((int32_t *)v9->p)[t_61];
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v14, 9, &t_63), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_64, v9->len);
int32_t t_65 = ((int32_t *)v9->p)[t_64];
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v14, 10, &t_66), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_67, v9->len);
int32_t t_68 = ((int32_t *)v9->p)[t_67];
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(v14, 11, &t_69), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_70 = (int64_t)t_69;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_70, v9->len);
int32_t t_71 = ((int32_t *)v9->p)[t_70];
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v14, 12, &t_72), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_73 = (int64_t)t_72;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_73, v9->len);
int32_t t_74 = ((int32_t *)v9->p)[t_73];
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v14, 13, &t_75), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_76, v9->len);
int32_t t_77 = ((int32_t *)v9->p)[t_76];
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v14, 14, &t_78), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_79, v9->len);
int32_t t_80 = ((int32_t *)v9->p)[t_79];
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v14, 15, &t_81), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v9->len, 0)) tn_panic(1, 10250879834, t_82, v9->len);
int32_t t_83 = ((int32_t *)v9->p)[t_82];
S_view_shore_mesh_ShoreCorners t_84 = (S_view_shore_mesh_ShoreCorners){ .f0 = t_37, .f1 = t_39, .f2 = t_41, .f3 = t_44, .f4 = t_47, .f5 = t_50, .f6 = t_53, .f7 = t_56, .f8 = t_59, .f9 = t_62, .f10 = t_65, .f11 = t_68, .f12 = t_71, .f13 = t_74, .f14 = t_77, .f15 = t_80, .f16 = t_83 };
((void (*)(void *, S_view_shore_mesh_ShoreCorners))*(void **)v12)(v12, t_84);
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(v14, 16, &t_85), 0)) tn_panic(217, 10250879835, 0, 0);
v14 = t_85;
}


}
static tn_arr * f_build_view_shore_mesh(S_view_shore_mesh_Shores * v0, S_view_shore_mesh_ShoreTaker * v1) {
S_view_shore_mesh__Work * v2;
tn_arr * v3;
S_view_shore_mesh_ShoreBank v4;
S_view_shore_mesh__Way * v5;
tn_arr * v6;
int32_t v7;
S_view_shore_mesh_ShoreSegment v8;
int32_t v9;
S_view_shore_mesh_ShoreSegment v10;
int32_t v11;
int32_t v12;
tn_map * v13;
void * v14;
S_view_shore_mesh_ShorePlace v15;
tn_str * v16;
tn_arr * v17;
tn_arr * v18;
int32_t v19;
tn_arr * v20;
int32_t v21;
S_view_shore_mesh__Pile * v22;
int32_t v23;
int32_t v24;
tn_arr * v25;
S_view_shore_mesh_ShoreTaker * v26;
tn_arr * v27;
S_vec3 v28;
S_vec3 v29;
S_model_draft_DraftVertex v30;
tn_arr * v31;
int32_t v32;
void * v33;
void * v34;
int32_t v35;
int32_t v36;
float t_1 = v0->f8;
float t_2 = v0->f9;
tn_map * t_3 = tn_map_new(0);
tn_arr * t_4 = tn_del_arr_new(0, 0, 8, 3681, 10250879843);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 10250879843);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 10250879843);
#endif
S_view_shore_mesh__Pile * t_6 = f__pile();
S_view_shore_mesh__Ball * t_7 = f__ball_view_shore_mesh();
tn_arr * t_8 = tn_arr_new(0, sizeof(S_view_shore_mesh_ShorePlace), 10250879843);
S_view_shore_mesh__Work * t_9 = tn_alloc(sizeof(S_view_shore_mesh__Work));
t_9->f0 = v0;
t_9->f1 = t_1;
t_9->f2 = t_2;
t_9->f3 = t_3;
t_9->f4 = t_4;
t_9->f5 = t_5;
t_9->f6 = t_6;
t_9->f7 = INT64_C(0);
t_9->f8 = (-1);
t_9->f9 = 0;
t_9->f10 = t_7;
t_9->f11 = t_8;
v2 = t_9;
tn_arr * t_10 = v0->f3;
v3 = t_10;
tn_arr * t_11 = v0->f1;
tn_arr * t_12 = t_11;
for (int64_t it_12 = 0; it_12 < t_12->len; it_12++) { 
v4 = ((S_view_shore_mesh_ShoreBank *)t_12->p)[it_12];
int32_t t_13 = v4.f1;
if ((t_13 < 2)) {
continue;
}
tn_arr * t_14 = v0->f0;
int32_t t_15 = v4.f0;
int32_t t_16 = v4.f1;
float t_17 = v4.f6;
int32_t t_18 = v4.f4;
int32_t t_19 = v4.f5;
S_view_shore_mesh__Way * t_20 = tn_alloc(sizeof(S_view_shore_mesh__Way));
t_20->f0 = t_14;
t_20->f1 = t_15;
t_20->f2 = t_16;
t_20->f3 = t_17;
t_20->f4 = t_18;
t_20->f5 = t_19;
v5 = t_20;
tn_arr * t_21 = tn_arr_new(0, sizeof(S_view_shore_mesh_ShoreSegment), 10250879849);
v6 = t_21;
int32_t t_22 = v4.f2;
int32_t t_23 = v4.f2;
int32_t t_24 = v4.f3;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_23, t_24, &t_25), 0)) tn_panic(217, 10250879850, 0, 0);
int32_t t_26 = t_25;
{
for (v7 = t_22; v7 < t_26; v7++) { 
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 10250879851, t_28, t_27->len);
S_view_shore_mesh_ShoreSegment t_29 = ((S_view_shore_mesh_ShoreSegment *)t_27->p)[t_28];
v8 = t_29;
int32_t t_30 = v8.f3;
int32_t t_31 = v4.f5;
uint8_t t_32 = (t_30 == t_31);
if (t_32) {
float t_33 = v8.f1;
t_32 = ((uint8_t)tn_lt_f32((0.0f), t_33));
}
uint8_t t_34 = t_32;
if (t_34) {
float t_35 = v8.f0;
float t_36 = v4.f6;
t_34 = ((uint8_t)tn_lt_f32(t_35, t_36));
}
if (t_34) {
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_view_shore_mesh_ShoreSegment));
((S_view_shore_mesh_ShoreSegment *)v6->p)[v6->len++] = v8;
}
}

}

int32_t t_37 = v6->len;
int32_t t_38 = t_37;
{
for (v9 = 0; v9 < t_38; v9++) { 
int64_t t_39 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v6->len, 0)) tn_panic(1, 10250879855, t_39, v6->len);
S_view_shore_mesh_ShoreSegment t_40 = ((S_view_shore_mesh_ShoreSegment *)v6->p)[t_39];
v10 = t_40;
int32_t t_41 = v10.f2;
if ((t_41 < 0)) {
continue;
}
int32_t t_42;
uint8_t t_43 = (v9 > 0);
if (t_43) {
int64_t t_44 = ((int64_t)v9 - (int64_t)1);
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v6->len, 0)) tn_panic(1, 10250879857, t_44, v6->len);
float t_45 = ((S_view_shore_mesh_ShoreSegment *)v6->p)[t_44].f1;
float t_46 = v10.f0;
float t_47 = (t_45 - t_46);
float t_48 = fabsf(t_47);
t_43 = (t_48 < (1.0f));
}
uint8_t t_49 = t_43;
switch (t_49) {
case INT64_C(1):
{
int64_t t_50 = ((int64_t)v9 - (int64_t)1);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v6->len, 0)) tn_panic(1, 10250879857, t_50, v6->len);
int32_t t_51 = ((S_view_shore_mesh_ShoreSegment *)v6->p)[t_50].f2;
t_42 = t_51;
break;
}
default: {
t_42 = (-1);
break;
}
}
v11 = t_42;
int32_t t_52;
int32_t t_53 = v6->len;
uint8_t t_54 = ((v9 + 1) < t_53);
if (t_54) {
int64_t t_55 = ((int64_t)v9 + (int64_t)1);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v6->len, 0)) tn_panic(1, 10250879858, t_55, v6->len);
float t_56 = ((S_view_shore_mesh_ShoreSegment *)v6->p)[t_55].f0;
float t_57 = v10.f1;
float t_58 = (t_56 - t_57);
float t_59 = fabsf(t_58);
t_54 = (t_59 < (1.0f));
}
uint8_t t_60 = t_54;
switch (t_60) {
case INT64_C(1):
{
int64_t t_61 = ((int64_t)v9 + (int64_t)1);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v6->len, 0)) tn_panic(1, 10250879858, t_61, v6->len);
int32_t t_62 = ((S_view_shore_mesh_ShoreSegment *)v6->p)[t_61].f2;
t_52 = t_62;
break;
}
default: {
t_52 = (-1);
break;
}
}
v12 = t_52;
int32_t t_63 = v10.f2;
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v3->len, 0)) tn_panic(1, 10250879860, t_64, v3->len);
S_view_shores2_ShoreLook t_65 = ((S_view_shores2_ShoreLook *)v3->p)[t_64];
float t_66 = v10.f0;
float t_67 = v10.f1;
float t_68 = v10.f0;
uint8_t t_69 = (t_68 > (0.5f));
if (t_69) {
uint8_t t_70 = (v11 < 0);
if (!t_70) {
int64_t t_71 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v3->len, 0)) tn_panic(1, 10250879861, t_71, v3->len);
uint8_t t_72 = ((S_view_shores2_ShoreLook *)v3->p)[t_71].f12;
t_70 = (t_72 != 1);
}
t_69 = t_70;
}
float t_73 = v10.f1;
float t_74 = v4.f6;
uint8_t t_75 = ((uint8_t)tn_lt_f32(t_73, (t_74 - (0.5f))));
if (t_75) {
uint8_t t_76 = (v12 < 0);
if (!t_76) {
int64_t t_77 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v3->len, 0)) tn_panic(1, 10250879862, t_77, v3->len);
uint8_t t_78 = ((S_view_shores2_ShoreLook *)v3->p)[t_77].f12;
t_76 = (t_78 != 1);
}
t_75 = t_76;
}
tn_arr * t_79 = tn_arr_new(0, 4, 10250879862);
S_view_shore_mesh__Span * t_80 = tn_alloc(sizeof(S_view_shore_mesh__Span));
t_80->f0 = t_65;
t_80->f1 = v5;
t_80->f2 = t_66;
t_80->f3 = t_67;
t_80->f4 = v11;
t_80->f5 = v12;
t_80->f6 = t_69;
t_80->f7 = t_75;
t_80->f8 = t_79;
f__span_view_shore_mesh(v2, t_80);
}

}

}


tn_map * t_81 = tn_map_new(0);
v13 = t_81;
void * t_82 = v1->f2;
v14 = t_82;
tn_arr * t_83 = v2->f11;
tn_arr * t_84 = t_83;
for (int64_t it_84 = 0; it_84 < t_84->len; it_84++) { 
v15 = ((S_view_shore_mesh_ShorePlace *)t_84->p)[it_84];
tn_arr * t_85 = v0->f4;
int32_t t_86 = v15.f0;
int64_t t_87 = (int64_t)t_86;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)t_85->len, 0)) tn_panic(1, 10250879869, t_87, t_85->len);
uint8_t t_88 = ((S_view_shore_mesh_ShoreThing *)t_85->p)[t_87].f4;
if (t_88) {
((void (*)(void *, S_view_shore_mesh_ShorePlace))*(void **)v14)(v14, v15);
continue;
}
tn_arr * t_89 = v0->f5;
int32_t t_90 = v15.f0;
int64_t t_91 = (int64_t)t_90;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_89->len, 0)) tn_panic(1, 10250879873, t_91, t_89->len);
tn_str * t_92 = ((tn_str * *)t_89->p)[t_91];
v16 = t_92;
uint8_t t_93 = tn_map_find(v13, (int64_t)v16, 1) != 0;
if ((!t_93)) {
float t_94 = v2->f1;
tn_arr * t_95 = f_shape_road_shapes(v16, t_94);
*(tn_arr * *)tn_map_put(v13, (int64_t)v16, 1) = t_95;
}
tn_arr * t_96 = *(tn_arr * *)tn_map_at(v13, (int64_t)v16, 1, 10250879875);
f__shape_view_shore_mesh(v2, t_96, v15);
}


tn_arr * t_97 = tn_arr_new(0, sizeof(S_model_draft_DraftVertex), 10250879877);
v17 = t_97;
tn_arr * t_98 = v2->f4;
tn_arr * t_99 = tn_arr_copy(t_98, 8, 10250879878);
v18 = t_99;
tn_sort(v18, 6);
int32_t t_100 = v18->len;
int32_t t_101 = t_100;
{
for (v19 = 0; v19 < t_101; v19++) { 
tn_arr * t_102 = v2->f5;
tn_map * t_103 = v2->f3;
int64_t t_104 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v18->len, 0)) tn_panic(1, 10250879881, t_104, v18->len);
int64_t t_105 = ((int64_t *)v18->p)[t_104];
int32_t t_106 = *(int32_t *)tn_map_at(t_103, (int64_t)t_105, 0, 10250879881);
int64_t t_107 = (int64_t)t_106;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)t_102->len, 0)) tn_panic(1, 10250879881, t_107, t_102->len);
tn_arr * t_108 = ((tn_arr * *)t_102->p)[t_107];
v20 = t_108;
{
for (v21 = 0; v21 < 36; v21++) { 
int64_t t_109 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v20->len, 0)) tn_panic(1, 10250879882, t_109, v20->len);
S_view_shore_mesh__Pile * t_110 = ((S_view_shore_mesh__Pile * *)v20->p)[t_109];
tn_arr * t_111 = t_110->f1;
int32_t t_112 = t_111->len;
if ((t_112 > 0)) {
int64_t t_113 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v20->len, 0)) tn_panic(1, 10250879882, t_113, v20->len);
S_view_shore_mesh__Pile * t_114 = ((S_view_shore_mesh__Pile * *)v20->p)[t_113];
v22 = t_114;
int32_t t_115;
uint8_t t_116 = (v21 < (100 - 70));
switch (t_116) {
case INT64_C(1):
{
t_115 = v21;
break;
}
default: {
t_115 = (v21 + 70);
break;
}
}
v24 = t_115;
tn_arr * t_117 = v22->f0;
v27 = t_117;
uint8_t t_118 = (v24 == 101);
if (!t_118) {
t_118 = (v24 == 102);
}
uint8_t t_119 = t_118;
if (!t_119) {
t_119 = (v24 == 6);
}
uint8_t t_120 = t_119;
if (!t_120) {
t_120 = (v24 == 15);
}
if (t_120) {
f__smooth_view_shore_mesh(v27);
}
tn_arr * t_121 = v22->f1;
tn_arr * t_122 = v22->f1;
int32_t t_123 = t_122->len;
f_tangents(v27, t_121, 0, t_123);
int64_t t_124 = (int64_t)0;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)v27->len, 0)) tn_panic(1, 10250879818, t_124, v27->len);
S_model_draft_DraftVertex t_125 = ((S_model_draft_DraftVertex *)v27->p)[t_124];
S_vec3 t_126 = f_place_model_draft(t_125);
v28 = t_126;
v29 = v28;
tn_arr * t_127 = v27;
for (int64_t it_127 = 0; it_127 < t_127->len; it_127++) { 
v30 = ((S_model_draft_DraftVertex *)t_127->p)[it_127];
float t_128 = v30.f0;
float t_129 = v30.f1;
float t_130 = v30.f2;
S_vec3 t_131 = f_shader_new_vec3_float_float_float(t_128, t_129, t_130);
S_vec3 t_132 = f_shader_fn_min_vec3_vec3(v28, t_131);
v28 = t_132;
float t_133 = v30.f0;
float t_134 = v30.f1;
float t_135 = v30.f2;
S_vec3 t_136 = f_shader_new_vec3_float_float_float(t_133, t_134, t_135);
S_vec3 t_137 = f_shader_fn_max_vec3_vec3(v29, t_136);
v29 = t_137;
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, sizeof(S_model_draft_DraftVertex));
((S_model_draft_DraftVertex *)v17->p)[v17->len++] = v30;
}


tn_arr * t_138 = v22->f1;
v31 = t_138;
int32_t t_139 = v31->len;
v32 = t_139;
void * t_140 = v1->f0;
v33 = t_140;
void * t_141 = v1->f1;
v34 = t_141;
int32_t t_142 = v27->len;
float t_143 = v28.f0;
float t_144 = v28.f1;
float t_145 = v28.f2;
float t_146 = v29.f0;
float t_147 = v29.f1;
float t_148 = v29.f2;
S_view_shore_mesh_ShorePart t_149 = (S_view_shore_mesh_ShorePart){ .f0 = v19, .f1 = v24, .f2 = t_142, .f3 = v32, .f4 = t_143, .f5 = t_144, .f6 = t_145, .f7 = t_146, .f8 = t_147, .f9 = t_148 };
((void (*)(void *, S_view_shore_mesh_ShorePart))*(void **)v33)(v33, t_149);
int32_t t_150 = (16 - (v32 % 16));
int32_t t_151 = (t_150 % 16);
{
for (v35 = 0; v35 < t_151; v35++) { 
if (__builtin_expect(v31->len == v31->cap, 0)) tn_grow(v31, 4);
((int32_t *)v31->p)[v31->len++] = 0;
}

}

v36 = 0;
for (;;) { 
if (!(v36 < v32)) break;
int32_t t_152; if (__builtin_expect(__builtin_sub_overflow(v32, v36, &t_152), 0)) tn_panic(217, 10250879833, 0, 0);
int32_t t_153 = t_152 < 16 ? t_152 : 16;
int64_t t_154 = (int64_t)v36;
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_154, v31->len);
int32_t t_155 = ((int32_t *)v31->p)[t_154];
int64_t t_156 = ((int64_t)v36 + (int64_t)1);
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_156, v31->len);
int32_t t_157 = ((int32_t *)v31->p)[t_156];
int32_t t_158; if (__builtin_expect(__builtin_add_overflow(v36, 2, &t_158), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_159 = (int64_t)t_158;
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_159, v31->len);
int32_t t_160 = ((int32_t *)v31->p)[t_159];
int32_t t_161; if (__builtin_expect(__builtin_add_overflow(v36, 3, &t_161), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_162 = (int64_t)t_161;
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_162, v31->len);
int32_t t_163 = ((int32_t *)v31->p)[t_162];
int32_t t_164; if (__builtin_expect(__builtin_add_overflow(v36, 4, &t_164), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_165 = (int64_t)t_164;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_165, v31->len);
int32_t t_166 = ((int32_t *)v31->p)[t_165];
int32_t t_167; if (__builtin_expect(__builtin_add_overflow(v36, 5, &t_167), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_168 = (int64_t)t_167;
if (__builtin_expect((uint64_t)t_168 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_168, v31->len);
int32_t t_169 = ((int32_t *)v31->p)[t_168];
int32_t t_170; if (__builtin_expect(__builtin_add_overflow(v36, 6, &t_170), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_171 = (int64_t)t_170;
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_171, v31->len);
int32_t t_172 = ((int32_t *)v31->p)[t_171];
int32_t t_173; if (__builtin_expect(__builtin_add_overflow(v36, 7, &t_173), 0)) tn_panic(217, 10250879833, 0, 0);
int64_t t_174 = (int64_t)t_173;
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879833, t_174, v31->len);
int32_t t_175 = ((int32_t *)v31->p)[t_174];
int32_t t_176; if (__builtin_expect(__builtin_add_overflow(v36, 8, &t_176), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_177 = (int64_t)t_176;
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_177, v31->len);
int32_t t_178 = ((int32_t *)v31->p)[t_177];
int32_t t_179; if (__builtin_expect(__builtin_add_overflow(v36, 9, &t_179), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_180 = (int64_t)t_179;
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_180, v31->len);
int32_t t_181 = ((int32_t *)v31->p)[t_180];
int32_t t_182; if (__builtin_expect(__builtin_add_overflow(v36, 10, &t_182), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_183 = (int64_t)t_182;
if (__builtin_expect((uint64_t)t_183 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_183, v31->len);
int32_t t_184 = ((int32_t *)v31->p)[t_183];
int32_t t_185; if (__builtin_expect(__builtin_add_overflow(v36, 11, &t_185), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_186 = (int64_t)t_185;
if (__builtin_expect((uint64_t)t_186 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_186, v31->len);
int32_t t_187 = ((int32_t *)v31->p)[t_186];
int32_t t_188; if (__builtin_expect(__builtin_add_overflow(v36, 12, &t_188), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_189 = (int64_t)t_188;
if (__builtin_expect((uint64_t)t_189 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_189, v31->len);
int32_t t_190 = ((int32_t *)v31->p)[t_189];
int32_t t_191; if (__builtin_expect(__builtin_add_overflow(v36, 13, &t_191), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_192 = (int64_t)t_191;
if (__builtin_expect((uint64_t)t_192 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_192, v31->len);
int32_t t_193 = ((int32_t *)v31->p)[t_192];
int32_t t_194; if (__builtin_expect(__builtin_add_overflow(v36, 14, &t_194), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_195 = (int64_t)t_194;
if (__builtin_expect((uint64_t)t_195 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_195, v31->len);
int32_t t_196 = ((int32_t *)v31->p)[t_195];
int32_t t_197; if (__builtin_expect(__builtin_add_overflow(v36, 15, &t_197), 0)) tn_panic(217, 10250879834, 0, 0);
int64_t t_198 = (int64_t)t_197;
if (__builtin_expect((uint64_t)t_198 >= (uint64_t)v31->len, 0)) tn_panic(1, 10250879834, t_198, v31->len);
int32_t t_199 = ((int32_t *)v31->p)[t_198];
S_view_shore_mesh_ShoreCorners t_200 = (S_view_shore_mesh_ShoreCorners){ .f0 = t_153, .f1 = t_155, .f2 = t_157, .f3 = t_160, .f4 = t_163, .f5 = t_166, .f6 = t_169, .f7 = t_172, .f8 = t_175, .f9 = t_178, .f10 = t_181, .f11 = t_184, .f12 = t_187, .f13 = t_190, .f14 = t_193, .f15 = t_196, .f16 = t_199 };
((void (*)(void *, S_view_shore_mesh_ShoreCorners))*(void **)v34)(v34, t_200);
int32_t t_201; if (__builtin_expect(__builtin_add_overflow(v36, 16, &t_201), 0)) tn_panic(217, 10250879835, 0, 0);
v36 = t_201;
}


}
}

}

}

}

S_view_shore_mesh__Pile * t_202 = v2->f6;
tn_arr * t_203 = t_202->f1;
int32_t t_204 = t_203->len;
if ((t_204 > 0)) {
S_view_shore_mesh__Pile * t_205 = v2->f6;
f__give_view_shore_mesh(t_205, (-1), 103, v17, v1);
}
return v17;
}
static inline float f__cloud_view_shore_mesh(float v0, float v1, int32_t v2, int32_t v3) {
float v4;
float v5;
float v6;
int32_t v7;
int32_t v8;
v4 = (0.0f);
v5 = (0.0f);
v6 = (0.5f);
v7 = 8;
int32_t t_1 = v3;
{
for (v8 = 0; v8 < t_1; v8++) { 
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v2, v8, &t_2), 0)) tn_panic(217, 10250879896, 0, 0);
float t_3 = f_noise_tile_noise((v0 * ((float)v7)), (v1 * ((float)v7)), v7, t_2);
v4 = (v4 + (t_3 * v6));
v5 = (v5 + v6);
v6 = (v6 * (0.5f));
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v7, 2, &t_4), 0)) tn_panic(217, 10250879899, 0, 0);
v7 = t_4;
}

}

return (v4 / v5);
}
static tn_arr * f_tile_view_shore_mesh(int32_t v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
float v5;
float v6;
int32_t v7;
float v8;
int32_t v9;
S_vec3 v10;
uint8_t t_1 = (v0 < 100);
if (!t_1) {
t_1 = (v0 > 103);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 < 1);
}
if (t_2) {
tn_arr * t_3 = tn_arr_new(0, 1, 10250879906);
return t_3;
}
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, v1, &t_4), 0)) tn_panic(217, 10250879907, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(t_4, 4, &t_5), 0)) tn_panic(217, 10250879907, 0, 0);
tn_arr * t_6 = tn_arr_fill(t_5, &(uint8_t){ 255 }, 1, 10250879907);
v2 = t_6;
int32_t t_7 = v1;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
{
for (v3 = 0; v3 < t_7; v3++) { 
int32_t t_9 = v1;
{
for (v4 = 0; v4 < t_9; v4++) { 
v5 = (((float)v4) / ((float)v1));
v6 = (((float)v3) / ((float)v1));
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v3, v1, &t_10), 0)) tn_panic(217, 10250879912, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v4, &t_11), 0)) tn_panic(217, 10250879912, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(t_11, 4, &t_12), 0)) tn_panic(217, 10250879912, 0, 0);
v7 = t_12;
if ((v0 == 103)) {
float t_13 = f__cloud_view_shore_mesh(v5, v6, 91, 4);
v8 = t_13;
int64_t t_14 = v7;
int64_t t_15 = INT64_C(0) + t_14;
if (__builtin_expect_with_probability(tn_fits_int(t_15, 0, 3) && tn_fits(t_15, 0, 3, l_8), 1, 1.0)) {
for (v9 = 0; v9 < 3; v9++) { 
int64_t t_16 = ((int64_t)v7 + (int64_t)v9);
((tn_u8 *)d_8)[t_16] = 247;
}
} else {
for (v9 = 0; v9 < 3; v9++) { 
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v7, v9, &t_17), 0)) tn_panic(217, 10250879915, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_8, 0)) tn_panic(1, 10250879915, t_18, l_8);
((tn_u8 *)d_8)[t_18] = 247;
}

}

int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_19), 0)) tn_panic(217, 10250879916, 0, 0);
int64_t t_20 = (int64_t)t_19;
float t_21 = f_limit_view_shores(((v8 - (0.35f)) * (2.2f)), (0.0f), (1.0f));
int32_t t_22 = tn_f2i32((t_21 * (255.0f)));
if (__builtin_expect((uint8_t)t_22 != t_22, 0)) tn_panic(17, 10250879916, t_22, 1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_8, 0)) tn_panic(1, 10250879916, t_20, l_8);
((tn_u8 *)d_8)[t_20] = t_22;
continue;
}
S_vec3 t_23;
uint8_t t_24 = (v0 == 100);
switch (t_24) {
case INT64_C(1):
{
S_vec3 t_25 = f__blocks_view_shore_mesh(v5, v6);
t_23 = t_25;
break;
}
default: {
S_vec3 t_26;
uint8_t t_27 = (v0 == 101);
switch (t_27) {
case INT64_C(1):
{
S_vec3 t_28 = f__cracks(v5, v6);
t_26 = t_28;
break;
}
default: {
S_vec3 t_29 = f__grains_view_shore_mesh(v5, v6, v4, v3);
t_26 = t_29;
break;
}
}
t_23 = t_26;
break;
}
}
v10 = t_23;
int64_t t_30 = (int64_t)v7;
float t_31 = v10.f0;
int32_t t_32 = f__byte_view_shore_mesh(t_31);
if (__builtin_expect((uint8_t)t_32 != t_32, 0)) tn_panic(17, 10250879920, t_32, 1);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_8, 0)) tn_panic(1, 10250879920, t_30, l_8);
((tn_u8 *)d_8)[t_30] = t_32;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_33), 0)) tn_panic(217, 10250879921, 0, 0);
int64_t t_34 = (int64_t)t_33;
float t_35 = v10.f1;
int32_t t_36 = f__byte_view_shore_mesh(t_35);
if (__builtin_expect((uint8_t)t_36 != t_36, 0)) tn_panic(17, 10250879921, t_36, 1);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_8, 0)) tn_panic(1, 10250879921, t_34, l_8);
((tn_u8 *)d_8)[t_34] = t_36;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_37), 0)) tn_panic(217, 10250879922, 0, 0);
int64_t t_38 = (int64_t)t_37;
float t_39 = v10.f2;
int32_t t_40 = f__byte_view_shore_mesh(t_39);
if (__builtin_expect((uint8_t)t_40 != t_40, 0)) tn_panic(17, 10250879922, t_40, 1);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_8, 0)) tn_panic(1, 10250879922, t_38, l_8);
((tn_u8 *)d_8)[t_38] = t_40;
}

}

}

}

return v2;
}
static inline S_vec3 f__blocks_view_shore_mesh(float v0, float v1) {
int32_t v2;
float v3;
float v4;
float v5;
float v6;
float v7;
float v8;
int32_t t_1 = tn_f2i32((v1 * (4.0f)));
v2 = t_1;
float t_2;
uint8_t t_3 = ((v2 % 2) == 1);
switch (t_3) {
case INT64_C(1):
{
t_2 = (0.5f);
break;
}
default: {
t_2 = (0.0f);
break;
}
}
v3 = ((v0 * (2.0f)) + t_2);
int32_t t_4 = tn_f2i32(v3);
v4 = (v3 - ((float)t_4));
v5 = ((v1 * (4.0f)) - ((float)v2));
float t_5 = tn_min_f32(v4, ((1.0f) - v4));
float t_6 = tn_min_f32((v5 * (2.0f)), (((1.0f) - v5) * (2.0f)));
float t_7 = tn_min_f32(t_5, t_6);
v6 = t_7;
if ((v6 < (0.025f))) {
S_vec3 t_8 = f_shader_new_vec3_float((0.28f));
return t_8;
}
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v2, 4, &t_9), 0)) tn_panic(217, 10250879936, 0, 0);
int32_t t_10 = tn_f2i32(v3);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 10250879936, 0, 0);
float t_12 = f_chance_tile_noise(t_11, 3, 9);
float t_13 = f__cloud_view_shore_mesh(v0, v1, 21, 5);
v7 = (((0.46f) + (t_12 * (0.12f))) + ((t_13 - (0.5f)) * (0.18f)));
float t_14;
uint8_t t_15 = (v6 < (0.05f));
switch (t_15) {
case INT64_C(1):
{
t_14 = (0.82f);
break;
}
default: {
t_14 = (1.0f);
break;
}
}
v8 = t_14;
S_vec3 t_16 = f_shader_new_vec3_float_float_float((v7 * (1.02f)), (v7 * (0.99f)), (v7 * (0.93f)));
S_vec3 t_17 = f_shader_mul_vec3_float(t_16, v8);
return t_17;
}
static inline S_vec3 f__cracks(float v0, float v1) {
float v2;
float v3;
float v4;
float t_1 = f__cloud_view_shore_mesh(v0, v1, 41, 5);
v2 = t_1;
float t_2;
float t_3 = f__cloud_view_shore_mesh((v0 + (0.3f)), v1, 57, 4);
float t_4 = (t_3 - (0.5f));
float t_5 = fabsf(t_4);
uint8_t t_6 = (t_5 < (0.018f));
switch (t_6) {
case INT64_C(1):
{
t_2 = (0.55f);
break;
}
default: {
t_2 = (1.0f);
break;
}
}
v3 = t_2;
v4 = (((0.3f) + ((v2 - (0.5f)) * (0.45f))) * v3);
S_vec3 t_7 = f_shader_new_vec3_float_float_float((v4 * (1.05f)), (v4 * (0.98f)), (v4 * (0.9f)));
return t_7;
}
static inline S_vec3 f__grains_view_shore_mesh(float v0, float v1, int32_t v2, int32_t v3) {
float v4;
float v5;
float v6;
float t_1 = f__cloud_view_shore_mesh(v0, v1, 71, 5);
v4 = t_1;
float t_2 = f_chance_tile_noise(v2, v3, 5);
v5 = t_2;
float t_3;
uint8_t t_4 = (v5 > (0.985f));
switch (t_4) {
case INT64_C(1):
{
t_3 = (0.25f);
break;
}
default: {
t_3 = (0.0f);
break;
}
}
float t_5;
uint8_t t_6 = (v5 < (0.01f));
switch (t_6) {
case INT64_C(1):
{
t_5 = (0.12f);
break;
}
default: {
t_5 = (0.0f);
break;
}
}
v6 = ((((0.8f) + ((v4 - (0.5f)) * (0.18f))) - t_3) + t_5);
S_vec3 t_7 = f_shader_new_vec3_float_float_float((v6 * (0.96f)), (v6 * (0.86f)), (v6 * (0.66f)));
return t_7;
}
static inline float f_far_view_shores(float v0, float v1) {
double t_1 = sqrt(((((double)v0) * ((double)v0)) + (((double)v1) * ((double)v1))));
return ((float)t_1);
}
static inline float f_limit_view_shores(float v0, float v1, float v2) {
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v0, v1));
switch (t_2) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
float t_3;
uint8_t t_4 = ((uint8_t)tn_lt_f32(v2, v0));
switch (t_4) {
case INT64_C(1):
{
t_3 = v2;
break;
}
default: {
t_3 = v0;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int32_t f_whole_view_shores(float v0) {
int32_t v1;
int32_t t_1 = tn_f2i32(v0);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = ((uint8_t)tn_lt_f32(v0, ((float)v1)));
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_4), 0)) tn_panic(217, 10267656227, 0, 0);
t_2 = t_4;
break;
}
default: {
t_2 = v1;
break;
}
}
return t_2;
}
static inline int32_t f__up_view_shores(float v0) {
int32_t v1;
int32_t t_1 = tn_f2i32(v0);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = ((uint8_t)tn_lt_f32(((float)v1), v0));
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 10267656231, 0, 0);
t_2 = t_4;
break;
}
default: {
t_2 = v1;
break;
}
}
return t_2;
}
static inline float f_wave(float v0, int32_t v1) {
int32_t v2;
float v3;
float v4;
float v5;
int32_t t_1 = f_whole_view_shores(v0);
v2 = t_1;
v3 = (v0 - ((float)v2));
v4 = ((v3 * v3) * ((3.0f) - ((2.0f) * v3)));
float t_2 = f_chance_tile_noise(v2, v1, 7);
v5 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_3), 0)) tn_panic(217, 10267656240, 0, 0);
float t_4 = f_chance_tile_noise(t_3, v1, 7);
return (v5 + ((t_4 - v5) * v4));
}
static inline float f_cliff_height(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3, float v4, float v5, uint8_t v6, uint8_t v7) {
float v8;
float v9;
float v10;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 31, &t_1), 0)) tn_panic(217, 10267656245, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v2, &t_2), 0)) tn_panic(217, 10267656245, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 5, &t_3), 0)) tn_panic(217, 10267656245, 0, 0);
float t_4 = f_wave((v3 / (23.0f)), t_3);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v1, 31, &t_5), 0)) tn_panic(217, 10267656245, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v2, &t_6), 0)) tn_panic(217, 10267656245, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 11, &t_7), 0)) tn_panic(217, 10267656245, 0, 0);
float t_8 = f_wave((v3 / (7.0f)), t_7);
v8 = ((t_4 * (0.7f)) + (t_8 * (0.3f)));
float t_9 = v0.f5;
float t_10 = v0.f6;
float t_11 = v0.f5;
v9 = (t_9 + ((t_10 - t_11) * v8));
v10 = (1.0f);
if (v6) {
float t_12 = f_limit_view_shores(((v3 - v4) / (14.0f)), (0.0f), (1.0f));
float t_13 = tn_min_f32(v10, t_12);
v10 = t_13;
}
if (v7) {
float t_14 = f_limit_view_shores(((v5 - v3) / (14.0f)), (0.0f), (1.0f));
float t_15 = tn_min_f32(v10, t_14);
v10 = t_15;
}
v10 = ((v10 * v10) * ((3.0f) - ((2.0f) * v10)));
float t_16 = tn_max_f32((0.8f), (v9 * ((0.12f) + ((0.88f) * v10))));
return t_16;
}
static inline float f_beach_width(S_view_shores2_ShoreLook v0, int32_t v1, int32_t v2, float v3) {
float t_1 = v0.f10;
float t_2 = v0.f11;
float t_3 = v0.f10;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 17, &t_4), 0)) tn_panic(217, 10267656254, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, v2, &t_5), 0)) tn_panic(217, 10267656254, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 3, &t_6), 0)) tn_panic(217, 10267656254, 0, 0);
float t_7 = f_wave((v3 / (31.0f)), t_6);
return (t_1 + ((t_2 - t_3) * t_7));
}
static inline float f_footprint_view_shores_n(S_view_shores2_ShoreLook v0, float v1) {
float t_1;
uint8_t t_2 = v0.f12;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(0):
{
float t_4 = v0.f3;
t_1 = (t_4 / v1);
break;
}
case INT64_C(1):
{
float t_5 = v0.f6;
float t_6 = v0.f7;
float t_7 = f__tan(((t_6 * (3.1415927f)) / (180.0f)));
float t_8 = v0.f9;
float t_9 = v0.f6;
t_1 = ((((t_5 / t_7) + t_8) + (t_9 * (1.4f))) / v1);
break;
}
default: {
float t_10 = v0.f11;
t_1 = (t_10 / v1);
break;
}
}
return t_1;
}
static inline float f__tan(float v0) {
float v1;
v1 = (f_tanf(v0));
return v1;
}
static inline float f__bend_view_shores(float v0, float v1, float v2, float v3, float v4) {
float v5;
float v6;
v5 = (v4 * v4);
v6 = (v5 * v4);
float t_1 = (((v1 * (2.0f)) + ((v2 - v0) * v4)) + (((((v0 * (2.0f)) - (v1 * (5.0f))) + (v2 * (4.0f))) - v3) * v5)) + (((((v1 * (3.0f)) - v0) - (v2 * (3.0f))) + v3) * v6);
return ((0.5f) * t_1);
}
static tn_arr * f__line_view_shores(tn_arr * v0) {
int32_t v1;
tn_arr * v2;
int32_t v3;
S_vec3 v4;
S_vec3 v5;
S_vec3 v6;
S_vec3 v7;
int32_t v8;
int32_t v9;
float v10;
int32_t t_1 = v0->len;
v1 = t_1;
if ((v1 < 2)) {
return v0;
}
tn_arr * t_2 = tn_arr_new(0, sizeof(S_vec3), 10267656282);
v2 = t_2;
int32_t t_3 = (v1 - 1);
{
for (v3 = 0; v3 < t_3; v3++) { 
int32_t t_4;
uint8_t t_5 = (v3 > 0);
switch (t_5) {
case INT64_C(1):
{
t_4 = (v3 - 1);
break;
}
default: {
t_4 = 0;
break;
}
}
int64_t t_6 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656284, t_6, v0->len);
S_vec3 t_7 = ((S_vec3 *)v0->p)[t_6];
v4 = t_7;
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656285, t_8, v0->len);
S_vec3 t_9 = ((S_vec3 *)v0->p)[t_8];
v5 = t_9;
int64_t t_10 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656286, t_10, v0->len);
S_vec3 t_11 = ((S_vec3 *)v0->p)[t_10];
v6 = t_11;
int32_t t_12 = (v3 + 2);
int32_t t_13 = (v1 - 1);
int32_t t_14 = t_13 < t_12 ? t_13 : t_12;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656287, t_15, v0->len);
S_vec3 t_16 = ((S_vec3 *)v0->p)[t_15];
v7 = t_16;
float t_17 = v6.f0;
float t_18 = v5.f0;
float t_19 = v6.f1;
float t_20 = v5.f1;
float t_21 = f_far_view_shores((t_17 - t_18), (t_19 - t_20));
int32_t t_22 = f__up_view_shores((t_21 / (0.25f)));
int32_t t_23 = t_22 > 1 ? t_22 : 1;
v8 = t_23;
int32_t t_24 = v8;
{
for (v9 = 0; v9 < t_24; v9++) { 
v10 = (((float)v9) / ((float)v8));
float t_25 = v4.f0;
float t_26 = v5.f0;
float t_27 = v6.f0;
float t_28 = v7.f0;
float t_29 = f__bend_view_shores(t_25, t_26, t_27, t_28, v10);
float t_30 = v4.f1;
float t_31 = v5.f1;
float t_32 = v6.f1;
float t_33 = v7.f1;
float t_34 = f__bend_view_shores(t_30, t_31, t_32, t_33, v10);
float t_35 = v4.f2;
float t_36 = v5.f2;
float t_37 = v6.f2;
float t_38 = v7.f2;
float t_39 = f__bend_view_shores(t_35, t_36, t_37, t_38, v10);
S_vec3 t_40 = f_shader_new_vec3_float_float_float(t_29, t_34, t_39);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, sizeof(S_vec3));
((S_vec3 *)v2->p)[v2->len++] = t_40;
}

}

}

}

int64_t t_41 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656294, t_41, v0->len);
S_vec3 t_42 = ((S_vec3 *)v0->p)[t_41];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, sizeof(S_vec3));
((S_vec3 *)v2->p)[v2->len++] = t_42;
return v2;
}
static void f__bank_view_shores(tn_arr * v0, uint8_t v1, int32_t v2, S_view_shores2_ShoreMap v3, tn_arr * v4, tn_arr * v5, int32_t v6) {
int32_t v7;
float v8;
float v9;
float v10;
int32_t v11;
uint8_t v12;
uint8_t v13;
uint8_t v14;
float v15;
int32_t v16;
S_vec3 v17;
S_vec3 v18;
float v19;
float v20;
float v21;
float v22;
float v23;
float v24;
float v25;
float v26;
float v27;
float v28;
S_view_shores2_ShorePoint v29;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
v7 = t_1;
int32_t t_2 = v3.f0;
v8 = ((float)t_2);
int32_t t_3 = v3.f1;
v9 = ((float)t_3);
v10 = ((float)v2);
int32_t t_4 = v4->len;
v11 = t_4;
v12 = 0;
v13 = 0;
v14 = 0;
v15 = (0.0f);
int32_t t_5 = v7;
{
for (v16 = 0; v16 < t_5; v16++) { 
int32_t t_6;
uint8_t t_7 = (v16 > 0);
switch (t_7) {
case INT64_C(1):
{
t_6 = (v16 - 1);
break;
}
default: {
t_6 = 0;
break;
}
}
int64_t t_8 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656320, t_8, v0->len);
S_vec3 t_9 = ((S_vec3 *)v0->p)[t_8];
v17 = t_9;
int32_t t_10 = (v16 + 1);
int32_t t_11 = (v7 - 1);
int32_t t_12 = t_11 < t_10 ? t_11 : t_10;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656321, t_13, v0->len);
S_vec3 t_14 = ((S_vec3 *)v0->p)[t_13];
v18 = t_14;
float t_15 = v18.f0;
float t_16 = v17.f0;
v19 = (t_15 - t_16);
float t_17 = v18.f1;
float t_18 = v17.f1;
v20 = (t_17 - t_18);
float t_19 = f_far_view_shores(v19, v20);
v21 = t_19;
if ((v21 <= (0.0f))) {
continue;
}
v22 = (v19 / v21);
v23 = (v20 / v21);
int64_t t_20 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656328, t_20, v0->len);
float t_21 = ((S_vec3 *)v0->p)[t_20].f0;
v24 = t_21;
int64_t t_22 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656329, t_22, v0->len);
float t_23 = ((S_vec3 *)v0->p)[t_22].f1;
v25 = t_23;
v26 = ((0.0f) - v23);
v27 = v22;
if ((v1 == 0)) {
int64_t t_24 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656333, t_24, v0->len);
float t_25 = ((S_vec3 *)v0->p)[t_24].f2;
float t_26 = v3.f2;
v28 = ((t_25 * (0.5f)) / t_26);
v24 = (v24 + ((v26 * v28) * v10));
v25 = (v25 + ((v27 * v28) * v10));
v26 = (v26 * v10);
v27 = (v27 * v10);
} else {
float t_27;
uint8_t t_28 = (v1 == 1);
switch (t_28) {
case INT64_C(1):
{
t_27 = v27;
break;
}
default: {
float t_29;
uint8_t t_30 = (v1 == 2);
switch (t_30) {
case INT64_C(1):
{
t_29 = ((0.0f) - v27);
break;
}
default: {
float t_31;
uint8_t t_32 = (v1 == 3);
switch (t_32) {
case INT64_C(1):
{
t_31 = v26;
break;
}
default: {
t_31 = ((0.0f) - v26);
break;
}
}
t_29 = t_31;
break;
}
}
t_27 = t_29;
break;
}
}
if (((uint8_t)tn_lt_f32((0.0f), t_27))) {
v26 = ((0.0f) - v26);
v27 = ((0.0f) - v27);
}
}
uint8_t t_33 = (v24 < (1.0f));
if (!t_33) {
t_33 = (v25 < (1.0f));
}
uint8_t t_34 = t_33;
if (!t_34) {
t_34 = ((uint8_t)tn_lt_f32((v8 - (1.0f)), v24));
}
uint8_t t_35 = t_34;
if (!t_35) {
t_35 = ((uint8_t)tn_lt_f32((v9 - (1.0f)), v25));
}
v14 = t_35;
if ((!v12)) {
v13 = v14;
}
v12 = 1;
uint8_t t_36 = (v24 >= (-0.5f));
if (t_36) {
t_36 = (v25 >= (-0.5f));
}
uint8_t t_37 = t_36;
if (t_37) {
t_37 = (v24 <= (v8 + (0.5f)));
}
uint8_t t_38 = t_37;
if (t_38) {
t_38 = (v25 <= (v9 + (0.5f)));
}
if ((!t_38)) {
continue;
}
int32_t t_39 = v4->len;
if ((t_39 > v11)) {
int32_t t_40 = v4->len;
int64_t t_41 = ((int64_t)t_40 - (int64_t)1);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v4->len, 0)) tn_panic(1, 10267656347, t_41, v4->len);
S_view_shores2_ShorePoint t_42 = ((S_view_shores2_ShorePoint *)v4->p)[t_41];
v29 = t_42;
float t_43 = v29.f0;
float t_44 = v29.f1;
float t_45 = f_far_view_shores((v24 - t_43), (v25 - t_44));
float t_46 = v3.f2;
v15 = (v15 + (t_45 * t_46));
}
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_view_shores2_ShorePoint), ks);
((S_view_shores2_ShorePoint *)v4->p)[v4->len++] = ((S_view_shores2_ShorePoint){ .f0 = v24, .f1 = v25, .f2 = v26, .f3 = v27, .f4 = v15, .f5 = 0 });
}

}

int64_t t_47 = (int64_t)v6;
int32_t t_48 = v4->len;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v5->len, 0)) tn_panic(1, 10267656352, t_47, v5->len);
((int64_t *)v5->p)[t_47] = (((int64_t)t_48) - ((int64_t)v11));
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_49), 0)) tn_panic(217, 10267656353, 0, 0);
int64_t t_50 = (int64_t)t_49;
int64_t t_51;
uint8_t t_52 = v13;
switch (t_52) {
case INT64_C(1):
{
t_51 = INT64_C(1);
break;
}
default: {
t_51 = INT64_C(0);
break;
}
}
int64_t t_53;
uint8_t t_54 = v14;
switch (t_54) {
case INT64_C(1):
{
t_53 = INT64_C(2);
break;
}
default: {
t_53 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v5->len, 0)) tn_panic(1, 10267656353, t_50, v5->len);
((int64_t *)v5->p)[t_50] = (t_51 | t_53);
}
static tn_arr * f_banks_view_shores_n(tn_arr * v0, uint8_t v1, S_view_shores2_ShoreMap v2, tn_arr * v3) {
tn_arr * v4;
tn_arr * v5;
tn_arr * t_1 = f__line_view_shores(v0);
v4 = t_1;
tn_arr * t_2 = tn_arr_new(0, sizeof(S_view_shores2_ShorePoint), 10267656360);
v5 = t_2;
int32_t t_3 = v4->len;
if ((t_3 < 2)) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 10267656362, t_4, v3->len);
((int64_t *)v3->p)[t_4] = INT64_C(-1);
return v5;
}
if ((v1 == 0)) {
f__bank_view_shores(v4, v1, (-1), v2, v5, v3, 0);
f__bank_view_shores(v4, v1, 1, v2, v5, v3, 2);
} else {
f__bank_view_shores(v4, v1, 1, v2, v5, v3, 0);
}
return v5;
}
static void f__wet_sea(tn_arr * v0, uint8_t v1, S_view_shores2_ShoreMap v2, tn_arr * v3) {
uint8_t v4;
uint8_t v5;
int32_t v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
float v13;
uint8_t v14;
float v15;
int32_t v16;
float v17;
float v18;
float v19;
int32_t v20;
float v21;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
uint8_t t_2 = (v1 == 1);
if (!t_2) {
t_2 = (v1 == 2);
}
v4 = t_2;
uint8_t t_3 = (v1 == 1);
if (!t_3) {
t_3 = (v1 == 3);
}
v5 = t_3;
int32_t t_4 = v0->len;
v6 = t_4;
tn_arr * t_5 = tn_arr_fill(v6, &(float){ (0.0f) }, 4, 10267656376);
v7 = t_5;
tn_arr * t_6 = tn_arr_fill(v6, &(float){ (0.0f) }, 4, 10267656377);
v8 = t_6;
int32_t t_7 = v6;
int64_t l_8 = v7->len; void *d_8 = (void *)v7->p;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->p;
int64_t l_10 = v8->len; void *d_10 = (void *)v8->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_7, l_8) && tn_fits(INT64_C(0), 0, t_7, l_9) && tn_fits(INT64_C(0), 0, t_7, l_10), 1, 1.0)) {
for (v9 = 0; v9 < t_7; v9++) { 
int64_t t_11 = (int64_t)v9;
float t_12;
uint8_t t_13 = v4;
switch (t_13) {
case INT64_C(1):
{
int64_t t_14 = (int64_t)v9;
float t_15 = ((S_vec3 *)d_9)[t_14].f0;
t_12 = t_15;
break;
}
default: {
int64_t t_16 = (int64_t)v9;
float t_17 = ((S_vec3 *)d_9)[t_16].f1;
t_12 = t_17;
break;
}
}
((float *)d_8)[t_11] = t_12;
int64_t t_18 = (int64_t)v9;
float t_19;
uint8_t t_20 = v4;
switch (t_20) {
case INT64_C(1):
{
int64_t t_21 = (int64_t)v9;
float t_22 = ((S_vec3 *)d_9)[t_21].f1;
t_19 = t_22;
break;
}
default: {
int64_t t_23 = (int64_t)v9;
float t_24 = ((S_vec3 *)d_9)[t_23].f0;
t_19 = t_24;
break;
}
}
((float *)d_10)[t_18] = t_19;
}
} else {
for (v9 = 0; v9 < t_7; v9++) { 
int64_t t_25 = (int64_t)v9;
float t_26;
uint8_t t_27 = v4;
switch (t_27) {
case INT64_C(1):
{
int64_t t_28 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_9, 0)) tn_panic(1, 10267656379, t_28, l_9);
float t_29 = ((S_vec3 *)d_9)[t_28].f0;
t_26 = t_29;
break;
}
default: {
int64_t t_30 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_9, 0)) tn_panic(1, 10267656379, t_30, l_9);
float t_31 = ((S_vec3 *)d_9)[t_30].f1;
t_26 = t_31;
break;
}
}
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_8, 0)) tn_panic(1, 10267656379, t_25, l_8);
((float *)d_8)[t_25] = t_26;
int64_t t_32 = (int64_t)v9;
float t_33;
uint8_t t_34 = v4;
switch (t_34) {
case INT64_C(1):
{
int64_t t_35 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_9, 0)) tn_panic(1, 10267656380, t_35, l_9);
float t_36 = ((S_vec3 *)d_9)[t_35].f1;
t_33 = t_36;
break;
}
default: {
int64_t t_37 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_9, 0)) tn_panic(1, 10267656380, t_37, l_9);
float t_38 = ((S_vec3 *)d_9)[t_37].f0;
t_33 = t_38;
break;
}
}
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_10, 0)) tn_panic(1, 10267656380, t_32, l_10);
((float *)d_10)[t_32] = t_33;
}

}

int32_t t_39;
uint8_t t_40 = v4;
switch (t_40) {
case INT64_C(1):
{
int32_t t_41 = v2.f0;
t_39 = t_41;
break;
}
default: {
int32_t t_42 = v2.f1;
t_39 = t_42;
break;
}
}
v10 = t_39;
int32_t t_43;
uint8_t t_44 = v4;
switch (t_44) {
case INT64_C(1):
{
int32_t t_45 = v2.f1;
t_43 = t_45;
break;
}
default: {
int32_t t_46 = v2.f0;
t_43 = t_46;
break;
}
}
v11 = t_43;
int32_t t_47 = v10;
int64_t l_48 = v7->len; void *d_48 = (void *)v7->p;
int64_t l_49 = v8->len; void *d_49 = (void *)v8->p;
int64_t l_50 = v3->len; void *d_50 = (void *)v3->p;
{
for (v12 = 0; v12 < t_47; v12++) { 
v13 = (((float)v12) + (0.5f));
v14 = 0;
v15 = (0.0f);
int32_t t_51 = (v6 - 1);
int64_t t_52 = 1;
int64_t t_53 = INT64_C(0) + t_52;
int64_t t_54 = 1;
int64_t t_55 = INT64_C(0) + t_54;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_51, l_48) && tn_fits(t_53, 0, t_51, l_48) && tn_fits(INT64_C(0), 0, t_51, l_49) && tn_fits(t_55, 0, t_51, l_49), 1, 1.0)) {
for (v16 = 0; v16 < t_51; v16++) { 
float t_56 = ((float *)d_48)[(int64_t)v16];
v17 = t_56;
float t_57 = ((float *)d_48)[((int64_t)v16 + (int64_t)1)];
v18 = t_57;
float t_58 = tn_min_f32(v17, v18);
uint8_t t_59 = ((uint8_t)tn_lt_f32(v13, t_58));
if (!t_59) {
float t_60 = tn_max_f32(v17, v18);
t_59 = ((uint8_t)tn_lt_f32(t_60, v13));
}
uint8_t t_61 = t_59;
if (!t_61) {
t_61 = (v17 == v18);
}
if (t_61) {
continue;
}
float t_62 = ((float *)d_49)[(int64_t)v16];
float t_63 = ((float *)d_49)[((int64_t)v16 + (int64_t)1)];
float t_64 = ((float *)d_49)[(int64_t)v16];
v19 = (t_62 + ((t_63 - t_64) * ((v13 - v17) / (v18 - v17))));
uint8_t t_65 = (!v14);
if (!t_65) {
uint8_t t_66;
uint8_t t_67 = v5;
switch (t_67) {
case INT64_C(1):
{
t_66 = ((uint8_t)tn_lt_f32(v15, v19));
break;
}
default: {
t_66 = ((uint8_t)tn_lt_f32(v19, v15));
break;
}
}
t_65 = t_66;
}
if (t_65) {
v15 = v19;
}
v14 = 1;
}
} else {
for (v16 = 0; v16 < t_51; v16++) { 
int64_t t_68 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_48, 0)) tn_panic(1, 10267656390, t_68, l_48);
float t_69 = ((float *)d_48)[t_68];
v17 = t_69;
int64_t t_70 = ((int64_t)v16 + (int64_t)1);
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)l_48, 0)) tn_panic(1, 10267656391, t_70, l_48);
float t_71 = ((float *)d_48)[t_70];
v18 = t_71;
float t_72 = tn_min_f32(v17, v18);
uint8_t t_73 = ((uint8_t)tn_lt_f32(v13, t_72));
if (!t_73) {
float t_74 = tn_max_f32(v17, v18);
t_73 = ((uint8_t)tn_lt_f32(t_74, v13));
}
uint8_t t_75 = t_73;
if (!t_75) {
t_75 = (v17 == v18);
}
if (t_75) {
continue;
}
int64_t t_76 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_49, 0)) tn_panic(1, 10267656393, t_76, l_49);
float t_77 = ((float *)d_49)[t_76];
int64_t t_78 = ((int64_t)v16 + (int64_t)1);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_49, 0)) tn_panic(1, 10267656393, t_78, l_49);
float t_79 = ((float *)d_49)[t_78];
int64_t t_80 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_49, 0)) tn_panic(1, 10267656393, t_80, l_49);
float t_81 = ((float *)d_49)[t_80];
v19 = (t_77 + ((t_79 - t_81) * ((v13 - v17) / (v18 - v17))));
uint8_t t_82 = (!v14);
if (!t_82) {
uint8_t t_83;
uint8_t t_84 = v5;
switch (t_84) {
case INT64_C(1):
{
t_83 = ((uint8_t)tn_lt_f32(v15, v19));
break;
}
default: {
t_83 = ((uint8_t)tn_lt_f32(v19, v15));
break;
}
}
t_82 = t_83;
}
if (t_82) {
v15 = v19;
}
v14 = 1;
}

}

if ((!v14)) {
float t_85;
int64_t t_86 = (int64_t)0;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_48, 0)) tn_panic(1, 10267656397, t_86, l_48);
float t_87 = ((float *)d_48)[t_86];
float t_88 = (t_87 - v13);
float t_89 = fabsf(t_88);
int64_t t_90 = ((int64_t)v6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_48, 0)) tn_panic(1, 10267656397, t_90, l_48);
float t_91 = ((float *)d_48)[t_90];
float t_92 = (t_91 - v13);
float t_93 = fabsf(t_92);
uint8_t t_94 = ((uint8_t)tn_lt_f32(t_89, t_93));
switch (t_94) {
case INT64_C(1):
{
int64_t t_95 = (int64_t)0;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_49, 0)) tn_panic(1, 10267656397, t_95, l_49);
float t_96 = ((float *)d_49)[t_95];
t_85 = t_96;
break;
}
default: {
int64_t t_97 = ((int64_t)v6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_49, 0)) tn_panic(1, 10267656397, t_97, l_49);
float t_98 = ((float *)d_49)[t_97];
t_85 = t_98;
break;
}
}
v15 = t_85;
}
int32_t t_99 = v11;
{
for (v20 = 0; v20 < t_99; v20++) { 
v21 = (((float)v20) + (0.5f));
uint8_t t_100;
uint8_t t_101 = v5;
switch (t_101) {
case INT64_C(1):
{
t_100 = ((uint8_t)tn_lt_f32(v15, (v21 + (0.75f))));
break;
}
default: {
t_100 = ((uint8_t)tn_lt_f32((v21 - (0.75f)), v15));
break;
}
}
if (t_100) {
int32_t t_102;
uint8_t t_103 = v4;
switch (t_103) {
case INT64_C(1):
{
int32_t t_104 = v2.f0;
int32_t t_105; if (__builtin_expect(__builtin_mul_overflow(v20, t_104, &t_105), 0)) tn_panic(217, 10267656400, 0, 0);
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(t_105, v12, &t_106), 0)) tn_panic(217, 10267656400, 0, 0);
t_102 = t_106;
break;
}
default: {
int32_t t_107 = v2.f0;
int32_t t_108; if (__builtin_expect(__builtin_mul_overflow(v12, t_107, &t_108), 0)) tn_panic(217, 10267656400, 0, 0);
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(t_108, v20, &t_109), 0)) tn_panic(217, 10267656400, 0, 0);
t_102 = t_109;
break;
}
}
int64_t t_110 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_50, 0)) tn_panic(1, 10267656400, t_110, l_50);
((tn_u8 *)d_50)[t_110] = 1;
}
}

}

}

}

tn_release(mark); tn_del_out(dr_1);
}
static void f_wet_view_shores_n(tn_arr * v0, uint8_t v1, S_view_shores2_ShoreMap v2, tn_arr * v3) {
tn_arr * v4;
int32_t v5;
S_vec3 v6;
S_vec3 v7;
float v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
float v13;
float v14;
float v15;
int32_t v16;
float v17;
int32_t v18;
float v19;
float v20;
float v21;
float v22;
float v23;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = f__line_view_shores(v0);
v4 = t_2;
int32_t t_3 = v4->len;
if ((t_3 < 2)) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
if ((v1 != 0)) {
f__wet_sea(v4, v1, v2, v3);
{ tn_release(mark); tn_del_out(dr_1); return; }
}
int32_t t_4 = v4->len;
int32_t t_5 = (t_4 - 1);
int64_t l_6 = v4->len; void *d_6 = (void *)v4->p;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
{
for (v5 = 0; v5 < t_5; v5++) { 
int64_t t_8 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 10267656414, t_8, l_6);
S_vec3 t_9 = ((S_vec3 *)d_6)[t_8];
v6 = t_9;
int64_t t_10 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 10267656415, t_10, l_6);
S_vec3 t_11 = ((S_vec3 *)d_6)[t_10];
v7 = t_11;
float t_12 = v6.f2;
float t_13 = v7.f2;
float t_14 = tn_max_f32(t_12, t_13);
float t_15 = v2.f2;
v8 = ((t_14 * (0.5f)) / t_15);
float t_16 = v6.f0;
float t_17 = v7.f0;
float t_18 = tn_min_f32(t_16, t_17);
int32_t t_19 = f_whole_view_shores(((t_18 - v8) - (1.0f)));
int32_t t_20 = t_19 > 0 ? t_19 : 0;
v9 = t_20;
int32_t t_21 = v2.f0;
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(t_21, 1, &t_22), 0)) tn_panic(217, 10267656418, 0, 0);
float t_23 = v6.f0;
float t_24 = v7.f0;
float t_25 = tn_max_f32(t_23, t_24);
int32_t t_26 = f__up_view_shores(((t_25 + v8) + (1.0f)));
int32_t t_27 = t_26 < t_22 ? t_26 : t_22;
v10 = t_27;
float t_28 = v6.f1;
float t_29 = v7.f1;
float t_30 = tn_min_f32(t_28, t_29);
int32_t t_31 = f_whole_view_shores(((t_30 - v8) - (1.0f)));
int32_t t_32 = t_31 > 0 ? t_31 : 0;
v11 = t_32;
int32_t t_33 = v2.f1;
int32_t t_34; if (__builtin_expect(__builtin_sub_overflow(t_33, 1, &t_34), 0)) tn_panic(217, 10267656420, 0, 0);
float t_35 = v6.f1;
float t_36 = v7.f1;
float t_37 = tn_max_f32(t_35, t_36);
int32_t t_38 = f__up_view_shores(((t_37 + v8) + (1.0f)));
int32_t t_39 = t_38 < t_34 ? t_38 : t_34;
v12 = t_39;
float t_40 = v7.f0;
float t_41 = v6.f0;
v13 = (t_40 - t_41);
float t_42 = v7.f1;
float t_43 = v6.f1;
v14 = (t_42 - t_43);
v15 = ((v13 * v13) + (v14 * v14));
int32_t t_44 = (v12 + 1);
{
for (v16 = v11; v16 < t_44; v16++) { 
v17 = (((float)v16) + (0.5f));
int32_t t_45 = (v10 + 1);
{
for (v18 = v9; v18 < t_45; v18++) { 
v19 = (((float)v18) + (0.5f));
float t_46;
uint8_t t_47 = ((uint8_t)tn_lt_f32((0.0f), v15));
switch (t_47) {
case INT64_C(1):
{
float t_48 = v6.f0;
float t_49 = v6.f1;
float t_50 = f_limit_view_shores(((((v19 - t_48) * v13) + ((v17 - t_49) * v14)) / v15), (0.0f), (1.0f));
t_46 = t_50;
break;
}
default: {
t_46 = (0.0f);
break;
}
}
v20 = t_46;
float t_51 = v6.f0;
v21 = (v19 - (t_51 + (v13 * v20)));
float t_52 = v6.f1;
v22 = (v17 - (t_52 + (v14 * v20)));
float t_53 = v6.f2;
float t_54 = v7.f2;
float t_55 = v6.f2;
float t_56 = v2.f2;
v23 = ((((t_53 + ((t_54 - t_55) * v20)) * (0.5f)) / t_56) + (0.75f));
if ((((v21 * v21) + (v22 * v22)) <= (v23 * v23))) {
int32_t t_57 = v2.f0;
int32_t t_58; if (__builtin_expect(__builtin_mul_overflow(v16, t_57, &t_58), 0)) tn_panic(217, 10267656432, 0, 0);
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, v18, &t_59), 0)) tn_panic(217, 10267656432, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_7, 0)) tn_panic(1, 10267656432, t_60, l_7);
((tn_u8 *)d_7)[t_60] = 1;
}
}

}

}

}

}

}

tn_release(mark); tn_del_out(dr_1);
}
static void f_open_view_shores_n(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
S_view_shores2_ShorePoint v5;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) { 
S_view_shores2_ShorePoint t_4 = ((S_view_shores2_ShorePoint *)d_3)[(int64_t)v4];
v5 = t_4;
int64_t t_5 = (int64_t)v4;
uint8_t t_6 = f__under_view_shores(v5, (1.8f), v1, v2, v3);
uint8_t t_7 = t_6;
if (t_7) {
uint8_t t_8 = f__under_view_shores(v5, (2.6f), v1, v2, v3);
t_7 = t_8;
}
((S_view_shores2_ShorePoint *)d_3)[t_5].f5 = t_7;
}
} else {
for (v4 = 0; v4 < t_2; v4++) { 
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 10267656441, t_9, l_3);
S_view_shores2_ShorePoint t_10 = ((S_view_shores2_ShorePoint *)d_3)[t_9];
v5 = t_10;
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 10267656442, t_11, l_3);
uint8_t t_12 = f__under_view_shores(v5, (1.8f), v1, v2, v3);
uint8_t t_13 = t_12;
if (t_13) {
uint8_t t_14 = f__under_view_shores(v5, (2.6f), v1, v2, v3);
t_13 = t_14;
}
((S_view_shores2_ShorePoint *)d_3)[t_11].f5 = t_13;
}

}

}
static inline uint8_t f__under_view_shores(S_view_shores2_ShorePoint v0, float v1, tn_arr * v2, int32_t v3, int32_t v4) {
int32_t v5;
int32_t v6;
float t_1 = v0.f0;
float t_2 = v0.f2;
int32_t t_3 = f_whole_view_shores((t_1 + (t_2 * v1)));
v5 = t_3;
float t_4 = v0.f1;
float t_5 = v0.f3;
int32_t t_6 = f_whole_view_shores((t_4 + (t_5 * v1)));
v6 = t_6;
uint8_t t_7 = (v5 >= 0);
if (t_7) {
t_7 = (v6 >= 0);
}
uint8_t t_8 = t_7;
if (t_8) {
t_8 = (v5 < v3);
}
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (v6 < v4);
}
uint8_t t_10 = t_9;
if (t_10) {
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v6, v3, &t_11), 0)) tn_panic(217, 10267656449, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v5, &t_12), 0)) tn_panic(217, 10267656449, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 10267656449, t_13, v2->len);
int32_t t_14 = ((tn_u8 *)v2->p)[t_13];
t_10 = (t_14 != 0);
}
return t_10;
}
static void f_under_cliff(tn_arr * v0, S_view_shores2_ShoreLook v1, int32_t v2, int32_t v3, float v4, float v5, S_view_shores2_ShoreMap v6, tn_arr * v7) {
float v8;
S_view_shores2_ShorePoint v9;
float v10;
float v11;
float v12;
int32_t v13;
int32_t v14;
float t_1 = v1.f8;
float t_2 = f__tan(((t_1 * (3.1415927f)) / (180.0f)));
v8 = t_2;
tn_arr * t_3 = v0;
int32_t t_4 = t_3->len;
int64_t l_5 = v7->len; void *d_5 = (void *)v7->p;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v9 = ((S_view_shores2_ShorePoint *)t_3->p)[it_3];
float t_6 = v9.f4;
uint8_t t_7 = ((uint8_t)tn_lt_f32(t_6, v4));
if (!t_7) {
float t_8 = v9.f4;
t_7 = ((uint8_t)tn_lt_f32(v5, t_8));
}
uint8_t t_9 = t_7;
if (!t_9) {
uint8_t t_10 = v9.f5;
t_9 = t_10;
}
if (t_9) {
continue;
}
float t_11 = v9.f4;
float t_12 = f_cliff_height(v1, v2, v3, t_11, v4, v5, 1, 1);
v10 = t_12;
float t_13 = v1.f9;
float t_14 = v6.f2;
v11 = ((((v10 / v8) + t_13) + (v10 * (1.4f))) / t_14);
v12 = (0.25f);
for (;;) { 
if (!(v12 <= v11)) break;
float t_15 = v9.f0;
float t_16 = v9.f2;
int32_t t_17 = f_whole_view_shores((t_15 + (t_16 * v12)));
v13 = t_17;
float t_18 = v9.f1;
float t_19 = v9.f3;
int32_t t_20 = f_whole_view_shores((t_18 + (t_19 * v12)));
v14 = t_20;
uint8_t t_21 = (v13 >= 0);
if (t_21) {
t_21 = (v14 >= 0);
}
uint8_t t_22 = t_21;
if (t_22) {
int32_t t_23 = v6.f0;
t_22 = (v13 < t_23);
}
uint8_t t_24 = t_22;
if (t_24) {
int32_t t_25 = v6.f1;
t_24 = (v14 < t_25);
}
if (t_24) {
int32_t t_26 = v6.f0;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v14, t_26, &t_27), 0)) tn_panic(217, 10267656463, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v13, &t_28), 0)) tn_panic(217, 10267656463, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_5, 0)) tn_panic(1, 10267656463, t_29, l_5);
((tn_u8 *)d_5)[t_29] = 1;
}
v12 = (v12 + (0.25f));
}


}


}
static inline int32_t f_part_view_shores(tn_arr * v0, float v1) {
int32_t v2;
int32_t v3;
int32_t v4;
v2 = 0;
int32_t t_1 = v0->len;
v3 = (t_1 - 1);
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
for (;;) { 
if (!(v2 < v3)) break;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_3), 0)) tn_panic(217, 10267656492, 0, 0);
v4 = (t_3 / 2);
int64_t t_4 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 10267656493, t_4, l_2);
float t_5 = ((S_view_shores2_ShorePoint *)d_2)[t_4].f4;
if (((uint8_t)tn_lt_f32(t_5, v1))) {
v2 = (v4 + 1);
} else {
v3 = v4;
}
}


return v2;
}
static inline uint8_t f__town_view_shores(S_view_shores2_ShoreTown * v0, S_view_shores2_ShorePoint v1) {
float v2;
void * v3;
float v4;
float v5;
int32_t v6;
int32_t v7;
float t_1;
uint8_t t_2 = v0->f3;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = (40.0f);
break;
}
default: {
t_1 = (60.0f);
break;
}
}
float t_4 = v0->f2.f2;
v2 = (t_1 / t_4);
void * t_5 = v0->f1;
v3 = t_5;
v4 = (0.5f);
for (;;) { 
if (!(v4 <= v2)) break;
v5 = (-1.5f);
for (;;) { 
if (!(v5 <= (1.5f))) break;
float t_6 = v1.f0;
float t_7 = v1.f2;
float t_8 = v1.f3;
int32_t t_9 = f_whole_view_shores(((t_6 + (t_7 * v4)) - (t_8 * v5)));
v6 = t_9;
float t_10 = v1.f1;
float t_11 = v1.f3;
float t_12 = v1.f2;
int32_t t_13 = f_whole_view_shores(((t_10 + (t_11 * v4)) + (t_12 * v5)));
v7 = t_13;
uint8_t t_14 = (v6 >= 0);
if (t_14) {
t_14 = (v7 >= 0);
}
uint8_t t_15 = t_14;
if (t_15) {
int32_t t_16 = v0->f2.f0;
t_15 = (v6 < t_16);
}
uint8_t t_17 = t_15;
if (t_17) {
int32_t t_18 = v0->f2.f1;
t_17 = (v7 < t_18);
}
uint8_t t_19 = t_17;
if (t_19) {
uint8_t t_20 = ((uint8_t (*)(void *, int32_t, int32_t))*(void **)v3)(v3, v6, v7);
t_19 = t_20;
}
if (t_19) {
return 1;
}
v5 = (v5 + (1.5f));
}


v4 = (v4 + (0.5f));
}


return 0;
}
static inline int32_t f__place_view_shores(S_view_shores2_ShoreTown * v0, float v1, float v2) {
S_view_shores2_ShorePoint v3;
S_view_shores2_ShorePoint v4;
S_view_shores2_ShorePoint v5;
float v6;
tn_arr * t_1 = v0->f0;
tn_arr * t_2 = v0->f0;
int32_t t_3 = f_part_view_shores(t_2, v1);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_1->len, 0)) tn_panic(1, 10267656520, t_4, t_1->len);
S_view_shores2_ShorePoint t_5 = ((S_view_shores2_ShorePoint *)t_1->p)[t_4];
v3 = t_5;
uint8_t t_6 = f__town_view_shores(v0, v3);
if (t_6) {
return 1;
}
uint8_t t_7 = v0->f4;
if ((!t_7)) {
return 0;
}
uint8_t t_8 = v0->f5;
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (v1 < (50.0f));
}
uint8_t t_10 = t_9;
if (!t_10) {
uint8_t t_11 = v0->f6;
uint8_t t_12 = t_11;
if (t_12) {
t_12 = ((uint8_t)tn_lt_f32((v2 - (50.0f)), v1));
}
t_10 = t_12;
}
if (t_10) {
return 2;
}
tn_arr * t_13 = v0->f0;
tn_arr * t_14 = v0->f0;
float t_15 = f_limit_view_shores((v1 - (60.0f)), (0.0f), v2);
int32_t t_16 = f_part_view_shores(t_14, t_15);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_13->len, 0)) tn_panic(1, 10267656524, t_17, t_13->len);
S_view_shores2_ShorePoint t_18 = ((S_view_shores2_ShorePoint *)t_13->p)[t_17];
v4 = t_18;
tn_arr * t_19 = v0->f0;
tn_arr * t_20 = v0->f0;
float t_21 = f_limit_view_shores((v1 + (60.0f)), (0.0f), v2);
int32_t t_22 = f_part_view_shores(t_20, t_21);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_19->len, 0)) tn_panic(1, 10267656525, t_23, t_19->len);
S_view_shores2_ShorePoint t_24 = ((S_view_shores2_ShorePoint *)t_19->p)[t_23];
v5 = t_24;
float t_25 = v3.f0;
float t_26 = v4.f0;
float t_27 = v5.f0;
float t_28 = v3.f2;
float t_29 = v3.f1;
float t_30 = v4.f1;
float t_31 = v5.f1;
float t_32 = v3.f3;
float t_33 = v0->f2.f2;
float t_34 = (((t_25 - ((t_26 + t_27) * (0.5f))) * t_28) + ((t_29 - ((t_30 + t_31) * (0.5f))) * t_32)) * t_33;
v6 = ((0.0f) - t_34);
int32_t t_35;
uint8_t t_36 = (v6 > (6.0f));
switch (t_36) {
case INT64_C(1):
{
t_35 = 2;
break;
}
default: {
t_35 = 0;
break;
}
}
return t_35;
}
static inline void f__add_view_shores(tn_arr * v0, int32_t v1, float v2, float v3) {
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 < 0)) {
return;
}
int32_t t_1 = v0->len;
v4 = t_1;
uint8_t t_2 = (v4 > 0);
if (t_2) {
int64_t t_3 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656533, t_3, v0->len);
int32_t t_4 = ((S_view_shores2_ShoreSpan *)v0->p)[t_3].f2;
t_2 = (t_4 == v1);
}
uint8_t t_5 = t_2;
if (t_5) {
int64_t t_6 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656533, t_6, v0->len);
float t_7 = ((S_view_shores2_ShoreSpan *)v0->p)[t_6].f1;
float t_8 = (t_7 - v2);
float t_9 = fabsf(t_8);
t_5 = (t_9 < (0.01f));
}
if (t_5) {
int64_t t_10 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656533, t_10, v0->len);
((S_view_shores2_ShoreSpan *)v0->p)[t_10].f1 = v3;
} else {
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_view_shores2_ShoreSpan), ks);
((S_view_shores2_ShoreSpan *)v0->p)[v0->len++] = ((S_view_shores2_ShoreSpan){ .f0 = v2, .f1 = v3, .f2 = v1 });
}
}
static void f__without_view_shores(tn_arr * v0, int32_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 - 1);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t t_4 = 1;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v1, t_2, l_3) && tn_fits(t_5, v1, t_2, l_3), 1, 1.0)) {
for (v2 = v1; v2 < t_2; v2++) { 
int64_t t_6 = (int64_t)v2;
S_view_shores2_ShoreSpan t_7 = ((S_view_shores2_ShoreSpan *)d_3)[((int64_t)v2 + (int64_t)1)];
((S_view_shores2_ShoreSpan *)d_3)[t_6] = t_7;
}
} else {
for (v2 = v1; v2 < t_2; v2++) { 
int64_t t_8 = (int64_t)v2;
int64_t t_9 = ((int64_t)v2 + (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 10267656537, t_9, l_3);
S_view_shores2_ShoreSpan t_10 = ((S_view_shores2_ShoreSpan *)d_3)[t_9];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 10267656537, t_8, l_3);
((S_view_shores2_ShoreSpan *)d_3)[t_8] = t_10;
}

}

if (__builtin_expect(v0->len == 0, 0)) tn_panic(4, 10267656538, 0, 0);
S_view_shores2_ShoreSpan t_11 = ((S_view_shores2_ShoreSpan *)v0->p)[--v0->len];
}
static void f__merge_view_shores(tn_arr * v0) {
int32_t v1;
uint8_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v1 = 0;
for (;;) { 
int32_t t_1 = v0->len;
uint8_t t_2 = (v1 < t_1);
if (t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > 1);
}
if (!t_2) break;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656545, t_4, v0->len);
float t_5 = ((S_view_shores2_ShoreSpan *)v0->p)[t_4].f1;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656545, t_6, v0->len);
float t_7 = ((S_view_shores2_ShoreSpan *)v0->p)[t_6].f0;
if (((t_5 - t_7) >= (30.0f))) {
v1 = (v1 + 1);
continue;
}
int32_t t_8 = v0->len;
v2 = ((v1 + 1) == t_8);
int32_t t_9;
uint8_t t_10 = (v1 == 0);
switch (t_10) {
case INT64_C(1):
{
t_9 = 1;
break;
}
default: {
int32_t t_11;
uint8_t t_12 = v2;
switch (t_12) {
case INT64_C(1):
{
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_13), 0)) tn_panic(217, 10267656550, 0, 0);
t_11 = t_13;
break;
}
default: {
int32_t t_14;
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_15), 0)) tn_panic(217, 10267656550, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656550, t_16, v0->len);
float t_17 = ((S_view_shores2_ShoreSpan *)v0->p)[t_16].f1;
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_18), 0)) tn_panic(217, 10267656550, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656550, t_19, v0->len);
float t_20 = ((S_view_shores2_ShoreSpan *)v0->p)[t_19].f0;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_21), 0)) tn_panic(217, 10267656550, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656550, t_22, v0->len);
float t_23 = ((S_view_shores2_ShoreSpan *)v0->p)[t_22].f1;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_24), 0)) tn_panic(217, 10267656550, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656550, t_25, v0->len);
float t_26 = ((S_view_shores2_ShoreSpan *)v0->p)[t_25].f0;
uint8_t t_27 = ((t_17 - t_20) >= (t_23 - t_26));
switch (t_27) {
case INT64_C(1):
{
int32_t t_28; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_28), 0)) tn_panic(217, 10267656550, 0, 0);
t_14 = t_28;
break;
}
default: {
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_29), 0)) tn_panic(217, 10267656550, 0, 0);
t_14 = t_29;
break;
}
}
t_11 = t_14;
break;
}
}
t_9 = t_11;
break;
}
}
v3 = t_9;
int64_t t_30 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656551, t_30, v0->len);
int64_t t_31 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656551, t_31, v0->len);
float t_32 = ((S_view_shores2_ShoreSpan *)v0->p)[t_31].f0;
int64_t t_33 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656551, t_33, v0->len);
float t_34 = ((S_view_shores2_ShoreSpan *)v0->p)[t_33].f0;
float t_35 = tn_min_f32(t_32, t_34);
((S_view_shores2_ShoreSpan *)v0->p)[t_30].f0 = t_35;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656552, t_36, v0->len);
int64_t t_37 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656552, t_37, v0->len);
float t_38 = ((S_view_shores2_ShoreSpan *)v0->p)[t_37].f1;
int64_t t_39 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656552, t_39, v0->len);
float t_40 = ((S_view_shores2_ShoreSpan *)v0->p)[t_39].f1;
float t_41 = tn_max_f32(t_38, t_40);
((S_view_shores2_ShoreSpan *)v0->p)[t_36].f1 = t_41;
tn_ks = ks; tn_ksd = 0;
f__without_view_shores(v0, v1);
v4 = 1;
for (;;) { 
int32_t t_42 = v0->len;
if (!(v4 < t_42)) break;
int64_t t_43 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656556, t_43, v0->len);
int32_t t_44 = ((S_view_shores2_ShoreSpan *)v0->p)[t_43].f2;
int32_t t_45; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_45), 0)) tn_panic(217, 10267656556, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656556, t_46, v0->len);
int32_t t_47 = ((S_view_shores2_ShoreSpan *)v0->p)[t_46].f2;
if ((t_44 == t_47)) {
int32_t t_48; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_48), 0)) tn_panic(217, 10267656557, 0, 0);
int64_t t_49 = (int64_t)t_48;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656557, t_49, v0->len);
int64_t t_50 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v0->len, 0)) tn_panic(1, 10267656557, t_50, v0->len);
float t_51 = ((S_view_shores2_ShoreSpan *)v0->p)[t_50].f1;
((S_view_shores2_ShoreSpan *)v0->p)[t_49].f1 = t_51;
tn_ks = ks; tn_ksd = 0;
f__without_view_shores(v0, v4);
} else {
v4 = (v4 + 1);
}
}


v1 = 0;
}


}
static tn_arr * f_shores(S_view_shores2_ShoreTown * v0, tn_arr * v1) {
float v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
uint8_t v6;
int32_t v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
int32_t v11;
float v12;
float v13;
int32_t v14;
uint8_t v15;
float v16;
int32_t v17;
float v18;
float v19;
tn_arr * v20;
S_view_shores2_ShoreSpan v21;
tn_arr * v22;
S_view_shores2_ShoreSpan v23;
tn_arr * v24;
S_view_shores2_ShoreSpan v25;
S_view_shores2_ShoreSpan v26;
tn_arr * t_1 = v0->f0;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int64_t t_4 = ((int64_t)t_3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_1->len, 0)) tn_panic(1, 10267656567, t_4, t_1->len);
float t_5 = ((S_view_shores2_ShorePoint *)t_1->p)[t_4].f4;
v2 = t_5;
int32_t t_6 = f__up_view_shores((v2 / (10.0f)));
int32_t t_7 = t_6 > 1 ? t_6 : 1;
v3 = t_7;
tn_arr * t_8 = tn_arr_new(0, sizeof(S_view_shores2_ShoreSpan), 10267656569);
v4 = t_8;
v5 = 0;
uint8_t t_9 = v0->f3;
uint8_t t_10 = (!t_9);
if (t_10) {
uint8_t t_11 = v0->f4;
t_10 = (!t_11);
}
v6 = t_10;
tn_arr * t_12 = tn_range(0, v3, 10267656572);
tn_arr *t_13 = tn_arr_new(t_12->len, 4, 10267656572);
t_13->len = 0;
for (int64_t i_13 = 0; i_13 < t_12->len; i_13++) {
v7 = ((int32_t *)t_12->p)[i_13];
int32_t t_14;
uint8_t t_15 = v6;
switch (t_15) {
case INT64_C(1):
{
t_14 = 0;
break;
}
default: {
int32_t t_16 = f__place_view_shores(v0, (((((float)v7) + (0.5f)) * v2) / ((float)v3)), v2);
t_14 = t_16;
break;
}
}
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
((int32_t *)t_13->p)[t_13->len++] = t_14;

}
v8 = t_13;
v9 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_17 = tn_mark();
int64_t dr_18 = tn_del_in();
for (;;) { tn_release(m_17); tn_del_round(dr_18);
if (!(v9 < v3)) break;
int64_t t_19 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v8->len, 0)) tn_panic(1, 10267656575, t_19, v8->len);
int32_t t_20 = ((int32_t *)v8->p)[t_19];
v10 = t_20;
v11 = (v9 + 1);
for (;;) { 
uint8_t t_21 = (v11 < v3);
if (t_21) {
int64_t t_22 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v8->len, 0)) tn_panic(1, 10267656577, t_22, v8->len);
int32_t t_23 = ((int32_t *)v8->p)[t_22];
t_21 = (t_23 == v10);
}
if (!t_21) break;
v11 = (v11 + 1);
}


v12 = ((((float)v9) * v2) / ((float)v3));
v13 = ((((float)v11) * v2) / ((float)v3));
v9 = v11;
uint8_t t_24 = v0->f3;
if (t_24) {
int32_t t_25;
uint8_t t_26 = (v10 == 1);
if (!t_26) {
int32_t t_27 = v0->f12;
t_26 = (t_27 < 0);
}
uint8_t t_28 = t_26;
switch (t_28) {
case INT64_C(1):
{
int32_t t_29 = v0->f9;
t_25 = t_29;
break;
}
default: {
int32_t t_30 = v0->f12;
t_25 = t_30;
break;
}
}
tn_ks = &sv0; tn_ksd = 0;
f__add_view_shores(v4, t_25, v12, v13);
} else {
uint8_t t_31 = v6;
if (!t_31) {
t_31 = (v10 == 1);
}
if (t_31) {
int32_t t_32 = v0->f9;
tn_ks = &sv0; tn_ksd = 0;
f__add_view_shores(v4, t_32, v12, v13);
} else {
if ((v10 == 2)) {
int32_t t_33 = v0->f10;
tn_ks = &sv0; tn_ksd = 0;
f__add_view_shores(v4, t_33, v12, v13);
} else {
int32_t t_34 = tn_f2i32((f_round(((double)((v13 - v12) / (110.0f))))));
int32_t t_35 = t_34 > 1 ? t_34 : 1;
v14 = t_35;
int32_t t_36 = v0->f7;
int32_t t_37 = v0->f8;
int32_t t_38 = tn_f2i32(v12);
float t_39 = f_chance_tile_noise(t_36, t_37, t_38);
v15 = (t_39 > (0.35f));
v16 = v12;
int32_t t_40 = v14;
tn_side sv1; tn_side_enter(&sv1);
char *m_41 = tn_mark();
int64_t dr_42 = tn_del_in();
{
for (v17 = 0; v17 < t_40; v17++) { tn_release(m_41); tn_del_round(dr_42);
float t_43;
uint8_t t_44 = ((v17 + 1) < v14);
switch (t_44) {
case INT64_C(1):
{
int32_t t_45 = v0->f7;
int32_t t_46 = v0->f8;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v5, 101, &t_47), 0)) tn_panic(217, 10267656592, 0, 0);
float t_48 = f_chance_tile_noise(t_45, t_46, t_47);
t_43 = ((t_48 - (0.5f)) * (0.5f));
break;
}
default: {
t_43 = (0.0f);
break;
}
}
v18 = t_43;
float t_49;
uint8_t t_50 = ((v17 + 1) == v14);
switch (t_50) {
case INT64_C(1):
{
t_49 = v13;
break;
}
default: {
t_49 = (v16 + (((v13 - v12) / ((float)v14)) * ((1.0f) + v18)));
break;
}
}
v19 = t_49;
int32_t t_51;
uint8_t t_52 = (((v17 % 2) == 0) == v15);
switch (t_52) {
case INT64_C(1):
{
int32_t t_53 = v0->f11;
t_51 = t_53;
break;
}
default: {
int32_t t_54 = v0->f10;
t_51 = t_54;
break;
}
}
tn_ks = &sv0; tn_ksd = 0;
f__add_view_shores(v4, t_51, v16, v19);
v16 = v19;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_55), 0)) tn_panic(217, 10267656596, 0, 0);
v5 = t_55;
}
tn_release(m_41); tn_del_round(dr_42);
}
tn_side_exit(&sv1); tn_del_out(dr_42);
}
}
}
}
tn_release(m_17); tn_del_round(dr_18);
tn_side_exit(&sv0); tn_del_out(dr_18);
f__merge_view_shores(v4);
tn_arr * t_56 = tn_arr_new(0, sizeof(S_view_shores2_ShoreSpan), 10267656601);
v20 = t_56;
tn_arr * t_57 = v4;
for (int64_t it_57 = 0; it_57 < t_57->len; it_57++) { 
v21 = ((S_view_shores2_ShoreSpan *)t_57->p)[it_57];
tn_arr * t_58 = tn_arr_new(1, sizeof(S_view_shores2_ShoreSpan), 10267656603);
((S_view_shores2_ShoreSpan *)t_58->p)[0] = v21;
v22 = t_58;
tn_arr * t_59 = v1;
int32_t t_60 = t_59->len;
for (int64_t it_59 = 0; it_59 < t_60; it_59++) { 
v23 = ((S_view_shores2_ShoreSpan *)t_59->p)[it_59];
tn_arr * t_61 = tn_arr_new(0, sizeof(S_view_shores2_ShoreSpan), 10267656605);
v24 = t_61;
tn_arr * t_62 = v22;
for (int64_t it_62 = 0; it_62 < t_62->len; it_62++) { 
v25 = ((S_view_shores2_ShoreSpan *)t_62->p)[it_62];
float t_63 = v23.f1;
float t_64 = v25.f0;
uint8_t t_65 = (t_63 <= t_64);
if (!t_65) {
float t_66 = v23.f0;
float t_67 = v25.f1;
t_65 = (t_66 >= t_67);
}
if (t_65) {
if (__builtin_expect(v24->len == v24->cap, 0)) tn_grow(v24, sizeof(S_view_shores2_ShoreSpan));
((S_view_shores2_ShoreSpan *)v24->p)[v24->len++] = v25;
continue;
}
float t_68 = v23.f0;
float t_69 = v25.f0;
if (((uint8_t)tn_lt_f32(t_69, t_68))) {
float t_70 = v25.f0;
float t_71 = v23.f0;
int32_t t_72 = v25.f2;
if (__builtin_expect(v24->len == v24->cap, 0)) tn_grow(v24, sizeof(S_view_shores2_ShoreSpan));
((S_view_shores2_ShoreSpan *)v24->p)[v24->len++] = ((S_view_shores2_ShoreSpan){ .f0 = t_70, .f1 = t_71, .f2 = t_72 });
}
float t_73 = v23.f1;
float t_74 = v25.f1;
if (((uint8_t)tn_lt_f32(t_73, t_74))) {
float t_75 = v23.f1;
float t_76 = v25.f1;
int32_t t_77 = v25.f2;
if (__builtin_expect(v24->len == v24->cap, 0)) tn_grow(v24, sizeof(S_view_shores2_ShoreSpan));
((S_view_shores2_ShoreSpan *)v24->p)[v24->len++] = ((S_view_shores2_ShoreSpan){ .f0 = t_75, .f1 = t_76, .f2 = t_77 });
}
}


v22 = v24;
}


tn_arr * t_78 = v22;
for (int64_t it_78 = 0; it_78 < t_78->len; it_78++) { 
v26 = ((S_view_shores2_ShoreSpan *)t_78->p)[it_78];
float t_79 = v26.f1;
float t_80 = v26.f0;
if (((t_79 - t_80) > (0.5f))) {
if (__builtin_expect(v20->len == v20->cap, 0)) tn_grow(v20, sizeof(S_view_shores2_ShoreSpan));
((S_view_shores2_ShoreSpan *)v20->p)[v20->len++] = v26;
}
}


}


return v20;
}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline float f_chance_tile_noise(int32_t v0, int32_t v1, int32_t v2) {
int64_t v3;
int64_t v4;
int64_t t_1 = ((((int64_t)((int64_t)v0)) * INT64_C(374761393)) + (((int64_t)((int64_t)v1)) * INT64_C(668265263))) + (((int64_t)((int64_t)v2)) * INT64_C(2246822519));
v3 = (t_1 & INT64_C(4294967295));
v4 = (((v3 ^ (v3 >> (13 & 63))) * INT64_C(1274126177)) & INT64_C(4294967295));
return (((float)((int32_t)((v4 ^ (v4 >> (16 & 63))) & INT64_C(65535)))) / (65535.0f));
}
static inline float f_noise_tile_noise(float v0, float v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
float v6;
float v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
int32_t t_1 = tn_f2i32(v0);
v4 = t_1;
int32_t t_2 = tn_f2i32(v1);
v5 = t_2;
v6 = (v0 - ((float)v4));
v7 = (v1 - ((float)v5));
if (__builtin_expect(v2 == 0, 0)) tn_panic(2, 13086228497, 0, 0);
if (__builtin_expect(v2 == -1 && v4 == INT32_MIN, 0)) tn_panic(3, 13086228497, 0, 0);
v8 = (v4 % v2);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_3), 0)) tn_panic(217, 13086228498, 0, 0);
if (__builtin_expect(v2 == 0, 0)) tn_panic(2, 13086228498, 0, 0);
v9 = (t_3 % v2);
if (__builtin_expect(v2 == 0, 0)) tn_panic(2, 13086228499, 0, 0);
if (__builtin_expect(v2 == -1 && v5 == INT32_MIN, 0)) tn_panic(3, 13086228499, 0, 0);
v10 = (v5 % v2);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_4), 0)) tn_panic(217, 13086228500, 0, 0);
if (__builtin_expect(v2 == 0, 0)) tn_panic(2, 13086228500, 0, 0);
v11 = (t_4 % v2);
v12 = ((v6 * v6) * ((3.0f) - ((2.0f) * v6)));
v13 = ((v7 * v7) * ((3.0f) - ((2.0f) * v7)));
float t_5 = f_chance_tile_noise(v8, v10, v3);
v14 = t_5;
float t_6 = f_chance_tile_noise(v8, v11, v3);
v15 = t_6;
float t_7 = f_chance_tile_noise(v9, v10, v3);
v16 = (v14 + ((t_7 - v14) * v12));
float t_8 = f_chance_tile_noise(v9, v11, v3);
v17 = (v15 + ((t_8 - v15) * v12));
return (v16 + ((v17 - v16) * v13));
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
static inline S_vec3 f_shader_fn_cross_vec3_vec3(S_vec3 v0, S_vec3 v1) {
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
S_vec3 t_13 = (S_vec3){ .f0 = ((t_1 * t_2) - (t_3 * t_4)), .f1 = ((t_5 * t_6) - (t_7 * t_8)), .f2 = ((t_9 * t_10) - (t_11 * t_12)) };
return t_13;
}
static inline tn_arr * f_shader_fill_vec3(int32_t v0, S_vec3 v1) { return tn_arr_fill(v0 > 0 ? v0 : 0, &v1, sizeof(S_vec3), 16777217); }
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
typedef uint8_t Sea;
enum { Sea_No = 0, Sea_South = 1, Sea_North = 2, Sea_East = 3, Sea_West = 4 };
typedef uint8_t Shore;
enum { Shore_Embankment = 0, Shore_Cliff = 1, Shore_Beach = 2, Shore_Natural = 3 };
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct DraftVertex { float x; float y; float z; float nx; float ny; float nz; float u; float v; float tx; float ty; float tz; float tw; int32_t colour; int32_t joints; int32_t weights; } DraftVertex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftVertex) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftVertex) == 4);
FL_STATIC_ASSERT(offsetof(DraftVertex, x) == 0);
FL_STATIC_ASSERT(offsetof(DraftVertex, y) == 4);
FL_STATIC_ASSERT(offsetof(DraftVertex, z) == 8);
FL_STATIC_ASSERT(offsetof(DraftVertex, nx) == 12);
FL_STATIC_ASSERT(offsetof(DraftVertex, ny) == 16);
FL_STATIC_ASSERT(offsetof(DraftVertex, nz) == 20);
FL_STATIC_ASSERT(offsetof(DraftVertex, u) == 24);
FL_STATIC_ASSERT(offsetof(DraftVertex, v) == 28);
FL_STATIC_ASSERT(offsetof(DraftVertex, tx) == 32);
FL_STATIC_ASSERT(offsetof(DraftVertex, ty) == 36);
FL_STATIC_ASSERT(offsetof(DraftVertex, tz) == 40);
FL_STATIC_ASSERT(offsetof(DraftVertex, tw) == 44);
FL_STATIC_ASSERT(offsetof(DraftVertex, colour) == 48);
FL_STATIC_ASSERT(offsetof(DraftVertex, joints) == 52);
FL_STATIC_ASSERT(offsetof(DraftVertex, weights) == 56);
typedef struct ivec4 { int32_t x; int32_t y; int32_t z; int32_t w; } ivec4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ivec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ivec4) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, x) == 0);
FL_STATIC_ASSERT(offsetof(ivec4, y) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, z) == 8);
FL_STATIC_ASSERT(offsetof(ivec4, w) == 12);
typedef struct ShorePoint { float x; float z; float nx; float nz; float s; bool open; } ShorePoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShorePoint) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ShorePoint) == 4);
FL_STATIC_ASSERT(offsetof(ShorePoint, x) == 0);
FL_STATIC_ASSERT(offsetof(ShorePoint, z) == 4);
FL_STATIC_ASSERT(offsetof(ShorePoint, nx) == 8);
FL_STATIC_ASSERT(offsetof(ShorePoint, nz) == 12);
FL_STATIC_ASSERT(offsetof(ShorePoint, s) == 16);
FL_STATIC_ASSERT(offsetof(ShorePoint, open) == 20);
typedef struct ShoreLook { float wall_high; float parapet_high; float posts; float promenade; float stairs; float high_min; float high_max; float slope_min; float slope_max; float top; float wide_min; float wide_max; int32_t parapet; int32_t wall; int32_t paving; int32_t rock; int32_t grass; int32_t sand; int32_t things_from; int32_t things; Shore kind; bool rubble; bool foam; bool surf; } ShoreLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreLook) == 84);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreLook) == 4);
FL_STATIC_ASSERT(offsetof(ShoreLook, wall_high) == 0);
FL_STATIC_ASSERT(offsetof(ShoreLook, parapet_high) == 4);
FL_STATIC_ASSERT(offsetof(ShoreLook, posts) == 8);
FL_STATIC_ASSERT(offsetof(ShoreLook, promenade) == 12);
FL_STATIC_ASSERT(offsetof(ShoreLook, stairs) == 16);
FL_STATIC_ASSERT(offsetof(ShoreLook, high_min) == 20);
FL_STATIC_ASSERT(offsetof(ShoreLook, high_max) == 24);
FL_STATIC_ASSERT(offsetof(ShoreLook, slope_min) == 28);
FL_STATIC_ASSERT(offsetof(ShoreLook, slope_max) == 32);
FL_STATIC_ASSERT(offsetof(ShoreLook, top) == 36);
FL_STATIC_ASSERT(offsetof(ShoreLook, wide_min) == 40);
FL_STATIC_ASSERT(offsetof(ShoreLook, wide_max) == 44);
FL_STATIC_ASSERT(offsetof(ShoreLook, parapet) == 48);
FL_STATIC_ASSERT(offsetof(ShoreLook, wall) == 52);
FL_STATIC_ASSERT(offsetof(ShoreLook, paving) == 56);
FL_STATIC_ASSERT(offsetof(ShoreLook, rock) == 60);
FL_STATIC_ASSERT(offsetof(ShoreLook, grass) == 64);
FL_STATIC_ASSERT(offsetof(ShoreLook, sand) == 68);
FL_STATIC_ASSERT(offsetof(ShoreLook, things_from) == 72);
FL_STATIC_ASSERT(offsetof(ShoreLook, things) == 76);
FL_STATIC_ASSERT(offsetof(ShoreLook, kind) == 80);
FL_STATIC_ASSERT(offsetof(ShoreLook, rubble) == 81);
FL_STATIC_ASSERT(offsetof(ShoreLook, foam) == 82);
FL_STATIC_ASSERT(offsetof(ShoreLook, surf) == 83);
typedef struct ShoreSpan { float from; float to; int32_t kind; } ShoreSpan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreSpan) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreSpan) == 4);
FL_STATIC_ASSERT(offsetof(ShoreSpan, from) == 0);
FL_STATIC_ASSERT(offsetof(ShoreSpan, to) == 4);
FL_STATIC_ASSERT(offsetof(ShoreSpan, kind) == 8);
typedef struct ShoreBank { int32_t first; int32_t count; int32_t segments; int32_t segment_count; int32_t body; int32_t side; float long_; } ShoreBank; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreBank) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreBank) == 4);
FL_STATIC_ASSERT(offsetof(ShoreBank, first) == 0);
FL_STATIC_ASSERT(offsetof(ShoreBank, count) == 4);
FL_STATIC_ASSERT(offsetof(ShoreBank, segments) == 8);
FL_STATIC_ASSERT(offsetof(ShoreBank, segment_count) == 12);
FL_STATIC_ASSERT(offsetof(ShoreBank, body) == 16);
FL_STATIC_ASSERT(offsetof(ShoreBank, side) == 20);
FL_STATIC_ASSERT(offsetof(ShoreBank, long_) == 24);
typedef struct ShoreSegment { float from; float to; int32_t kind; int32_t side; } ShoreSegment; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreSegment) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreSegment) == 4);
FL_STATIC_ASSERT(offsetof(ShoreSegment, from) == 0);
FL_STATIC_ASSERT(offsetof(ShoreSegment, to) == 4);
FL_STATIC_ASSERT(offsetof(ShoreSegment, kind) == 8);
FL_STATIC_ASSERT(offsetof(ShoreSegment, side) == 12);
typedef struct ShoreThing { float spacing; float phase; float offset; float scale; bool model; } ShoreThing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreThing) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreThing) == 4);
FL_STATIC_ASSERT(offsetof(ShoreThing, spacing) == 0);
FL_STATIC_ASSERT(offsetof(ShoreThing, phase) == 4);
FL_STATIC_ASSERT(offsetof(ShoreThing, offset) == 8);
FL_STATIC_ASSERT(offsetof(ShoreThing, scale) == 12);
FL_STATIC_ASSERT(offsetof(ShoreThing, model) == 16);
typedef struct ShorePart { int32_t piece; int32_t material; int32_t vertices; int32_t corners; float low_x; float low_y; float low_z; float high_x; float high_y; float high_z; } ShorePart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShorePart) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ShorePart) == 4);
FL_STATIC_ASSERT(offsetof(ShorePart, piece) == 0);
FL_STATIC_ASSERT(offsetof(ShorePart, material) == 4);
FL_STATIC_ASSERT(offsetof(ShorePart, vertices) == 8);
FL_STATIC_ASSERT(offsetof(ShorePart, corners) == 12);
FL_STATIC_ASSERT(offsetof(ShorePart, low_x) == 16);
FL_STATIC_ASSERT(offsetof(ShorePart, low_y) == 20);
FL_STATIC_ASSERT(offsetof(ShorePart, low_z) == 24);
FL_STATIC_ASSERT(offsetof(ShorePart, high_x) == 28);
FL_STATIC_ASSERT(offsetof(ShorePart, high_y) == 32);
FL_STATIC_ASSERT(offsetof(ShorePart, high_z) == 36);
typedef struct ShoreCorners { int32_t count; int32_t a; int32_t b; int32_t c; int32_t d; int32_t e; int32_t f; int32_t g; int32_t h; int32_t i; int32_t j; int32_t k; int32_t l; int32_t m; int32_t n; int32_t o; int32_t p; } ShoreCorners; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreCorners) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreCorners) == 4);
FL_STATIC_ASSERT(offsetof(ShoreCorners, count) == 0);
FL_STATIC_ASSERT(offsetof(ShoreCorners, a) == 4);
FL_STATIC_ASSERT(offsetof(ShoreCorners, b) == 8);
FL_STATIC_ASSERT(offsetof(ShoreCorners, c) == 12);
FL_STATIC_ASSERT(offsetof(ShoreCorners, d) == 16);
FL_STATIC_ASSERT(offsetof(ShoreCorners, e) == 20);
FL_STATIC_ASSERT(offsetof(ShoreCorners, f) == 24);
FL_STATIC_ASSERT(offsetof(ShoreCorners, g) == 28);
FL_STATIC_ASSERT(offsetof(ShoreCorners, h) == 32);
FL_STATIC_ASSERT(offsetof(ShoreCorners, i) == 36);
FL_STATIC_ASSERT(offsetof(ShoreCorners, j) == 40);
FL_STATIC_ASSERT(offsetof(ShoreCorners, k) == 44);
FL_STATIC_ASSERT(offsetof(ShoreCorners, l) == 48);
FL_STATIC_ASSERT(offsetof(ShoreCorners, m) == 52);
FL_STATIC_ASSERT(offsetof(ShoreCorners, n) == 56);
FL_STATIC_ASSERT(offsetof(ShoreCorners, o) == 60);
FL_STATIC_ASSERT(offsetof(ShoreCorners, p) == 64);
typedef struct ShorePlace { int32_t thing; float ax; float ay; float az; float bx; float by; float bz; float cx; float cy; float cz; float x; float y; float z; } ShorePlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShorePlace) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(ShorePlace) == 4);
FL_STATIC_ASSERT(offsetof(ShorePlace, thing) == 0);
FL_STATIC_ASSERT(offsetof(ShorePlace, ax) == 4);
FL_STATIC_ASSERT(offsetof(ShorePlace, ay) == 8);
FL_STATIC_ASSERT(offsetof(ShorePlace, az) == 12);
FL_STATIC_ASSERT(offsetof(ShorePlace, bx) == 16);
FL_STATIC_ASSERT(offsetof(ShorePlace, by) == 20);
FL_STATIC_ASSERT(offsetof(ShorePlace, bz) == 24);
FL_STATIC_ASSERT(offsetof(ShorePlace, cx) == 28);
FL_STATIC_ASSERT(offsetof(ShorePlace, cy) == 32);
FL_STATIC_ASSERT(offsetof(ShorePlace, cz) == 36);
FL_STATIC_ASSERT(offsetof(ShorePlace, x) == 40);
FL_STATIC_ASSERT(offsetof(ShorePlace, y) == 44);
FL_STATIC_ASSERT(offsetof(ShorePlace, z) == 48);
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
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__f32
#define FL_TYPE_fl_fn_f32_f32__f32
typedef struct { float (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_DraftVertex
#define FL_TYPE_fl_arr_DraftVertex
typedef struct { DraftVertex *ptr; int64_t len; } fl_arr_DraftVertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DraftVertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec3
#define FL_TYPE_fl_arr_vec3
typedef struct { vec3 *ptr; int64_t len; } fl_arr_vec3;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec3) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__bool
#define FL_TYPE_fl_fn_int_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_ShorePoint
#define FL_TYPE_fl_arr_ShorePoint
typedef struct { ShorePoint *ptr; int64_t len; } fl_arr_ShorePoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShorePoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShoreSpan
#define FL_TYPE_fl_arr_ShoreSpan
typedef struct { ShoreSpan *ptr; int64_t len; } fl_arr_ShoreSpan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShoreSpan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShoreBank
#define FL_TYPE_fl_arr_ShoreBank
typedef struct { ShoreBank *ptr; int64_t len; } fl_arr_ShoreBank;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShoreBank) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShoreSegment
#define FL_TYPE_fl_arr_ShoreSegment
typedef struct { ShoreSegment *ptr; int64_t len; } fl_arr_ShoreSegment;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShoreSegment) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShoreLook
#define FL_TYPE_fl_arr_ShoreLook
typedef struct { ShoreLook *ptr; int64_t len; } fl_arr_ShoreLook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShoreLook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShoreThing
#define FL_TYPE_fl_arr_ShoreThing
typedef struct { ShoreThing *ptr; int64_t len; } fl_arr_ShoreThing;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShoreThing) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_ShorePart__void
#define FL_TYPE_fl_fn_ShorePart__void
typedef struct { void (*fn)(void *ctx, ShorePart); void *ctx; } fl_fn_ShorePart__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ShorePart__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ShoreCorners__void
#define FL_TYPE_fl_fn_ShoreCorners__void
typedef struct { void (*fn)(void *ctx, ShoreCorners); void *ctx; } fl_fn_ShoreCorners__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ShoreCorners__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ShorePlace__void
#define FL_TYPE_fl_fn_ShorePlace__void
typedef struct { void (*fn)(void *ctx, ShorePlace); void *ctx; } fl_fn_ShorePlace__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ShorePlace__void) == FL_ALIGNOF(void *));
#endif
fl_arr_ShorePoint nemi_fdg_shore_banks(fl_arr_vec3 points, Sea sea, int32_t w, int32_t h, float cell, fl_arr_long told);
void nemi_fdg_shore_wet(fl_arr_vec3 points, Sea sea, int32_t w, int32_t h, float cell, fl_arr_u8 a5);
void nemi_fdg_shore_open(fl_arr_ShorePoint points, fl_arr_u8 wet, int32_t w, int32_t h);
void nemi_fdg_shore_cliff_cells(fl_arr_ShorePoint points, ShoreLook look, int32_t body, int32_t side, float from, float to, int32_t w, int32_t h, float cell, fl_arr_u8 a9);
fl_arr_ShoreSpan nemi_fdg_shore_auto(fl_arr_ShorePoint points, fl_fn_int_int__bool built, int32_t w, int32_t h, float cell, bool river, bool sea, bool first, bool last, int32_t body, int32_t side, ivec4 kinds, fl_arr_ShoreSpan drawn);
float nemi_fdg_shore_cliff(ShoreLook look, int32_t body, int32_t side, float s, float from, float to, bool falls_first, bool falls_last);
float nemi_fdg_shore_beach(ShoreLook look, int32_t body, int32_t side, float s);
float nemi_fdg_shore_footprint(ShoreLook look, float cell);
int32_t nemi_fdg_shore_material(fl_str surface);
fl_arr_u8 nemi_fdg_shore_tile(int32_t material, int32_t size);
fl_arr_DraftVertex nemi_fdg_shore_mesh(fl_arr_ShorePoint points, fl_arr_ShoreBank banks, fl_arr_ShoreSegment segments, fl_arr_ShoreLook looks, fl_arr_ShoreThing things, fl_arr_str names, fl_fn_f32_f32__f32 ground, bool uneven, float metre, float water, fl_fn_ShorePart__void part, fl_fn_ShoreCorners__void corners, fl_fn_ShorePlace__void place);
static inline S_ivec4 fl_in_ivec4(ivec4 v) { S_ivec4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(ivec4) == sizeof(S_ivec4));
static inline S_view_shores2_ShoreLook fl_in_ShoreLook(ShoreLook v) { S_view_shores2_ShoreLook r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(ShoreLook) == sizeof(S_view_shores2_ShoreLook));
static inline ShorePart fl_out_ShorePart(S_view_shore_mesh_ShorePart v) { ShorePart r; memcpy(&r, &v, sizeof r); return r; }
static inline ShoreCorners fl_out_ShoreCorners(S_view_shore_mesh_ShoreCorners v) { ShoreCorners r; memcpy(&r, &v, sizeof r); return r; }
static inline ShorePlace fl_out_ShorePlace(S_view_shore_mesh_ShorePlace v) { ShorePlace r; memcpy(&r, &v, sizeof r); return r; }
static float fl_tramp_4ff75b80(void *self, float b0, float b1) {
	float r = ((float (*)(void *, float, float))((void **)self)[1])(((void **)self)[2], (float)(b0), (float)(b1));
	return (float)(r);
}
static uint8_t fl_tramp_22dfd0a4(void *self, int32_t b0, int32_t b1) {
	bool r = ((bool (*)(void *, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1));
	return (uint8_t)((r) != 0);
}
static void fl_tramp_683e0c48(void *self, S_view_shore_mesh_ShorePart b0) {
	((void (*)(void *, ShorePart))((void **)self)[1])(((void **)self)[2], fl_out_ShorePart(b0));
}
static void fl_tramp_51d8f371(void *self, S_view_shore_mesh_ShoreCorners b0) {
	((void (*)(void *, ShoreCorners))((void **)self)[1])(((void **)self)[2], fl_out_ShoreCorners(b0));
}
static void fl_tramp_6af58ce0(void *self, S_view_shore_mesh_ShorePlace b0) {
	((void (*)(void *, ShorePlace))((void **)self)[1])(((void **)self)[2], fl_out_ShorePlace(b0));
}
__attribute__((visibility("default"))) fl_arr_ShorePoint nemi_fdg_shore_banks(fl_arr_vec3 fl_a0, Sea fl_a1, int32_t fl_a2, int32_t fl_a3, float fl_a4, fl_arr_long fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q1 = (uint8_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		float q4 = (float)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_vec3));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int64_t));
		tn_arr * x = f_banks_view_shores(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		fl_arr_ShorePoint r = (fl_arr_ShorePoint){ (ShorePoint *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_ShorePoint r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_shore_wet(fl_arr_vec3 fl_a0, Sea fl_a1, int32_t fl_a2, int32_t fl_a3, float fl_a4, fl_arr_u8 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q1 = (uint8_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		float q4 = (float)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_vec3));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		f_wet_view_shores(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_shore_open(fl_arr_ShorePoint fl_a0, fl_arr_u8 fl_a1, int32_t fl_a2, int32_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_view_shores2_ShorePoint));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		f_open_view_shores(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_shore_cliff_cells(fl_arr_ShorePoint fl_a0, ShoreLook fl_a1, int32_t fl_a2, int32_t fl_a3, float fl_a4, float fl_a5, int32_t fl_a6, int32_t fl_a7, float fl_a8, fl_arr_u8 fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_view_shores2_ShoreLook q1 = fl_in_ShoreLook(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		float q8 = (float)(fl_a8);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_view_shores2_ShorePoint));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(uint8_t));
		f_cliff_cells(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_ShoreSpan nemi_fdg_shore_auto(fl_arr_ShorePoint fl_a0, fl_fn_int_int__bool fl_a1, int32_t fl_a2, int32_t fl_a3, float fl_a4, bool fl_a5, bool fl_a6, bool fl_a7, bool fl_a8, int32_t fl_a9, int32_t fl_a10, ivec4 fl_a11, fl_arr_ShoreSpan fl_a12) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q1 = tn_lib_closure((void *)fl_tramp_22dfd0a4, (void *)(fl_a1).fn, (fl_a1).ctx);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		float q4 = (float)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int32_t q9 = (int32_t)(fl_a9);
		int32_t q10 = (int32_t)(fl_a10);
		S_ivec4 q11 = fl_in_ivec4(fl_a11);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_view_shores2_ShorePoint));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(S_view_shores2_ShoreSpan));
		tn_arr * x = f_auto_shores(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12);
		tn_lib_ok();
		fl_arr_ShoreSpan r = (fl_arr_ShoreSpan){ (ShoreSpan *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_ShoreSpan r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_shore_cliff(ShoreLook fl_a0, int32_t fl_a1, int32_t fl_a2, float fl_a3, float fl_a4, float fl_a5, bool fl_a6, bool fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_view_shores2_ShoreLook q0 = fl_in_ShoreLook(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		float x = f_cliff(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		float r = (float)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	float r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_shore_beach(ShoreLook fl_a0, int32_t fl_a1, int32_t fl_a2, float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_view_shores2_ShoreLook q0 = fl_in_ShoreLook(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		float q3 = (float)(fl_a3);
		float x = f_beach(q0, q1, q2, q3);
		tn_lib_ok();
		float r = (float)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	float r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_shore_footprint(ShoreLook fl_a0, float fl_a1) {
	tn_lib_ok();
	float x = f_footprint_view_shores(fl_in_ShoreLook(fl_a0), (float)(fl_a1));
	return (float)(x);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_shore_material(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_material_view_shores(q0);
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
__attribute__((visibility("default"))) fl_arr_u8 nemi_fdg_shore_tile(int32_t fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * x = f_tile_view_shores(q0, q1);
		tn_lib_ok();
		fl_arr_u8 r = (fl_arr_u8){ (uint8_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_u8 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_DraftVertex nemi_fdg_shore_mesh(fl_arr_ShorePoint fl_a0, fl_arr_ShoreBank fl_a1, fl_arr_ShoreSegment fl_a2, fl_arr_ShoreLook fl_a3, fl_arr_ShoreThing fl_a4, fl_arr_str fl_a5, fl_fn_f32_f32__f32 fl_a6, bool fl_a7, float fl_a8, float fl_a9, fl_fn_ShorePart__void fl_a10, fl_fn_ShoreCorners__void fl_a11, fl_fn_ShorePlace__void fl_a12) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		void * q6 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a6).fn, (fl_a6).ctx);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		float q8 = (float)(fl_a8);
		float q9 = (float)(fl_a9);
		void * q10 = tn_lib_closure((void *)fl_tramp_683e0c48, (void *)(fl_a10).fn, (fl_a10).ctx);
		void * q11 = tn_lib_closure((void *)fl_tramp_51d8f371, (void *)(fl_a11).fn, (fl_a11).ctx);
		void * q12 = tn_lib_closure((void *)fl_tramp_6af58ce0, (void *)(fl_a12).fn, (fl_a12).ctx);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_view_shores2_ShorePoint));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_view_shore_mesh_ShoreBank));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_view_shore_mesh_ShoreSegment));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_view_shores2_ShoreLook));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_view_shore_mesh_ShoreThing));
		tn_arr * x = f_shore_mesh(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12);
		tn_lib_ok();
		fl_arr_DraftVertex r = (fl_arr_DraftVertex){ (DraftVertex *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_DraftVertex r;
	memset(&r, 0, sizeof r);
	return r;
}
