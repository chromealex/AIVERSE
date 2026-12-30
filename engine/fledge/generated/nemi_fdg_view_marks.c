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
typedef struct S_real_Fix S_real_Fix;
typedef struct S_real_Float S_real_Float;
typedef struct S_view_planet_Orb S_view_planet_Orb;
typedef struct S_view_planet_OrbSpot S_view_planet_OrbSpot;
typedef struct S_view_marks2_MarkPoint S_view_marks2_MarkPoint;
typedef struct S_view_marks2_MarkMesh S_view_marks2_MarkMesh;
typedef struct S_view_marks2_MarkLand S_view_marks2_MarkLand;
typedef struct S_view_marks2_LandLook S_view_marks2_LandLook;
typedef struct S_view_marks2_LandSeen S_view_marks2_LandSeen;
typedef struct S_view_marks2__Soft S_view_marks2__Soft;
typedef struct S_view_marks2_RockLook S_view_marks2_RockLook;
typedef struct S_view_marks2_Rocks S_view_marks2_Rocks;
typedef struct S_view_marks2_WayLook S_view_marks2_WayLook;
typedef struct S_view_marks2_MarkCells S_view_marks2_MarkCells;
typedef struct S_view_marks2_MarkPieces S_view_marks2_MarkPieces;
typedef struct S_view_orb_marks_OrbFace S_view_orb_marks_OrbFace;
typedef struct S_view_orb_marks_OrbRocks S_view_orb_marks_OrbRocks;
typedef struct S_view_orb_marks_OrbPieces S_view_orb_marks_OrbPieces;
typedef struct S_view_ways_WayLand S_view_ways_WayLand;
typedef struct S_view_ways_WayRow S_view_ways_WayRow;
typedef struct S_view_ways_WayBlock S_view_ways_WayBlock;
typedef struct S_view_ways_PathLook S_view_ways_PathLook;
typedef struct S_vec2 S_vec2;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_ivec4 S_ivec4;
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
struct S_real_Fix { int64_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Fix) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Fix, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Fix) == 8, "layout");
#endif
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
#endif
struct S_vec2 { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f1) == 4, "layout");
_Static_assert(sizeof(struct S_vec2) == 8, "layout");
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
struct S_view_planet_OrbSpot { int32_t f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_planet_OrbSpot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_OrbSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_OrbSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_OrbSpot, f2) == 8, "layout");
_Static_assert(sizeof(struct S_view_planet_OrbSpot) == 12, "layout");
#endif
struct S_view_marks2_MarkPoint { float f0; float f1; float f2; float f3; float f4; float f5; uint32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_MarkPoint) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPoint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPoint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPoint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPoint, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPoint, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPoint, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPoint, f6) == 24, "layout");
_Static_assert(sizeof(struct S_view_marks2_MarkPoint) == 28, "layout");
#endif
struct S_view_marks2_LandLook { float f0; float f1; float f2; float f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_LandLook) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandLook, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandLook, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandLook, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandLook, f4) == 16, "layout");
_Static_assert(sizeof(struct S_view_marks2_LandLook) == 20, "layout");
#endif
struct S_view_marks2_RockLook { float f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_RockLook) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_RockLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_RockLook, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_RockLook, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_RockLook, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_RockLook, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_RockLook, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_RockLook, f6) == 24, "layout");
_Static_assert(sizeof(struct S_view_marks2_RockLook) == 28, "layout");
#endif
struct S_view_marks2_WayLook { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_WayLook) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_WayLook, f8) == 32, "layout");
_Static_assert(sizeof(struct S_view_marks2_WayLook) == 36, "layout");
#endif
struct S_view_ways_WayRow { int64_t f0; int64_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_ways_WayRow) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayRow, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayRow, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayRow, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayRow, f4) == 24, "layout");
_Static_assert(sizeof(struct S_view_ways_WayRow) == 32, "layout");
#endif
struct S_view_ways_WayBlock { int64_t f0; float f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_ways_WayBlock) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayBlock, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayBlock, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayBlock, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayBlock, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayBlock, f4) == 20, "layout");
_Static_assert(sizeof(struct S_view_ways_WayBlock) == 24, "layout");
#endif
struct S_view_ways_PathLook { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; uint8_t f10; uint8_t f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_ways_PathLook) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_PathLook, f11) == 41, "layout");
_Static_assert(sizeof(struct S_view_ways_PathLook) == 44, "layout");
struct S_view_planet_Orb { tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; int32_t f0; int32_t f1; float f2; };
_Static_assert((sizeof(struct S_view_planet_Orb) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f0) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f1) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f2) == 40, "layout");
#else
struct S_view_planet_Orb { int32_t f0; int32_t f1; float f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; };
#endif
struct S_view_marks2_MarkMesh { tn_arr * f0; tn_arr * f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_MarkMesh) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkMesh, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkMesh, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkMesh, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkMesh, f3) == 20, "layout");
struct S_view_marks2_MarkLand { void * f2; int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_view_marks2_MarkLand) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkLand, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkLand, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkLand, f1) == 12, "layout");
#else
struct S_view_marks2_MarkLand { int32_t f0; int32_t f1; void * f2; };
#endif
struct S_view_marks2_LandSeen { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_LandSeen) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandSeen, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandSeen, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_LandSeen, f2) == 16, "layout");
struct S_view_marks2__Soft { tn_arr * f3; int32_t f0; int32_t f1; int32_t f2; };
_Static_assert((sizeof(struct S_view_marks2__Soft) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2__Soft, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2__Soft, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2__Soft, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2__Soft, f2) == 16, "layout");
#else
struct S_view_marks2__Soft { int32_t f0; int32_t f1; int32_t f2; tn_arr * f3; };
#endif
struct S_view_marks2_Rocks { S_view_marks2_MarkLand * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; float f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_Rocks) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_Rocks, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_Rocks, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_Rocks, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_Rocks, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_Rocks, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_Rocks, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_Rocks, f6) == 44, "layout");
#endif
struct S_view_marks2_MarkCells { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_marks2_MarkCells) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkCells, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkCells, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkCells, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkCells, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkCells, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkCells, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkCells, f6) == 48, "layout");
struct S_view_marks2_MarkPieces { tn_arr * f2; int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_view_marks2_MarkPieces) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPieces, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPieces, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_marks2_MarkPieces, f1) == 12, "layout");
struct S_view_orb_marks_OrbFace { S_view_planet_Orb * f0; tn_arr * f4; int32_t f1; int32_t f2; int32_t f3; };
_Static_assert((sizeof(struct S_view_orb_marks_OrbFace) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbFace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbFace, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbFace, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbFace, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbFace, f3) == 24, "layout");
#else
struct S_view_marks2_MarkPieces { int32_t f0; int32_t f1; tn_arr * f2; };
struct S_view_orb_marks_OrbFace { S_view_planet_Orb * f0; int32_t f1; int32_t f2; int32_t f3; tn_arr * f4; };
#endif
struct S_view_orb_marks_OrbRocks { S_view_orb_marks_OrbFace * f0; tn_arr * f1; tn_arr * f2; float f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_orb_marks_OrbRocks) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbRocks, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbRocks, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbRocks, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbRocks, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbRocks, f4) == 28, "layout");
struct S_view_orb_marks_OrbPieces { tn_arr * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_view_orb_marks_OrbPieces) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbPieces, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbPieces, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbPieces, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_orb_marks_OrbPieces, f0) == 24, "layout");
#else
struct S_view_orb_marks_OrbPieces { int32_t f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#endif
struct S_view_ways_WayLand { void * f1; S_view_planet_Orb * f2; float f3; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_ways_WayLand) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayLand, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayLand, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayLand, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ways_WayLand, f0) == 20, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_tanf tanf
#define x_acosf acosf
#define x_atan2f atan2f
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static S_view_marks2_MarkMesh * f__mesh_view_marks(tn_arr * v0, tn_arr * v1, int64_t v2);
static S_view_marks2_MarkLand * f__land_view_marks(int32_t v0, int32_t v1, void * v2);
static void f_land_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_view_marks2_LandLook v6, tn_arr * v7, tn_arr * v8, S_ivec4 v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14);
static void f_round_land(int32_t v0, int32_t v1, void * v2, tn_arr * v3, S_view_marks2_LandLook v4, S_vec3 v5, S_ivec4 v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11);
static S_view_marks2_Rocks * f__rocks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, float v7, uint8_t v8);
static void f_rock_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, float v7, uint8_t v8, S_ivec4 v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16);
static inline int64_t f_wanted_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, S_vec3 v5, float v6, S_ivec4 v7, tn_arr * v8, tn_arr * v9);
static inline int64_t f_progress_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_vec3 v9, float v10, tn_arr * v11, tn_arr * v12);
static inline int64_t f_progress_float(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_vec3 v9, float v10, tn_arr * v11, tn_arr * v12);
static inline int64_t f_roads_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, S_view_marks2_WayLook v4, S_ivec4 v5, uint8_t v6, tn_arr * v7, tn_arr * v8);
static inline int32_t f_learn_view_marks(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_arr * f_scan_view_marks(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, int32_t v18, uint8_t v19, uint8_t v20);
static void f_owners_view_marks(tn_arr * v0, tn_arr * v1);
static void f_change_view_marks(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6, float v7, uint8_t v8);
static tn_arr * f_in_view_view_marks(int32_t v0, int32_t v1, tn_arr * v2, float v3, float v4);
static void f_grain_view_marks(int32_t v0, uint8_t v1, tn_arr * v2);
static S_view_planet_Orb * f__orb_view_marks(int32_t v0, int32_t v1, float v2, tn_arr * v3);
static S_view_orb_marks_OrbFace * f__face_view_marks(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5);
static void f_orb_land(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_view_marks2_LandLook v8, tn_arr * v9, S_ivec4 v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15);
static void f_orb_rock(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, float v8, uint8_t v9, S_ivec4 v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17);
static inline int64_t f_orb_wanted(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_vec3 v9, float v10, S_ivec4 v11, tn_arr * v12, tn_arr * v13);
static inline int64_t f_orb_roads(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, S_view_marks2_WayLook v7, S_ivec4 v8, tn_arr * v9, tn_arr * v10);
static S_view_marks2_MarkCells * f__orb_cells(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_orb_scan(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, int32_t v16, uint8_t v17, uint8_t v18);
static inline uint8_t f_orb_scan_float(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, int32_t v16, uint8_t v17, uint8_t v18);
static inline int64_t f_paths_view_marks(int32_t v0, int32_t v1, float v2, tn_arr * v3, void * v4, float v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, S_view_ways_PathLook v10, tn_arr * v11, tn_arr * v12);
static inline S_real_Fix f___real_n_3(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Float f___real_n_8(S_real_Float v0, S_real_Float v1);
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1);
static inline float f_sinf_math(float v0);
static inline float f_cosf_math(float v0);
static inline float f_tanf_math(float v0);
static inline float f_acosf_math(float v0);
static inline float f_atan2f_math(float v0, float v1);
static inline float f_between_view_ground(float v0, float v1, float v2, float v3, float v4, float v5);
static inline int32_t f_side_view_planet(S_view_planet_Orb * v0);
static inline int32_t f_at_view_planet(S_view_planet_Orb * v0, int32_t v1, int32_t v2, int32_t v3);
static inline S_vec3 f_unit_view_planet(S_vec3 v0);
static inline S_vec3 f_way_to(int32_t v0, int32_t v1, float v2, float v3);
static inline float f__along_view_planet(float v0, float v1, float v2);
static inline S_view_planet_OrbSpot f_spot_view_planet(int32_t v0, S_vec3 v1);
static inline float f_height_view_planet(S_view_planet_Orb * v0, S_vec3 v1);
static inline float f_height_on(S_view_planet_Orb * v0, int32_t v1, float v2, float v3);
static inline int64_t f_told_view_marks(S_view_marks2_MarkMesh * v0);
static inline int64_t f__byte_view_marks(float v0);
static inline int64_t f_paint_view_marks(S_vec3 v0, float v1);
static inline float f_chance_view_marks(int32_t v0, int32_t v1, int32_t v2);
static inline int32_t f__mixed_view_marks(int32_t v0, int32_t v1, int32_t v2);
static void f__put_view_marks(S_view_marks2_MarkMesh * v0, int32_t v1, S_vec3 v2, S_vec3 v3, int64_t v4);
static void f_triangle_view_marks(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, int64_t v5, int64_t v6, int64_t v7);
static void f_quad4(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, int64_t v6, int64_t v7, int64_t v8, int64_t v9);
static void f_quad_view_marks(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, int64_t v6);
static inline float f_limit_view_marks(float v0, float v1, float v2);
static inline S_vec3 f_between_view_marks(S_vec3 v0, S_vec3 v1, float v2);
static inline S_vec3 f_unit_view_marks(S_vec3 v0);
static inline int32_t f_side_view_marks(int32_t v0);
static inline int32_t f_ahead_view_marks(int32_t v0);
static inline S_vec3 f__up_view_marks(void);
static inline S_vec3 f__on_view_marks(S_view_marks2_MarkLand * v0, int32_t v1, int32_t v2, float v3, float v4, float v5);
static void f__floor_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, int32_t v2, int32_t v3, float v4, float v5, float v6, float v7, float v8, int64_t v9);
static inline S_vec3 f__room_view_marks(int32_t v0);
static void f_territory_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkLand * v2, S_view_marks2_LandSeen * v3, S_view_marks2_LandLook v4, tn_arr * v5, tn_arr * v6, S_ivec4 v7);
static void f__border_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, int32_t v2, int32_t v3, int32_t v4, float v5, S_vec3 v6, uint8_t v7);
static inline float f__step_view_marks(float v0, float v1, float v2);
static void f_round_territory(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkLand * v2, tn_arr * v3, S_view_marks2_LandLook v4, S_vec3 v5, S_ivec4 v6);
static void f__seen_quad(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, int64_t v5, int64_t v6, int64_t v7, int64_t v8);
static inline int32_t f__near_view_marks(S_view_marks2_MarkLand * v0, tn_arr * v1, int32_t v2, int32_t v3);
static tn_arr * f__softened(S_view_marks2_MarkLand * v0, tn_arr * v1, S_ivec4 v2);
static inline float f__share_at(S_view_marks2__Soft * v0, float v1, float v2);
static inline float f__top_view_marks(S_view_marks2_Rocks * v0, int32_t v1, int32_t v2);
static inline S_vec3 f_tone(S_view_marks2_RockLook v0, int32_t v1, int32_t v2, uint8_t v3);
static inline S_vec3 f_vein(S_view_marks2_RockLook v0);
static inline int64_t f_corner_tone(S_view_marks2_RockLook v0, S_vec3 v1, int32_t v2, int32_t v3);
static void f_dig_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkMesh * v2, S_view_marks2_Rocks * v3, S_ivec4 v4);
static inline int32_t f__open_sides(S_view_marks2_Rocks * v0, int32_t v1, int32_t v2);
static inline S_vec3 f__around_view_marks(S_vec3 v0, float v1, float v2, int32_t v3);
static inline S_vec2 f_place_view_marks(int32_t v0, int32_t v1, int32_t v2, int32_t v3, S_vec4 v4, float v5);
static void f__nugget(S_view_marks2_MarkMesh * v0, S_view_marks2_RockLook v1, int32_t v2, int32_t v3, int32_t v4, S_vec4 v5, float v6);
static void f__gem(S_view_marks2_MarkMesh * v0, S_view_marks2_RockLook v1, int32_t v2, int32_t v3, int32_t v4, S_vec4 v5, float v6);
static void f_wanted_view_marks_n(S_view_marks2_MarkMesh * v0, S_view_marks2_Rocks * v1, tn_arr * v2, S_vec3 v3, S_ivec4 v4);
static void f_level_view_marks(S_view_marks2_MarkMesh * v0, float v1, float v2, float v3, float v4, float v5, int64_t v6);
static void f__plate_view_marks(S_view_marks2_MarkMesh * v0, float v1, float v2, float v3, float v4, float v5, int64_t v6);
static inline S_vec3 f_way_colour(S_view_marks2_WayLook v0);
static inline S_vec3 f_way_edge(S_view_marks2_WayLook v0);
static void f_roads_view_marks_n(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, tn_arr * v2, S_view_marks2_WayLook v3, S_ivec4 v4);
static inline S_vec3 f__rim_view_marks(S_view_marks2_MarkLand * v0, int32_t v1, int32_t v2, float v3, float v4, float v5, float v6, float v7);
static void f__road_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, tn_arr * v2, int32_t v3, int32_t v4, float v5, float v6, int64_t v7, uint8_t v8);
static void f_concrete(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, tn_arr * v2, S_view_marks2_WayLook v3, S_ivec4 v4);
static inline int32_t f_pieces_view_marks(int32_t v0);
static void f_again_view_marks(S_view_marks2_MarkPieces * v0, int32_t v1, int32_t v2, int32_t v3);
static void f_again_around(S_view_marks2_MarkPieces * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f_learn_view_marks_n(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3);
static tn_arr * f_scan_view_marks_n(S_view_marks2_MarkPieces * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3, S_view_marks2_MarkCells * v4, int32_t v5, uint8_t v6, uint8_t v7);
static void f_owners_view_marks_n(tn_arr * v0, tn_arr * v1);
static void f_change_view_marks_n(S_view_marks2_MarkPieces * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, float v5, uint8_t v6);
static tn_arr * f_in_view_view_marks_n(S_view_marks2_MarkPieces * v0, tn_arr * v1, float v2, float v3);
static void f_grain_view_marks_n(int32_t v0, uint8_t v1, tn_arr * v2);
static inline int32_t f__cell_view_orb_marks(S_view_orb_marks_OrbFace * v0, int32_t v1, int32_t v2);
static inline S_vec3 f__on_view_orb_marks(S_view_orb_marks_OrbFace * v0, int32_t v1, int32_t v2, float v3, float v4, float v5);
static inline S_vec3 f__up_view_orb_marks(S_view_orb_marks_OrbFace * v0, int32_t v1, int32_t v2, float v3, float v4);
static void f__floor_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbFace * v1, int32_t v2, int32_t v3, float v4, float v5, float v6, float v7, float v8, S_vec3 v9, int64_t v10);
static void f_territory_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_orb_marks_OrbFace * v2, tn_arr * v3, tn_arr * v4, S_view_marks2_LandLook v5, tn_arr * v6, S_ivec4 v7);
static inline S_vec4 f__edge_view_orb_marks(int32_t v0);
static void f_dig_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkMesh * v2, S_view_orb_marks_OrbRocks * v3, S_ivec4 v4);
static void f__wall_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_orb_marks_OrbRocks * v2, S_view_marks2_RockLook v3, int32_t v4, int32_t v5, int32_t v6, S_vec4 v7, float v8, S_vec3 v9, S_vec3 v10);
static void f__pyramid(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbFace * v1, int32_t v2, int32_t v3, S_vec2 v4, float v5, float v6, float v7, float v8, float v9, S_vec3 v10, S_vec3 v11);
static inline S_vec3 f__foot_view_orb_marks(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5);
static void f_wanted_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbRocks * v1, tn_arr * v2, tn_arr * v3, S_vec3 v4, S_ivec4 v5);
static void f_roads_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbFace * v1, tn_arr * v2, S_view_marks2_WayLook v3, S_ivec4 v4);
static void f__again_view_orb_marks(S_view_orb_marks_OrbPieces * v0, int32_t v1, int32_t v2);
static void f__again_around(S_view_orb_marks_OrbPieces * v0, int32_t v1, int32_t v2);
static inline S_vec3 f__up_view_ways(S_view_ways_WayLand * v0, S_vec3 v1);
static inline S_vec3 f__on_view_ways(S_view_ways_WayLand * v0, S_vec3 v1, S_vec3 v2, float v3);
static inline S_vec3 f__ahead_view_ways(tn_arr * v0, int32_t v1);
static void f__ribbon_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, tn_arr * v2, float v3, float v4, S_vec3 v5, S_vec3 v6, float v7);
static void f__across_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, S_vec3 v2, S_vec3 v3, float v4, int64_t v5, float v6);
static inline S_vec3 f__place_view_ways(S_view_marks2_MarkMesh * v0, int32_t v1);
static inline float f__far_view_ways(S_view_ways_WayBlock v0, S_vec3 v1);
static inline uint8_t f__shown_view_ways(S_view_ways_WayRow v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f__middle_view_ways(S_view_ways_WayLand * v0, tn_arr * v1, float v2);
static void f_paths_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_view_ways_PathLook v5);
static void f_roads_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, tn_arr * v2, S_view_ways_PathLook v3);
static tn_arr * f__straight_road(S_vec3 v0, S_vec3 v1);
static tn_arr * f__round_road(S_view_ways_WayLand * v0, S_vec3 v1, S_vec3 v2);
static inline S_vec3 f__between_view_ways(S_view_ways_WayLand * v0, S_vec3 v1, S_vec3 v2, float v3, float v4);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec2 f_shader_new_vec2_float_float(float v0, float v1);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline float f_shader_fn_length_vec3(S_vec3 v0);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_fn_cross_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1);
static inline double f_float_real(S_real_Fix v0);
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1);
static inline double f_float_real_n(S_real_Float v0);
static inline uint8_t f____real_n_3(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f____real_n_4(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f____real_n_6(S_real_Float v0, S_real_Float v1);
static inline uint8_t f____real_n_7(S_real_Float v0, S_real_Float v1);
static void f_progress_real_Fix_(S_view_marks2_MarkMesh * v0, S_view_marks2_Rocks * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_vec3 v7);
static void f_progress_real_Float_(S_view_marks2_MarkMesh * v0, S_view_marks2_Rocks * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_vec3 v7);
static inline uint8_t f_scan_real_Fix_(S_view_orb_marks_OrbPieces * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3, S_view_marks2_MarkCells * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int32_t v8, uint8_t v9, uint8_t v10);
static inline uint8_t f_scan_real_Float_(S_view_orb_marks_OrbPieces * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3, S_view_marks2_MarkCells * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int32_t v8, uint8_t v9, uint8_t v10);
static inline int32_t f__part_real_Fix__view_orb_marks(S_real_Fix v0, S_real_Fix v1);
static inline int32_t f__part_real_Float__view_orb_marks(S_real_Float v0, S_real_Float v1);
struct c_mesh_reduce_937 { int64_t a_293; S_vec3 *o_293; S_vec3 v2; S_vec3 v3; int32_t v4; };
static void w_mesh_reduce_843(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_937 *c = c_;
int64_t a_293 = c->a_293; S_vec3 *o_293 = c->o_293;
S_vec3 v2 = c->v2;
S_vec3 v3 = c->v3;
int32_t v4 = c->v4;
int32_t v5;
for (int64_t i_293 = lo; i_293 < hi; i_293++) {
v5 = a_293 + i_293;
S_vec3 t_294 = f_between_view_marks(v2, v3, (((float)v5) / ((float)v4)));
o_293[i_293] = t_294;
}
}
struct c_mesh_reduce_1527 { S_real_Fix * p_11; float *o_11; };
static void w_mesh_reduce_1375(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1527 *c = c_;
S_real_Fix * p_11 = c->p_11; float *o_11 = c->o_11;
S_real_Fix v11;
for (int64_t i_11 = lo; i_11 < hi; i_11++) {
v11 = p_11[i_11];
double t_12 = f_float_real(v11);
o_11[i_11] = ((float)t_12);
}
}
struct c_mesh_reduce_1528 { S_real_Float * p_13; float *o_13; };
static void w_mesh_reduce_1376(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1528 *c = c_;
S_real_Float * p_13 = c->p_13; float *o_13 = c->o_13;
S_real_Float v11;
for (int64_t i_13 = lo; i_13 < hi; i_13++) {
v11 = p_13[i_13];
double t_14 = f_float_real_n(v11);
o_13[i_13] = ((float)t_14);
}
}
static inline S_view_marks2_MarkMesh * f__mesh_view_marks(tn_arr * v0, tn_arr * v1, int64_t v2) {
int64_t t_1 = (v2 & INT64_C(4294967295));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 10200547338, t_1, 4);
int64_t t_2 = (v2 >> (32 & 63));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 10200547338, t_2, 4);
S_view_marks2_MarkMesh * t_3 = tn_alloc(sizeof(S_view_marks2_MarkMesh));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = ((int32_t)t_1);
t_3->f3 = ((int32_t)t_2);
return t_3;
}
static inline S_view_marks2_MarkLand * f__land_view_marks(int32_t v0, int32_t v1, void * v2) {
S_view_marks2_MarkLand * t_1 = tn_alloc(sizeof(S_view_marks2_MarkLand));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
return t_1;
}
static void f_land_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_view_marks2_LandLook v6, tn_arr * v7, tn_arr * v8, S_ivec4 v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14) {
S_view_marks2_MarkMesh * v15;
S_view_marks2_MarkMesh * v16;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v14->len, 0)) tn_panic(1, 10200547347, t_1, v14->len);
int64_t t_2 = ((int64_t *)v14->p)[t_1];
S_view_marks2_MarkMesh * t_3 = f__mesh_view_marks(v10, v11, t_2);
v15 = t_3;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v14->len, 0)) tn_panic(1, 10200547348, t_4, v14->len);
int64_t t_5 = ((int64_t *)v14->p)[t_4];
S_view_marks2_MarkMesh * t_6 = f__mesh_view_marks(v12, v13, t_5);
v16 = t_6;
S_view_marks2_MarkLand * t_7 = f__land_view_marks(v0, v1, v2);
S_view_marks2_LandSeen * t_8 = tn_alloc(sizeof(S_view_marks2_LandSeen));
t_8->f0 = v3;
t_8->f1 = v4;
t_8->f2 = v5;
f_territory_view_marks(v15, v16, t_7, t_8, v6, v7, v8, v9);
int64_t t_9 = (int64_t)0;
int64_t t_10 = f_told_view_marks(v15);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v14->len, 0)) tn_panic(1, 10200547350, t_9, v14->len);
((int64_t *)v14->p)[t_9] = t_10;
int64_t t_11 = (int64_t)1;
int64_t t_12 = f_told_view_marks(v16);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v14->len, 0)) tn_panic(1, 10200547351, t_11, v14->len);
((int64_t *)v14->p)[t_11] = t_12;
}
static void f_round_land(int32_t v0, int32_t v1, void * v2, tn_arr * v3, S_view_marks2_LandLook v4, S_vec3 v5, S_ivec4 v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11) {
S_view_marks2_MarkMesh * v12;
S_view_marks2_MarkMesh * v13;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v11->len, 0)) tn_panic(1, 10200547358, t_1, v11->len);
int64_t t_2 = ((int64_t *)v11->p)[t_1];
S_view_marks2_MarkMesh * t_3 = f__mesh_view_marks(v7, v8, t_2);
v12 = t_3;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v11->len, 0)) tn_panic(1, 10200547359, t_4, v11->len);
int64_t t_5 = ((int64_t *)v11->p)[t_4];
S_view_marks2_MarkMesh * t_6 = f__mesh_view_marks(v9, v10, t_5);
v13 = t_6;
S_view_marks2_MarkLand * t_7 = f__land_view_marks(v0, v1, v2);
f_round_territory(v12, v13, t_7, v3, v4, v5, v6);
int64_t t_8 = (int64_t)0;
int64_t t_9 = f_told_view_marks(v12);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v11->len, 0)) tn_panic(1, 10200547361, t_8, v11->len);
((int64_t *)v11->p)[t_8] = t_9;
int64_t t_10 = (int64_t)1;
int64_t t_11 = f_told_view_marks(v13);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v11->len, 0)) tn_panic(1, 10200547362, t_10, v11->len);
((int64_t *)v11->p)[t_10] = t_11;
}
static S_view_marks2_Rocks * f__rocks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, float v7, uint8_t v8) {
S_view_marks2_MarkLand * t_1 = f__land_view_marks(v0, v1, v2);
S_view_marks2_Rocks * t_2 = tn_alloc(sizeof(S_view_marks2_Rocks));
t_2->f0 = t_1;
t_2->f1 = v3;
t_2->f2 = v4;
t_2->f3 = v5;
t_2->f4 = v6;
t_2->f5 = v7;
t_2->f6 = v8;
return t_2;
}
static void f_rock_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, float v7, uint8_t v8, S_ivec4 v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16) {
S_view_marks2_MarkMesh * v17;
S_view_marks2_MarkMesh * v18;
S_view_marks2_MarkMesh * v19;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v16->len, 0)) tn_panic(1, 10200547373, t_1, v16->len);
int64_t t_2 = ((int64_t *)v16->p)[t_1];
S_view_marks2_MarkMesh * t_3 = f__mesh_view_marks(v10, v11, t_2);
v17 = t_3;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v16->len, 0)) tn_panic(1, 10200547374, t_4, v16->len);
int64_t t_5 = ((int64_t *)v16->p)[t_4];
S_view_marks2_MarkMesh * t_6 = f__mesh_view_marks(v12, v13, t_5);
v18 = t_6;
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v16->len, 0)) tn_panic(1, 10200547375, t_7, v16->len);
int64_t t_8 = ((int64_t *)v16->p)[t_7];
S_view_marks2_MarkMesh * t_9 = f__mesh_view_marks(v14, v15, t_8);
v19 = t_9;
S_view_marks2_Rocks * t_10 = f__rocks(v0, v1, v2, v3, v4, v5, v6, v7, v8);
f_dig_view_marks(v17, v18, v19, t_10, v9);
int64_t t_11 = (int64_t)0;
int64_t t_12 = f_told_view_marks(v17);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v16->len, 0)) tn_panic(1, 10200547377, t_11, v16->len);
((int64_t *)v16->p)[t_11] = t_12;
int64_t t_13 = (int64_t)1;
int64_t t_14 = f_told_view_marks(v18);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v16->len, 0)) tn_panic(1, 10200547378, t_13, v16->len);
((int64_t *)v16->p)[t_13] = t_14;
int64_t t_15 = (int64_t)2;
int64_t t_16 = f_told_view_marks(v19);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v16->len, 0)) tn_panic(1, 10200547379, t_15, v16->len);
((int64_t *)v16->p)[t_15] = t_16;
}
static inline int64_t f_wanted_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, S_vec3 v5, float v6, S_ivec4 v7, tn_arr * v8, tn_arr * v9) {
S_view_marks2_MarkMesh * v10;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v8, v9, INT64_C(0));
v10 = t_1;
tn_arr * t_2 = tn_arr_new(0, sizeof(S_view_marks2_RockLook), 10200547386);
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 5153, 10200547386);
tn_arr * t_4 = tn_arr_new(0, sizeof(S_vec3), 10200547386);
S_view_marks2_Rocks * t_5 = f__rocks(v0, v1, v2, t_2, v3, t_3, t_4, v6, 1);
f_wanted_view_marks_n(v10, t_5, v4, v5, v7);
int64_t t_6 = f_told_view_marks(v10);
return t_6;
}
static inline int64_t f_progress_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_vec3 v9, float v10, tn_arr * v11, tn_arr * v12) {
S_view_marks2_MarkMesh * v13;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v11, v12, INT64_C(0));
v13 = t_1;
tn_arr * t_2 = tn_arr_new(0, sizeof(S_view_marks2_RockLook), 10200547395);
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 5153, 10200547395);
tn_arr * t_4 = tn_arr_new(0, sizeof(S_vec3), 10200547395);
S_view_marks2_Rocks * t_5 = f__rocks(v0, v1, v2, t_2, v4, t_3, t_4, v10, 1);
f_progress_real_Fix_(v13, t_5, v3, v5, v6, v7, v8, v9);
int64_t t_6 = f_told_view_marks(v13);
return t_6;
}
static inline int64_t f_progress_float(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_vec3 v9, float v10, tn_arr * v11, tn_arr * v12) {
S_view_marks2_MarkMesh * v13;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v11, v12, INT64_C(0));
v13 = t_1;
tn_arr * t_2 = tn_arr_new(0, sizeof(S_view_marks2_RockLook), 10200547403);
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 5153, 10200547403);
tn_arr * t_4 = tn_arr_new(0, sizeof(S_vec3), 10200547403);
S_view_marks2_Rocks * t_5 = f__rocks(v0, v1, v2, t_2, v4, t_3, t_4, v10, 1);
f_progress_real_Float_(v13, t_5, v3, v5, v6, v7, v8, v9);
int64_t t_6 = f_told_view_marks(v13);
return t_6;
}
static inline int64_t f_roads_view_marks(int32_t v0, int32_t v1, void * v2, tn_arr * v3, S_view_marks2_WayLook v4, S_ivec4 v5, uint8_t v6, tn_arr * v7, tn_arr * v8) {
S_view_marks2_MarkMesh * v9;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v7, v8, INT64_C(0));
v9 = t_1;
if (v6) {
S_view_marks2_MarkLand * t_2 = f__land_view_marks(v0, v1, v2);
f_concrete(v9, t_2, v3, v4, v5);
} else {
S_view_marks2_MarkLand * t_3 = f__land_view_marks(v0, v1, v2);
f_roads_view_marks_n(v9, t_3, v3, v4, v5);
}
int64_t t_4 = f_told_view_marks(v9);
return t_4;
}
static inline int32_t f_learn_view_marks(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5153, 10200547416);
tn_arr * t_2 = tn_del_arr_new(0, 0, 1, 5153, 10200547416);
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 5153, 10200547416);
tn_arr * t_4 = tn_del_arr_new(0, 0, 1, 5153, 10200547416);
tn_arr * t_5 = tn_arr_new(0, 2, 10200547416);
S_view_marks2_MarkCells * t_6 = tn_alloc(sizeof(S_view_marks2_MarkCells));
t_6->f0 = t_1;
t_6->f1 = v3;
t_6->f2 = t_2;
t_6->f3 = v4;
t_6->f4 = t_3;
t_6->f5 = t_4;
t_6->f6 = t_5;
int32_t t_7 = f_learn_view_marks_n(v0, v1, v2, t_6);
return t_7;
}
static tn_arr * f_scan_view_marks(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, int32_t v18, uint8_t v19, uint8_t v20) {
S_view_marks2_MarkCells * v21;
S_view_marks2_MarkCells * v22;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5153, 10200547423);
S_view_marks2_MarkCells * t_2 = tn_alloc(sizeof(S_view_marks2_MarkCells));
t_2->f0 = v5;
t_2->f1 = v6;
t_2->f2 = v7;
t_2->f3 = t_1;
t_2->f4 = v8;
t_2->f5 = v9;
t_2->f6 = v10;
v21 = t_2;
S_view_marks2_MarkCells * t_3 = tn_alloc(sizeof(S_view_marks2_MarkCells));
t_3->f0 = v11;
t_3->f1 = v12;
t_3->f2 = v13;
t_3->f3 = v14;
t_3->f4 = v15;
t_3->f5 = v16;
t_3->f6 = v17;
v22 = t_3;
S_view_marks2_MarkPieces * t_4 = tn_alloc(sizeof(S_view_marks2_MarkPieces));
t_4->f0 = v0;
t_4->f1 = v1;
t_4->f2 = v2;
tn_arr * t_5 = f_scan_view_marks_n(t_4, v3, v4, v21, v22, v18, v19, v20);
return t_5;
}
static void f_owners_view_marks(tn_arr * v0, tn_arr * v1) {
f_owners_view_marks_n(v0, v1);
}
static void f_change_view_marks(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6, float v7, uint8_t v8) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_view_marks2_MarkPieces * t_2 = tn_alloc(sizeof(S_view_marks2_MarkPieces));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
f_change_view_marks_n(t_2, v3, v4, v5, v6, v7, v8);
tn_release(mark); tn_del_out(dr_1);
}
static tn_arr * f_in_view_view_marks(int32_t v0, int32_t v1, tn_arr * v2, float v3, float v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5153, 10200547431);
S_view_marks2_MarkPieces * t_2 = tn_alloc(sizeof(S_view_marks2_MarkPieces));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = t_1;
tn_arr * t_3 = f_in_view_view_marks_n(t_2, v2, v3, v4);
return t_3;
}
static void f_grain_view_marks(int32_t v0, uint8_t v1, tn_arr * v2) {
f_grain_view_marks_n(v0, v1, v2);
}
static inline S_view_planet_Orb * f__orb_view_marks(int32_t v0, int32_t v1, float v2, tn_arr * v3) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_vec3), 10200547435);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_vec3), 10200547435);
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 5158, 10200547435);
S_view_planet_Orb * t_4 = tn_alloc(sizeof(S_view_planet_Orb));
t_4->f0 = v0;
t_4->f1 = v1;
t_4->f2 = v2;
t_4->f3 = t_1;
t_4->f4 = v3;
t_4->f5 = t_2;
t_4->f6 = t_3;
return t_4;
}
static S_view_orb_marks_OrbFace * f__face_view_marks(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5) {
S_view_planet_Orb * t_1 = f__orb_view_marks(v0, v1, v2, v3);
int32_t t_2 = v4.f0;
int32_t t_3 = v4.f1;
int32_t t_4 = v4.f2;
S_view_orb_marks_OrbFace * t_5 = tn_alloc(sizeof(S_view_orb_marks_OrbFace));
t_5->f0 = t_1;
t_5->f1 = t_2;
t_5->f2 = t_3;
t_5->f3 = t_4;
t_5->f4 = v5;
return t_5;
}
static void f_orb_land(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_view_marks2_LandLook v8, tn_arr * v9, S_ivec4 v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15) {
S_view_marks2_MarkMesh * v16;
S_view_marks2_MarkMesh * v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v11, v12, INT64_C(0));
v16 = t_1;
S_view_marks2_MarkMesh * t_2 = f__mesh_view_marks(v13, v14, INT64_C(0));
v17 = t_2;
S_view_orb_marks_OrbFace * t_3 = f__face_view_marks(v0, v1, v2, v3, v4, v5);
tn_ks = ks; tn_ksd = 0;
f_territory_view_orb_marks(v16, v17, t_3, v6, v7, v8, v9, v10);
int64_t t_4 = (int64_t)0;
int64_t t_5 = f_told_view_marks(v16);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v15->len, 0)) tn_panic(1, 10200547447, t_4, v15->len);
((int64_t *)v15->p)[t_4] = t_5;
int64_t t_6 = (int64_t)1;
int64_t t_7 = f_told_view_marks(v17);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v15->len, 0)) tn_panic(1, 10200547448, t_6, v15->len);
((int64_t *)v15->p)[t_6] = t_7;
}
static void f_orb_rock(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, float v8, uint8_t v9, S_ivec4 v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17) {
S_view_marks2_MarkMesh * v18;
S_view_marks2_MarkMesh * v19;
S_view_marks2_MarkMesh * v20;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v11, v12, INT64_C(0));
v18 = t_1;
S_view_marks2_MarkMesh * t_2 = f__mesh_view_marks(v13, v14, INT64_C(0));
v19 = t_2;
S_view_marks2_MarkMesh * t_3 = f__mesh_view_marks(v15, v16, INT64_C(0));
v20 = t_3;
S_view_orb_marks_OrbFace * t_4 = f__face_view_marks(v0, v1, v2, v3, v4, v5);
S_view_orb_marks_OrbRocks * t_5 = tn_alloc(sizeof(S_view_orb_marks_OrbRocks));
t_5->f0 = t_4;
t_5->f1 = v6;
t_5->f2 = v7;
t_5->f3 = v8;
t_5->f4 = v9;
tn_ks = ks; tn_ksd = 0;
f_dig_view_orb_marks(v18, v19, v20, t_5, v10);
int64_t t_6 = (int64_t)0;
int64_t t_7 = f_told_view_marks(v18);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v17->len, 0)) tn_panic(1, 10200547459, t_6, v17->len);
((int64_t *)v17->p)[t_6] = t_7;
int64_t t_8 = (int64_t)1;
int64_t t_9 = f_told_view_marks(v19);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v17->len, 0)) tn_panic(1, 10200547460, t_8, v17->len);
((int64_t *)v17->p)[t_8] = t_9;
int64_t t_10 = (int64_t)2;
int64_t t_11 = f_told_view_marks(v20);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v17->len, 0)) tn_panic(1, 10200547461, t_10, v17->len);
((int64_t *)v17->p)[t_10] = t_11;
}
static inline int64_t f_orb_wanted(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_vec3 v9, float v10, S_ivec4 v11, tn_arr * v12, tn_arr * v13) {
S_view_marks2_MarkMesh * v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v12, v13, INT64_C(0));
v14 = t_1;
S_view_orb_marks_OrbFace * t_2 = f__face_view_marks(v0, v1, v2, v3, v4, v5);
tn_arr * t_3 = tn_arr_new(0, sizeof(S_view_marks2_RockLook), 10200547469);
S_view_orb_marks_OrbRocks * t_4 = tn_alloc(sizeof(S_view_orb_marks_OrbRocks));
t_4->f0 = t_2;
t_4->f1 = t_3;
t_4->f2 = v6;
t_4->f3 = v10;
t_4->f4 = 1;
tn_ks = ks; tn_ksd = 0;
f_wanted_view_orb_marks(v14, t_4, v7, v8, v9, v11);
int64_t t_5 = f_told_view_marks(v14);
return t_5;
}
static inline int64_t f_orb_roads(int32_t v0, int32_t v1, float v2, tn_arr * v3, S_ivec4 v4, tn_arr * v5, tn_arr * v6, S_view_marks2_WayLook v7, S_ivec4 v8, tn_arr * v9, tn_arr * v10) {
S_view_marks2_MarkMesh * v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_marks2_MarkMesh * t_1 = f__mesh_view_marks(v9, v10, INT64_C(0));
v11 = t_1;
S_view_orb_marks_OrbFace * t_2 = f__face_view_marks(v0, v1, v2, v3, v4, v5);
tn_ks = ks; tn_ksd = 0;
f_roads_view_orb_marks(v11, t_2, v6, v7, v8);
int64_t t_3 = f_told_view_marks(v11);
return t_3;
}
static inline S_view_marks2_MarkCells * f__orb_cells(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5153, 10200547481);
tn_arr * t_2 = tn_del_arr_new(0, 0, 1, 5153, 10200547481);
tn_arr * t_3 = tn_arr_new(0, 2, 10200547481);
S_view_marks2_MarkCells * t_4 = tn_alloc(sizeof(S_view_marks2_MarkCells));
t_4->f0 = v0;
t_4->f1 = v1;
t_4->f2 = v2;
t_4->f3 = v3;
t_4->f4 = t_1;
t_4->f5 = t_2;
t_4->f6 = t_3;
return t_4;
}
static inline uint8_t f_orb_scan(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, int32_t v16, uint8_t v17, uint8_t v18) {
S_view_orb_marks_OrbPieces * v19;
S_view_orb_marks_OrbPieces * t_1 = tn_alloc(sizeof(S_view_orb_marks_OrbPieces));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
v19 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 0, 1, 5153, 10200547488);
S_view_marks2_MarkCells * t_3 = f__orb_cells(v6, v7, v8, t_2);
S_view_marks2_MarkCells * t_4 = f__orb_cells(v9, v10, v11, v12);
uint8_t t_5 = f_scan_real_Fix_(v19, v4, v5, t_3, t_4, v13, v14, v15, v16, v17, v18);
return t_5;
}
static inline uint8_t f_orb_scan_float(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, int32_t v16, uint8_t v17, uint8_t v18) {
S_view_orb_marks_OrbPieces * v19;
S_view_orb_marks_OrbPieces * t_1 = tn_alloc(sizeof(S_view_orb_marks_OrbPieces));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
v19 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 0, 1, 5153, 10200547495);
S_view_marks2_MarkCells * t_3 = f__orb_cells(v6, v7, v8, t_2);
S_view_marks2_MarkCells * t_4 = f__orb_cells(v9, v10, v11, v12);
uint8_t t_5 = f_scan_real_Float_(v19, v4, v5, t_3, t_4, v13, v14, v15, v16, v17, v18);
return t_5;
}
static inline int64_t f_paths_view_marks(int32_t v0, int32_t v1, float v2, tn_arr * v3, void * v4, float v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, S_view_ways_PathLook v10, tn_arr * v11, tn_arr * v12) {
S_view_ways_WayLand * v13;
S_view_marks2_MarkMesh * v14;
S_view_planet_Orb * t_1 = f__orb_view_marks(v0, v1, v2, v3);
S_view_ways_WayLand * t_2 = tn_alloc(sizeof(S_view_ways_WayLand));
t_2->f0 = (v0 > 0);
t_2->f1 = v4;
t_2->f2 = t_1;
t_2->f3 = v5;
v13 = t_2;
S_view_marks2_MarkMesh * t_3 = f__mesh_view_marks(v11, v12, INT64_C(0));
v14 = t_3;
f_paths_view_ways(v14, v13, v6, v7, v8, v10);
f_roads_view_ways(v14, v13, v9, v10);
int64_t t_4 = f_told_view_marks(v14);
return t_4;
}
static inline S_real_Fix f___real_n_3(S_real_Fix v0, S_real_Fix v1) {
int64_t v2;
int64_t t_1 = v1.f0;
if ((t_1 == INT64_C(0))) {
int64_t t_2;
int64_t t_3 = v0.f0;
uint8_t t_4 = (t_3 >= INT64_C(0));
switch (t_4) {
case INT64_C(1):
{
t_2 = INT64_C(9223372036854775807);
break;
}
default: {
t_2 = (INT64_C(-9223372036854775807) - INT64_C(1));
break;
}
}
return ((S_real_Fix){ .f0 = t_2 });
}
int64_t t_5 = v0.f0;
int64_t t_6 = t_5 < 0 ? -t_5 : t_5;
if ((t_6 < INT64_C(140737488355328))) {
int64_t t_7 = v0.f0;
int64_t t_8 = v1.f0;
int64_t t_9 = (t_7 * INT64_C(65536));
if (__builtin_expect(t_8 == 0, 0)) tn_panic(2, 124000403513, 0, 0);
if (__builtin_expect(t_8 == -1 && t_9 == INT64_MIN, 0)) tn_panic(3, 124000403513, 0, 0);
return ((S_real_Fix){ .f0 = (t_9 / t_8) });
}
int64_t t_10 = v0.f0;
int64_t t_11 = v1.f0;
if (__builtin_expect(t_11 == 0, 0)) tn_panic(2, 124000403514, 0, 0);
if (__builtin_expect(t_11 == -1 && t_10 == INT64_MIN, 0)) tn_panic(3, 124000403514, 0, 0);
v2 = (t_10 / t_11);
int64_t t_12 = v0.f0;
int64_t t_13 = v1.f0;
int64_t t_14 = v1.f0;
int64_t t_15 = ((t_12 - (v2 * t_13)) * INT64_C(65536));
if (__builtin_expect(t_14 == 0, 0)) tn_panic(2, 124000403515, 0, 0);
if (__builtin_expect(t_14 == -1 && t_15 == INT64_MIN, 0)) tn_panic(3, 124000403515, 0, 0);
return ((S_real_Fix){ .f0 = ((v2 * INT64_C(65536)) + (t_15 / t_14)) });
}
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return (t_1 < t_2);
}
static inline S_real_Float f___real_n_8(S_real_Float v0, S_real_Float v1) {
double t_1 = v1.f0;
if ((t_1 == (0.0))) {
double t_2;
double t_3 = v0.f0;
uint8_t t_4 = (t_3 >= (0.0));
switch (t_4) {
case INT64_C(1):
{
t_2 = (1.7976931348623157e308);
break;
}
default: {
t_2 = (-1.7976931348623157e308);
break;
}
}
return ((S_real_Float){ .f0 = t_2 });
}
double t_5 = v0.f0;
double t_6 = v1.f0;
return ((S_real_Float){ .f0 = (t_5 / t_6) });
}
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((uint8_t)tn_lt_f64(t_1, t_2));
}
static inline float f_sinf_math(float v0) { return x_sinf(v0); }
static inline float f_cosf_math(float v0) { return x_cosf(v0); }
static inline float f_tanf_math(float v0) { return x_tanf(v0); }
static inline float f_acosf_math(float v0) { return x_acosf(v0); }
static inline float f_atan2f_math(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_between_view_ground(float v0, float v1, float v2, float v3, float v4, float v5) {
if ((v4 >= v5)) {
return ((v0 + ((v1 - v0) * v4)) + ((v3 - v1) * v5));
}
return ((v0 + ((v3 - v2) * v4)) + ((v2 - v0) * v5));
}
static inline int32_t f_side_view_planet(S_view_planet_Orb * v0) {
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 16005464095, 0, 0);
return t_3;
}
static inline int32_t f_at_view_planet(S_view_planet_Orb * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 16005464097, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 16005464097, 0, 0);
v4 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v1, v4, &t_5), 0)) tn_panic(217, 16005464098, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v3, &t_6), 0)) tn_panic(217, 16005464098, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(t_6, v4, &t_7), 0)) tn_panic(217, 16005464098, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, v2, &t_8), 0)) tn_panic(217, 16005464098, 0, 0);
return t_8;
}
static inline S_vec3 f_unit_view_planet(S_vec3 v0) {
float v1;
float v2;
float t_1 = f_shader_fn_length_vec3(v0);
v1 = t_1;
if ((v1 <= (1e-8f))) {
S_vec3 t_2 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
return t_2;
}
v2 = ((1.0f) / v1);
S_vec3 t_3 = f_shader_mul_vec3_float(v0, v2);
return t_3;
}
static inline S_vec3 f_way_to(int32_t v0, int32_t v1, float v2, float v3) {
float v4;
float v5;
v4 = (f_tanf_math((((((2.0f) * v2) / ((float)v0)) - (1.0f)) * (0.7853982f))));
v5 = (f_tanf_math((((((2.0f) * v3) / ((float)v0)) - (1.0f)) * (0.7853982f))));
if ((v1 <= 0)) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float((1.0f), ((0.0f) - v5), ((0.0f) - v4));
S_vec3 t_2 = f_unit_view_planet(t_1);
return t_2;
}
if ((v1 == 1)) {
S_vec3 t_3 = f_shader_new_vec3_float_float_float((-1.0f), ((0.0f) - v5), v4);
S_vec3 t_4 = f_unit_view_planet(t_3);
return t_4;
}
if ((v1 == 2)) {
S_vec3 t_5 = f_shader_new_vec3_float_float_float(v4, (1.0f), v5);
S_vec3 t_6 = f_unit_view_planet(t_5);
return t_6;
}
if ((v1 == 3)) {
S_vec3 t_7 = f_shader_new_vec3_float_float_float(v4, (-1.0f), ((0.0f) - v5));
S_vec3 t_8 = f_unit_view_planet(t_7);
return t_8;
}
if ((v1 == 4)) {
S_vec3 t_9 = f_shader_new_vec3_float_float_float(v4, ((0.0f) - v5), (1.0f));
S_vec3 t_10 = f_unit_view_planet(t_9);
return t_10;
}
S_vec3 t_11 = f_shader_new_vec3_float_float_float(((0.0f) - v4), ((0.0f) - v5), (-1.0f));
S_vec3 t_12 = f_unit_view_planet(t_11);
return t_12;
}
static inline float f__along_view_planet(float v0, float v1, float v2) {
float t_1 = tn_max_f32((((((f_atan2f_math(v0, v1)) / (0.7853982f)) + (1.0f)) * (0.5f)) * v2), (0.0f));
float t_2 = tn_min_f32(t_1, v2);
return t_2;
}
static inline S_view_planet_OrbSpot f_spot_view_planet(int32_t v0, S_vec3 v1) {
float v2;
float v3;
float v4;
int32_t v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float t_1 = v1.f0;
float t_2 = fabsf(t_1);
v2 = t_2;
float t_3 = v1.f1;
float t_4 = fabsf(t_3);
v3 = t_4;
float t_5 = v1.f2;
float t_6 = fabsf(t_5);
v4 = t_6;
v5 = 0;
v6 = (0.0f);
float t_7 = v1.f1;
v7 = (- t_7);
v8 = v2;
uint8_t t_8 = (v2 >= v3);
if (t_8) {
t_8 = (v2 >= v4);
}
if (t_8) {
int32_t t_9;
float t_10 = v1.f0;
uint8_t t_11 = (t_10 >= (0.0f));
switch (t_11) {
case INT64_C(1):
{
t_9 = 0;
break;
}
default: {
t_9 = 1;
break;
}
}
v5 = t_9;
float t_12;
float t_13 = v1.f0;
uint8_t t_14 = (t_13 >= (0.0f));
switch (t_14) {
case INT64_C(1):
{
float t_15 = v1.f2;
t_12 = (- t_15);
break;
}
default: {
float t_16 = v1.f2;
t_12 = t_16;
break;
}
}
v6 = t_12;
} else {
if ((v3 >= v4)) {
int32_t t_17;
float t_18 = v1.f1;
uint8_t t_19 = (t_18 >= (0.0f));
switch (t_19) {
case INT64_C(1):
{
t_17 = 2;
break;
}
default: {
t_17 = 3;
break;
}
}
v5 = t_17;
float t_20 = v1.f0;
v6 = t_20;
float t_21;
float t_22 = v1.f1;
uint8_t t_23 = (t_22 >= (0.0f));
switch (t_23) {
case INT64_C(1):
{
float t_24 = v1.f2;
t_21 = t_24;
break;
}
default: {
float t_25 = v1.f2;
t_21 = (- t_25);
break;
}
}
v7 = t_21;
v8 = v3;
} else {
int32_t t_26;
float t_27 = v1.f2;
uint8_t t_28 = (t_27 >= (0.0f));
switch (t_28) {
case INT64_C(1):
{
t_26 = 4;
break;
}
default: {
t_26 = 5;
break;
}
}
v5 = t_26;
float t_29;
float t_30 = v1.f2;
uint8_t t_31 = (t_30 >= (0.0f));
switch (t_31) {
case INT64_C(1):
{
float t_32 = v1.f0;
t_29 = t_32;
break;
}
default: {
float t_33 = v1.f0;
t_29 = (- t_33);
break;
}
}
v6 = t_29;
v8 = v4;
}
}
float t_34 = tn_max_f32(v8, (1e-6f));
v9 = t_34;
v10 = ((float)v0);
float t_35 = f__along_view_planet(v6, v9, v10);
float t_36 = f__along_view_planet(v7, v9, v10);
return ((S_view_planet_OrbSpot){ .f0 = v5, .f1 = t_35, .f2 = t_36 });
}
static inline float f_height_view_planet(S_view_planet_Orb * v0, S_vec3 v1) {
S_view_planet_OrbSpot v2;
tn_arr * t_1 = v0->f4;
int32_t t_2 = t_1->len;
if ((t_2 == 0)) {
return (0.0f);
}
int32_t t_3 = v0->f0;
S_view_planet_OrbSpot t_4 = f_spot_view_planet(t_3, v1);
v2 = t_4;
int32_t t_5 = v2.f0;
float t_6 = v2.f1;
float t_7 = v2.f2;
float t_8 = f_height_on(v0, t_5, t_6, t_7);
return t_8;
}
static inline float f_height_on(S_view_planet_Orb * v0, int32_t v1, float v2, float v3) {
float v4;
float v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = v0->f4;
int32_t t_2 = t_1->len;
if ((t_2 == 0)) {
return (0.0f);
}
int32_t t_3 = v0->f1;
v4 = (v2 * ((float)t_3));
int32_t t_4 = v0->f1;
v5 = (v3 * ((float)t_4));
int32_t t_5 = tn_f2i32(v4);
int32_t t_6 = f_side_view_planet(v0);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16005464167, 0, 0);
int32_t t_8 = t_7 < t_5 ? t_7 : t_5;
v6 = t_8;
int32_t t_9 = tn_f2i32(v5);
int32_t t_10 = f_side_view_planet(v0);
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 16005464168, 0, 0);
int32_t t_12 = t_11 < t_9 ? t_11 : t_9;
v7 = t_12;
int32_t t_13 = f_at_view_planet(v0, v1, v6, v7);
v8 = t_13;
int32_t t_14 = f_side_view_planet(v0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v8, t_14, &t_15), 0)) tn_panic(217, 16005464170, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 16005464170, 0, 0);
v9 = t_16;
tn_arr * t_17 = v0->f4;
int64_t t_18 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16005464171, t_18, t_17->len);
float t_19 = ((float *)t_17->p)[t_18];
tn_arr * t_20 = v0->f4;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_21), 0)) tn_panic(217, 16005464171, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16005464171, t_22, t_20->len);
float t_23 = ((float *)t_20->p)[t_22];
tn_arr * t_24 = v0->f4;
int64_t t_25 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16005464171, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
tn_arr * t_27 = v0->f4;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_28), 0)) tn_panic(217, 16005464171, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16005464171, t_29, t_27->len);
float t_30 = ((float *)t_27->p)[t_29];
float t_31 = f_between_view_ground(t_19, t_23, t_26, t_30, (v4 - ((float)v6)), (v5 - ((float)v7)));
return t_31;
}
static inline int64_t f_told_view_marks(S_view_marks2_MarkMesh * v0) {
int32_t t_1 = v0->f2;
int32_t t_2 = v0->f3;
return (((int64_t)((int64_t)t_1)) | ((int64_t)((uint64_t)((int64_t)((int64_t)t_2)) << (32 & 63))));
}
static inline int64_t f__byte_view_marks(float v0) {
int64_t t_1;
uint8_t t_2 = (v0 <= (0.0f));
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(0);
break;
}
default: {
int64_t t_3;
uint8_t t_4 = (v0 >= (1.0f));
switch (t_4) {
case INT64_C(1):
{
t_3 = INT64_C(255);
break;
}
default: {
int32_t t_5 = tn_f2i32(((v0 * (255.0f)) + (0.5f)));
t_3 = ((int64_t)((int64_t)t_5));
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int64_t f_paint_view_marks(S_vec3 v0, float v1) {
float t_1 = v0.f0;
int64_t t_2 = f__byte_view_marks(t_1);
float t_3 = v0.f1;
int64_t t_4 = f__byte_view_marks(t_3);
float t_5 = v0.f2;
int64_t t_6 = f__byte_view_marks(t_5);
int64_t t_7 = f__byte_view_marks(v1);
int64_t t_8 = ((t_2 | ((int64_t)((uint64_t)t_4 << (8 & 63)))) | ((int64_t)((uint64_t)t_6 << (16 & 63)))) | ((int64_t)((uint64_t)t_7 << (24 & 63)));
return t_8;
}
static inline float f_chance_view_marks(int32_t v0, int32_t v1, int32_t v2) {
int32_t t_1 = f__mixed_view_marks(v0, v1, v2);
return (((float)(t_1 & 65535)) / (65535.0f));
}
static inline int32_t f__mixed_view_marks(int32_t v0, int32_t v1, int32_t v2) {
int64_t v3;
int64_t v4;
int64_t t_1 = ((((int64_t)((int64_t)v0)) * INT64_C(73856093)) ^ (((int64_t)((int64_t)v1)) * INT64_C(19349663))) ^ (((int64_t)((int64_t)v2)) * INT64_C(83492791));
v3 = (t_1 & INT64_C(4294967295));
v4 = (((v3 ^ (v3 >> (13 & 63))) * INT64_C(1540483477)) & INT64_C(4294967295));
return ((int32_t)((v4 ^ (v4 >> (15 & 63))) & INT64_C(65535)));
}
static inline void f__put_view_marks(S_view_marks2_MarkMesh * v0, int32_t v1, S_vec3 v2, S_vec3 v3, int64_t v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
float t_3 = v2.f0;
float t_4 = v2.f1;
float t_5 = v2.f2;
float t_6 = v3.f0;
float t_7 = v3.f1;
float t_8 = v3.f2;
if (__builtin_expect((uint32_t)v4 != v4, 0)) tn_panic(17, 16240345134, v4, 5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16240345134, t_2, t_1->len);
((S_view_marks2_MarkPoint *)t_1->p)[t_2] = ((S_view_marks2_MarkPoint){ .f0 = t_3, .f1 = t_4, .f2 = t_5, .f3 = t_6, .f4 = t_7, .f5 = t_8, .f6 = v4 });
}
static void f_triangle_view_marks(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, int64_t v5, int64_t v6, int64_t v7) {
int32_t v8;
int32_t v9;
uint8_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
v8 = t_1;
int32_t t_2 = v0->f3;
v9 = t_2;
S_vec3 t_3 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t_4 = f_shader_sub_vec3_vec3(v3, v1);
S_vec3 t_5 = f_shader_fn_cross_vec3_vec3(t_3, t_4);
float t_6 = f_shader_fn_dot_vec3_vec3(t_5, v4);
v10 = (t_6 >= (0.0f));
tn_ks = ks; tn_ksd = 0;
f__put_view_marks(v0, v8, v1, v4, v5);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_7), 0)) tn_panic(217, 16240345143, 0, 0);
tn_ks = ks; tn_ksd = 0;
f__put_view_marks(v0, t_7, v2, v4, v6);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_8), 0)) tn_panic(217, 16240345144, 0, 0);
tn_ks = ks; tn_ksd = 0;
f__put_view_marks(v0, t_8, v3, v4, v7);
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)v9;
int64_t t_11 = ((int64_t)v8);
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 16240345145, t_11, 5);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16240345145, t_10, t_9->len);
((uint32_t *)t_9->p)[t_10] = t_11;
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_13), 0)) tn_panic(217, 16240345146, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15;
uint8_t t_16 = v10;
switch (t_16) {
case INT64_C(1):
{
t_15 = (((int64_t)v8) + INT64_C(1));
break;
}
default: {
t_15 = (((int64_t)v8) + INT64_C(2));
break;
}
}
if (__builtin_expect((uint32_t)t_15 != t_15, 0)) tn_panic(17, 16240345146, t_15, 5);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16240345146, t_14, t_12->len);
((uint32_t *)t_12->p)[t_14] = t_15;
tn_arr * t_17 = v0->f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_18), 0)) tn_panic(217, 16240345147, 0, 0);
int64_t t_19 = (int64_t)t_18;
int64_t t_20;
uint8_t t_21 = v10;
switch (t_21) {
case INT64_C(1):
{
t_20 = (((int64_t)v8) + INT64_C(2));
break;
}
default: {
t_20 = (((int64_t)v8) + INT64_C(1));
break;
}
}
if (__builtin_expect((uint32_t)t_20 != t_20, 0)) tn_panic(17, 16240345147, t_20, 5);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16240345147, t_19, t_17->len);
((uint32_t *)t_17->p)[t_19] = t_20;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_22), 0)) tn_panic(217, 16240345148, 0, 0);
v0->f2 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_23), 0)) tn_panic(217, 16240345149, 0, 0);
v0->f3 = t_23;
}
static void f_quad4(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, int64_t v6, int64_t v7, int64_t v8, int64_t v9) {
int32_t v10;
int32_t v11;
uint8_t v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
v10 = t_1;
int32_t t_2 = v0->f3;
v11 = t_2;
S_vec3 t_3 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t_4 = f_shader_sub_vec3_vec3(v3, v1);
S_vec3 t_5 = f_shader_fn_cross_vec3_vec3(t_3, t_4);
float t_6 = f_shader_fn_dot_vec3_vec3(t_5, v5);
v12 = (t_6 >= (0.0f));
tn_ks = ks; tn_ksd = 0;
f__put_view_marks(v0, v10, v1, v5, v6);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_7), 0)) tn_panic(217, 16240345157, 0, 0);
tn_ks = ks; tn_ksd = 0;
f__put_view_marks(v0, t_7, v2, v5, v7);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_8), 0)) tn_panic(217, 16240345158, 0, 0);
tn_ks = ks; tn_ksd = 0;
f__put_view_marks(v0, t_8, v3, v5, v8);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_9), 0)) tn_panic(217, 16240345159, 0, 0);
tn_ks = ks; tn_ksd = 0;
f__put_view_marks(v0, t_9, v4, v5, v9);
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)v11;
int64_t t_12 = ((int64_t)v10);
if (__builtin_expect((uint32_t)t_12 != t_12, 0)) tn_panic(17, 16240345160, t_12, 5);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16240345160, t_11, t_10->len);
((uint32_t *)t_10->p)[t_11] = t_12;
tn_arr * t_13 = v0->f1;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_14), 0)) tn_panic(217, 16240345161, 0, 0);
int64_t t_15 = (int64_t)t_14;
int64_t t_16;
uint8_t t_17 = v12;
switch (t_17) {
case INT64_C(1):
{
t_16 = (((int64_t)v10) + INT64_C(1));
break;
}
default: {
t_16 = (((int64_t)v10) + INT64_C(2));
break;
}
}
if (__builtin_expect((uint32_t)t_16 != t_16, 0)) tn_panic(17, 16240345161, t_16, 5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16240345161, t_15, t_13->len);
((uint32_t *)t_13->p)[t_15] = t_16;
tn_arr * t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_19), 0)) tn_panic(217, 16240345162, 0, 0);
int64_t t_20 = (int64_t)t_19;
int64_t t_21;
uint8_t t_22 = v12;
switch (t_22) {
case INT64_C(1):
{
t_21 = (((int64_t)v10) + INT64_C(2));
break;
}
default: {
t_21 = (((int64_t)v10) + INT64_C(1));
break;
}
}
if (__builtin_expect((uint32_t)t_21 != t_21, 0)) tn_panic(17, 16240345162, t_21, 5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16240345162, t_20, t_18->len);
((uint32_t *)t_18->p)[t_20] = t_21;
tn_arr * t_23 = v0->f1;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_24), 0)) tn_panic(217, 16240345163, 0, 0);
int64_t t_25 = (int64_t)t_24;
int64_t t_26 = ((int64_t)v10);
if (__builtin_expect((uint32_t)t_26 != t_26, 0)) tn_panic(17, 16240345163, t_26, 5);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16240345163, t_25, t_23->len);
((uint32_t *)t_23->p)[t_25] = t_26;
tn_arr * t_27 = v0->f1;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v11, 4, &t_28), 0)) tn_panic(217, 16240345164, 0, 0);
int64_t t_29 = (int64_t)t_28;
int64_t t_30;
uint8_t t_31 = v12;
switch (t_31) {
case INT64_C(1):
{
t_30 = (((int64_t)v10) + INT64_C(2));
break;
}
default: {
t_30 = (((int64_t)v10) + INT64_C(3));
break;
}
}
if (__builtin_expect((uint32_t)t_30 != t_30, 0)) tn_panic(17, 16240345164, t_30, 5);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16240345164, t_29, t_27->len);
((uint32_t *)t_27->p)[t_29] = t_30;
tn_arr * t_32 = v0->f1;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_33), 0)) tn_panic(217, 16240345165, 0, 0);
int64_t t_34 = (int64_t)t_33;
int64_t t_35;
uint8_t t_36 = v12;
switch (t_36) {
case INT64_C(1):
{
t_35 = (((int64_t)v10) + INT64_C(3));
break;
}
default: {
t_35 = (((int64_t)v10) + INT64_C(2));
break;
}
}
if (__builtin_expect((uint32_t)t_35 != t_35, 0)) tn_panic(17, 16240345165, t_35, 5);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16240345165, t_34, t_32->len);
((uint32_t *)t_32->p)[t_34] = t_35;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, 4, &t_37), 0)) tn_panic(217, 16240345166, 0, 0);
v0->f2 = t_37;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v11, 6, &t_38), 0)) tn_panic(217, 16240345167, 0, 0);
v0->f3 = t_38;
}
static void f_quad_view_marks(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, S_vec3 v5, int64_t v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_quad4(v0, v1, v2, v3, v4, v5, v6, v6, v6, v6);
}
static inline float f_limit_view_marks(float v0, float v1, float v2) {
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
static inline S_vec3 f_between_view_marks(S_vec3 v0, S_vec3 v1, float v2) {
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
S_vec3 t_2 = f_shader_mul_vec3_float(t_1, v2);
S_vec3 t_3 = f_shader_add_vec3_vec3(v0, t_2);
return t_3;
}
static inline S_vec3 f_unit_view_marks(S_vec3 v0) {
float v1;
float v2;
float t_1 = f_shader_fn_length_vec3(v0);
v1 = t_1;
if ((v1 <= (1e-8f))) {
S_vec3 t_2 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
return t_2;
}
v2 = ((1.0f) / v1);
S_vec3 t_3 = f_shader_mul_vec3_float(v0, v2);
return t_3;
}
static inline int32_t f_side_view_marks(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = 1;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 == 1);
switch (t_4) {
case INT64_C(1):
{
t_3 = (-1);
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
static inline int32_t f_ahead_view_marks(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 == 2);
switch (t_2) {
case INT64_C(1):
{
t_1 = 1;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 == 3);
switch (t_4) {
case INT64_C(1):
{
t_3 = (-1);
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
static inline S_vec3 f__up_view_marks(void) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
return t_1;
}
static inline S_vec3 f__on_view_marks(S_view_marks2_MarkLand * v0, int32_t v1, int32_t v2, float v3, float v4, float v5) {
void * v6;
float v7;
void * t_1 = v0->f2;
v6 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 16240345195, 0, 0);
float t_3 = f_limit_view_marks(v3, (((float)v1) + (0.002f)), (((float)t_2) - (0.002f)));
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_4), 0)) tn_panic(217, 16240345195, 0, 0);
float t_5 = f_limit_view_marks(v4, (((float)v2) + (0.002f)), (((float)t_4) - (0.002f)));
float t_6 = ((float (*)(void *, float, float))*(void **)v6)(v6, t_3, t_5);
v7 = t_6;
S_vec3 t_7 = f_shader_new_vec3_float_float_float(v3, (v7 + v5), v4);
return t_7;
}
static void f__floor_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, int32_t v2, int32_t v3, float v4, float v5, float v6, float v7, float v8, int64_t v9) {
S_vec3 t_1 = f__on_view_marks(v1, v2, v3, v4, v5, v8);
S_vec3 t_2 = f__on_view_marks(v1, v2, v3, v6, v5, v8);
S_vec3 t_3 = f__on_view_marks(v1, v2, v3, v6, v7, v8);
S_vec3 t_4 = f__on_view_marks(v1, v2, v3, v4, v7, v8);
S_vec3 t_5 = f__up_view_marks();
f_quad_view_marks(v0, t_1, t_2, t_3, t_4, t_5, v9);
}
static inline S_vec3 f__room_view_marks(int32_t v0) {
S_vec3 t_1;
int32_t t_2 = (v0 % 8);
switch (t_2) {
case INT64_C(0):
{
S_vec3 t_3 = f_shader_new_vec3_float_float_float((0.62f), (0.32f), (0.22f));
t_1 = t_3;
break;
}
case INT64_C(1):
{
S_vec3 t_4 = f_shader_new_vec3_float_float_float((0.8f), (0.66f), (0.3f));
t_1 = t_4;
break;
}
case INT64_C(2):
{
S_vec3 t_5 = f_shader_new_vec3_float_float_float((0.3f), (0.42f), (0.7f));
t_1 = t_5;
break;
}
case INT64_C(3):
{
S_vec3 t_6 = f_shader_new_vec3_float_float_float((0.55f), (0.3f), (0.55f));
t_1 = t_6;
break;
}
case INT64_C(4):
{
S_vec3 t_7 = f_shader_new_vec3_float_float_float((0.3f), (0.58f), (0.42f));
t_1 = t_7;
break;
}
case INT64_C(5):
{
S_vec3 t_8 = f_shader_new_vec3_float_float_float((0.7f), (0.42f), (0.3f));
t_1 = t_8;
break;
}
case INT64_C(6):
{
S_vec3 t_9 = f_shader_new_vec3_float_float_float((0.42f), (0.42f), (0.48f));
t_1 = t_9;
break;
}
default: {
S_vec3 t_10 = f_shader_new_vec3_float_float_float((0.66f), (0.3f), (0.36f));
t_1 = t_10;
break;
}
}
return t_1;
}
static void f_territory_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkLand * v2, S_view_marks2_LandSeen * v3, S_view_marks2_LandLook v4, tn_arr * v5, tn_arr * v6, S_ivec4 v7) {
int32_t v8;
float v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_vec3 v14;
float v15;
float v16;
int32_t v17;
S_vec3 v18;
float v19;
int32_t v20;
int32_t v21;
int32_t v22;
int32_t t_1 = v2->f0;
v8 = t_1;
float t_2 = v4.f1;
float t_3 = f_limit_view_marks(t_2, (0.02f), (0.5f));
v9 = t_3;
int32_t t_4 = v7.f1;
int32_t t_5 = v7.f3;
int32_t t_6 = t_5;
{
for (v10 = t_4; v10 < t_6; v10++) {
int32_t t_7 = v7.f0;
int32_t t_8 = v7.f2;
int32_t t_9 = t_8;
{
for (v11 = t_7; v11 < t_9; v11++) {
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v10, v8, &t_10), 0)) tn_panic(217, 16240345235, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v11, &t_11), 0)) tn_panic(217, 16240345235, 0, 0);
v12 = t_11;
tn_arr * t_12 = v3->f0;
int64_t t_13 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16240345236, t_13, t_12->len);
int32_t t_14 = ((tn_u8 *)t_12->p)[t_13];
v13 = t_14;
uint8_t t_15 = (v13 == 0);
if (!t_15) {
tn_arr * t_16 = v3->f1;
int64_t t_17 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16240345237, t_17, t_16->len);
int32_t t_18 = ((tn_u8 *)t_16->p)[t_17];
t_15 = (t_18 != 0);
}
if (t_15) {
continue;
}
int64_t t_19 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v5->len, 0)) tn_panic(1, 16240345238, t_19, v5->len);
S_vec3 t_20 = ((S_vec3 *)v5->p)[t_19];
v14 = t_20;
v15 = ((float)v11);
v16 = ((float)v10);
float t_21 = v4.f0;
if ((t_21 > (0.001f))) {
float t_22 = f_chance_view_marks(v11, v10, 21);
S_vec3 t_23 = f_shader_mul_vec3_float(v14, ((0.92f) + ((0.08f) * t_22)));
float t_24 = v4.f0;
int64_t t_25 = f_paint_view_marks(t_23, t_24);
f__floor_view_marks(v0, v2, v11, v10, v15, v16, (v15 + (1.0f)), (v16 + (1.0f)), (0.045f), t_25);
}
tn_arr * t_26 = v3->f2;
int64_t t_27 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16240345244, t_27, t_26->len);
int32_t t_28 = ((int16_t *)t_26->p)[t_27];
v17 = t_28;
if ((v17 >= 0)) {
S_vec3 t_29;
int32_t t_30 = v6->len;
uint8_t t_31 = (v17 < t_30);
if (t_31) {
int64_t t_32 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v6->len, 0)) tn_panic(1, 16240345246, t_32, v6->len);
float t_33 = ((S_vec3 *)v6->p)[t_32].f0;
t_31 = (t_33 >= (0.0f));
}
uint8_t t_34 = t_31;
switch (t_34) {
case INT64_C(1):
{
int64_t t_35 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v6->len, 0)) tn_panic(1, 16240345246, t_35, v6->len);
S_vec3 t_36 = ((S_vec3 *)v6->p)[t_35];
t_29 = t_36;
break;
}
default: {
S_vec3 t_37 = f__room_view_marks(v17);
t_29 = t_37;
break;
}
}
v18 = t_29;
v19 = (0.06f);
float t_38 = f_chance_view_marks(v11, v10, 5);
S_vec3 t_39 = f_shader_mul_vec3_float(v18, ((0.9f) + ((0.1f) * t_38)));
float t_40 = v4.f2;
int64_t t_41 = f_paint_view_marks(t_39, t_40);
f__floor_view_marks(v0, v2, v11, v10, (v15 + v19), (v16 + v19), ((v15 + (1.0f)) - v19), ((v16 + (1.0f)) - v19), (0.045f), t_41);
}
{
for (v20 = 0; v20 < 4; v20++) {
int32_t t_42 = f_side_view_marks(v20);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v11, t_42, &t_43), 0)) tn_panic(217, 16240345251, 0, 0);
v21 = t_43;
int32_t t_44 = f_ahead_view_marks(v20);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v10, t_44, &t_45), 0)) tn_panic(217, 16240345252, 0, 0);
v22 = t_45;
uint8_t t_46 = (v21 < 0);
if (!t_46) {
t_46 = (v22 < 0);
}
uint8_t t_47 = t_46;
if (!t_47) {
t_47 = (v21 >= v8);
}
uint8_t t_48 = t_47;
if (!t_48) {
int32_t t_49 = v2->f1;
t_48 = (v22 >= t_49);
}
uint8_t t_50 = t_48;
if (!t_50) {
tn_arr * t_51 = v3->f0;
int32_t t_52; if (__builtin_expect(__builtin_mul_overflow(v22, v8, &t_52), 0)) tn_panic(217, 16240345253, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, v21, &t_53), 0)) tn_panic(217, 16240345253, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16240345253, t_54, t_51->len);
int32_t t_55 = ((tn_u8 *)t_51->p)[t_54];
t_50 = (t_55 == v13);
}
if (t_50) {
continue;
}
uint8_t t_56 = v4.f4;
f__border_view_marks(v1, v2, v11, v10, v20, v9, v14, t_56);
}

}

}

}

}

}

}
static void f__border_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, int32_t v2, int32_t v3, int32_t v4, float v5, S_vec3 v6, uint8_t v7) {
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
S_vec3 v18;
S_vec3 v19;
S_vec3 v20;
S_vec3 v21;
int64_t v22;
int64_t v23;
v8 = ((float)v2);
v9 = ((float)v3);
float t_1;
uint8_t t_2 = (v4 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = (v8 + (1.0f));
break;
}
default: {
t_1 = v8;
break;
}
}
v10 = t_1;
float t_3;
uint8_t t_4 = (v4 == 2);
switch (t_4) {
case INT64_C(1):
{
t_3 = (v9 + (1.0f));
break;
}
default: {
t_3 = v9;
break;
}
}
v11 = t_3;
float t_5;
uint8_t t_6 = (v4 == 1);
switch (t_6) {
case INT64_C(1):
{
t_5 = v8;
break;
}
default: {
t_5 = (v8 + (1.0f));
break;
}
}
v12 = t_5;
float t_7;
uint8_t t_8 = (v4 == 3);
switch (t_8) {
case INT64_C(1):
{
t_7 = v9;
break;
}
default: {
t_7 = (v9 + (1.0f));
break;
}
}
v13 = t_7;
float t_9;
uint8_t t_10 = (v4 == 0);
switch (t_10) {
case INT64_C(1):
{
t_9 = ((v8 + (1.0f)) - v5);
break;
}
default: {
float t_11;
uint8_t t_12 = (v4 == 1);
switch (t_12) {
case INT64_C(1):
{
t_11 = (v8 + v5);
break;
}
default: {
t_11 = v10;
break;
}
}
t_9 = t_11;
break;
}
}
v14 = t_9;
float t_13;
uint8_t t_14 = (v4 == 2);
switch (t_14) {
case INT64_C(1):
{
t_13 = ((v9 + (1.0f)) - v5);
break;
}
default: {
float t_15;
uint8_t t_16 = (v4 == 3);
switch (t_16) {
case INT64_C(1):
{
t_15 = (v9 + v5);
break;
}
default: {
t_15 = v11;
break;
}
}
t_13 = t_15;
break;
}
}
v15 = t_13;
float t_17;
uint8_t t_18 = (v4 < 2);
switch (t_18) {
case INT64_C(1):
{
t_17 = v14;
break;
}
default: {
t_17 = v12;
break;
}
}
v16 = t_17;
float t_19;
uint8_t t_20 = (v4 < 2);
switch (t_20) {
case INT64_C(1):
{
t_19 = v13;
break;
}
default: {
t_19 = v15;
break;
}
}
v17 = t_19;
S_vec3 t_21 = f__on_view_marks(v1, v2, v3, v10, v11, (0.045f));
v18 = t_21;
S_vec3 t_22 = f__on_view_marks(v1, v2, v3, v12, v13, (0.045f));
v19 = t_22;
S_vec3 t_23 = f__on_view_marks(v1, v2, v3, v14, v15, (0.045f));
v20 = t_23;
S_vec3 t_24 = f__on_view_marks(v1, v2, v3, v16, v17, (0.045f));
v21 = t_24;
S_vec3 t_25 = f_shader_mul_vec3_float(v6, (0.55f));
S_vec3 t_26 = f_shader_new_vec3_float_float_float((0.45f), (0.45f), (0.45f));
S_vec3 t_27 = f_shader_add_vec3_vec3(t_25, t_26);
int64_t t_28 = f_paint_view_marks(t_27, (0.95f));
v22 = t_28;
int64_t t_29 = f_paint_view_marks(v6, (0.0f));
v23 = t_29;
S_vec3 t_30 = f__up_view_marks();
f_quad4(v0, v18, v19, v21, v20, t_30, v22, v22, v23, v23);
if (v7) {
S_vec3 t_31 = f_between_view_marks(v19, v21, (0.18f));
S_vec3 t_32 = f_between_view_marks(v18, v20, (0.18f));
S_vec3 t_33 = f__up_view_marks();
S_vec3 t_34 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
int64_t t_35 = f_paint_view_marks(t_34, (0.55f));
f_quad_view_marks(v0, v18, v19, t_31, t_32, t_33, t_35);
}
}
static inline float f__step_view_marks(float v0, float v1, float v2) {
float v3;
float t_1 = f_limit_view_marks(((v2 - v0) / (v1 - v0)), (0.0f), (1.0f));
v3 = t_1;
return ((v3 * v3) * ((3.0f) - ((2.0f) * v3)));
}
static void f_round_territory(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkLand * v2, tn_arr * v3, S_view_marks2_LandLook v4, S_vec3 v5, S_ivec4 v6) {
int32_t v7;
void * v8;
int32_t v9;
float v10;
S_view_marks2__Soft * v11;
S_vec3 v12;
tn_arr * v13;
tn_arr * v14;
tn_arr * v15;
tn_arr * v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
float v21;
int32_t v22;
int32_t v23;
float v24;
float v25;
int32_t v26;
float v27;
float v28;
float v29;
int32_t v30;
int32_t v31;
int32_t v32;
float v33;
float v34;
float v35;
float v36;
S_vec3 v37;
S_vec3 v38;
S_vec3 v39;
S_vec3 v40;
int32_t t_1 = v2->f0;
v7 = t_1;
void * t_2 = v2->f2;
v8 = t_2;
int32_t t_3;
uint8_t t_4 = v4.f4;
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
t_3 = 4;
break;
}
default: {
t_3 = 2;
break;
}
}
v9 = t_3;
v10 = ((1.0f) / ((float)v9));
int32_t t_6 = v6.f0;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16240345293, 0, 0);
int32_t t_8 = v6.f1;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16240345293, 0, 0);
int32_t t_10 = v6.f2;
int32_t t_11 = v6.f0;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_10, t_11, &t_12), 0)) tn_panic(217, 16240345293, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 2, &t_13), 0)) tn_panic(217, 16240345293, 0, 0);
tn_arr * t_14 = f__softened(v2, v3, v6);
S_view_marks2__Soft * t_15 = tn_alloc(sizeof(S_view_marks2__Soft));
t_15->f0 = t_7;
t_15->f1 = t_9;
t_15->f2 = t_13;
t_15->f3 = t_14;
v11 = t_15;
S_vec3 t_16 = f_shader_mul_vec3_float(v5, (0.5f));
S_vec3 t_17 = f_shader_new_vec3_float_float_float((0.5f), (0.5f), (0.5f));
S_vec3 t_18 = f_shader_add_vec3_vec3(t_16, t_17);
v12 = t_18;
tn_arr * t_19 = tn_del_arr_fill(25, &(float){ (0.0f) }, 4, 5161, 16240345295);
v13 = t_19;
tn_arr * t_20 = tn_del_arr_fill(25, &(float){ (0.0f) }, 4, 5161, 16240345296);
v14 = t_20;
tn_arr * t_21 = tn_del_arr_fill(25, &(int64_t){ INT64_C(0) }, 8, 5162, 16240345297);
v15 = t_21;
tn_arr * t_22 = tn_del_arr_fill(25, &(int64_t){ INT64_C(0) }, 8, 5162, 16240345298);
v16 = t_22;
int32_t t_23 = v6.f1;
int32_t t_24 = v6.f3;
int32_t t_25 = t_24;
{
for (v17 = t_23; v17 < t_25; v17++) {
int32_t t_26 = v6.f0;
int32_t t_27 = v6.f2;
int32_t t_28 = t_27;
{
for (v18 = t_26; v18 < t_28; v18++) {
int32_t t_29 = f__near_view_marks(v2, v3, v18, v17);
v19 = t_29;
if ((v19 == 0)) {
continue;
}
int32_t t_30;
uint8_t t_31 = (v19 == 2);
switch (t_31) {
case INT64_C(1):
{
t_30 = 1;
break;
}
default: {
t_30 = v9;
break;
}
}
v20 = t_30;
float t_32;
uint8_t t_33 = (v19 == 2);
switch (t_33) {
case INT64_C(1):
{
t_32 = (1.0f);
break;
}
default: {
t_32 = v10;
break;
}
}
v21 = t_32;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v20, 1, &t_34), 0)) tn_panic(217, 16240345305, 0, 0);
int32_t t_35 = t_34;
{
for (v22 = 0; v22 < t_35; v22++) {
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v20, 1, &t_36), 0)) tn_panic(217, 16240345306, 0, 0);
int32_t t_37 = t_36;
{
for (v23 = 0; v23 < t_37; v23++) {
v24 = (((float)v18) + (((float)v23) * v21));
v25 = (((float)v17) + (((float)v22) * v21));
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(v22, 5, &t_38), 0)) tn_panic(217, 16240345309, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, v23, &t_39), 0)) tn_panic(217, 16240345309, 0, 0);
v26 = t_39;
int64_t t_40 = (int64_t)v26;
float t_41 = ((float (*)(void *, float, float))*(void **)v8)(v8, v24, v25);
float t_42 = v4.f3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v13->len, 0)) tn_panic(1, 16240345310, t_40, v13->len);
((float *)v13->p)[t_40] = (t_41 + t_42);
if ((v19 == 2)) {
continue;
}
float t_43 = f__share_at(v11, v24, v25);
v27 = t_43;
float t_44 = f__step_view_marks((0.35f), (0.65f), v27);
v28 = t_44;
float t_45 = (v27 - (0.5f));
float t_46 = fabsf(t_45);
float t_47 = f__step_view_marks((0.025f), (0.12f), t_46);
v29 = (((1.0f) - t_47) * (0.8f));
int64_t t_48 = (int64_t)v26;
int64_t t_49;
uint8_t t_50 = ((uint8_t)tn_lt_f32((0.0f), v28));
switch (t_50) {
case INT64_C(1):
{
float t_51 = v4.f0;
int64_t t_52 = f_paint_view_marks(v5, (v28 * t_51));
t_49 = (t_52 | ((int64_t)((uint64_t)INT64_C(1) << (32 & 63))));
break;
}
default: {
float t_53 = v4.f0;
int64_t t_54 = f_paint_view_marks(v5, (v28 * t_53));
t_49 = t_54;
break;
}
}
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v15->len, 0)) tn_panic(1, 16240345315, t_48, v15->len);
((int64_t *)v15->p)[t_48] = t_49;
int64_t t_55 = (int64_t)v26;
int64_t t_56;
uint8_t t_57 = ((uint8_t)tn_lt_f32((0.0f), v29));
switch (t_57) {
case INT64_C(1):
{
int64_t t_58 = f_paint_view_marks(v12, v29);
t_56 = (t_58 | ((int64_t)((uint64_t)INT64_C(1) << (32 & 63))));
break;
}
default: {
int64_t t_59 = f_paint_view_marks(v12, v29);
t_56 = t_59;
break;
}
}
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v16->len, 0)) tn_panic(1, 16240345316, t_55, v16->len);
((int64_t *)v16->p)[t_55] = t_56;
}

}

}

}

int32_t t_60 = v20;
int64_t l_61 = v13->len; void *d_61 = (void *)v13->p;
int64_t l_62 = v15->len; void *d_62 = (void *)v15->p;
int64_t l_63 = v16->len; void *d_63 = (void *)v16->p;
{
for (v30 = 0; v30 < t_60; v30++) {
int32_t t_64 = v20;
{
for (v31 = 0; v31 < t_64; v31++) {
int32_t t_65; if (__builtin_expect(__builtin_mul_overflow(v30, 5, &t_65), 0)) tn_panic(217, 16240345321, 0, 0);
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(t_65, v31, &t_66), 0)) tn_panic(217, 16240345321, 0, 0);
v32 = t_66;
v33 = (((float)v18) + (((float)v31) * v21));
v34 = (((float)v17) + (((float)v30) * v21));
v35 = (((float)v18) + (((float)(v31 + 1)) * v21));
v36 = (((float)v17) + (((float)(v30 + 1)) * v21));
int64_t t_67 = (int64_t)v32;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_61, 0)) tn_panic(1, 16240345326, t_67, l_61);
float t_68 = ((float *)d_61)[t_67];
S_vec3 t_69 = f_shader_new_vec3_float_float_float(v33, t_68, v34);
v37 = t_69;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v32, 1, &t_70), 0)) tn_panic(217, 16240345327, 0, 0);
int64_t t_71 = (int64_t)t_70;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_61, 0)) tn_panic(1, 16240345327, t_71, l_61);
float t_72 = ((float *)d_61)[t_71];
S_vec3 t_73 = f_shader_new_vec3_float_float_float(v35, t_72, v34);
v38 = t_73;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v32, 6, &t_74), 0)) tn_panic(217, 16240345328, 0, 0);
int64_t t_75 = (int64_t)t_74;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_61, 0)) tn_panic(1, 16240345328, t_75, l_61);
float t_76 = ((float *)d_61)[t_75];
S_vec3 t_77 = f_shader_new_vec3_float_float_float(v35, t_76, v36);
v39 = t_77;
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v32, 5, &t_78), 0)) tn_panic(217, 16240345329, 0, 0);
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_61, 0)) tn_panic(1, 16240345329, t_79, l_61);
float t_80 = ((float *)d_61)[t_79];
S_vec3 t_81 = f_shader_new_vec3_float_float_float(v33, t_80, v36);
v40 = t_81;
if ((v19 == 2)) {
S_vec3 t_82 = f__up_view_marks();
float t_83 = v4.f0;
int64_t t_84 = f_paint_view_marks(v5, t_83);
f_quad_view_marks(v0, v37, v38, v39, v40, t_82, t_84);
continue;
}
int64_t t_85 = (int64_t)v32;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_62, 0)) tn_panic(1, 16240345334, t_85, l_62);
int64_t t_86 = ((int64_t *)d_62)[t_85];
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(v32, 1, &t_87), 0)) tn_panic(217, 16240345334, 0, 0);
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_62, 0)) tn_panic(1, 16240345334, t_88, l_62);
int64_t t_89 = ((int64_t *)d_62)[t_88];
int32_t t_90; if (__builtin_expect(__builtin_add_overflow(v32, 6, &t_90), 0)) tn_panic(217, 16240345334, 0, 0);
int64_t t_91 = (int64_t)t_90;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_62, 0)) tn_panic(1, 16240345334, t_91, l_62);
int64_t t_92 = ((int64_t *)d_62)[t_91];
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v32, 5, &t_93), 0)) tn_panic(217, 16240345334, 0, 0);
int64_t t_94 = (int64_t)t_93;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)l_62, 0)) tn_panic(1, 16240345334, t_94, l_62);
int64_t t_95 = ((int64_t *)d_62)[t_94];
f__seen_quad(v0, v37, v38, v39, v40, t_86, t_89, t_92, t_95);
float t_96 = v4.f1;
if (((uint8_t)tn_lt_f32((0.0f), t_96))) {
int64_t t_97 = (int64_t)v32;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_63, 0)) tn_panic(1, 16240345335, t_97, l_63);
int64_t t_98 = ((int64_t *)d_63)[t_97];
int32_t t_99; if (__builtin_expect(__builtin_add_overflow(v32, 1, &t_99), 0)) tn_panic(217, 16240345335, 0, 0);
int64_t t_100 = (int64_t)t_99;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_63, 0)) tn_panic(1, 16240345335, t_100, l_63);
int64_t t_101 = ((int64_t *)d_63)[t_100];
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(v32, 6, &t_102), 0)) tn_panic(217, 16240345335, 0, 0);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_63, 0)) tn_panic(1, 16240345335, t_103, l_63);
int64_t t_104 = ((int64_t *)d_63)[t_103];
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(v32, 5, &t_105), 0)) tn_panic(217, 16240345335, 0, 0);
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_63, 0)) tn_panic(1, 16240345335, t_106, l_63);
int64_t t_107 = ((int64_t *)d_63)[t_106];
f__seen_quad(v1, v37, v38, v39, v40, t_98, t_101, t_104, t_107);
}
}

}

}

}

}

}

}

}

}
static void f__seen_quad(S_view_marks2_MarkMesh * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, int64_t v5, int64_t v6, int64_t v7, int64_t v8) {
int64_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((((((v5 | v6) | v7) | v8) >> (32 & 63)) == INT64_C(0))) {
return;
}
v9 = INT64_C(4294967295);
S_vec3 t_1 = f__up_view_marks();
tn_ks = ks; tn_ksd = 0;
f_quad4(v0, v1, v2, v3, v4, t_1, (v5 & v9), (v6 & v9), (v7 & v9), (v8 & v9));
}
static inline int32_t f__near_view_marks(S_view_marks2_MarkLand * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
uint8_t v5;
float v6;
float v7;
int32_t v8;
int32_t v9;
float v10;
int32_t t_1 = v0->f0;
v4 = t_1;
uint8_t t_2 = (v2 >= 2);
if (t_2) {
t_2 = (v3 >= 2);
}
uint8_t t_3 = t_2;
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_4), 0)) tn_panic(217, 16240345352, 0, 0);
t_3 = (t_4 < v4);
}
uint8_t t_5 = t_3;
if (t_5) {
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_6), 0)) tn_panic(217, 16240345352, 0, 0);
int32_t t_7 = v0->f1;
t_5 = (t_6 < t_7);
}
v5 = t_5;
float t_8;
uint8_t t_9 = v5;
switch (t_9) {
case INT64_C(1):
{
t_8 = (1.0f);
break;
}
default: {
t_8 = (0.0f);
break;
}
}
v6 = t_8;
v7 = (0.0f);
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(v3, 2, &t_10), 0)) tn_panic(217, 16240345355, 0, 0);
int32_t t_11 = 0 > t_10 ? 0 : t_10;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_12), 0)) tn_panic(217, 16240345355, 0, 0);
int32_t t_13 = v0->f1;
int32_t t_14 = t_13 < t_12 ? t_13 : t_12;
int32_t t_15 = t_14;
int64_t l_16 = v1->len; void *d_16 = (void *)v1->p;
{
for (v8 = t_11; v8 < t_15; v8++) {
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v2, 2, &t_17), 0)) tn_panic(217, 16240345356, 0, 0);
int32_t t_18 = 0 > t_17 ? 0 : t_17;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_19), 0)) tn_panic(217, 16240345356, 0, 0);
int32_t t_20 = v4 < t_19 ? v4 : t_19;
int32_t t_21 = t_20;
int64_t t_22 = v8;
int64_t t_23 = v4;
int64_t t_24 = t_22 * t_23;
int64_t t_25 = INT64_C(0) + t_24;
if (__builtin_expect_with_probability(__builtin_expect(t_24 == (int32_t)t_24 && tn_fits_int(t_25, t_18, t_21) && tn_fits(t_25, t_18, t_21, l_16), 1), 1, 1.0)) {
for (v9 = t_18; v9 < t_21; v9++) {
float t_26 = ((float *)d_16)[(((int64_t)v8 * (int64_t)v4) + (int64_t)v9)];
v10 = t_26;
float t_27 = tn_min_f32(v6, v10);
v6 = t_27;
float t_28 = tn_max_f32(v7, v10);
v7 = t_28;
}
} else {
for (v9 = t_18; v9 < t_21; v9++) {
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v8, v4, &t_29), 0)) tn_panic(217, 16240345357, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, v9, &t_30), 0)) tn_panic(217, 16240345357, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_16, 0)) tn_panic(1, 16240345357, t_31, l_16);
float t_32 = ((float *)d_16)[t_31];
v10 = t_32;
float t_33 = tn_min_f32(v6, v10);
v6 = t_33;
float t_34 = tn_max_f32(v7, v10);
v7 = t_34;
}

}

}

}

int32_t t_35;
uint8_t t_36 = (v7 <= (0.0f));
switch (t_36) {
case INT64_C(1):
{
t_35 = 0;
break;
}
default: {
int32_t t_37;
uint8_t t_38 = (v6 >= (1.0f));
switch (t_38) {
case INT64_C(1):
{
t_37 = 2;
break;
}
default: {
t_37 = 1;
break;
}
}
t_35 = t_37;
break;
}
}
return t_35;
}
static tn_arr * f__softened(S_view_marks2_MarkLand * v0, tn_arr * v1, S_ivec4 v2) {
int32_t v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
float v13;
int32_t t_1 = v2.f2;
int32_t t_2 = v2.f0;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 16240345372, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 2, &t_4), 0)) tn_panic(217, 16240345372, 0, 0);
v3 = t_4;
int32_t t_5 = v2.f3;
int32_t t_6 = v2.f1;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 16240345373, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 2, &t_8), 0)) tn_panic(217, 16240345373, 0, 0);
v4 = t_8;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v3, v4, &t_9), 0)) tn_panic(217, 16240345374, 0, 0);
tn_arr * t_10 = tn_del_arr_fill(t_9, &(float){ (0.0f) }, 4, 5161, 16240345374);
v5 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_11), 0)) tn_panic(217, 16240345376, 0, 0);
v6 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_12), 0)) tn_panic(217, 16240345377, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v6, t_12, &t_13), 0)) tn_panic(217, 16240345377, 0, 0);
tn_arr * t_14 = tn_del_arr_fill(t_13, &(float){ (0.0f) }, 4, 5161, 16240345377);
v7 = t_14;
int32_t t_15 = v2.f1;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(t_15, 2, &t_16), 0)) tn_panic(217, 16240345378, 0, 0);
int32_t t_17 = 0 > t_16 ? 0 : t_16;
int32_t t_18 = v2.f3;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 2, &t_19), 0)) tn_panic(217, 16240345378, 0, 0);
int32_t t_20 = v0->f1;
int32_t t_21 = t_20 < t_19 ? t_20 : t_19;
int32_t t_22 = t_21;
int64_t l_23 = v7->len; void *d_23 = (void *)v7->p;
int64_t l_24 = v1->len; void *d_24 = (void *)v1->p;
{
for (v8 = t_17; v8 < t_22; v8++) {
int32_t t_25 = v2.f0;
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(t_25, 2, &t_26), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_27 = 0 > t_26 ? 0 : t_26;
int32_t t_28 = v2.f2;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, 2, &t_29), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_30 = v0->f0;
int32_t t_31 = t_30 < t_29 ? t_30 : t_29;
int32_t t_32 = t_31;
{
for (v9 = t_27; v9 < t_32; v9++) {
int32_t t_33 = v2.f1;
int32_t t_34; if (__builtin_expect(__builtin_sub_overflow(v8, t_33, &t_34), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 2, &t_35), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(t_35, v6, &t_36), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, v9, &t_37), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_38 = v2.f0;
int32_t t_39; if (__builtin_expect(__builtin_sub_overflow(t_37, t_38, &t_39), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, 2, &t_40), 0)) tn_panic(217, 16240345379, 0, 0);
int64_t t_41 = (int64_t)t_40;
int32_t t_42 = v0->f0;
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(v8, t_42, &t_43), 0)) tn_panic(217, 16240345379, 0, 0);
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(t_43, v9, &t_44), 0)) tn_panic(217, 16240345379, 0, 0);
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_24, 0)) tn_panic(1, 16240345379, t_45, l_24);
float t_46 = ((float *)d_24)[t_45];
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_23, 0)) tn_panic(1, 16240345379, t_41, l_23);
((float *)d_23)[t_41] = t_46;
}

}

}

}

int32_t t_47 = v4;
int64_t l_48 = v7->len; void *d_48 = (void *)v7->p;
int64_t l_49 = v5->len; void *d_49 = (void *)v5->p;
{
for (v10 = 0; v10 < t_47; v10++) {
int32_t t_50 = v3;
int64_t t_51 = v10;
int64_t t_52 = v3;
int64_t t_53 = t_51 * t_52;
int64_t t_54 = INT64_C(0) + t_53;
if (__builtin_expect_with_probability(__builtin_expect(t_53 == (int32_t)t_53 && tn_fits_int(t_54, 0, t_50) && tn_fits(t_54, 0, t_50, l_49), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_50; v11++) {
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow((v10 + 1), v6, &t_55), 0)) tn_panic(217, 16240345383, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v11, &t_56), 0)) tn_panic(217, 16240345383, 0, 0);
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(t_56, 1, &t_57), 0)) tn_panic(217, 16240345383, 0, 0);
v12 = t_57;
int32_t t_58; if (__builtin_expect(__builtin_sub_overflow(v12, v6, &t_58), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_59; if (__builtin_expect(__builtin_sub_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_60, l_48);
float t_61 = ((float *)d_48)[t_60];
int32_t t_62; if (__builtin_expect(__builtin_sub_overflow(v12, v6, &t_62), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_63 = (int64_t)t_62;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_63, l_48);
float t_64 = ((float *)d_48)[t_63];
int32_t t_65; if (__builtin_expect(__builtin_sub_overflow(v12, v6, &t_65), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(t_65, 1, &t_66), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_67, l_48);
float t_68 = ((float *)d_48)[t_67];
int64_t t_69 = ((int64_t)v12 - (int64_t)1);
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_69, l_48);
float t_70 = ((float *)d_48)[t_69];
int64_t t_71 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_71, l_48);
float t_72 = ((float *)d_48)[t_71];
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_73), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_74 = (int64_t)t_73;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_74, l_48);
float t_75 = ((float *)d_48)[t_74];
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v12, v6, &t_76), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_77; if (__builtin_expect(__builtin_sub_overflow(t_76, 1, &t_77), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_78, l_48);
float t_79 = ((float *)d_48)[t_78];
float t_80 = (((((t_61 + (t_64 * (2.0f))) + t_68) + (t_70 * (2.0f))) + (t_72 * (4.0f))) + (t_75 * (2.0f))) + t_79;
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v12, v6, &t_81), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_82, l_48);
float t_83 = ((float *)d_48)[t_82];
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v12, v6, &t_84), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(t_84, 1, &t_85), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_86 = (int64_t)t_85;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_86, l_48);
float t_87 = ((float *)d_48)[t_86];
v13 = ((t_80 + (t_83 * (2.0f))) + t_87);
int64_t t_88 = (((int64_t)v10 * (int64_t)v3) + (int64_t)v11);
int64_t t_89 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345385, t_89, l_48);
float t_90 = ((float *)d_48)[t_89];
((float *)d_49)[t_88] = ((t_90 * (0.5f)) + (v13 * (0.03125f)));
}
} else {
for (v11 = 0; v11 < t_50; v11++) {
int32_t t_91; if (__builtin_expect(__builtin_mul_overflow((v10 + 1), v6, &t_91), 0)) tn_panic(217, 16240345383, 0, 0);
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(t_91, v11, &t_92), 0)) tn_panic(217, 16240345383, 0, 0);
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(t_92, 1, &t_93), 0)) tn_panic(217, 16240345383, 0, 0);
v12 = t_93;
int32_t t_94; if (__builtin_expect(__builtin_sub_overflow(v12, v6, &t_94), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_95; if (__builtin_expect(__builtin_sub_overflow(t_94, 1, &t_95), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_96 = (int64_t)t_95;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_96, l_48);
float t_97 = ((float *)d_48)[t_96];
int32_t t_98; if (__builtin_expect(__builtin_sub_overflow(v12, v6, &t_98), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_99 = (int64_t)t_98;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_99, l_48);
float t_100 = ((float *)d_48)[t_99];
int32_t t_101; if (__builtin_expect(__builtin_sub_overflow(v12, v6, &t_101), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(t_101, 1, &t_102), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_103, l_48);
float t_104 = ((float *)d_48)[t_103];
int64_t t_105 = ((int64_t)v12 - (int64_t)1);
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_105, l_48);
float t_106 = ((float *)d_48)[t_105];
int64_t t_107 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_107, l_48);
float t_108 = ((float *)d_48)[t_107];
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_109), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_110 = (int64_t)t_109;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_110, l_48);
float t_111 = ((float *)d_48)[t_110];
int32_t t_112; if (__builtin_expect(__builtin_add_overflow(v12, v6, &t_112), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_113; if (__builtin_expect(__builtin_sub_overflow(t_112, 1, &t_113), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_114 = (int64_t)t_113;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_114, l_48);
float t_115 = ((float *)d_48)[t_114];
float t_116 = (((((t_97 + (t_100 * (2.0f))) + t_104) + (t_106 * (2.0f))) + (t_108 * (4.0f))) + (t_111 * (2.0f))) + t_115;
int32_t t_117; if (__builtin_expect(__builtin_add_overflow(v12, v6, &t_117), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_118 = (int64_t)t_117;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_118, l_48);
float t_119 = ((float *)d_48)[t_118];
int32_t t_120; if (__builtin_expect(__builtin_add_overflow(v12, v6, &t_120), 0)) tn_panic(217, 16240345384, 0, 0);
int32_t t_121; if (__builtin_expect(__builtin_add_overflow(t_120, 1, &t_121), 0)) tn_panic(217, 16240345384, 0, 0);
int64_t t_122 = (int64_t)t_121;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345384, t_122, l_48);
float t_123 = ((float *)d_48)[t_122];
v13 = ((t_116 + (t_119 * (2.0f))) + t_123);
int32_t t_124; if (__builtin_expect(__builtin_mul_overflow(v10, v3, &t_124), 0)) tn_panic(217, 16240345385, 0, 0);
int32_t t_125; if (__builtin_expect(__builtin_add_overflow(t_124, v11, &t_125), 0)) tn_panic(217, 16240345385, 0, 0);
int64_t t_126 = (int64_t)t_125;
int64_t t_127 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)l_48, 0)) tn_panic(1, 16240345385, t_127, l_48);
float t_128 = ((float *)d_48)[t_127];
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)l_49, 0)) tn_panic(1, 16240345385, t_126, l_49);
((float *)d_49)[t_126] = ((t_128 * (0.5f)) + (v13 * (0.03125f)));
}

}

}

}

return v5;
}
static inline float f__share_at(S_view_marks2__Soft * v0, float v1, float v2) {
float v3;
float v4;
int32_t v5;
int32_t v6;
float v7;
float v8;
int32_t v9;
tn_arr * v10;
int32_t t_1 = v0->f0;
v3 = ((v1 - (0.5f)) - ((float)t_1));
int32_t t_2 = v0->f1;
v4 = ((v2 - (0.5f)) - ((float)t_2));
int32_t t_3 = tn_f2i32(v3);
v5 = t_3;
int32_t t_4 = tn_f2i32(v4);
v6 = t_4;
v7 = (v3 - ((float)v5));
v8 = (v4 - ((float)v6));
int32_t t_5 = v0->f2;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v6, t_5, &t_6), 0)) tn_panic(217, 16240345398, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v5, &t_7), 0)) tn_panic(217, 16240345398, 0, 0);
v9 = t_7;
tn_arr * t_8 = v0->f3;
v10 = t_8;
int64_t t_9 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v10->len, 0)) tn_panic(1, 16240345401, t_9, v10->len);
float t_10 = ((float *)v10->p)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_11), 0)) tn_panic(217, 16240345401, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v10->len, 0)) tn_panic(1, 16240345401, t_12, v10->len);
float t_13 = ((float *)v10->p)[t_12];
int32_t t_14 = v0->f2;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v9, t_14, &t_15), 0)) tn_panic(217, 16240345401, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v10->len, 0)) tn_panic(1, 16240345401, t_16, v10->len);
float t_17 = ((float *)v10->p)[t_16];
int32_t t_18 = v0->f2;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v9, t_18, &t_19), 0)) tn_panic(217, 16240345401, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 16240345401, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v10->len, 0)) tn_panic(1, 16240345401, t_21, v10->len);
float t_22 = ((float *)v10->p)[t_21];
return ((((t_10 * ((1.0f) - v7)) + (t_13 * v7)) * ((1.0f) - v8)) + (((t_17 * ((1.0f) - v7)) + (t_22 * v7)) * v8));
}
static inline float f__top_view_marks(S_view_marks2_Rocks * v0, int32_t v1, int32_t v2) {
void * v3;
S_view_marks2_MarkLand * t_1 = v0->f0;
void * t_2 = t_1->f2;
v3 = t_2;
float t_3 = ((float (*)(void *, float, float))*(void **)v3)(v3, (((float)v1) + (0.5f)), (((float)v2) + (0.5f)));
float t_4 = v0->f5;
return (t_3 + t_4);
}
static inline S_vec3 f_tone(S_view_marks2_RockLook v0, int32_t v1, int32_t v2, uint8_t v3) {
S_vec3 v4;
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
float t_5 = f_chance_view_marks(v1, v2, 1);
S_vec3 t_6 = f_shader_mul_vec3_float(t_4, ((0.97f) + ((0.06f) * t_5)));
v4 = t_6;
S_vec3 t_7;
int32_t t_8 = v0.f6;
uint8_t t_9 = (t_8 != 0);
if (t_9) {
t_9 = (!v3);
}
uint8_t t_10 = t_9;
switch (t_10) {
case INT64_C(1):
{
S_vec3 t_11 = f_vein(v0);
S_vec3 t_12 = f_between_view_marks(v4, t_11, (0.35f));
t_7 = t_12;
break;
}
default: {
t_7 = v4;
break;
}
}
return t_7;
}
static inline S_vec3 f_vein(S_view_marks2_RockLook v0) {
float t_1 = v0.f3;
float t_2 = v0.f4;
float t_3 = v0.f5;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
return t_4;
}
static inline int64_t f_corner_tone(S_view_marks2_RockLook v0, S_vec3 v1, int32_t v2, int32_t v3) {
S_vec3 v4;
float t_1 = f_chance_view_marks(v2, v3, 3);
S_vec3 t_2 = f_shader_mul_vec3_float(v1, ((0.9f) + ((0.16f) * t_1)));
v4 = t_2;
S_vec3 t_3;
int32_t t_4 = v0.f6;
uint8_t t_5 = (t_4 != 0);
switch (t_5) {
case INT64_C(1):
{
S_vec3 t_6 = f_vein(v0);
S_vec3 t_7 = f_shader_mul_vec3_float(t_6, (0.8f));
float t_8 = f_chance_view_marks(v2, v3, 13);
S_vec3 t_9 = f_between_view_marks(v4, t_7, ((0.18f) + ((0.22f) * t_8)));
t_3 = t_9;
break;
}
default: {
t_3 = v4;
break;
}
}
int64_t t_10 = f_paint_view_marks(t_3, (1.0f));
return t_10;
}
static void f_dig_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkMesh * v2, S_view_marks2_Rocks * v3, S_ivec4 v4) {
int32_t v5;
float v6;
int32_t v7;
int32_t v8;
int32_t v9;
S_view_marks2_RockLook v10;
float v11;
int32_t v12;
S_vec3 v13;
int32_t v14;
float v15;
float v16;
float v17;
float v18;
int32_t v19;
int32_t v20;
int32_t v21;
S_view_marks2_MarkMesh * v22;
S_view_marks2_MarkMesh * v23;
S_view_marks2_Rocks * v24;
S_view_marks2_RockLook v25;
int32_t v26;
int32_t v27;
int32_t v28;
S_vec4 v29;
float v30;
float v31;
S_vec3 v32;
int32_t v33;
S_vec3 v34;
float v35;
float v36;
float v37;
float v38;
float v39;
S_vec3 v40;
S_vec3 v41;
float v42;
float v43;
float v44;
float v45;
S_vec3 v46;
S_vec3 v47;
void * v48;
float v49;
int64_t v50;
int64_t v51;
S_vec3 v52;
int64_t v53;
int32_t v54;
float v55;
float v56;
float v57;
S_vec3 v58;
S_vec3 v59;
int32_t v60;
float v61;
float v62;
float v63;
S_vec3 v64;
S_vec3 v65;
S_view_marks2_MarkLand * t_1 = v3->f0;
int32_t t_2 = t_1->f0;
v5 = t_2;
float t_3;
uint8_t t_4 = v3->f6;
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
t_3 = (0.09f);
break;
}
default: {
t_3 = (0.0f);
break;
}
}
v6 = t_3;
int32_t t_6 = v4.f1;
int32_t t_7 = v4.f3;
int32_t t_8 = t_7;
{
for (v7 = t_6; v7 < t_8; v7++) {
int32_t t_9 = v4.f0;
int32_t t_10 = v4.f2;
int32_t t_11 = t_10;
{
for (v8 = t_9; v8 < t_11; v8++) {
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v7, v5, &t_12), 0)) tn_panic(217, 16240345446, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v8, &t_13), 0)) tn_panic(217, 16240345446, 0, 0);
v9 = t_13;
tn_arr * t_14 = v3->f2;
int64_t t_15 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16240345447, t_15, t_14->len);
int32_t t_16 = ((tn_u8 *)t_14->p)[t_15];
if ((t_16 == 0)) {
continue;
}
tn_arr * t_17 = v3->f1;
tn_arr * t_18 = v3->f2;
int64_t t_19 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16240345448, t_19, t_18->len);
int32_t t_20 = ((tn_u8 *)t_18->p)[t_19];
tn_arr * t_21 = v3->f1;
int32_t t_22 = t_21->len;
int32_t t_23 = t_22 < t_20 ? t_22 : t_20;
int64_t t_24 = ((int64_t)t_23 - (int64_t)1);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16240345448, t_24, t_17->len);
S_view_marks2_RockLook t_25 = ((S_view_marks2_RockLook *)t_17->p)[t_24];
v10 = t_25;
float t_26 = f__top_view_marks(v3, v8, v7);
v11 = t_26;
tn_arr * t_27 = v3->f3;
int64_t t_28 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16240345450, t_28, t_27->len);
int32_t t_29 = ((tn_u8 *)t_27->p)[t_28];
v12 = t_29;
S_vec3 t_30;
uint8_t t_31 = (v12 != 0);
switch (t_31) {
case INT64_C(1):
{
uint8_t t_32 = v3->f6;
S_vec3 t_33 = f_tone(v10, v8, v7, t_32);
tn_arr * t_34 = v3->f4;
int64_t t_35 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16240345451, t_35, t_34->len);
S_vec3 t_36 = ((S_vec3 *)t_34->p)[t_35];
S_vec3 t_37 = f_between_view_marks(t_33, t_36, (0.3f));
t_30 = t_37;
break;
}
default: {
uint8_t t_38 = v3->f6;
S_vec3 t_39 = f_tone(v10, v8, v7, t_38);
t_30 = t_39;
break;
}
}
v13 = t_30;
int32_t t_40 = f__open_sides(v3, v8, v7);
v14 = t_40;
float t_41;
uint8_t t_42 = ((v14 & 2) != 0);
switch (t_42) {
case INT64_C(1):
{
t_41 = v6;
break;
}
default: {
t_41 = (0.0f);
break;
}
}
v15 = (((float)v8) + t_41);
float t_43;
uint8_t t_44 = ((v14 & 1) != 0);
switch (t_44) {
case INT64_C(1):
{
t_43 = v6;
break;
}
default: {
t_43 = (0.0f);
break;
}
}
v16 = (((float)(v8 + 1)) - t_43);
float t_45;
uint8_t t_46 = ((v14 & 8) != 0);
switch (t_46) {
case INT64_C(1):
{
t_45 = v6;
break;
}
default: {
t_45 = (0.0f);
break;
}
}
v17 = (((float)v7) + t_45);
float t_47;
uint8_t t_48 = ((v14 & 4) != 0);
switch (t_48) {
case INT64_C(1):
{
t_47 = v6;
break;
}
default: {
t_47 = (0.0f);
break;
}
}
v18 = (((float)(v7 + 1)) - t_47);
S_vec3 t_49 = f_shader_new_vec3_float_float_float(v15, v11, v17);
S_vec3 t_50 = f_shader_new_vec3_float_float_float(v16, v11, v17);
S_vec3 t_51 = f_shader_new_vec3_float_float_float(v16, v11, v18);
S_vec3 t_52 = f_shader_new_vec3_float_float_float(v15, v11, v18);
S_vec3 t_53 = f__up_view_marks();
int64_t t_54 = f_corner_tone(v10, v13, v8, v7);
int64_t t_55 = f_corner_tone(v10, v13, (v8 + 1), v7);
int64_t t_56 = f_corner_tone(v10, v13, (v8 + 1), (v7 + 1));
int64_t t_57 = f_corner_tone(v10, v13, v8, (v7 + 1));
f_quad4(v0, t_49, t_50, t_51, t_52, t_53, t_54, t_55, t_56, t_57);
{
for (v19 = 0; v19 < 4; v19++) {
if ((((v14 >> (v19 & 31)) & 1) != 0)) {
v25 = v10;
S_vec4 t_58 = f_shader_new_vec4_float_float_float_float(v15, v17, v16, v18);
v29 = t_58;
v32 = v13;
int32_t t_59 = f_side_view_marks(v19);
int32_t t_60 = f_ahead_view_marks(v19);
S_vec3 t_61 = f_shader_new_vec3_float_float_float(((float)t_59), (0.0f), ((float)t_60));
v34 = t_61;
v35 = (v11 - (v6 * (0.9f)));
float t_62;
uint8_t t_63 = (v19 == 0);
switch (t_63) {
case INT64_C(1):
{
t_62 = ((float)(v8 + 1));
break;
}
default: {
t_62 = ((float)v8);
break;
}
}
v36 = t_62;
float t_64;
uint8_t t_65 = (v19 == 2);
switch (t_65) {
case INT64_C(1):
{
t_64 = ((float)(v7 + 1));
break;
}
default: {
t_64 = ((float)v7);
break;
}
}
v37 = t_64;
float t_66;
uint8_t t_67 = (v19 == 1);
switch (t_67) {
case INT64_C(1):
{
t_66 = ((float)v8);
break;
}
default: {
t_66 = ((float)(v8 + 1));
break;
}
}
v38 = t_66;
float t_68;
uint8_t t_69 = (v19 == 3);
switch (t_69) {
case INT64_C(1):
{
t_68 = ((float)v7);
break;
}
default: {
t_68 = ((float)(v7 + 1));
break;
}
}
v39 = t_68;
S_vec3 t_70 = f_shader_new_vec3_float_float_float(v36, v35, v37);
v40 = t_70;
S_vec3 t_71 = f_shader_new_vec3_float_float_float(v38, v35, v39);
v41 = t_71;
if (((uint8_t)tn_lt_f32((0.0f), v6))) {
float t_72;
uint8_t t_73 = (v19 == 0);
switch (t_73) {
case INT64_C(1):
{
float t_74 = v29.f2;
t_72 = t_74;
break;
}
default: {
float t_75 = v29.f0;
t_72 = t_75;
break;
}
}
v42 = t_72;
float t_76;
uint8_t t_77 = (v19 == 2);
switch (t_77) {
case INT64_C(1):
{
float t_78 = v29.f3;
t_76 = t_78;
break;
}
default: {
float t_79 = v29.f1;
t_76 = t_79;
break;
}
}
v43 = t_76;
float t_80;
uint8_t t_81 = (v19 == 1);
switch (t_81) {
case INT64_C(1):
{
float t_82 = v29.f0;
t_80 = t_82;
break;
}
default: {
float t_83 = v29.f2;
t_80 = t_83;
break;
}
}
v44 = t_80;
float t_84;
uint8_t t_85 = (v19 == 3);
switch (t_85) {
case INT64_C(1):
{
float t_86 = v29.f1;
t_84 = t_86;
break;
}
default: {
float t_87 = v29.f3;
t_84 = t_87;
break;
}
}
v45 = t_84;
S_vec3 t_88 = f_shader_new_vec3_float_float_float(v42, v11, v43);
v46 = t_88;
S_vec3 t_89 = f_shader_new_vec3_float_float_float(v44, v11, v45);
v47 = t_89;
S_vec3 t_90 = f__up_view_marks();
S_vec3 t_91 = f_shader_add_vec3_vec3(v34, t_90);
S_vec3 t_92 = f_unit_view_marks(t_91);
S_vec3 t_93 = f_shader_mul_vec3_float(v32, (0.92f));
int64_t t_94 = f_paint_view_marks(t_93, (1.0f));
f_quad_view_marks(v0, v40, v41, v47, v46, t_92, t_94);
}
S_view_marks2_MarkLand * t_95 = v3->f0;
void * t_96 = t_95->f2;
v48 = t_96;
float t_97 = v34.f0;
float t_98 = v34.f2;
float t_99 = ((float (*)(void *, float, float))*(void **)v48)(v48, (((v36 + v38) * (0.5f)) + (t_97 * (0.3f))), (((v37 + v39) * (0.5f)) + (t_98 * (0.3f))));
v49 = (t_99 - (0.05f));
S_vec3 t_100 = f_shader_mul_vec3_float(v32, (0.72f));
int64_t t_101 = f_paint_view_marks(t_100, (1.0f));
v50 = t_101;
S_vec3 t_102 = f_shader_mul_vec3_float(v32, (0.5f));
int64_t t_103 = f_paint_view_marks(t_102, (1.0f));
v51 = t_103;
S_vec3 t_104 = f_shader_new_vec3_float_float_float(v38, v49, v39);
S_vec3 t_105 = f_shader_new_vec3_float_float_float(v36, v49, v37);
f_quad4(v0, v40, v41, t_104, t_105, v34, v50, v50, v51, v51);
S_vec3 t_106 = f_shader_new_vec3_float_float_float((v38 - v36), (0.0f), (v39 - v37));
v52 = t_106;
if ((v12 != 0)) {
tn_arr * t_107 = v3->f4;
int64_t t_108 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)t_107->len, 0)) tn_panic(1, 16240345512, t_108, t_107->len);
S_vec3 t_109 = ((S_vec3 *)t_107->p)[t_108];
S_vec3 t_110 = f_shader_mul_vec3_float(t_109, (0.9f));
int64_t t_111 = f_paint_view_marks(t_110, (1.0f));
v53 = t_111;
int32_t t_112;
uint8_t t_113 = v3->f6;
uint8_t t_114 = t_113;
switch (t_114) {
case INT64_C(1):
{
t_112 = 2;
break;
}
default: {
t_112 = 1;
break;
}
}
int32_t t_115 = t_112;
{
for (v54 = 0; v54 < t_115; v54++) {
v55 = ((v49 + (0.18f)) + (((0.34f) * ((float)v54)) * ((v35 - v49) - (0.3f))));
float t_116;
uint8_t t_117 = (v54 == 0);
switch (t_117) {
case INT64_C(1):
{
t_116 = (0.0f);
break;
}
default: {
t_116 = (0.1f);
break;
}
}
v56 = t_116;
float t_118;
uint8_t t_119 = (v54 == 0);
switch (t_119) {
case INT64_C(1):
{
t_118 = (1.0f);
break;
}
default: {
t_118 = (0.9f);
break;
}
}
v57 = t_118;
S_vec3 t_120 = f_shader_mul_vec3_float(v52, v56);
S_vec3 t_121 = f_shader_add_vec3_vec3(v40, t_120);
S_vec3 t_122 = f_shader_mul_vec3_float(v34, (0.012f));
S_vec3 t_123 = f_shader_add_vec3_vec3(t_121, t_122);
v58 = t_123;
S_vec3 t_124 = f_shader_mul_vec3_float(v52, v57);
S_vec3 t_125 = f_shader_add_vec3_vec3(v40, t_124);
S_vec3 t_126 = f_shader_mul_vec3_float(v34, (0.012f));
S_vec3 t_127 = f_shader_add_vec3_vec3(t_125, t_126);
v59 = t_127;
float t_128 = v58.f0;
float t_129 = v58.f2;
S_vec3 t_130 = f_shader_new_vec3_float_float_float(t_128, v55, t_129);
float t_131 = v59.f0;
float t_132 = v59.f2;
S_vec3 t_133 = f_shader_new_vec3_float_float_float(t_131, v55, t_132);
float t_134 = v59.f0;
float t_135 = v59.f2;
S_vec3 t_136 = f_shader_new_vec3_float_float_float(t_134, (v55 + (0.1f)), t_135);
float t_137 = v58.f0;
float t_138 = v58.f2;
S_vec3 t_139 = f_shader_new_vec3_float_float_float(t_137, (v55 + (0.1f)), t_138);
f_quad_view_marks(v1, t_130, t_133, t_136, t_139, v34, v53);
}

}

}
int32_t t_140 = v25.f6;
uint8_t t_141 = (t_140 != 1);
if (!t_141) {
uint8_t t_142 = v3->f6;
t_141 = (!t_142);
}
if (t_141) {
} else {
{
for (v60 = 0; v60 < 2; v60++) {
int32_t t_143; if (__builtin_expect(__builtin_mul_overflow(v8, 4, &t_143), 0)) tn_panic(217, 16240345524, 0, 0);
int32_t t_144; if (__builtin_expect(__builtin_add_overflow(t_143, v19, &t_144), 0)) tn_panic(217, 16240345524, 0, 0);
float t_145 = f_chance_view_marks(t_144, v7, (31 + v60));
v61 = ((0.2f) + ((0.6f) * t_145));
int32_t t_146; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_146), 0)) tn_panic(217, 16240345525, 0, 0);
int32_t t_147; if (__builtin_expect(__builtin_add_overflow(t_146, v19, &t_147), 0)) tn_panic(217, 16240345525, 0, 0);
float t_148 = f_chance_view_marks(v8, t_147, (41 + v60));
v62 = ((0.12f) + ((0.15f) * t_148));
int32_t t_149; if (__builtin_expect(__builtin_add_overflow(v8, v19, &t_149), 0)) tn_panic(217, 16240345526, 0, 0);
float t_150 = f_chance_view_marks(t_149, v7, (51 + v60));
v63 = ((v49 + (0.1f)) + (((v35 - v49) - (0.3f)) * t_150));
S_vec3 t_151 = f_shader_mul_vec3_float(v52, v61);
S_vec3 t_152 = f_shader_add_vec3_vec3(v40, t_151);
S_vec3 t_153 = f_shader_mul_vec3_float(v34, (0.012f));
S_vec3 t_154 = f_shader_add_vec3_vec3(t_152, t_153);
v64 = t_154;
S_vec3 t_155 = f_shader_mul_vec3_float(v52, (0.09f));
v65 = t_155;
float t_156 = v64.f0;
float t_157 = v65.f0;
float t_158 = v64.f2;
float t_159 = v65.f2;
S_vec3 t_160 = f_shader_new_vec3_float_float_float((t_156 - t_157), v63, (t_158 - t_159));
float t_161 = v64.f0;
float t_162 = v65.f0;
float t_163 = v64.f2;
float t_164 = v65.f2;
S_vec3 t_165 = f_shader_new_vec3_float_float_float((t_161 + t_162), (v63 + (v62 * (0.4f))), (t_163 + t_164));
float t_166 = v64.f0;
float t_167 = v65.f0;
float t_168 = v64.f2;
float t_169 = v65.f2;
S_vec3 t_170 = f_shader_new_vec3_float_float_float((t_166 + t_167), (v63 + v62), (t_168 + t_169));
float t_171 = v64.f0;
float t_172 = v65.f0;
float t_173 = v64.f2;
float t_174 = v65.f2;
S_vec3 t_175 = f_shader_new_vec3_float_float_float((t_171 - t_172), (v63 + (v62 * (0.6f))), (t_173 - t_174));
S_vec3 t_176 = f_vein(v25);
int64_t t_177 = f_paint_view_marks(t_176, (1.0f));
f_quad_view_marks(v1, t_160, t_165, t_170, t_175, v34, t_177);
}

}

}
}
}

}

uint8_t t_178 = v3->f6;
uint8_t t_179 = (!t_178);
if (!t_179) {
int32_t t_180 = v10.f6;
t_179 = (t_180 == 0);
}
if (t_179) {
continue;
}
int32_t t_181 = v10.f6;
if ((t_181 == 1)) {
{
for (v20 = 0; v20 < 4; v20++) {
S_vec4 t_182 = f_shader_new_vec4_float_float_float_float(v15, v17, v16, v18);
f__nugget(v1, v10, v8, v7, v20, t_182, v11);
}

}

} else {
{
for (v21 = 0; v21 < 3; v21++) {
S_vec4 t_183 = f_shader_new_vec4_float_float_float_float(v15, v17, v16, v18);
f__gem(v2, v10, v8, v7, v21, t_183, v11);
}

}

}
}

}

}

}

}
static inline int32_t f__open_sides(S_view_marks2_Rocks * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
v3 = 0;
{
for (v4 = 0; v4 < 4; v4++) {
int32_t t_1 = f_side_view_marks(v4);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 16240345478, 0, 0);
v5 = t_2;
int32_t t_3 = f_ahead_view_marks(v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, t_3, &t_4), 0)) tn_panic(217, 16240345479, 0, 0);
v6 = t_4;
uint8_t t_5 = (v5 >= 0);
if (t_5) {
t_5 = (v6 >= 0);
}
uint8_t t_6 = t_5;
if (t_6) {
S_view_marks2_MarkLand * t_7 = v0->f0;
int32_t t_8 = t_7->f0;
t_6 = (v5 < t_8);
}
uint8_t t_9 = t_6;
if (t_9) {
S_view_marks2_MarkLand * t_10 = v0->f0;
int32_t t_11 = t_10->f1;
t_9 = (v6 < t_11);
}
uint8_t t_12 = t_9;
if (t_12) {
tn_arr * t_13 = v0->f2;
S_view_marks2_MarkLand * t_14 = v0->f0;
int32_t t_15 = t_14->f0;
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v6, t_15, &t_16), 0)) tn_panic(217, 16240345480, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v5, &t_17), 0)) tn_panic(217, 16240345480, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16240345480, t_18, t_13->len);
int32_t t_19 = ((tn_u8 *)t_13->p)[t_18];
t_12 = (t_19 == 0);
}
if (t_12) {
v3 = (v3 | ((int32_t)((uint32_t)1 << (v4 & 31))));
}
}

}

return v3;
}
static inline S_vec3 f__around_view_marks(S_vec3 v0, float v1, float v2, int32_t v3) {
float v4;
float v5;
v4 = (f_cosf_math((v2 + (((float)v3) * (1.5708f)))));
v5 = (f_sinf_math((v2 + (((float)v3) * (1.5708f)))));
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
S_vec3 t_4 = f_shader_new_vec3_float_float_float((t_1 + (v4 * v1)), t_2, (t_3 + (v5 * v1)));
return t_4;
}
static inline S_vec2 f_place_view_marks(int32_t v0, int32_t v1, int32_t v2, int32_t v3, S_vec4 v4, float v5) {
float t_1 = v4.f0;
float t_2 = v4.f2;
float t_3 = v4.f0;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, v2, &t_4), 0)) tn_panic(217, 16240345546, 0, 0);
float t_5 = f_chance_view_marks(v0, v1, t_4);
float t_6 = v4.f1;
float t_7 = v4.f3;
float t_8 = v4.f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, 10, &t_9), 0)) tn_panic(217, 16240345546, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v2, &t_10), 0)) tn_panic(217, 16240345546, 0, 0);
float t_11 = f_chance_view_marks(v0, v1, t_10);
S_vec2 t_12 = f_shader_new_vec2_float_float(((t_1 + v5) + (((t_2 - t_3) - ((2.0f) * v5)) * t_5)), ((t_6 + v5) + (((t_7 - t_8) - ((2.0f) * v5)) * t_11)));
return t_12;
}
static void f__nugget(S_view_marks2_MarkMesh * v0, S_view_marks2_RockLook v1, int32_t v2, int32_t v3, int32_t v4, S_vec4 v5, float v6) {
S_vec2 v7;
float v8;
float v9;
S_vec3 v10;
S_vec3 v11;
int64_t v12;
int64_t v13;
int32_t v14;
S_vec3 v15;
S_vec3 v16;
S_vec3 v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec2 t_1 = f_place_view_marks(v2, v3, v4, 61, v5, (0.12f));
v7 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(81, v4, &t_2), 0)) tn_panic(217, 16240345551, 0, 0);
float t_3 = f_chance_view_marks(v2, v3, t_2);
v8 = ((0.08f) + ((0.08f) * t_3));
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(91, v4, &t_4), 0)) tn_panic(217, 16240345552, 0, 0);
float t_5 = f_chance_view_marks(v2, v3, t_4);
v9 = ((6.283f) * t_5);
float t_6 = v7.f0;
float t_7 = v7.f1;
S_vec3 t_8 = f_shader_new_vec3_float_float_float(t_6, (v6 + (0.006f)), t_7);
v10 = t_8;
float t_9 = v7.f0;
float t_10 = v7.f1;
S_vec3 t_11 = f_shader_new_vec3_float_float_float(t_9, (v6 + (0.05f)), t_10);
v11 = t_11;
S_vec3 t_12 = f_vein(v1);
int64_t t_13 = f_paint_view_marks(t_12, (1.0f));
v12 = t_13;
S_vec3 t_14 = f_vein(v1);
S_vec3 t_15 = f_shader_mul_vec3_float(t_14, (1.15f));
int64_t t_16 = f_paint_view_marks(t_15, (1.0f));
v13 = t_16;
{
for (v14 = 0; v14 < 4; v14++) {
S_vec3 t_17 = f__around_view_marks(v10, v8, v9, v14);
v15 = t_17;
S_vec3 t_18 = f__around_view_marks(v10, v8, v9, ((v14 + 1) & 3));
v16 = t_18;
S_vec3 t_19 = f_shader_sub_vec3_vec3(v16, v15);
S_vec3 t_20 = f_shader_sub_vec3_vec3(v11, v15);
S_vec3 t_21 = f_shader_fn_cross_vec3_vec3(t_19, t_20);
S_vec3 t_22 = f_unit_view_marks(t_21);
v17 = t_22;
S_vec3 t_23;
float t_24 = v17.f1;
uint8_t t_25 = ((uint8_t)tn_lt_f32(t_24, (0.0f)));
switch (t_25) {
case INT64_C(1):
{
S_vec3 t_26 = f_shader_mul_vec3_float(v17, (-1.0f));
t_23 = t_26;
break;
}
default: {
t_23 = v17;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_triangle_view_marks(v0, v15, v16, v11, t_23, v12, v12, v13);
}

}

}
static void f__gem(S_view_marks2_MarkMesh * v0, S_view_marks2_RockLook v1, int32_t v2, int32_t v3, int32_t v4, S_vec4 v5, float v6) {
S_vec2 v7;
float v8;
float v9;
float v10;
S_vec3 v11;
float v12;
float v13;
S_vec3 v14;
S_vec3 v15;
int64_t v16;
int64_t v17;
int32_t v18;
S_vec3 v19;
S_vec3 v20;
S_vec3 v21;
S_vec3 v22;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec2 t_1 = f_place_view_marks(v2, v3, v4, 101, v5, (0.18f));
v7 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(121, v4, &t_2), 0)) tn_panic(217, 16240345567, 0, 0);
float t_3 = f_chance_view_marks(v2, v3, t_2);
v8 = ((0.07f) + ((0.05f) * t_3));
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(131, v4, &t_4), 0)) tn_panic(217, 16240345568, 0, 0);
float t_5 = f_chance_view_marks(v2, v3, t_4);
v9 = ((0.22f) + ((0.25f) * t_5));
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(141, v4, &t_6), 0)) tn_panic(217, 16240345569, 0, 0);
float t_7 = f_chance_view_marks(v2, v3, t_6);
v10 = ((6.283f) * t_7);
float t_8 = v7.f0;
float t_9 = v7.f1;
S_vec3 t_10 = f_shader_new_vec3_float_float_float(t_8, (v6 - (0.01f)), t_9);
v11 = t_10;
v12 = (f_cos2f((v10 * (1.7f))));
v13 = (f_sin2f((v10 * (1.7f))));
float t_11 = v7.f0;
float t_12 = v7.f1;
S_vec3 t_13 = f_shader_new_vec3_float_float_float((t_11 + ((0.08f) * v12)), (v6 + v9), (t_12 + ((0.08f) * v13)));
v14 = t_13;
S_vec3 t_14 = f_vein(v1);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(151, v4, &t_15), 0)) tn_panic(217, 16240345574, 0, 0);
float t_16 = f_chance_view_marks(v2, v3, t_15);
S_vec3 t_17 = f_shader_mul_vec3_float(t_14, ((0.85f) + ((0.3f) * t_16)));
v15 = t_17;
S_vec3 t_18 = f_shader_mul_vec3_float(v15, (0.7f));
int64_t t_19 = f_paint_view_marks(t_18, (1.0f));
v16 = t_19;
S_vec3 t_20 = f_shader_mul_vec3_float(v15, (1.2f));
int64_t t_21 = f_paint_view_marks(t_20, (1.0f));
v17 = t_21;
{
for (v18 = 0; v18 < 4; v18++) {
S_vec3 t_22 = f__around_view_marks(v11, v8, v10, v18);
v19 = t_22;
S_vec3 t_23 = f__around_view_marks(v11, v8, v10, ((v18 + 1) & 3));
v20 = t_23;
S_vec3 t_24 = f_shader_add_vec3_vec3(v19, v20);
S_vec3 t_25 = f_shader_mul_vec3_float(t_24, (0.5f));
v21 = t_25;
S_vec3 t_26 = f_shader_sub_vec3_vec3(v20, v19);
S_vec3 t_27 = f_shader_sub_vec3_vec3(v14, v19);
S_vec3 t_28 = f_shader_fn_cross_vec3_vec3(t_26, t_27);
S_vec3 t_29 = f_unit_view_marks(t_28);
v22 = t_29;
S_vec3 t_30;
float t_31 = v22.f0;
float t_32 = v21.f0;
float t_33 = v7.f0;
float t_34 = v22.f2;
float t_35 = v21.f2;
float t_36 = v7.f1;
uint8_t t_37 = ((uint8_t)tn_lt_f32(((t_31 * (t_32 - t_33)) + (t_34 * (t_35 - t_36))), (0.0f)));
switch (t_37) {
case INT64_C(1):
{
S_vec3 t_38 = f_shader_mul_vec3_float(v22, (-1.0f));
t_30 = t_38;
break;
}
default: {
t_30 = v22;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_triangle_view_marks(v0, v19, v20, v14, t_30, v16, v16, v17);
}

}

}
static void f_wanted_view_marks_n(S_view_marks2_MarkMesh * v0, S_view_marks2_Rocks * v1, tn_arr * v2, S_vec3 v3, S_ivec4 v4) {
int64_t v5;
int64_t v6;
float v7;
float v8;
float v9;
int32_t v10;
int32_t v11;
int32_t v12;
float v13;
float v14;
float v15;
int64_t t_1 = f_paint_view_marks(v3, (0.38f));
v5 = t_1;
int64_t t_2 = f_paint_view_marks(v3, (0.9f));
v6 = t_2;
v7 = (0.1f);
v8 = (0.9f);
v9 = (0.07f);
int32_t t_3 = v4.f1;
int32_t t_4 = v4.f3;
int32_t t_5 = t_4;
{
for (v10 = t_3; v10 < t_5; v10++) {
int32_t t_6 = v4.f0;
int32_t t_7 = v4.f2;
int32_t t_8 = t_7;
{
for (v11 = t_6; v11 < t_8; v11++) {
S_view_marks2_MarkLand * t_9 = v1->f0;
int32_t t_10 = t_9->f0;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v10, t_10, &t_11), 0)) tn_panic(217, 16240345595, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v11, &t_12), 0)) tn_panic(217, 16240345595, 0, 0);
v12 = t_12;
int64_t t_13 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345596, t_13, v2->len);
int32_t t_14 = ((tn_u8 *)v2->p)[t_13];
uint8_t t_15 = (t_14 == 0);
if (!t_15) {
tn_arr * t_16 = v1->f2;
int64_t t_17 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16240345596, t_17, t_16->len);
int32_t t_18 = ((tn_u8 *)t_16->p)[t_17];
t_15 = (t_18 == 0);
}
if (t_15) {
continue;
}
float t_19 = f__top_view_marks(v1, v11, v10);
v13 = (t_19 + (0.012f));
v14 = ((float)v11);
v15 = ((float)v10);
f_level_view_marks(v0, (v14 + v7), (v15 + v7), (v14 + v8), (v15 + v8), v13, v5);
f_level_view_marks(v0, (v14 + v7), (v15 + v7), (v14 + v8), ((v15 + v7) + v9), v13, v6);
f_level_view_marks(v0, (v14 + v7), ((v15 + v8) - v9), (v14 + v8), (v15 + v8), v13, v6);
f_level_view_marks(v0, (v14 + v7), ((v15 + v7) + v9), ((v14 + v7) + v9), ((v15 + v8) - v9), v13, v6);
f_level_view_marks(v0, ((v14 + v8) - v9), ((v15 + v7) + v9), (v14 + v8), ((v15 + v8) - v9), v13, v6);
}

}

}

}

}
static void f_level_view_marks(S_view_marks2_MarkMesh * v0, float v1, float v2, float v3, float v4, float v5, int64_t v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t_1 = f_shader_new_vec3_float_float_float(v1, v5, v2);
S_vec3 t_2 = f_shader_new_vec3_float_float_float(v3, v5, v2);
S_vec3 t_3 = f_shader_new_vec3_float_float_float(v3, v5, v4);
S_vec3 t_4 = f_shader_new_vec3_float_float_float(v1, v5, v4);
S_vec3 t_5 = f__up_view_marks();
tn_ks = ks; tn_ksd = 0;
f_quad_view_marks(v0, t_1, t_2, t_3, t_4, t_5, v6);
}
static void f__plate_view_marks(S_view_marks2_MarkMesh * v0, float v1, float v2, float v3, float v4, float v5, int64_t v6) {
tn_arr * v7;
int32_t v8;
S_vec3 v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v7 = t_1;
int32_t t_2 = v0->f2;
v8 = t_2;
S_vec3 t_3 = f__up_view_marks();
v9 = t_3;
int64_t t_4 = (int64_t)v8;
float t_5 = v9.f0;
float t_6 = v9.f1;
float t_7 = v9.f2;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16240345618, v6, 5);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v7->len, 0)) tn_panic(1, 16240345618, t_4, v7->len);
((S_view_marks2_MarkPoint *)v7->p)[t_4] = ((S_view_marks2_MarkPoint){ .f0 = v1, .f1 = v5, .f2 = v2, .f3 = t_5, .f4 = t_6, .f5 = t_7, .f6 = v6 });
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_8), 0)) tn_panic(217, 16240345619, 0, 0);
int64_t t_9 = (int64_t)t_8;
float t_10 = v9.f0;
float t_11 = v9.f1;
float t_12 = v9.f2;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16240345619, v6, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v7->len, 0)) tn_panic(1, 16240345619, t_9, v7->len);
((S_view_marks2_MarkPoint *)v7->p)[t_9] = ((S_view_marks2_MarkPoint){ .f0 = v3, .f1 = v5, .f2 = v2, .f3 = t_10, .f4 = t_11, .f5 = t_12, .f6 = v6 });
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_13), 0)) tn_panic(217, 16240345620, 0, 0);
int64_t t_14 = (int64_t)t_13;
float t_15 = v9.f0;
float t_16 = v9.f1;
float t_17 = v9.f2;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16240345620, v6, 5);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v7->len, 0)) tn_panic(1, 16240345620, t_14, v7->len);
((S_view_marks2_MarkPoint *)v7->p)[t_14] = ((S_view_marks2_MarkPoint){ .f0 = v3, .f1 = v5, .f2 = v4, .f3 = t_15, .f4 = t_16, .f5 = t_17, .f6 = v6 });
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_18), 0)) tn_panic(217, 16240345621, 0, 0);
int64_t t_19 = (int64_t)t_18;
float t_20 = v9.f0;
float t_21 = v9.f1;
float t_22 = v9.f2;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16240345621, v6, 5);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v7->len, 0)) tn_panic(1, 16240345621, t_19, v7->len);
((S_view_marks2_MarkPoint *)v7->p)[t_19] = ((S_view_marks2_MarkPoint){ .f0 = v1, .f1 = v5, .f2 = v4, .f3 = t_20, .f4 = t_21, .f5 = t_22, .f6 = v6 });
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v8, 4, &t_23), 0)) tn_panic(217, 16240345622, 0, 0);
v0->f2 = t_23;
}
static inline S_vec3 f_way_colour(S_view_marks2_WayLook v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
return t_4;
}
static inline S_vec3 f_way_edge(S_view_marks2_WayLook v0) {
float t_1 = v0.f3;
float t_2 = v0.f4;
float t_3 = v0.f5;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
return t_4;
}
static void f_roads_view_marks_n(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, tn_arr * v2, S_view_marks2_WayLook v3, S_ivec4 v4) {
int64_t v5;
float v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t t_1 = v3.f8;
if (t_1) {
S_vec3 t_2 = f_way_edge(v3);
float t_3 = v3.f7;
int64_t t_4 = f_paint_view_marks(t_2, (t_3 * (0.9f)));
v5 = t_4;
float t_5 = v3.f6;
float t_6 = tn_min_f32((1.0f), (t_5 + (0.16f)));
v6 = t_6;
int32_t t_7 = v4.f1;
int32_t t_8 = v4.f3;
int32_t t_9 = t_8;
{
for (v7 = t_7; v7 < t_9; v7++) {
int32_t t_10 = v4.f0;
int32_t t_11 = v4.f2;
int32_t t_12 = t_11;
{
for (v8 = t_10; v8 < t_12; v8++) {
int32_t t_13 = v1->f0;
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v7, t_13, &t_14), 0)) tn_panic(217, 16240345667, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, v8, &t_15), 0)) tn_panic(217, 16240345667, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345667, t_16, v2->len);
int32_t t_17 = ((tn_u8 *)v2->p)[t_16];
if ((t_17 != 0)) {
f__road_view_marks(v0, v1, v2, v8, v7, v6, ((0.06f) - (0.006f)), v5, 1);
}
}

}

}

}

}
int32_t t_18 = v4.f1;
int32_t t_19 = v4.f3;
int32_t t_20 = t_19;
{
for (v9 = t_18; v9 < t_20; v9++) {
int32_t t_21 = v4.f0;
int32_t t_22 = v4.f2;
int32_t t_23 = t_22;
{
for (v10 = t_21; v10 < t_23; v10++) {
int32_t t_24 = v1->f0;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v9, t_24, &t_25), 0)) tn_panic(217, 16240345673, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v10, &t_26), 0)) tn_panic(217, 16240345673, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345673, t_27, v2->len);
int32_t t_28 = ((tn_u8 *)v2->p)[t_27];
if ((t_28 != 0)) {
float t_29 = v3.f6;
S_vec3 t_30 = f_way_colour(v3);
float t_31 = f_chance_view_marks(v10, v9, 17);
S_vec3 t_32 = f_shader_mul_vec3_float(t_30, ((0.94f) + ((0.06f) * t_31)));
float t_33 = v3.f7;
int64_t t_34 = f_paint_view_marks(t_32, t_33);
uint8_t t_35 = v3.f8;
f__road_view_marks(v0, v1, v2, v10, v9, t_29, (0.06f), t_34, t_35);
}
}

}

}

}

}
static inline S_vec3 f__rim_view_marks(S_view_marks2_MarkLand * v0, int32_t v1, int32_t v2, float v3, float v4, float v5, float v6, float v7) {
float v8;
float v9;
v8 = (f_cos2f(v7));
v9 = (f_sin2f(v7));
S_vec3 t_1 = f__on_view_marks(v0, v1, v2, (v3 + (v8 * v5)), (v4 + (v9 * v5)), v6);
return t_1;
}
static void f__road_view_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, tn_arr * v2, int32_t v3, int32_t v4, float v5, float v6, int64_t v7, uint8_t v8) {
int32_t v9;
int32_t v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
uint8_t v14;
int32_t v15;
float v16;
float v17;
float v18;
float v19;
float v20;
float v21;
float v22;
float v23;
float v24;
int32_t v25;
int32_t v26;
float v27;
float v28;
S_vec3 v29;
S_vec3 v30;
int32_t v31;
S_vec3 v32;
int32_t v33;
S_vec3 v34;
S_vec3 v35;
float v36;
int32_t t_1 = v1->f0;
v9 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v4, v9, &t_2), 0)) tn_panic(217, 16240345686, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, v3, &t_3), 0)) tn_panic(217, 16240345686, 0, 0);
v10 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_4), 0)) tn_panic(217, 16240345687, 0, 0);
uint8_t t_5 = (t_4 < v9);
if (t_5) {
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_6), 0)) tn_panic(217, 16240345687, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345687, t_7, v2->len);
int32_t t_8 = ((tn_u8 *)v2->p)[t_7];
t_5 = (t_8 != 0);
}
v11 = t_5;
uint8_t t_9 = (v3 > 0);
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(v10, 1, &t_10), 0)) tn_panic(217, 16240345688, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345688, t_11, v2->len);
int32_t t_12 = ((tn_u8 *)v2->p)[t_11];
t_9 = (t_12 != 0);
}
v12 = t_9;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_13), 0)) tn_panic(217, 16240345689, 0, 0);
int32_t t_14 = v1->f1;
uint8_t t_15 = (t_13 < t_14);
if (t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v10, v9, &t_16), 0)) tn_panic(217, 16240345689, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345689, t_17, v2->len);
int32_t t_18 = ((tn_u8 *)v2->p)[t_17];
t_15 = (t_18 != 0);
}
v13 = t_15;
uint8_t t_19 = (v4 > 0);
if (t_19) {
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(v10, v9, &t_20), 0)) tn_panic(217, 16240345690, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345690, t_21, v2->len);
int32_t t_22 = ((tn_u8 *)v2->p)[t_21];
t_19 = (t_22 != 0);
}
v14 = t_19;
int32_t t_23;
uint8_t t_24 = v11;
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
uint8_t t_26 = v12;
switch (t_26) {
case INT64_C(1):
{
t_25 = 1;
break;
}
default: {
t_25 = 0;
break;
}
}
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_23, t_25, &t_27), 0)) tn_panic(217, 16240345691, 0, 0);
int32_t t_28;
uint8_t t_29 = v13;
switch (t_29) {
case INT64_C(1):
{
t_28 = 1;
break;
}
default: {
t_28 = 0;
break;
}
}
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_27, t_28, &t_30), 0)) tn_panic(217, 16240345691, 0, 0);
int32_t t_31;
uint8_t t_32 = v14;
switch (t_32) {
case INT64_C(1):
{
t_31 = 1;
break;
}
default: {
t_31 = 0;
break;
}
}
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_30, t_31, &t_33), 0)) tn_panic(217, 16240345691, 0, 0);
v15 = t_33;
v16 = (v5 * (0.5f));
v17 = ((float)v3);
v18 = ((float)v4);
v19 = (v17 + (0.5f));
v20 = (v18 + (0.5f));
uint8_t t_34 = (v15 == 2);
if (t_34) {
t_34 = (v11 != v12);
}
if (t_34) {
float t_35;
uint8_t t_36 = v11;
switch (t_36) {
case INT64_C(1):
{
t_35 = (v17 + (1.0f));
break;
}
default: {
t_35 = v17;
break;
}
}
v21 = t_35;
float t_37;
uint8_t t_38 = v13;
switch (t_38) {
case INT64_C(1):
{
t_37 = (v18 + (1.0f));
break;
}
default: {
t_37 = v18;
break;
}
}
v22 = t_37;
v23 = (f_atan2f_math((v20 - v22), (0.0f)));
v24 = (f_atan2f_math((0.0f), (v19 - v21)));
if (((v24 - v23) > (3.1415927f))) {
v24 = (v24 - (6.2831855f));
} else {
if (((v23 - v24) > (3.1415927f))) {
v24 = (v24 + (6.2831855f));
}
}
int32_t t_39;
uint8_t t_40 = v8;
switch (t_40) {
case INT64_C(1):
{
t_39 = 6;
break;
}
default: {
t_39 = 3;
break;
}
}
v25 = t_39;
int32_t t_41 = v25;
{
for (v26 = 0; v26 < t_41; v26++) {
v27 = (v23 + (((v24 - v23) * ((float)v26)) / ((float)v25)));
v28 = (v23 + (((v24 - v23) * ((float)(v26 + 1))) / ((float)v25)));
S_vec3 t_42 = f__rim_view_marks(v1, v3, v4, v21, v22, ((0.5f) - v16), v6, v27);
v29 = t_42;
S_vec3 t_43 = f__rim_view_marks(v1, v3, v4, v21, v22, ((0.5f) - v16), v6, v28);
v30 = t_43;
S_vec3 t_44 = f__rim_view_marks(v1, v3, v4, v21, v22, ((0.5f) + v16), v6, v28);
S_vec3 t_45 = f__rim_view_marks(v1, v3, v4, v21, v22, ((0.5f) + v16), v6, v27);
S_vec3 t_46 = f__up_view_marks();
f_quad_view_marks(v0, v29, v30, t_44, t_45, t_46, v7);
}

}

return;
}
if ((v15 <= 1)) {
int32_t t_47;
uint8_t t_48 = v8;
switch (t_48) {
case INT64_C(1):
{
t_47 = 10;
break;
}
default: {
t_47 = 6;
break;
}
}
v31 = t_47;
S_vec3 t_49 = f__on_view_marks(v1, v3, v4, v19, v20, v6);
v32 = t_49;
int32_t t_50 = v31;
{
for (v33 = 0; v33 < t_50; v33++) {
S_vec3 t_51 = f__rim_view_marks(v1, v3, v4, v19, v20, v16, v6, (((6.2831855f) * ((float)v33)) / ((float)v31)));
v34 = t_51;
S_vec3 t_52 = f__rim_view_marks(v1, v3, v4, v19, v20, v16, v6, (((6.2831855f) * ((float)(v33 + 1))) / ((float)v31)));
v35 = t_52;
S_vec3 t_53 = f__up_view_marks();
f_triangle_view_marks(v0, v32, v34, v35, t_53, v7, v7, v7);
}

}

} else {
f__floor_view_marks(v0, v1, v3, v4, (v19 - v16), (v20 - v16), (v19 + v16), (v20 + v16), v6, v7);
}
float t_54;
uint8_t t_55 = (v15 <= 1);
switch (t_55) {
case INT64_C(1):
{
t_54 = (0.0f);
break;
}
default: {
t_54 = v16;
break;
}
}
v36 = t_54;
if (v11) {
f__floor_view_marks(v0, v1, v3, v4, (v19 + v36), (v20 - v16), (v17 + (1.0f)), (v20 + v16), v6, v7);
}
if (v12) {
f__floor_view_marks(v0, v1, v3, v4, v17, (v20 - v16), (v19 - v36), (v20 + v16), v6, v7);
}
if (v13) {
f__floor_view_marks(v0, v1, v3, v4, (v19 - v16), (v20 + v36), (v19 + v16), (v18 + (1.0f)), v6, v7);
}
if (v14) {
f__floor_view_marks(v0, v1, v3, v4, (v19 - v16), v18, (v19 + v16), (v20 - v36), v6, v7);
}
}
static void f_concrete(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkLand * v1, tn_arr * v2, S_view_marks2_WayLook v3, S_ivec4 v4) {
int64_t v5;
int32_t v6;
int32_t v7;
float v8;
int32_t v9;
int32_t v10;
S_vec3 t_1 = f_way_edge(v3);
float t_2 = v3.f7;
int64_t t_3 = f_paint_view_marks(t_1, t_2);
v5 = t_3;
int32_t t_4 = v4.f1;
int32_t t_5 = v4.f3;
int32_t t_6 = t_5;
{
for (v6 = t_4; v6 < t_6; v6++) {
int32_t t_7 = v4.f0;
int32_t t_8 = v4.f2;
int32_t t_9 = t_8;
{
for (v7 = t_7; v7 < t_9; v7++) {
int32_t t_10 = v1->f0;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v6, t_10, &t_11), 0)) tn_panic(217, 16240345734, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v7, &t_12), 0)) tn_panic(217, 16240345734, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345734, t_13, v2->len);
int32_t t_14 = ((tn_u8 *)v2->p)[t_13];
if ((t_14 != 0)) {
f__floor_view_marks(v0, v1, v7, v6, ((float)v7), ((float)v6), ((float)(v7 + 1)), ((float)(v6 + 1)), ((0.06f) - (0.008f)), v5);
}
}

}

}

}

float t_15;
uint8_t t_16 = v3.f8;
uint8_t t_17 = t_16;
switch (t_17) {
case INT64_C(1):
{
t_15 = (0.05f);
break;
}
default: {
t_15 = (0.03f);
break;
}
}
v8 = t_15;
int32_t t_18 = v4.f1;
int32_t t_19 = v4.f3;
int32_t t_20 = t_19;
{
for (v9 = t_18; v9 < t_20; v9++) {
int32_t t_21 = v4.f0;
int32_t t_22 = v4.f2;
int32_t t_23 = t_22;
{
for (v10 = t_21; v10 < t_23; v10++) {
int32_t t_24 = v1->f0;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v9, t_24, &t_25), 0)) tn_panic(217, 16240345740, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v10, &t_26), 0)) tn_panic(217, 16240345740, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345740, t_27, v2->len);
int32_t t_28 = ((tn_u8 *)v2->p)[t_27];
if ((t_28 == 0)) {
continue;
}
S_vec3 t_29 = f_way_colour(v3);
float t_30 = f_chance_view_marks(v10, v9, 23);
S_vec3 t_31 = f_shader_mul_vec3_float(t_29, ((0.93f) + ((0.07f) * t_30)));
float t_32 = v3.f7;
int64_t t_33 = f_paint_view_marks(t_31, t_32);
f__floor_view_marks(v0, v1, v10, v9, (((float)v10) + v8), (((float)v9) + v8), (((float)(v10 + 1)) - v8), (((float)(v9 + 1)) - v8), ((0.06f) - (0.004f)), t_33);
}

}

}

}

}
static inline int32_t f_pieces_view_marks(int32_t v0) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v0, 32, &t_1), 0)) tn_panic(217, 16240345766, 0, 0);
int32_t t_2 = (t_1 - 1);
return (t_2 / 32);
}
static void f_again_view_marks(S_view_marks2_MarkPieces * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
t_1 = (v2 < 0);
}
uint8_t t_2 = t_1;
if (!t_2) {
int32_t t_3 = v0->f0;
t_2 = (v1 >= t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v0->f1;
t_4 = (v2 >= t_5);
}
if (t_4) {
return;
}
int32_t t_6 = v0->f0;
int32_t t_7 = f_pieces_view_marks(t_6);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow((v2 / 32), t_7, &t_8), 0)) tn_panic(217, 16240345770, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, (v1 / 32), &t_9), 0)) tn_panic(217, 16240345770, 0, 0);
v4 = t_9;
tn_arr * t_10 = v0->f2;
int64_t t_11 = (int64_t)v4;
tn_arr * t_12 = v0->f2;
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16240345771, t_13, t_12->len);
int32_t t_14 = ((tn_u8 *)t_12->p)[t_13];
int32_t t_15 = (t_14 | v3);
if (__builtin_expect((uint8_t)t_15 != t_15, 0)) tn_panic(17, 16240345771, t_15, 1);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16240345771, t_11, t_10->len);
((tn_u8 *)t_10->p)[t_11] = t_15;
}
static void f_again_around(S_view_marks2_MarkPieces * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
f_again_view_marks(v0, v1, v2, v3);
{
for (v4 = 0; v4 < 4; v4++) {
int32_t t_1 = f_side_view_marks(v4);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 16240345776, 0, 0);
int32_t t_3 = f_ahead_view_marks(v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, t_3, &t_4), 0)) tn_panic(217, 16240345776, 0, 0);
f_again_view_marks(v0, t_2, t_4, v3);
}

}

}
static inline int32_t f_learn_view_marks_n(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
uint8_t v7;
int32_t v8;
v4 = 0;
v5 = 0;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
tn_arr *r_5 = v3->f1; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
tn_arr *r_6 = v3->f3; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_5) && tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_6), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) {
int64_t t_7 = (int64_t)v6;
int32_t t_8;
int32_t t_9 = v1->len;
uint8_t t_10 = (v6 < t_9);
switch (t_10) {
case INT64_C(1):
{
int32_t t_11 = ((tn_u8 *)d_3)[(int64_t)v6];
t_8 = t_11;
break;
}
default: {
t_8 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_8 != t_8, 0)) tn_panic(17, 16240345784, t_8, 1);
((tn_u8 *)d_5)[t_7] = t_8;
int32_t t_12 = ((tn_u8 *)d_4)[(int64_t)v6];
v7 = ((t_12 & 32) != 0);
int64_t t_13 = (int64_t)v6;
int32_t t_14;
uint8_t t_15 = v7;
switch (t_15) {
case INT64_C(1):
{
t_14 = 1;
break;
}
default: {
t_14 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_14 != t_14, 0)) tn_panic(17, 16240345786, t_14, 1);
((tn_u8 *)d_6)[t_13] = t_14;
if (v7) {
v4 = 1;
}
}
} else {
for (v6 = 0; v6 < t_2; v6++) {
tn_arr * t_16 = v3->f1;
int64_t t_17 = (int64_t)v6;
int32_t t_18;
int32_t t_19 = v1->len;
uint8_t t_20 = (v6 < t_19);
switch (t_20) {
case INT64_C(1):
{
int64_t t_21 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 16240345784, t_21, l_3);
int32_t t_22 = ((tn_u8 *)d_3)[t_21];
t_18 = t_22;
break;
}
default: {
t_18 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_18 != t_18, 0)) tn_panic(17, 16240345784, t_18, 1);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16240345784, t_17, t_16->len);
((tn_u8 *)t_16->p)[t_17] = t_18;
int64_t t_23 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 16240345785, t_23, l_4);
int32_t t_24 = ((tn_u8 *)d_4)[t_23];
v7 = ((t_24 & 32) != 0);
tn_arr * t_25 = v3->f3;
int64_t t_26 = (int64_t)v6;
int32_t t_27;
uint8_t t_28 = v7;
switch (t_28) {
case INT64_C(1):
{
t_27 = 1;
break;
}
default: {
t_27 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_27 != t_27, 0)) tn_panic(17, 16240345786, t_27, 1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16240345786, t_26, t_25->len);
((tn_u8 *)t_25->p)[t_26] = t_27;
if (v7) {
v4 = 1;
}
}

}

tn_arr * t_29 = v2;
int32_t t_30 = t_29->len;
for (int64_t it_29 = 0; it_29 < t_30; it_29++) {
v8 = ((tn_i8 *)t_29->p)[it_29];
int32_t t_31 = v8 > v5 ? v8 : v5;
v5 = t_31;
}


return (v4 | ((int32_t)((uint32_t)v5 << (1 & 31))));
}
static tn_arr * f_scan_view_marks_n(S_view_marks2_MarkPieces * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3, S_view_marks2_MarkCells * v4, int32_t v5, uint8_t v6, uint8_t v7) {
tn_arr * v8;
int32_t v9;
uint8_t v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
uint8_t v14;
tn_arr * v15;
tn_arr * v16;
tn_arr * v17;
tn_arr * v18;
tn_arr * v19;
tn_arr * v20;
tn_arr * v21;
tn_arr * v22;
tn_arr * v23;
tn_arr * v24;
tn_arr * v25;
tn_arr * v26;
tn_arr * v27;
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
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5158, 16240345796);
v8 = t_1;
int32_t t_2 = v1->len;
v9 = t_2;
int32_t t_3 = v2->len;
v10 = (t_3 == v9);
tn_arr * t_4 = v3->f1;
int32_t t_5 = t_4->len;
v11 = (t_5 == v9);
uint8_t t_6 = v6;
if (t_6) {
tn_arr * t_7 = v3->f0;
int32_t t_8 = t_7->len;
t_6 = (t_8 == v9);
}
uint8_t t_9 = t_6;
if (t_9) {
tn_arr * t_10 = v3->f6;
int32_t t_11 = t_10->len;
t_9 = (t_11 == v9);
}
v12 = t_9;
uint8_t t_12 = v11;
if (t_12) {
tn_arr * t_13 = v3->f2;
int32_t t_14 = t_13->len;
t_12 = (t_14 == v9);
}
v13 = t_12;
tn_arr * t_15 = v3->f5;
int32_t t_16 = t_15->len;
v14 = (t_16 == v9);
tn_arr * t_17 = v3->f1;
v15 = t_17;
tn_arr * t_18 = v3->f2;
v16 = t_18;
tn_arr * t_19 = v3->f0;
v17 = t_19;
tn_arr * t_20 = v3->f6;
v18 = t_20;
tn_arr * t_21 = v3->f5;
v19 = t_21;
tn_arr * t_22 = v3->f4;
v20 = t_22;
tn_arr * t_23 = v4->f1;
v21 = t_23;
tn_arr * t_24 = v4->f2;
v22 = t_24;
tn_arr * t_25 = v4->f3;
v23 = t_25;
tn_arr * t_26 = v4->f0;
v24 = t_26;
tn_arr * t_27 = v4->f6;
v25 = t_27;
tn_arr * t_28 = v4->f5;
v26 = t_28;
tn_arr * t_29 = v4->f4;
v27 = t_29;
int32_t t_30 = v21->len;
uint8_t t_31 = (t_30 >= v9);
if (t_31) {
int32_t t_32 = v22->len;
t_31 = (t_32 >= v9);
}
uint8_t t_33 = t_31;
if (t_33) {
int32_t t_34 = v23->len;
t_33 = (t_34 >= v9);
}
uint8_t t_35 = t_33;
if (t_35) {
int32_t t_36 = v24->len;
t_35 = (t_36 >= v9);
}
uint8_t t_37 = t_35;
if (t_37) {
int32_t t_38 = v25->len;
t_37 = (t_38 >= v9);
}
uint8_t t_39 = t_37;
if (t_39) {
int32_t t_40 = v26->len;
t_39 = (t_40 >= v9);
}
uint8_t t_41 = t_39;
if (t_41) {
int32_t t_42 = v27->len;
t_41 = (t_42 >= v9);
}
if (__builtin_expect(!t_41, 0)) tn_panic(8, 16240345816, 0, 0);
int32_t t_43 = v9;
{
for (v28 = 0; v28 < t_43; v28++) {
int32_t t_44;
uint8_t t_45 = v11;
switch (t_45) {
case INT64_C(1):
{
int64_t t_46 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v15->len, 0)) tn_panic(1, 16240345818, t_46, v15->len);
int32_t t_47 = ((tn_u8 *)v15->p)[t_46];
t_44 = t_47;
break;
}
default: {
t_44 = 0;
break;
}
}
v29 = t_44;
int32_t t_48;
uint8_t t_49 = v13;
if (t_49) {
t_49 = (v29 != 0);
}
uint8_t t_50 = t_49;
switch (t_50) {
case INT64_C(1):
{
int64_t t_51 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v16->len, 0)) tn_panic(1, 16240345819, t_51, v16->len);
int32_t t_52 = ((tn_u8 *)v16->p)[t_51];
t_48 = (t_52 & v5);
break;
}
default: {
t_48 = 0;
break;
}
}
v30 = t_48;
if ((v30 != 0)) {
tn_del_alive(v8, 0, 16240345820);
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
((int32_t *)v8->p)[v8->len++] = v28;
}
int64_t t_53 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v22->len, 0)) tn_panic(1, 16240345821, t_53, v22->len);
int32_t t_54 = ((tn_u8 *)v22->p)[t_53];
if ((v30 != t_54)) {
int64_t t_55 = (int64_t)v28;
if (__builtin_expect((uint8_t)v30 != v30, 0)) tn_panic(17, 16240345822, v30, 1);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v22->len, 0)) tn_panic(1, 16240345822, t_55, v22->len);
((tn_u8 *)v22->p)[t_55] = v30;
int32_t t_56 = v0->f0;
if (__builtin_expect(t_56 == 0, 0)) tn_panic(2, 16240345823, 0, 0);
int32_t t_57 = v0->f0;
if (__builtin_expect(t_57 == 0, 0)) tn_panic(2, 16240345823, 0, 0);
f_again_view_marks(v0, (v28 % t_56), (v28 / t_57), 4);
}
uint8_t t_58 = v10;
if (t_58) {
int64_t t_59 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v2->len, 0)) tn_panic(1, 16240345825, t_59, v2->len);
int32_t t_60 = ((tn_u8 *)v2->p)[t_59];
t_58 = (t_60 != 2);
}
if (t_58) {
continue;
}
int32_t t_61;
uint8_t t_62 = v14;
if (t_62) {
t_62 = (v29 != 0);
}
uint8_t t_63 = t_62;
switch (t_63) {
case INT64_C(1):
{
int64_t t_64 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v19->len, 0)) tn_panic(1, 16240345826, t_64, v19->len);
int32_t t_65 = ((tn_u8 *)v19->p)[t_64];
t_61 = t_65;
break;
}
default: {
t_61 = 0;
break;
}
}
v31 = t_61;
int64_t t_66 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345827, t_66, v1->len);
int32_t t_67 = ((tn_u8 *)v1->p)[t_66];
v32 = ((t_67 >> (5 & 31)) & 1);
int32_t t_68;
uint8_t t_69 = v12;
switch (t_69) {
case INT64_C(1):
{
int64_t t_70 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v17->len, 0)) tn_panic(1, 16240345828, t_70, v17->len);
int32_t t_71 = ((tn_u8 *)v17->p)[t_70];
t_68 = t_71;
break;
}
default: {
int64_t t_72 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v24->len, 0)) tn_panic(1, 16240345828, t_72, v24->len);
int32_t t_73 = ((tn_u8 *)v24->p)[t_72];
t_68 = t_73;
break;
}
}
v33 = t_68;
int32_t t_74;
uint8_t t_75 = v12;
switch (t_75) {
case INT64_C(1):
{
int64_t t_76 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v18->len, 0)) tn_panic(1, 16240345829, t_76, v18->len);
int32_t t_77 = ((int16_t *)v18->p)[t_76];
t_74 = t_77;
break;
}
default: {
int64_t t_78 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v25->len, 0)) tn_panic(1, 16240345829, t_78, v25->len);
int32_t t_79 = ((int16_t *)v25->p)[t_78];
t_74 = t_79;
break;
}
}
v34 = t_74;
int32_t t_80;
uint8_t t_81 = v7;
if (t_81) {
int32_t t_82 = v20->len;
t_81 = (v28 < t_82);
}
uint8_t t_83 = t_81;
switch (t_83) {
case INT64_C(1):
{
int64_t t_84 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v20->len, 0)) tn_panic(1, 16240345830, t_84, v20->len);
int32_t t_85 = ((tn_u8 *)v20->p)[t_84];
t_80 = t_85;
break;
}
default: {
int64_t t_86 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v27->len, 0)) tn_panic(1, 16240345830, t_86, v27->len);
int32_t t_87 = ((tn_u8 *)v27->p)[t_86];
t_80 = t_87;
break;
}
}
v35 = t_80;
int64_t t_88 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v21->len, 0)) tn_panic(1, 16240345831, t_88, v21->len);
int32_t t_89 = ((tn_u8 *)v21->p)[t_88];
int64_t t_90 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v26->len, 0)) tn_panic(1, 16240345831, t_90, v26->len);
int32_t t_91 = ((tn_u8 *)v26->p)[t_90];
int64_t t_92 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v23->len, 0)) tn_panic(1, 16240345831, t_92, v23->len);
int32_t t_93 = ((tn_u8 *)v23->p)[t_92];
int64_t t_94 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v24->len, 0)) tn_panic(1, 16240345831, t_94, v24->len);
int32_t t_95 = ((tn_u8 *)v24->p)[t_94];
int64_t t_96 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v25->len, 0)) tn_panic(1, 16240345831, t_96, v25->len);
int32_t t_97 = ((int16_t *)v25->p)[t_96];
int64_t t_98 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v27->len, 0)) tn_panic(1, 16240345831, t_98, v27->len);
int32_t t_99 = ((tn_u8 *)v27->p)[t_98];
uint8_t t_100 = ((((((v29 ^ t_89) | (v31 ^ t_91)) | (v32 ^ t_93)) | (v33 ^ t_95)) | (v34 ^ t_97)) | (v35 ^ t_99)) == 0;
if (t_100) {
continue;
}
int32_t t_101 = v0->f0;
if (__builtin_expect(t_101 == 0, 0)) tn_panic(2, 16240345832, 0, 0);
v36 = (v28 % t_101);
int32_t t_102 = v0->f0;
if (__builtin_expect(t_102 == 0, 0)) tn_panic(2, 16240345833, 0, 0);
v37 = (v28 / t_102);
int64_t t_103 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v24->len, 0)) tn_panic(1, 16240345834, t_103, v24->len);
int32_t t_104 = ((tn_u8 *)v24->p)[t_103];
if ((v33 != t_104)) {
f_again_around(v0, v36, v37, 1);
}
int64_t t_105 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v25->len, 0)) tn_panic(1, 16240345835, t_105, v25->len);
int32_t t_106 = ((int16_t *)v25->p)[t_105];
if ((v34 != t_106)) {
f_again_view_marks(v0, v36, v37, 1);
}
int64_t t_107 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v21->len, 0)) tn_panic(1, 16240345836, t_107, v21->len);
int32_t t_108 = ((tn_u8 *)v21->p)[t_107];
if ((v29 != t_108)) {
f_again_around(v0, v36, v37, ((2 | 1) | 4));
}
int64_t t_109 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v26->len, 0)) tn_panic(1, 16240345837, t_109, v26->len);
int32_t t_110 = ((tn_u8 *)v26->p)[t_109];
if ((v31 != t_110)) {
f_again_around(v0, v36, v37, 2);
}
int64_t t_111 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v23->len, 0)) tn_panic(1, 16240345838, t_111, v23->len);
int32_t t_112 = ((tn_u8 *)v23->p)[t_111];
if ((v32 != t_112)) {
f_again_around(v0, v36, v37, 8);
}
int64_t t_113 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v27->len, 0)) tn_panic(1, 16240345839, t_113, v27->len);
int32_t t_114 = ((tn_u8 *)v27->p)[t_113];
if ((v35 != t_114)) {
f_again_view_marks(v0, v36, v37, 16);
}
int64_t t_115 = (int64_t)v28;
if (__builtin_expect((uint8_t)v33 != v33, 0)) tn_panic(17, 16240345840, v33, 1);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v24->len, 0)) tn_panic(1, 16240345840, t_115, v24->len);
((tn_u8 *)v24->p)[t_115] = v33;
int64_t t_116 = (int64_t)v28;
if (__builtin_expect((int16_t)v34 != v34, 0)) tn_panic(17, 16240345841, v34, 2);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)v25->len, 0)) tn_panic(1, 16240345841, t_116, v25->len);
((int16_t *)v25->p)[t_116] = v34;
int64_t t_117 = (int64_t)v28;
if (__builtin_expect((uint8_t)v29 != v29, 0)) tn_panic(17, 16240345842, v29, 1);
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v21->len, 0)) tn_panic(1, 16240345842, t_117, v21->len);
((tn_u8 *)v21->p)[t_117] = v29;
int64_t t_118 = (int64_t)v28;
if (__builtin_expect((uint8_t)v31 != v31, 0)) tn_panic(17, 16240345843, v31, 1);
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v26->len, 0)) tn_panic(1, 16240345843, t_118, v26->len);
((tn_u8 *)v26->p)[t_118] = v31;
int64_t t_119 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v23->len, 0)) tn_panic(1, 16240345844, t_119, v23->len);
((tn_u8 *)v23->p)[t_119] = v32;
int64_t t_120 = (int64_t)v28;
if (__builtin_expect((uint8_t)v35 != v35, 0)) tn_panic(17, 16240345845, v35, 1);
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v27->len, 0)) tn_panic(1, 16240345845, t_120, v27->len);
((tn_u8 *)v27->p)[t_120] = v35;
}

}

return v8;
}
static void f_owners_view_marks_n(tn_arr * v0, tn_arr * v1) {
int32_t v2;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v2 = ((tn_u8 *)t_1->p)[it_1];
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 16240345851, t_4, l_3);
((tn_u8 *)d_3)[t_4] = 1;
}


}
static void f_change_view_marks_n(S_view_marks2_MarkPieces * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, float v5, uint8_t v6) {
int32_t v7;
float v8;
float v9;
float v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t t_1 = v4->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v4->len; void *d_5 = (void *)v4->p;
{
for (v7 = 0; v7 < t_2; v7++) {
float t_6;
int64_t t_7 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16240345857, t_7, l_3);
int32_t t_8 = ((tn_u8 *)d_3)[t_7];
uint8_t t_9 = (t_8 == v3);
if (t_9) {
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 16240345857, t_10, l_4);
int32_t t_11 = ((tn_u8 *)d_4)[t_10];
t_9 = (t_11 == 0);
}
uint8_t t_12 = t_9;
switch (t_12) {
case INT64_C(1):
{
t_6 = (1.0f);
break;
}
default: {
t_6 = (0.0f);
break;
}
}
v8 = t_6;
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_5, 0)) tn_panic(1, 16240345858, t_13, l_5);
float t_14 = ((float *)d_5)[t_13];
v9 = t_14;
if ((v8 == v9)) {
continue;
}
float t_15;
uint8_t t_16 = v6;
switch (t_16) {
case INT64_C(1):
{
t_15 = v8;
break;
}
default: {
float t_17 = f_limit_view_marks((v8 - v9), (- v5), v5);
t_15 = (v9 + t_17);
break;
}
}
v10 = t_15;
if ((v10 == v9)) {
continue;
}
int64_t t_18 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_5, 0)) tn_panic(1, 16240345862, t_18, l_5);
((float *)d_5)[t_18] = v10;
int32_t t_19 = v0->f0;
if (__builtin_expect(t_19 == 0, 0)) tn_panic(2, 16240345863, 0, 0);
v11 = (v7 % t_19);
int32_t t_20 = v0->f0;
if (__builtin_expect(t_20 == 0, 0)) tn_panic(2, 16240345864, 0, 0);
v12 = (v7 / t_20);
int32_t t_21 = (v11 - 2);
int32_t t_22 = 0 > t_21 ? 0 : t_21;
v13 = (t_22 / 32);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_23), 0)) tn_panic(217, 16240345866, 0, 0);
int32_t t_24 = v0->f0;
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 16240345866, 0, 0);
int32_t t_26 = t_25 < t_23 ? t_25 : t_23;
v14 = (t_26 / 32);
int32_t t_27 = (v12 - 2);
int32_t t_28 = 0 > t_27 ? 0 : t_27;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v12, 2, &t_29), 0)) tn_panic(217, 16240345867, 0, 0);
int32_t t_30 = v0->f1;
int32_t t_31; if (__builtin_expect(__builtin_sub_overflow(t_30, 1, &t_31), 0)) tn_panic(217, 16240345867, 0, 0);
int32_t t_32 = t_31 < t_29 ? t_31 : t_29;
int32_t t_33 = ((t_32 / 32) + 1);
int32_t t_34 = (t_28 / 32);
{
for (v15 = t_34; v15 < t_33; v15++) {
int32_t t_35 = (v14 + 1);
{
for (v16 = v13; v16 < t_35; v16++) {
tn_arr * t_36 = v0->f2;
int32_t t_37 = v0->f0;
int32_t t_38 = f_pieces_view_marks(t_37);
int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(v15, t_38, &t_39), 0)) tn_panic(217, 16240345868, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, v16, &t_40), 0)) tn_panic(217, 16240345868, 0, 0);
int64_t t_41 = (int64_t)t_40;
tn_arr * t_42 = v0->f2;
int32_t t_43 = v0->f0;
int32_t t_44 = f_pieces_view_marks(t_43);
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(v15, t_44, &t_45), 0)) tn_panic(217, 16240345868, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_45, v16, &t_46), 0)) tn_panic(217, 16240345868, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16240345868, t_47, t_42->len);
int32_t t_48 = ((tn_u8 *)t_42->p)[t_47];
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16240345868, t_41, t_36->len);
((tn_u8 *)t_36->p)[t_41] = (t_48 | 1);
}

}

}

}

}

}

}
static tn_arr * f_in_view_view_marks_n(S_view_marks2_MarkPieces * v0, tn_arr * v1, float v2, float v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
int32_t v14;
int32_t v15;
int32_t v16;
uint8_t v17;
S_vec3 v18;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5158, 16240345875);
v4 = t_1;
tn_arr * t_2 = tn_arr_new(0, sizeof(S_vec3), 16240345877);
v5 = t_2;
{
for (v6 = 0; v6 < 5; v6++) {
v7 = (v6 / 2);
float t_3;
uint8_t t_4 = ((v6 % 2) == 0);
switch (t_4) {
case INT64_C(1):
{
t_3 = (1.0f);
break;
}
default: {
t_3 = (-1.0f);
break;
}
}
v8 = t_3;
float t_5;
uint8_t t_6 = (v6 == 4);
switch (t_6) {
case INT64_C(1):
{
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345881, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
t_5 = t_8;
break;
}
default: {
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345881, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int64_t t_11 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345881, t_11, v1->len);
float t_12 = ((float *)v1->p)[t_11];
t_5 = (t_10 + (v8 * t_12));
break;
}
}
v9 = t_5;
float t_13;
uint8_t t_14 = (v6 == 4);
switch (t_14) {
case INT64_C(1):
{
int64_t t_15 = (int64_t)7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345882, t_15, v1->len);
float t_16 = ((float *)v1->p)[t_15];
t_13 = t_16;
break;
}
default: {
int64_t t_17 = (int64_t)7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345882, t_17, v1->len);
float t_18 = ((float *)v1->p)[t_17];
int64_t t_19 = ((int64_t)4 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345882, t_19, v1->len);
float t_20 = ((float *)v1->p)[t_19];
t_13 = (t_18 + (v8 * t_20));
break;
}
}
v10 = t_13;
float t_21;
uint8_t t_22 = (v6 == 4);
switch (t_22) {
case INT64_C(1):
{
int64_t t_23 = (int64_t)11;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345883, t_23, v1->len);
float t_24 = ((float *)v1->p)[t_23];
t_21 = t_24;
break;
}
default: {
int64_t t_25 = (int64_t)11;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345883, t_25, v1->len);
float t_26 = ((float *)v1->p)[t_25];
int64_t t_27 = ((int64_t)8 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345883, t_27, v1->len);
float t_28 = ((float *)v1->p)[t_27];
t_21 = (t_26 + (v8 * t_28));
break;
}
}
v11 = t_21;
float t_29;
uint8_t t_30 = (v6 == 4);
switch (t_30) {
case INT64_C(1):
{
int64_t t_31 = (int64_t)15;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345884, t_31, v1->len);
float t_32 = ((float *)v1->p)[t_31];
t_29 = t_32;
break;
}
default: {
int64_t t_33 = (int64_t)15;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345884, t_33, v1->len);
float t_34 = ((float *)v1->p)[t_33];
int64_t t_35 = ((int64_t)12 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 16240345884, t_35, v1->len);
float t_36 = ((float *)v1->p)[t_35];
t_29 = (t_34 + (v8 * t_36));
break;
}
}
v12 = t_29;
float t_37 = tn_max_f32((v9 * ((float)32)), (0.0f));
float t_38 = tn_max_f32((v10 * v2), (v10 * v3));
float t_39 = tn_max_f32((v11 * ((float)32)), (0.0f));
v13 = (((v12 + t_37) + t_38) + t_39);
S_vec3 t_40 = f_shader_new_vec3_float_float_float(v9, v11, v13);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_vec3));
((S_vec3 *)v5->p)[v5->len++] = t_40;
}

}

int32_t t_41 = v0->f0;
int32_t t_42 = f_pieces_view_marks(t_41);
v14 = t_42;
int32_t t_43 = v0->f1;
int32_t t_44 = f_pieces_view_marks(t_43);
int32_t t_45 = t_44;
{
for (v15 = 0; v15 < t_45; v15++) {
int32_t t_46 = v14;
{
for (v16 = 0; v16 < t_46; v16++) {
v17 = 1;
tn_arr * t_47 = v5;
int32_t t_48 = t_47->len;
for (int64_t it_47 = 0; it_47 < t_48; it_47++) {
v18 = ((S_vec3 *)t_47->p)[it_47];
float t_49 = v18.f0;
int32_t t_50; if (__builtin_expect(__builtin_mul_overflow(v16, 32, &t_50), 0)) tn_panic(217, 16240345893, 0, 0);
float t_51 = v18.f1;
int32_t t_52; if (__builtin_expect(__builtin_mul_overflow(v15, 32, &t_52), 0)) tn_panic(217, 16240345893, 0, 0);
float t_53 = v18.f2;
if (((uint8_t)tn_lt_f32((((t_49 * ((float)t_50)) + (t_51 * ((float)t_52))) + t_53), (0.0f)))) {
v17 = 0;
}
}


if (v17) {
int32_t t_54; if (__builtin_expect(__builtin_mul_overflow(v15, v14, &t_54), 0)) tn_panic(217, 16240345895, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, v16, &t_55), 0)) tn_panic(217, 16240345895, 0, 0);
tn_del_alive(v4, 0, 16240345895);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
((int32_t *)v4->p)[v4->len++] = t_55;
}
}

}

}

}

return v4;
}
static void f_grain_view_marks_n(int32_t v0, uint8_t v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
float v8;
int32_t v9;
int32_t v10;
float v11;
float v12;
float v13;
S_vec2 v14;
double v15;
double v16;
float v17;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_new(0, sizeof(S_vec2), 16240345903);
v3 = t_2;
{
for (v4 = 0; v4 < 36; v4++) {
v5 = ((v4 % 6) - 1);
v6 = ((v4 / 6) - 1);
int32_t t_3 = (v5 + 4);
int32_t t_4 = (v6 + 4);
float t_5 = f_chance_view_marks((t_3 % 4), (t_4 % 4), 7);
v7 = t_5;
int32_t t_6 = (v5 + 4);
int32_t t_7 = (v6 + 4);
float t_8 = f_chance_view_marks((t_6 % 4), (t_7 % 4), 9);
v8 = t_8;
S_vec2 t_9 = f_shader_new_vec2_float_float(((((((float)v5) + (0.2f)) + ((0.6f) * v7)) * ((float)v0)) / (4.0f)), ((((((float)v6) + (0.2f)) + ((0.6f) * v8)) * ((float)v0)) / (4.0f)));
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_vec2));
((S_vec2 *)v3->p)[v3->len++] = t_9;
}

}

int32_t t_10 = v0;
int64_t l_11 = v2->len; void *d_11 = (void *)v2->p;
{
for (v9 = 0; v9 < t_10; v9++) {
int32_t t_12 = v0;
{
for (v10 = 0; v10 < t_12; v10++) {
v11 = (0.0f);
if (v1) {
v12 = (9.0f);
v13 = (9.0f);
tn_arr * t_13 = v3;
int32_t t_14 = t_13->len;
for (int64_t it_13 = 0; it_13 < t_14; it_13++) {
v14 = ((S_vec2 *)t_13->p)[it_13];
float t_15 = v14.f0;
v15 = ((double)(((float)v10) - t_15));
float t_16 = v14.f1;
v16 = ((double)(((float)v9) - t_16));
double t_17 = sqrt(((v15 * v15) + (v16 * v16)));
v17 = ((float)t_17);
if (((uint8_t)tn_lt_f32(v17, v12))) {
v13 = v12;
v12 = v17;
} else {
if (((uint8_t)tn_lt_f32(v17, v13))) {
v13 = v17;
}
}
}


float t_18 = f_limit_view_marks(((v13 - v12) / (((float)v0) * (0.05f))), (0.0f), (1.0f));
float t_19 = f_chance_view_marks(v10, v9, 3);
v11 = (((0.62f) + ((0.38f) * t_18)) - ((0.08f) * t_19));
} else {
float t_20 = f_chance_view_marks((v10 / 2), (v9 / 2), 5);
float t_21 = f_chance_view_marks(v10, v9, 11);
v11 = (((0.86f) + ((0.14f) * t_20)) - ((0.06f) * t_21));
}
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v9, v0, &t_22), 0)) tn_panic(217, 16240345928, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v10, &t_23), 0)) tn_panic(217, 16240345928, 0, 0);
int64_t t_24 = (int64_t)t_23;
float t_25 = f_limit_view_marks(v11, (0.0f), (1.0f));
int32_t t_26 = tn_f2i32((t_25 * (255.0f)));
int64_t t_27 = ((((int64_t)((int64_t)t_26)) * INT64_C(65793)) | INT64_C(4278190080));
if (__builtin_expect((uint32_t)t_27 != t_27, 0)) tn_panic(17, 16240345928, t_27, 5);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_11, 0)) tn_panic(1, 16240345928, t_24, l_11);
((uint32_t *)d_11)[t_24] = t_27;
}

}

}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline int32_t f__cell_view_orb_marks(S_view_orb_marks_OrbFace * v0, int32_t v1, int32_t v2) {
int32_t t_1 = v0->f2;
int32_t t_2 = v0->f3;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v2, t_2, &t_3), 0)) tn_panic(217, 16257122326, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_1, t_3, &t_4), 0)) tn_panic(217, 16257122326, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, v1, &t_5), 0)) tn_panic(217, 16257122326, 0, 0);
return t_5;
}
static inline S_vec3 f__on_view_orb_marks(S_view_orb_marks_OrbFace * v0, int32_t v1, int32_t v2, float v3, float v4, float v5) {
S_view_planet_Orb * v6;
float v7;
float v8;
S_vec3 v9;
S_view_planet_Orb * t_1 = v0->f0;
v6 = t_1;
v7 = (((float)v1) + v3);
v8 = (((float)v2) + v4);
int32_t t_2 = v6->f0;
int32_t t_3 = v0->f1;
S_vec3 t_4 = f_way_to(t_2, t_3, v7, v8);
v9 = t_4;
float t_5 = v6->f2;
int32_t t_6 = v0->f1;
float t_7 = f_height_on(v6, t_6, v7, v8);
S_vec3 t_8 = f_shader_mul_vec3_float(v9, (t_5 + t_7));
S_vec3 t_9 = f_shader_mul_vec3_float(v9, v5);
S_vec3 t_10 = f_shader_add_vec3_vec3(t_8, t_9);
return t_10;
}
static inline S_vec3 f__up_view_orb_marks(S_view_orb_marks_OrbFace * v0, int32_t v1, int32_t v2, float v3, float v4) {
S_view_planet_Orb * t_1 = v0->f0;
int32_t t_2 = t_1->f0;
int32_t t_3 = v0->f1;
S_vec3 t_4 = f_way_to(t_2, t_3, (((float)v1) + v3), (((float)v2) + v4));
return t_4;
}
static void f__floor_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbFace * v1, int32_t v2, int32_t v3, float v4, float v5, float v6, float v7, float v8, S_vec3 v9, int64_t v10) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t_1 = f__on_view_orb_marks(v1, v2, v3, v4, v5, v8);
S_vec3 t_2 = f__on_view_orb_marks(v1, v2, v3, v6, v5, v8);
S_vec3 t_3 = f__on_view_orb_marks(v1, v2, v3, v6, v7, v8);
S_vec3 t_4 = f__on_view_orb_marks(v1, v2, v3, v4, v7, v8);
tn_ks = ks; tn_ksd = 0;
f_quad_view_marks(v0, t_1, t_2, t_3, t_4, v9, v10);
}
static void f_territory_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_orb_marks_OrbFace * v2, tn_arr * v3, tn_arr * v4, S_view_marks2_LandLook v5, tn_arr * v6, S_ivec4 v7) {
float v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
S_vec3 v13;
S_vec3 v14;
int32_t v15;
int32_t v16;
S_vec4 v17;
float v18;
float v19;
int64_t v20;
int64_t v21;
float v22;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v5.f1;
float t_2 = f_limit_view_marks(t_1, (0.02f), (0.5f));
v8 = t_2;
int32_t t_3 = v7.f1;
int32_t t_4 = v7.f3;
int32_t t_5 = t_4;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
int64_t l_8 = v6->len; void *d_8 = (void *)v6->p;
{
for (v9 = t_3; v9 < t_5; v9++) {
int32_t t_9 = v7.f0;
int32_t t_10 = v7.f2;
int32_t t_11 = t_10;
{
for (v10 = t_9; v10 < t_11; v10++) {
int32_t t_12 = f__cell_view_orb_marks(v2, v10, v9);
v11 = t_12;
int64_t t_13 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_6, 0)) tn_panic(1, 16257122348, t_13, l_6);
int32_t t_14 = ((tn_u8 *)d_6)[t_13];
v12 = t_14;
uint8_t t_15 = (v12 == 0);
if (!t_15) {
int64_t t_16 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_7, 0)) tn_panic(1, 16257122349, t_16, l_7);
int32_t t_17 = ((tn_u8 *)d_7)[t_16];
t_15 = (t_17 != 0);
}
if (t_15) {
continue;
}
S_vec3 t_18 = f__up_view_orb_marks(v2, v10, v9, (0.5f), (0.5f));
v13 = t_18;
int64_t t_19 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_8, 0)) tn_panic(1, 16257122351, t_19, l_8);
S_vec3 t_20 = ((S_vec3 *)d_8)[t_19];
v14 = t_20;
float t_21 = v5.f0;
if ((t_21 > (0.001f))) {
float t_22 = v5.f0;
int64_t t_23 = f_paint_view_marks(v14, t_22);
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v2, v10, v9, (0.0f), (0.0f), (1.0f), (1.0f), (0.06f), v13, t_23);
}
int64_t t_24 = v11;
int64_t t_25 = 8;
int64_t t_26 = t_24 * t_25;
int64_t t_27 = INT64_C(0) + t_26;
{
for (v15 = 0; v15 < 4; v15++) {
tn_arr * t_28 = v2->f4;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v11, 8, &t_29), 0)) tn_panic(217, 16257122354, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, v15, &t_30), 0)) tn_panic(217, 16257122354, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16257122354, t_31, t_28->len);
int32_t t_32 = ((int32_t *)t_28->p)[t_31];
v16 = t_32;
uint8_t t_33 = (v16 < 0);
if (!t_33) {
int64_t t_34 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_6, 0)) tn_panic(1, 16257122355, t_34, l_6);
int32_t t_35 = ((tn_u8 *)d_6)[t_34];
t_33 = (t_35 == v12);
}
if (t_33) {
continue;
}
S_vec4 t_36 = f__edge_view_orb_marks(v15);
v17 = t_36;
int32_t t_37 = f_side_view_marks(v15);
v18 = ((- ((float)t_37)) * v8);
int32_t t_38 = f_ahead_view_marks(v15);
v19 = ((- ((float)t_38)) * v8);
S_vec3 t_39 = f_shader_mul_vec3_float(v14, (0.55f));
S_vec3 t_40 = f_shader_new_vec3_float_float_float((0.45f), (0.45f), (0.45f));
S_vec3 t_41 = f_shader_add_vec3_vec3(t_39, t_40);
int64_t t_42 = f_paint_view_marks(t_41, (0.95f));
v20 = t_42;
int64_t t_43 = f_paint_view_marks(v14, (0.05f));
v21 = t_43;
v22 = ((0.06f) + (0.005f));
float t_44 = v17.f0;
float t_45 = v17.f1;
S_vec3 t_46 = f__on_view_orb_marks(v2, v10, v9, t_44, t_45, v22);
float t_47 = v17.f2;
float t_48 = v17.f3;
S_vec3 t_49 = f__on_view_orb_marks(v2, v10, v9, t_47, t_48, v22);
float t_50 = v17.f2;
float t_51 = v17.f3;
S_vec3 t_52 = f__on_view_orb_marks(v2, v10, v9, (t_50 + v18), (t_51 + v19), v22);
float t_53 = v17.f0;
float t_54 = v17.f1;
S_vec3 t_55 = f__on_view_orb_marks(v2, v10, v9, (t_53 + v18), (t_54 + v19), v22);
tn_ks = ks; tn_ksd = 0;
f_quad4(v1, t_46, t_49, t_52, t_55, v13, v20, v20, v21, v21);
}

}

}

}

}

}

}
static inline S_vec4 f__edge_view_orb_marks(int32_t v0) {
S_vec4 t_1;
uint8_t t_2 = (v0 == 0);
switch (t_2) {
case INT64_C(1):
{
S_vec4 t_3 = f_shader_new_vec4_float_float_float_float((1.0f), (0.0f), (1.0f), (1.0f));
t_1 = t_3;
break;
}
default: {
S_vec4 t_4;
uint8_t t_5 = (v0 == 1);
switch (t_5) {
case INT64_C(1):
{
S_vec4 t_6 = f_shader_new_vec4_float_float_float_float((0.0f), (0.0f), (0.0f), (1.0f));
t_4 = t_6;
break;
}
default: {
S_vec4 t_7;
uint8_t t_8 = (v0 == 2);
switch (t_8) {
case INT64_C(1):
{
S_vec4 t_9 = f_shader_new_vec4_float_float_float_float((0.0f), (1.0f), (1.0f), (1.0f));
t_7 = t_9;
break;
}
default: {
S_vec4 t_10 = f_shader_new_vec4_float_float_float_float((0.0f), (0.0f), (1.0f), (0.0f));
t_7 = t_10;
break;
}
}
t_4 = t_7;
break;
}
}
t_1 = t_4;
break;
}
}
return t_1;
}
static void f_dig_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_marks2_MarkMesh * v2, S_view_orb_marks_OrbRocks * v3, S_ivec4 v4) {
S_view_orb_marks_OrbFace * v5;
float v6;
int32_t v7;
int32_t v8;
int32_t v9;
S_view_marks2_RockLook v10;
int32_t v11;
S_vec3 v12;
int32_t v13;
int32_t v14;
int32_t v15;
float v16;
float v17;
float v18;
float v19;
S_vec3 v20;
S_vec4 v21;
int32_t v22;
int32_t v23;
S_vec2 v24;
float v25;
int32_t v26;
S_vec2 v27;
float v28;
float v29;
S_vec3 v30;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_orb_marks_OrbFace * t_1 = v3->f0;
v5 = t_1;
float t_2;
uint8_t t_3 = v3->f4;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
t_2 = (0.09f);
break;
}
default: {
t_2 = (0.0f);
break;
}
}
v6 = t_2;
int32_t t_5 = v4.f1;
int32_t t_6 = v4.f3;
int32_t t_7 = t_6;
{
for (v7 = t_5; v7 < t_7; v7++) {
int32_t t_8 = v4.f0;
int32_t t_9 = v4.f2;
int32_t t_10 = t_9;
{
for (v8 = t_8; v8 < t_10; v8++) {
int32_t t_11 = f__cell_view_orb_marks(v5, v8, v7);
v9 = t_11;
tn_arr * t_12 = v3->f2;
int64_t t_13 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16257122388, t_13, t_12->len);
int32_t t_14 = ((tn_u8 *)t_12->p)[t_13];
if ((t_14 == 0)) {
continue;
}
tn_arr * t_15 = v3->f1;
tn_arr * t_16 = v3->f2;
int64_t t_17 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16257122389, t_17, t_16->len);
int32_t t_18 = ((tn_u8 *)t_16->p)[t_17];
tn_arr * t_19 = v3->f1;
int32_t t_20 = t_19->len;
int32_t t_21 = t_20 < t_18 ? t_20 : t_18;
int64_t t_22 = ((int64_t)t_21 - (int64_t)1);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16257122389, t_22, t_15->len);
S_view_marks2_RockLook t_23 = ((S_view_marks2_RockLook *)t_15->p)[t_22];
v10 = t_23;
int32_t t_24 = v5->f1;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(t_24, 4099, &t_25), 0)) tn_panic(217, 16257122390, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v8, &t_26), 0)) tn_panic(217, 16257122390, 0, 0);
v11 = t_26;
uint8_t t_27 = v3->f4;
S_vec3 t_28 = f_tone(v10, v11, v7, t_27);
v12 = t_28;
v13 = 0;
int64_t t_29 = v9;
int64_t t_30 = 8;
int64_t t_31 = t_29 * t_30;
int64_t t_32 = INT64_C(0) + t_31;
tn_arr *r_33 = v5->f4; int64_t l_33 = r_33 ? r_33->len : 0; void *d_33 = r_33 ? r_33->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_31 == (int32_t)t_31 && tn_fits_int(t_32, 0, 4) && tn_fits(t_32, 0, 4, l_33), 1), 1, 1.0)) {
for (v14 = 0; v14 < 4; v14++) {
int32_t t_34 = ((int32_t *)d_33)[(((int64_t)v9 * (int64_t)8) + (int64_t)v14)];
v15 = t_34;
uint8_t t_35 = (v15 >= 0);
if (t_35) {
tn_arr * t_36 = v3->f2;
int64_t t_37 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16257122395, t_37, t_36->len);
int32_t t_38 = ((tn_u8 *)t_36->p)[t_37];
t_35 = (t_38 == 0);
}
if (t_35) {
v13 = (v13 | ((int32_t)((uint32_t)1 << (v14 & 31))));
}
}
} else {
for (v14 = 0; v14 < 4; v14++) {
tn_arr * t_39 = v5->f4;
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v9, 8, &t_40), 0)) tn_panic(217, 16257122394, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, v14, &t_41), 0)) tn_panic(217, 16257122394, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16257122394, t_42, t_39->len);
int32_t t_43 = ((int32_t *)t_39->p)[t_42];
v15 = t_43;
uint8_t t_44 = (v15 >= 0);
if (t_44) {
tn_arr * t_45 = v3->f2;
int64_t t_46 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16257122395, t_46, t_45->len);
int32_t t_47 = ((tn_u8 *)t_45->p)[t_46];
t_44 = (t_47 == 0);
}
if (t_44) {
v13 = (v13 | ((int32_t)((uint32_t)1 << (v14 & 31))));
}
}

}

float t_48;
uint8_t t_49 = ((v13 & 2) != 0);
switch (t_49) {
case INT64_C(1):
{
t_48 = v6;
break;
}
default: {
t_48 = (0.0f);
break;
}
}
v16 = t_48;
float t_50;
uint8_t t_51 = ((v13 & 1) != 0);
switch (t_51) {
case INT64_C(1):
{
t_50 = v6;
break;
}
default: {
t_50 = (0.0f);
break;
}
}
v17 = ((1.0f) - t_50);
float t_52;
uint8_t t_53 = ((v13 & 8) != 0);
switch (t_53) {
case INT64_C(1):
{
t_52 = v6;
break;
}
default: {
t_52 = (0.0f);
break;
}
}
v18 = t_52;
float t_54;
uint8_t t_55 = ((v13 & 4) != 0);
switch (t_55) {
case INT64_C(1):
{
t_54 = v6;
break;
}
default: {
t_54 = (0.0f);
break;
}
}
v19 = ((1.0f) - t_54);
S_vec3 t_56 = f__up_view_orb_marks(v5, v8, v7, (0.5f), (0.5f));
v20 = t_56;
float t_57 = v3->f3;
S_vec3 t_58 = f__on_view_orb_marks(v5, v8, v7, v16, v18, t_57);
float t_59 = v3->f3;
S_vec3 t_60 = f__on_view_orb_marks(v5, v8, v7, v17, v18, t_59);
float t_61 = v3->f3;
S_vec3 t_62 = f__on_view_orb_marks(v5, v8, v7, v17, v19, t_61);
float t_63 = v3->f3;
S_vec3 t_64 = f__on_view_orb_marks(v5, v8, v7, v16, v19, t_63);
int64_t t_65 = f_corner_tone(v10, v12, v11, v7);
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_66), 0)) tn_panic(217, 16257122404, 0, 0);
int64_t t_67 = f_corner_tone(v10, v12, t_66, v7);
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_68), 0)) tn_panic(217, 16257122404, 0, 0);
int64_t t_69 = f_corner_tone(v10, v12, t_68, (v7 + 1));
int64_t t_70 = f_corner_tone(v10, v12, v11, (v7 + 1));
tn_ks = ks; tn_ksd = 0;
f_quad4(v0, t_58, t_60, t_62, t_64, v20, t_65, t_67, t_69, t_70);
S_vec4 t_71 = f_shader_new_vec4_float_float_float_float(v16, v18, v17, v19);
v21 = t_71;
{
for (v22 = 0; v22 < 4; v22++) {
if ((((v13 >> (v22 & 31)) & 1) != 0)) {
tn_ks = ks; tn_ksd = 0;
f__wall_view_orb_marks(v0, v1, v3, v10, v8, v7, v22, v21, v6, v12, v20);
}
}

}

uint8_t t_72 = v3->f4;
uint8_t t_73 = (!t_72);
if (!t_73) {
int32_t t_74 = v10.f6;
t_73 = (t_74 == 0);
}
if (t_73) {
continue;
}
int32_t t_75 = v10.f6;
if ((t_75 == 1)) {
{
for (v23 = 0; v23 < 4; v23++) {
S_vec2 t_76 = f_place_view_marks(v11, v7, v23, 61, v21, (0.12f));
v24 = t_76;
float t_77 = f_chance_view_marks(v11, v7, (81 + v23));
v25 = ((0.08f) + ((0.08f) * t_77));
float t_78 = v3->f3;
float t_79 = f_chance_view_marks(v11, v7, (91 + v23));
S_vec3 t_80 = f_vein(v10);
S_vec3 t_81 = f_vein(v10);
S_vec3 t_82 = f_shader_mul_vec3_float(t_81, (1.15f));
tn_ks = ks; tn_ksd = 0;
f__pyramid(v1, v5, v8, v7, v24, (t_78 + (0.006f)), v25, (0.045f), ((6.283f) * t_79), (0.0f), t_80, t_82);
}

}

} else {
{
for (v26 = 0; v26 < 3; v26++) {
S_vec2 t_83 = f_place_view_marks(v11, v7, v26, 101, v21, (0.18f));
v27 = t_83;
float t_84 = f_chance_view_marks(v11, v7, (121 + v26));
v28 = ((0.07f) + ((0.05f) * t_84));
float t_85 = f_chance_view_marks(v11, v7, (131 + v26));
v29 = ((0.22f) + ((0.25f) * t_85));
S_vec3 t_86 = f_vein(v10);
float t_87 = f_chance_view_marks(v11, v7, (151 + v26));
S_vec3 t_88 = f_shader_mul_vec3_float(t_86, ((0.85f) + ((0.3f) * t_87)));
v30 = t_88;
float t_89 = v3->f3;
float t_90 = f_chance_view_marks(v11, v7, (141 + v26));
S_vec3 t_91 = f_shader_mul_vec3_float(v30, (0.7f));
S_vec3 t_92 = f_shader_mul_vec3_float(v30, (1.2f));
tn_ks = ks; tn_ksd = 0;
f__pyramid(v2, v5, v8, v7, v27, (t_89 - (0.01f)), v28, v29, ((6.283f) * t_90), (0.08f), t_91, t_92);
}

}

}
}

}

}

}

}
static void f__wall_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_marks2_MarkMesh * v1, S_view_orb_marks_OrbRocks * v2, S_view_marks2_RockLook v3, int32_t v4, int32_t v5, int32_t v6, S_vec4 v7, float v8, S_vec3 v9, S_vec3 v10) {
S_view_orb_marks_OrbFace * v11;
S_vec4 v12;
float v13;
S_vec3 v14;
S_vec3 v15;
S_vec3 v16;
S_vec3 v17;
S_vec3 v18;
S_vec3 v19;
int64_t v20;
int64_t v21;
int32_t v22;
float v23;
float v24;
int32_t v25;
float v26;
float v27;
float v28;
float v29;
float v30;
S_vec3 v31;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_orb_marks_OrbFace * t_1 = v2->f0;
v11 = t_1;
S_vec4 t_2 = f__edge_view_orb_marks(v6);
v12 = t_2;
float t_3 = v2->f3;
v13 = (t_3 - (v8 * (0.9f)));
float t_4 = v12.f0;
float t_5 = v12.f1;
S_vec3 t_6 = f__on_view_orb_marks(v11, v4, v5, t_4, t_5, v13);
v14 = t_6;
float t_7 = v12.f2;
float t_8 = v12.f3;
S_vec3 t_9 = f__on_view_orb_marks(v11, v4, v5, t_7, t_8, v13);
v15 = t_9;
float t_10 = v12.f0;
float t_11 = v12.f2;
float t_12 = v12.f1;
float t_13 = v12.f3;
S_vec3 t_14 = f__on_view_orb_marks(v11, v4, v5, ((t_10 + t_11) * (0.5f)), ((t_12 + t_13) * (0.5f)), (0.0f));
S_vec3 t_15 = f__on_view_orb_marks(v11, v4, v5, (0.5f), (0.5f), (0.0f));
S_vec3 t_16 = f_shader_sub_vec3_vec3(t_14, t_15);
v16 = t_16;
float t_17 = f_shader_fn_dot_vec3_vec3(v16, v10);
S_vec3 t_18 = f_shader_mul_vec3_float(v10, t_17);
S_vec3 t_19 = f_shader_sub_vec3_vec3(v16, t_18);
S_vec3 t_20 = f_unit_view_marks(t_19);
v17 = t_20;
if (((uint8_t)tn_lt_f32((0.0f), v8))) {
float t_21 = v12.f2;
float t_22 = v7.f0;
float t_23 = v7.f2;
float t_24 = f_limit_view_marks(t_21, t_22, t_23);
float t_25 = v12.f3;
float t_26 = v7.f1;
float t_27 = v7.f3;
float t_28 = f_limit_view_marks(t_25, t_26, t_27);
float t_29 = v2->f3;
S_vec3 t_30 = f__on_view_orb_marks(v11, v4, v5, t_24, t_28, t_29);
v18 = t_30;
float t_31 = v12.f0;
float t_32 = v7.f0;
float t_33 = v7.f2;
float t_34 = f_limit_view_marks(t_31, t_32, t_33);
float t_35 = v12.f1;
float t_36 = v7.f1;
float t_37 = v7.f3;
float t_38 = f_limit_view_marks(t_35, t_36, t_37);
float t_39 = v2->f3;
S_vec3 t_40 = f__on_view_orb_marks(v11, v4, v5, t_34, t_38, t_39);
v19 = t_40;
S_vec3 t_41 = f_shader_add_vec3_vec3(v17, v10);
S_vec3 t_42 = f_unit_view_marks(t_41);
S_vec3 t_43 = f_shader_mul_vec3_float(v9, (0.92f));
int64_t t_44 = f_paint_view_marks(t_43, (1.0f));
tn_ks = ks; tn_ksd = 0;
f_quad_view_marks(v0, v14, v15, v18, v19, t_42, t_44);
}
S_vec3 t_45 = f_shader_mul_vec3_float(v9, (0.72f));
int64_t t_46 = f_paint_view_marks(t_45, (1.0f));
v20 = t_46;
S_vec3 t_47 = f_shader_mul_vec3_float(v9, (0.5f));
int64_t t_48 = f_paint_view_marks(t_47, (1.0f));
v21 = t_48;
float t_49 = v12.f2;
float t_50 = v12.f3;
S_vec3 t_51 = f__on_view_orb_marks(v11, v4, v5, t_49, t_50, (-0.05f));
float t_52 = v12.f0;
float t_53 = v12.f1;
S_vec3 t_54 = f__on_view_orb_marks(v11, v4, v5, t_52, t_53, (-0.05f));
tn_ks = ks; tn_ksd = 0;
f_quad4(v0, v14, v15, t_51, t_54, v17, v20, v20, v21, v21);
int32_t t_55 = v3.f6;
uint8_t t_56 = (t_55 != 1);
if (!t_56) {
uint8_t t_57 = v2->f4;
t_56 = (!t_57);
}
if (t_56) {
return;
}
int32_t t_58 = v11->f1;
int32_t t_59; if (__builtin_expect(__builtin_mul_overflow(t_58, 4099, &t_59), 0)) tn_panic(217, 16257122448, 0, 0);
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(t_59, v4, &t_60), 0)) tn_panic(217, 16257122448, 0, 0);
v22 = t_60;
float t_61 = v12.f2;
float t_62 = v12.f0;
v23 = ((t_61 - t_62) * (0.09f));
float t_63 = v12.f3;
float t_64 = v12.f1;
v24 = ((t_63 - t_64) * (0.09f));
{
for (v25 = 0; v25 < 2; v25++) {
int32_t t_65; if (__builtin_expect(__builtin_mul_overflow(v22, 4, &t_65), 0)) tn_panic(217, 16257122452, 0, 0);
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(t_65, v6, &t_66), 0)) tn_panic(217, 16257122452, 0, 0);
float t_67 = f_chance_view_marks(t_66, v5, (31 + v25));
v26 = ((0.2f) + ((0.6f) * t_67));
int32_t t_68; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_68), 0)) tn_panic(217, 16257122453, 0, 0);
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(t_68, v6, &t_69), 0)) tn_panic(217, 16257122453, 0, 0);
float t_70 = f_chance_view_marks(v22, t_69, (41 + v25));
v27 = ((0.12f) + ((0.15f) * t_70));
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v22, v6, &t_71), 0)) tn_panic(217, 16257122454, 0, 0);
float t_72 = f_chance_view_marks(t_71, v5, (51 + v25));
v28 = ((0.1f) + ((v13 - (0.3f)) * t_72));
float t_73 = v12.f0;
float t_74 = v12.f2;
float t_75 = v12.f0;
v29 = (t_73 + ((t_74 - t_75) * v26));
float t_76 = v12.f1;
float t_77 = v12.f3;
float t_78 = v12.f1;
v30 = (t_76 + ((t_77 - t_78) * v26));
S_vec3 t_79 = f_shader_mul_vec3_float(v17, (0.012f));
v31 = t_79;
S_vec3 t_80 = f__on_view_orb_marks(v11, v4, v5, (v29 - v23), (v30 - v24), v28);
S_vec3 t_81 = f_shader_add_vec3_vec3(t_80, v31);
S_vec3 t_82 = f__on_view_orb_marks(v11, v4, v5, (v29 + v23), (v30 + v24), (v28 + (v27 * (0.4f))));
S_vec3 t_83 = f_shader_add_vec3_vec3(t_82, v31);
S_vec3 t_84 = f__on_view_orb_marks(v11, v4, v5, (v29 + v23), (v30 + v24), (v28 + v27));
S_vec3 t_85 = f_shader_add_vec3_vec3(t_84, v31);
S_vec3 t_86 = f__on_view_orb_marks(v11, v4, v5, (v29 - v23), (v30 - v24), (v28 + (v27 * (0.6f))));
S_vec3 t_87 = f_shader_add_vec3_vec3(t_86, v31);
S_vec3 t_88 = f_vein(v3);
int64_t t_89 = f_paint_view_marks(t_88, (1.0f));
tn_ks = ks; tn_ksd = 0;
f_quad_view_marks(v1, t_81, t_83, t_85, t_87, v17, t_89);
}

}

}
static void f__pyramid(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbFace * v1, int32_t v2, int32_t v3, S_vec2 v4, float v5, float v6, float v7, float v8, float v9, S_vec3 v10, S_vec3 v11) {
S_vec3 v12;
S_vec3 v13;
S_vec3 v14;
S_vec3 v15;
float v16;
float v17;
S_vec3 v18;
int64_t v19;
int64_t v20;
int32_t v21;
S_vec3 v22;
S_vec3 v23;
S_vec3 v24;
S_vec3 v25;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v4.f0;
float t_2 = v4.f1;
S_vec3 t_3 = f__up_view_orb_marks(v1, v2, v3, t_1, t_2);
v12 = t_3;
float t_4 = v4.f0;
float t_5 = v4.f1;
S_vec3 t_6 = f__on_view_orb_marks(v1, v2, v3, t_4, t_5, v5);
v13 = t_6;
float t_7 = v4.f0;
float t_8 = tn_min_f32((t_7 + (0.2f)), (1.0f));
float t_9 = v4.f1;
S_vec3 t_10 = f__on_view_orb_marks(v1, v2, v3, t_8, t_9, v5);
float t_11 = v4.f0;
float t_12 = tn_max_f32((t_11 - (0.2f)), (0.0f));
float t_13 = v4.f1;
S_vec3 t_14 = f__on_view_orb_marks(v1, v2, v3, t_12, t_13, v5);
S_vec3 t_15 = f_shader_sub_vec3_vec3(t_10, t_14);
S_vec3 t_16 = f_unit_view_marks(t_15);
v14 = t_16;
S_vec3 t_17 = f_shader_fn_cross_vec3_vec3(v12, v14);
v15 = t_17;
v16 = (f_cos2f((v8 * (1.7f))));
v17 = (f_sin2f((v8 * (1.7f))));
S_vec3 t_18 = f_shader_mul_vec3_float(v12, v7);
S_vec3 t_19 = f_shader_add_vec3_vec3(v13, t_18);
S_vec3 t_20 = f_shader_mul_vec3_float(v14, v16);
S_vec3 t_21 = f_shader_mul_vec3_float(v15, v17);
S_vec3 t_22 = f_shader_add_vec3_vec3(t_20, t_21);
S_vec3 t_23 = f_shader_mul_vec3_float(t_22, v9);
S_vec3 t_24 = f_shader_add_vec3_vec3(t_19, t_23);
v18 = t_24;
int64_t t_25 = f_paint_view_marks(v10, (1.0f));
v19 = t_25;
int64_t t_26 = f_paint_view_marks(v11, (1.0f));
v20 = t_26;
{
for (v21 = 0; v21 < 4; v21++) {
S_vec3 t_27 = f__foot_view_orb_marks(v13, v14, v15, v8, v6, v21);
v22 = t_27;
S_vec3 t_28 = f__foot_view_orb_marks(v13, v14, v15, v8, v6, ((v21 + 1) & 3));
v23 = t_28;
S_vec3 t_29 = f_shader_sub_vec3_vec3(v23, v22);
S_vec3 t_30 = f_shader_sub_vec3_vec3(v18, v22);
S_vec3 t_31 = f_shader_fn_cross_vec3_vec3(t_29, t_30);
S_vec3 t_32 = f_unit_view_marks(t_31);
v24 = t_32;
S_vec3 t_33 = f_shader_add_vec3_vec3(v22, v23);
S_vec3 t_34 = f_shader_mul_vec3_float(t_33, (0.5f));
S_vec3 t_35 = f_shader_sub_vec3_vec3(t_34, v13);
v25 = t_35;
S_vec3 t_36;
S_vec3 t_37 = f_shader_mul_vec3_float(v12, (0.2f));
S_vec3 t_38 = f_shader_add_vec3_vec3(v25, t_37);
float t_39 = f_shader_fn_dot_vec3_vec3(v24, t_38);
uint8_t t_40 = ((uint8_t)tn_lt_f32(t_39, (0.0f)));
switch (t_40) {
case INT64_C(1):
{
S_vec3 t_41 = f_shader_mul_vec3_float(v24, (-1.0f));
t_36 = t_41;
break;
}
default: {
t_36 = v24;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f_triangle_view_marks(v0, v22, v23, v18, t_36, v19, v19, v20);
}

}

}
static inline S_vec3 f__foot_view_orb_marks(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5) {
float v6;
float v7;
v6 = (f_cosf_math((v3 + (((float)v5) * (1.5708f)))));
v7 = (f_sinf_math((v3 + (((float)v5) * (1.5708f)))));
S_vec3 t_1 = f_shader_mul_vec3_float(v1, v6);
S_vec3 t_2 = f_shader_mul_vec3_float(v2, v7);
S_vec3 t_3 = f_shader_add_vec3_vec3(t_1, t_2);
S_vec3 t_4 = f_shader_mul_vec3_float(t_3, v4);
S_vec3 t_5 = f_shader_add_vec3_vec3(v0, t_4);
return t_5;
}
static void f_wanted_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbRocks * v1, tn_arr * v2, tn_arr * v3, S_vec3 v4, S_ivec4 v5) {
S_view_orb_marks_OrbFace * v6;
int64_t v7;
float v8;
float v9;
float v10;
int32_t v11;
int32_t v12;
int32_t v13;
float v14;
S_vec3 v15;
float v16;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_orb_marks_OrbFace * t_1 = v1->f0;
v6 = t_1;
int64_t t_2 = f_paint_view_marks(v4, (0.9f));
v7 = t_2;
v8 = (0.1f);
v9 = (0.9f);
v10 = (0.07f);
int32_t t_3 = v5.f1;
int32_t t_4 = v5.f3;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
{
for (v11 = t_3; v11 < t_5; v11++) {
int32_t t_8 = v5.f0;
int32_t t_9 = v5.f2;
int32_t t_10 = t_9;
{
for (v12 = t_8; v12 < t_10; v12++) {
int32_t t_11 = f__cell_view_orb_marks(v6, v12, v11);
v13 = t_11;
int64_t t_12 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_6, 0)) tn_panic(1, 16257122501, t_12, l_6);
int32_t t_13 = ((tn_u8 *)d_6)[t_12];
uint8_t t_14 = (t_13 == 0);
if (!t_14) {
tn_arr * t_15 = v1->f2;
int64_t t_16 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16257122501, t_16, t_15->len);
int32_t t_17 = ((tn_u8 *)t_15->p)[t_16];
t_14 = (t_17 == 0);
}
if (t_14) {
continue;
}
float t_18 = v1->f3;
v14 = (t_18 + (0.012f));
S_vec3 t_19 = f__up_view_orb_marks(v6, v12, v11, (0.5f), (0.5f));
v15 = t_19;
int64_t t_20 = f_paint_view_marks(v4, (0.38f));
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, v8, v8, v9, v9, v14, v15, t_20);
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, v8, v8, v9, (v8 + v10), v14, v15, v7);
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, v8, (v9 - v10), v9, v9, v14, v15, v7);
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, v8, (v8 + v10), (v8 + v10), (v9 - v10), v14, v15, v7);
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, (v9 - v10), (v8 + v10), v9, (v9 - v10), v14, v15, v7);
int64_t t_21 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_7, 0)) tn_panic(1, 16257122509, t_21, l_7);
int32_t t_22 = ((tn_u8 *)d_7)[t_21];
if ((t_22 == 0)) {
continue;
}
int64_t t_23 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_7, 0)) tn_panic(1, 16257122510, t_23, l_7);
int32_t t_24 = ((tn_u8 *)d_7)[t_23];
v16 = (((float)t_24) / (16.0f));
S_vec3 t_25 = f_shader_new_vec3_float_float_float((0.08f), (0.055f), (0.03f));
int64_t t_26 = f_paint_view_marks(t_25, (((40.0f) + ((110.0f) * v16)) / (255.0f)));
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, (0.1f), (0.1f), (0.9f), (0.9f), (v14 + (0.006f)), v15, t_26);
S_vec3 t_27 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
int64_t t_28 = f_paint_view_marks(t_27, (0.67f));
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, (0.15f), (0.45f), (0.85f), (0.57f), (v14 + (0.01f)), v15, t_28);
int64_t t_29 = f_paint_view_marks(v4, (1.0f));
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v6, v12, v11, (0.15f), (0.45f), ((0.15f) + ((0.7f) * v16)), (0.57f), (v14 + (0.013f)), v15, t_29);
}

}

}

}

}
static void f_roads_view_orb_marks(S_view_marks2_MarkMesh * v0, S_view_orb_marks_OrbFace * v1, tn_arr * v2, S_view_marks2_WayLook v3, S_ivec4 v4) {
float v5;
float v6;
float v7;
int64_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
S_vec3 v12;
int32_t v13;
int32_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v3.f6;
float t_2 = f_limit_view_marks(t_1, (0.2f), (1.0f));
v5 = (t_2 * (0.5f));
v6 = ((0.5f) - v5);
v7 = ((0.5f) + v5);
S_vec3 t_3 = f_way_colour(v3);
float t_4 = v3.f7;
int64_t t_5 = f_paint_view_marks(t_3, t_4);
v8 = t_5;
int32_t t_6 = v4.f1;
int32_t t_7 = v4.f3;
int32_t t_8 = t_7;
int64_t l_9 = v2->len; void *d_9 = (void *)v2->p;
{
for (v9 = t_6; v9 < t_8; v9++) {
int32_t t_10 = v4.f0;
int32_t t_11 = v4.f2;
int32_t t_12 = t_11;
{
for (v10 = t_10; v10 < t_12; v10++) {
int32_t t_13 = f__cell_view_orb_marks(v1, v10, v9);
v11 = t_13;
int64_t t_14 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_9, 0)) tn_panic(1, 16257122526, t_14, l_9);
int32_t t_15 = ((tn_u8 *)d_9)[t_14];
if ((t_15 == 0)) {
continue;
}
S_vec3 t_16 = f__up_view_orb_marks(v1, v10, v9, (0.5f), (0.5f));
v12 = t_16;
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v1, v10, v9, v6, v6, v7, v7, (0.08f), v12, v8);
int64_t t_17 = v11;
int64_t t_18 = 8;
int64_t t_19 = t_17 * t_18;
int64_t t_20 = INT64_C(0) + t_19;
{
for (v13 = 0; v13 < 4; v13++) {
tn_arr * t_21 = v1->f4;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v11, 8, &t_22), 0)) tn_panic(217, 16257122530, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v13, &t_23), 0)) tn_panic(217, 16257122530, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16257122530, t_24, t_21->len);
int32_t t_25 = ((int32_t *)t_21->p)[t_24];
v14 = t_25;
uint8_t t_26 = (v14 < 0);
if (!t_26) {
int64_t t_27 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_9, 0)) tn_panic(1, 16257122531, t_27, l_9);
int32_t t_28 = ((tn_u8 *)d_9)[t_27];
t_26 = (t_28 == 0);
}
if (t_26) {
continue;
}
float t_29;
uint8_t t_30 = (v13 == 0);
switch (t_30) {
case INT64_C(1):
{
t_29 = v7;
break;
}
default: {
float t_31;
uint8_t t_32 = (v13 == 1);
switch (t_32) {
case INT64_C(1):
{
t_31 = (0.0f);
break;
}
default: {
t_31 = v6;
break;
}
}
t_29 = t_31;
break;
}
}
float t_33;
uint8_t t_34 = (v13 == 2);
switch (t_34) {
case INT64_C(1):
{
t_33 = v7;
break;
}
default: {
float t_35;
uint8_t t_36 = (v13 == 3);
switch (t_36) {
case INT64_C(1):
{
t_35 = (0.0f);
break;
}
default: {
t_35 = v6;
break;
}
}
t_33 = t_35;
break;
}
}
float t_37;
uint8_t t_38 = (v13 == 0);
switch (t_38) {
case INT64_C(1):
{
t_37 = (1.0f);
break;
}
default: {
float t_39;
uint8_t t_40 = (v13 == 1);
switch (t_40) {
case INT64_C(1):
{
t_39 = v6;
break;
}
default: {
t_39 = v7;
break;
}
}
t_37 = t_39;
break;
}
}
float t_41;
uint8_t t_42 = (v13 == 2);
switch (t_42) {
case INT64_C(1):
{
t_41 = (1.0f);
break;
}
default: {
float t_43;
uint8_t t_44 = (v13 == 3);
switch (t_44) {
case INT64_C(1):
{
t_43 = v6;
break;
}
default: {
t_43 = v7;
break;
}
}
t_41 = t_43;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__floor_view_orb_marks(v0, v1, v10, v9, t_29, t_33, t_37, t_41, (0.08f), v12, v8);
}

}

}

}

}

}

}
static void f__again_view_orb_marks(S_view_orb_marks_OrbPieces * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
if ((v1 < 0)) {
return;
}
int32_t t_1 = v0->f0;
if (__builtin_expect(t_1 == 0, 0)) tn_panic(2, 16257122550, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow((v1 / t_1), 4, &t_2), 0)) tn_panic(217, 16257122550, 0, 0);
v3 = t_2;
int32_t t_3 = v0->f0;
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 16257122551, 0, 0);
v4 = (v1 % t_3);
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16257122552, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
uint8_t t_7 = (t_6 < 0);
if (!t_7) {
tn_arr * t_8 = v0->f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_9), 0)) tn_panic(217, 16257122552, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16257122552, t_10, t_8->len);
int32_t t_11 = ((int32_t *)t_8->p)[t_10];
t_7 = (v4 >= t_11);
}
if (t_7) {
return;
}
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_13), 0)) tn_panic(217, 16257122553, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16257122553, t_14, t_12->len);
int32_t t_15 = ((int32_t *)t_12->p)[t_14];
int32_t t_16 = f_pieces_view_marks(t_15);
v5 = t_16;
tn_arr * t_17 = v0->f1;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16257122554, t_18, t_17->len);
int32_t t_19 = ((int32_t *)t_17->p)[t_18];
tn_arr * t_20 = v0->f1;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_21), 0)) tn_panic(217, 16257122554, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16257122554, t_22, t_20->len);
int32_t t_23 = ((int32_t *)t_20->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(t_23, v5, &t_24), 0)) tn_panic(217, 16257122554, 0, 0);
tn_arr * t_25 = v0->f1;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_26), 0)) tn_panic(217, 16257122554, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16257122554, t_27, t_25->len);
int32_t t_28 = ((int32_t *)t_25->p)[t_27];
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_24, (t_28 / 32), &t_29), 0)) tn_panic(217, 16257122554, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(t_29, v5, &t_30), 0)) tn_panic(217, 16257122554, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_19, t_30, &t_31), 0)) tn_panic(217, 16257122554, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, (v4 / 32), &t_32), 0)) tn_panic(217, 16257122554, 0, 0);
v6 = t_32;
tn_arr * t_33 = v0->f3;
int64_t t_34 = (int64_t)v6;
tn_arr * t_35 = v0->f3;
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16257122555, t_36, t_35->len);
int32_t t_37 = ((tn_u8 *)t_35->p)[t_36];
int32_t t_38 = (t_37 | v2);
if (__builtin_expect((uint8_t)t_38 != t_38, 0)) tn_panic(17, 16257122555, t_38, 1);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16257122555, t_34, t_33->len);
((tn_u8 *)t_33->p)[t_34] = t_38;
}
static void f__again_around(S_view_orb_marks_OrbPieces * v0, int32_t v1, int32_t v2) {
int32_t v3;
f__again_view_orb_marks(v0, v1, v2);
int64_t t_1 = v1;
int64_t t_2 = 8;
int64_t t_3 = t_1 * t_2;
int64_t t_4 = INT64_C(0) + t_3;
{
for (v3 = 0; v3 < 8; v3++) {
tn_arr * t_5 = v0->f2;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v1, 8, &t_6), 0)) tn_panic(217, 16257122560, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v3, &t_7), 0)) tn_panic(217, 16257122560, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16257122560, t_8, t_5->len);
int32_t t_9 = ((int32_t *)t_5->p)[t_8];
f__again_view_orb_marks(v0, t_9, v2);
}

}

}
static inline S_vec3 f__up_view_ways(S_view_ways_WayLand * v0, S_vec3 v1) {
S_vec3 t_1;
uint8_t t_2 = v0->f0;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
S_vec3 t_4 = f_unit_view_marks(v1);
t_1 = t_4;
break;
}
default: {
S_vec3 t_5 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
t_1 = t_5;
break;
}
}
return t_1;
}
static inline S_vec3 f__on_view_ways(S_view_ways_WayLand * v0, S_vec3 v1, S_vec3 v2, float v3) {
void * v4;
float v5;
uint8_t t_1 = v0->f0;
if (t_1) {
S_view_planet_Orb * t_2 = v0->f2;
float t_3 = t_2->f2;
S_view_planet_Orb * t_4 = v0->f2;
float t_5 = f_height_view_planet(t_4, v2);
S_vec3 t_6 = f_shader_mul_vec3_float(v2, (t_3 + t_5));
float t_7 = v0->f3;
S_vec3 t_8 = f_shader_mul_vec3_float(v2, (t_7 + v3));
S_vec3 t_9 = f_shader_add_vec3_vec3(t_6, t_8);
return t_9;
}
void * t_10 = v0->f1;
v4 = t_10;
float t_11 = v1.f0;
float t_12 = v1.f2;
float t_13 = ((float (*)(void *, float, float))*(void **)v4)(v4, t_11, t_12);
v5 = t_13;
float t_14 = v1.f0;
float t_15 = v0->f3;
float t_16 = v1.f2;
S_vec3 t_17 = f_shader_new_vec3_float_float_float(t_14, (v5 + (t_15 + v3)), t_16);
return t_17;
}
static inline S_vec3 f__ahead_view_ways(tn_arr * v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 16273899563, 0, 0);
int32_t t_2 = v0->len;
int32_t t_3 = (t_2 - 1);
int32_t t_4 = t_3 < t_1 ? t_3 : t_1;
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16273899563, t_5, v0->len);
S_vec3 t_6 = ((S_vec3 *)v0->p)[t_5];
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_7), 0)) tn_panic(217, 16273899563, 0, 0);
int32_t t_8 = 0 > t_7 ? 0 : t_7;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16273899563, t_9, v0->len);
S_vec3 t_10 = ((S_vec3 *)v0->p)[t_9];
S_vec3 t_11 = f_shader_sub_vec3_vec3(t_6, t_10);
return t_11;
}
static void f__ribbon_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, tn_arr * v2, float v3, float v4, S_vec3 v5, S_vec3 v6, float v7) {
int32_t v8;
float v9;
int32_t v10;
float v11;
int64_t v12;
float v13;
int32_t v14;
float v15;
S_vec3 v16;
S_vec3 v17;
float v18;
int64_t v19;
int32_t v20;
int32_t v21;
uint8_t v22;
int32_t v23;
int32_t t_1 = v2->len;
v8 = t_1;
if ((v8 < 2)) {
return;
}
v9 = (0.0f);
int32_t t_2 = v8;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t t_4 = 1;
int64_t t_5 = INT64_C(0) - t_4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, t_2, l_3) && tn_fits(t_5, 1, t_2, l_3), 1), 1, 1.0)) {
for (v10 = 1; v10 < t_2; v10++) {
S_vec3 t_6 = ((S_vec3 *)d_3)[(int64_t)v10];
S_vec3 t_7 = ((S_vec3 *)d_3)[((int64_t)v10 - (int64_t)1)];
S_vec3 t_8 = f_shader_sub_vec3_vec3(t_6, t_7);
float t_9 = f_shader_fn_length_vec3(t_8);
v11 = t_9;
v9 = (v9 + v11);
}
} else {
for (v10 = 1; v10 < t_2; v10++) {
int64_t t_10 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 16273899571, t_10, l_3);
S_vec3 t_11 = ((S_vec3 *)d_3)[t_10];
int64_t t_12 = ((int64_t)v10 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 16273899571, t_12, l_3);
S_vec3 t_13 = ((S_vec3 *)d_3)[t_12];
S_vec3 t_14 = f_shader_sub_vec3_vec3(t_11, t_13);
float t_15 = f_shader_fn_length_vec3(t_14);
v11 = t_15;
v9 = (v9 + v11);
}

}

int64_t t_16 = f_paint_view_marks(v6, (0.0f));
v12 = t_16;
v13 = (0.0f);
int32_t t_17 = v8;
{
for (v14 = 0; v14 < t_17; v14++) {
if ((v14 > 0)) {
int64_t t_18 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899578, t_18, v2->len);
S_vec3 t_19 = ((S_vec3 *)v2->p)[t_18];
int64_t t_20 = ((int64_t)v14 - (int64_t)1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899578, t_20, v2->len);
S_vec3 t_21 = ((S_vec3 *)v2->p)[t_20];
S_vec3 t_22 = f_shader_sub_vec3_vec3(t_19, t_21);
float t_23 = f_shader_fn_length_vec3(t_22);
v15 = t_23;
v13 = (v13 + v15);
}
int64_t t_24 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899581, t_24, v2->len);
S_vec3 t_25 = ((S_vec3 *)v2->p)[t_24];
S_vec3 t_26 = f__up_view_ways(v1, t_25);
v16 = t_26;
S_vec3 t_27 = f__ahead_view_ways(v2, v14);
S_vec3 t_28 = f_shader_fn_cross_vec3_vec3(t_27, v16);
v17 = t_28;
float t_29 = f_shader_fn_length_vec3(v17);
v18 = t_29;
if ((v18 > (1e-5f))) {
S_vec3 t_30 = f_shader_mul_vec3_float(v17, ((1.0f) / v18));
v17 = t_30;
} else {
S_vec3 t_31;
uint8_t t_32 = v1->f0;
uint8_t t_33 = t_32;
switch (t_33) {
case INT64_C(1):
{
S_vec3 t_34 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.3f));
S_vec3 t_35 = f_shader_fn_cross_vec3_vec3(v16, t_34);
S_vec3 t_36 = f_unit_view_marks(t_35);
t_31 = t_36;
break;
}
default: {
S_vec3 t_37 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
t_31 = t_37;
break;
}
}
v17 = t_31;
}
float t_38 = tn_min_f32(v13, (v9 - v13));
float t_39 = f_limit_view_marks((t_38 / (1.2f)), (0.0f), (1.0f));
int64_t t_40 = f_paint_view_marks(v5, (v4 * t_39));
v19 = t_40;
int64_t t_41 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899586, t_41, v2->len);
S_vec3 t_42 = ((S_vec3 *)v2->p)[t_41];
S_vec3 t_43 = f_shader_mul_vec3_float(v17, v3);
f__across_view_ways(v0, v1, t_42, t_43, (-0.5f), v12, v7);
int64_t t_44 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899587, t_44, v2->len);
S_vec3 t_45 = ((S_vec3 *)v2->p)[t_44];
S_vec3 t_46 = f_shader_mul_vec3_float(v17, v3);
f__across_view_ways(v0, v1, t_45, t_46, (-0.32f), v19, v7);
int64_t t_47 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899588, t_47, v2->len);
S_vec3 t_48 = ((S_vec3 *)v2->p)[t_47];
S_vec3 t_49 = f_shader_mul_vec3_float(v17, v3);
f__across_view_ways(v0, v1, t_48, t_49, (0.32f), v19, v7);
int64_t t_50 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899589, t_50, v2->len);
S_vec3 t_51 = ((S_vec3 *)v2->p)[t_50];
S_vec3 t_52 = f_shader_mul_vec3_float(v17, v3);
f__across_view_ways(v0, v1, t_51, t_52, (0.5f), v12, v7);
if ((v14 == 0)) {
continue;
}
{
for (v20 = 0; v20 < 3; v20++) {
int32_t t_53 = v0->f2;
int32_t t_54; if (__builtin_expect(__builtin_sub_overflow(t_53, 8, &t_54), 0)) tn_panic(217, 16273899592, 0, 0);
v21 = (t_54 + v20);
uint8_t t_55 = v1->f0;
uint8_t t_56 = (!t_55);
if (!t_56) {
S_vec3 t_57 = f__place_view_ways(v0, (v21 + 1));
S_vec3 t_58 = f__place_view_ways(v0, v21);
S_vec3 t_59 = f_shader_sub_vec3_vec3(t_57, t_58);
S_vec3 t_60 = f__place_view_ways(v0, (v21 + 5));
S_vec3 t_61 = f__place_view_ways(v0, v21);
S_vec3 t_62 = f_shader_sub_vec3_vec3(t_60, t_61);
S_vec3 t_63 = f_shader_fn_cross_vec3_vec3(t_59, t_62);
float t_64 = f_shader_fn_dot_vec3_vec3(t_63, v16);
t_56 = (t_64 >= (0.0f));
}
v22 = t_56;
int32_t t_65 = v0->f3;
v23 = t_65;
tn_arr * t_66 = v0->f1;
int64_t t_67 = (int64_t)v23;
int64_t t_68 = ((int64_t)v21);
if (__builtin_expect((uint32_t)t_68 != t_68, 0)) tn_panic(17, 16273899595, t_68, 5);
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)t_66->len, 0)) tn_panic(1, 16273899595, t_67, t_66->len);
((uint32_t *)t_66->p)[t_67] = t_68;
tn_arr * t_69 = v0->f1;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v23, 1, &t_70), 0)) tn_panic(217, 16273899596, 0, 0);
int64_t t_71 = (int64_t)t_70;
int64_t t_72;
uint8_t t_73 = v22;
switch (t_73) {
case INT64_C(1):
{
t_72 = (((int64_t)v21) + INT64_C(1));
break;
}
default: {
t_72 = (((int64_t)v21) + INT64_C(5));
break;
}
}
if (__builtin_expect((uint32_t)t_72 != t_72, 0)) tn_panic(17, 16273899596, t_72, 5);
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_69->len, 0)) tn_panic(1, 16273899596, t_71, t_69->len);
((uint32_t *)t_69->p)[t_71] = t_72;
tn_arr * t_74 = v0->f1;
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v23, 2, &t_75), 0)) tn_panic(217, 16273899597, 0, 0);
int64_t t_76 = (int64_t)t_75;
int64_t t_77;
uint8_t t_78 = v22;
switch (t_78) {
case INT64_C(1):
{
t_77 = (((int64_t)v21) + INT64_C(5));
break;
}
default: {
t_77 = (((int64_t)v21) + INT64_C(1));
break;
}
}
if (__builtin_expect((uint32_t)t_77 != t_77, 0)) tn_panic(17, 16273899597, t_77, 5);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16273899597, t_76, t_74->len);
((uint32_t *)t_74->p)[t_76] = t_77;
tn_arr * t_79 = v0->f1;
int32_t t_80; if (__builtin_expect(__builtin_add_overflow(v23, 3, &t_80), 0)) tn_panic(217, 16273899598, 0, 0);
int64_t t_81 = (int64_t)t_80;
int64_t t_82 = ((int64_t)v21);
if (__builtin_expect((uint32_t)t_82 != t_82, 0)) tn_panic(17, 16273899598, t_82, 5);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16273899598, t_81, t_79->len);
((uint32_t *)t_79->p)[t_81] = t_82;
tn_arr * t_83 = v0->f1;
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v23, 4, &t_84), 0)) tn_panic(217, 16273899599, 0, 0);
int64_t t_85 = (int64_t)t_84;
int64_t t_86;
uint8_t t_87 = v22;
switch (t_87) {
case INT64_C(1):
{
t_86 = (((int64_t)v21) + INT64_C(5));
break;
}
default: {
t_86 = (((int64_t)v21) + INT64_C(4));
break;
}
}
if (__builtin_expect((uint32_t)t_86 != t_86, 0)) tn_panic(17, 16273899599, t_86, 5);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_83->len, 0)) tn_panic(1, 16273899599, t_85, t_83->len);
((uint32_t *)t_83->p)[t_85] = t_86;
tn_arr * t_88 = v0->f1;
int32_t t_89; if (__builtin_expect(__builtin_add_overflow(v23, 5, &t_89), 0)) tn_panic(217, 16273899600, 0, 0);
int64_t t_90 = (int64_t)t_89;
int64_t t_91;
uint8_t t_92 = v22;
switch (t_92) {
case INT64_C(1):
{
t_91 = (((int64_t)v21) + INT64_C(4));
break;
}
default: {
t_91 = (((int64_t)v21) + INT64_C(5));
break;
}
}
if (__builtin_expect((uint32_t)t_91 != t_91, 0)) tn_panic(17, 16273899600, t_91, 5);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_88->len, 0)) tn_panic(1, 16273899600, t_90, t_88->len);
((uint32_t *)t_88->p)[t_90] = t_91;
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v23, 6, &t_93), 0)) tn_panic(217, 16273899601, 0, 0);
v0->f3 = t_93;
}

}

}

}

}
static void f__across_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, S_vec3 v2, S_vec3 v3, float v4, int64_t v5, float v6) {
S_vec3 v7;
S_vec3 v8;
S_vec3 v9;
S_vec3 t_1 = f_shader_mul_vec3_float(v3, v4);
S_vec3 t_2 = f_shader_add_vec3_vec3(v2, t_1);
v7 = t_2;
S_vec3 t_3 = f__up_view_ways(v1, v7);
v8 = t_3;
S_vec3 t_4 = f__on_view_ways(v1, v7, v8, v6);
v9 = t_4;
tn_arr * t_5 = v0->f0;
int32_t t_6 = v0->f2;
int64_t t_7 = (int64_t)t_6;
float t_8 = v9.f0;
float t_9 = v9.f1;
float t_10 = v9.f2;
float t_11 = v8.f0;
float t_12 = v8.f1;
float t_13 = v8.f2;
if (__builtin_expect((uint32_t)v5 != v5, 0)) tn_panic(17, 16273899610, v5, 5);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16273899610, t_7, t_5->len);
((S_view_marks2_MarkPoint *)t_5->p)[t_7] = ((S_view_marks2_MarkPoint){ .f0 = t_8, .f1 = t_9, .f2 = t_10, .f3 = t_11, .f4 = t_12, .f5 = t_13, .f6 = v5 });
int32_t t_14 = v0->f2;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 16273899611, 0, 0);
v0->f2 = t_15;
}
static inline S_vec3 f__place_view_ways(S_view_marks2_MarkMesh * v0, int32_t v1) {
S_view_marks2_MarkPoint v2;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16273899615, t_2, t_1->len);
S_view_marks2_MarkPoint t_3 = ((S_view_marks2_MarkPoint *)t_1->p)[t_2];
v2 = t_3;
float t_4 = v2.f0;
float t_5 = v2.f1;
float t_6 = v2.f2;
S_vec3 t_7 = f_shader_new_vec3_float_float_float(t_4, t_5, t_6);
return t_7;
}
static inline float f__far_view_ways(S_view_ways_WayBlock v0, S_vec3 v1) {
float t_1 = v0.f1;
float t_2 = v0.f2;
float t_3 = v0.f3;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
S_vec3 t_5 = f_shader_sub_vec3_vec3(v1, t_4);
float t_6 = f_shader_fn_length_vec3(t_5);
return t_6;
}
static inline uint8_t f__shown_view_ways(S_view_ways_WayRow v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
float v4;
S_view_ways_WayBlock v5;
S_vec3 v6;
int32_t t_1 = v1->len;
v3 = t_1;
if ((v3 == 0)) {
return 1;
}
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16273899625, t_2, v1->len);
S_vec3 t_3 = ((S_vec3 *)v1->p)[t_2];
int64_t t_4 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16273899625, t_4, v1->len);
S_vec3 t_5 = ((S_vec3 *)v1->p)[t_4];
S_vec3 t_6 = f_shader_sub_vec3_vec3(t_3, t_5);
float t_7 = f_shader_fn_length_vec3(t_6);
v4 = (t_7 * (0.97f));
tn_arr * t_8 = v2;
int32_t t_9 = t_8->len;
int64_t l_10 = v1->len; void *d_10 = (void *)v1->p;
for (int64_t it_8 = 0; it_8 < t_9; it_8++) {
v5 = ((S_view_ways_WayBlock *)t_8->p)[it_8];
int64_t t_11 = v5.f0;
int64_t t_12 = v0.f0;
uint8_t t_13 = (t_11 == t_12);
if (!t_13) {
int64_t t_14 = v5.f0;
int64_t t_15 = v0.f1;
t_13 = (t_14 == t_15);
}
if (t_13) {
continue;
}
tn_arr * t_16 = v1;
int32_t t_17 = t_16->len;
for (int64_t it_16 = 0; it_16 < t_17; it_16++) {
v6 = ((S_vec3 *)t_16->p)[it_16];
float t_18 = f__far_view_ways(v5, v6);
float t_19 = v5.f4;
if (((uint8_t)tn_lt_f32(t_18, t_19))) {
return 0;
}
}


uint8_t t_20 = (v3 > 1);
if (t_20) {
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_10, 0)) tn_panic(1, 16273899631, t_21, l_10);
S_vec3 t_22 = ((S_vec3 *)d_10)[t_21];
float t_23 = f__far_view_ways(v5, t_22);
int64_t t_24 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_10, 0)) tn_panic(1, 16273899631, t_24, l_10);
S_vec3 t_25 = ((S_vec3 *)d_10)[t_24];
float t_26 = f__far_view_ways(v5, t_25);
float t_27 = tn_max_f32(t_23, t_26);
t_20 = ((uint8_t)tn_lt_f32(t_27, v4));
}
if (t_20) {
return 0;
}
}


return 1;
}
static tn_arr * f__middle_view_ways(S_view_ways_WayLand * v0, tn_arr * v1, float v2) {
tn_arr * v3;
int32_t v4;
S_vec3 v5;
float v6;
tn_arr * t_1 = tn_arr_copy(v1, sizeof(S_vec3), 16273899638);
v3 = t_1;
float t_2 = fabsf(v2);
if ((t_2 <= (0.0001f))) {
return v3;
}
int32_t t_3 = v1->len;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_4; v4++) {
S_vec3 t_7 = f__ahead_view_ways(v1, v4);
S_vec3 t_8 = ((S_vec3 *)d_5)[(int64_t)v4];
S_vec3 t_9 = f__up_view_ways(v0, t_8);
S_vec3 t_10 = f_shader_fn_cross_vec3_vec3(t_7, t_9);
v5 = t_10;
float t_11 = f_shader_fn_length_vec3(v5);
v6 = t_11;
if ((v6 > (1e-5f))) {
int64_t t_12 = (int64_t)v4;
S_vec3 t_13 = ((S_vec3 *)d_5)[(int64_t)v4];
S_vec3 t_14 = f_shader_mul_vec3_float(v5, (v2 / v6));
S_vec3 t_15 = f_shader_add_vec3_vec3(t_13, t_14);
((S_vec3 *)d_6)[t_12] = t_15;
}
}
} else {
for (v4 = 0; v4 < t_4; v4++) {
S_vec3 t_16 = f__ahead_view_ways(v1, v4);
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_5, 0)) tn_panic(1, 16273899641, t_17, l_5);
S_vec3 t_18 = ((S_vec3 *)d_5)[t_17];
S_vec3 t_19 = f__up_view_ways(v0, t_18);
S_vec3 t_20 = f_shader_fn_cross_vec3_vec3(t_16, t_19);
v5 = t_20;
float t_21 = f_shader_fn_length_vec3(v5);
v6 = t_21;
if ((v6 > (1e-5f))) {
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_6, 0)) tn_panic(1, 16273899643, t_22, l_6);
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_5, 0)) tn_panic(1, 16273899643, t_23, l_5);
S_vec3 t_24 = ((S_vec3 *)d_5)[t_23];
S_vec3 t_25 = f_shader_mul_vec3_float(v5, (v2 / v6));
S_vec3 t_26 = f_shader_add_vec3_vec3(t_24, t_25);
((S_vec3 *)d_6)[t_22] = t_26;
}
}

}

return v3;
}
static void f_paths_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_view_ways_PathLook v5) {
S_vec3 v6;
S_vec3 v7;
int32_t v8;
S_view_ways_WayRow v9;
tn_arr * v10;
float t_1 = v5.f0;
float t_2 = v5.f1;
float t_3 = v5.f2;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
v6 = t_4;
float t_5 = v5.f3;
float t_6 = v5.f4;
float t_7 = v5.f5;
S_vec3 t_8 = f_shader_new_vec3_float_float_float(t_5, t_6, t_7);
v7 = t_8;
int32_t t_9;
uint8_t t_10 = v5.f10;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = 2;
break;
}
default: {
t_9 = 1;
break;
}
}
int32_t t_12 = t_9;
{
for (v8 = 0; v8 < t_12; v8++) {
tn_arr * t_13 = v2;
for (int64_t it_13 = 0; it_13 < t_13->len; it_13++) {
v9 = ((S_view_ways_WayRow *)t_13->p)[it_13];
int32_t t_14 = v9.f4;
if (((t_14 != 0) != (v8 == 1))) {
continue;
}
int32_t t_15 = v9.f2;
int32_t t_16 = v9.f2;
int32_t t_17 = v9.f3;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_16, t_17, &t_18), 0)) tn_panic(217, 16273899654, 0, 0);
tn_arr * t_19 = tn_arr_slice(v3, t_15, (int64_t)t_18, sizeof(S_vec3), -1, 16273899654);
v10 = t_19;
uint8_t t_20 = v5.f11;
uint8_t t_21 = (!t_20);
if (t_21) {
uint8_t t_22 = f__shown_view_ways(v9, v10, v4);
t_21 = (!t_22);
}
if (t_21) {
continue;
}
if ((v8 == 1)) {
float t_23 = v5.f6;
f__ribbon_view_ways(v0, v1, v10, (0.1f), (t_23 * (0.45f)), v7, v7, (0.004f));
continue;
}
float t_24 = v5.f9;
tn_arr * t_25 = f__middle_view_ways(v1, v10, t_24);
float t_26;
float t_27 = v5.f7;
uint8_t t_28 = ((uint8_t)tn_lt_f32((0.0f), t_27));
switch (t_28) {
case INT64_C(1):
{
float t_29 = v5.f7;
t_26 = t_29;
break;
}
default: {
float t_30 = v5.f8;
t_26 = t_30;
break;
}
}
float t_31 = v5.f6;
f__ribbon_view_ways(v0, v1, t_25, t_26, t_31, v6, v7, (0.0f));
uint8_t t_32 = v5.f10;
if (t_32) {
float t_33 = v5.f6;
f__ribbon_view_ways(v0, v1, v10, (0.14f), (t_33 * (0.8f)), v7, v7, (0.004f));
}
}


}

}

}
static void f_roads_view_ways(S_view_marks2_MarkMesh * v0, S_view_ways_WayLand * v1, tn_arr * v2, S_view_ways_PathLook v3) {
int32_t v4;
tn_arr * v5;
int32_t t_1 = v2->len;
int32_t t_2 = (t_1 / 2);
{
for (v4 = 0; v4 < t_2; v4++) {
tn_arr * t_3;
uint8_t t_4 = v1->f0;
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = ((int64_t)2 * (int64_t)v4);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899672, t_6, v2->len);
S_vec3 t_7 = ((S_vec3 *)v2->p)[t_6];
int64_t t_8 = (((int64_t)2 * (int64_t)v4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899672, t_8, v2->len);
S_vec3 t_9 = ((S_vec3 *)v2->p)[t_8];
tn_arr * t_10 = f__round_road(v1, t_7, t_9);
t_3 = t_10;
break;
}
default: {
int64_t t_11 = ((int64_t)2 * (int64_t)v4);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899672, t_11, v2->len);
S_vec3 t_12 = ((S_vec3 *)v2->p)[t_11];
int64_t t_13 = (((int64_t)2 * (int64_t)v4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16273899672, t_13, v2->len);
S_vec3 t_14 = ((S_vec3 *)v2->p)[t_13];
tn_arr * t_15 = f__straight_road(t_12, t_14);
t_3 = t_15;
break;
}
}
v5 = t_3;
float t_16;
float t_17 = v3.f7;
uint8_t t_18 = ((uint8_t)tn_lt_f32((0.0f), t_17));
switch (t_18) {
case INT64_C(1):
{
float t_19 = v3.f7;
t_16 = t_19;
break;
}
default: {
t_16 = (0.9f);
break;
}
}
float t_20 = v3.f6;
float t_21 = v3.f0;
float t_22 = v3.f1;
float t_23 = v3.f2;
S_vec3 t_24 = f_shader_new_vec3_float_float_float(t_21, t_22, t_23);
float t_25 = v3.f3;
float t_26 = v3.f4;
float t_27 = v3.f5;
S_vec3 t_28 = f_shader_new_vec3_float_float_float(t_25, t_26, t_27);
f__ribbon_view_ways(v0, v1, v5, t_16, t_20, t_24, t_28, (0.0f));
}

}

}
static tn_arr * f__straight_road(S_vec3 v0, S_vec3 v1) {
S_vec3 v2;
S_vec3 v3;
int32_t v4;
int32_t v5;
float t_1 = v0.f0;
float t_2 = v0.f2;
S_vec3 t_3 = f_shader_new_vec3_float_float_float(t_1, (0.0f), t_2);
v2 = t_3;
float t_4 = v1.f0;
float t_5 = v1.f2;
S_vec3 t_6 = f_shader_new_vec3_float_float_float(t_4, (0.0f), t_5);
v3 = t_6;
S_vec3 t_7 = f_shader_sub_vec3_vec3(v3, v2);
float t_8 = f_shader_fn_length_vec3(t_7);
int32_t t_9 = tn_f2i32((t_8 * (2.0f)));
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 16273899680, 0, 0);
int32_t t_11 = t_10 > 2 ? t_10 : 2;
v4 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_12), 0)) tn_panic(217, 16273899681, 0, 0);
int64_t a_13 = 0, n_13 = tn_range_len(a_13, t_12, 16273899681);
tn_arr *t_13 = tn_arr_new(n_13, sizeof(S_vec3), 16273899681);
S_vec3 *o_13 = t_13->p;
struct c_mesh_reduce_937 c_mesh_reduce_937 = { a_13, o_13, v2, v3, v4 };
if (tn_par(w_mesh_reduce_843, &c_mesh_reduce_937, sizeof c_mesh_reduce_937, n_13, 92, 0)) {
} else {
for (int64_t i_13 = 0; i_13 < n_13; i_13++) {
v5 = a_13 + i_13;
S_vec3 t_14 = f_between_view_marks(v2, v3, (((float)v5) / ((float)v4)));
o_13[i_13] = t_14;
}
}
return t_13;
}
static tn_arr * f__round_road(S_view_ways_WayLand * v0, S_vec3 v1, S_vec3 v2) {
S_vec3 v3;
S_vec3 v4;
float v5;
int32_t v6;
int32_t v7;
S_vec3 t_1 = f_unit_view_marks(v1);
v3 = t_1;
S_vec3 t_2 = f_unit_view_marks(v2);
v4 = t_2;
float t_3 = f_shader_fn_dot_vec3_vec3(v3, v4);
float t_4 = f_limit_view_marks(t_3, (-1.0f), (1.0f));
v5 = (f_acosf_math(t_4));
float t_5 = f_shader_fn_length_vec3(v1);
int32_t t_6 = tn_f2i32(((v5 * t_5) * (2.0f)));
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16273899688, 0, 0);
int32_t t_8 = t_7 > 2 ? t_7 : 2;
v6 = t_8;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_9), 0)) tn_panic(217, 16273899689, 0, 0);
tn_arr * t_10 = tn_range(0, t_9, 16273899689);
tn_arr *t_11 = tn_arr_new(t_10->len, sizeof(S_vec3), 16273899689);
t_11->len = 0;
for (int64_t i_11 = 0; i_11 < t_10->len; i_11++) {
v7 = ((int32_t *)t_10->p)[i_11];
S_vec3 t_12 = f__between_view_ways(v0, v3, v4, v5, (((float)v7) / ((float)v6)));
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow(t_11, sizeof(S_vec3));
((S_vec3 *)t_11->p)[t_11->len++] = t_12;

}
return t_11;
}
static inline S_vec3 f__between_view_ways(S_view_ways_WayLand * v0, S_vec3 v1, S_vec3 v2, float v3, float v4) {
S_vec3 v5;
float v6;
float v7;
float v8;
v5 = v1;
if ((v3 >= (0.0001f))) {
v6 = (f_sinf_math(v3));
v7 = (f_sinf_math((((1.0f) - v4) * v3)));
v8 = (f_sinf_math((v4 * v3)));
S_vec3 t_1 = f_shader_mul_vec3_float(v1, (v7 / v6));
S_vec3 t_2 = f_shader_mul_vec3_float(v2, (v8 / v6));
S_vec3 t_3 = f_shader_add_vec3_vec3(t_1, t_2);
S_vec3 t_4 = f_unit_view_marks(t_3);
v5 = t_4;
}
S_view_planet_Orb * t_5 = v0->f2;
float t_6 = t_5->f2;
S_view_planet_Orb * t_7 = v0->f2;
float t_8 = f_height_view_planet(t_7, v5);
S_vec3 t_9 = f_shader_mul_vec3_float(v5, (t_6 + t_8));
return t_9;
}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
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
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec2 f_shader_new_vec2_float_float(float v0, float v1) {
return ((S_vec2){ .f0 = v0, .f1 = v1 });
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
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1) {
return ((S_real_Fix){ .f0 = (v1 * INT64_C(65536)) });
}
static inline double f_float_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
return (((double)t_1) / (65536.0));
}
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1) {
return ((S_real_Float){ .f0 = ((double)v1) });
}
static inline double f_float_real_n(S_real_Float v0) {
double t_1 = v0.f0;
return t_1;
}
static inline uint8_t f____real_n_3(S_real_Fix v0, S_real_Fix v1) {
uint8_t t_1 = f___real_n_4(v1, v0);
return (!t_1);
}
static inline uint8_t f____real_n_4(S_real_Fix v0, S_real_Fix v1) {
uint8_t t_1 = f___real_n_4(v0, v1);
return (!t_1);
}
static inline uint8_t f____real_n_6(S_real_Float v0, S_real_Float v1) {
uint8_t t_1 = f___real_n_9(v1, v0);
return (!t_1);
}
static inline uint8_t f____real_n_7(S_real_Float v0, S_real_Float v1) {
uint8_t t_1 = f___real_n_9(v0, v1);
return (!t_1);
}
static void f_progress_real_Fix_(S_view_marks2_MarkMesh * v0, S_view_marks2_Rocks * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_vec3 v7) {
int64_t v8;
tn_arr * v9;
uint8_t v10;
S_real_Fix v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
float v15;
float v16;
float v17;
int32_t v18;
int32_t v19;
float v20;
float v21;
float v22;
int64_t t_1 = f_paint_view_marks(v7, (1.0f));
v8 = t_1;
tn_arr * t_2 = v1->f2;
v9 = t_2;
int32_t t_3 = v4->len;
int32_t t_4 = v9->len;
v10 = (t_3 == t_4);
tn_arr *x_5 = v6;
int64_t n_5 = x_5->len;
S_real_Fix *p_5 = x_5->p;
tn_arr *t_5 = tn_arr_new(n_5, 4, 16240345631);
float *o_5 = t_5->p;
struct c_mesh_reduce_1527 c_mesh_reduce_1527 = { p_5, o_5 };
if (tn_par(w_mesh_reduce_1375, &c_mesh_reduce_1527, sizeof c_mesh_reduce_1527, n_5, 19, 0)) {
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v11 = p_5[i_5];
double t_6 = f_float_real(v11);
o_5[i_5] = ((float)t_6);
}
}
v12 = t_5;
S_view_marks2_MarkLand * t_7 = v1->f0;
int32_t t_8 = t_7->f0;
v13 = t_8;
tn_arr * t_9 = v2;
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) {
v14 = ((int32_t *)t_9->p)[it_9];
uint8_t t_10 = v10;
if (t_10) {
int64_t t_11 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 16240345634, t_11, v4->len);
int32_t t_12 = ((tn_u8 *)v4->p)[t_11];
t_10 = (t_12 != 2);
}
if (t_10) {
continue;
}
int32_t t_13 = v3->len;
uint8_t t_14 = (v14 >= t_13);
if (!t_14) {
int64_t t_15 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16240345635, t_15, v3->len);
int32_t t_16 = ((tn_u8 *)v3->p)[t_15];
t_14 = (t_16 == 0);
}
uint8_t t_17 = t_14;
if (!t_17) {
int64_t t_18 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v9->len, 0)) tn_panic(1, 16240345635, t_18, v9->len);
int32_t t_19 = ((tn_u8 *)v9->p)[t_18];
t_17 = (t_19 == 0);
}
if (t_17) {
continue;
}
int64_t t_20 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 16240345636, t_20, v3->len);
int32_t t_21 = ((tn_u8 *)v3->p)[t_20];
int32_t t_22 = v12->len;
int32_t t_23 = t_22 < t_21 ? t_22 : t_21;
int64_t t_24 = ((int64_t)t_23 - (int64_t)1);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v12->len, 0)) tn_panic(1, 16240345636, t_24, v12->len);
float t_25 = ((float *)v12->p)[t_24];
v15 = t_25;
int64_t t_26 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 16240345637, t_26, v5->len);
S_real_Fix t_27 = ((S_real_Fix *)v5->p)[t_26];
double t_28 = f_float_real(t_27);
v16 = ((float)t_28);
uint8_t t_29 = (v16 >= v15);
if (!t_29) {
t_29 = (v15 <= (0.0f));
}
if (t_29) {
continue;
}
float t_30 = f_limit_view_marks(((1.0f) - (v16 / v15)), (0.0f), (1.0f));
v17 = t_30;
if (__builtin_expect(v13 == 0, 0)) tn_panic(2, 16240345640, 0, 0);
if (__builtin_expect(v13 == -1 && v14 == INT32_MIN, 0)) tn_panic(3, 16240345640, 0, 0);
v18 = (v14 % v13);
if (__builtin_expect(v13 == 0, 0)) tn_panic(2, 16240345641, 0, 0);
if (__builtin_expect(v13 == -1 && v14 == INT32_MIN, 0)) tn_panic(3, 16240345641, 0, 0);
v19 = (v14 / v13);
float t_31 = f__top_view_marks(v1, v18, v19);
v20 = (t_31 + (0.02f));
v21 = ((float)v18);
v22 = ((float)v19);
int32_t t_32 = tn_f2i32(((40.0f) + ((110.0f) * v17)));
int64_t t_33 = ((INT64_C(20) | ((int64_t)((uint64_t)INT64_C(14) << (8 & 63)))) | ((int64_t)((uint64_t)INT64_C(8) << (16 & 63)))) | ((int64_t)((uint64_t)((int64_t)((int64_t)t_32)) << (24 & 63)));
f__plate_view_marks(v0, (v21 + (0.1f)), (v22 + (0.1f)), (v21 + (0.9f)), (v22 + (0.9f)), v20, t_33);
f__plate_view_marks(v0, (v21 + (0.15f)), (v22 + (0.45f)), (v21 + (0.85f)), (v22 + (0.57f)), (v20 + (0.004f)), ((int64_t)((uint64_t)INT64_C(170) << (24 & 63))));
f__plate_view_marks(v0, (v21 + (0.15f)), (v22 + (0.45f)), ((v21 + (0.15f)) + ((0.7f) * v17)), (v22 + (0.57f)), (v20 + (0.006f)), v8);
}


}
static void f_progress_real_Float_(S_view_marks2_MarkMesh * v0, S_view_marks2_Rocks * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_vec3 v7) {
int64_t v8;
tn_arr * v9;
uint8_t v10;
S_real_Float v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
float v15;
float v16;
float v17;
int32_t v18;
int32_t v19;
float v20;
float v21;
float v22;
int64_t t_1 = f_paint_view_marks(v7, (1.0f));
v8 = t_1;
tn_arr * t_2 = v1->f2;
v9 = t_2;
int32_t t_3 = v4->len;
int32_t t_4 = v9->len;
v10 = (t_3 == t_4);
tn_arr *x_5 = v6;
int64_t n_5 = x_5->len;
S_real_Float *p_5 = x_5->p;
tn_arr *t_5 = tn_arr_new(n_5, 4, 16240345631);
float *o_5 = t_5->p;
struct c_mesh_reduce_1528 c_mesh_reduce_1528 = { p_5, o_5 };
if (tn_par(w_mesh_reduce_1376, &c_mesh_reduce_1528, sizeof c_mesh_reduce_1528, n_5, 16, 0)) {
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v11 = p_5[i_5];
double t_6 = f_float_real_n(v11);
o_5[i_5] = ((float)t_6);
}
}
v12 = t_5;
S_view_marks2_MarkLand * t_7 = v1->f0;
int32_t t_8 = t_7->f0;
v13 = t_8;
tn_arr * t_9 = v2;
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) {
v14 = ((int32_t *)t_9->p)[it_9];
uint8_t t_10 = v10;
if (t_10) {
int64_t t_11 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 16240345634, t_11, v4->len);
int32_t t_12 = ((tn_u8 *)v4->p)[t_11];
t_10 = (t_12 != 2);
}
if (t_10) {
continue;
}
int32_t t_13 = v3->len;
uint8_t t_14 = (v14 >= t_13);
if (!t_14) {
int64_t t_15 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16240345635, t_15, v3->len);
int32_t t_16 = ((tn_u8 *)v3->p)[t_15];
t_14 = (t_16 == 0);
}
uint8_t t_17 = t_14;
if (!t_17) {
int64_t t_18 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v9->len, 0)) tn_panic(1, 16240345635, t_18, v9->len);
int32_t t_19 = ((tn_u8 *)v9->p)[t_18];
t_17 = (t_19 == 0);
}
if (t_17) {
continue;
}
int64_t t_20 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 16240345636, t_20, v3->len);
int32_t t_21 = ((tn_u8 *)v3->p)[t_20];
int32_t t_22 = v12->len;
int32_t t_23 = t_22 < t_21 ? t_22 : t_21;
int64_t t_24 = ((int64_t)t_23 - (int64_t)1);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v12->len, 0)) tn_panic(1, 16240345636, t_24, v12->len);
float t_25 = ((float *)v12->p)[t_24];
v15 = t_25;
int64_t t_26 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 16240345637, t_26, v5->len);
S_real_Float t_27 = ((S_real_Float *)v5->p)[t_26];
double t_28 = f_float_real_n(t_27);
v16 = ((float)t_28);
uint8_t t_29 = (v16 >= v15);
if (!t_29) {
t_29 = (v15 <= (0.0f));
}
if (t_29) {
continue;
}
float t_30 = f_limit_view_marks(((1.0f) - (v16 / v15)), (0.0f), (1.0f));
v17 = t_30;
if (__builtin_expect(v13 == 0, 0)) tn_panic(2, 16240345640, 0, 0);
if (__builtin_expect(v13 == -1 && v14 == INT32_MIN, 0)) tn_panic(3, 16240345640, 0, 0);
v18 = (v14 % v13);
if (__builtin_expect(v13 == 0, 0)) tn_panic(2, 16240345641, 0, 0);
if (__builtin_expect(v13 == -1 && v14 == INT32_MIN, 0)) tn_panic(3, 16240345641, 0, 0);
v19 = (v14 / v13);
float t_31 = f__top_view_marks(v1, v18, v19);
v20 = (t_31 + (0.02f));
v21 = ((float)v18);
v22 = ((float)v19);
int32_t t_32 = tn_f2i32(((40.0f) + ((110.0f) * v17)));
int64_t t_33 = ((INT64_C(20) | ((int64_t)((uint64_t)INT64_C(14) << (8 & 63)))) | ((int64_t)((uint64_t)INT64_C(8) << (16 & 63)))) | ((int64_t)((uint64_t)((int64_t)((int64_t)t_32)) << (24 & 63)));
f__plate_view_marks(v0, (v21 + (0.1f)), (v22 + (0.1f)), (v21 + (0.9f)), (v22 + (0.9f)), v20, t_33);
f__plate_view_marks(v0, (v21 + (0.15f)), (v22 + (0.45f)), (v21 + (0.85f)), (v22 + (0.57f)), (v20 + (0.004f)), ((int64_t)((uint64_t)INT64_C(170) << (24 & 63))));
f__plate_view_marks(v0, (v21 + (0.15f)), (v22 + (0.45f)), ((v21 + (0.15f)) + ((0.7f) * v17)), (v22 + (0.57f)), (v20 + (0.006f)), v8);
}


}
static inline uint8_t f_scan_real_Fix_(S_view_orb_marks_OrbPieces * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3, S_view_marks2_MarkCells * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int32_t v8, uint8_t v9, uint8_t v10) {
int32_t v11;
uint8_t v12;
uint8_t v13;
tn_arr * v14;
tn_arr * v15;
tn_arr * v16;
tn_arr * v17;
tn_arr * v18;
tn_arr * v19;
tn_arr * v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
int32_t v25;
int32_t t_1 = v1->len;
v11 = t_1;
int32_t t_2 = v2->len;
v12 = (t_2 == v11);
v13 = 0;
tn_arr * t_3 = v3->f1;
v14 = t_3;
tn_arr * t_4 = v3->f2;
v15 = t_4;
tn_arr * t_5 = v3->f0;
v16 = t_5;
tn_arr * t_6 = v4->f1;
v17 = t_6;
tn_arr * t_7 = v4->f2;
v18 = t_7;
tn_arr * t_8 = v4->f0;
v19 = t_8;
tn_arr * t_9 = v4->f3;
v20 = t_9;
int32_t t_10 = v11;
int64_t l_11 = v1->len; void *d_11 = (void *)v1->p;
int64_t l_12 = v20->len; void *d_12 = (void *)v20->p;
int64_t l_13 = v14->len; void *d_13 = (void *)v14->p;
int64_t l_14 = v15->len; void *d_14 = (void *)v15->p;
int64_t l_15 = v18->len; void *d_15 = (void *)v18->p;
int64_t l_16 = v2->len; void *d_16 = (void *)v2->p;
int64_t l_17 = v16->len; void *d_17 = (void *)v16->p;
int64_t l_18 = v19->len; void *d_18 = (void *)v19->p;
int64_t l_19 = v17->len; void *d_19 = (void *)v17->p;
int64_t l_20 = v6->len; void *d_20 = (void *)v6->p;
int64_t l_21 = v7->len; void *d_21 = (void *)v7->p;
int64_t l_22 = v5->len; void *d_22 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12) && tn_fits(INT64_C(0), 0, t_10, l_13) && tn_fits(INT64_C(0), 0, t_10, l_14) && tn_fits(INT64_C(0), 0, t_10, l_15) && tn_fits(INT64_C(0), 0, t_10, l_16) && tn_fits(INT64_C(0), 0, t_10, l_17) && tn_fits(INT64_C(0), 0, t_10, l_18) && tn_fits(INT64_C(0), 0, t_10, l_19) && tn_fits(INT64_C(0), 0, t_10, l_20) && tn_fits(INT64_C(0), 0, t_10, l_22), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_10; v21++) {
int32_t t_23;
int32_t t_24 = ((tn_u8 *)d_11)[(int64_t)v21];
uint8_t t_25 = ((t_24 & 32) != 0);
switch (t_25) {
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
v22 = t_23;
int32_t t_26 = ((tn_u8 *)d_12)[(int64_t)v21];
if ((v22 != t_26)) {
int64_t t_27 = (int64_t)v21;
if (__builtin_expect((uint8_t)v22 != v22, 0)) tn_panic(17, 16257122584, v22, 1);
((tn_u8 *)d_12)[t_27] = v22;
f__again_around(v0, v21, 8);
}
int32_t t_28;
uint8_t t_29 = v10;
switch (t_29) {
case INT64_C(1):
{
int32_t t_30 = ((tn_u8 *)d_13)[(int64_t)v21];
t_28 = t_30;
break;
}
default: {
t_28 = 0;
break;
}
}
v23 = t_28;
if (v10) {
int32_t t_31;
uint8_t t_32 = (v23 != 0);
switch (t_32) {
case INT64_C(1):
{
int32_t t_33 = ((tn_u8 *)d_14)[(int64_t)v21];
t_31 = (t_33 & v8);
break;
}
default: {
t_31 = 0;
break;
}
}
v24 = t_31;
int32_t t_34 = ((tn_u8 *)d_15)[(int64_t)v21];
if ((v24 != t_34)) {
int64_t t_35 = (int64_t)v21;
if (__builtin_expect((uint8_t)v24 != v24, 0)) tn_panic(17, 16257122591, v24, 1);
((tn_u8 *)d_15)[t_35] = v24;
f__again_view_orb_marks(v0, v21, 4);
}
}
uint8_t t_36 = v12;
if (t_36) {
int32_t t_37 = ((tn_u8 *)d_16)[(int64_t)v21];
t_36 = (t_37 != 2);
}
if (t_36) {
continue;
}
uint8_t t_38 = v9;
if (t_38) {
int32_t t_39 = ((tn_u8 *)d_17)[(int64_t)v21];
int32_t t_40 = ((tn_u8 *)d_18)[(int64_t)v21];
t_38 = (t_39 != t_40);
}
if (t_38) {
int64_t t_41 = (int64_t)v21;
int32_t t_42 = ((tn_u8 *)d_17)[(int64_t)v21];
((tn_u8 *)d_18)[t_41] = t_42;
f__again_around(v0, v21, 1);
}
if ((!v10)) {
continue;
}
int32_t t_43 = ((tn_u8 *)d_19)[(int64_t)v21];
if ((v23 != t_43)) {
int64_t t_44 = (int64_t)v21;
if (__builtin_expect((uint8_t)v23 != v23, 0)) tn_panic(17, 16257122602, v23, 1);
((tn_u8 *)d_19)[t_44] = v23;
v13 = 1;
f__again_around(v0, v21, ((2 | 1) | 4));
}
int32_t t_45;
int32_t t_46 = ((tn_u8 *)d_15)[(int64_t)v21];
uint8_t t_47 = (t_46 != 0);
if (t_47) {
t_47 = (v23 != 0);
}
uint8_t t_48 = t_47;
if (t_48) {
int32_t t_49 = v7->len;
t_48 = (v23 <= t_49);
}
uint8_t t_50 = t_48;
switch (t_50) {
case INT64_C(1):
{
S_real_Fix t_51 = ((S_real_Fix *)d_20)[(int64_t)v21];
int32_t t_52; if (__builtin_expect(__builtin_sub_overflow(v23, 1, &t_52), 0)) tn_panic(217, 16257122606, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_21, 0)) tn_panic(1, 16257122606, t_53, l_21);
S_real_Fix t_54 = ((S_real_Fix *)d_21)[t_53];
int32_t t_55 = f__part_real_Fix__view_orb_marks(t_51, t_54);
t_45 = t_55;
break;
}
default: {
t_45 = 0;
break;
}
}
v25 = t_45;
int32_t t_56 = ((tn_u8 *)d_22)[(int64_t)v21];
if ((v25 != t_56)) {
int64_t t_57 = (int64_t)v21;
if (__builtin_expect((uint8_t)v25 != v25, 0)) tn_panic(17, 16257122608, v25, 1);
((tn_u8 *)d_22)[t_57] = v25;
f__again_view_orb_marks(v0, v21, 4);
}
}
} else {
for (v21 = 0; v21 < t_10; v21++) {
int32_t t_58;
int64_t t_59 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_11, 0)) tn_panic(1, 16257122582, t_59, l_11);
int32_t t_60 = ((tn_u8 *)d_11)[t_59];
uint8_t t_61 = ((t_60 & 32) != 0);
switch (t_61) {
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
v22 = t_58;
int64_t t_62 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_12, 0)) tn_panic(1, 16257122583, t_62, l_12);
int32_t t_63 = ((tn_u8 *)d_12)[t_62];
if ((v22 != t_63)) {
int64_t t_64 = (int64_t)v21;
if (__builtin_expect((uint8_t)v22 != v22, 0)) tn_panic(17, 16257122584, v22, 1);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_12, 0)) tn_panic(1, 16257122584, t_64, l_12);
((tn_u8 *)d_12)[t_64] = v22;
f__again_around(v0, v21, 8);
}
int32_t t_65;
uint8_t t_66 = v10;
switch (t_66) {
case INT64_C(1):
{
int64_t t_67 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_13, 0)) tn_panic(1, 16257122587, t_67, l_13);
int32_t t_68 = ((tn_u8 *)d_13)[t_67];
t_65 = t_68;
break;
}
default: {
t_65 = 0;
break;
}
}
v23 = t_65;
if (v10) {
int32_t t_69;
uint8_t t_70 = (v23 != 0);
switch (t_70) {
case INT64_C(1):
{
int64_t t_71 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_14, 0)) tn_panic(1, 16257122589, t_71, l_14);
int32_t t_72 = ((tn_u8 *)d_14)[t_71];
t_69 = (t_72 & v8);
break;
}
default: {
t_69 = 0;
break;
}
}
v24 = t_69;
int64_t t_73 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_15, 0)) tn_panic(1, 16257122590, t_73, l_15);
int32_t t_74 = ((tn_u8 *)d_15)[t_73];
if ((v24 != t_74)) {
int64_t t_75 = (int64_t)v21;
if (__builtin_expect((uint8_t)v24 != v24, 0)) tn_panic(17, 16257122591, v24, 1);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_15, 0)) tn_panic(1, 16257122591, t_75, l_15);
((tn_u8 *)d_15)[t_75] = v24;
f__again_view_orb_marks(v0, v21, 4);
}
}
uint8_t t_76 = v12;
if (t_76) {
int64_t t_77 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_16, 0)) tn_panic(1, 16257122595, t_77, l_16);
int32_t t_78 = ((tn_u8 *)d_16)[t_77];
t_76 = (t_78 != 2);
}
if (t_76) {
continue;
}
uint8_t t_79 = v9;
if (t_79) {
int64_t t_80 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_17, 0)) tn_panic(1, 16257122596, t_80, l_17);
int32_t t_81 = ((tn_u8 *)d_17)[t_80];
int64_t t_82 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_18, 0)) tn_panic(1, 16257122596, t_82, l_18);
int32_t t_83 = ((tn_u8 *)d_18)[t_82];
t_79 = (t_81 != t_83);
}
if (t_79) {
int64_t t_84 = (int64_t)v21;
int64_t t_85 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_17, 0)) tn_panic(1, 16257122597, t_85, l_17);
int32_t t_86 = ((tn_u8 *)d_17)[t_85];
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_18, 0)) tn_panic(1, 16257122597, t_84, l_18);
((tn_u8 *)d_18)[t_84] = t_86;
f__again_around(v0, v21, 1);
}
if ((!v10)) {
continue;
}
int64_t t_87 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_19, 0)) tn_panic(1, 16257122601, t_87, l_19);
int32_t t_88 = ((tn_u8 *)d_19)[t_87];
if ((v23 != t_88)) {
int64_t t_89 = (int64_t)v21;
if (__builtin_expect((uint8_t)v23 != v23, 0)) tn_panic(17, 16257122602, v23, 1);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_19, 0)) tn_panic(1, 16257122602, t_89, l_19);
((tn_u8 *)d_19)[t_89] = v23;
v13 = 1;
f__again_around(v0, v21, ((2 | 1) | 4));
}
int32_t t_90;
int64_t t_91 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_15, 0)) tn_panic(1, 16257122606, t_91, l_15);
int32_t t_92 = ((tn_u8 *)d_15)[t_91];
uint8_t t_93 = (t_92 != 0);
if (t_93) {
t_93 = (v23 != 0);
}
uint8_t t_94 = t_93;
if (t_94) {
int32_t t_95 = v7->len;
t_94 = (v23 <= t_95);
}
uint8_t t_96 = t_94;
switch (t_96) {
case INT64_C(1):
{
int64_t t_97 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_20, 0)) tn_panic(1, 16257122606, t_97, l_20);
S_real_Fix t_98 = ((S_real_Fix *)d_20)[t_97];
int32_t t_99; if (__builtin_expect(__builtin_sub_overflow(v23, 1, &t_99), 0)) tn_panic(217, 16257122606, 0, 0);
int64_t t_100 = (int64_t)t_99;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_21, 0)) tn_panic(1, 16257122606, t_100, l_21);
S_real_Fix t_101 = ((S_real_Fix *)d_21)[t_100];
int32_t t_102 = f__part_real_Fix__view_orb_marks(t_98, t_101);
t_90 = t_102;
break;
}
default: {
t_90 = 0;
break;
}
}
v25 = t_90;
int64_t t_103 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_22, 0)) tn_panic(1, 16257122607, t_103, l_22);
int32_t t_104 = ((tn_u8 *)d_22)[t_103];
if ((v25 != t_104)) {
int64_t t_105 = (int64_t)v21;
if (__builtin_expect((uint8_t)v25 != v25, 0)) tn_panic(17, 16257122608, v25, 1);
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_22, 0)) tn_panic(1, 16257122608, t_105, l_22);
((tn_u8 *)d_22)[t_105] = v25;
f__again_view_orb_marks(v0, v21, 4);
}
}

}

return v13;
}
static inline uint8_t f_scan_real_Float_(S_view_orb_marks_OrbPieces * v0, tn_arr * v1, tn_arr * v2, S_view_marks2_MarkCells * v3, S_view_marks2_MarkCells * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int32_t v8, uint8_t v9, uint8_t v10) {
int32_t v11;
uint8_t v12;
uint8_t v13;
tn_arr * v14;
tn_arr * v15;
tn_arr * v16;
tn_arr * v17;
tn_arr * v18;
tn_arr * v19;
tn_arr * v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
int32_t v25;
int32_t t_1 = v1->len;
v11 = t_1;
int32_t t_2 = v2->len;
v12 = (t_2 == v11);
v13 = 0;
tn_arr * t_3 = v3->f1;
v14 = t_3;
tn_arr * t_4 = v3->f2;
v15 = t_4;
tn_arr * t_5 = v3->f0;
v16 = t_5;
tn_arr * t_6 = v4->f1;
v17 = t_6;
tn_arr * t_7 = v4->f2;
v18 = t_7;
tn_arr * t_8 = v4->f0;
v19 = t_8;
tn_arr * t_9 = v4->f3;
v20 = t_9;
int32_t t_10 = v11;
int64_t l_11 = v1->len; void *d_11 = (void *)v1->p;
int64_t l_12 = v20->len; void *d_12 = (void *)v20->p;
int64_t l_13 = v14->len; void *d_13 = (void *)v14->p;
int64_t l_14 = v15->len; void *d_14 = (void *)v15->p;
int64_t l_15 = v18->len; void *d_15 = (void *)v18->p;
int64_t l_16 = v2->len; void *d_16 = (void *)v2->p;
int64_t l_17 = v16->len; void *d_17 = (void *)v16->p;
int64_t l_18 = v19->len; void *d_18 = (void *)v19->p;
int64_t l_19 = v17->len; void *d_19 = (void *)v17->p;
int64_t l_20 = v6->len; void *d_20 = (void *)v6->p;
int64_t l_21 = v7->len; void *d_21 = (void *)v7->p;
int64_t l_22 = v5->len; void *d_22 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12) && tn_fits(INT64_C(0), 0, t_10, l_13) && tn_fits(INT64_C(0), 0, t_10, l_14) && tn_fits(INT64_C(0), 0, t_10, l_15) && tn_fits(INT64_C(0), 0, t_10, l_16) && tn_fits(INT64_C(0), 0, t_10, l_17) && tn_fits(INT64_C(0), 0, t_10, l_18) && tn_fits(INT64_C(0), 0, t_10, l_19) && tn_fits(INT64_C(0), 0, t_10, l_20) && tn_fits(INT64_C(0), 0, t_10, l_22), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_10; v21++) {
int32_t t_23;
int32_t t_24 = ((tn_u8 *)d_11)[(int64_t)v21];
uint8_t t_25 = ((t_24 & 32) != 0);
switch (t_25) {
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
v22 = t_23;
int32_t t_26 = ((tn_u8 *)d_12)[(int64_t)v21];
if ((v22 != t_26)) {
int64_t t_27 = (int64_t)v21;
if (__builtin_expect((uint8_t)v22 != v22, 0)) tn_panic(17, 16257122584, v22, 1);
((tn_u8 *)d_12)[t_27] = v22;
f__again_around(v0, v21, 8);
}
int32_t t_28;
uint8_t t_29 = v10;
switch (t_29) {
case INT64_C(1):
{
int32_t t_30 = ((tn_u8 *)d_13)[(int64_t)v21];
t_28 = t_30;
break;
}
default: {
t_28 = 0;
break;
}
}
v23 = t_28;
if (v10) {
int32_t t_31;
uint8_t t_32 = (v23 != 0);
switch (t_32) {
case INT64_C(1):
{
int32_t t_33 = ((tn_u8 *)d_14)[(int64_t)v21];
t_31 = (t_33 & v8);
break;
}
default: {
t_31 = 0;
break;
}
}
v24 = t_31;
int32_t t_34 = ((tn_u8 *)d_15)[(int64_t)v21];
if ((v24 != t_34)) {
int64_t t_35 = (int64_t)v21;
if (__builtin_expect((uint8_t)v24 != v24, 0)) tn_panic(17, 16257122591, v24, 1);
((tn_u8 *)d_15)[t_35] = v24;
f__again_view_orb_marks(v0, v21, 4);
}
}
uint8_t t_36 = v12;
if (t_36) {
int32_t t_37 = ((tn_u8 *)d_16)[(int64_t)v21];
t_36 = (t_37 != 2);
}
if (t_36) {
continue;
}
uint8_t t_38 = v9;
if (t_38) {
int32_t t_39 = ((tn_u8 *)d_17)[(int64_t)v21];
int32_t t_40 = ((tn_u8 *)d_18)[(int64_t)v21];
t_38 = (t_39 != t_40);
}
if (t_38) {
int64_t t_41 = (int64_t)v21;
int32_t t_42 = ((tn_u8 *)d_17)[(int64_t)v21];
((tn_u8 *)d_18)[t_41] = t_42;
f__again_around(v0, v21, 1);
}
if ((!v10)) {
continue;
}
int32_t t_43 = ((tn_u8 *)d_19)[(int64_t)v21];
if ((v23 != t_43)) {
int64_t t_44 = (int64_t)v21;
if (__builtin_expect((uint8_t)v23 != v23, 0)) tn_panic(17, 16257122602, v23, 1);
((tn_u8 *)d_19)[t_44] = v23;
v13 = 1;
f__again_around(v0, v21, ((2 | 1) | 4));
}
int32_t t_45;
int32_t t_46 = ((tn_u8 *)d_15)[(int64_t)v21];
uint8_t t_47 = (t_46 != 0);
if (t_47) {
t_47 = (v23 != 0);
}
uint8_t t_48 = t_47;
if (t_48) {
int32_t t_49 = v7->len;
t_48 = (v23 <= t_49);
}
uint8_t t_50 = t_48;
switch (t_50) {
case INT64_C(1):
{
S_real_Float t_51 = ((S_real_Float *)d_20)[(int64_t)v21];
int32_t t_52; if (__builtin_expect(__builtin_sub_overflow(v23, 1, &t_52), 0)) tn_panic(217, 16257122606, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_21, 0)) tn_panic(1, 16257122606, t_53, l_21);
S_real_Float t_54 = ((S_real_Float *)d_21)[t_53];
int32_t t_55 = f__part_real_Float__view_orb_marks(t_51, t_54);
t_45 = t_55;
break;
}
default: {
t_45 = 0;
break;
}
}
v25 = t_45;
int32_t t_56 = ((tn_u8 *)d_22)[(int64_t)v21];
if ((v25 != t_56)) {
int64_t t_57 = (int64_t)v21;
if (__builtin_expect((uint8_t)v25 != v25, 0)) tn_panic(17, 16257122608, v25, 1);
((tn_u8 *)d_22)[t_57] = v25;
f__again_view_orb_marks(v0, v21, 4);
}
}
} else {
for (v21 = 0; v21 < t_10; v21++) {
int32_t t_58;
int64_t t_59 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_11, 0)) tn_panic(1, 16257122582, t_59, l_11);
int32_t t_60 = ((tn_u8 *)d_11)[t_59];
uint8_t t_61 = ((t_60 & 32) != 0);
switch (t_61) {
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
v22 = t_58;
int64_t t_62 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_12, 0)) tn_panic(1, 16257122583, t_62, l_12);
int32_t t_63 = ((tn_u8 *)d_12)[t_62];
if ((v22 != t_63)) {
int64_t t_64 = (int64_t)v21;
if (__builtin_expect((uint8_t)v22 != v22, 0)) tn_panic(17, 16257122584, v22, 1);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_12, 0)) tn_panic(1, 16257122584, t_64, l_12);
((tn_u8 *)d_12)[t_64] = v22;
f__again_around(v0, v21, 8);
}
int32_t t_65;
uint8_t t_66 = v10;
switch (t_66) {
case INT64_C(1):
{
int64_t t_67 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_13, 0)) tn_panic(1, 16257122587, t_67, l_13);
int32_t t_68 = ((tn_u8 *)d_13)[t_67];
t_65 = t_68;
break;
}
default: {
t_65 = 0;
break;
}
}
v23 = t_65;
if (v10) {
int32_t t_69;
uint8_t t_70 = (v23 != 0);
switch (t_70) {
case INT64_C(1):
{
int64_t t_71 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_14, 0)) tn_panic(1, 16257122589, t_71, l_14);
int32_t t_72 = ((tn_u8 *)d_14)[t_71];
t_69 = (t_72 & v8);
break;
}
default: {
t_69 = 0;
break;
}
}
v24 = t_69;
int64_t t_73 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_15, 0)) tn_panic(1, 16257122590, t_73, l_15);
int32_t t_74 = ((tn_u8 *)d_15)[t_73];
if ((v24 != t_74)) {
int64_t t_75 = (int64_t)v21;
if (__builtin_expect((uint8_t)v24 != v24, 0)) tn_panic(17, 16257122591, v24, 1);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_15, 0)) tn_panic(1, 16257122591, t_75, l_15);
((tn_u8 *)d_15)[t_75] = v24;
f__again_view_orb_marks(v0, v21, 4);
}
}
uint8_t t_76 = v12;
if (t_76) {
int64_t t_77 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_16, 0)) tn_panic(1, 16257122595, t_77, l_16);
int32_t t_78 = ((tn_u8 *)d_16)[t_77];
t_76 = (t_78 != 2);
}
if (t_76) {
continue;
}
uint8_t t_79 = v9;
if (t_79) {
int64_t t_80 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_17, 0)) tn_panic(1, 16257122596, t_80, l_17);
int32_t t_81 = ((tn_u8 *)d_17)[t_80];
int64_t t_82 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_18, 0)) tn_panic(1, 16257122596, t_82, l_18);
int32_t t_83 = ((tn_u8 *)d_18)[t_82];
t_79 = (t_81 != t_83);
}
if (t_79) {
int64_t t_84 = (int64_t)v21;
int64_t t_85 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_17, 0)) tn_panic(1, 16257122597, t_85, l_17);
int32_t t_86 = ((tn_u8 *)d_17)[t_85];
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_18, 0)) tn_panic(1, 16257122597, t_84, l_18);
((tn_u8 *)d_18)[t_84] = t_86;
f__again_around(v0, v21, 1);
}
if ((!v10)) {
continue;
}
int64_t t_87 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_19, 0)) tn_panic(1, 16257122601, t_87, l_19);
int32_t t_88 = ((tn_u8 *)d_19)[t_87];
if ((v23 != t_88)) {
int64_t t_89 = (int64_t)v21;
if (__builtin_expect((uint8_t)v23 != v23, 0)) tn_panic(17, 16257122602, v23, 1);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_19, 0)) tn_panic(1, 16257122602, t_89, l_19);
((tn_u8 *)d_19)[t_89] = v23;
v13 = 1;
f__again_around(v0, v21, ((2 | 1) | 4));
}
int32_t t_90;
int64_t t_91 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_15, 0)) tn_panic(1, 16257122606, t_91, l_15);
int32_t t_92 = ((tn_u8 *)d_15)[t_91];
uint8_t t_93 = (t_92 != 0);
if (t_93) {
t_93 = (v23 != 0);
}
uint8_t t_94 = t_93;
if (t_94) {
int32_t t_95 = v7->len;
t_94 = (v23 <= t_95);
}
uint8_t t_96 = t_94;
switch (t_96) {
case INT64_C(1):
{
int64_t t_97 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_20, 0)) tn_panic(1, 16257122606, t_97, l_20);
S_real_Float t_98 = ((S_real_Float *)d_20)[t_97];
int32_t t_99; if (__builtin_expect(__builtin_sub_overflow(v23, 1, &t_99), 0)) tn_panic(217, 16257122606, 0, 0);
int64_t t_100 = (int64_t)t_99;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_21, 0)) tn_panic(1, 16257122606, t_100, l_21);
S_real_Float t_101 = ((S_real_Float *)d_21)[t_100];
int32_t t_102 = f__part_real_Float__view_orb_marks(t_98, t_101);
t_90 = t_102;
break;
}
default: {
t_90 = 0;
break;
}
}
v25 = t_90;
int64_t t_103 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_22, 0)) tn_panic(1, 16257122607, t_103, l_22);
int32_t t_104 = ((tn_u8 *)d_22)[t_103];
if ((v25 != t_104)) {
int64_t t_105 = (int64_t)v21;
if (__builtin_expect((uint8_t)v25 != v25, 0)) tn_panic(17, 16257122608, v25, 1);
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_22, 0)) tn_panic(1, 16257122608, t_105, l_22);
((tn_u8 *)d_22)[t_105] = v25;
f__again_view_orb_marks(v0, v21, 4);
}
}

}

return v13;
}
static inline int32_t f__part_real_Fix__view_orb_marks(S_real_Fix v0, S_real_Fix v1) {
uint8_t t_1 = f____real_n_4(v0, v1);
uint8_t t_2 = t_1;
if (!t_2) {
S_real_Fix t_3 = f_whole_real(v1, INT64_C(0));
uint8_t t_4 = f____real_n_3(v1, t_3);
t_2 = t_4;
}
if (t_2) {
return 0;
}
S_real_Fix t_5 = f___real_n_3(v0, v1);
double t_6 = f_float_real(t_5);
int32_t t_7 = tn_f2i32((((1.0) - t_6) * (15.0)));
int32_t t_8 = 0 > t_7 ? 0 : t_7;
int32_t t_9 = 15 < t_8 ? 15 : t_8;
return (1 + t_9);
}
static inline int32_t f__part_real_Float__view_orb_marks(S_real_Float v0, S_real_Float v1) {
uint8_t t_1 = f____real_n_7(v0, v1);
uint8_t t_2 = t_1;
if (!t_2) {
S_real_Float t_3 = f_whole_real_n(v1, INT64_C(0));
uint8_t t_4 = f____real_n_6(v1, t_3);
t_2 = t_4;
}
if (t_2) {
return 0;
}
S_real_Float t_5 = f___real_n_8(v0, v1);
double t_6 = f_float_real_n(t_5);
int32_t t_7 = tn_f2i32((((1.0) - t_6) * (15.0)));
int32_t t_8 = 0 > t_7 ? 0 : t_7;
int32_t t_9 = 15 < t_8 ? 15 : t_8;
return (1 + t_9);
}
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct ivec4 { int32_t x; int32_t y; int32_t z; int32_t w; } ivec4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ivec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ivec4) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, x) == 0);
FL_STATIC_ASSERT(offsetof(ivec4, y) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, z) == 8);
FL_STATIC_ASSERT(offsetof(ivec4, w) == 12);
typedef struct LandLook { float fill; float border; float room; float lift; bool fine; } LandLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandLook) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(LandLook) == 4);
FL_STATIC_ASSERT(offsetof(LandLook, fill) == 0);
FL_STATIC_ASSERT(offsetof(LandLook, border) == 4);
FL_STATIC_ASSERT(offsetof(LandLook, room) == 8);
FL_STATIC_ASSERT(offsetof(LandLook, lift) == 12);
FL_STATIC_ASSERT(offsetof(LandLook, fine) == 16);
typedef struct MarkPoint { float x; float y; float z; float nx; float ny; float nz; uint32_t rgba; } MarkPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MarkPoint) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(MarkPoint) == 4);
FL_STATIC_ASSERT(offsetof(MarkPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(MarkPoint, y) == 4);
FL_STATIC_ASSERT(offsetof(MarkPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(MarkPoint, nx) == 12);
FL_STATIC_ASSERT(offsetof(MarkPoint, ny) == 16);
FL_STATIC_ASSERT(offsetof(MarkPoint, nz) == 20);
FL_STATIC_ASSERT(offsetof(MarkPoint, rgba) == 24);
typedef struct RockLook { float rock_r; float rock_g; float rock_b; float vein_r; float vein_g; float vein_b; int32_t style; } RockLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RockLook) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(RockLook) == 4);
FL_STATIC_ASSERT(offsetof(RockLook, rock_r) == 0);
FL_STATIC_ASSERT(offsetof(RockLook, rock_g) == 4);
FL_STATIC_ASSERT(offsetof(RockLook, rock_b) == 8);
FL_STATIC_ASSERT(offsetof(RockLook, vein_r) == 12);
FL_STATIC_ASSERT(offsetof(RockLook, vein_g) == 16);
FL_STATIC_ASSERT(offsetof(RockLook, vein_b) == 20);
FL_STATIC_ASSERT(offsetof(RockLook, style) == 24);
typedef struct WayLook { float r; float g; float b; float edge_r; float edge_g; float edge_b; float wide; float strong; bool fine; } WayLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WayLook) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(WayLook) == 4);
FL_STATIC_ASSERT(offsetof(WayLook, r) == 0);
FL_STATIC_ASSERT(offsetof(WayLook, g) == 4);
FL_STATIC_ASSERT(offsetof(WayLook, b) == 8);
FL_STATIC_ASSERT(offsetof(WayLook, edge_r) == 12);
FL_STATIC_ASSERT(offsetof(WayLook, edge_g) == 16);
FL_STATIC_ASSERT(offsetof(WayLook, edge_b) == 20);
FL_STATIC_ASSERT(offsetof(WayLook, wide) == 24);
FL_STATIC_ASSERT(offsetof(WayLook, strong) == 28);
FL_STATIC_ASSERT(offsetof(WayLook, fine) == 32);
typedef struct WayRow { int64_t a; int64_t b; int32_t first; int32_t count; int32_t offset; } WayRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WayRow) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(WayRow) == 8);
FL_STATIC_ASSERT(offsetof(WayRow, a) == 0);
FL_STATIC_ASSERT(offsetof(WayRow, b) == 8);
FL_STATIC_ASSERT(offsetof(WayRow, first) == 16);
FL_STATIC_ASSERT(offsetof(WayRow, count) == 20);
FL_STATIC_ASSERT(offsetof(WayRow, offset) == 24);
typedef struct WayBlock { int64_t who; float x; float y; float z; float r; } WayBlock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WayBlock) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WayBlock) == 8);
FL_STATIC_ASSERT(offsetof(WayBlock, who) == 0);
FL_STATIC_ASSERT(offsetof(WayBlock, x) == 8);
FL_STATIC_ASSERT(offsetof(WayBlock, y) == 12);
FL_STATIC_ASSERT(offsetof(WayBlock, z) == 16);
FL_STATIC_ASSERT(offsetof(WayBlock, r) == 20);
typedef struct PathLook { float r; float g; float b; float edge_r; float edge_g; float edge_b; float strong; float wide; float usual; float shift; bool sides; bool all; } PathLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PathLook) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(PathLook) == 4);
FL_STATIC_ASSERT(offsetof(PathLook, r) == 0);
FL_STATIC_ASSERT(offsetof(PathLook, g) == 4);
FL_STATIC_ASSERT(offsetof(PathLook, b) == 8);
FL_STATIC_ASSERT(offsetof(PathLook, edge_r) == 12);
FL_STATIC_ASSERT(offsetof(PathLook, edge_g) == 16);
FL_STATIC_ASSERT(offsetof(PathLook, edge_b) == 20);
FL_STATIC_ASSERT(offsetof(PathLook, strong) == 24);
FL_STATIC_ASSERT(offsetof(PathLook, wide) == 28);
FL_STATIC_ASSERT(offsetof(PathLook, usual) == 32);
FL_STATIC_ASSERT(offsetof(PathLook, shift) == 36);
FL_STATIC_ASSERT(offsetof(PathLook, sides) == 40);
FL_STATIC_ASSERT(offsetof(PathLook, all) == 41);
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
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_vec3
#define FL_TYPE_fl_arr_vec3
typedef struct { vec3 *ptr; int64_t len; } fl_arr_vec3;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec3) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__f32
#define FL_TYPE_fl_fn_f32_f32__f32
typedef struct { float (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_i8
#define FL_TYPE_fl_arr_i8
typedef struct { int8_t *ptr; int64_t len; } fl_arr_i8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MarkPoint
#define FL_TYPE_fl_arr_MarkPoint
typedef struct { MarkPoint *ptr; int64_t len; } fl_arr_MarkPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MarkPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RockLook
#define FL_TYPE_fl_arr_RockLook
typedef struct { RockLook *ptr; int64_t len; } fl_arr_RockLook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RockLook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WayRow
#define FL_TYPE_fl_arr_WayRow
typedef struct { WayRow *ptr; int64_t len; } fl_arr_WayRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WayRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WayBlock
#define FL_TYPE_fl_arr_WayBlock
typedef struct { WayBlock *ptr; int64_t len; } fl_arr_WayBlock;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WayBlock) == FL_ALIGNOF(int64_t));
#endif
void nemi_fdg_marks_land(int32_t w, int32_t h, fl_fn_f32_f32__f32 ground, fl_arr_u8 owners, fl_arr_u8 rock, fl_arr_i16 rooms, LandLook look, fl_arr_vec3 colours, fl_arr_vec3 floors, ivec4 area, fl_arr_MarkPoint points, fl_arr_u32 corners, fl_arr_MarkPoint lines, fl_arr_u32 line_corners, fl_arr_long told);
void nemi_fdg_marks_round_land(int32_t w, int32_t h, fl_fn_f32_f32__f32 ground, fl_arr_f32 share, LandLook look, vec3 colour, ivec4 area, fl_arr_MarkPoint points, fl_arr_u32 corners, fl_arr_MarkPoint lines, fl_arr_u32 line_corners, fl_arr_long told);
void nemi_fdg_marks_rock(int32_t w, int32_t h, fl_fn_f32_f32__f32 ground, fl_arr_RockLook kinds, fl_arr_u8 rock, fl_arr_u8 walls, fl_arr_vec3 colours, float high, bool fine, ivec4 area, fl_arr_MarkPoint a, fl_arr_u32 a_corners, fl_arr_MarkPoint b, fl_arr_u32 b_corners, fl_arr_MarkPoint c, fl_arr_u32 c_corners, fl_arr_long told);
int64_t nemi_fdg_marks_wanted(int32_t w, int32_t h, fl_fn_f32_f32__f32 ground, fl_arr_u8 rock, fl_arr_u8 marks, vec3 colour, float high, ivec4 area, fl_arr_MarkPoint points, fl_arr_u32 corners);
int64_t nemi_fdg_marks_progress(int32_t w, int32_t h, fl_fn_f32_f32__f32 ground, fl_arr_int cells, fl_arr_u8 seen, fl_arr_u8 now, fl_arr_u8 sight, fl_arr_Fix left, fl_arr_Fix hard, vec3 colour, float high, fl_arr_MarkPoint points, fl_arr_u32 corners);
int64_t nemi_fdg_marks_progress_float(int32_t w, int32_t h, fl_fn_f32_f32__f32 ground, fl_arr_int cells, fl_arr_u8 seen, fl_arr_u8 now, fl_arr_u8 sight, fl_arr_Float left, fl_arr_Float hard, vec3 colour, float high, fl_arr_MarkPoint points, fl_arr_u32 corners);
int64_t nemi_fdg_marks_roads(int32_t w, int32_t h, fl_fn_f32_f32__f32 ground, fl_arr_u8 seen, WayLook look, ivec4 area, bool slabs, fl_arr_MarkPoint points, fl_arr_u32 corners);
int32_t nemi_fdg_marks_learn(fl_arr_u8 flags, fl_arr_u8 rock, fl_arr_i8 level, fl_arr_u8 seen_rock, fl_arr_u8 seen_roads);
fl_arr_int nemi_fdg_marks_scan(int32_t w, int32_t h, fl_arr_u8 bits, fl_arr_u8 flags, fl_arr_u8 sight, fl_arr_u8 owners, fl_arr_u8 rock, fl_arr_u8 marks, fl_arr_u8 slabs, fl_arr_u8 walls, fl_arr_i16 rooms, fl_arr_u8 seen_owners, fl_arr_u8 seen_rock, fl_arr_u8 seen_marks, fl_arr_u8 seen_roads, fl_arr_u8 seen_slabs, fl_arr_u8 seen_walls, fl_arr_i16 seen_rooms, int32_t bit, bool land, bool slabbed);
void nemi_fdg_marks_owners(fl_arr_u8 seen, fl_arr_u8 found);
void nemi_fdg_marks_change(int32_t w, int32_t h, fl_arr_u8 bits, fl_arr_u8 seen, fl_arr_u8 rock, int32_t owner, fl_arr_f32 share, float step, bool first);
fl_arr_int nemi_fdg_marks_in_view(int32_t w, int32_t h, fl_arr_f32 matrix, float low, float high);
void nemi_fdg_marks_grain(int32_t n, bool stones, fl_arr_u32 a2);
void nemi_fdg_orb_marks_land(int32_t cells, int32_t k, float radius, fl_arr_f32 heights, ivec4 face, fl_arr_int beside, fl_arr_u8 owners, fl_arr_u8 rock, LandLook look, fl_arr_vec3 colours, ivec4 area, fl_arr_MarkPoint points, fl_arr_u32 corners, fl_arr_MarkPoint lines, fl_arr_u32 line_corners, fl_arr_long told);
void nemi_fdg_orb_marks_rock(int32_t cells, int32_t k, float radius, fl_arr_f32 heights, ivec4 face, fl_arr_int beside, fl_arr_RockLook kinds, fl_arr_u8 rock, float high, bool fine, ivec4 area, fl_arr_MarkPoint a, fl_arr_u32 a_corners, fl_arr_MarkPoint b, fl_arr_u32 b_corners, fl_arr_MarkPoint c, fl_arr_u32 c_corners, fl_arr_long told);
int64_t nemi_fdg_orb_marks_wanted(int32_t cells, int32_t k, float radius, fl_arr_f32 heights, ivec4 face, fl_arr_int beside, fl_arr_u8 rock, fl_arr_u8 wants, fl_arr_u8 done, vec3 colour, float high, ivec4 area, fl_arr_MarkPoint points, fl_arr_u32 corners);
int64_t nemi_fdg_orb_marks_roads(int32_t cells, int32_t k, float radius, fl_arr_f32 heights, ivec4 face, fl_arr_int beside, fl_arr_u8 seen, WayLook look, ivec4 area, fl_arr_MarkPoint points, fl_arr_u32 corners);
bool nemi_fdg_orb_marks_scan(int32_t row, fl_arr_int place, fl_arr_int beside, fl_arr_u8 bits, fl_arr_u8 flags, fl_arr_u8 sight, fl_arr_u8 owners, fl_arr_u8 rock, fl_arr_u8 marks, fl_arr_u8 seen_owners, fl_arr_u8 seen_rock, fl_arr_u8 seen_marks, fl_arr_u8 seen_roads, fl_arr_u8 done, fl_arr_Fix left, fl_arr_Fix hard, int32_t bit, bool land, bool rocks);
bool nemi_fdg_orb_marks_scan_float(int32_t row, fl_arr_int place, fl_arr_int beside, fl_arr_u8 bits, fl_arr_u8 flags, fl_arr_u8 sight, fl_arr_u8 owners, fl_arr_u8 rock, fl_arr_u8 marks, fl_arr_u8 seen_owners, fl_arr_u8 seen_rock, fl_arr_u8 seen_marks, fl_arr_u8 seen_roads, fl_arr_u8 done, fl_arr_Float left, fl_arr_Float hard, int32_t bit, bool land, bool rocks);
int64_t nemi_fdg_marks_paths(int32_t cells, int32_t k, float radius, fl_arr_f32 heights, fl_fn_f32_f32__f32 ground, float lift, fl_arr_WayRow rows, fl_arr_vec3 places, fl_arr_WayBlock blocks, fl_arr_vec3 ends, PathLook look, fl_arr_MarkPoint points, fl_arr_u32 corners);
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
static inline S_ivec4 fl_in_ivec4(ivec4 v) { S_ivec4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(ivec4) == sizeof(S_ivec4));
static inline S_view_marks2_LandLook fl_in_LandLook(LandLook v) { S_view_marks2_LandLook r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(LandLook) == sizeof(S_view_marks2_LandLook));
static inline S_view_marks2_WayLook fl_in_WayLook(WayLook v) { S_view_marks2_WayLook r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(WayLook) == sizeof(S_view_marks2_WayLook));
static inline S_view_ways_PathLook fl_in_PathLook(PathLook v) { S_view_ways_PathLook r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PathLook) == sizeof(S_view_ways_PathLook));
static float fl_tramp_4ff75b80(void *self, float b0, float b1) {
	float r = ((float (*)(void *, float, float))((void **)self)[1])(((void **)self)[2], (float)(b0), (float)(b1));
	return (float)(r);
}
__attribute__((visibility("default"))) void nemi_fdg_marks_land(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4, fl_arr_i16 fl_a5, LandLook fl_a6, fl_arr_vec3 fl_a7, fl_arr_vec3 fl_a8, ivec4 fl_a9, fl_arr_MarkPoint fl_a10, fl_arr_u32 fl_a11, fl_arr_MarkPoint fl_a12, fl_arr_u32 fl_a13, fl_arr_long fl_a14) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_view_marks2_LandLook q6 = fl_in_LandLook(fl_a6);
		S_ivec4 q9 = fl_in_ivec4(fl_a9);
		int room = tn_lib_room(10);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int16_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_vec3));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_vec3));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(uint32_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(uint32_t));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(int64_t));
		f_land_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_marks_round_land(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_f32 fl_a3, LandLook fl_a4, vec3 fl_a5, ivec4 fl_a6, fl_arr_MarkPoint fl_a7, fl_arr_u32 fl_a8, fl_arr_MarkPoint fl_a9, fl_arr_u32 fl_a10, fl_arr_long fl_a11) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_view_marks2_LandLook q4 = fl_in_LandLook(fl_a4);
		S_vec3 q5 = fl_in_vec3(fl_a5);
		S_ivec4 q6 = fl_in_ivec4(fl_a6);
		int room = tn_lib_room(6);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(uint32_t));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(int64_t));
		f_round_land(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_marks_rock(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_RockLook fl_a3, fl_arr_u8 fl_a4, fl_arr_u8 fl_a5, fl_arr_vec3 fl_a6, float fl_a7, bool fl_a8, ivec4 fl_a9, fl_arr_MarkPoint fl_a10, fl_arr_u32 fl_a11, fl_arr_MarkPoint fl_a12, fl_arr_u32 fl_a13, fl_arr_MarkPoint fl_a14, fl_arr_u32 fl_a15, fl_arr_long fl_a16) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		float q7 = (float)(fl_a7);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		S_ivec4 q9 = fl_in_ivec4(fl_a9);
		int room = tn_lib_room(11);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_view_marks2_RockLook));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_vec3));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(uint32_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(uint32_t));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(uint32_t));
		tn_arr * q16 = tn_lib_view_in(&room, (fl_a16).ptr, (fl_a16).len, sizeof(int64_t));
		f_rock_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_marks_wanted(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4, vec3 fl_a5, float fl_a6, ivec4 fl_a7, fl_arr_MarkPoint fl_a8, fl_arr_u32 fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_vec3 q5 = fl_in_vec3(fl_a5);
		float q6 = (float)(fl_a6);
		S_ivec4 q7 = fl_in_ivec4(fl_a7);
		int room = tn_lib_room(4);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(uint32_t));
		int64_t x = f_wanted_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_marks_progress(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_int fl_a3, fl_arr_u8 fl_a4, fl_arr_u8 fl_a5, fl_arr_u8 fl_a6, fl_arr_Fix fl_a7, fl_arr_Fix fl_a8, vec3 fl_a9, float fl_a10, fl_arr_MarkPoint fl_a11, fl_arr_u32 fl_a12) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_vec3 q9 = fl_in_vec3(fl_a9);
		float q10 = (float)(fl_a10);
		int room = tn_lib_room(8);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_real_Fix));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_real_Fix));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint32_t));
		int64_t x = f_progress_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_marks_progress_float(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_int fl_a3, fl_arr_u8 fl_a4, fl_arr_u8 fl_a5, fl_arr_u8 fl_a6, fl_arr_Float fl_a7, fl_arr_Float fl_a8, vec3 fl_a9, float fl_a10, fl_arr_MarkPoint fl_a11, fl_arr_u32 fl_a12) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_vec3 q9 = fl_in_vec3(fl_a9);
		float q10 = (float)(fl_a10);
		int room = tn_lib_room(8);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_real_Float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_real_Float));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint32_t));
		int64_t x = f_progress_float(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_marks_roads(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_u8 fl_a3, WayLook fl_a4, ivec4 fl_a5, bool fl_a6, fl_arr_MarkPoint fl_a7, fl_arr_u32 fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_view_marks2_WayLook q4 = fl_in_WayLook(fl_a4);
		S_ivec4 q5 = fl_in_ivec4(fl_a5);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		int room = tn_lib_room(3);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint32_t));
		int64_t x = f_roads_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_marks_learn(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, fl_arr_i8 fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		int32_t x = f_learn_view_marks(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_marks_scan(int32_t fl_a0, int32_t fl_a1, fl_arr_u8 fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4, fl_arr_u8 fl_a5, fl_arr_u8 fl_a6, fl_arr_u8 fl_a7, fl_arr_u8 fl_a8, fl_arr_u8 fl_a9, fl_arr_i16 fl_a10, fl_arr_u8 fl_a11, fl_arr_u8 fl_a12, fl_arr_u8 fl_a13, fl_arr_u8 fl_a14, fl_arr_u8 fl_a15, fl_arr_u8 fl_a16, fl_arr_i16 fl_a17, int32_t fl_a18, bool fl_a19, bool fl_a20) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q18 = (int32_t)(fl_a18);
		uint8_t q19 = (uint8_t)((fl_a19) != 0);
		uint8_t q20 = (uint8_t)((fl_a20) != 0);
		int room = tn_lib_room(16);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(uint8_t));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(int16_t));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(uint8_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint8_t));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(uint8_t));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(uint8_t));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(uint8_t));
		tn_arr * q16 = tn_lib_view_in(&room, (fl_a16).ptr, (fl_a16).len, sizeof(uint8_t));
		tn_arr * q17 = tn_lib_view_in(&room, (fl_a17).ptr, (fl_a17).len, sizeof(int16_t));
		tn_arr * x = f_scan_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18, q19, q20);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_marks_owners(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_owners_view_marks(&s0, &s1);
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
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		f_owners_view_marks(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_marks_change(int32_t fl_a0, int32_t fl_a1, fl_arr_u8 fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4, int32_t fl_a5, fl_arr_f32 fl_a6, float fl_a7, bool fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q5 = (int32_t)(fl_a5);
		float q7 = (float)(fl_a7);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int room = tn_lib_room(4);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		f_change_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_marks_in_view(int32_t fl_a0, int32_t fl_a1, fl_arr_f32 fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * x = f_in_view_view_marks(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_marks_grain(int32_t fl_a0, bool fl_a1, fl_arr_u32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(uint32_t));
		f_grain_view_marks(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_orb_marks_land(int32_t fl_a0, int32_t fl_a1, float fl_a2, fl_arr_f32 fl_a3, ivec4 fl_a4, fl_arr_int fl_a5, fl_arr_u8 fl_a6, fl_arr_u8 fl_a7, LandLook fl_a8, fl_arr_vec3 fl_a9, ivec4 fl_a10, fl_arr_MarkPoint fl_a11, fl_arr_u32 fl_a12, fl_arr_MarkPoint fl_a13, fl_arr_u32 fl_a14, fl_arr_long fl_a15) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		S_ivec4 q4 = fl_in_ivec4(fl_a4);
		S_view_marks2_LandLook q8 = fl_in_LandLook(fl_a8);
		S_ivec4 q10 = fl_in_ivec4(fl_a10);
		int room = tn_lib_room(10);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_vec3));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint32_t));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(uint32_t));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(int64_t));
		f_orb_land(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_orb_marks_rock(int32_t fl_a0, int32_t fl_a1, float fl_a2, fl_arr_f32 fl_a3, ivec4 fl_a4, fl_arr_int fl_a5, fl_arr_RockLook fl_a6, fl_arr_u8 fl_a7, float fl_a8, bool fl_a9, ivec4 fl_a10, fl_arr_MarkPoint fl_a11, fl_arr_u32 fl_a12, fl_arr_MarkPoint fl_a13, fl_arr_u32 fl_a14, fl_arr_MarkPoint fl_a15, fl_arr_u32 fl_a16, fl_arr_long fl_a17) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		S_ivec4 q4 = fl_in_ivec4(fl_a4);
		float q8 = (float)(fl_a8);
		uint8_t q9 = (uint8_t)((fl_a9) != 0);
		S_ivec4 q10 = fl_in_ivec4(fl_a10);
		int room = tn_lib_room(11);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_view_marks2_RockLook));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint32_t));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(uint32_t));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q16 = tn_lib_view_in(&room, (fl_a16).ptr, (fl_a16).len, sizeof(uint32_t));
		tn_arr * q17 = tn_lib_view_in(&room, (fl_a17).ptr, (fl_a17).len, sizeof(int64_t));
		f_orb_rock(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_orb_marks_wanted(int32_t fl_a0, int32_t fl_a1, float fl_a2, fl_arr_f32 fl_a3, ivec4 fl_a4, fl_arr_int fl_a5, fl_arr_u8 fl_a6, fl_arr_u8 fl_a7, fl_arr_u8 fl_a8, vec3 fl_a9, float fl_a10, ivec4 fl_a11, fl_arr_MarkPoint fl_a12, fl_arr_u32 fl_a13) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		S_ivec4 q4 = fl_in_ivec4(fl_a4);
		S_vec3 q9 = fl_in_vec3(fl_a9);
		float q10 = (float)(fl_a10);
		S_ivec4 q11 = fl_in_ivec4(fl_a11);
		int room = tn_lib_room(7);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(uint32_t));
		int64_t x = f_orb_wanted(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_orb_marks_roads(int32_t fl_a0, int32_t fl_a1, float fl_a2, fl_arr_f32 fl_a3, ivec4 fl_a4, fl_arr_int fl_a5, fl_arr_u8 fl_a6, WayLook fl_a7, ivec4 fl_a8, fl_arr_MarkPoint fl_a9, fl_arr_u32 fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		S_ivec4 q4 = fl_in_ivec4(fl_a4);
		S_view_marks2_WayLook q7 = fl_in_WayLook(fl_a7);
		S_ivec4 q8 = fl_in_ivec4(fl_a8);
		int room = tn_lib_room(5);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(uint32_t));
		int64_t x = f_orb_roads(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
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
__attribute__((visibility("default"))) bool nemi_fdg_orb_marks_scan(int32_t fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4, fl_arr_u8 fl_a5, fl_arr_u8 fl_a6, fl_arr_u8 fl_a7, fl_arr_u8 fl_a8, fl_arr_u8 fl_a9, fl_arr_u8 fl_a10, fl_arr_u8 fl_a11, fl_arr_u8 fl_a12, fl_arr_u8 fl_a13, fl_arr_Fix fl_a14, fl_arr_Fix fl_a15, int32_t fl_a16, bool fl_a17, bool fl_a18) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q16 = (int32_t)(fl_a16);
		uint8_t q17 = (uint8_t)((fl_a17) != 0);
		uint8_t q18 = (uint8_t)((fl_a18) != 0);
		int room = tn_lib_room(15);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(uint8_t));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(uint8_t));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(uint8_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint8_t));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(uint8_t));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(S_real_Fix));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(S_real_Fix));
		uint8_t x = f_orb_scan(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18);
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
__attribute__((visibility("default"))) bool nemi_fdg_orb_marks_scan_float(int32_t fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4, fl_arr_u8 fl_a5, fl_arr_u8 fl_a6, fl_arr_u8 fl_a7, fl_arr_u8 fl_a8, fl_arr_u8 fl_a9, fl_arr_u8 fl_a10, fl_arr_u8 fl_a11, fl_arr_u8 fl_a12, fl_arr_u8 fl_a13, fl_arr_Float fl_a14, fl_arr_Float fl_a15, int32_t fl_a16, bool fl_a17, bool fl_a18) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q16 = (int32_t)(fl_a16);
		uint8_t q17 = (uint8_t)((fl_a17) != 0);
		uint8_t q18 = (uint8_t)((fl_a18) != 0);
		int room = tn_lib_room(15);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(uint8_t));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(uint8_t));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(uint8_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint8_t));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(uint8_t));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(S_real_Float));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(S_real_Float));
		uint8_t x = f_orb_scan_float(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_marks_paths(int32_t fl_a0, int32_t fl_a1, float fl_a2, fl_arr_f32 fl_a3, fl_fn_f32_f32__f32 fl_a4, float fl_a5, fl_arr_WayRow fl_a6, fl_arr_vec3 fl_a7, fl_arr_WayBlock fl_a8, fl_arr_vec3 fl_a9, PathLook fl_a10, fl_arr_MarkPoint fl_a11, fl_arr_u32 fl_a12) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		void * q4 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a4).fn, (fl_a4).ctx);
		float q5 = (float)(fl_a5);
		S_view_ways_PathLook q10 = fl_in_PathLook(fl_a10);
		int room = tn_lib_room(7);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_view_ways_WayRow));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_vec3));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_view_ways_WayBlock));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_vec3));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(S_view_marks2_MarkPoint));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint32_t));
		int64_t x = f_paths_view_marks(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12);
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
