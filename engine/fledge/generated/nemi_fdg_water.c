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
typedef struct S_ground_rings__Part S_ground_rings__Part;
typedef struct S_ripple_plan_RippleWork S_ripple_plan_RippleWork;
typedef struct S_ripple_plan_RippleWay S_ripple_plan_RippleWay;
typedef struct S_ripple_plan_RippleTimes S_ripple_plan_RippleTimes;
typedef struct S_ripple_plan_RippleKind S_ripple_plan_RippleKind;
typedef struct S_ripple_plan_RippleChoice S_ripple_plan_RippleChoice;
typedef struct S_ripple_plan_RipplePart S_ripple_plan_RipplePart;
typedef struct S_ripple_plan_RippleSlot S_ripple_plan_RippleSlot;
typedef struct S_ripple_plan_RippleSeat S_ripple_plan_RippleSeat;
typedef struct S_ripple_plan_RippleSpan S_ripple_plan_RippleSpan;
typedef struct S_water_budget_WaterBudget S_water_budget_WaterBudget;
typedef struct S_water_budget_RingShare S_water_budget_RingShare;
typedef struct S_water_budget_WaterGuard S_water_budget_WaterGuard;
typedef struct S_water_budget_WaterPicture S_water_budget_WaterPicture;
typedef struct S_water_looks_WaterDraw S_water_looks_WaterDraw;
typedef struct S_water_scene_WaterWind S_water_scene_WaterWind;
typedef struct S_water_scene_WaterGust S_water_scene_WaterGust;
typedef struct S_water_sheet_SheetPoint S_water_sheet_SheetPoint;
typedef struct S_water_sheet_FallPoint S_water_sheet_FallPoint;
typedef struct S_water2__Near__f906d79d S_water2__Near__f906d79d;
typedef struct S_water2__Near__f12689fe S_water2__Near__f12689fe;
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
struct S_ripple_plan_RippleWork { uint32_t f0; uint32_t f1; uint32_t f2; uint32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleWork) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWork, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWork, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWork, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWork, f3) == 12, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleWork) == 16, "layout");
#endif
struct S_ripple_plan_RippleWay { uint64_t f0; uint64_t f1; int32_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleWay) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWay, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWay, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWay, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleWay, f3) == 20, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleWay) == 24, "layout");
#endif
struct S_ripple_plan_RippleTimes { uint32_t f0; uint32_t f1; uint32_t f2; uint32_t f3; uint32_t f4; double f5; uint32_t f6; double f7; uint32_t f8; uint64_t f9; uint64_t f10; uint64_t f11; uint64_t f12; uint64_t f13; uint8_t f14; uint8_t f15; uint32_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleTimes) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f9) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f10) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f11) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f12) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f13) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f14) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f15) == 97, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleTimes, f16) == 100, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleTimes) == 104, "layout");
#endif
struct S_ripple_plan_RippleKind { uint32_t f0; uint32_t f1; uint32_t f2; uint32_t f3; uint32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleKind) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleKind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleKind, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleKind, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleKind, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleKind, f4) == 16, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleKind) == 20, "layout");
#endif
struct S_ripple_plan_RippleChoice { double f0; double f1; uint32_t f2; uint32_t f3; int32_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleChoice) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleChoice, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleChoice, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleChoice, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleChoice, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleChoice, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleChoice, f5) == 28, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleChoice) == 32, "layout");
#endif
struct S_ripple_plan_RipplePart { uint32_t f0; uint32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RipplePart) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RipplePart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RipplePart, f1) == 4, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RipplePart) == 8, "layout");
#endif
struct S_ripple_plan_RippleSlot { uint8_t f0; uint8_t f1; uint64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleSlot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSlot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSlot, f1) == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSlot, f2) == 8, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleSlot) == 16, "layout");
#endif
struct S_ripple_plan_RippleSeat { int32_t f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleSeat) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSeat, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSeat, f1) == 4, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleSeat) == 8, "layout");
#endif
struct S_ripple_plan_RippleSpan { uint32_t f0; uint32_t f1; uint32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ripple_plan_RippleSpan) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSpan, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSpan, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ripple_plan_RippleSpan, f2) == 8, "layout");
_Static_assert(sizeof(struct S_ripple_plan_RippleSpan) == 12, "layout");
#endif
struct S_water_budget_WaterBudget { uint8_t f0; float f1; float f2; uint32_t f3; uint32_t f4; float f5; float f6; uint32_t f7; float f8; uint64_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_budget_WaterBudget) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterBudget, f9) == 40, "layout");
_Static_assert(sizeof(struct S_water_budget_WaterBudget) == 48, "layout");
#endif
struct S_water_budget_RingShare { float f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_budget_RingShare) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_RingShare, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_RingShare, f1) == 4, "layout");
_Static_assert(sizeof(struct S_water_budget_RingShare) == 8, "layout");
#endif
struct S_water_budget_WaterGuard { uint64_t f0; uint64_t f1; double f2; double f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; uint8_t f8; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_budget_WaterGuard) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterGuard, f9) == 49, "layout");
_Static_assert(sizeof(struct S_water_budget_WaterGuard) == 56, "layout");
#endif
struct S_water_budget_WaterPicture { uint64_t f0; uint64_t f1; double f2; double f3; int32_t f4; uint8_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_budget_WaterPicture) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterPicture, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterPicture, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterPicture, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterPicture, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterPicture, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterPicture, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_water_budget_WaterPicture, f6) == 37, "layout");
_Static_assert(sizeof(struct S_water_budget_WaterPicture) == 40, "layout");
#endif
struct S_water_looks_WaterDraw { uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; float f5; float f6; float f7; float f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_looks_WaterDraw) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f1) == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f2) == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f3) == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f4) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f5) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f6) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f7) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water_looks_WaterDraw, f8) == 20, "layout");
_Static_assert(sizeof(struct S_water_looks_WaterDraw) == 24, "layout");
#endif
struct S_water_scene_WaterWind { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_scene_WaterWind) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterWind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterWind, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterWind, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterWind, f3) == 12, "layout");
_Static_assert(sizeof(struct S_water_scene_WaterWind) == 16, "layout");
#endif
struct S_water_scene_WaterGust { double f0; double f1; double f2; S_water_scene_WaterWind f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_scene_WaterGust) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterGust, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterGust, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterGust, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterGust, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_water_scene_WaterGust, f4) == 40, "layout");
_Static_assert(sizeof(struct S_water_scene_WaterGust) == 48, "layout");
#endif
struct S_water_sheet_SheetPoint { float f0; float f1; float f2; float f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_sheet_SheetPoint) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_SheetPoint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_SheetPoint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_SheetPoint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_SheetPoint, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_SheetPoint, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_SheetPoint, f5) == 20, "layout");
_Static_assert(sizeof(struct S_water_sheet_SheetPoint) == 24, "layout");
#endif
struct S_water_sheet_FallPoint { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water_sheet_FallPoint) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_water_sheet_FallPoint, f8) == 32, "layout");
_Static_assert(sizeof(struct S_water_sheet_FallPoint) == 36, "layout");
#endif
struct S_water2__Near__f906d79d { S_real_Fix f0; S_real_Fix f1; S_real_Fix f2; S_real_Fix f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water2__Near__f906d79d) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f906d79d, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f906d79d, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f906d79d, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f906d79d, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f906d79d, f4) == 32, "layout");
_Static_assert(sizeof(struct S_water2__Near__f906d79d) == 40, "layout");
#endif
struct S_water2__Near__f12689fe { S_real_Float f0; S_real_Float f1; S_real_Float f2; S_real_Float f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_water2__Near__f12689fe) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f12689fe, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f12689fe, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f12689fe, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f12689fe, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_water2__Near__f12689fe, f4) == 32, "layout");
_Static_assert(sizeof(struct S_water2__Near__f12689fe) == 40, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_fdg_c_offset fdg_c_offset
#define x_exp exp
#define x_ceil ceil
#define x_round round
#define x_hypot hypot
#define x_hypotf hypotf
extern float x_nextafterf(float, float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nextafterf");
extern int32_t x_memcmp(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcmp");
#define x_fdg_encoding_f32_bits fdg_encoding_f32_bits
static inline S_water_budget_WaterBudget f_budget_water(int32_t v0);
static inline float f_mark_water(int32_t v0);
static inline float f_mark_of_water(float v0);
static inline uint64_t f_pair_bytes_water(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_room_for_two_water(int32_t v0, double v1, uint8_t v2);
static void f_fade_from_water(tn_arr * v0, int32_t v1);
static void f_fade_on_water(tn_arr * v0, int32_t v1);
static inline float f_fade_weight_water(int32_t v0);
static inline uint8_t f_faded_water(tn_arr * v0);
static inline int32_t f_still_water(tn_arr * v0, tn_arr * v1);
static inline int32_t f_go_water(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, uint8_t v4, uint64_t v5);
static inline S_water_budget_RingShare f_share_water(float v0);
static inline S_water_budget_RingShare f_share_at_water(float v0, int64_t v1, double v2, double v3, double v4, double v5, double v6, double v7);
static void f_guard_for_water(tn_arr * v0, int32_t v1);
static inline uint8_t f_watch_water(tn_arr * v0, uint64_t v1, uint64_t v2, double v3, double v4, uint8_t v5);
static inline int32_t f_ready_water(tn_arr * v0, int32_t v1);
static inline uint8_t f_wait_water(tn_arr * v0, int32_t v1, uint64_t v2, S_water_budget_WaterPicture v3);
static inline uint8_t f_told_water(tn_arr * v0, int32_t v1, uint64_t v2, double v3);
static inline int32_t f_ripple_mode(tn_str * v0);
static tn_arr * f_ripple_mode_names(void);
static tn_arr * f_ripple_why_names(void);
static inline uint8_t f_ripple_proven(tn_str * v0);
static inline uint8_t f_ripple_asks(int32_t v0, uint8_t v1);
static inline S_ripple_plan_RippleWay f_ripple_way(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, S_ripple_plan_RippleWork v4, float v5, float v6);
static inline uint8_t f_ripple_record(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2, uint8_t v3, double v4, uint64_t v5);
static inline S_ripple_plan_RippleChoice f_ripple_choose(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2);
static inline int32_t f_ripple_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7);
static inline S_ripple_plan_RippleSeat f_ripple_slot(tn_arr * v0, uint64_t v1, uint64_t v2);
static inline int32_t f_ripple_spans_water(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_water_mode(tn_str * v0);
static tn_arr * f_water_mode_names(void);
static tn_arr * f_water_why_names(void);
static inline uint8_t f_water_proven(int32_t v0, tn_str * v1);
static inline int32_t f_water_why(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4);
static inline int32_t f_water_waits(int32_t v0, int32_t v1, uint8_t v2);
static inline uint8_t f_water_lite(S_water_looks_WaterDraw v0);
static inline int32_t f_ripples_to_front(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_water_follows(int64_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_water_same_plane(float v0, float v1, float v2);
static inline uint8_t f_water_box(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline uint8_t f_water_box_seen(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3);
static inline uint8_t f_scene_bounds(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_scene_bounds_float(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_scene_within(tn_arr * v0, double v1, double v2, double v3);
static inline int32_t f_scene_detail(double v0, double v1, double v2, double v3, int32_t v4, float v5);
static inline double f_scene_anchor(double v0, double v1);
static inline uint8_t f_fall_beyond(tn_arr * v0, S_real_Fix v1, S_real_Fix v2, uint8_t v3, float v4, S_real_Fix v5, tn_arr * v6);
static inline uint8_t f_fall_beyond_float(tn_arr * v0, S_real_Float v1, S_real_Float v2, uint8_t v3, float v4, S_real_Float v5, tn_arr * v6);
static inline uint8_t f_fall_fit(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Fix v5, S_real_Fix v6, float v7, uint8_t v8);
static inline uint8_t f_fall_fit_float(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Float v5, S_real_Float v6, float v7, uint8_t v8);
static void f_fall_seam(tn_arr * v0, int32_t v1, uint8_t v2);
static inline S_water_scene_WaterWind f_wind_sane(S_water_scene_WaterWind v0);
static inline uint8_t f_wind_good(S_water_scene_WaterGust v0);
static inline S_water_scene_WaterWind f_scene_wind(S_water_scene_WaterWind v0, tn_arr * v1, double v2, double v3);
static inline float f_scene_sunk(double v0);
static inline float f_scene_sunk_light(double v0, float v1);
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n_3(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f____real(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1);
static inline uint64_t f__square_root(uint64_t v0);
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_8(S_real_Float v0, S_real_Float v1);
static inline uint8_t f____real_n(S_real_Float v0, S_real_Float v1);
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1);
static inline double f_exp(double v0);
static inline double f_ceil(double v0);
static inline double f_round_math(double v0);
static inline double f_hypot_math(double v0, double v1);
static inline float f_hypotf_math(float v0, float v1);
static inline uint64_t f_f32_bits_encoding(double v0);
static inline uint8_t f_box_seen_ground_rings(double v0, double v1, double v2, double v3, double v4, double v5, tn_arr * v6, uint8_t v7);
static inline S_ground_rings__Part f__part_ground_rings(tn_arr * v0, int32_t v1, double v2);
static inline int32_t f__outside_ground_rings(S_ground_rings__Part v0, S_ground_rings__Part v1, S_ground_rings__Part v2, S_ground_rings__Part v3, uint8_t v4);
static inline int32_t f__compare_ripple_plan(void * v0, void * v1, int64_t v2);
static void * f__floats_at_ripple_plan(tn_arr * v0, int64_t v1);
static inline int32_t f_mode_ripple_plan(tn_str * v0);
static tn_arr * f_mode_names_ripple_plan(void);
static tn_arr * f_why_names_ripple_plan(void);
static tn_arr * f__proven_ripple_plan(void);
static inline uint8_t f_proven_ripple_plan(tn_str * v0);
static inline uint8_t f_asks_for_program(int32_t v0, uint8_t v1);
static inline float f__busy_ripple_plan(float v0);
static inline S_ripple_plan_RippleWay f_way_ripple_plan(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, S_ripple_plan_RippleWork v4, float v5, float v6);
static inline int32_t f__why_ripple_plan(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, S_ripple_plan_RippleWork v4, float v5, float v6, uint64_t v7, uint64_t v8);
static inline uint8_t f__alike_ripple_plan(S_ripple_plan_RippleTimes v0, S_ripple_plan_RippleKind v1);
static inline S_ripple_plan_RippleTimes f__fresh_ripple_plan(S_ripple_plan_RippleKind v0, uint64_t v1);
static inline int32_t f__seat_ripple_plan(tn_arr * v0, S_ripple_plan_RippleKind v1, uint64_t v2);
static inline uint8_t f__ms_ripple_plan(double v0);
static inline uint8_t f_record_ripple_plan(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2, uint8_t v3, double v4, uint64_t v5);
static inline S_ripple_plan_RippleChoice f_choose_ripple_plan(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2);
static inline uint8_t f__finite_ripple_plan(float v0);
static inline uint8_t f__row_ok(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline uint8_t f__same_ripple_plan(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4);
static inline int32_t f_pack_ripple_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7);
static inline S_ripple_plan_RippleSeat f_slot_ripple_plan(tn_arr * v0, uint64_t v1, uint64_t v2);
static inline uint8_t f__differs_ripple_plan(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline int32_t f_spans_ripple_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline S_water_budget_WaterBudget f_budget_water_budget(int32_t v0);
static inline uint8_t f__finite_water_budget(float v0);
static inline uint8_t f__known_water_budget(double v0);
static inline float f__soft_water_budget(float v0);
static inline float f_mark_water_budget(int32_t v0);
static inline float f_mark_of_water_budget(float v0);
static inline uint64_t f__pixels_water_budget(int32_t v0, int32_t v1, int32_t v2);
static inline uint64_t f_pair_bytes_water_budget(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_room_for_two_water_budget(int32_t v0, double v1, uint8_t v2);
static void f_fade_from_water_budget(tn_arr * v0, int32_t v1);
static void f_fade_on_water_budget(tn_arr * v0, int32_t v1);
static inline float f_fade_weight_water_budget(int32_t v0);
static inline uint8_t f_faded_water_budget(tn_arr * v0);
static inline int32_t f_still_water_budget(tn_arr * v0, tn_arr * v1);
static inline int32_t f_go_water_budget(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, uint8_t v4, uint64_t v5);
static inline S_water_budget_RingShare f_share_water_budget(float v0);
static inline S_water_budget_RingShare f_share_at_water_budget(float v0, int64_t v1, double v2, double v3, double v4, double v5, double v6, double v7);
static inline uint8_t f__ms_water_budget(double v0);
static void f_guard_for_water_budget(tn_arr * v0, int32_t v1);
static inline uint8_t f_watch_water_budget(tn_arr * v0, uint64_t v1, uint64_t v2, double v3, double v4, uint8_t v5);
static inline int32_t f_ready_water_budget(tn_arr * v0, int32_t v1);
static inline uint8_t f_wait_water_budget(tn_arr * v0, int32_t v1, uint64_t v2, S_water_budget_WaterPicture v3);
static inline uint8_t f_told_water_budget(tn_arr * v0, int32_t v1, uint64_t v2, double v3);
static inline int32_t f_mode_water_looks(tn_str * v0);
static tn_arr * f_mode_names_water_looks(void);
static tn_arr * f_why_names_water_looks(void);
static tn_arr * f__proven_water_looks(int32_t v0);
static inline uint8_t f_proven_water_looks(int32_t v0, tn_str * v1);
static inline int32_t f_why_water_looks(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4);
static inline int32_t f_waits(int32_t v0, int32_t v1, uint8_t v2);
static inline uint8_t f_lite(S_water_looks_WaterDraw v0);
static inline int32_t f_to_front_water_looks(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_follows_water_looks(int64_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f__finite_water_looks(float v0);
static inline uint8_t f_same_plane(float v0, float v1, float v2);
static inline uint8_t f__no_box_water_looks(tn_arr * v0);
static inline uint8_t f_box_water_looks(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline float f_nextafterf_water_looks(float v0, float v1);
static inline uint8_t f_box_seen_water_looks(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3);
static inline double f__low_water_looks(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline double f__high_water_looks(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline uint8_t f_within_water_scene(tn_arr * v0, double v1, double v2, double v3);
static inline int32_t f_detail_water_scene(double v0, double v1, double v2, double v3, int32_t v4, float v5);
static inline double f_anchor(double v0, double v1);
static void f__whiten(tn_arr * v0, int32_t v1, int32_t v2, float v3);
static void f_seam_water_scene(tn_arr * v0, int32_t v1, uint8_t v2);
static inline float f__held_water_scene(float v0, float v1, float v2);
static inline S_water_scene_WaterWind f_sane_water_scene(S_water_scene_WaterWind v0);
static inline uint8_t f__known_water_scene(double v0);
static inline uint8_t f_good_gust(S_water_scene_WaterGust v0);
static inline float f__toward_water_scene(float v0, double v1, float v2, float v3);
static inline S_water_scene_WaterWind f_wind_water_scene(S_water_scene_WaterWind v0, tn_arr * v1, double v2, double v3);
static inline float f_sunk(double v0);
static inline float f_light_water_scene(double v0, float v1);
static inline uint64_t f_f32_bits_core(double v0);
static inline int64_t f_shader_u32(int64_t v0);
static inline S_real_Fix f_root_real(S_real_Fix v0);
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1);
static inline int64_t f_steps_real(S_real_Fix v0);
static inline S_real_Fix f_minus_real(S_real_Fix v0);
static inline S_real_Fix f_from_steps_real(S_real_Fix v0, int64_t v1);
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2);
static inline double f_float_real(S_real_Fix v0);
static inline S_real_Float f_root_real_n(S_real_Float v0);
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1);
static inline int64_t f_steps_real_n(S_real_Float v0);
static inline S_real_Float f_minus_real_n(S_real_Float v0);
static inline S_real_Float f_from_steps_real_n(S_real_Float v0, int64_t v1);
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2);
static inline double f_float_real_n(S_real_Float v0);
static inline uint8_t f_bounds_real_Fix__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_bounds_real_Float__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_beyond_real_Fix__water_scene(tn_arr * v0, S_real_Fix v1, S_real_Fix v2, uint8_t v3, float v4, S_real_Fix v5, tn_arr * v6);
static inline uint8_t f_beyond_real_Float__water_scene(tn_arr * v0, S_real_Float v1, S_real_Float v2, uint8_t v3, float v4, S_real_Float v5, tn_arr * v6);
static inline uint8_t f_fit_real_Fix_(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Fix v5, S_real_Fix v6, float v7, uint8_t v8);
static inline uint8_t f_fit_real_Float_(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Float v5, S_real_Float v6, float v7, uint8_t v8);
static inline uint8_t f_covers_real_Fix__water(tn_arr * v0, uint8_t v1, S_real_Fix v2, S_real_Fix v3);
static inline uint8_t f_covers_real_Float__water(tn_arr * v0, uint8_t v1, S_real_Float v2, S_real_Float v3);
static void f_heading_real_Fix__water(tn_arr * v0, S_real_Fix v1, S_real_Fix v2, uint8_t v3, tn_arr * v4);
static void f_heading_real_Float__water(tn_arr * v0, S_real_Float v1, S_real_Float v2, uint8_t v3, tn_arr * v4);
static inline uint8_t f_good_shape_real_Fix_(tn_arr * v0, uint8_t v1);
static inline uint8_t f_good_shape_real_Float_(tn_arr * v0, uint8_t v1);
static inline S_real_Fix f_within_real_Fix__real(S_real_Fix v0, S_real_Fix v1, S_real_Fix v2);
static inline S_real_Fix f_size_real_Fix__real(S_real_Fix v0);
static inline S_real_Fix f_least_real_Fix_(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f_most_real_Fix_(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Float f_size_real_Float__real(S_real_Float v0);
static inline S_real_Float f_within_real_Float__real(S_real_Float v0, S_real_Float v1, S_real_Float v2);
static inline S_real_Float f_most_real_Float_(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f_least_real_Float_(S_real_Float v0, S_real_Float v1);
static inline S_real_Fix f__fixed_real_Fix_(S_real_Fix v0, double v1);
static inline S_real_Float f__fixed_real_Float_(S_real_Float v0, double v1);
static inline uint8_t f_covers_real_Fix__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, S_real_Fix v3, S_real_Fix v4);
static inline double f_river_half_real_Fix_(tn_arr * v0, double v1, double v2, double v3);
static inline uint8_t f__fits_real_Fix__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_real_Fix v4, S_real_Fix v5, S_real_Fix v6);
static inline uint8_t f_covers_real_Float__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, S_real_Float v3, S_real_Float v4);
static inline double f_river_half_real_Float_(tn_arr * v0, double v1, double v2, double v3);
static inline uint8_t f__fits_real_Float__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_real_Float v4, S_real_Float v5, S_real_Float v6);
static inline uint8_t f__in_river_real_Fix_(tn_arr * v0, S_real_Fix v1, S_real_Fix v2);
static inline uint8_t f__in_lake_real_Fix_(tn_arr * v0, S_real_Fix v1, S_real_Fix v2);
static inline uint8_t f__in_river_real_Float_(tn_arr * v0, S_real_Float v1, S_real_Float v2);
static inline uint8_t f__in_lake_real_Float_(tn_arr * v0, S_real_Float v1, S_real_Float v2);
static inline S_water2__Near__f906d79d f__nearest_real_Fix__water(tn_arr * v0, int32_t v1, S_real_Fix v2, S_real_Fix v3);
static inline S_real_Fix f__half_width_real_Fix_(tn_arr * v0, int32_t v1, S_real_Fix v2);
static inline S_water2__Near__f12689fe f__nearest_real_Float__water(tn_arr * v0, int32_t v1, S_real_Float v2, S_real_Float v3);
static inline S_real_Float f__half_width_real_Float_(tn_arr * v0, int32_t v1, S_real_Float v2);
static inline uint8_t f__between_real_Fix__water(S_real_Fix v0, S_real_Fix v1, S_real_Fix v2);
static inline uint8_t f__between_real_Float__water(S_real_Float v0, S_real_Float v1, S_real_Float v2);
struct c_mesh_reduce_968 { tn_str * * p_6; tn_u8 *o_6; tn_str * v0; };
static void w_mesh_reduce_868(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_968 *c = c_;
tn_str * * p_6 = c->p_6; tn_u8 *o_6 = c->o_6;
tn_str * v0 = c->v0;
tn_str * v1;
for (int64_t i_6 = lo; i_6 < hi; i_6++) {
v1 = p_6[i_6];
if (((uint8_t)tn_streq(v1, v0))) { *acc = 1; return; }
}
}
struct c_mesh_reduce_969 { tn_str * * p_7; tn_u8 *o_7; tn_str * v1; };
static void w_mesh_reduce_869(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_969 *c = c_;
tn_str * * p_7 = c->p_7; tn_u8 *o_7 = c->o_7;
tn_str * v1 = c->v1;
tn_str * v2;
for (int64_t i_7 = lo; i_7 < hi; i_7++) {
v2 = p_7[i_7];
if (((uint8_t)tn_streq(v2, v1))) { *acc = 1; return; }
}
}
static inline S_water_budget_WaterBudget f_budget_water(int32_t v0) {
S_water_budget_WaterBudget t_1 = f_budget_water_budget(v0);
return t_1;
}
static inline float f_mark_water(int32_t v0) {
float t_1 = f_mark_water_budget(v0);
return t_1;
}
static inline float f_mark_of_water(float v0) {
float t_1 = f_mark_of_water_budget(v0);
return t_1;
}
static inline uint64_t f_pair_bytes_water(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
uint64_t t_1 = f_pair_bytes_water_budget(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_room_for_two_water(int32_t v0, double v1, uint8_t v2) {
uint8_t t_1 = f_room_for_two_water_budget(v0, v1, v2);
return t_1;
}
static void f_fade_from_water(tn_arr * v0, int32_t v1) {
f_fade_from_water_budget(v0, v1);
}
static void f_fade_on_water(tn_arr * v0, int32_t v1) {
f_fade_on_water_budget(v0, v1);
}
static inline float f_fade_weight_water(int32_t v0) {
float t_1 = f_fade_weight_water_budget(v0);
return t_1;
}
static inline uint8_t f_faded_water(tn_arr * v0) {
uint8_t t_1 = f_faded_water_budget(v0);
return t_1;
}
static inline int32_t f_still_water(tn_arr * v0, tn_arr * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_still_water_budget(v0, v1);
return t_1;
}
static inline int32_t f_go_water(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, uint8_t v4, uint64_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_go_water_budget(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline S_water_budget_RingShare f_share_water(float v0) {
S_water_budget_RingShare t_1 = f_share_water_budget(v0);
return t_1;
}
static inline S_water_budget_RingShare f_share_at_water(float v0, int64_t v1, double v2, double v3, double v4, double v5, double v6, double v7) {
int64_t t_1 = f_shader_u32(v1);
S_water_budget_RingShare t_2 = f_share_at_water_budget(v0, t_1, v2, v3, v4, v5, v6, v7);
return t_2;
}
static void f_guard_for_water(tn_arr * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_guard_for_water_budget(v0, v1);
}
static inline uint8_t f_watch_water(tn_arr * v0, uint64_t v1, uint64_t v2, double v3, double v4, uint8_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_watch_water_budget(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline int32_t f_ready_water(tn_arr * v0, int32_t v1) {
int32_t t_1 = f_ready_water_budget(v0, v1);
return t_1;
}
static inline uint8_t f_wait_water(tn_arr * v0, int32_t v1, uint64_t v2, S_water_budget_WaterPicture v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_wait_water_budget(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_told_water(tn_arr * v0, int32_t v1, uint64_t v2, double v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_told_water_budget(v0, v1, v2, v3);
return t_1;
}
static inline int32_t f_ripple_mode(tn_str * v0) {
int32_t t_1 = f_mode_ripple_plan(v0);
return t_1;
}
static tn_arr * f_ripple_mode_names(void) {
tn_arr * t_1 = f_mode_names_ripple_plan();
return t_1;
}
static tn_arr * f_ripple_why_names(void) {
tn_arr * t_1 = f_why_names_ripple_plan();
return t_1;
}
static inline uint8_t f_ripple_proven(tn_str * v0) {
uint8_t t_1 = f_proven_ripple_plan(v0);
return t_1;
}
static inline uint8_t f_ripple_asks(int32_t v0, uint8_t v1) {
uint8_t t_1 = f_asks_for_program(v0, v1);
return t_1;
}
static inline S_ripple_plan_RippleWay f_ripple_way(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, S_ripple_plan_RippleWork v4, float v5, float v6) {
S_ripple_plan_RippleWay t_1 = f_way_ripple_plan(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline uint8_t f_ripple_record(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2, uint8_t v3, double v4, uint64_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_record_ripple_plan(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline S_ripple_plan_RippleChoice f_ripple_choose(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
S_ripple_plan_RippleChoice t_1 = f_choose_ripple_plan(v0, v1, v2);
return t_1;
}
static inline int32_t f_ripple_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_pack_ripple_plan(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static inline S_ripple_plan_RippleSeat f_ripple_slot(tn_arr * v0, uint64_t v1, uint64_t v2) {
S_ripple_plan_RippleSeat t_1 = f_slot_ripple_plan(v0, v1, v2);
return t_1;
}
static inline int32_t f_ripple_spans_water(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_spans_ripple_plan(v0, v1, v2);
return t_1;
}
static inline int32_t f_water_mode(tn_str * v0) {
int32_t t_1 = f_mode_water_looks(v0);
return t_1;
}
static tn_arr * f_water_mode_names(void) {
tn_arr * t_1 = f_mode_names_water_looks();
return t_1;
}
static tn_arr * f_water_why_names(void) {
tn_arr * t_1 = f_why_names_water_looks();
return t_1;
}
static inline uint8_t f_water_proven(int32_t v0, tn_str * v1) {
uint8_t t_1 = f_proven_water_looks(v0, v1);
return t_1;
}
static inline int32_t f_water_why(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4) {
int32_t t_1 = f_why_water_looks(v0, v1, v2, v3, v4);
return t_1;
}
static inline int32_t f_water_waits(int32_t v0, int32_t v1, uint8_t v2) {
int32_t t_1 = f_waits(v0, v1, v2);
return t_1;
}
static inline uint8_t f_water_lite(S_water_looks_WaterDraw v0) {
uint8_t t_1 = f_lite(v0);
return t_1;
}
static inline int32_t f_ripples_to_front(tn_arr * v0, tn_arr * v1) {
int32_t t_1 = f_to_front_water_looks(v0, v1);
return t_1;
}
static inline uint8_t f_water_follows(int64_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
uint8_t t_1 = f_follows_water_looks(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_water_same_plane(float v0, float v1, float v2) {
uint8_t t_1 = f_same_plane(v0, v1, v2);
return t_1;
}
static inline uint8_t f_water_box(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, tn_arr * v4) {
uint8_t t_1 = f_box_water_looks(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_water_box_seen(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3) {
uint8_t t_1 = f_box_seen_water_looks(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_scene_bounds(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
uint8_t t_1 = f_bounds_real_Fix__water_scene(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_scene_bounds_float(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
uint8_t t_1 = f_bounds_real_Float__water_scene(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_scene_within(tn_arr * v0, double v1, double v2, double v3) {
uint8_t t_1 = f_within_water_scene(v0, v1, v2, v3);
return t_1;
}
static inline int32_t f_scene_detail(double v0, double v1, double v2, double v3, int32_t v4, float v5) {
int32_t t_1 = f_detail_water_scene(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline double f_scene_anchor(double v0, double v1) {
double t_1 = f_anchor(v0, v1);
return t_1;
}
static inline uint8_t f_fall_beyond(tn_arr * v0, S_real_Fix v1, S_real_Fix v2, uint8_t v3, float v4, S_real_Fix v5, tn_arr * v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_beyond_real_Fix__water_scene(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline uint8_t f_fall_beyond_float(tn_arr * v0, S_real_Float v1, S_real_Float v2, uint8_t v3, float v4, S_real_Float v5, tn_arr * v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_beyond_real_Float__water_scene(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline uint8_t f_fall_fit(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Fix v5, S_real_Fix v6, float v7, uint8_t v8) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_fit_real_Fix_(v0, v1, v2, v3, v4, v5, v6, v7, v8);
return t_1;
}
static inline uint8_t f_fall_fit_float(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Float v5, S_real_Float v6, float v7, uint8_t v8) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_fit_real_Float_(v0, v1, v2, v3, v4, v5, v6, v7, v8);
return t_1;
}
static void f_fall_seam(tn_arr * v0, int32_t v1, uint8_t v2) {
f_seam_water_scene(v0, v1, v2);
}
static inline S_water_scene_WaterWind f_wind_sane(S_water_scene_WaterWind v0) {
S_water_scene_WaterWind t_1 = f_sane_water_scene(v0);
return t_1;
}
static inline uint8_t f_wind_good(S_water_scene_WaterGust v0) {
uint8_t t_1 = f_good_gust(v0);
return t_1;
}
static inline S_water_scene_WaterWind f_scene_wind(S_water_scene_WaterWind v0, tn_arr * v1, double v2, double v3) {
S_water_scene_WaterWind t_1 = f_wind_water_scene(v0, v1, v2, v3);
return t_1;
}
static inline float f_scene_sunk(double v0) {
float t_1 = f_sunk(v0);
return t_1;
}
static inline float f_scene_sunk_light(double v0, float v1) {
float t_1 = f_light_water_scene(v0, v1);
return t_1;
}
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 + t_2) });
}
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 - t_2) });
}
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
tn_i128 t_3 = (((tn_i128)((tn_i128)t_1)) * ((tn_i128)((tn_i128)t_2))) + ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(32768)));
return ((S_real_Fix){ .f0 = ((int64_t)((t_3 >> (16 & 127)))) });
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
static inline uint8_t f____real(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return (t_1 == t_2);
}
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return (t_1 < t_2);
}
static inline uint64_t f__square_root(uint64_t v0) {
uint64_t v1;
if ((v0 == UINT64_C(0))) {
return UINT64_C(0);
}
double t_1 = sqrt(((double)v0));
uint64_t t_2 = tn_f2u(t_1);
uint64_t t_3 = UINT64_C(4294967295);
uint64_t t_4 = t_3 < t_2 ? t_3 : t_2;
v1 = t_4;
for (;;) {
if (!((v1 * v1) > v0)) break;
v1 = (v1 - UINT64_C(1));
}


for (;;) {
uint8_t t_5 = (v1 < UINT64_C(4294967295));
if (t_5) {
t_5 = (((v1 + UINT64_C(1)) * (v1 + UINT64_C(1))) <= v0);
}
if (!t_5) break;
v1 = (v1 + UINT64_C(1));
}


return v1;
}
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 + t_2) });
}
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 - t_2) });
}
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 * t_2) });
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
static inline uint8_t f____real_n(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return (t_1 == t_2);
}
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((uint8_t)tn_lt_f64(t_1, t_2));
}
static inline double f_exp(double v0) { return x_exp(v0); }
static inline double f_ceil(double v0) { return x_ceil(v0); }
static inline double f_round_math(double v0) { return x_round(v0); }
static inline double f_hypot_math(double v0, double v1) { return x_hypot(v0, v1); }
static inline float f_hypotf_math(float v0, float v1) { return x_hypotf(v0, v1); }
static inline uint64_t f_f32_bits_encoding(double v0) {
uint64_t t_1 = f_f32_bits_core(v0);
return t_1;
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
static inline int32_t f__compare_ripple_plan(void * v0, void * v1, int64_t v2) { return x_memcmp(v0, v1, v2); }
static inline void * f__floats_at_ripple_plan(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline int32_t f_mode_ripple_plan(tn_str * v0) {
int32_t t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_2)));
if (!t_3) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 97,117,116,111,0 } };
t_3 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_4)));
}
uint8_t t_5 = t_3;
switch (t_5) {
case INT64_C(1):
{
t_1 = 1;
break;
}
default: {
int32_t t_6;
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 48,0 } };
uint8_t t_8 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_7)));
if (!t_8) {
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 111,102,102,0 } };
t_8 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_9)));
}
uint8_t t_10 = t_8;
switch (t_10) {
case INT64_C(1):
{
t_6 = 0;
break;
}
default: {
int32_t t_11;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 49,0 } };
uint8_t t_13 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_12)));
if (!t_13) {
static const struct { int32_t len; char d[3]; } s_14 = { 2, { 111,110,0 } };
t_13 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_14)));
}
uint8_t t_15 = t_13;
switch (t_15) {
case INT64_C(1):
{
t_11 = 3;
break;
}
default: {
int32_t t_16;
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 97,100,97,112,116,105,118,101,0 } };
uint8_t t_18 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_17)));
switch (t_18) {
case INT64_C(1):
{
t_16 = 2;
break;
}
default: {
t_16 = 4;
break;
}
}
t_11 = t_16;
break;
}
}
t_6 = t_11;
break;
}
}
t_1 = t_6;
break;
}
}
return t_1;
}
static inline tn_arr * f_mode_names_ripple_plan(void) {
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 111,102,102,0 } };
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 97,117,116,111,0 } };
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 97,100,97,112,116,105,118,101,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 102,111,114,99,101,45,103,112,117,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 105,110,118,97,108,105,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(5, 8, 17146314769);
#else
tn_arr * t_6 = tn_arr_new(5, 4, 17146314769);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_6->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_6->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[4] = ((tn_str *)&s_5);
return t_6;
}
static tn_arr * f_why_names_ripple_plan(void) {
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 111,102,102,0 } };
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 105,110,118,97,108,105,100,0 } };
static const struct { int32_t len; char d[27]; } s_3 = { 26, { 97,119,97,105,116,105,110,103,45,110,97,116,105,118,101,45,97,99,99,101,112,116,97,110,99,101,0 } };
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 117,110,97,118,97,105,108,97,98,108,101,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 110,111,45,119,111,114,107,0 } };
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 112,111,111,108,45,98,117,115,121,0 } };
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 99,97,112,97,99,105,116,121,0 } };
static const struct { int32_t len; char d[13]; } s_8 = { 12, { 103,112,117,45,112,114,101,115,115,117,114,101,0 } };
static const struct { int32_t len; char d[15]; } s_9 = { 14, { 115,109,97,108,108,45,119,111,114,107,108,111,97,100,0 } };
static const struct { int32_t len; char d[14]; } s_10 = { 13, { 116,114,97,110,115,102,101,114,45,99,111,115,116,0 } };
static const struct { int32_t len; char d[13]; } s_11 = { 12, { 97,100,97,112,116,105,118,101,45,103,112,117,0 } };
static const struct { int32_t len; char d[11]; } s_12 = { 10, { 102,111,114,99,101,100,45,103,112,117,0 } };
static const struct { int32_t len; char d[18]; } s_13 = { 17, { 100,105,115,112,97,116,99,104,45,102,97,108,108,98,97,99,107,0 } };
static const struct { int32_t len; char d[19]; } s_14 = { 18, { 102,101,101,100,98,97,99,107,45,99,112,117,45,112,114,111,98,101,0 } };
static const struct { int32_t len; char d[19]; } s_15 = { 18, { 102,101,101,100,98,97,99,107,45,103,112,117,45,112,114,111,98,101,0 } };
static const struct { int32_t len; char d[13]; } s_16 = { 12, { 102,101,101,100,98,97,99,107,45,99,112,117,0 } };
static const struct { int32_t len; char d[13]; } s_17 = { 12, { 102,101,101,100,98,97,99,107,45,103,112,117,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_18 = tn_arr_new(17, 8, 17146314790);
#else
tn_arr * t_18 = tn_arr_new(17, 4, 17146314790);
#endif
((tn_str * *)t_18->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_18->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_18->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_18->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_18->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_18->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_18->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_18->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_18->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_18->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_18->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_18->p)[11] = ((tn_str *)&s_12);
((tn_str * *)t_18->p)[12] = ((tn_str *)&s_13);
((tn_str * *)t_18->p)[13] = ((tn_str *)&s_14);
((tn_str * *)t_18->p)[14] = ((tn_str *)&s_15);
((tn_str * *)t_18->p)[15] = ((tn_str *)&s_16);
((tn_str * *)t_18->p)[16] = ((tn_str *)&s_17);
return t_18;
}
static inline tn_arr * f__proven_ripple_plan(void) {
tn_arr * v0;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 17146314797);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 17146314797);
#endif
v0 = t_1;
return v0;
}
static inline uint8_t f_proven_ripple_plan(tn_str * v0) {
tn_str * v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_2)));
if (t_3) {
tn_arr * t_4 = f__proven_ripple_plan();
tn_arr *x_5 = t_4;
int64_t n_5 = x_5->len;
tn_str * *p_5 = x_5->p;
uint8_t t_5 = 0;
struct c_mesh_reduce_968 c_mesh_reduce_968 = { p_5, 0, v0 };
if (tn_par(w_mesh_reduce_868, &c_mesh_reduce_968, sizeof c_mesh_reduce_968, n_5, 22, 1)) {
t_5 = tn_par_any();
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v1 = p_5[i_5];
if (((uint8_t)tn_streq(v1, v0))) { t_5 = 1; break; }
}
}
t_3 = t_5;
}
uint8_t t_6 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline uint8_t f_asks_for_program(int32_t v0, uint8_t v1) {
uint8_t t_1 = (v0 == 3);
if (!t_1) {
t_1 = (v0 == 2);
}
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = (v0 == 1);
if (t_3) {
t_3 = v1;
}
t_2 = t_3;
}
return t_2;
}
static inline float f__busy_ripple_plan(float v0) {
float t_1;
uint8_t t_2 = (v0 >= (0.0f));
if (t_2) {
t_2 = (v0 <= (1.0f));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return t_1;
}
static inline S_ripple_plan_RippleWay f_way_ripple_plan(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, S_ripple_plan_RippleWork v4, float v5, float v6) {
uint64_t v7;
uint64_t v8;
int32_t v9;
int64_t t_1 = v4.f0;
int64_t t_2 = v4.f1;
v7 = (((uint64_t)t_1) * ((uint64_t)t_2));
int64_t t_3 = v4.f0;
int64_t t_4 = v4.f3;
v8 = ((UINT64_C(8192) + (UINT64_C(48) * ((uint64_t)t_3))) + (UINT64_C(32) * ((uint64_t)t_4)));
float t_5 = f__busy_ripple_plan(v5);
float t_6 = f__busy_ripple_plan(v6);
int32_t t_7 = f__why_ripple_plan(v0, v1, v2, v3, v4, t_5, t_6, v7, v8);
v9 = t_7;
uint8_t t_8 = (v9 == 11);
if (!t_8) {
t_8 = (v9 == 10);
}
return ((S_ripple_plan_RippleWay){ .f0 = v7, .f1 = v8, .f2 = v9, .f3 = t_8 });
}
static inline int32_t f__why_ripple_plan(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, S_ripple_plan_RippleWork v4, float v5, float v6, uint64_t v7, uint64_t v8) {
uint64_t v9;
if ((v0 == 0)) {
return 0;
}
if ((v0 == 4)) {
return 1;
}
uint8_t t_1 = (v0 == 1);
if (t_1) {
t_1 = (!v1);
}
if (t_1) {
return 2;
}
if ((!v2)) {
return 3;
}
int64_t t_2 = v4.f0;
uint8_t t_3 = (t_2 == INT64_C(0));
if (!t_3) {
int64_t t_4 = v4.f1;
t_3 = (t_4 == INT64_C(0));
}
uint8_t t_5 = t_3;
if (!t_5) {
int64_t t_6 = v4.f2;
t_5 = (t_6 == INT64_C(0));
}
if (t_5) {
return 4;
}
int64_t t_7 = v4.f0;
uint8_t t_8 = (t_7 > INT64_C(256));
if (!t_8) {
int64_t t_9 = v4.f3;
t_8 = (t_9 > INT64_C(4096));
}
uint8_t t_10 = t_8;
if (!t_10) {
int64_t t_11 = v4.f1;
int64_t t_12 = v4.f2;
t_10 = (t_11 > t_12);
}
uint8_t t_13 = t_10;
if (!t_13) {
int64_t t_14 = v4.f2;
int64_t t_15 = v4.f3;
t_13 = (t_14 > t_15);
}
if (t_13) {
return 6;
}
if ((!v3)) {
return 5;
}
if ((v0 == 3)) {
return 11;
}
if ((v6 >= (0.9f))) {
return 7;
}
uint64_t t_16;
uint8_t t_17 = (v6 >= (0.8f));
switch (t_17) {
case INT64_C(1):
{
t_16 = UINT64_C(16384);
break;
}
default: {
uint64_t t_18;
uint8_t t_19 = (v5 >= (0.8f));
switch (t_19) {
case INT64_C(1):
{
t_18 = UINT64_C(2048);
break;
}
default: {
t_18 = UINT64_C(8192);
break;
}
}
t_16 = t_18;
break;
}
}
v9 = t_16;
int64_t t_20 = v4.f0;
uint8_t t_21 = (t_20 < INT64_C(32));
if (!t_21) {
int64_t t_22 = v4.f1;
t_21 = (t_22 < INT64_C(8));
}
uint8_t t_23 = t_21;
if (!t_23) {
t_23 = (v7 < v9);
}
if (t_23) {
return 8;
}
int64_t t_24 = v4.f2;
int64_t t_25 = v4.f3;
uint8_t t_26 = ((((uint64_t)t_24) * UINT64_C(2)) < ((uint64_t)t_25));
if (!t_26) {
t_26 = (v8 > (v7 * UINT64_C(8)));
}
if (t_26) {
return 9;
}
return 10;
}
static inline uint8_t f__alike_ripple_plan(S_ripple_plan_RippleTimes v0, S_ripple_plan_RippleKind v1) {
uint8_t t_1 = v0.f14;
uint8_t t_2 = t_1;
if (t_2) {
int64_t t_3 = v0.f0;
int64_t t_4 = v1.f0;
t_2 = (t_3 == t_4);
}
uint8_t t_5 = t_2;
if (t_5) {
int64_t t_6 = v0.f1;
int64_t t_7 = v1.f1;
t_5 = (t_6 == t_7);
}
uint8_t t_8 = t_5;
if (t_8) {
int64_t t_9 = v0.f2;
int64_t t_10 = v1.f2;
t_8 = (t_9 == t_10);
}
uint8_t t_11 = t_8;
if (t_11) {
int64_t t_12 = v0.f3;
int64_t t_13 = v1.f3;
t_11 = (t_12 == t_13);
}
uint8_t t_14 = t_11;
if (t_14) {
int64_t t_15 = v0.f4;
int64_t t_16 = v1.f4;
t_14 = (t_15 == t_16);
}
return t_14;
}
static inline S_ripple_plan_RippleTimes f__fresh_ripple_plan(S_ripple_plan_RippleKind v0, uint64_t v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v0.f1;
int64_t t_3 = v0.f2;
int64_t t_4 = v0.f3;
int64_t t_5 = v0.f4;
S_ripple_plan_RippleTimes t_6 = (S_ripple_plan_RippleTimes){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = t_4, .f4 = t_5, .f5 = (0.0), .f6 = INT64_C(0), .f7 = (0.0), .f8 = INT64_C(0), .f9 = v1, .f10 = v1, .f11 = v1, .f12 = UINT64_C(0), .f13 = UINT64_C(0), .f14 = 1, .f15 = 1, .f16 = INT64_C(0) };
return t_6;
}
static inline int32_t f__seat_ripple_plan(tn_arr * v0, S_ripple_plan_RippleKind v1, uint64_t v2) {
int32_t v3;
int32_t v4;
S_ripple_plan_RippleTimes v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = 0;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) {
S_ripple_plan_RippleTimes t_4 = ((S_ripple_plan_RippleTimes *)d_3)[(int64_t)v4];
uint8_t t_5 = f__alike_ripple_plan(t_4, v1);
if (t_5) {
int64_t t_6 = (int64_t)v4;
uint64_t t_7 = ((S_ripple_plan_RippleTimes *)d_3)[t_6].f10;
if (((v2 - t_7) <= UINT64_C(240))) {
S_ripple_plan_RippleTimes t_8 = ((S_ripple_plan_RippleTimes *)d_3)[(int64_t)v4];
v5 = t_8;
v5.f10 = v2;
int64_t t_9 = (int64_t)v4;
((S_ripple_plan_RippleTimes *)d_3)[t_9] = v5;
return v4;
}
v3 = v4;
break;
}
int64_t t_10 = (int64_t)v4;
uint8_t t_11 = ((S_ripple_plan_RippleTimes *)d_3)[t_10].f14;
uint8_t t_12 = (!t_11);
if (!t_12) {
int64_t t_13 = (int64_t)v4;
uint64_t t_14 = ((S_ripple_plan_RippleTimes *)d_3)[t_13].f10;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314875, t_15, l_3);
uint64_t t_16 = ((S_ripple_plan_RippleTimes *)d_3)[t_15].f10;
t_12 = (t_14 < t_16);
}
if (t_12) {
v3 = v4;
}
}
} else {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314865, t_17, l_3);
S_ripple_plan_RippleTimes t_18 = ((S_ripple_plan_RippleTimes *)d_3)[t_17];
uint8_t t_19 = f__alike_ripple_plan(t_18, v1);
if (t_19) {
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314866, t_20, l_3);
uint64_t t_21 = ((S_ripple_plan_RippleTimes *)d_3)[t_20].f10;
if (((v2 - t_21) <= UINT64_C(240))) {
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314867, t_22, l_3);
S_ripple_plan_RippleTimes t_23 = ((S_ripple_plan_RippleTimes *)d_3)[t_22];
v5 = t_23;
v5.f10 = v2;
int64_t t_24 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314869, t_24, l_3);
((S_ripple_plan_RippleTimes *)d_3)[t_24] = v5;
return v4;
}
v3 = v4;
break;
}
int64_t t_25 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314875, t_25, l_3);
uint8_t t_26 = ((S_ripple_plan_RippleTimes *)d_3)[t_25].f14;
uint8_t t_27 = (!t_26);
if (!t_27) {
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314875, t_28, l_3);
uint64_t t_29 = ((S_ripple_plan_RippleTimes *)d_3)[t_28].f10;
int64_t t_30 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314875, t_30, l_3);
uint64_t t_31 = ((S_ripple_plan_RippleTimes *)d_3)[t_30].f10;
t_27 = (t_29 < t_31);
}
if (t_27) {
v3 = v4;
}
}

}

int64_t t_32 = (int64_t)v3;
S_ripple_plan_RippleTimes t_33 = f__fresh_ripple_plan(v1, v2);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314877, t_32, v0->len);
((S_ripple_plan_RippleTimes *)v0->p)[t_32] = t_33;
return v3;
}
static inline uint8_t f__ms_ripple_plan(double v0) {
uint8_t t_1 = ((v0 - v0) == (0.0));
if (t_1) {
t_1 = ((uint8_t)tn_lt_f64((0.0), v0));
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v0 <= (1000.0));
}
return t_2;
}
static inline uint8_t f_record_ripple_plan(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2, uint8_t v3, double v4, uint64_t v5) {
int32_t v6;
S_ripple_plan_RippleTimes v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) {
S_ripple_plan_RippleTimes t_4 = ((S_ripple_plan_RippleTimes *)d_3)[(int64_t)v6];
uint8_t t_5 = f__alike_ripple_plan(t_4, v2);
if ((!t_5)) {
continue;
}
S_ripple_plan_RippleTimes t_6 = ((S_ripple_plan_RippleTimes *)d_3)[(int64_t)v6];
v7 = t_6;
uint8_t t_7 = f__ms_ripple_plan(v4);
uint8_t t_8 = (!t_7);
if (!t_8) {
t_8 = (v5 > v1);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = ((v1 - v5) > UINT64_C(240));
}
uint8_t t_10 = t_9;
if (!t_10) {
uint64_t t_11 = v7.f9;
t_10 = (v5 < t_11);
}
uint8_t t_12 = t_10;
if (!t_12) {
uint64_t t_13 = v7.f10;
t_12 = ((v1 - t_13) > UINT64_C(240));
}
uint8_t t_14 = t_12;
if (!t_14) {
uint64_t t_15;
uint8_t t_16 = v3;
switch (t_16) {
case INT64_C(1):
{
uint64_t t_17 = v7.f13;
t_15 = t_17;
break;
}
default: {
uint64_t t_18 = v7.f12;
t_15 = t_18;
break;
}
}
t_14 = (v5 <= t_15);
}
if (t_14) {
return 0;
}
if (v3) {
double t_19;
int64_t t_20 = v7.f8;
uint8_t t_21 = (t_20 != INT64_C(0));
switch (t_21) {
case INT64_C(1):
{
double t_22 = v7.f7;
t_19 = ((t_22 * (0.8)) + (v4 * (0.2)));
break;
}
default: {
t_19 = v4;
break;
}
}
v7.f7 = t_19;
int64_t t_23 = v7.f8;
if ((t_23 < INT64_C(1000000))) {
int64_t t_24 = v7.f8;
int64_t t_25 = (t_24 + INT64_C(1));
if (__builtin_expect((uint32_t)t_25 != t_25, 0)) tn_panic(17, 17146314891, t_25, 5);
v7.f8 = t_25;
}
v7.f13 = v5;
} else {
double t_26;
int64_t t_27 = v7.f6;
uint8_t t_28 = (t_27 != INT64_C(0));
switch (t_28) {
case INT64_C(1):
{
double t_29 = v7.f5;
t_26 = ((t_29 * (0.8)) + (v4 * (0.2)));
break;
}
default: {
t_26 = v4;
break;
}
}
v7.f5 = t_26;
int64_t t_30 = v7.f6;
if ((t_30 < INT64_C(1000000))) {
int64_t t_31 = v7.f6;
int64_t t_32 = (t_31 + INT64_C(1));
if (__builtin_expect((uint32_t)t_32 != t_32, 0)) tn_panic(17, 17146314895, t_32, 5);
v7.f6 = t_32;
}
v7.f12 = v5;
}
int64_t t_33 = (int64_t)v6;
((S_ripple_plan_RippleTimes *)d_3)[t_33] = v7;
return 1;
}
} else {
for (v6 = 0; v6 < t_2; v6++) {
int64_t t_34 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314886, t_34, l_3);
S_ripple_plan_RippleTimes t_35 = ((S_ripple_plan_RippleTimes *)d_3)[t_34];
uint8_t t_36 = f__alike_ripple_plan(t_35, v2);
if ((!t_36)) {
continue;
}
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314887, t_37, l_3);
S_ripple_plan_RippleTimes t_38 = ((S_ripple_plan_RippleTimes *)d_3)[t_37];
v7 = t_38;
uint8_t t_39 = f__ms_ripple_plan(v4);
uint8_t t_40 = (!t_39);
if (!t_40) {
t_40 = (v5 > v1);
}
uint8_t t_41 = t_40;
if (!t_41) {
t_41 = ((v1 - v5) > UINT64_C(240));
}
uint8_t t_42 = t_41;
if (!t_42) {
uint64_t t_43 = v7.f9;
t_42 = (v5 < t_43);
}
uint8_t t_44 = t_42;
if (!t_44) {
uint64_t t_45 = v7.f10;
t_44 = ((v1 - t_45) > UINT64_C(240));
}
uint8_t t_46 = t_44;
if (!t_46) {
uint64_t t_47;
uint8_t t_48 = v3;
switch (t_48) {
case INT64_C(1):
{
uint64_t t_49 = v7.f13;
t_47 = t_49;
break;
}
default: {
uint64_t t_50 = v7.f12;
t_47 = t_50;
break;
}
}
t_46 = (v5 <= t_47);
}
if (t_46) {
return 0;
}
if (v3) {
double t_51;
int64_t t_52 = v7.f8;
uint8_t t_53 = (t_52 != INT64_C(0));
switch (t_53) {
case INT64_C(1):
{
double t_54 = v7.f7;
t_51 = ((t_54 * (0.8)) + (v4 * (0.2)));
break;
}
default: {
t_51 = v4;
break;
}
}
v7.f7 = t_51;
int64_t t_55 = v7.f8;
if ((t_55 < INT64_C(1000000))) {
int64_t t_56 = v7.f8;
int64_t t_57 = (t_56 + INT64_C(1));
if (__builtin_expect((uint32_t)t_57 != t_57, 0)) tn_panic(17, 17146314891, t_57, 5);
v7.f8 = t_57;
}
v7.f13 = v5;
} else {
double t_58;
int64_t t_59 = v7.f6;
uint8_t t_60 = (t_59 != INT64_C(0));
switch (t_60) {
case INT64_C(1):
{
double t_61 = v7.f5;
t_58 = ((t_61 * (0.8)) + (v4 * (0.2)));
break;
}
default: {
t_58 = v4;
break;
}
}
v7.f5 = t_58;
int64_t t_62 = v7.f6;
if ((t_62 < INT64_C(1000000))) {
int64_t t_63 = v7.f6;
int64_t t_64 = (t_63 + INT64_C(1));
if (__builtin_expect((uint32_t)t_64 != t_64, 0)) tn_panic(17, 17146314895, t_64, 5);
v7.f6 = t_64;
}
v7.f12 = v5;
}
int64_t t_65 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314898, t_65, l_3);
((S_ripple_plan_RippleTimes *)d_3)[t_65] = v7;
return 1;
}

}

return 0;
}
static inline S_ripple_plan_RippleChoice f_choose_ripple_plan(tn_arr * v0, uint64_t v1, S_ripple_plan_RippleKind v2) {
int32_t v3;
S_ripple_plan_RippleTimes v4;
int32_t v5;
uint8_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f__seat_ripple_plan(v0, v2, v1);
v3 = t_1;
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314914, t_2, v0->len);
S_ripple_plan_RippleTimes t_3 = ((S_ripple_plan_RippleTimes *)v0->p)[t_2];
v4 = t_3;
uint64_t t_4 = v4.f12;
uint8_t t_5 = (t_4 != UINT64_C(0));
if (t_5) {
uint64_t t_6 = v4.f12;
t_5 = ((v1 - t_6) > UINT64_C(240));
}
if (t_5) {
v4.f5 = (0.0);
v4.f6 = INT64_C(0);
}
uint64_t t_7 = v4.f13;
uint8_t t_8 = (t_7 != UINT64_C(0));
if (t_8) {
uint64_t t_9 = v4.f13;
t_8 = ((v1 - t_9) > UINT64_C(240));
}
if (t_8) {
v4.f7 = (0.0);
v4.f8 = INT64_C(0);
}
int64_t t_10 = v4.f16;
int64_t t_11 = (t_10 + INT64_C(1));
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 17146314923, t_11, 5);
v4.f16 = t_11;
v5 = 10;
v6 = 1;
int64_t t_12 = v4.f8;
if ((t_12 == INT64_C(0))) {
} else {
int64_t t_13 = v4.f6;
uint8_t t_14 = (t_13 < INT64_C(3));
if (t_14) {
int64_t t_15 = v4.f16;
int64_t t_16 = INT64_C(4);
t_14 = ((t_15 % t_16) == INT64_C(0));
}
if (t_14) {
v6 = 0;
v5 = 13;
} else {
int64_t t_17 = v4.f6;
uint8_t t_18 = (t_17 >= INT64_C(3));
if (t_18) {
int64_t t_19 = v4.f8;
t_18 = (t_19 >= INT64_C(3));
}
if (t_18) {
uint64_t t_20 = v4.f11;
if (((v1 - t_20) >= UINT64_C(8))) {
uint8_t t_21;
uint8_t t_22 = v4.f15;
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
double t_24 = v4.f5;
double t_25 = v4.f7;
t_21 = ((uint8_t)tn_lt_f64(t_24, (t_25 * (0.8))));
break;
}
default: {
double t_26 = v4.f7;
double t_27 = v4.f5;
t_21 = ((uint8_t)tn_lt_f64(t_26, (t_27 * (0.8))));
break;
}
}
if (t_21) {
uint8_t t_28 = v4.f15;
v4.f15 = (!t_28);
v4.f11 = v1;
}
}
uint8_t t_29 = v4.f15;
v6 = t_29;
int32_t t_30;
uint8_t t_31 = v6;
switch (t_31) {
case INT64_C(1):
{
t_30 = 16;
break;
}
default: {
t_30 = 15;
break;
}
}
v5 = t_30;
int64_t t_32 = v4.f16;
int64_t t_33 = INT64_C(32);
if (((t_32 % t_33) == INT64_C(0))) {
v6 = (!v6);
int32_t t_34;
uint8_t t_35 = v6;
switch (t_35) {
case INT64_C(1):
{
t_34 = 14;
break;
}
default: {
t_34 = 13;
break;
}
}
v5 = t_34;
}
}
}
}
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314944, t_36, v0->len);
((S_ripple_plan_RippleTimes *)v0->p)[t_36] = v4;
double t_37 = v4.f5;
double t_38 = v4.f7;
int64_t t_39 = v4.f6;
int64_t t_40 = v4.f8;
return ((S_ripple_plan_RippleChoice){ .f0 = t_37, .f1 = t_38, .f2 = t_39, .f3 = t_40, .f4 = v5, .f5 = v6 });
}
static inline uint8_t f__finite_ripple_plan(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f__row_ok(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
int64_t t_3 = v2;
int64_t t_4 = INT64_C(0) + t_3;
int64_t t_5 = v2;
int64_t t_6 = INT64_C(0) + t_5;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_4, 0, 4) && tn_fits(t_4, 0, 4, l_1) && tn_fits_int(t_6, 0, 4) && tn_fits(t_6, 0, 4, l_2), 1), 1, 1.0)) {
for (v3 = 0; v3 < 4; v3++) {
float t_7 = ((float *)d_1)[((int64_t)v2 + (int64_t)v3)];
uint8_t t_8 = f__finite_ripple_plan(t_7);
uint8_t t_9 = (!t_8);
if (!t_9) {
float t_10 = ((float *)d_2)[((int64_t)v2 + (int64_t)v3)];
uint8_t t_11 = f__finite_ripple_plan(t_10);
t_9 = (!t_11);
}
if (t_9) {
return 0;
}
}
} else {
for (v3 = 0; v3 < 4; v3++) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_12), 0)) tn_panic(217, 17146314959, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_1, 0)) tn_panic(1, 17146314959, t_13, l_1);
float t_14 = ((float *)d_1)[t_13];
uint8_t t_15 = f__finite_ripple_plan(t_14);
uint8_t t_16 = (!t_15);
if (!t_16) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_17), 0)) tn_panic(217, 17146314959, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_2, 0)) tn_panic(1, 17146314959, t_18, l_2);
float t_19 = ((float *)d_2)[t_18];
uint8_t t_20 = f__finite_ripple_plan(t_19);
t_16 = (!t_20);
}
if (t_16) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__same_ripple_plan(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4) {
void * t_1 = f__floats_at_ripple_plan(v0, (INT64_C(16) * ((int64_t)((int64_t)v1))));
void * t_2 = f__floats_at_ripple_plan(v2, (INT64_C(16) * ((int64_t)((int64_t)v3))));
int32_t t_3 = f__compare_ripple_plan(t_1, t_2, (INT64_C(16) * ((int64_t)((int64_t)v4))));
return (t_3 == 0);
}
static inline int32_t f_pack_ripple_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7) {
int32_t v8;
uint64_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
uint64_t v15;
int32_t v16;
S_ripple_plan_RipplePart v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v7->len, 0)) tn_panic(1, 17146314970, t_1, v7->len);
((S_ripple_plan_RipplePart *)v7->p)[t_1] = ((S_ripple_plan_RipplePart){ .f0 = INT64_C(0), .f1 = INT64_C(0) });
v8 = 0;
v9 = UINT64_C(14695981039346656037);
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
{
for (v10 = 0; v10 < 16; v10++) {
v11 = (4 * v10);
int64_t t_5 = ((int64_t)v11 + (int64_t)3);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_2, 0)) tn_panic(1, 17146314975, t_5, l_2);
float t_6 = ((float *)d_2)[t_5];
uint8_t t_7 = f__finite_ripple_plan(t_6);
if ((!t_7)) {
return (-1);
}
int64_t t_8 = ((int64_t)v11 + (int64_t)3);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_2, 0)) tn_panic(1, 17146314976, t_8, l_2);
float t_9 = ((float *)d_2)[t_8];
if ((t_9 <= (0.0f))) {
continue;
}
uint8_t t_10 = f__row_ok(v0, v1, v11);
if ((!t_10)) {
return (-1);
}
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, v8, &t_11), 0)) tn_panic(217, 17146314978, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(8, t_11, &t_12), 0)) tn_panic(217, 17146314978, 0, 0);
v12 = t_12;
int64_t t_13 = v12;
int64_t t_14 = INT64_C(0) + t_13;
int64_t t_15 = v11;
int64_t t_16 = INT64_C(0) + t_15;
int64_t t_17 = v12;
int64_t t_18 = 4;
int64_t t_19 = t_17 + t_18;
int64_t t_20 = INT64_C(0) + t_19;
int64_t t_21 = v11;
int64_t t_22 = INT64_C(0) + t_21;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_14, 0, 4) && tn_fits(t_14, 0, 4, l_3) && tn_fits(t_16, 0, 4, l_2) && t_19 == (int32_t)t_19 && tn_fits_int(t_20, 0, 4) && tn_fits(t_20, 0, 4, l_3) && tn_fits(t_22, 0, 4, l_4), 1), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) {
int64_t t_23 = ((int64_t)v12 + (int64_t)v13);
float t_24 = ((float *)d_2)[((int64_t)v11 + (int64_t)v13)];
((float *)d_3)[t_23] = t_24;
int64_t t_25 = (((int64_t)v12 + (int64_t)4) + (int64_t)v13);
float t_26 = ((float *)d_4)[((int64_t)v11 + (int64_t)v13)];
((float *)d_3)[t_25] = t_26;
}
} else {
for (v13 = 0; v13 < 4; v13++) {
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v12, v13, &t_27), 0)) tn_panic(217, 17146314980, 0, 0);
int64_t t_28 = (int64_t)t_27;
int64_t t_29 = ((int64_t)v11 + (int64_t)v13);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_2, 0)) tn_panic(1, 17146314980, t_29, l_2);
float t_30 = ((float *)d_2)[t_29];
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314980, t_28, l_3);
((float *)d_3)[t_28] = t_30;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v12, 4, &t_31), 0)) tn_panic(217, 17146314981, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, v13, &t_32), 0)) tn_panic(217, 17146314981, 0, 0);
int64_t t_33 = (int64_t)t_32;
int64_t t_34 = ((int64_t)v11 + (int64_t)v13);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_4, 0)) tn_panic(1, 17146314981, t_34, l_4);
float t_35 = ((float *)d_4)[t_34];
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314981, t_33, l_3);
((float *)d_3)[t_33] = t_35;
}

}

{
for (v14 = 0; v14 < 8; v14++) {
int64_t t_36 = (int64_t)((int32_t)((((int64_t)v12) + ((int64_t)v14))));
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_3, 0)) tn_panic(1, 17146314983, t_36, l_3);
float t_37 = ((float *)d_3)[t_36];
uint64_t t_38 = f_f32_bits_encoding(((double)t_37));
v9 = ((v9 ^ t_38) * UINT64_C(1099511628211));
}

}

int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_39), 0)) tn_panic(217, 17146314984, 0, 0);
v8 = t_39;
}

}

if ((v8 == 0)) {
return 0;
}
int32_t t_40 = v6->len;
v15 = ((uint64_t)(((int64_t)t_40) - INT64_C(1)));
uint64_t t_41 = ((v9 ^ (v9 >> (29 & 63))) & v15);
if (__builtin_expect(t_41 > INT32_MAX, 0)) tn_panic(117, 17146314988, t_41, 4);
v16 = ((int32_t)t_41);
int64_t l_42 = v6->len; void *d_42 = (void *)v6->p;
int64_t l_43 = v4->len; void *d_43 = (void *)v4->p;
int64_t l_44 = v7->len; void *d_44 = (void *)v7->p;
for (;;) {
int64_t t_45 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_42, 0)) tn_panic(1, 17146314989, t_45, l_42);
int32_t t_46 = ((int32_t *)d_42)[t_45];
if (!(t_46 != 0)) break;
int64_t t_47 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_42, 0)) tn_panic(1, 17146314990, t_47, l_42);
int32_t t_48 = ((int32_t *)d_42)[t_47];
int32_t t_49; if (__builtin_expect(__builtin_sub_overflow(t_48, 1, &t_49), 0)) tn_panic(217, 17146314990, 0, 0);
int64_t t_50 = (int64_t)t_49;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_43, 0)) tn_panic(1, 17146314990, t_50, l_43);
S_ripple_plan_RipplePart t_51 = ((S_ripple_plan_RipplePart *)d_43)[t_50];
v17 = t_51;
int64_t t_52 = v17.f1;
if (__builtin_expect((int32_t)t_52 != t_52, 0)) tn_panic(17, 17146314991, t_52, 4);
uint8_t t_53 = (((int32_t)t_52) == v8);
if (t_53) {
int64_t t_54 = v17.f0;
if (__builtin_expect((int32_t)t_54 != t_54, 0)) tn_panic(17, 17146314991, t_54, 4);
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(2, ((int32_t)t_54), &t_55), 0)) tn_panic(217, 17146314991, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(2, v3, &t_56), 0)) tn_panic(217, 17146314991, 0, 0);
int32_t t_57; if (__builtin_expect(__builtin_mul_overflow(2, v8, &t_57), 0)) tn_panic(217, 17146314991, 0, 0);
uint8_t t_58 = f__same_ripple_plan(v2, t_55, v2, t_56, t_57);
t_53 = t_58;
}
if (t_53) {
int64_t t_59 = (int64_t)0;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_44, 0)) tn_panic(1, 17146314992, t_59, l_44);
((S_ripple_plan_RipplePart *)d_44)[t_59] = v17;
return 0;
}
uint64_t t_60 = (((uint64_t)(((int64_t)v16) + INT64_C(1))) & v15);
if (__builtin_expect(t_60 > INT32_MAX, 0)) tn_panic(117, 17146314995, t_60, 4);
v16 = ((int32_t)t_60);
}


int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v3, v8, &t_61), 0)) tn_panic(217, 17146314997, 0, 0);
if ((t_61 > 4096)) {
return (-1);
}
int64_t t_62 = (int64_t)0;
int64_t t_63 = ((int64_t)v3);
if (__builtin_expect((uint32_t)t_63 != t_63, 0)) tn_panic(17, 17146314998, t_63, 5);
int64_t t_64 = ((int64_t)v8);
if (__builtin_expect((uint32_t)t_64 != t_64, 0)) tn_panic(17, 17146314998, t_64, 5);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v7->len, 0)) tn_panic(1, 17146314998, t_62, v7->len);
((S_ripple_plan_RipplePart *)v7->p)[t_62] = ((S_ripple_plan_RipplePart){ .f0 = t_63, .f1 = t_64 });
int64_t t_65 = (int64_t)v5;
int64_t t_66 = (int64_t)0;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v7->len, 0)) tn_panic(1, 17146314999, t_66, v7->len);
S_ripple_plan_RipplePart t_67 = ((S_ripple_plan_RipplePart *)v7->p)[t_66];
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v4->len, 0)) tn_panic(1, 17146314999, t_65, v4->len);
((S_ripple_plan_RipplePart *)v4->p)[t_65] = t_67;
int64_t t_68 = (int64_t)v16;
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_69), 0)) tn_panic(217, 17146315000, 0, 0);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v6->len, 0)) tn_panic(1, 17146315000, t_68, v6->len);
((int32_t *)v6->p)[t_68] = t_69;
return 1;
}
static inline S_ripple_plan_RippleSeat f_slot_ripple_plan(tn_arr * v0, uint64_t v1, uint64_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
uint8_t t_1 = (v1 == UINT64_C(0));
if (!t_1) {
t_1 = (v2 >= v1);
}
if (t_1) {
return ((S_ripple_plan_RippleSeat){ .f0 = (-1), .f1 = 0 });
}
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_5 = (int64_t)v3;
uint8_t t_6 = ((S_ripple_plan_RippleSlot *)d_4)[t_5].f1;
if (t_6) {
return ((S_ripple_plan_RippleSeat){ .f0 = v3, .f1 = 1 });
}
}
} else {
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 17146315018, t_7, l_4);
uint8_t t_8 = ((S_ripple_plan_RippleSlot *)d_4)[t_7].f1;
if (t_8) {
return ((S_ripple_plan_RippleSeat){ .f0 = v3, .f1 = 1 });
}
}

}

int32_t t_9 = v0->len;
int32_t t_10 = t_9;
int64_t l_11 = v0->len; void *d_11 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_10; v4++) {
int64_t t_12 = (int64_t)v4;
uint8_t t_13 = ((S_ripple_plan_RippleSlot *)d_11)[t_12].f0;
uint8_t t_14 = t_13;
if (t_14) {
int64_t t_15 = (int64_t)v4;
uint64_t t_16 = ((S_ripple_plan_RippleSlot *)d_11)[t_15].f2;
uint8_t t_17 = (t_16 == UINT64_C(0));
if (!t_17) {
uint8_t t_18 = (v2 != UINT64_C(0));
if (t_18) {
int64_t t_19 = (int64_t)v4;
uint64_t t_20 = ((S_ripple_plan_RippleSlot *)d_11)[t_19].f2;
t_18 = (t_20 <= v2);
}
t_17 = t_18;
}
t_14 = t_17;
}
if (t_14) {
return ((S_ripple_plan_RippleSeat){ .f0 = v4, .f1 = 0 });
}
}
} else {
for (v4 = 0; v4 < t_10; v4++) {
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_11, 0)) tn_panic(1, 17146315021, t_21, l_11);
uint8_t t_22 = ((S_ripple_plan_RippleSlot *)d_11)[t_21].f0;
uint8_t t_23 = t_22;
if (t_23) {
int64_t t_24 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_11, 0)) tn_panic(1, 17146315021, t_24, l_11);
uint64_t t_25 = ((S_ripple_plan_RippleSlot *)d_11)[t_24].f2;
uint8_t t_26 = (t_25 == UINT64_C(0));
if (!t_26) {
uint8_t t_27 = (v2 != UINT64_C(0));
if (t_27) {
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_11, 0)) tn_panic(1, 17146315021, t_28, l_11);
uint64_t t_29 = ((S_ripple_plan_RippleSlot *)d_11)[t_28].f2;
t_27 = (t_29 <= v2);
}
t_26 = t_27;
}
t_23 = t_26;
}
if (t_23) {
return ((S_ripple_plan_RippleSeat){ .f0 = v4, .f1 = 0 });
}
}

}

int32_t t_30 = v0->len;
int32_t t_31 = t_30;
int64_t l_32 = v0->len; void *d_32 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_31, l_32), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_31; v5++) {
int64_t t_33 = (int64_t)v5;
uint8_t t_34 = ((S_ripple_plan_RippleSlot *)d_32)[t_33].f0;
if ((!t_34)) {
return ((S_ripple_plan_RippleSeat){ .f0 = v5, .f1 = 0 });
}
}
} else {
for (v5 = 0; v5 < t_31; v5++) {
int64_t t_35 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_32, 0)) tn_panic(1, 17146315024, t_35, l_32);
uint8_t t_36 = ((S_ripple_plan_RippleSlot *)d_32)[t_35].f0;
if ((!t_36)) {
return ((S_ripple_plan_RippleSeat){ .f0 = v5, .f1 = 0 });
}
}

}

return ((S_ripple_plan_RippleSeat){ .f0 = (-1), .f1 = 0 });
}
static inline uint8_t f__differs_ripple_plan(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(4, v2, &t_1), 0)) tn_panic(217, 17146315031, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 4, &t_2), 0)) tn_panic(217, 17146315031, 0, 0);
int32_t t_3 = v0->len;
uint8_t t_4 = (t_2 > t_3);
if (!t_4) {
uint8_t t_5 = f__same_ripple_plan(v0, v2, v1, v2, 1);
t_4 = (!t_5);
}
return t_4;
}
static inline int32_t f_spans_ripple_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
v3 = (t_1 / 4);
v4 = 0;
v5 = 0;
int64_t l_2 = v2->len; void *d_2 = (void *)v2->p;
for (;;) {
if (!(v5 < v3)) break;
int32_t t_3 = (v5 + 256);
int32_t t_4 = v3 < t_3 ? v3 : t_3;
v6 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(4, v6, &t_5), 0)) tn_panic(217, 17146315040, 0, 0);
int32_t t_6 = v0->len;
uint8_t t_7 = (t_5 <= t_6);
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v6, v5, &t_8), 0)) tn_panic(217, 17146315040, 0, 0);
uint8_t t_9 = f__same_ripple_plan(v0, v5, v1, v5, t_8);
t_7 = t_9;
}
if (t_7) {
v5 = v6;
continue;
}
v7 = v5;
for (;;) {
uint8_t t_10 = (v7 < v6);
if (t_10) {
uint8_t t_11 = f__differs_ripple_plan(v0, v1, v7);
t_10 = (!t_11);
}
if (!t_10) break;
v7 = (v7 + 1);
}


if ((v7 < v6)) {
v8 = (v6 - 1);
for (;;) {
uint8_t t_12 = f__differs_ripple_plan(v0, v1, v8);
if (!(!t_12)) break;
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v8, 1, &t_13), 0)) tn_panic(217, 17146315048, 0, 0);
v8 = t_13;
}


int64_t t_14 = (int64_t)v4;
int64_t t_15 = (((int64_t)v7) - ((int64_t)v5));
if (__builtin_expect((uint32_t)t_15 != t_15, 0)) tn_panic(17, 17146315049, t_15, 5);
int64_t t_16 = ((int64_t)v5);
int64_t t_17 = INT64_C(256);
int64_t t_18 = (t_16 / t_17);
if (__builtin_expect((uint32_t)t_18 != t_18, 0)) tn_panic(17, 17146315049, t_18, 5);
int64_t t_19 = ((((int64_t)v8) - ((int64_t)v7)) + INT64_C(1));
if (__builtin_expect((uint32_t)t_19 != t_19, 0)) tn_panic(17, 17146315049, t_19, 5);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_2, 0)) tn_panic(1, 17146315049, t_14, l_2);
((S_ripple_plan_RippleSpan *)d_2)[t_14] = ((S_ripple_plan_RippleSpan){ .f0 = t_15, .f1 = t_18, .f2 = t_19 });
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_20), 0)) tn_panic(217, 17146315050, 0, 0);
v4 = t_20;
}
v5 = v6;
}


return v4;
}
static inline S_water_budget_WaterBudget f_budget_water_budget(int32_t v0) {
uint8_t v1;
uint8_t v2;
uint8_t v3;
int32_t v4;
v1 = (v0 == 1);
v2 = (v0 == 2);
v3 = (v0 == 3);
int32_t t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(1):
{
t_1 = 12;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = v2;
switch (t_4) {
case INT64_C(1):
{
t_3 = 8;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = v3;
switch (t_6) {
case INT64_C(1):
{
t_5 = 4;
break;
}
default: {
t_5 = 16;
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
v4 = t_1;
int32_t t_7;
uint8_t t_8 = v1;
if (!t_8) {
t_8 = v2;
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = v3;
}
uint8_t t_10 = t_9;
switch (t_10) {
case INT64_C(1):
{
t_7 = v0;
break;
}
default: {
t_7 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_7 != t_7, 0)) tn_panic(17, 17163092001, t_7, 1);
float t_11;
uint8_t t_12 = v1;
switch (t_12) {
case INT64_C(1):
{
t_11 = (0.85f);
break;
}
default: {
float t_13;
uint8_t t_14 = v2;
switch (t_14) {
case INT64_C(1):
{
t_13 = (0.7f);
break;
}
default: {
float t_15;
uint8_t t_16 = v3;
switch (t_16) {
case INT64_C(1):
{
t_15 = (0.55f);
break;
}
default: {
t_15 = (1.0f);
break;
}
}
t_13 = t_15;
break;
}
}
t_11 = t_13;
break;
}
}
float t_17;
uint8_t t_18 = v1;
switch (t_18) {
case INT64_C(1):
{
t_17 = (1.25f);
break;
}
default: {
float t_19;
uint8_t t_20 = v2;
switch (t_20) {
case INT64_C(1):
{
t_19 = (1.5f);
break;
}
default: {
float t_21;
uint8_t t_22 = v3;
switch (t_22) {
case INT64_C(1):
{
t_21 = (2.0f);
break;
}
default: {
t_21 = (1.0f);
break;
}
}
t_19 = t_21;
break;
}
}
t_17 = t_19;
break;
}
}
int64_t t_23 = ((int64_t)v4);
if (__builtin_expect((uint32_t)t_23 != t_23, 0)) tn_panic(17, 17163092002, t_23, 5);
int64_t t_24;
uint8_t t_25 = v2;
switch (t_25) {
case INT64_C(1):
{
t_24 = INT64_C(3);
break;
}
default: {
int64_t t_26;
uint8_t t_27 = v3;
switch (t_27) {
case INT64_C(1):
{
t_26 = INT64_C(4);
break;
}
default: {
t_26 = INT64_C(2);
break;
}
}
t_24 = t_26;
break;
}
}
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 17163092002, t_24, 5);
S_water_budget_WaterBudget t_28 = (S_water_budget_WaterBudget){ .f0 = t_7, .f1 = t_11, .f2 = t_17, .f3 = t_23, .f4 = t_24, .f5 = ((float)v4), .f6 = (1.0f), .f7 = INT64_C(0), .f8 = (0.0f), .f9 = UINT64_C(0) };
return t_28;
}
static inline uint8_t f__finite_water_budget(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f__known_water_budget(double v0) {
return ((v0 - v0) == (0.0));
}
static inline float f__soft_water_budget(float v0) {
return ((v0 * v0) * ((3.0f) - ((2.0f) * v0)));
}
static inline float f_mark_water_budget(int32_t v0) {
float t_1;
uint8_t t_2 = (v0 == 1);
switch (t_2) {
case INT64_C(1):
{
t_1 = (0.3125f);
break;
}
default: {
float t_3;
uint8_t t_4 = (v0 == 2);
switch (t_4) {
case INT64_C(1):
{
t_3 = (0.375f);
break;
}
default: {
float t_5;
uint8_t t_6 = (v0 == 3);
switch (t_6) {
case INT64_C(1):
{
t_5 = (0.4375f);
break;
}
default: {
t_5 = (0.25f);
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
static inline float f_mark_of_water_budget(float v0) {
float v1;
float v2;
float t_1;
uint8_t t_2 = f__finite_water_budget(v0);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
float t_4 = tn_max_f32(v0, (1.0f));
float t_5 = tn_min_f32(t_4, (2.0f));
t_1 = t_5;
break;
}
default: {
t_1 = (1.0f);
break;
}
}
v1 = t_1;
float t_6;
uint8_t t_7 = (v1 <= (1.5f));
switch (t_7) {
case INT64_C(1):
{
t_6 = ((0.25f) + ((v1 - (1.0f)) * (0.25f)));
break;
}
default: {
t_6 = ((0.375f) + ((v1 - (1.5f)) * (0.125f)));
break;
}
}
v2 = t_6;
double t_8 = floor((((double)(v2 * (256.0f))) + (0.5)));
return (((float)t_8) / (256.0f));
}
static inline uint64_t f__pixels_water_budget(int32_t v0, int32_t v1, int32_t v2) {
int64_t t_1 = ((int64_t)v0);
int64_t t_2 = ((int64_t)v2);
if (__builtin_expect(t_2 == 0, 0)) tn_panic(2, 17163092019, 0, 0);
int64_t t_3 = (t_1 / t_2);
int64_t t_4 = INT64_C(16);
int64_t t_5 = t_4 > t_3 ? t_4 : t_3;
int64_t t_6 = ((int64_t)v1);
int64_t t_7 = ((int64_t)v2);
if (__builtin_expect(t_7 == 0, 0)) tn_panic(2, 17163092019, 0, 0);
int64_t t_8 = (t_6 / t_7);
int64_t t_9 = INT64_C(16);
int64_t t_10 = t_9 > t_8 ? t_9 : t_8;
return (((uint64_t)t_5) * ((uint64_t)t_10));
}
static inline uint64_t f_pair_bytes_water_budget(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
uint8_t t_1 = (v0 <= 0);
if (!t_1) {
t_1 = (v1 <= 0);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 > 32768);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 > 32768);
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v2 < 2);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v2 > 4);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v3 < 2);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v3 > 4);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v2 == v3);
}
if (t_8) {
return UINT64_C(18446744073709551615);
}
uint64_t t_9 = f__pixels_water_budget(v0, v1, v2);
uint64_t t_10 = f__pixels_water_budget(v0, v1, v3);
return ((t_9 + t_10) * UINT64_C(16));
}
static inline uint8_t f_room_for_two_water_budget(int32_t v0, double v1, uint8_t v2) {
uint8_t t_1 = v2;
if (t_1) {
t_1 = (v0 >= 15);
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v0 <= 240);
}
uint8_t t_3 = t_2;
if (t_3) {
uint8_t t_4 = f__known_water_budget(v1);
t_3 = t_4;
}
uint8_t t_5 = t_3;
if (t_5) {
t_5 = ((uint8_t)tn_lt_f64((0.0), v1));
}
uint8_t t_6 = t_5;
if (t_6) {
t_6 = (v1 <= (((1000.0) / ((double)v0)) * (0.55)));
}
return t_6;
}
static inline void f_fade_from_water_budget(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)0;
int32_t t_2 = 2 > v1 ? 2 : v1;
int32_t t_3 = 4 < t_2 ? 4 : t_2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092033, t_1, v0->len);
((int32_t *)v0->p)[t_1] = t_3;
int64_t t_4 = (int64_t)1;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092034, t_5, v0->len);
int32_t t_6 = ((int32_t *)v0->p)[t_5];
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092034, t_4, v0->len);
((int32_t *)v0->p)[t_4] = t_6;
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092035, t_7, v0->len);
((int32_t *)v0->p)[t_7] = 6;
}
static void f_fade_on_water_budget(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)1;
int32_t t_2 = 2 > v1 ? 2 : v1;
int32_t t_3 = 4 < t_2 ? 4 : t_2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092038, t_1, v0->len);
((int32_t *)v0->p)[t_1] = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092039, t_4, v0->len);
int32_t t_5 = ((int32_t *)v0->p)[t_4];
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092039, t_6, v0->len);
int32_t t_7 = ((int32_t *)v0->p)[t_6];
if ((t_5 != t_7)) {
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092040, t_8, v0->len);
int32_t t_9 = ((int32_t *)v0->p)[t_8];
if ((t_9 > 0)) {
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092040, t_10, v0->len);
int32_t t_11 = ((int32_t *)v0->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 17163092040, 0, 0);
((int32_t *)v0->p)[t_10] = t_12;
}
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092041, t_13, v0->len);
int32_t t_14 = ((int32_t *)v0->p)[t_13];
if ((t_14 == 0)) {
int64_t t_15 = (int64_t)0;
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092041, t_16, v0->len);
int32_t t_17 = ((int32_t *)v0->p)[t_16];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092041, t_15, v0->len);
((int32_t *)v0->p)[t_15] = t_17;
}
} else {
int64_t t_18 = (int64_t)2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092042, t_18, v0->len);
int32_t t_19 = ((int32_t *)v0->p)[t_18];
if ((t_19 < 6)) {
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092042, t_20, v0->len);
int32_t t_21 = ((int32_t *)v0->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 1, &t_22), 0)) tn_panic(217, 17163092042, 0, 0);
((int32_t *)v0->p)[t_20] = t_22;
}
}
}
static inline float f_fade_weight_water_budget(int32_t v0) {
float t_1 = f__soft_water_budget((((float)v0) / ((float)6)));
return t_1;
}
static inline uint8_t f_faded_water_budget(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092045, t_1, v0->len);
int32_t t_2 = ((int32_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092045, t_3, v0->len);
int32_t t_4 = ((int32_t *)v0->p)[t_3];
uint8_t t_5 = (t_2 == t_4);
if (t_5) {
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092045, t_6, v0->len);
int32_t t_7 = ((int32_t *)v0->p)[t_6];
t_5 = (t_7 == 6);
}
return t_5;
}
static inline int32_t f_still_water_budget(tn_arr * v0, tn_arr * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_1), 1), 1, 1.0)) {
for (v2 = 0; v2 < 3; v2++) {
int64_t t_2 = (int64_t)v2;
S_water_budget_WaterBudget t_3 = f_budget_water_budget(0);
((S_water_budget_WaterBudget *)d_1)[t_2] = t_3;
}
} else {
for (v2 = 0; v2 < 3; v2++) {
int64_t t_4 = (int64_t)v2;
S_water_budget_WaterBudget t_5 = f_budget_water_budget(0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_1, 0)) tn_panic(1, 17163092049, t_4, l_1);
((S_water_budget_WaterBudget *)d_1)[t_4] = t_5;
}

}

f_fade_from_water_budget(v1, 2);
return 12;
}
static inline int32_t f_go_water_budget(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, uint8_t v4, uint64_t v5) {
int32_t v6;
S_water_budget_WaterBudget v7;
S_water_budget_WaterBudget v8;
S_water_budget_WaterBudget v9;
float v10;
float v11;
float v12;
uint8_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v6 = v2;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092057, t_1, v0->len);
int32_t t_2 = ((S_water_budget_WaterBudget *)v0->p)[t_1].f0;
if ((t_2 != v3)) {
int64_t t_3 = (int64_t)1;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092058, t_4, v0->len);
S_water_budget_WaterBudget t_5 = ((S_water_budget_WaterBudget *)v0->p)[t_4];
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092058, t_3, v0->len);
((S_water_budget_WaterBudget *)v0->p)[t_3] = t_5;
int64_t t_6 = (int64_t)2;
S_water_budget_WaterBudget t_7 = f_budget_water_budget(v3);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092059, t_6, v0->len);
((S_water_budget_WaterBudget *)v0->p)[t_6] = t_7;
v6 = 0;
}
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092062, t_8, v0->len);
S_water_budget_WaterBudget t_9 = ((S_water_budget_WaterBudget *)v0->p)[t_8];
v7 = t_9;
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092063, t_10, v0->len);
S_water_budget_WaterBudget t_11 = ((S_water_budget_WaterBudget *)v0->p)[t_10];
v8 = t_11;
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092064, t_12, v0->len);
S_water_budget_WaterBudget t_13 = ((S_water_budget_WaterBudget *)v0->p)[t_12];
v9 = t_13;
if ((v6 < 12)) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_14), 0)) tn_panic(217, 17163092066, 0, 0);
v6 = t_14;
v10 = (((float)v6) / ((float)12));
float t_15 = f__soft_water_budget(v10);
v11 = t_15;
if (__builtin_expect((uint8_t)v3 != v3, 0)) tn_panic(17, 17163092069, v3, 1);
v9.f0 = v3;
float t_16 = v7.f1;
float t_17 = v8.f1;
float t_18 = v7.f1;
v9.f1 = (t_16 + ((t_17 - t_18) * v11));
float t_19 = v7.f2;
float t_20 = v8.f2;
float t_21 = v7.f2;
v9.f2 = (t_19 + ((t_20 - t_21) * v11));
float t_22 = v7.f5;
float t_23 = v8.f5;
float t_24 = v7.f5;
v9.f5 = (t_22 + ((t_23 - t_24) * v10));
float t_25 = v9.f5;
int32_t t_26 = tn_f2i32((f_ceil(((double)t_25))));
int64_t t_27 = ((int64_t)t_26);
if (__builtin_expect((uint32_t)t_27 != t_27, 0)) tn_panic(17, 17163092073, t_27, 5);
v9.f3 = t_27;
int64_t t_28 = v7.f4;
v9.f4 = t_28;
if ((v6 >= 12)) {
v9 = v8;
}
}
uint8_t t_29 = v4;
if (!t_29) {
t_29 = (v5 != UINT64_C(0));
}
if (t_29) {
int64_t t_30 = v8.f4;
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 17163092078, t_30, 4);
f_fade_on_water_budget(v1, ((int32_t)t_30));
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 17163092079, t_31, v1->len);
int32_t t_32 = ((int32_t *)v1->p)[t_31];
int64_t t_33 = ((int64_t)t_32);
if (__builtin_expect((uint32_t)t_33 != t_33, 0)) tn_panic(17, 17163092079, t_33, 5);
v9.f4 = t_33;
int64_t t_34 = (int64_t)2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 17163092080, t_34, v1->len);
int32_t t_35 = ((int32_t *)v1->p)[t_34];
float t_36 = f_fade_weight_water_budget(t_35);
v9.f6 = t_36;
} else {
if ((v6 >= 12)) {
int64_t t_37 = v8.f4;
v9.f4 = t_37;
}
int64_t t_38 = v9.f4;
if (__builtin_expect((int32_t)t_38 != t_38, 0)) tn_panic(17, 17163092083, t_38, 4);
f_fade_from_water_budget(v1, ((int32_t)t_38));
v9.f6 = (1.0f);
}
v9.f7 = INT64_C(0);
v9.f8 = (0.0f);
v9.f9 = UINT64_C(0);
uint8_t t_39 = (v5 != UINT64_C(0));
if (t_39) {
t_39 = (v6 < 12);
}
uint8_t t_40 = t_39;
if (t_40) {
int64_t t_41 = v7.f4;
int64_t t_42 = v8.f4;
t_40 = (t_41 != t_42);
}
if (t_40) {
float t_43 = f__soft_water_budget((((float)v6) / ((float)12)));
v12 = t_43;
int64_t t_44 = v9.f4;
int64_t t_45 = v7.f4;
v13 = (t_44 == t_45);
int64_t t_46;
uint8_t t_47 = v13;
switch (t_47) {
case INT64_C(1):
{
int64_t t_48 = v8.f4;
t_46 = t_48;
break;
}
default: {
int64_t t_49 = v7.f4;
t_46 = t_49;
break;
}
}
if (__builtin_expect((uint32_t)t_46 != t_46, 0)) tn_panic(17, 17163092092, t_46, 5);
v9.f7 = t_46;
float t_50;
uint8_t t_51 = v13;
switch (t_51) {
case INT64_C(1):
{
t_50 = v12;
break;
}
default: {
t_50 = ((1.0f) - v12);
break;
}
}
v9.f8 = t_50;
v9.f9 = v5;
}
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092096, t_52, v0->len);
((S_water_budget_WaterBudget *)v0->p)[t_52] = v9;
return v6;
}
static inline S_water_budget_RingShare f_share_water_budget(float v0) {
float v1;
int32_t v2;
uint8_t t_1 = f__finite_water_budget(v0);
if ((!t_1)) {
return ((S_water_budget_RingShare){ .f0 = (1.0f), .f1 = 16 });
}
float t_2 = tn_max_f32(v0, (1.0f));
float t_3 = tn_min_f32(t_2, (16.0f));
v1 = t_3;
int32_t t_4 = tn_f2i32((f_ceil(((double)v1))));
v2 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_5), 0)) tn_panic(217, 17163092112, 0, 0);
float t_6 = f__soft_water_budget((v1 - ((float)t_5)));
return ((S_water_budget_RingShare){ .f0 = t_6, .f1 = v2 });
}
static inline S_water_budget_RingShare f_share_at_water_budget(float v0, int64_t v1, double v2, double v3, double v4, double v5, double v6, double v7) {
S_water_budget_RingShare v8;
double v9;
double v10;
float v11;
v8 = ((S_water_budget_RingShare){ .f0 = (1.0f), .f1 = 16 });
uint8_t t_1 = f__known_water_budget(v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__known_water_budget(v3);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f__known_water_budget(v4);
t_4 = (!t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f__known_water_budget(v5);
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__known_water_budget(v6);
t_8 = (!t_9);
}
uint8_t t_10 = t_8;
if (!t_10) {
uint8_t t_11 = f__known_water_budget(v7);
t_10 = (!t_11);
}
uint8_t t_12 = t_10;
if (!t_12) {
t_12 = ((uint8_t)tn_lt_f64(v5, v4));
}
uint8_t t_13 = t_12;
if (!t_13) {
t_13 = ((uint8_t)tn_lt_f64(v7, v6));
}
if (t_13) {
return v8;
}
double t_14 = tn_max_f64((v4 - v2), (0.0));
double t_15 = tn_max_f64(t_14, (v2 - v5));
v9 = t_15;
double t_16 = tn_max_f64((v6 - v3), (0.0));
double t_17 = tn_max_f64(t_16, (v3 - v7));
v10 = t_17;
if (((f_hypot_math(v9, v10)) <= (24.0))) {
return v8;
}
v11 = ((float)v1);
float t_18;
uint8_t t_19 = ((uint8_t)tn_lt_f32(v11, v0));
switch (t_19) {
case INT64_C(1):
{
t_18 = v11;
break;
}
default: {
t_18 = v0;
break;
}
}
S_water_budget_RingShare t_20 = f_share_water_budget(t_18);
return t_20;
}
static inline uint8_t f__ms_water_budget(double v0) {
uint8_t t_1 = f__known_water_budget(v0);
uint8_t t_2 = t_1;
if (t_2) {
t_2 = ((uint8_t)tn_lt_f64((0.0), v0));
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v0 <= (1000.0));
}
return t_3;
}
static inline void f_guard_for_water_budget(tn_arr * v0, int32_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1;
uint8_t t_2 = (v1 < 15);
if (!t_2) {
t_2 = (v1 > 240);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
t_1 = v1;
break;
}
}
v2 = t_1;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092138, t_4, v0->len);
int32_t t_5 = ((S_water_budget_WaterGuard *)v0->p)[t_4].f4;
if ((v2 == t_5)) {
return;
}
int64_t t_6 = (int64_t)0;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092139, t_7, v0->len);
uint64_t t_8 = ((S_water_budget_WaterGuard *)v0->p)[t_7].f0;
S_water_budget_WaterGuard t_9 = (S_water_budget_WaterGuard){ .f0 = (t_8 + UINT64_C(1)), .f1 = UINT64_C(0), .f2 = (0.0), .f3 = (0.0), .f4 = v2, .f5 = 0, .f6 = 0, .f7 = 0, .f8 = 0, .f9 = 0 };
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092139, t_6, v0->len);
((S_water_budget_WaterGuard *)v0->p)[t_6] = t_9;
}
static inline uint8_t f_watch_water_budget(tn_arr * v0, uint64_t v1, uint64_t v2, double v3, double v4, uint8_t v5) {
S_water_budget_WaterGuard v6;
double v7;
double v8;
int32_t v9;
int32_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092144, t_1, v0->len);
S_water_budget_WaterGuard t_2 = ((S_water_budget_WaterGuard *)v0->p)[t_1];
v6 = t_2;
int32_t t_3 = v6.f4;
uint8_t t_4 = (t_3 < 15);
if (!t_4) {
int32_t t_5 = v6.f4;
t_4 = (t_5 > 240);
}
uint8_t t_6 = t_4;
if (!t_6) {
t_6 = (v1 == UINT64_C(0));
}
uint8_t t_7 = t_6;
if (!t_7) {
uint64_t t_8 = v6.f1;
t_7 = (v1 <= t_8);
}
uint8_t t_9 = t_7;
if (!t_9) {
uint64_t t_10 = v6.f0;
t_9 = (v2 != t_10);
}
if (t_9) {
return 0;
}
v6.f1 = v1;
uint8_t t_11 = (!v5);
if (!t_11) {
uint8_t t_12 = f__ms_water_budget(v3);
uint8_t t_13 = (!t_12);
if (t_13) {
uint8_t t_14 = f__ms_water_budget(v4);
t_13 = (!t_14);
}
t_11 = t_13;
}
if (t_11) {
v6.f5 = 0;
v6.f6 = 0;
v6.f7 = 0;
v6.f2 = (0.0);
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092152, t_15, v0->len);
((S_water_budget_WaterGuard *)v0->p)[t_15] = v6;
return 0;
}
double t_16;
uint8_t t_17 = f__ms_water_budget(v3);
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
t_16 = v3;
break;
}
default: {
t_16 = (0.0);
break;
}
}
double t_19;
uint8_t t_20 = f__ms_water_budget(v4);
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
t_19 = v4;
break;
}
default: {
t_19 = (0.0);
break;
}
}
double t_22 = tn_max_f64(t_16, t_19);
v7 = t_22;
double t_23;
double t_24 = v6.f2;
uint8_t t_25 = ((uint8_t)tn_lt_f64((0.0), t_24));
switch (t_25) {
case INT64_C(1):
{
double t_26 = v6.f2;
t_23 = ((t_26 * (0.85)) + (v7 * (0.15)));
break;
}
default: {
t_23 = v7;
break;
}
}
v6.f2 = t_23;
int32_t t_27 = v6.f4;
v8 = ((1000.0) / ((double)t_27));
double t_28 = v6.f2;
if (((uint8_t)tn_lt_f64((v8 * (1.08)), t_28))) {
int32_t t_29 = v6.f5;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 1, &t_30), 0)) tn_panic(217, 17163092159, 0, 0);
int32_t t_31 = 60 < t_30 ? 60 : t_30;
v6.f5 = t_31;
v6.f6 = 0;
} else {
double t_32 = v6.f2;
if (((uint8_t)tn_lt_f64(t_32, (v8 * (0.8))))) {
int32_t t_33 = v6.f6;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, 1, &t_34), 0)) tn_panic(217, 17163092162, 0, 0);
int32_t t_35 = 60 < t_34 ? 60 : t_34;
v6.f6 = t_35;
v6.f5 = 0;
} else {
v6.f5 = 0;
v6.f6 = 0;
}
}
int32_t t_36 = v6.f7;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, 1, &t_37), 0)) tn_panic(217, 17163092168, 0, 0);
int32_t t_38 = 60 < t_37 ? 60 : t_37;
v6.f7 = t_38;
int32_t t_39 = v6.f8;
v9 = t_39;
int32_t t_40;
int32_t t_41 = v6.f7;
uint8_t t_42 = (t_41 >= 12);
if (t_42) {
int32_t t_43 = v6.f5;
t_42 = (t_43 >= 6);
}
uint8_t t_44 = t_42;
if (t_44) {
t_44 = (v9 != 3);
}
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
t_40 = (v9 + 1);
break;
}
default: {
int32_t t_46;
int32_t t_47 = v6.f7;
uint8_t t_48 = (t_47 >= 12);
if (t_48) {
int32_t t_49 = v6.f6;
t_48 = (t_49 >= 45);
}
uint8_t t_50 = t_48;
if (t_50) {
t_50 = (v9 != 0);
}
uint8_t t_51 = t_50;
switch (t_51) {
case INT64_C(1):
{
t_46 = (v9 - 1);
break;
}
default: {
t_46 = v9;
break;
}
}
t_40 = t_46;
break;
}
}
v10 = t_40;
if ((v10 != v9)) {
double t_52 = v6.f2;
v6.f3 = t_52;
uint8_t t_53 = f__ms_water_budget(v4);
v6.f9 = t_53;
if (__builtin_expect((uint8_t)v10 != v10, 0)) tn_panic(17, 17163092174, v10, 1);
v6.f8 = v10;
uint64_t t_54 = v6.f0;
v6.f0 = (t_54 + UINT64_C(1));
v6.f5 = 0;
v6.f6 = 0;
v6.f7 = 0;
v6.f2 = (0.0);
}
int64_t t_55 = (int64_t)0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092181, t_55, v0->len);
((S_water_budget_WaterGuard *)v0->p)[t_55] = v6;
return (v10 != v9);
}
static inline int32_t f_ready_water_budget(tn_arr * v0, int32_t v1) {
int32_t v2;
v2 = 0;
for (;;) {
uint8_t t_1 = (v2 < v1);
if (t_1) {
int64_t t_2 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092196, t_2, v0->len);
uint8_t t_3 = ((S_water_budget_WaterPicture *)v0->p)[t_2].f6;
t_1 = (!t_3);
}
if (!t_1) break;
v2 = (v2 + 1);
}


return v2;
}
static inline uint8_t f_wait_water_budget(tn_arr * v0, int32_t v1, uint64_t v2, S_water_budget_WaterPicture v3) {
S_water_budget_WaterPicture v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint64_t t_1 = v3.f0;
uint8_t t_2 = (t_1 == UINT64_C(0));
if (!t_2) {
uint64_t t_3 = v3.f0;
t_2 = (t_3 <= v2);
}
if (t_2) {
return 0;
}
if ((v1 >= 64)) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092205, t_4, v0->len);
S_water_budget_WaterPicture t_5 = ((S_water_budget_WaterPicture *)v0->p)[t_4];
v4 = t_5;
v4.f6 = 0;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092207, t_6, v0->len);
((S_water_budget_WaterPicture *)v0->p)[t_6] = v4;
}
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17163092209, t_7, v0->len);
((S_water_budget_WaterPicture *)v0->p)[t_7] = v3;
return 1;
}
static inline uint8_t f_told_water_budget(tn_arr * v0, int32_t v1, uint64_t v2, double v3) {
int32_t v4;
S_water_budget_WaterPicture v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_1, l_2), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_1; v4++) {
int64_t t_3 = (int64_t)v4;
uint64_t t_4 = ((S_water_budget_WaterPicture *)d_2)[t_3].f0;
if ((t_4 != v2)) {
continue;
}
int64_t t_5 = (int64_t)v4;
uint8_t t_6 = ((S_water_budget_WaterPicture *)d_2)[t_5].f6;
if ((!t_6)) {
return 0;
}
S_water_budget_WaterPicture t_7 = ((S_water_budget_WaterPicture *)d_2)[(int64_t)v4];
v5 = t_7;
v5.f3 = v3;
v5.f6 = 0;
int64_t t_8 = (int64_t)v4;
((S_water_budget_WaterPicture *)d_2)[t_8] = v5;
return 1;
}
} else {
for (v4 = 0; v4 < t_1; v4++) {
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_2, 0)) tn_panic(1, 17163092215, t_9, l_2);
uint64_t t_10 = ((S_water_budget_WaterPicture *)d_2)[t_9].f0;
if ((t_10 != v2)) {
continue;
}
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_2, 0)) tn_panic(1, 17163092216, t_11, l_2);
uint8_t t_12 = ((S_water_budget_WaterPicture *)d_2)[t_11].f6;
if ((!t_12)) {
return 0;
}
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_2, 0)) tn_panic(1, 17163092217, t_13, l_2);
S_water_budget_WaterPicture t_14 = ((S_water_budget_WaterPicture *)d_2)[t_13];
v5 = t_14;
v5.f3 = v3;
v5.f6 = 0;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_2, 0)) tn_panic(1, 17163092220, t_15, l_2);
((S_water_budget_WaterPicture *)d_2)[t_15] = v5;
return 1;
}

}

return 0;
}
static inline int32_t f_mode_water_looks(tn_str * v0) {
int32_t t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_2)));
if (!t_3) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 97,117,116,111,0 } };
t_3 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_4)));
}
uint8_t t_5 = t_3;
switch (t_5) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_6;
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 49,0 } };
uint8_t t_8 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_7)));
if (!t_8) {
static const struct { int32_t len; char d[3]; } s_9 = { 2, { 111,110,0 } };
t_8 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_9)));
}
uint8_t t_10 = t_8;
switch (t_10) {
case INT64_C(1):
{
t_6 = 1;
break;
}
default: {
int32_t t_11;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 48,0 } };
uint8_t t_13 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_12)));
if (!t_13) {
static const struct { int32_t len; char d[4]; } s_14 = { 3, { 111,102,102,0 } };
t_13 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_14)));
}
uint8_t t_15 = t_13;
switch (t_15) {
case INT64_C(1):
{
t_11 = 2;
break;
}
default: {
t_11 = 3;
break;
}
}
t_6 = t_11;
break;
}
}
t_1 = t_6;
break;
}
}
return t_1;
}
static inline tn_arr * f_mode_names_water_looks(void) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 97,117,116,111,0 } };
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 102,111,114,99,101,45,111,110,0 } };
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 102,111,114,99,101,45,111,102,102,0 } };
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 105,110,118,97,108,105,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(4, 8, 17179869198);
#else
tn_arr * t_5 = tn_arr_new(4, 4, 17179869198);
#endif
((tn_str * *)t_5->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_5->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_5->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_5->p)[3] = ((tn_str *)&s_4);
return t_5;
}
static inline tn_arr * f_why_names_water_looks(void) {
static const struct { int32_t len; char d[20]; } s_1 = { 19, { 117,110,115,117,112,112,111,114,116,101,100,45,98,97,99,107,101,110,100,0 } };
static const struct { int32_t len; char d[18]; } s_2 = { 17, { 100,105,97,103,110,111,115,116,105,99,45,115,104,97,100,101,114,0 } };
static const struct { int32_t len; char d[11]; } s_3 = { 10, { 102,111,114,99,101,100,45,111,102,102,0 } };
static const struct { int32_t len; char d[17]; } s_4 = { 16, { 105,110,118,97,108,105,100,45,111,118,101,114,114,105,100,101,0 } };
static const struct { int32_t len; char d[18]; } s_5 = { 17, { 102,117,108,108,45,113,117,97,108,105,116,121,45,116,105,101,114,0 } };
static const struct { int32_t len; char d[27]; } s_6 = { 26, { 97,119,97,105,116,105,110,103,45,110,97,116,105,118,101,45,97,99,99,101,112,116,97,110,99,101,0 } };
static const struct { int32_t len; char d[14]; } s_7 = { 13, { 97,117,116,111,45,97,99,99,101,112,116,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 102,111,114,99,101,100,45,111,110,0 } };
static const struct { int32_t len; char d[29]; } s_9 = { 28, { 97,119,97,105,116,105,110,103,45,99,111,109,98,105,110,101,100,45,97,99,99,101,112,116,97,110,99,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_10 = tn_arr_new(9, 8, 17179869211);
#else
tn_arr * t_10 = tn_arr_new(9, 4, 17179869211);
#endif
((tn_str * *)t_10->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_10->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_10->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_10->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_10->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_10->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_10->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_10->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_10->p)[8] = ((tn_str *)&s_9);
return t_10;
}
static inline tn_arr * f__proven_water_looks(int32_t v0) {
tn_arr * v1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 17179869219);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 17179869219);
#endif
v1 = t_1;
return v1;
}
static inline uint8_t f_proven_water_looks(int32_t v0, tn_str * v1) {
tn_str * v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)!tn_streq(v1, ((tn_str *)&s_2)));
if (t_3) {
tn_arr * t_4 = f__proven_water_looks(v0);
tn_arr *x_5 = t_4;
int64_t n_5 = x_5->len;
tn_str * *p_5 = x_5->p;
uint8_t t_5 = 0;
struct c_mesh_reduce_969 c_mesh_reduce_969 = { p_5, 0, v1 };
if (tn_par(w_mesh_reduce_869, &c_mesh_reduce_969, sizeof c_mesh_reduce_969, n_5, 22, 1)) {
t_5 = tn_par_any();
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v2 = p_5[i_5];
if (((uint8_t)tn_streq(v2, v1))) { t_5 = 1; break; }
}
}
t_3 = t_5;
}
uint8_t t_6 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_why_water_looks(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3, uint8_t v4) {
if ((!v1)) {
return 0;
}
if (v2) {
return 1;
}
if ((v0 == 2)) {
return 2;
}
if ((v0 == 1)) {
return 7;
}
if ((v0 != 0)) {
return 3;
}
int32_t t_1;
uint8_t t_2 = (!v3);
switch (t_2) {
case INT64_C(1):
{
t_1 = 4;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = v4;
switch (t_4) {
case INT64_C(1):
{
t_3 = 6;
break;
}
default: {
t_3 = 5;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int32_t f_waits(int32_t v0, int32_t v1, uint8_t v2) {
int32_t t_1;
uint8_t t_2 = v2;
if (!t_2) {
uint8_t t_3 = (v0 == 1);
if (t_3) {
t_3 = (v1 == 1);
}
t_2 = t_3;
}
uint8_t t_4 = t_2;
switch (t_4) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v1 == 1);
switch (t_6) {
case INT64_C(1):
{
t_5 = 1;
break;
}
default: {
t_5 = 2;
break;
}
}
t_1 = t_5;
break;
}
}
return t_1;
}
static inline uint8_t f_lite(S_water_looks_WaterDraw v0) {
uint8_t t_1 = v0.f0;
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = v0.f1;
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = v0.f2;
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = v0.f3;
t_6 = t_7;
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = v0.f4;
t_8 = t_9;
}
uint8_t t_10 = t_8;
if (!t_10) {
float t_11 = v0.f5;
t_10 = (!(t_11 <= (0.001f)));
}
if (t_10) {
return 0;
}
float t_12 = v0.f8;
uint8_t t_13 = (!(t_12 > (0.001f)));
if (!t_13) {
float t_14 = v0.f6;
float t_15 = v0.f7;
t_13 = ((f_hypotf_math(t_14, t_15)) <= (0.009f));
}
return t_13;
}
static inline int32_t f_to_front_water_looks(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1 = v0->len;
v2 = (t_1 / 4);
v3 = 0;
int32_t t_2 = v2;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
{
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_5 = (((int64_t)4 * (int64_t)v4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 17179869254, t_5, l_3);
float t_6 = ((float *)d_3)[t_5];
if ((!((uint8_t)tn_lt_f32((0.0f), t_6)))) {
continue;
}
if ((v3 != v4)) {
int64_t t_7 = 4;
int64_t t_8 = v3;
int64_t t_9 = t_7 * t_8;
int64_t t_10 = INT64_C(0) + t_9;
int64_t t_11 = 4;
int64_t t_12 = v4;
int64_t t_13 = t_11 * t_12;
int64_t t_14 = INT64_C(0) + t_13;
int64_t t_15 = 4;
int64_t t_16 = v3;
int64_t t_17 = t_15 * t_16;
int64_t t_18 = INT64_C(0) + t_17;
int64_t t_19 = 4;
int64_t t_20 = v4;
int64_t t_21 = t_19 * t_20;
int64_t t_22 = INT64_C(0) + t_21;
if (__builtin_expect_with_probability(__builtin_expect(t_9 == (int32_t)t_9 && tn_fits_int(t_10, 0, 4) && tn_fits(t_10, 0, 4, l_3) && tn_fits(t_14, 0, 4, l_3) && t_17 == (int32_t)t_17 && tn_fits_int(t_18, 0, 4) && tn_fits(t_18, 0, 4, l_4) && tn_fits(t_22, 0, 4, l_4), 1), 1, 1.0)) {
for (v5 = 0; v5 < 4; v5++) {
int64_t t_23 = (((int64_t)4 * (int64_t)v3) + (int64_t)v5);
float t_24 = ((float *)d_3)[(((int64_t)4 * (int64_t)v4) + (int64_t)v5)];
((float *)d_3)[t_23] = t_24;
int64_t t_25 = (((int64_t)4 * (int64_t)v3) + (int64_t)v5);
float t_26 = ((float *)d_4)[(((int64_t)4 * (int64_t)v4) + (int64_t)v5)];
((float *)d_4)[t_25] = t_26;
}
} else {
for (v5 = 0; v5 < 4; v5++) {
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(4, v3, &t_27), 0)) tn_panic(217, 17179869257, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v5, &t_28), 0)) tn_panic(217, 17179869257, 0, 0);
int64_t t_29 = (int64_t)t_28;
int64_t t_30 = (((int64_t)4 * (int64_t)v4) + (int64_t)v5);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_3, 0)) tn_panic(1, 17179869257, t_30, l_3);
float t_31 = ((float *)d_3)[t_30];
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_3, 0)) tn_panic(1, 17179869257, t_29, l_3);
((float *)d_3)[t_29] = t_31;
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(4, v3, &t_32), 0)) tn_panic(217, 17179869258, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, v5, &t_33), 0)) tn_panic(217, 17179869258, 0, 0);
int64_t t_34 = (int64_t)t_33;
int64_t t_35 = (((int64_t)4 * (int64_t)v4) + (int64_t)v5);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_4, 0)) tn_panic(1, 17179869258, t_35, l_4);
float t_36 = ((float *)d_4)[t_35];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_4, 0)) tn_panic(1, 17179869258, t_34, l_4);
((float *)d_4)[t_34] = t_36;
}

}

}
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_37), 0)) tn_panic(217, 17179869261, 0, 0);
v3 = t_37;
}

}

int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(4, v3, &t_38), 0)) tn_panic(217, 17179869263, 0, 0);
int32_t t_39 = (4 * v2);
int64_t l_40 = v0->len; void *d_40 = (void *)v0->p;
int64_t l_41 = v1->len; void *d_41 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_38, t_39, l_40) && tn_fits(INT64_C(0), t_38, t_39, l_41), 1), 1, 1.0)) {
for (v6 = t_38; v6 < t_39; v6++) {
int64_t t_42 = (int64_t)v6;
((float *)d_40)[t_42] = (0.0f);
int64_t t_43 = (int64_t)v6;
((float *)d_41)[t_43] = (0.0f);
}
} else {
for (v6 = t_38; v6 < t_39; v6++) {
int64_t t_44 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_40, 0)) tn_panic(1, 17179869264, t_44, l_40);
((float *)d_40)[t_44] = (0.0f);
int64_t t_45 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_41, 0)) tn_panic(1, 17179869265, t_45, l_41);
((float *)d_41)[t_45] = (0.0f);
}

}

return v3;
}
static inline uint8_t f_follows_water_looks(int64_t v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
uint8_t t_1 = (v1 != INT64_C(0));
if (t_1) {
t_1 = (v3 != INT64_C(0));
}
uint8_t t_2 = t_1;
if (t_2) {
int64_t t_3 = INT64_C(3);
t_2 = ((v0 % t_3) == INT64_C(0));
}
uint8_t t_4 = t_2;
if (t_4) {
int64_t t_5 = INT64_C(3);
t_4 = ((v1 % t_5) == INT64_C(0));
}
uint8_t t_6 = t_4;
if (t_6) {
int64_t t_7 = INT64_C(3);
t_6 = ((v2 % t_7) == INT64_C(0));
}
uint8_t t_8 = t_6;
if (t_8) {
int64_t t_9 = INT64_C(3);
t_8 = ((v3 % t_9) == INT64_C(0));
}
uint8_t t_10 = t_8;
if (t_10) {
t_10 = (v0 <= v4);
}
uint8_t t_11 = t_10;
if (t_11) {
t_11 = (v1 <= (v4 - v0));
}
uint8_t t_12 = t_11;
if (t_12) {
t_12 = (v2 == (v0 + v1));
}
uint8_t t_13 = t_12;
if (t_13) {
t_13 = (v3 <= (v4 - v2));
}
return t_13;
}
static inline uint8_t f__finite_water_looks(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f_same_plane(float v0, float v1, float v2) {
uint8_t t_1 = f__finite_water_looks(v0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f__finite_water_looks(v1);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
uint8_t t_5 = f__finite_water_looks(v2);
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (t_6) {
t_6 = (v2 >= (0.0f));
}
uint8_t t_7 = t_6;
if (t_7) {
float t_8 = (v0 - v1);
float t_9 = fabsf(t_8);
t_7 = (t_9 <= v2);
}
return t_7;
}
static inline uint8_t f__no_box_water_looks(tn_arr * v0) {
int32_t v1;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 6, l_1), 1), 1, 1.0)) {
for (v1 = 0; v1 < 6; v1++) {
int64_t t_2 = (int64_t)v1;
((float *)d_1)[t_2] = (0.0f);
}
} else {
for (v1 = 0; v1 < 6; v1++) {
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)l_1, 0)) tn_panic(1, 17179869279, t_3, l_1);
((float *)d_1)[t_3] = (0.0f);
}

}

return 0;
}
static inline uint8_t f_box_water_looks(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, tn_arr * v4) {
int32_t v5;
int64_t v6;
S_water_sheet_SheetPoint v7;
uint8_t t_1 = (v3 == INT64_C(0));
if (!t_1) {
int32_t t_2 = v1->len;
t_1 = (v2 > ((int64_t)t_2));
}
uint8_t t_3 = t_1;
if (!t_3) {
int32_t t_4 = v1->len;
t_3 = (v3 > (((int64_t)t_4) - v2));
}
if (t_3) {
uint8_t t_5 = f__no_box_water_looks(v4);
return t_5;
}
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 17179869286, v2, 4);
int64_t t_6 = (v2 + v3);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 17179869286, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->p;
int64_t l_10 = v4->len; void *d_10 = (void *)v4->p;
int32_t t_11 = ((int32_t)v2);
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_11, t_7, l_8), 1), 1, 1.0)) {
for (v5 = t_11; v5 < t_7; v5++) {
int64_t t_12 = ((uint32_t *)d_8)[(int64_t)v5];
v6 = t_12;
int32_t t_13 = v0->len;
if ((v6 >= ((int64_t)t_13))) {
uint8_t t_14 = f__no_box_water_looks(v4);
return t_14;
}
int64_t t_15 = (int64_t)((int32_t)v6);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_9, 0)) tn_panic(1, 17179869289, t_15, l_9);
S_water_sheet_SheetPoint t_16 = ((S_water_sheet_SheetPoint *)d_9)[t_15];
v7 = t_16;
float t_17 = v7.f0;
uint8_t t_18 = f__finite_water_looks(t_17);
uint8_t t_19 = (!t_18);
if (!t_19) {
float t_20 = v7.f1;
uint8_t t_21 = f__finite_water_looks(t_20);
t_19 = (!t_21);
}
uint8_t t_22 = t_19;
if (!t_22) {
float t_23 = v7.f2;
uint8_t t_24 = f__finite_water_looks(t_23);
t_22 = (!t_24);
}
if (t_22) {
uint8_t t_25 = f__no_box_water_looks(v4);
return t_25;
}
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 17179869291, v2, 4);
if ((v5 == ((int32_t)v2))) {
int64_t t_26 = (int64_t)0;
float t_27 = v7.f0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869292, t_26, l_10);
((float *)d_10)[t_26] = t_27;
int64_t t_28 = (int64_t)1;
float t_29 = v7.f1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869293, t_28, l_10);
((float *)d_10)[t_28] = t_29;
int64_t t_30 = (int64_t)2;
float t_31 = v7.f2;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869294, t_30, l_10);
((float *)d_10)[t_30] = t_31;
int64_t t_32 = (int64_t)3;
float t_33 = v7.f0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869295, t_32, l_10);
((float *)d_10)[t_32] = t_33;
int64_t t_34 = (int64_t)4;
float t_35 = v7.f1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869296, t_34, l_10);
((float *)d_10)[t_34] = t_35;
int64_t t_36 = (int64_t)5;
float t_37 = v7.f2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869297, t_36, l_10);
((float *)d_10)[t_36] = t_37;
continue;
}
float t_38 = v7.f0;
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869300, t_39, l_10);
float t_40 = ((float *)d_10)[t_39];
if ((t_38 <= t_40)) {
int64_t t_41 = (int64_t)0;
float t_42 = v7.f0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869300, t_41, l_10);
((float *)d_10)[t_41] = t_42;
}
float t_43 = v7.f1;
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869301, t_44, l_10);
float t_45 = ((float *)d_10)[t_44];
if ((t_43 <= t_45)) {
int64_t t_46 = (int64_t)1;
float t_47 = v7.f1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869301, t_46, l_10);
((float *)d_10)[t_46] = t_47;
}
float t_48 = v7.f2;
int64_t t_49 = (int64_t)2;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869302, t_49, l_10);
float t_50 = ((float *)d_10)[t_49];
if ((t_48 <= t_50)) {
int64_t t_51 = (int64_t)2;
float t_52 = v7.f2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869302, t_51, l_10);
((float *)d_10)[t_51] = t_52;
}
int64_t t_53 = (int64_t)3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869303, t_53, l_10);
float t_54 = ((float *)d_10)[t_53];
float t_55 = v7.f0;
if ((t_54 <= t_55)) {
int64_t t_56 = (int64_t)3;
float t_57 = v7.f0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869303, t_56, l_10);
((float *)d_10)[t_56] = t_57;
}
int64_t t_58 = (int64_t)4;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869304, t_58, l_10);
float t_59 = ((float *)d_10)[t_58];
float t_60 = v7.f1;
if ((t_59 <= t_60)) {
int64_t t_61 = (int64_t)4;
float t_62 = v7.f1;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869304, t_61, l_10);
((float *)d_10)[t_61] = t_62;
}
int64_t t_63 = (int64_t)5;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869305, t_63, l_10);
float t_64 = ((float *)d_10)[t_63];
float t_65 = v7.f2;
if ((t_64 <= t_65)) {
int64_t t_66 = (int64_t)5;
float t_67 = v7.f2;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869305, t_66, l_10);
((float *)d_10)[t_66] = t_67;
}
}
} else {
for (v5 = t_11; v5 < t_7; v5++) {
int64_t t_68 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_8, 0)) tn_panic(1, 17179869287, t_68, l_8);
int64_t t_69 = ((uint32_t *)d_8)[t_68];
v6 = t_69;
int32_t t_70 = v0->len;
if ((v6 >= ((int64_t)t_70))) {
uint8_t t_71 = f__no_box_water_looks(v4);
return t_71;
}
int64_t t_72 = (int64_t)((int32_t)v6);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_9, 0)) tn_panic(1, 17179869289, t_72, l_9);
S_water_sheet_SheetPoint t_73 = ((S_water_sheet_SheetPoint *)d_9)[t_72];
v7 = t_73;
float t_74 = v7.f0;
uint8_t t_75 = f__finite_water_looks(t_74);
uint8_t t_76 = (!t_75);
if (!t_76) {
float t_77 = v7.f1;
uint8_t t_78 = f__finite_water_looks(t_77);
t_76 = (!t_78);
}
uint8_t t_79 = t_76;
if (!t_79) {
float t_80 = v7.f2;
uint8_t t_81 = f__finite_water_looks(t_80);
t_79 = (!t_81);
}
if (t_79) {
uint8_t t_82 = f__no_box_water_looks(v4);
return t_82;
}
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 17179869291, v2, 4);
if ((v5 == ((int32_t)v2))) {
int64_t t_83 = (int64_t)0;
float t_84 = v7.f0;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869292, t_83, l_10);
((float *)d_10)[t_83] = t_84;
int64_t t_85 = (int64_t)1;
float t_86 = v7.f1;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869293, t_85, l_10);
((float *)d_10)[t_85] = t_86;
int64_t t_87 = (int64_t)2;
float t_88 = v7.f2;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869294, t_87, l_10);
((float *)d_10)[t_87] = t_88;
int64_t t_89 = (int64_t)3;
float t_90 = v7.f0;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869295, t_89, l_10);
((float *)d_10)[t_89] = t_90;
int64_t t_91 = (int64_t)4;
float t_92 = v7.f1;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869296, t_91, l_10);
((float *)d_10)[t_91] = t_92;
int64_t t_93 = (int64_t)5;
float t_94 = v7.f2;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869297, t_93, l_10);
((float *)d_10)[t_93] = t_94;
continue;
}
float t_95 = v7.f0;
int64_t t_96 = (int64_t)0;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869300, t_96, l_10);
float t_97 = ((float *)d_10)[t_96];
if ((t_95 <= t_97)) {
int64_t t_98 = (int64_t)0;
float t_99 = v7.f0;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869300, t_98, l_10);
((float *)d_10)[t_98] = t_99;
}
float t_100 = v7.f1;
int64_t t_101 = (int64_t)1;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869301, t_101, l_10);
float t_102 = ((float *)d_10)[t_101];
if ((t_100 <= t_102)) {
int64_t t_103 = (int64_t)1;
float t_104 = v7.f1;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869301, t_103, l_10);
((float *)d_10)[t_103] = t_104;
}
float t_105 = v7.f2;
int64_t t_106 = (int64_t)2;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869302, t_106, l_10);
float t_107 = ((float *)d_10)[t_106];
if ((t_105 <= t_107)) {
int64_t t_108 = (int64_t)2;
float t_109 = v7.f2;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869302, t_108, l_10);
((float *)d_10)[t_108] = t_109;
}
int64_t t_110 = (int64_t)3;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869303, t_110, l_10);
float t_111 = ((float *)d_10)[t_110];
float t_112 = v7.f0;
if ((t_111 <= t_112)) {
int64_t t_113 = (int64_t)3;
float t_114 = v7.f0;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869303, t_113, l_10);
((float *)d_10)[t_113] = t_114;
}
int64_t t_115 = (int64_t)4;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869304, t_115, l_10);
float t_116 = ((float *)d_10)[t_115];
float t_117 = v7.f1;
if ((t_116 <= t_117)) {
int64_t t_118 = (int64_t)4;
float t_119 = v7.f1;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869304, t_118, l_10);
((float *)d_10)[t_118] = t_119;
}
int64_t t_120 = (int64_t)5;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869305, t_120, l_10);
float t_121 = ((float *)d_10)[t_120];
float t_122 = v7.f2;
if ((t_121 <= t_122)) {
int64_t t_123 = (int64_t)5;
float t_124 = v7.f2;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)l_10, 0)) tn_panic(1, 17179869305, t_123, l_10);
((float *)d_10)[t_123] = t_124;
}
}

}

return 1;
}
static inline float f_nextafterf_water_looks(float v0, float v1) { return x_nextafterf(v0, v1); }
static inline uint8_t f_box_seen_water_looks(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3) {
int32_t v4;
int32_t v5;
float v6;
int32_t v7;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
{
for (v4 = 0; v4 < 4; v4++) {
int64_t t_2 = 4;
int64_t t_3 = v4;
int64_t t_4 = t_2 * t_3;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_5, 0, 4, l_1), 1), 1, 1.0)) {
for (v5 = 0; v5 < 4; v5++) {
float t_6 = ((float *)d_1)[(((int64_t)4 * (int64_t)v4) + (int64_t)v5)];
v6 = t_6;
uint8_t t_7 = f__finite_water_looks(v6);
if ((!t_7)) {
return 1;
}
uint8_t t_8 = (v4 != 3);
if (!t_8) {
t_8 = (v5 == 3);
}
uint8_t t_9 = t_8;
if (t_9) {
float t_10;
uint8_t t_11 = (v5 == v4);
switch (t_11) {
case INT64_C(1):
{
t_10 = (1.0f);
break;
}
default: {
t_10 = (0.0f);
break;
}
}
t_9 = (v6 != t_10);
}
if (t_9) {
return 1;
}
}
} else {
for (v5 = 0; v5 < 4; v5++) {
int64_t t_12 = (((int64_t)4 * (int64_t)v4) + (int64_t)v5);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 17179869317, t_12, l_1);
float t_13 = ((float *)d_1)[t_12];
v6 = t_13;
uint8_t t_14 = f__finite_water_looks(v6);
if ((!t_14)) {
return 1;
}
uint8_t t_15 = (v4 != 3);
if (!t_15) {
t_15 = (v5 == 3);
}
uint8_t t_16 = t_15;
if (t_16) {
float t_17;
uint8_t t_18 = (v5 == v4);
switch (t_18) {
case INT64_C(1):
{
t_17 = (1.0f);
break;
}
default: {
t_17 = (0.0f);
break;
}
}
t_16 = (v6 != t_17);
}
if (t_16) {
return 1;
}
}

}

}

}

int64_t l_19 = v0->len; void *d_19 = (void *)v0->p;
int64_t l_20 = v1->len; void *d_20 = (void *)v1->p;
int64_t t_21 = 12;
int64_t t_22 = INT64_C(0) + t_21;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_19) && tn_fits(t_22, 0, 3, l_20), 1), 1, 1.0)) {
for (v7 = 0; v7 < 3; v7++) {
float t_23 = ((float *)d_19)[(int64_t)v7];
uint8_t t_24 = f__finite_water_looks(t_23);
uint8_t t_25 = (!t_24);
if (!t_25) {
int64_t t_26 = ((int64_t)3 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869323, t_26, l_19);
float t_27 = ((float *)d_19)[t_26];
uint8_t t_28 = f__finite_water_looks(t_27);
t_25 = (!t_28);
}
uint8_t t_29 = t_25;
if (!t_29) {
float t_30 = ((float *)d_19)[(int64_t)v7];
int64_t t_31 = ((int64_t)3 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869323, t_31, l_19);
float t_32 = ((float *)d_19)[t_31];
t_29 = ((uint8_t)tn_lt_f32(t_32, t_30));
}
if (t_29) {
return 1;
}
float t_33 = ((float *)d_19)[(int64_t)v7];
float t_34 = ((float *)d_20)[((int64_t)12 + (int64_t)v7)];
uint8_t t_35 = f__finite_water_looks((t_33 + t_34));
uint8_t t_36 = (!t_35);
if (!t_36) {
int64_t t_37 = ((int64_t)3 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869324, t_37, l_19);
float t_38 = ((float *)d_19)[t_37];
int64_t t_39 = ((int64_t)12 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_20, 0)) tn_panic(1, 17179869324, t_39, l_20);
float t_40 = ((float *)d_20)[t_39];
uint8_t t_41 = f__finite_water_looks((t_38 + t_40));
t_36 = (!t_41);
}
if (t_36) {
return 1;
}
}
} else {
for (v7 = 0; v7 < 3; v7++) {
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869323, t_42, l_19);
float t_43 = ((float *)d_19)[t_42];
uint8_t t_44 = f__finite_water_looks(t_43);
uint8_t t_45 = (!t_44);
if (!t_45) {
int64_t t_46 = ((int64_t)3 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869323, t_46, l_19);
float t_47 = ((float *)d_19)[t_46];
uint8_t t_48 = f__finite_water_looks(t_47);
t_45 = (!t_48);
}
uint8_t t_49 = t_45;
if (!t_49) {
int64_t t_50 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869323, t_50, l_19);
float t_51 = ((float *)d_19)[t_50];
int64_t t_52 = ((int64_t)3 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869323, t_52, l_19);
float t_53 = ((float *)d_19)[t_52];
t_49 = ((uint8_t)tn_lt_f32(t_53, t_51));
}
if (t_49) {
return 1;
}
int64_t t_54 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869324, t_54, l_19);
float t_55 = ((float *)d_19)[t_54];
int64_t t_56 = ((int64_t)12 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_20, 0)) tn_panic(1, 17179869324, t_56, l_20);
float t_57 = ((float *)d_20)[t_56];
uint8_t t_58 = f__finite_water_looks((t_55 + t_57));
uint8_t t_59 = (!t_58);
if (!t_59) {
int64_t t_60 = ((int64_t)3 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_19, 0)) tn_panic(1, 17179869324, t_60, l_19);
float t_61 = ((float *)d_19)[t_60];
int64_t t_62 = ((int64_t)12 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_20, 0)) tn_panic(1, 17179869324, t_62, l_20);
float t_63 = ((float *)d_20)[t_62];
uint8_t t_64 = f__finite_water_looks((t_61 + t_63));
t_59 = (!t_64);
}
if (t_59) {
return 1;
}
}

}

double t_65 = f__low_water_looks(v0, v1, 0);
double t_66 = f__low_water_looks(v0, v1, 1);
double t_67 = f__low_water_looks(v0, v1, 2);
double t_68 = f__high_water_looks(v0, v1, 0);
double t_69 = f__high_water_looks(v0, v1, 1);
double t_70 = f__high_water_looks(v0, v1, 2);
uint8_t t_71 = f_box_seen_ground_rings(t_65, t_66, t_67, t_68, t_69, t_70, v2, v3);
return t_71;
}
static inline double f__low_water_looks(tn_arr * v0, tn_arr * v1, int32_t v2) {
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17179869328, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(12, v2, &t_3), 0)) tn_panic(217, 17179869328, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 17179869328, t_4, v1->len);
float t_5 = ((float *)v1->p)[t_4];
float t_6 = f_nextafterf_water_looks((t_2 + t_5), (- ((float)INFINITY)));
return ((double)t_6);
}
static inline double f__high_water_looks(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(3, v2, &t_1), 0)) tn_panic(217, 17179869329, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 17179869329, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(12, v2, &t_4), 0)) tn_panic(217, 17179869329, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 17179869329, t_5, v1->len);
float t_6 = ((float *)v1->p)[t_5];
float t_7 = f_nextafterf_water_looks((t_3 + t_6), ((float)INFINITY));
return ((double)t_7);
}
static inline uint8_t f_within_water_scene(tn_arr * v0, double v1, double v2, double v3) {
double v4;
double v5;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646455, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
double t_3 = tn_max_f64((t_2 - v1), (0.0));
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646455, t_4, v0->len);
double t_5 = ((double *)v0->p)[t_4];
double t_6 = tn_max_f64(t_3, (v1 - t_5));
v4 = t_6;
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646456, t_7, v0->len);
double t_8 = ((double *)v0->p)[t_7];
double t_9 = tn_max_f64((t_8 - v2), (0.0));
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646456, t_10, v0->len);
double t_11 = ((double *)v0->p)[t_10];
double t_12 = tn_max_f64(t_9, (v2 - t_11));
v5 = t_12;
return (((v4 * v4) + (v5 * v5)) <= (v3 * v3));
}
static inline int32_t f_detail_water_scene(double v0, double v1, double v2, double v3, int32_t v4, float v5) {
double v6;
double v7;
double v8;
double v9;
double t_1;
uint8_t t_2 = (v0 <= (24.0));
if (!t_2) {
t_2 = (!((v5 - v5) == (0.0f)));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = (1.0);
break;
}
default: {
float t_4 = tn_max_f32(v5, (0.55f));
float t_5 = tn_min_f32(t_4, (1.0f));
t_1 = ((double)t_5);
break;
}
}
v6 = t_1;
v7 = (v3 * v6);
v8 = (v1 * v6);
v9 = (v2 * v6);
if ((v4 == 0)) {
int32_t t_6;
uint8_t t_7 = (v0 <= (v8 + v7));
switch (t_7) {
case INT64_C(1):
{
t_6 = 0;
break;
}
default: {
int32_t t_8;
uint8_t t_9 = ((uint8_t)tn_lt_f64((v9 + v7), v0));
switch (t_9) {
case INT64_C(1):
{
t_8 = 2;
break;
}
default: {
t_8 = 1;
break;
}
}
t_6 = t_8;
break;
}
}
return t_6;
}
if ((v4 == 2)) {
int32_t t_10;
uint8_t t_11 = (v0 >= (v9 - v7));
switch (t_11) {
case INT64_C(1):
{
t_10 = 2;
break;
}
default: {
int32_t t_12;
uint8_t t_13 = ((uint8_t)tn_lt_f64(v0, (v8 - v7)));
switch (t_13) {
case INT64_C(1):
{
t_12 = 0;
break;
}
default: {
t_12 = 1;
break;
}
}
t_10 = t_12;
break;
}
}
return t_10;
}
if ((v4 == 1)) {
int32_t t_14;
uint8_t t_15 = ((uint8_t)tn_lt_f64(v0, (v8 - v7)));
switch (t_15) {
case INT64_C(1):
{
t_14 = 0;
break;
}
default: {
int32_t t_16;
uint8_t t_17 = ((uint8_t)tn_lt_f64((v9 + v7), v0));
switch (t_17) {
case INT64_C(1):
{
t_16 = 2;
break;
}
default: {
t_16 = 1;
break;
}
}
t_14 = t_16;
break;
}
}
return t_14;
}
int32_t t_18;
uint8_t t_19 = ((uint8_t)tn_lt_f64(v9, v0));
switch (t_19) {
case INT64_C(1):
{
t_18 = 2;
break;
}
default: {
int32_t t_20;
uint8_t t_21 = ((uint8_t)tn_lt_f64(v8, v0));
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
t_18 = t_20;
break;
}
}
return t_18;
}
static inline double f_anchor(double v0, double v1) {
double t_1;
uint8_t t_2 = ((v0 - v0) == (0.0));
if (t_2) {
t_2 = ((v1 - v1) == (0.0));
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = ((uint8_t)tn_lt_f64((0.0), v1));
}
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
double t_5 = floor((v0 / v1));
t_1 = (t_5 * v1);
break;
}
default: {
t_1 = ((double)NAN);
break;
}
}
return t_1;
}
static inline void f__whiten(tn_arr * v0, int32_t v1, int32_t v2, float v3) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 17196646555, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646555, t_2, v0->len);
float t_3 = ((S_water_sheet_FallPoint *)v0->p)[t_2].f6;
if (((uint8_t)tn_lt_f32(t_3, v3))) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_4), 0)) tn_panic(217, 17196646555, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646555, t_5, v0->len);
((S_water_sheet_FallPoint *)v0->p)[t_5].f6 = v3;
}
}
static void f_seam_water_scene(tn_arr * v0, int32_t v1, uint8_t v2) {
int32_t v3;
int32_t v4;
float v5;
float v6;
int32_t v7;
float v8;
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(8, v1, &t_2), 0)) tn_panic(217, 17196646560, 0, 0);
if ((t_1 < t_2)) {
return;
}
int32_t t_3;
uint8_t t_4 = v2;
switch (t_4) {
case INT64_C(1):
{
int32_t t_5 = v0->len;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(8, v1, &t_6), 0)) tn_panic(217, 17196646561, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 17196646561, 0, 0);
t_3 = t_7;
break;
}
default: {
t_3 = 0;
break;
}
}
v3 = t_3;
int32_t t_8 = v1;
{
for (v4 = 0; v4 < t_8; v4++) {
v5 = (((float)v4) / ((float)v1));
v6 = (((float)(v4 + 1)) / ((float)v1));
{
for (v7 = 0; v7 < 8; v7++) {
float t_9;
uint8_t t_10 = ((v7 & 2) == 0);
switch (t_10) {
case INT64_C(1):
{
t_9 = v5;
break;
}
default: {
t_9 = v6;
break;
}
}
v8 = t_9;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(8, v4, &t_11), 0)) tn_panic(217, 17196646567, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, t_11, &t_12), 0)) tn_panic(217, 17196646567, 0, 0);
float t_13;
uint8_t t_14 = v2;
switch (t_14) {
case INT64_C(1):
{
t_13 = v8;
break;
}
default: {
t_13 = ((1.0f) - v8);
break;
}
}
f__whiten(v0, t_12, v7, (t_13 * (0.9f)));
}

}

}

}

}
static inline float f__held_water_scene(float v0, float v1, float v2) {
float t_1;
uint8_t t_2 = ((v0 - v0) == (0.0f));
switch (t_2) {
case INT64_C(1):
{
float t_3 = tn_max_f32(v0, v1);
float t_4 = tn_min_f32(t_3, v2);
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
static inline S_water_scene_WaterWind f_sane_water_scene(S_water_scene_WaterWind v0) {
float t_1 = v0.f0;
float t_2 = f__held_water_scene(t_1, (-100.0f), (100.0f));
float t_3 = v0.f1;
float t_4 = f__held_water_scene(t_3, (-100.0f), (100.0f));
float t_5 = v0.f2;
float t_6 = f__held_water_scene(t_5, (0.0f), (1.0f));
float t_7 = v0.f3;
float t_8 = f__held_water_scene(t_7, (0.0f), (1.0f));
return ((S_water_scene_WaterWind){ .f0 = t_2, .f1 = t_4, .f2 = t_6, .f3 = t_8 });
}
static inline uint8_t f__known_water_scene(double v0) {
return ((v0 - v0) == (0.0));
}
static inline uint8_t f_good_gust(S_water_scene_WaterGust v0) {
double t_1 = v0.f0;
uint8_t t_2 = f__known_water_scene(t_1);
uint8_t t_3 = t_2;
if (t_3) {
double t_4 = v0.f1;
uint8_t t_5 = f__known_water_scene(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
double t_7 = v0.f2;
uint8_t t_8 = f__known_water_scene(t_7);
t_6 = t_8;
}
uint8_t t_9 = t_6;
if (t_9) {
double t_10 = v0.f2;
t_9 = ((uint8_t)tn_lt_f64((0.0), t_10));
}
uint8_t t_11 = t_9;
if (t_11) {
double t_12 = v0.f2;
t_11 = (t_12 <= (1000000.0));
}
uint8_t t_13 = t_11;
if (t_13) {
float t_14 = v0.f4;
t_13 = (t_14 >= (0.0f));
}
uint8_t t_15 = t_13;
if (t_15) {
float t_16 = v0.f4;
t_15 = (t_16 <= (1.0f));
}
return t_15;
}
static inline float f__toward_water_scene(float v0, double v1, float v2, float v3) {
return ((float)(((double)v0) + (((v1 * ((double)v2)) - ((double)v0)) * ((double)v3))));
}
static inline S_water_scene_WaterWind f_wind_water_scene(S_water_scene_WaterWind v0, tn_arr * v1, double v2, double v3) {
double v4;
double v5;
double v6;
double v7;
double v8;
S_water_scene_WaterGust v9;
double v10;
double v11;
double v12;
double v13;
double v14;
float v15;
float v16;
uint8_t t_1 = f__known_water_scene(v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__known_water_scene(v3);
t_2 = (!t_3);
}
if (t_2) {
return v0;
}
v4 = (0.0);
v5 = (0.0);
v6 = (0.0);
v7 = (0.0);
v8 = (0.0);
tn_arr * t_4 = v1;
int32_t t_5 = t_4->len;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) {
v9 = ((S_water_scene_WaterGust *)t_4->p)[it_4];
double t_6 = v9.f0;
double t_7 = v9.f2;
v10 = ((v2 - t_6) / t_7);
double t_8 = v9.f1;
double t_9 = v9.f2;
v11 = ((v3 - t_8) / t_9);
v12 = ((v10 * v10) + (v11 * v11));
if ((v12 >= (1.0))) {
continue;
}
double t_10 = sqrt(v12);
double t_11 = tn_max_f64(((1.0) - t_10), (0.0));
double t_12 = tn_min_f64(t_11, (1.0));
v13 = t_12;
float t_13 = v9.f4;
v14 = (((((double)t_13) * v13) * v13) * ((3.0) - ((2.0) * v13)));
if ((v14 <= (0.0))) {
continue;
}
v4 = (v4 + v14);
float t_14 = v9.f3.f0;
v5 = (v5 + (v14 * ((double)t_14)));
float t_15 = v9.f3.f1;
v6 = (v6 + (v14 * ((double)t_15)));
float t_16 = v9.f3.f2;
v7 = (v7 + (v14 * ((double)t_16)));
float t_17 = v9.f3.f3;
v8 = (v8 + (v14 * ((double)t_17)));
}


if ((v4 <= (0.0))) {
return v0;
}
double t_18 = tn_min_f64(v4, (1.0));
v15 = ((float)t_18);
v16 = ((float)((1.0) / v4));
float t_19 = v0.f0;
float t_20 = f__toward_water_scene(t_19, v5, v16, v15);
float t_21 = v0.f1;
float t_22 = f__toward_water_scene(t_21, v6, v16, v15);
float t_23 = v0.f2;
float t_24 = f__toward_water_scene(t_23, v7, v16, v15);
float t_25 = v0.f3;
float t_26 = f__toward_water_scene(t_25, v8, v16, v15);
S_water_scene_WaterWind t_27 = f_sane_water_scene(((S_water_scene_WaterWind){ .f0 = t_20, .f1 = t_22, .f2 = t_24, .f3 = t_26 }));
return t_27;
}
static inline float f_sunk(double v0) {
double t_1 = tn_max_f64(((0.5) + (v0 / (0.8))), (0.0));
double t_2 = tn_min_f64(t_1, (1.0));
return ((float)t_2);
}
static inline float f_light_water_scene(double v0, float v1) {
double t_1 = tn_max_f64(v0, (0.0));
double t_2 = tn_min_f64(t_1, (10000.0));
return ((float)(f_exp(((- t_2) * ((double)v1)))));
}
static inline uint64_t f_f32_bits_core(double v0) { return x_fdg_encoding_f32_bits(v0); }
static inline int64_t f_shader_u32(int64_t v0) {
return (v0 & INT64_C(4294967295));
}
static inline S_real_Fix f_root_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
if ((t_1 <= INT64_C(0))) {
return ((S_real_Fix){ .f0 = INT64_C(0) });
}
int64_t t_2 = v0.f0;
if ((t_2 < INT64_C(140737488355328))) {
int64_t t_3 = v0.f0;
uint64_t t_4 = f__square_root(((uint64_t)((uint64_t)((uint64_t)t_3) << (16 & 63))));
return ((S_real_Fix){ .f0 = ((int64_t)t_4) });
}
int64_t t_5 = v0.f0;
uint64_t t_6 = f__square_root(((uint64_t)t_5));
return ((S_real_Fix){ .f0 = ((int64_t)((uint64_t)((int64_t)t_6) << (8 & 63))) });
}
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1) {
return ((S_real_Fix){ .f0 = (v1 * INT64_C(65536)) });
}
static inline int64_t f_steps_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
return t_1;
}
static inline S_real_Fix f_minus_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
return ((S_real_Fix){ .f0 = (- t_1) });
}
static inline S_real_Fix f_from_steps_real(S_real_Fix v0, int64_t v1) {
return ((S_real_Fix){ .f0 = v1 });
}
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int64_t t_1;
uint8_t t_2 = (v2 < INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = (- v1);
break;
}
default: {
t_1 = v1;
break;
}
}
v3 = (t_1 * INT64_C(65536));
int64_t t_3 = v2 < 0 ? -v2 : v2;
v4 = t_3;
int64_t t_4;
uint8_t t_5 = (v3 >= INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = INT64_C(2);
int64_t t_7 = (v3 + (v4 / t_6));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403545, 0, 0);
if (__builtin_expect(v4 == -1 && t_7 == INT64_MIN, 0)) tn_panic(3, 124000403545, 0, 0);
t_4 = (t_7 / v4);
break;
}
default: {
int64_t t_8 = INT64_C(2);
int64_t t_9 = ((- v3) + (v4 / t_8));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403545, 0, 0);
if (__builtin_expect(v4 == -1 && t_9 == INT64_MIN, 0)) tn_panic(3, 124000403545, 0, 0);
t_4 = (- (t_9 / v4));
break;
}
}
return ((S_real_Fix){ .f0 = t_4 });
}
static inline double f_float_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
return (((double)t_1) / (65536.0));
}
static inline S_real_Float f_root_real_n(S_real_Float v0) {
double t_1;
double t_2 = v0.f0;
uint8_t t_3 = (t_2 <= (0.0));
switch (t_3) {
case INT64_C(1):
{
t_1 = (0.0);
break;
}
default: {
double t_4 = v0.f0;
double t_5 = sqrt(t_4);
t_1 = t_5;
break;
}
}
return ((S_real_Float){ .f0 = t_1 });
}
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1) {
return ((S_real_Float){ .f0 = ((double)v1) });
}
static inline int64_t f_steps_real_n(S_real_Float v0) {
double v1;
double t_1 = v0.f0;
v1 = (t_1 * (65536.0));
if ((v1 != v1)) {
return INT64_C(0);
}
if ((v1 >= (9.2e18))) {
return INT64_C(9200000000000000000);
}
if ((v1 <= (-9.2e18))) {
return INT64_C(-9200000000000000000);
}
int64_t t_2;
uint8_t t_3 = (v1 >= (0.0));
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = tn_f2i((v1 + (0.5)));
t_2 = t_4;
break;
}
default: {
int64_t t_5 = tn_f2i(((- v1) + (0.5)));
t_2 = (- t_5);
break;
}
}
return t_2;
}
static inline S_real_Float f_minus_real_n(S_real_Float v0) {
double t_1 = v0.f0;
return ((S_real_Float){ .f0 = (- t_1) });
}
static inline S_real_Float f_from_steps_real_n(S_real_Float v0, int64_t v1) {
return ((S_real_Float){ .f0 = (((double)v1) / (65536.0)) });
}
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2) {
return ((S_real_Float){ .f0 = (((double)v1) / ((double)v2)) });
}
static inline double f_float_real_n(S_real_Float v0) {
double t_1 = v0.f0;
return t_1;
}
static inline uint8_t f_bounds_real_Fix__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
double v6;
double v7;
double v8;
double v9;
double v10;
double v11;
double v12;
uint8_t t_1 = (v0 == 3);
if (!t_1) {
t_1 = (v0 == 4);
}
if (t_1) {
int32_t t_2 = v2->len;
v4 = (t_2 / 3);
int32_t t_3 = v4;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
int64_t t_6 = INT64_C(0) * 3;
int64_t t_7 = INT64_C(0) * 3;
int64_t t_8 = 1;
int64_t t_9 = t_7 + t_8;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_6, (int64_t)(0) * 3, ((int64_t)(t_3) - 1) * 3 + 1, l_4) && tn_fits(t_9, (int64_t)(0) * 3, ((int64_t)(t_3) - 1) * 3 + 1, l_4), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_3; v5++) {
S_real_Fix t_10 = ((S_real_Fix *)d_4)[((int64_t)3 * (int64_t)v5)];
double t_11 = f_float_real(t_10);
v6 = t_11;
S_real_Fix t_12 = ((S_real_Fix *)d_4)[(((int64_t)3 * (int64_t)v5) + (int64_t)1)];
double t_13 = f_float_real(t_12);
v7 = t_13;
double t_14;
uint8_t t_15 = (v0 == 4);
switch (t_15) {
case INT64_C(1):
{
int64_t t_16 = (((int64_t)3 * (int64_t)v5) + (int64_t)2);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646435, t_16, l_4);
S_real_Fix t_17 = ((S_real_Fix *)d_4)[t_16];
double t_18 = f_float_real(t_17);
t_14 = t_18;
break;
}
default: {
t_14 = (0.0);
break;
}
}
v8 = t_14;
int64_t t_19 = (int64_t)0;
double t_20;
uint8_t t_21 = (v5 == 0);
switch (t_21) {
case INT64_C(1):
{
t_20 = (v6 - v8);
break;
}
default: {
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_22, l_5);
double t_23 = ((double *)d_5)[t_22];
double t_24 = tn_min_f64(t_23, (v6 - v8));
t_20 = t_24;
break;
}
}
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_19, l_5);
((double *)d_5)[t_19] = t_20;
int64_t t_25 = (int64_t)1;
double t_26;
uint8_t t_27 = (v5 == 0);
switch (t_27) {
case INT64_C(1):
{
t_26 = (v6 + v8);
break;
}
default: {
int64_t t_28 = (int64_t)1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_28, l_5);
double t_29 = ((double *)d_5)[t_28];
double t_30 = tn_max_f64(t_29, (v6 + v8));
t_26 = t_30;
break;
}
}
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_25, l_5);
((double *)d_5)[t_25] = t_26;
int64_t t_31 = (int64_t)2;
double t_32;
uint8_t t_33 = (v5 == 0);
switch (t_33) {
case INT64_C(1):
{
t_32 = (v7 - v8);
break;
}
default: {
int64_t t_34 = (int64_t)2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_34, l_5);
double t_35 = ((double *)d_5)[t_34];
double t_36 = tn_min_f64(t_35, (v7 - v8));
t_32 = t_36;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_31, l_5);
((double *)d_5)[t_31] = t_32;
int64_t t_37 = (int64_t)3;
double t_38;
uint8_t t_39 = (v5 == 0);
switch (t_39) {
case INT64_C(1):
{
t_38 = (v7 + v8);
break;
}
default: {
int64_t t_40 = (int64_t)3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_40, l_5);
double t_41 = ((double *)d_5)[t_40];
double t_42 = tn_max_f64(t_41, (v7 + v8));
t_38 = t_42;
break;
}
}
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_37, l_5);
((double *)d_5)[t_37] = t_38;
}
} else {
for (v5 = 0; v5 < t_3; v5++) {
int64_t t_43 = ((int64_t)3 * (int64_t)v5);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646433, t_43, l_4);
S_real_Fix t_44 = ((S_real_Fix *)d_4)[t_43];
double t_45 = f_float_real(t_44);
v6 = t_45;
int64_t t_46 = (((int64_t)3 * (int64_t)v5) + (int64_t)1);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646434, t_46, l_4);
S_real_Fix t_47 = ((S_real_Fix *)d_4)[t_46];
double t_48 = f_float_real(t_47);
v7 = t_48;
double t_49;
uint8_t t_50 = (v0 == 4);
switch (t_50) {
case INT64_C(1):
{
int64_t t_51 = (((int64_t)3 * (int64_t)v5) + (int64_t)2);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646435, t_51, l_4);
S_real_Fix t_52 = ((S_real_Fix *)d_4)[t_51];
double t_53 = f_float_real(t_52);
t_49 = t_53;
break;
}
default: {
t_49 = (0.0);
break;
}
}
v8 = t_49;
int64_t t_54 = (int64_t)0;
double t_55;
uint8_t t_56 = (v5 == 0);
switch (t_56) {
case INT64_C(1):
{
t_55 = (v6 - v8);
break;
}
default: {
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_57, l_5);
double t_58 = ((double *)d_5)[t_57];
double t_59 = tn_min_f64(t_58, (v6 - v8));
t_55 = t_59;
break;
}
}
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_54, l_5);
((double *)d_5)[t_54] = t_55;
int64_t t_60 = (int64_t)1;
double t_61;
uint8_t t_62 = (v5 == 0);
switch (t_62) {
case INT64_C(1):
{
t_61 = (v6 + v8);
break;
}
default: {
int64_t t_63 = (int64_t)1;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_63, l_5);
double t_64 = ((double *)d_5)[t_63];
double t_65 = tn_max_f64(t_64, (v6 + v8));
t_61 = t_65;
break;
}
}
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_60, l_5);
((double *)d_5)[t_60] = t_61;
int64_t t_66 = (int64_t)2;
double t_67;
uint8_t t_68 = (v5 == 0);
switch (t_68) {
case INT64_C(1):
{
t_67 = (v7 - v8);
break;
}
default: {
int64_t t_69 = (int64_t)2;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_69, l_5);
double t_70 = ((double *)d_5)[t_69];
double t_71 = tn_min_f64(t_70, (v7 - v8));
t_67 = t_71;
break;
}
}
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_66, l_5);
((double *)d_5)[t_66] = t_67;
int64_t t_72 = (int64_t)3;
double t_73;
uint8_t t_74 = (v5 == 0);
switch (t_74) {
case INT64_C(1):
{
t_73 = (v7 + v8);
break;
}
default: {
int64_t t_75 = (int64_t)3;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_75, l_5);
double t_76 = ((double *)d_5)[t_75];
double t_77 = tn_max_f64(t_76, (v7 + v8));
t_73 = t_77;
break;
}
}
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_72, l_5);
((double *)d_5)[t_72] = t_73;
}

}

return (v4 > 0);
}
int64_t t_78 = (int64_t)0;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646443, t_78, v1->len);
S_real_Fix t_79 = ((S_real_Fix *)v1->p)[t_78];
double t_80 = f_float_real(t_79);
v9 = t_80;
int64_t t_81 = (int64_t)1;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646444, t_81, v1->len);
S_real_Fix t_82 = ((S_real_Fix *)v1->p)[t_81];
double t_83 = f_float_real(t_82);
v10 = t_83;
int32_t t_84;
uint8_t t_85 = (v0 == 1);
switch (t_85) {
case INT64_C(1):
{
t_84 = 2;
break;
}
default: {
t_84 = 4;
break;
}
}
int64_t t_86 = (int64_t)t_84;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646445, t_86, v1->len);
S_real_Fix t_87 = ((S_real_Fix *)v1->p)[t_86];
double t_88 = f_float_real(t_87);
v11 = t_88;
int32_t t_89;
uint8_t t_90 = (v0 == 1);
switch (t_90) {
case INT64_C(1):
{
t_89 = 3;
break;
}
default: {
t_89 = 4;
break;
}
}
int64_t t_91 = (int64_t)t_89;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646446, t_91, v1->len);
S_real_Fix t_92 = ((S_real_Fix *)v1->p)[t_91];
double t_93 = f_float_real(t_92);
v12 = t_93;
int64_t t_94 = (int64_t)0;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646447, t_94, v3->len);
((double *)v3->p)[t_94] = (v9 - v11);
int64_t t_95 = (int64_t)1;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646448, t_95, v3->len);
((double *)v3->p)[t_95] = (v9 + v11);
int64_t t_96 = (int64_t)2;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646449, t_96, v3->len);
((double *)v3->p)[t_96] = (v10 - v12);
int64_t t_97 = (int64_t)3;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646450, t_97, v3->len);
((double *)v3->p)[t_97] = (v10 + v12);
return 1;
}
static inline uint8_t f_bounds_real_Float__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
double v6;
double v7;
double v8;
double v9;
double v10;
double v11;
double v12;
uint8_t t_1 = (v0 == 3);
if (!t_1) {
t_1 = (v0 == 4);
}
if (t_1) {
int32_t t_2 = v2->len;
v4 = (t_2 / 3);
int32_t t_3 = v4;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
int64_t t_6 = INT64_C(0) * 3;
int64_t t_7 = INT64_C(0) * 3;
int64_t t_8 = 1;
int64_t t_9 = t_7 + t_8;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_6, (int64_t)(0) * 3, ((int64_t)(t_3) - 1) * 3 + 1, l_4) && tn_fits(t_9, (int64_t)(0) * 3, ((int64_t)(t_3) - 1) * 3 + 1, l_4), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_3; v5++) {
S_real_Float t_10 = ((S_real_Float *)d_4)[((int64_t)3 * (int64_t)v5)];
double t_11 = f_float_real_n(t_10);
v6 = t_11;
S_real_Float t_12 = ((S_real_Float *)d_4)[(((int64_t)3 * (int64_t)v5) + (int64_t)1)];
double t_13 = f_float_real_n(t_12);
v7 = t_13;
double t_14;
uint8_t t_15 = (v0 == 4);
switch (t_15) {
case INT64_C(1):
{
int64_t t_16 = (((int64_t)3 * (int64_t)v5) + (int64_t)2);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646435, t_16, l_4);
S_real_Float t_17 = ((S_real_Float *)d_4)[t_16];
double t_18 = f_float_real_n(t_17);
t_14 = t_18;
break;
}
default: {
t_14 = (0.0);
break;
}
}
v8 = t_14;
int64_t t_19 = (int64_t)0;
double t_20;
uint8_t t_21 = (v5 == 0);
switch (t_21) {
case INT64_C(1):
{
t_20 = (v6 - v8);
break;
}
default: {
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_22, l_5);
double t_23 = ((double *)d_5)[t_22];
double t_24 = tn_min_f64(t_23, (v6 - v8));
t_20 = t_24;
break;
}
}
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_19, l_5);
((double *)d_5)[t_19] = t_20;
int64_t t_25 = (int64_t)1;
double t_26;
uint8_t t_27 = (v5 == 0);
switch (t_27) {
case INT64_C(1):
{
t_26 = (v6 + v8);
break;
}
default: {
int64_t t_28 = (int64_t)1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_28, l_5);
double t_29 = ((double *)d_5)[t_28];
double t_30 = tn_max_f64(t_29, (v6 + v8));
t_26 = t_30;
break;
}
}
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_25, l_5);
((double *)d_5)[t_25] = t_26;
int64_t t_31 = (int64_t)2;
double t_32;
uint8_t t_33 = (v5 == 0);
switch (t_33) {
case INT64_C(1):
{
t_32 = (v7 - v8);
break;
}
default: {
int64_t t_34 = (int64_t)2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_34, l_5);
double t_35 = ((double *)d_5)[t_34];
double t_36 = tn_min_f64(t_35, (v7 - v8));
t_32 = t_36;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_31, l_5);
((double *)d_5)[t_31] = t_32;
int64_t t_37 = (int64_t)3;
double t_38;
uint8_t t_39 = (v5 == 0);
switch (t_39) {
case INT64_C(1):
{
t_38 = (v7 + v8);
break;
}
default: {
int64_t t_40 = (int64_t)3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_40, l_5);
double t_41 = ((double *)d_5)[t_40];
double t_42 = tn_max_f64(t_41, (v7 + v8));
t_38 = t_42;
break;
}
}
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_37, l_5);
((double *)d_5)[t_37] = t_38;
}
} else {
for (v5 = 0; v5 < t_3; v5++) {
int64_t t_43 = ((int64_t)3 * (int64_t)v5);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646433, t_43, l_4);
S_real_Float t_44 = ((S_real_Float *)d_4)[t_43];
double t_45 = f_float_real_n(t_44);
v6 = t_45;
int64_t t_46 = (((int64_t)3 * (int64_t)v5) + (int64_t)1);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646434, t_46, l_4);
S_real_Float t_47 = ((S_real_Float *)d_4)[t_46];
double t_48 = f_float_real_n(t_47);
v7 = t_48;
double t_49;
uint8_t t_50 = (v0 == 4);
switch (t_50) {
case INT64_C(1):
{
int64_t t_51 = (((int64_t)3 * (int64_t)v5) + (int64_t)2);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_4, 0)) tn_panic(1, 17196646435, t_51, l_4);
S_real_Float t_52 = ((S_real_Float *)d_4)[t_51];
double t_53 = f_float_real_n(t_52);
t_49 = t_53;
break;
}
default: {
t_49 = (0.0);
break;
}
}
v8 = t_49;
int64_t t_54 = (int64_t)0;
double t_55;
uint8_t t_56 = (v5 == 0);
switch (t_56) {
case INT64_C(1):
{
t_55 = (v6 - v8);
break;
}
default: {
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_57, l_5);
double t_58 = ((double *)d_5)[t_57];
double t_59 = tn_min_f64(t_58, (v6 - v8));
t_55 = t_59;
break;
}
}
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646436, t_54, l_5);
((double *)d_5)[t_54] = t_55;
int64_t t_60 = (int64_t)1;
double t_61;
uint8_t t_62 = (v5 == 0);
switch (t_62) {
case INT64_C(1):
{
t_61 = (v6 + v8);
break;
}
default: {
int64_t t_63 = (int64_t)1;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_63, l_5);
double t_64 = ((double *)d_5)[t_63];
double t_65 = tn_max_f64(t_64, (v6 + v8));
t_61 = t_65;
break;
}
}
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646437, t_60, l_5);
((double *)d_5)[t_60] = t_61;
int64_t t_66 = (int64_t)2;
double t_67;
uint8_t t_68 = (v5 == 0);
switch (t_68) {
case INT64_C(1):
{
t_67 = (v7 - v8);
break;
}
default: {
int64_t t_69 = (int64_t)2;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_69, l_5);
double t_70 = ((double *)d_5)[t_69];
double t_71 = tn_min_f64(t_70, (v7 - v8));
t_67 = t_71;
break;
}
}
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646438, t_66, l_5);
((double *)d_5)[t_66] = t_67;
int64_t t_72 = (int64_t)3;
double t_73;
uint8_t t_74 = (v5 == 0);
switch (t_74) {
case INT64_C(1):
{
t_73 = (v7 + v8);
break;
}
default: {
int64_t t_75 = (int64_t)3;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_75, l_5);
double t_76 = ((double *)d_5)[t_75];
double t_77 = tn_max_f64(t_76, (v7 + v8));
t_73 = t_77;
break;
}
}
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_5, 0)) tn_panic(1, 17196646439, t_72, l_5);
((double *)d_5)[t_72] = t_73;
}

}

return (v4 > 0);
}
int64_t t_78 = (int64_t)0;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646443, t_78, v1->len);
S_real_Float t_79 = ((S_real_Float *)v1->p)[t_78];
double t_80 = f_float_real_n(t_79);
v9 = t_80;
int64_t t_81 = (int64_t)1;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646444, t_81, v1->len);
S_real_Float t_82 = ((S_real_Float *)v1->p)[t_81];
double t_83 = f_float_real_n(t_82);
v10 = t_83;
int32_t t_84;
uint8_t t_85 = (v0 == 1);
switch (t_85) {
case INT64_C(1):
{
t_84 = 2;
break;
}
default: {
t_84 = 4;
break;
}
}
int64_t t_86 = (int64_t)t_84;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646445, t_86, v1->len);
S_real_Float t_87 = ((S_real_Float *)v1->p)[t_86];
double t_88 = f_float_real_n(t_87);
v11 = t_88;
int32_t t_89;
uint8_t t_90 = (v0 == 1);
switch (t_90) {
case INT64_C(1):
{
t_89 = 3;
break;
}
default: {
t_89 = 4;
break;
}
}
int64_t t_91 = (int64_t)t_89;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646446, t_91, v1->len);
S_real_Float t_92 = ((S_real_Float *)v1->p)[t_91];
double t_93 = f_float_real_n(t_92);
v12 = t_93;
int64_t t_94 = (int64_t)0;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646447, t_94, v3->len);
((double *)v3->p)[t_94] = (v9 - v11);
int64_t t_95 = (int64_t)1;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646448, t_95, v3->len);
((double *)v3->p)[t_95] = (v9 + v11);
int64_t t_96 = (int64_t)2;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646449, t_96, v3->len);
((double *)v3->p)[t_96] = (v10 - v12);
int64_t t_97 = (int64_t)3;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646450, t_97, v3->len);
((double *)v3->p)[t_97] = (v10 + v12);
return 1;
}
static inline uint8_t f_beyond_real_Fix__water_scene(tn_arr * v0, S_real_Fix v1, S_real_Fix v2, uint8_t v3, float v4, S_real_Fix v5, tn_arr * v6) {
int32_t v7;
S_real_Fix v8;
tn_arr * v9;
S_real_Fix v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1;
uint8_t t_2 = v3;
switch (t_2) {
case INT64_C(1):
{
int32_t t_3 = v0->len;
t_1 = (t_3 - 4);
break;
}
default: {
t_1 = 0;
break;
}
}
v7 = t_1;
uint8_t t_4;
uint8_t t_5 = v3;
switch (t_5) {
case INT64_C(1):
{
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_6), 0)) tn_panic(217, 17196646489, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646489, t_7, v0->len);
S_real_Fix t_8 = ((S_real_Fix *)v0->p)[t_7];
uint8_t t_9 = f___real_n_4(t_8, v5);
t_4 = t_9;
break;
}
default: {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_10), 0)) tn_panic(217, 17196646489, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646489, t_11, v0->len);
S_real_Fix t_12 = ((S_real_Fix *)v0->p)[t_11];
uint8_t t_13 = f___real_n_4(v5, t_12);
t_4 = t_13;
break;
}
}
if (t_4) {
return 0;
}
S_real_Fix t_14 = f_whole_real(v5, INT64_C(0));
v8 = t_14;
tn_arr * t_15 = tn_arr_new(2, sizeof(S_real_Fix), 17196646491);
((S_real_Fix *)t_15->p)[0] = v8;
((S_real_Fix *)t_15->p)[1] = v8;
v9 = t_15;
f_heading_real_Fix__water(v0, v1, v2, v3, v9);
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646493, t_16, v9->len);
S_real_Fix t_17 = ((S_real_Fix *)v9->p)[t_16];
uint8_t t_18 = f____real(t_17, v8);
uint8_t t_19 = t_18;
if (t_19) {
int64_t t_20 = (int64_t)1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646493, t_20, v9->len);
S_real_Fix t_21 = ((S_real_Fix *)v9->p)[t_20];
uint8_t t_22 = f____real(t_21, v8);
t_19 = t_22;
}
if (t_19) {
int64_t t_23 = (int64_t)0;
S_real_Fix t_24 = f_whole_real(v5, INT64_C(1));
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646493, t_23, v9->len);
((S_real_Fix *)v9->p)[t_23] = t_24;
}
S_real_Fix t_25 = f__fixed_real_Fix_(v5, ((double)v4));
v10 = t_25;
int64_t t_26 = (int64_t)0;
S_real_Fix t_27;
uint8_t t_28 = v3;
switch (t_28) {
case INT64_C(1):
{
int64_t t_29 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646495, t_29, v0->len);
S_real_Fix t_30 = ((S_real_Fix *)v0->p)[t_29];
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646495, t_31, v9->len);
S_real_Fix t_32 = ((S_real_Fix *)v9->p)[t_31];
S_real_Fix t_33 = f___real_n_2(t_32, v10);
S_real_Fix t_34 = f___real(t_30, t_33);
t_27 = t_34;
break;
}
default: {
int64_t t_35 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646495, t_35, v0->len);
S_real_Fix t_36 = ((S_real_Fix *)v0->p)[t_35];
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646495, t_37, v9->len);
S_real_Fix t_38 = ((S_real_Fix *)v9->p)[t_37];
S_real_Fix t_39 = f___real_n_2(t_38, v10);
S_real_Fix t_40 = f___real_n(t_36, t_39);
t_27 = t_40;
break;
}
}
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646495, t_26, v6->len);
((S_real_Fix *)v6->p)[t_26] = t_27;
int64_t t_41 = (int64_t)1;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646496, t_41, v6->len);
((S_real_Fix *)v6->p)[t_41] = v5;
int64_t t_42 = (int64_t)2;
S_real_Fix t_43;
uint8_t t_44 = v3;
switch (t_44) {
case INT64_C(1):
{
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_45), 0)) tn_panic(217, 17196646497, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646497, t_46, v0->len);
S_real_Fix t_47 = ((S_real_Fix *)v0->p)[t_46];
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646497, t_48, v9->len);
S_real_Fix t_49 = ((S_real_Fix *)v9->p)[t_48];
S_real_Fix t_50 = f___real_n_2(t_49, v10);
S_real_Fix t_51 = f___real(t_47, t_50);
t_43 = t_51;
break;
}
default: {
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_52), 0)) tn_panic(217, 17196646497, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646497, t_53, v0->len);
S_real_Fix t_54 = ((S_real_Fix *)v0->p)[t_53];
int64_t t_55 = (int64_t)1;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646497, t_55, v9->len);
S_real_Fix t_56 = ((S_real_Fix *)v9->p)[t_55];
S_real_Fix t_57 = f___real_n_2(t_56, v10);
S_real_Fix t_58 = f___real_n(t_54, t_57);
t_43 = t_58;
break;
}
}
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646497, t_42, v6->len);
((S_real_Fix *)v6->p)[t_42] = t_43;
int64_t t_59 = (int64_t)3;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_60), 0)) tn_panic(217, 17196646498, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646498, t_61, v0->len);
S_real_Fix t_62 = ((S_real_Fix *)v0->p)[t_61];
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646498, t_59, v6->len);
((S_real_Fix *)v6->p)[t_59] = t_62;
return 1;
}
static inline uint8_t f_beyond_real_Float__water_scene(tn_arr * v0, S_real_Float v1, S_real_Float v2, uint8_t v3, float v4, S_real_Float v5, tn_arr * v6) {
int32_t v7;
S_real_Float v8;
tn_arr * v9;
S_real_Float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1;
uint8_t t_2 = v3;
switch (t_2) {
case INT64_C(1):
{
int32_t t_3 = v0->len;
t_1 = (t_3 - 4);
break;
}
default: {
t_1 = 0;
break;
}
}
v7 = t_1;
uint8_t t_4;
uint8_t t_5 = v3;
switch (t_5) {
case INT64_C(1):
{
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_6), 0)) tn_panic(217, 17196646489, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646489, t_7, v0->len);
S_real_Float t_8 = ((S_real_Float *)v0->p)[t_7];
uint8_t t_9 = f___real_n_9(t_8, v5);
t_4 = t_9;
break;
}
default: {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_10), 0)) tn_panic(217, 17196646489, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646489, t_11, v0->len);
S_real_Float t_12 = ((S_real_Float *)v0->p)[t_11];
uint8_t t_13 = f___real_n_9(v5, t_12);
t_4 = t_13;
break;
}
}
if (t_4) {
return 0;
}
S_real_Float t_14 = f_whole_real_n(v5, INT64_C(0));
v8 = t_14;
tn_arr * t_15 = tn_arr_new(2, sizeof(S_real_Float), 17196646491);
((S_real_Float *)t_15->p)[0] = v8;
((S_real_Float *)t_15->p)[1] = v8;
v9 = t_15;
f_heading_real_Float__water(v0, v1, v2, v3, v9);
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646493, t_16, v9->len);
S_real_Float t_17 = ((S_real_Float *)v9->p)[t_16];
uint8_t t_18 = f____real_n(t_17, v8);
uint8_t t_19 = t_18;
if (t_19) {
int64_t t_20 = (int64_t)1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646493, t_20, v9->len);
S_real_Float t_21 = ((S_real_Float *)v9->p)[t_20];
uint8_t t_22 = f____real_n(t_21, v8);
t_19 = t_22;
}
if (t_19) {
int64_t t_23 = (int64_t)0;
S_real_Float t_24 = f_whole_real_n(v5, INT64_C(1));
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646493, t_23, v9->len);
((S_real_Float *)v9->p)[t_23] = t_24;
}
S_real_Float t_25 = f__fixed_real_Float_(v5, ((double)v4));
v10 = t_25;
int64_t t_26 = (int64_t)0;
S_real_Float t_27;
uint8_t t_28 = v3;
switch (t_28) {
case INT64_C(1):
{
int64_t t_29 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646495, t_29, v0->len);
S_real_Float t_30 = ((S_real_Float *)v0->p)[t_29];
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646495, t_31, v9->len);
S_real_Float t_32 = ((S_real_Float *)v9->p)[t_31];
S_real_Float t_33 = f___real_n_7(t_32, v10);
S_real_Float t_34 = f___real_n_5(t_30, t_33);
t_27 = t_34;
break;
}
default: {
int64_t t_35 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646495, t_35, v0->len);
S_real_Float t_36 = ((S_real_Float *)v0->p)[t_35];
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646495, t_37, v9->len);
S_real_Float t_38 = ((S_real_Float *)v9->p)[t_37];
S_real_Float t_39 = f___real_n_7(t_38, v10);
S_real_Float t_40 = f___real_n_6(t_36, t_39);
t_27 = t_40;
break;
}
}
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646495, t_26, v6->len);
((S_real_Float *)v6->p)[t_26] = t_27;
int64_t t_41 = (int64_t)1;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646496, t_41, v6->len);
((S_real_Float *)v6->p)[t_41] = v5;
int64_t t_42 = (int64_t)2;
S_real_Float t_43;
uint8_t t_44 = v3;
switch (t_44) {
case INT64_C(1):
{
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_45), 0)) tn_panic(217, 17196646497, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646497, t_46, v0->len);
S_real_Float t_47 = ((S_real_Float *)v0->p)[t_46];
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646497, t_48, v9->len);
S_real_Float t_49 = ((S_real_Float *)v9->p)[t_48];
S_real_Float t_50 = f___real_n_7(t_49, v10);
S_real_Float t_51 = f___real_n_5(t_47, t_50);
t_43 = t_51;
break;
}
default: {
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_52), 0)) tn_panic(217, 17196646497, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646497, t_53, v0->len);
S_real_Float t_54 = ((S_real_Float *)v0->p)[t_53];
int64_t t_55 = (int64_t)1;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v9->len, 0)) tn_panic(1, 17196646497, t_55, v9->len);
S_real_Float t_56 = ((S_real_Float *)v9->p)[t_55];
S_real_Float t_57 = f___real_n_7(t_56, v10);
S_real_Float t_58 = f___real_n_6(t_54, t_57);
t_43 = t_58;
break;
}
}
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646497, t_42, v6->len);
((S_real_Float *)v6->p)[t_42] = t_43;
int64_t t_59 = (int64_t)3;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_60), 0)) tn_panic(217, 17196646498, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 17196646498, t_61, v0->len);
S_real_Float t_62 = ((S_real_Float *)v0->p)[t_61];
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v6->len, 0)) tn_panic(1, 17196646498, t_59, v6->len);
((S_real_Float *)v6->p)[t_59] = t_62;
return 1;
}
static inline uint8_t f_fit_real_Fix_(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Fix v5, S_real_Fix v6, float v7, uint8_t v8) {
double v9;
double v10;
S_real_Fix v11;
S_real_Fix v12;
S_real_Fix v13;
S_real_Fix v14;
S_real_Fix v15;
int32_t v16;
S_real_Fix v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v8;
if (t_1) {
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646532, t_2, v4->len);
S_real_Fix t_3 = ((S_real_Fix *)v4->p)[t_2];
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646532, t_4, v4->len);
S_real_Fix t_5 = ((S_real_Fix *)v4->p)[t_4];
uint8_t t_6 = f_covers_real_Fix__water_scene(v0, v1, v2, t_3, t_5);
t_1 = (!t_6);
}
if (t_1) {
return 0;
}
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646533, t_7, v4->len);
S_real_Fix t_8 = ((S_real_Fix *)v4->p)[t_7];
double t_9 = f_float_real(t_8);
v9 = t_9;
double t_10;
uint8_t t_11 = v3;
switch (t_11) {
case INT64_C(1):
{
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646534, t_12, v4->len);
S_real_Fix t_13 = ((S_real_Fix *)v4->p)[t_12];
double t_14 = f_float_real(t_13);
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646534, t_15, v4->len);
S_real_Fix t_16 = ((S_real_Fix *)v4->p)[t_15];
double t_17 = f_float_real(t_16);
double t_18 = f_river_half_real_Fix_(v2, t_14, t_17, v9);
t_10 = t_18;
break;
}
default: {
t_10 = v9;
break;
}
}
v10 = t_10;
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646535, t_19, v4->len);
S_real_Fix t_20 = ((S_real_Fix *)v4->p)[t_19];
double t_21 = tn_max_f64((v9 + ((v10 - v9) * ((double)v7))), (0.1));
double t_22 = tn_min_f64(t_21, (1000.0));
S_real_Fix t_23 = f__fixed_real_Fix_(t_20, t_22);
v11 = t_23;
if (v8) {
S_real_Fix t_24 = f___real_n_2(v5, v5);
S_real_Fix t_25 = f___real_n_2(v6, v6);
S_real_Fix t_26 = f___real(t_24, t_25);
S_real_Fix t_27 = f_root_real(t_26);
v12 = t_27;
S_real_Fix t_28 = f___real_n_3(v5, v12);
v13 = t_28;
S_real_Fix t_29 = f___real_n_3(v6, v12);
v14 = t_29;
uint8_t t_30 = f__fits_real_Fix__water_scene(v0, v1, v2, v4, v13, v14, v11);
if ((!t_30)) {
S_real_Fix t_31 = f_whole_real(v11, INT64_C(0));
v15 = t_31;
{
for (v16 = 0; v16 < 18; v16++) {
int64_t t_32 = f_steps_real(v15);
int64_t t_33 = f_steps_real(v11);
int64_t t_34 = f_steps_real(v15);
int64_t t_35 = (t_33 - t_34);
int64_t t_36 = INT64_C(2);
S_real_Fix t_37 = f_from_steps_real(v11, (t_32 + (t_35 / t_36)));
v17 = t_37;
uint8_t t_38 = f__fits_real_Fix__water_scene(v0, v1, v2, v4, v13, v14, v17);
if (t_38) {
v15 = v17;
} else {
v11 = v17;
}
}

}

v11 = v15;
}
S_real_Fix t_39 = f_ratio_real(v11, INT64_C(1), INT64_C(10));
uint8_t t_40 = f___real_n_4(v11, t_39);
if (t_40) {
return 0;
}
}
int64_t t_41 = (int64_t)3;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646550, t_41, v4->len);
((S_real_Fix *)v4->p)[t_41] = v11;
return 1;
}
static inline uint8_t f_fit_real_Float_(int32_t v0, tn_arr * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, S_real_Float v5, S_real_Float v6, float v7, uint8_t v8) {
double v9;
double v10;
S_real_Float v11;
S_real_Float v12;
S_real_Float v13;
S_real_Float v14;
S_real_Float v15;
int32_t v16;
S_real_Float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v8;
if (t_1) {
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646532, t_2, v4->len);
S_real_Float t_3 = ((S_real_Float *)v4->p)[t_2];
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646532, t_4, v4->len);
S_real_Float t_5 = ((S_real_Float *)v4->p)[t_4];
uint8_t t_6 = f_covers_real_Float__water_scene(v0, v1, v2, t_3, t_5);
t_1 = (!t_6);
}
if (t_1) {
return 0;
}
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646533, t_7, v4->len);
S_real_Float t_8 = ((S_real_Float *)v4->p)[t_7];
double t_9 = f_float_real_n(t_8);
v9 = t_9;
double t_10;
uint8_t t_11 = v3;
switch (t_11) {
case INT64_C(1):
{
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646534, t_12, v4->len);
S_real_Float t_13 = ((S_real_Float *)v4->p)[t_12];
double t_14 = f_float_real_n(t_13);
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646534, t_15, v4->len);
S_real_Float t_16 = ((S_real_Float *)v4->p)[t_15];
double t_17 = f_float_real_n(t_16);
double t_18 = f_river_half_real_Float_(v2, t_14, t_17, v9);
t_10 = t_18;
break;
}
default: {
t_10 = v9;
break;
}
}
v10 = t_10;
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646535, t_19, v4->len);
S_real_Float t_20 = ((S_real_Float *)v4->p)[t_19];
double t_21 = tn_max_f64((v9 + ((v10 - v9) * ((double)v7))), (0.1));
double t_22 = tn_min_f64(t_21, (1000.0));
S_real_Float t_23 = f__fixed_real_Float_(t_20, t_22);
v11 = t_23;
if (v8) {
S_real_Float t_24 = f___real_n_7(v5, v5);
S_real_Float t_25 = f___real_n_7(v6, v6);
S_real_Float t_26 = f___real_n_5(t_24, t_25);
S_real_Float t_27 = f_root_real_n(t_26);
v12 = t_27;
S_real_Float t_28 = f___real_n_8(v5, v12);
v13 = t_28;
S_real_Float t_29 = f___real_n_8(v6, v12);
v14 = t_29;
uint8_t t_30 = f__fits_real_Float__water_scene(v0, v1, v2, v4, v13, v14, v11);
if ((!t_30)) {
S_real_Float t_31 = f_whole_real_n(v11, INT64_C(0));
v15 = t_31;
{
for (v16 = 0; v16 < 18; v16++) {
int64_t t_32 = f_steps_real_n(v15);
int64_t t_33 = f_steps_real_n(v11);
int64_t t_34 = f_steps_real_n(v15);
int64_t t_35 = (t_33 - t_34);
int64_t t_36 = INT64_C(2);
S_real_Float t_37 = f_from_steps_real_n(v11, (t_32 + (t_35 / t_36)));
v17 = t_37;
uint8_t t_38 = f__fits_real_Float__water_scene(v0, v1, v2, v4, v13, v14, v17);
if (t_38) {
v15 = v17;
} else {
v11 = v17;
}
}

}

v11 = v15;
}
S_real_Float t_39 = f_ratio_real_n(v11, INT64_C(1), INT64_C(10));
uint8_t t_40 = f___real_n_9(v11, t_39);
if (t_40) {
return 0;
}
}
int64_t t_41 = (int64_t)3;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v4->len, 0)) tn_panic(1, 17196646550, t_41, v4->len);
((S_real_Float *)v4->p)[t_41] = v11;
return 1;
}
static inline uint8_t f_covers_real_Fix__water(tn_arr * v0, uint8_t v1, S_real_Fix v2, S_real_Fix v3) {
uint8_t t_1 = f_good_shape_real_Fix_(v0, v1);
if ((!t_1)) {
return 0;
}
uint8_t t_2;
uint8_t t_3 = v1;
switch (t_3) {
case INT64_C(1):
{
uint8_t t_4 = f__in_river_real_Fix_(v0, v2, v3);
t_2 = t_4;
break;
}
default: {
uint8_t t_5 = f__in_lake_real_Fix_(v0, v2, v3);
t_2 = t_5;
break;
}
}
return t_2;
}
static inline uint8_t f_covers_real_Float__water(tn_arr * v0, uint8_t v1, S_real_Float v2, S_real_Float v3) {
uint8_t t_1 = f_good_shape_real_Float_(v0, v1);
if ((!t_1)) {
return 0;
}
uint8_t t_2;
uint8_t t_3 = v1;
switch (t_3) {
case INT64_C(1):
{
uint8_t t_4 = f__in_river_real_Float_(v0, v2, v3);
t_2 = t_4;
break;
}
default: {
uint8_t t_5 = f__in_lake_real_Float_(v0, v2, v3);
t_2 = t_5;
break;
}
}
return t_2;
}
static void f_heading_real_Fix__water(tn_arr * v0, S_real_Fix v1, S_real_Fix v2, uint8_t v3, tn_arr * v4) {
S_real_Fix v5;
int32_t v6;
S_real_Fix v7;
S_real_Fix v8;
S_real_Fix v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_real_Fix t_1 = f_whole_real(v1, INT64_C(0));
v5 = t_1;
int32_t t_2;
uint8_t t_3 = v3;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v0->len;
t_2 = (t_4 - (2 * 4));
break;
}
default: {
t_2 = 0;
break;
}
}
v6 = t_2;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_5), 0)) tn_panic(217, 18840813914, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813914, t_6, v0->len);
S_real_Fix t_7 = ((S_real_Fix *)v0->p)[t_6];
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813914, t_8, v0->len);
S_real_Fix t_9 = ((S_real_Fix *)v0->p)[t_8];
S_real_Fix t_10 = f___real_n(t_7, t_9);
v7 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_11), 0)) tn_panic(217, 18840813915, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813915, t_12, v0->len);
S_real_Fix t_13 = ((S_real_Fix *)v0->p)[t_12];
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_14), 0)) tn_panic(217, 18840813915, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813915, t_15, v0->len);
S_real_Fix t_16 = ((S_real_Fix *)v0->p)[t_15];
S_real_Fix t_17 = f___real_n(t_13, t_16);
v8 = t_17;
S_real_Fix t_18 = f___real_n_2(v7, v7);
S_real_Fix t_19 = f___real_n_2(v8, v8);
S_real_Fix t_20 = f___real(t_18, t_19);
uint8_t t_21 = f___real_n_4(v5, t_20);
if ((!t_21)) {
S_real_Fix t_22 = f_minus_real(v2);
v7 = t_22;
v8 = v1;
}
S_real_Fix t_23 = f___real_n_2(v7, v7);
S_real_Fix t_24 = f___real_n_2(v8, v8);
S_real_Fix t_25 = f___real(t_23, t_24);
S_real_Fix t_26 = f_root_real(t_25);
v9 = t_26;
int64_t t_27 = (int64_t)0;
S_real_Fix t_28;
uint8_t t_29 = f___real_n_4(v5, v9);
uint8_t t_30 = t_29;
switch (t_30) {
case INT64_C(1):
{
S_real_Fix t_31 = f___real_n_3(v7, v9);
t_28 = t_31;
break;
}
default: {
t_28 = v5;
break;
}
}
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v4->len, 0)) tn_panic(1, 18840813921, t_27, v4->len);
((S_real_Fix *)v4->p)[t_27] = t_28;
int64_t t_32 = (int64_t)1;
S_real_Fix t_33;
uint8_t t_34 = f___real_n_4(v5, v9);
uint8_t t_35 = t_34;
switch (t_35) {
case INT64_C(1):
{
S_real_Fix t_36 = f___real_n_3(v8, v9);
t_33 = t_36;
break;
}
default: {
t_33 = v5;
break;
}
}
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v4->len, 0)) tn_panic(1, 18840813922, t_32, v4->len);
((S_real_Fix *)v4->p)[t_32] = t_33;
}
static void f_heading_real_Float__water(tn_arr * v0, S_real_Float v1, S_real_Float v2, uint8_t v3, tn_arr * v4) {
S_real_Float v5;
int32_t v6;
S_real_Float v7;
S_real_Float v8;
S_real_Float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_real_Float t_1 = f_whole_real_n(v1, INT64_C(0));
v5 = t_1;
int32_t t_2;
uint8_t t_3 = v3;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v0->len;
t_2 = (t_4 - (2 * 4));
break;
}
default: {
t_2 = 0;
break;
}
}
v6 = t_2;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_5), 0)) tn_panic(217, 18840813914, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813914, t_6, v0->len);
S_real_Float t_7 = ((S_real_Float *)v0->p)[t_6];
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813914, t_8, v0->len);
S_real_Float t_9 = ((S_real_Float *)v0->p)[t_8];
S_real_Float t_10 = f___real_n_6(t_7, t_9);
v7 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_11), 0)) tn_panic(217, 18840813915, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813915, t_12, v0->len);
S_real_Float t_13 = ((S_real_Float *)v0->p)[t_12];
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_14), 0)) tn_panic(217, 18840813915, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813915, t_15, v0->len);
S_real_Float t_16 = ((S_real_Float *)v0->p)[t_15];
S_real_Float t_17 = f___real_n_6(t_13, t_16);
v8 = t_17;
S_real_Float t_18 = f___real_n_7(v7, v7);
S_real_Float t_19 = f___real_n_7(v8, v8);
S_real_Float t_20 = f___real_n_5(t_18, t_19);
uint8_t t_21 = f___real_n_9(v5, t_20);
if ((!t_21)) {
S_real_Float t_22 = f_minus_real_n(v2);
v7 = t_22;
v8 = v1;
}
S_real_Float t_23 = f___real_n_7(v7, v7);
S_real_Float t_24 = f___real_n_7(v8, v8);
S_real_Float t_25 = f___real_n_5(t_23, t_24);
S_real_Float t_26 = f_root_real_n(t_25);
v9 = t_26;
int64_t t_27 = (int64_t)0;
S_real_Float t_28;
uint8_t t_29 = f___real_n_9(v5, v9);
uint8_t t_30 = t_29;
switch (t_30) {
case INT64_C(1):
{
S_real_Float t_31 = f___real_n_8(v7, v9);
t_28 = t_31;
break;
}
default: {
t_28 = v5;
break;
}
}
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v4->len, 0)) tn_panic(1, 18840813921, t_27, v4->len);
((S_real_Float *)v4->p)[t_27] = t_28;
int64_t t_32 = (int64_t)1;
S_real_Float t_33;
uint8_t t_34 = f___real_n_9(v5, v9);
uint8_t t_35 = t_34;
switch (t_35) {
case INT64_C(1):
{
S_real_Float t_36 = f___real_n_8(v8, v9);
t_33 = t_36;
break;
}
default: {
t_33 = v5;
break;
}
}
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v4->len, 0)) tn_panic(1, 18840813922, t_32, v4->len);
((S_real_Float *)v4->p)[t_32] = t_33;
}
static inline uint8_t f_good_shape_real_Fix_(tn_arr * v0, uint8_t v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->len;
v2 = (t_1 / 3);
uint8_t t_2 = (v2 > 256);
if (!t_2) {
int32_t t_3;
uint8_t t_4 = v1;
switch (t_4) {
case INT64_C(1):
{
t_3 = 2;
break;
}
default: {
t_3 = 3;
break;
}
}
t_2 = (v2 < t_3);
}
if (t_2) {
return 0;
}
if (v1) {
int32_t t_5 = v2;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
int64_t t_7 = INT64_C(0) * 3;
int64_t t_8 = 2;
int64_t t_9 = t_7 + t_8;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_9, (int64_t)(0) * 3, ((int64_t)(t_5) - 1) * 3 + 1, l_6), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_5; v3++) {
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 18840813598, t_10, l_6);
S_real_Fix t_11 = ((S_real_Fix *)d_6)[t_10];
S_real_Fix t_12 = f_whole_real(t_11, INT64_C(0));
S_real_Fix t_13 = ((S_real_Fix *)d_6)[(((int64_t)3 * (int64_t)v3) + (int64_t)2)];
uint8_t t_14 = f___real_n_4(t_12, t_13);
if ((!t_14)) {
return 0;
}
}
} else {
for (v3 = 0; v3 < t_5; v3++) {
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 18840813598, t_15, l_6);
S_real_Fix t_16 = ((S_real_Fix *)d_6)[t_15];
S_real_Fix t_17 = f_whole_real(t_16, INT64_C(0));
int64_t t_18 = (((int64_t)3 * (int64_t)v3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_6, 0)) tn_panic(1, 18840813598, t_18, l_6);
S_real_Fix t_19 = ((S_real_Fix *)d_6)[t_18];
uint8_t t_20 = f___real_n_4(t_17, t_19);
if ((!t_20)) {
return 0;
}
}

}

}
return 1;
}
static inline uint8_t f_good_shape_real_Float_(tn_arr * v0, uint8_t v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->len;
v2 = (t_1 / 3);
uint8_t t_2 = (v2 > 256);
if (!t_2) {
int32_t t_3;
uint8_t t_4 = v1;
switch (t_4) {
case INT64_C(1):
{
t_3 = 2;
break;
}
default: {
t_3 = 3;
break;
}
}
t_2 = (v2 < t_3);
}
if (t_2) {
return 0;
}
if (v1) {
int32_t t_5 = v2;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
int64_t t_7 = INT64_C(0) * 3;
int64_t t_8 = 2;
int64_t t_9 = t_7 + t_8;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_9, (int64_t)(0) * 3, ((int64_t)(t_5) - 1) * 3 + 1, l_6), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_5; v3++) {
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 18840813598, t_10, l_6);
S_real_Float t_11 = ((S_real_Float *)d_6)[t_10];
S_real_Float t_12 = f_whole_real_n(t_11, INT64_C(0));
S_real_Float t_13 = ((S_real_Float *)d_6)[(((int64_t)3 * (int64_t)v3) + (int64_t)2)];
uint8_t t_14 = f___real_n_9(t_12, t_13);
if ((!t_14)) {
return 0;
}
}
} else {
for (v3 = 0; v3 < t_5; v3++) {
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 18840813598, t_15, l_6);
S_real_Float t_16 = ((S_real_Float *)d_6)[t_15];
S_real_Float t_17 = f_whole_real_n(t_16, INT64_C(0));
int64_t t_18 = (((int64_t)3 * (int64_t)v3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_6, 0)) tn_panic(1, 18840813598, t_18, l_6);
S_real_Float t_19 = ((S_real_Float *)d_6)[t_18];
uint8_t t_20 = f___real_n_9(t_17, t_19);
if ((!t_20)) {
return 0;
}
}

}

}
return 1;
}
static inline S_real_Fix f_within_real_Fix__real(S_real_Fix v0, S_real_Fix v1, S_real_Fix v2) {
S_real_Fix t_1 = f_most_real_Fix_(v0, v1);
S_real_Fix t_2 = f_least_real_Fix_(t_1, v2);
return t_2;
}
static inline S_real_Fix f_size_real_Fix__real(S_real_Fix v0) {
S_real_Fix t_1;
S_real_Fix t_2 = f_whole_real(v0, INT64_C(0));
uint8_t t_3 = f___real_n_4(v0, t_2);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
S_real_Fix t_5 = f_whole_real(v0, INT64_C(0));
S_real_Fix t_6 = f___real_n(t_5, v0);
t_1 = t_6;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline S_real_Fix f_least_real_Fix_(S_real_Fix v0, S_real_Fix v1) {
S_real_Fix t_1;
uint8_t t_2 = f___real_n_4(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static inline S_real_Fix f_most_real_Fix_(S_real_Fix v0, S_real_Fix v1) {
S_real_Fix t_1;
uint8_t t_2 = f___real_n_4(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline S_real_Float f_size_real_Float__real(S_real_Float v0) {
S_real_Float t_1;
S_real_Float t_2 = f_whole_real_n(v0, INT64_C(0));
uint8_t t_3 = f___real_n_9(v0, t_2);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
S_real_Float t_5 = f_whole_real_n(v0, INT64_C(0));
S_real_Float t_6 = f___real_n_6(t_5, v0);
t_1 = t_6;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline S_real_Float f_within_real_Float__real(S_real_Float v0, S_real_Float v1, S_real_Float v2) {
S_real_Float t_1 = f_most_real_Float_(v0, v1);
S_real_Float t_2 = f_least_real_Float_(t_1, v2);
return t_2;
}
static inline S_real_Float f_most_real_Float_(S_real_Float v0, S_real_Float v1) {
S_real_Float t_1;
uint8_t t_2 = f___real_n_9(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline S_real_Float f_least_real_Float_(S_real_Float v0, S_real_Float v1) {
S_real_Float t_1;
uint8_t t_2 = f___real_n_9(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static inline S_real_Fix f__fixed_real_Fix_(S_real_Fix v0, double v1) {
int64_t t_1 = tn_f2i((f_round_math((v1 * (65536.0)))));
S_real_Fix t_2 = f_from_steps_real(v0, t_1);
return t_2;
}
static inline S_real_Float f__fixed_real_Float_(S_real_Float v0, double v1) {
int64_t t_1 = tn_f2i((f_round_math((v1 * (65536.0)))));
S_real_Float t_2 = f_from_steps_real_n(v0, t_1);
return t_2;
}
static inline uint8_t f_covers_real_Fix__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, S_real_Fix v3, S_real_Fix v4) {
S_real_Fix v5;
S_real_Fix v6;
if ((v0 == 0)) {
return 1;
}
uint8_t t_1 = (v0 == 3);
if (!t_1) {
t_1 = (v0 == 4);
}
if (t_1) {
uint8_t t_2 = f_covers_real_Fix__water(v2, (v0 == 4), v3, v4);
return t_2;
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646422, t_3, v1->len);
S_real_Fix t_4 = ((S_real_Fix *)v1->p)[t_3];
S_real_Fix t_5 = f___real_n(v3, t_4);
v5 = t_5;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646423, t_6, v1->len);
S_real_Fix t_7 = ((S_real_Fix *)v1->p)[t_6];
S_real_Fix t_8 = f___real_n(v4, t_7);
v6 = t_8;
if ((v0 == 1)) {
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646424, t_9, v1->len);
S_real_Fix t_10 = ((S_real_Fix *)v1->p)[t_9];
S_real_Fix t_11 = f_size_real_Fix__real(v5);
uint8_t t_12 = f___real_n_4(t_10, t_11);
uint8_t t_13 = (!t_12);
if (t_13) {
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646424, t_14, v1->len);
S_real_Fix t_15 = ((S_real_Fix *)v1->p)[t_14];
S_real_Fix t_16 = f_size_real_Fix__real(v6);
uint8_t t_17 = f___real_n_4(t_15, t_16);
t_13 = (!t_17);
}
return t_13;
}
uint8_t t_18 = (v0 == 2);
if (t_18) {
int64_t t_19 = (int64_t)4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646425, t_19, v1->len);
S_real_Fix t_20 = ((S_real_Fix *)v1->p)[t_19];
int64_t t_21 = (int64_t)4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646425, t_21, v1->len);
S_real_Fix t_22 = ((S_real_Fix *)v1->p)[t_21];
S_real_Fix t_23 = f___real_n_2(t_20, t_22);
S_real_Fix t_24 = f___real_n_2(v5, v5);
S_real_Fix t_25 = f___real_n_2(v6, v6);
S_real_Fix t_26 = f___real(t_24, t_25);
uint8_t t_27 = f___real_n_4(t_23, t_26);
t_18 = (!t_27);
}
return t_18;
}
static inline double f_river_half_real_Fix_(tn_arr * v0, double v1, double v2, double v3) {
double v4;
double v5;
int32_t v6;
int32_t v7;
double v8;
double v9;
double v10;
double v11;
double v12;
double v13;
double v14;
double v15;
double v16;
v4 = ((double)INFINITY);
v5 = v3;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 3);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v6 = 1; v6 < t_2; v6++) {
v7 = (3 * (v6 - 1));
int64_t t_4 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646508, t_4, l_3);
S_real_Fix t_5 = ((S_real_Fix *)d_3)[t_4];
double t_6 = f_float_real(t_5);
v8 = t_6;
int64_t t_7 = ((int64_t)v7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646509, t_7, l_3);
S_real_Fix t_8 = ((S_real_Fix *)d_3)[t_7];
double t_9 = f_float_real(t_8);
v9 = t_9;
int64_t t_10 = ((int64_t)v7 + (int64_t)3);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646510, t_10, l_3);
S_real_Fix t_11 = ((S_real_Fix *)d_3)[t_10];
double t_12 = f_float_real(t_11);
v10 = (t_12 - v8);
int64_t t_13 = ((int64_t)v7 + (int64_t)4);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646511, t_13, l_3);
S_real_Fix t_14 = ((S_real_Fix *)d_3)[t_13];
double t_15 = f_float_real(t_14);
v11 = (t_15 - v9);
v12 = ((v10 * v10) + (v11 * v11));
if ((v12 <= (1e-12))) {
continue;
}
double t_16 = tn_max_f64(((((v1 - v8) * v10) + ((v2 - v9) * v11)) / v12), (0.0));
double t_17 = tn_min_f64(t_16, (1.0));
v13 = t_17;
v14 = (v1 - (v8 + (v10 * v13)));
v15 = (v2 - (v9 + (v11 * v13)));
v16 = ((v14 * v14) + (v15 * v15));
if (((uint8_t)tn_lt_f64(v16, v4))) {
v4 = v16;
int64_t t_18 = ((int64_t)v7 + (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646520, t_18, l_3);
S_real_Fix t_19 = ((S_real_Fix *)d_3)[t_18];
double t_20 = f_float_real(t_19);
int64_t t_21 = ((int64_t)v7 + (int64_t)5);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646520, t_21, l_3);
S_real_Fix t_22 = ((S_real_Fix *)d_3)[t_21];
double t_23 = f_float_real(t_22);
v5 = ((t_20 * ((1.0) - v13)) + (t_23 * v13));
}
}

}

return v5;
}
static inline uint8_t f__fits_real_Fix__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_real_Fix v4, S_real_Fix v5, S_real_Fix v6) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_1, v3->len);
S_real_Fix t_2 = ((S_real_Fix *)v3->p)[t_1];
S_real_Fix t_3 = f___real_n_2(v4, v6);
S_real_Fix t_4 = f___real_n(t_2, t_3);
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_5, v3->len);
S_real_Fix t_6 = ((S_real_Fix *)v3->p)[t_5];
S_real_Fix t_7 = f___real_n_2(v5, v6);
S_real_Fix t_8 = f___real_n(t_6, t_7);
uint8_t t_9 = f_covers_real_Fix__water_scene(v0, v1, v2, t_4, t_8);
uint8_t t_10 = t_9;
if (t_10) {
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_11, v3->len);
S_real_Fix t_12 = ((S_real_Fix *)v3->p)[t_11];
S_real_Fix t_13 = f___real_n_2(v4, v6);
S_real_Fix t_14 = f___real(t_12, t_13);
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_15, v3->len);
S_real_Fix t_16 = ((S_real_Fix *)v3->p)[t_15];
S_real_Fix t_17 = f___real_n_2(v5, v6);
S_real_Fix t_18 = f___real(t_16, t_17);
uint8_t t_19 = f_covers_real_Fix__water_scene(v0, v1, v2, t_14, t_18);
t_10 = t_19;
}
return t_10;
}
static inline uint8_t f_covers_real_Float__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, S_real_Float v3, S_real_Float v4) {
S_real_Float v5;
S_real_Float v6;
if ((v0 == 0)) {
return 1;
}
uint8_t t_1 = (v0 == 3);
if (!t_1) {
t_1 = (v0 == 4);
}
if (t_1) {
uint8_t t_2 = f_covers_real_Float__water(v2, (v0 == 4), v3, v4);
return t_2;
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646422, t_3, v1->len);
S_real_Float t_4 = ((S_real_Float *)v1->p)[t_3];
S_real_Float t_5 = f___real_n_6(v3, t_4);
v5 = t_5;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646423, t_6, v1->len);
S_real_Float t_7 = ((S_real_Float *)v1->p)[t_6];
S_real_Float t_8 = f___real_n_6(v4, t_7);
v6 = t_8;
if ((v0 == 1)) {
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646424, t_9, v1->len);
S_real_Float t_10 = ((S_real_Float *)v1->p)[t_9];
S_real_Float t_11 = f_size_real_Float__real(v5);
uint8_t t_12 = f___real_n_9(t_10, t_11);
uint8_t t_13 = (!t_12);
if (t_13) {
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646424, t_14, v1->len);
S_real_Float t_15 = ((S_real_Float *)v1->p)[t_14];
S_real_Float t_16 = f_size_real_Float__real(v6);
uint8_t t_17 = f___real_n_9(t_15, t_16);
t_13 = (!t_17);
}
return t_13;
}
uint8_t t_18 = (v0 == 2);
if (t_18) {
int64_t t_19 = (int64_t)4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646425, t_19, v1->len);
S_real_Float t_20 = ((S_real_Float *)v1->p)[t_19];
int64_t t_21 = (int64_t)4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 17196646425, t_21, v1->len);
S_real_Float t_22 = ((S_real_Float *)v1->p)[t_21];
S_real_Float t_23 = f___real_n_7(t_20, t_22);
S_real_Float t_24 = f___real_n_7(v5, v5);
S_real_Float t_25 = f___real_n_7(v6, v6);
S_real_Float t_26 = f___real_n_5(t_24, t_25);
uint8_t t_27 = f___real_n_9(t_23, t_26);
t_18 = (!t_27);
}
return t_18;
}
static inline double f_river_half_real_Float_(tn_arr * v0, double v1, double v2, double v3) {
double v4;
double v5;
int32_t v6;
int32_t v7;
double v8;
double v9;
double v10;
double v11;
double v12;
double v13;
double v14;
double v15;
double v16;
v4 = ((double)INFINITY);
v5 = v3;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 3);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v6 = 1; v6 < t_2; v6++) {
v7 = (3 * (v6 - 1));
int64_t t_4 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646508, t_4, l_3);
S_real_Float t_5 = ((S_real_Float *)d_3)[t_4];
double t_6 = f_float_real_n(t_5);
v8 = t_6;
int64_t t_7 = ((int64_t)v7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646509, t_7, l_3);
S_real_Float t_8 = ((S_real_Float *)d_3)[t_7];
double t_9 = f_float_real_n(t_8);
v9 = t_9;
int64_t t_10 = ((int64_t)v7 + (int64_t)3);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646510, t_10, l_3);
S_real_Float t_11 = ((S_real_Float *)d_3)[t_10];
double t_12 = f_float_real_n(t_11);
v10 = (t_12 - v8);
int64_t t_13 = ((int64_t)v7 + (int64_t)4);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646511, t_13, l_3);
S_real_Float t_14 = ((S_real_Float *)d_3)[t_13];
double t_15 = f_float_real_n(t_14);
v11 = (t_15 - v9);
v12 = ((v10 * v10) + (v11 * v11));
if ((v12 <= (1e-12))) {
continue;
}
double t_16 = tn_max_f64(((((v1 - v8) * v10) + ((v2 - v9) * v11)) / v12), (0.0));
double t_17 = tn_min_f64(t_16, (1.0));
v13 = t_17;
v14 = (v1 - (v8 + (v10 * v13)));
v15 = (v2 - (v9 + (v11 * v13)));
v16 = ((v14 * v14) + (v15 * v15));
if (((uint8_t)tn_lt_f64(v16, v4))) {
v4 = v16;
int64_t t_18 = ((int64_t)v7 + (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646520, t_18, l_3);
S_real_Float t_19 = ((S_real_Float *)d_3)[t_18];
double t_20 = f_float_real_n(t_19);
int64_t t_21 = ((int64_t)v7 + (int64_t)5);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 17196646520, t_21, l_3);
S_real_Float t_22 = ((S_real_Float *)d_3)[t_21];
double t_23 = f_float_real_n(t_22);
v5 = ((t_20 * ((1.0) - v13)) + (t_23 * v13));
}
}

}

return v5;
}
static inline uint8_t f__fits_real_Float__water_scene(int32_t v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_real_Float v4, S_real_Float v5, S_real_Float v6) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_1, v3->len);
S_real_Float t_2 = ((S_real_Float *)v3->p)[t_1];
S_real_Float t_3 = f___real_n_7(v4, v6);
S_real_Float t_4 = f___real_n_6(t_2, t_3);
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_5, v3->len);
S_real_Float t_6 = ((S_real_Float *)v3->p)[t_5];
S_real_Float t_7 = f___real_n_7(v5, v6);
S_real_Float t_8 = f___real_n_6(t_6, t_7);
uint8_t t_9 = f_covers_real_Float__water_scene(v0, v1, v2, t_4, t_8);
uint8_t t_10 = t_9;
if (t_10) {
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_11, v3->len);
S_real_Float t_12 = ((S_real_Float *)v3->p)[t_11];
S_real_Float t_13 = f___real_n_7(v4, v6);
S_real_Float t_14 = f___real_n_5(t_12, t_13);
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 17196646527, t_15, v3->len);
S_real_Float t_16 = ((S_real_Float *)v3->p)[t_15];
S_real_Float t_17 = f___real_n_7(v5, v6);
S_real_Float t_18 = f___real_n_5(t_16, t_17);
uint8_t t_19 = f_covers_real_Float__water_scene(v0, v1, v2, t_14, t_18);
t_10 = t_19;
}
return t_10;
}
static inline uint8_t f__in_river_real_Fix_(tn_arr * v0, S_real_Fix v1, S_real_Fix v2) {
int32_t v3;
S_water2__Near__f906d79d v4;
S_real_Fix v5;
int32_t t_1 = v0->len;
int32_t t_2 = ((t_1 / 3) - 1);
{
for (v3 = 0; v3 < t_2; v3++) {
S_water2__Near__f906d79d t_3 = f__nearest_real_Fix__water(v0, v3, v1, v2);
v4 = t_3;
uint8_t t_4 = v4.f4;
if ((!t_4)) {
continue;
}
S_real_Fix t_5 = v4.f0;
S_real_Fix t_6 = f__half_width_real_Fix_(v0, v3, t_5);
v5 = t_6;
S_real_Fix t_7 = f___real_n_2(v5, v5);
S_real_Fix t_8 = v4.f3;
uint8_t t_9 = f___real_n_4(t_7, t_8);
if ((!t_9)) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f__in_lake_real_Fix_(tn_arr * v0, S_real_Fix v1, S_real_Fix v2) {
S_real_Fix v3;
uint8_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_real_Fix v8;
S_real_Fix v9;
S_real_Fix v10;
S_real_Fix v11;
S_real_Fix v12;
S_real_Fix v13;
S_real_Fix t_1 = f_whole_real(v1, INT64_C(0));
v3 = t_1;
v4 = 0;
int32_t t_2 = v0->len;
v5 = (t_2 - 3);
int32_t t_3 = v0->len;
int32_t t_4 = (t_3 / 3);
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
{
for (v6 = 0; v6 < t_4; v6++) {
v7 = (3 * v6);
int64_t t_6 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813615, t_6, l_5);
S_real_Fix t_7 = ((S_real_Fix *)d_5)[t_6];
v8 = t_7;
int64_t t_8 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813616, t_8, l_5);
S_real_Fix t_9 = ((S_real_Fix *)d_5)[t_8];
v9 = t_9;
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813617, t_10, l_5);
S_real_Fix t_11 = ((S_real_Fix *)d_5)[t_10];
v10 = t_11;
int64_t t_12 = ((int64_t)v7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813618, t_12, l_5);
S_real_Fix t_13 = ((S_real_Fix *)d_5)[t_12];
v11 = t_13;
S_real_Fix t_14 = f___real_n(v10, v8);
v12 = t_14;
S_real_Fix t_15 = f___real_n(v11, v9);
v13 = t_15;
S_real_Fix t_16 = f___real_n(v1, v8);
S_real_Fix t_17 = f___real_n_2(t_16, v13);
S_real_Fix t_18 = f___real_n(v2, v9);
S_real_Fix t_19 = f___real_n_2(t_18, v12);
S_real_Fix t_20 = f___real_n(t_17, t_19);
uint8_t t_21 = f____real(t_20, v3);
uint8_t t_22 = t_21;
if (t_22) {
uint8_t t_23 = f__between_real_Fix__water(v1, v8, v10);
t_22 = t_23;
}
uint8_t t_24 = t_22;
if (t_24) {
uint8_t t_25 = f__between_real_Fix__water(v2, v9, v11);
t_24 = t_25;
}
if (t_24) {
return 1;
}
uint8_t t_26 = f___real_n_4(v2, v9);
uint8_t t_27 = f___real_n_4(v2, v11);
uint8_t t_28 = (t_26 != t_27);
if (t_28) {
S_real_Fix t_29 = f___real_n(v2, v9);
S_real_Fix t_30 = f___real_n_3(t_29, v13);
S_real_Fix t_31 = f___real_n_2(v12, t_30);
S_real_Fix t_32 = f___real(v8, t_31);
uint8_t t_33 = f___real_n_4(v1, t_32);
t_28 = t_33;
}
if (t_28) {
v4 = (!v4);
}
v5 = v7;
}

}

return v4;
}
static inline uint8_t f__in_river_real_Float_(tn_arr * v0, S_real_Float v1, S_real_Float v2) {
int32_t v3;
S_water2__Near__f12689fe v4;
S_real_Float v5;
int32_t t_1 = v0->len;
int32_t t_2 = ((t_1 / 3) - 1);
{
for (v3 = 0; v3 < t_2; v3++) {
S_water2__Near__f12689fe t_3 = f__nearest_real_Float__water(v0, v3, v1, v2);
v4 = t_3;
uint8_t t_4 = v4.f4;
if ((!t_4)) {
continue;
}
S_real_Float t_5 = v4.f0;
S_real_Float t_6 = f__half_width_real_Float_(v0, v3, t_5);
v5 = t_6;
S_real_Float t_7 = f___real_n_7(v5, v5);
S_real_Float t_8 = v4.f3;
uint8_t t_9 = f___real_n_9(t_7, t_8);
if ((!t_9)) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f__in_lake_real_Float_(tn_arr * v0, S_real_Float v1, S_real_Float v2) {
S_real_Float v3;
uint8_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_real_Float v8;
S_real_Float v9;
S_real_Float v10;
S_real_Float v11;
S_real_Float v12;
S_real_Float v13;
S_real_Float t_1 = f_whole_real_n(v1, INT64_C(0));
v3 = t_1;
v4 = 0;
int32_t t_2 = v0->len;
v5 = (t_2 - 3);
int32_t t_3 = v0->len;
int32_t t_4 = (t_3 / 3);
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
{
for (v6 = 0; v6 < t_4; v6++) {
v7 = (3 * v6);
int64_t t_6 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813615, t_6, l_5);
S_real_Float t_7 = ((S_real_Float *)d_5)[t_6];
v8 = t_7;
int64_t t_8 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813616, t_8, l_5);
S_real_Float t_9 = ((S_real_Float *)d_5)[t_8];
v9 = t_9;
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813617, t_10, l_5);
S_real_Float t_11 = ((S_real_Float *)d_5)[t_10];
v10 = t_11;
int64_t t_12 = ((int64_t)v7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 18840813618, t_12, l_5);
S_real_Float t_13 = ((S_real_Float *)d_5)[t_12];
v11 = t_13;
S_real_Float t_14 = f___real_n_6(v10, v8);
v12 = t_14;
S_real_Float t_15 = f___real_n_6(v11, v9);
v13 = t_15;
S_real_Float t_16 = f___real_n_6(v1, v8);
S_real_Float t_17 = f___real_n_7(t_16, v13);
S_real_Float t_18 = f___real_n_6(v2, v9);
S_real_Float t_19 = f___real_n_7(t_18, v12);
S_real_Float t_20 = f___real_n_6(t_17, t_19);
uint8_t t_21 = f____real_n(t_20, v3);
uint8_t t_22 = t_21;
if (t_22) {
uint8_t t_23 = f__between_real_Float__water(v1, v8, v10);
t_22 = t_23;
}
uint8_t t_24 = t_22;
if (t_24) {
uint8_t t_25 = f__between_real_Float__water(v2, v9, v11);
t_24 = t_25;
}
if (t_24) {
return 1;
}
uint8_t t_26 = f___real_n_9(v2, v9);
uint8_t t_27 = f___real_n_9(v2, v11);
uint8_t t_28 = (t_26 != t_27);
if (t_28) {
S_real_Float t_29 = f___real_n_6(v2, v9);
S_real_Float t_30 = f___real_n_8(t_29, v13);
S_real_Float t_31 = f___real_n_7(v12, t_30);
S_real_Float t_32 = f___real_n_5(v8, t_31);
uint8_t t_33 = f___real_n_9(v1, t_32);
t_28 = t_33;
}
if (t_28) {
v4 = (!v4);
}
v5 = v7;
}

}

return v4;
}
static inline S_water2__Near__f906d79d f__nearest_real_Fix__water(tn_arr * v0, int32_t v1, S_real_Fix v2, S_real_Fix v3) {
int32_t v4;
S_real_Fix v5;
S_real_Fix v6;
S_real_Fix v7;
S_real_Fix v8;
S_real_Fix v9;
S_real_Fix v10;
S_real_Fix v11;
S_real_Fix v12;
S_real_Fix v13;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_1), 0)) tn_panic(217, 18840813638, 0, 0);
v4 = t_1;
int64_t t_2 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813639, t_2, v0->len);
S_real_Fix t_3 = ((S_real_Fix *)v0->p)[t_2];
v5 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_4), 0)) tn_panic(217, 18840813640, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813640, t_5, v0->len);
S_real_Fix t_6 = ((S_real_Fix *)v0->p)[t_5];
v6 = t_6;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_7), 0)) tn_panic(217, 18840813641, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813641, t_8, v0->len);
S_real_Fix t_9 = ((S_real_Fix *)v0->p)[t_8];
S_real_Fix t_10 = f___real_n(t_9, v5);
v7 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_11), 0)) tn_panic(217, 18840813642, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813642, t_12, v0->len);
S_real_Fix t_13 = ((S_real_Fix *)v0->p)[t_12];
S_real_Fix t_14 = f___real_n(t_13, v6);
v8 = t_14;
S_real_Fix t_15 = f_whole_real(v2, INT64_C(0));
v9 = t_15;
S_real_Fix t_16 = f___real_n_2(v7, v7);
S_real_Fix t_17 = f___real_n_2(v8, v8);
S_real_Fix t_18 = f___real(t_16, t_17);
v10 = t_18;
uint8_t t_19 = f___real_n_4(v9, v10);
if ((!t_19)) {
return ((S_water2__Near__f906d79d){ .f0 = v9, .f1 = v9, .f2 = v9, .f3 = v9, .f4 = 0 });
}
S_real_Fix t_20 = f___real_n(v2, v5);
S_real_Fix t_21 = f___real_n_2(t_20, v7);
S_real_Fix t_22 = f___real_n(v3, v6);
S_real_Fix t_23 = f___real_n_2(t_22, v8);
S_real_Fix t_24 = f___real(t_21, t_23);
S_real_Fix t_25 = f___real_n_3(t_24, v10);
S_real_Fix t_26 = f_whole_real(v2, INT64_C(1));
S_real_Fix t_27 = f_within_real_Fix__real(t_25, v9, t_26);
v11 = t_27;
S_real_Fix t_28 = f___real_n_2(v7, v11);
S_real_Fix t_29 = f___real(v5, t_28);
v12 = t_29;
S_real_Fix t_30 = f___real_n_2(v8, v11);
S_real_Fix t_31 = f___real(v6, t_30);
v13 = t_31;
S_real_Fix t_32 = f___real_n(v2, v12);
S_real_Fix t_33 = f___real_n(v2, v12);
S_real_Fix t_34 = f___real_n_2(t_32, t_33);
S_real_Fix t_35 = f___real_n(v3, v13);
S_real_Fix t_36 = f___real_n(v3, v13);
S_real_Fix t_37 = f___real_n_2(t_35, t_36);
S_real_Fix t_38 = f___real(t_34, t_37);
return ((S_water2__Near__f906d79d){ .f0 = v11, .f1 = v12, .f2 = v13, .f3 = t_38, .f4 = 1 });
}
static inline S_real_Fix f__half_width_real_Fix_(tn_arr * v0, int32_t v1, S_real_Fix v2) {
S_real_Fix v3;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_1), 0)) tn_panic(217, 18840813653, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 2, &t_2), 0)) tn_panic(217, 18840813653, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813653, t_3, v0->len);
S_real_Fix t_4 = ((S_real_Fix *)v0->p)[t_3];
v3 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_5), 0)) tn_panic(217, 18840813654, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 5, &t_6), 0)) tn_panic(217, 18840813654, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813654, t_7, v0->len);
S_real_Fix t_8 = ((S_real_Fix *)v0->p)[t_7];
S_real_Fix t_9 = f___real_n(t_8, v3);
S_real_Fix t_10 = f___real_n_2(t_9, v2);
S_real_Fix t_11 = f___real(v3, t_10);
return t_11;
}
static inline S_water2__Near__f12689fe f__nearest_real_Float__water(tn_arr * v0, int32_t v1, S_real_Float v2, S_real_Float v3) {
int32_t v4;
S_real_Float v5;
S_real_Float v6;
S_real_Float v7;
S_real_Float v8;
S_real_Float v9;
S_real_Float v10;
S_real_Float v11;
S_real_Float v12;
S_real_Float v13;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_1), 0)) tn_panic(217, 18840813638, 0, 0);
v4 = t_1;
int64_t t_2 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813639, t_2, v0->len);
S_real_Float t_3 = ((S_real_Float *)v0->p)[t_2];
v5 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_4), 0)) tn_panic(217, 18840813640, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813640, t_5, v0->len);
S_real_Float t_6 = ((S_real_Float *)v0->p)[t_5];
v6 = t_6;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_7), 0)) tn_panic(217, 18840813641, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813641, t_8, v0->len);
S_real_Float t_9 = ((S_real_Float *)v0->p)[t_8];
S_real_Float t_10 = f___real_n_6(t_9, v5);
v7 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_11), 0)) tn_panic(217, 18840813642, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813642, t_12, v0->len);
S_real_Float t_13 = ((S_real_Float *)v0->p)[t_12];
S_real_Float t_14 = f___real_n_6(t_13, v6);
v8 = t_14;
S_real_Float t_15 = f_whole_real_n(v2, INT64_C(0));
v9 = t_15;
S_real_Float t_16 = f___real_n_7(v7, v7);
S_real_Float t_17 = f___real_n_7(v8, v8);
S_real_Float t_18 = f___real_n_5(t_16, t_17);
v10 = t_18;
uint8_t t_19 = f___real_n_9(v9, v10);
if ((!t_19)) {
return ((S_water2__Near__f12689fe){ .f0 = v9, .f1 = v9, .f2 = v9, .f3 = v9, .f4 = 0 });
}
S_real_Float t_20 = f___real_n_6(v2, v5);
S_real_Float t_21 = f___real_n_7(t_20, v7);
S_real_Float t_22 = f___real_n_6(v3, v6);
S_real_Float t_23 = f___real_n_7(t_22, v8);
S_real_Float t_24 = f___real_n_5(t_21, t_23);
S_real_Float t_25 = f___real_n_8(t_24, v10);
S_real_Float t_26 = f_whole_real_n(v2, INT64_C(1));
S_real_Float t_27 = f_within_real_Float__real(t_25, v9, t_26);
v11 = t_27;
S_real_Float t_28 = f___real_n_7(v7, v11);
S_real_Float t_29 = f___real_n_5(v5, t_28);
v12 = t_29;
S_real_Float t_30 = f___real_n_7(v8, v11);
S_real_Float t_31 = f___real_n_5(v6, t_30);
v13 = t_31;
S_real_Float t_32 = f___real_n_6(v2, v12);
S_real_Float t_33 = f___real_n_6(v2, v12);
S_real_Float t_34 = f___real_n_7(t_32, t_33);
S_real_Float t_35 = f___real_n_6(v3, v13);
S_real_Float t_36 = f___real_n_6(v3, v13);
S_real_Float t_37 = f___real_n_7(t_35, t_36);
S_real_Float t_38 = f___real_n_5(t_34, t_37);
return ((S_water2__Near__f12689fe){ .f0 = v11, .f1 = v12, .f2 = v13, .f3 = t_38, .f4 = 1 });
}
static inline S_real_Float f__half_width_real_Float_(tn_arr * v0, int32_t v1, S_real_Float v2) {
S_real_Float v3;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_1), 0)) tn_panic(217, 18840813653, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 2, &t_2), 0)) tn_panic(217, 18840813653, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813653, t_3, v0->len);
S_real_Float t_4 = ((S_real_Float *)v0->p)[t_3];
v3 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_5), 0)) tn_panic(217, 18840813654, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 5, &t_6), 0)) tn_panic(217, 18840813654, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 18840813654, t_7, v0->len);
S_real_Float t_8 = ((S_real_Float *)v0->p)[t_7];
S_real_Float t_9 = f___real_n_6(t_8, v3);
S_real_Float t_10 = f___real_n_7(t_9, v2);
S_real_Float t_11 = f___real_n_5(v3, t_10);
return t_11;
}
static inline uint8_t f__between_real_Fix__water(S_real_Fix v0, S_real_Fix v1, S_real_Fix v2) {
S_real_Fix t_1 = f_least_real_Fix_(v1, v2);
uint8_t t_2 = f___real_n_4(v0, t_1);
uint8_t t_3 = (!t_2);
if (t_3) {
S_real_Fix t_4 = f_most_real_Fix_(v1, v2);
uint8_t t_5 = f___real_n_4(t_4, v0);
t_3 = (!t_5);
}
return t_3;
}
static inline uint8_t f__between_real_Float__water(S_real_Float v0, S_real_Float v1, S_real_Float v2) {
S_real_Float t_1 = f_least_real_Float_(v1, v2);
uint8_t t_2 = f___real_n_9(v0, t_1);
uint8_t t_3 = (!t_2);
if (t_3) {
S_real_Float t_4 = f_most_real_Float_(v1, v2);
uint8_t t_5 = f___real_n_9(t_4, v0);
t_3 = (!t_5);
}
return t_3;
}
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct WaterBudget { uint8_t tier; float near; float foot; uint32_t rings; uint32_t divisor; float capacity; float weight; uint32_t second; float second_weight; uint64_t pair_bytes; } WaterBudget; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(WaterBudget) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(WaterBudget) == 8);
FL_STATIC_ASSERT(offsetof(WaterBudget, tier) == 0);
FL_STATIC_ASSERT(offsetof(WaterBudget, near) == 4);
FL_STATIC_ASSERT(offsetof(WaterBudget, foot) == 8);
FL_STATIC_ASSERT(offsetof(WaterBudget, rings) == 12);
FL_STATIC_ASSERT(offsetof(WaterBudget, divisor) == 16);
FL_STATIC_ASSERT(offsetof(WaterBudget, capacity) == 20);
FL_STATIC_ASSERT(offsetof(WaterBudget, weight) == 24);
FL_STATIC_ASSERT(offsetof(WaterBudget, second) == 28);
FL_STATIC_ASSERT(offsetof(WaterBudget, second_weight) == 32);
FL_STATIC_ASSERT(offsetof(WaterBudget, pair_bytes) == 40);
typedef struct RingShare { float last; int32_t count; } RingShare; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RingShare) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(RingShare) == 4);
FL_STATIC_ASSERT(offsetof(RingShare, last) == 0);
FL_STATIC_ASSERT(offsetof(RingShare, count) == 4);
typedef struct WaterGuard { uint64_t revision; uint64_t last; double mean; double reason; int32_t fps; int32_t over; int32_t under; int32_t dwell; uint8_t tier; bool measured; } WaterGuard; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(WaterGuard) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(WaterGuard) == 8);
FL_STATIC_ASSERT(offsetof(WaterGuard, revision) == 0);
FL_STATIC_ASSERT(offsetof(WaterGuard, last) == 8);
FL_STATIC_ASSERT(offsetof(WaterGuard, mean) == 16);
FL_STATIC_ASSERT(offsetof(WaterGuard, reason) == 24);
FL_STATIC_ASSERT(offsetof(WaterGuard, fps) == 32);
FL_STATIC_ASSERT(offsetof(WaterGuard, over) == 36);
FL_STATIC_ASSERT(offsetof(WaterGuard, under) == 40);
FL_STATIC_ASSERT(offsetof(WaterGuard, dwell) == 44);
FL_STATIC_ASSERT(offsetof(WaterGuard, tier) == 48);
FL_STATIC_ASSERT(offsetof(WaterGuard, measured) == 49);
typedef struct WaterPicture { uint64_t serial; uint64_t revision; double cpu; double card; int32_t camera; bool seen; bool waits; } WaterPicture; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(WaterPicture) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(WaterPicture) == 8);
FL_STATIC_ASSERT(offsetof(WaterPicture, serial) == 0);
FL_STATIC_ASSERT(offsetof(WaterPicture, revision) == 8);
FL_STATIC_ASSERT(offsetof(WaterPicture, cpu) == 16);
FL_STATIC_ASSERT(offsetof(WaterPicture, card) == 24);
FL_STATIC_ASSERT(offsetof(WaterPicture, camera) == 32);
FL_STATIC_ASSERT(offsetof(WaterPicture, seen) == 36);
FL_STATIC_ASSERT(offsetof(WaterPicture, waits) == 37);
typedef struct RippleWay { uint64_t pairs; uint64_t bytes; int32_t why; bool card; } RippleWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RippleWay) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleWay) == 8);
FL_STATIC_ASSERT(offsetof(RippleWay, pairs) == 0);
FL_STATIC_ASSERT(offsetof(RippleWay, bytes) == 8);
FL_STATIC_ASSERT(offsetof(RippleWay, why) == 16);
FL_STATIC_ASSERT(offsetof(RippleWay, card) == 20);
typedef struct RippleWork { uint32_t rings; uint32_t asks; uint32_t askers; uint32_t draws; } RippleWork; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RippleWork) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleWork) == 4);
FL_STATIC_ASSERT(offsetof(RippleWork, rings) == 0);
FL_STATIC_ASSERT(offsetof(RippleWork, asks) == 4);
FL_STATIC_ASSERT(offsetof(RippleWork, askers) == 8);
FL_STATIC_ASSERT(offsetof(RippleWork, draws) == 12);
typedef struct RippleTimes { uint32_t rings; uint32_t asks; uint32_t askers; uint32_t draws; uint32_t most; double cpu; uint32_t cpu_count; double card; uint32_t card_count; uint64_t made; uint64_t used; uint64_t changed; uint64_t last_cpu; uint64_t last_card; bool taken; bool on_card; uint32_t choices; } RippleTimes; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(RippleTimes) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleTimes) == 8);
FL_STATIC_ASSERT(offsetof(RippleTimes, rings) == 0);
FL_STATIC_ASSERT(offsetof(RippleTimes, asks) == 4);
FL_STATIC_ASSERT(offsetof(RippleTimes, askers) == 8);
FL_STATIC_ASSERT(offsetof(RippleTimes, draws) == 12);
FL_STATIC_ASSERT(offsetof(RippleTimes, most) == 16);
FL_STATIC_ASSERT(offsetof(RippleTimes, cpu) == 24);
FL_STATIC_ASSERT(offsetof(RippleTimes, cpu_count) == 32);
FL_STATIC_ASSERT(offsetof(RippleTimes, card) == 40);
FL_STATIC_ASSERT(offsetof(RippleTimes, card_count) == 48);
FL_STATIC_ASSERT(offsetof(RippleTimes, made) == 56);
FL_STATIC_ASSERT(offsetof(RippleTimes, used) == 64);
FL_STATIC_ASSERT(offsetof(RippleTimes, changed) == 72);
FL_STATIC_ASSERT(offsetof(RippleTimes, last_cpu) == 80);
FL_STATIC_ASSERT(offsetof(RippleTimes, last_card) == 88);
FL_STATIC_ASSERT(offsetof(RippleTimes, taken) == 96);
FL_STATIC_ASSERT(offsetof(RippleTimes, on_card) == 97);
FL_STATIC_ASSERT(offsetof(RippleTimes, choices) == 100);
typedef struct RippleKind { uint32_t rings; uint32_t asks; uint32_t askers; uint32_t draws; uint32_t most; } RippleKind; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(RippleKind) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleKind) == 4);
FL_STATIC_ASSERT(offsetof(RippleKind, rings) == 0);
FL_STATIC_ASSERT(offsetof(RippleKind, asks) == 4);
FL_STATIC_ASSERT(offsetof(RippleKind, askers) == 8);
FL_STATIC_ASSERT(offsetof(RippleKind, draws) == 12);
FL_STATIC_ASSERT(offsetof(RippleKind, most) == 16);
typedef struct RippleChoice { double cpu; double card; uint32_t cpu_count; uint32_t card_count; int32_t why; bool on_card; } RippleChoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RippleChoice) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleChoice) == 8);
FL_STATIC_ASSERT(offsetof(RippleChoice, cpu) == 0);
FL_STATIC_ASSERT(offsetof(RippleChoice, card) == 8);
FL_STATIC_ASSERT(offsetof(RippleChoice, cpu_count) == 16);
FL_STATIC_ASSERT(offsetof(RippleChoice, card_count) == 20);
FL_STATIC_ASSERT(offsetof(RippleChoice, why) == 24);
FL_STATIC_ASSERT(offsetof(RippleChoice, on_card) == 28);
typedef struct RipplePart { uint32_t first; uint32_t count; } RipplePart; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(RipplePart) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(RipplePart) == 4);
FL_STATIC_ASSERT(offsetof(RipplePart, first) == 0);
FL_STATIC_ASSERT(offsetof(RipplePart, count) == 4);
typedef struct RippleSeat { int32_t slot; bool same; } RippleSeat; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RippleSeat) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleSeat) == 4);
FL_STATIC_ASSERT(offsetof(RippleSeat, slot) == 0);
FL_STATIC_ASSERT(offsetof(RippleSeat, same) == 4);
typedef struct RippleSlot { bool there; bool same; uint64_t fence; } RippleSlot; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(RippleSlot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleSlot) == 8);
FL_STATIC_ASSERT(offsetof(RippleSlot, there) == 0);
FL_STATIC_ASSERT(offsetof(RippleSlot, same) == 1);
FL_STATIC_ASSERT(offsetof(RippleSlot, fence) == 8);
typedef struct RippleSpan { uint32_t x; uint32_t y; uint32_t wide; } RippleSpan; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(RippleSpan) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(RippleSpan) == 4);
FL_STATIC_ASSERT(offsetof(RippleSpan, x) == 0);
FL_STATIC_ASSERT(offsetof(RippleSpan, y) == 4);
FL_STATIC_ASSERT(offsetof(RippleSpan, wide) == 8);
typedef struct WaterDraw { bool water; bool falls; bool flows; bool debug; bool inside; float rapid; float flow_x; float flow_z; float foam; } WaterDraw; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(WaterDraw) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WaterDraw) == 4);
FL_STATIC_ASSERT(offsetof(WaterDraw, water) == 0);
FL_STATIC_ASSERT(offsetof(WaterDraw, falls) == 1);
FL_STATIC_ASSERT(offsetof(WaterDraw, flows) == 2);
FL_STATIC_ASSERT(offsetof(WaterDraw, debug) == 3);
FL_STATIC_ASSERT(offsetof(WaterDraw, inside) == 4);
FL_STATIC_ASSERT(offsetof(WaterDraw, rapid) == 8);
FL_STATIC_ASSERT(offsetof(WaterDraw, flow_x) == 12);
FL_STATIC_ASSERT(offsetof(WaterDraw, flow_z) == 16);
FL_STATIC_ASSERT(offsetof(WaterDraw, foam) == 20);
typedef struct SheetPoint { float x; float y; float z; float u; float v; float shore; } SheetPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SheetPoint) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SheetPoint) == 4);
FL_STATIC_ASSERT(offsetof(SheetPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(SheetPoint, y) == 4);
FL_STATIC_ASSERT(offsetof(SheetPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(SheetPoint, u) == 12);
FL_STATIC_ASSERT(offsetof(SheetPoint, v) == 16);
FL_STATIC_ASSERT(offsetof(SheetPoint, shore) == 20);
typedef struct FallPoint { float x; float y; float z; float nx; float ny; float nz; float foam; float u; float v; } FallPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FallPoint) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(FallPoint) == 4);
FL_STATIC_ASSERT(offsetof(FallPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(FallPoint, y) == 4);
FL_STATIC_ASSERT(offsetof(FallPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(FallPoint, nx) == 12);
FL_STATIC_ASSERT(offsetof(FallPoint, ny) == 16);
FL_STATIC_ASSERT(offsetof(FallPoint, nz) == 20);
FL_STATIC_ASSERT(offsetof(FallPoint, foam) == 24);
FL_STATIC_ASSERT(offsetof(FallPoint, u) == 28);
FL_STATIC_ASSERT(offsetof(FallPoint, v) == 32);
typedef struct WaterWind { float east; float north; float gust; float takes; } WaterWind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WaterWind) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(WaterWind) == 4);
FL_STATIC_ASSERT(offsetof(WaterWind, east) == 0);
FL_STATIC_ASSERT(offsetof(WaterWind, north) == 4);
FL_STATIC_ASSERT(offsetof(WaterWind, gust) == 8);
FL_STATIC_ASSERT(offsetof(WaterWind, takes) == 12);
typedef struct WaterGust { double x; double z; double radius; WaterWind wind; float share; } WaterGust; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WaterGust) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(WaterGust) == 8);
FL_STATIC_ASSERT(offsetof(WaterGust, x) == 0);
FL_STATIC_ASSERT(offsetof(WaterGust, z) == 8);
FL_STATIC_ASSERT(offsetof(WaterGust, radius) == 16);
FL_STATIC_ASSERT(offsetof(WaterGust, wind) == 24);
FL_STATIC_ASSERT(offsetof(WaterGust, share) == 40);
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
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_WaterBudget
#define FL_TYPE_fl_arr_WaterBudget
typedef struct { WaterBudget *ptr; int64_t len; } fl_arr_WaterBudget;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WaterBudget) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WaterGuard
#define FL_TYPE_fl_arr_WaterGuard
typedef struct { WaterGuard *ptr; int64_t len; } fl_arr_WaterGuard;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WaterGuard) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WaterPicture
#define FL_TYPE_fl_arr_WaterPicture
typedef struct { WaterPicture *ptr; int64_t len; } fl_arr_WaterPicture;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WaterPicture) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RippleTimes
#define FL_TYPE_fl_arr_RippleTimes
typedef struct { RippleTimes *ptr; int64_t len; } fl_arr_RippleTimes;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RippleTimes) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RipplePart
#define FL_TYPE_fl_arr_RipplePart
typedef struct { RipplePart *ptr; int64_t len; } fl_arr_RipplePart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RipplePart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RippleSlot
#define FL_TYPE_fl_arr_RippleSlot
typedef struct { RippleSlot *ptr; int64_t len; } fl_arr_RippleSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RippleSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RippleSpan
#define FL_TYPE_fl_arr_RippleSpan
typedef struct { RippleSpan *ptr; int64_t len; } fl_arr_RippleSpan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RippleSpan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SheetPoint
#define FL_TYPE_fl_arr_SheetPoint
typedef struct { SheetPoint *ptr; int64_t len; } fl_arr_SheetPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SheetPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FallPoint
#define FL_TYPE_fl_arr_FallPoint
typedef struct { FallPoint *ptr; int64_t len; } fl_arr_FallPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FallPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WaterGust
#define FL_TYPE_fl_arr_WaterGust
typedef struct { WaterGust *ptr; int64_t len; } fl_arr_WaterGust;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WaterGust) == FL_ALIGNOF(int64_t));
#endif
WaterBudget nemi_fdg_water_budget(int32_t tier);
float nemi_fdg_water_mark(int32_t tier);
float nemi_fdg_water_mark_of(float foot);
uint64_t nemi_fdg_water_pair_bytes(int32_t w, int32_t h, int32_t a, int32_t b);
bool nemi_fdg_water_room_for_two(int32_t fps, double cost, bool measured);
void nemi_fdg_water_fade_from(fl_arr_int fade, int32_t divisor);
void nemi_fdg_water_fade_on(fl_arr_int fade, int32_t divisor);
float nemi_fdg_water_fade_weight(int32_t step);
bool nemi_fdg_water_faded(fl_arr_int fade);
int32_t nemi_fdg_water_still(fl_arr_WaterBudget b, fl_arr_int fade);
int32_t nemi_fdg_water_go(fl_arr_WaterBudget b, fl_arr_int fade, int32_t at, int32_t tier, bool fades, uint64_t two);
RingShare nemi_fdg_water_share(float capacity);
RingShare nemi_fdg_water_share_at(float capacity, int64_t rings, double x, double z, double west, double east, double south, double north);
void nemi_fdg_water_guard_for(fl_arr_WaterGuard g, int32_t fps);
bool nemi_fdg_water_watch(fl_arr_WaterGuard g, uint64_t serial, uint64_t revision, double cpu, double card, bool seen);
int32_t nemi_fdg_water_ready(fl_arr_WaterPicture all, int32_t n);
bool nemi_fdg_water_wait(fl_arr_WaterPicture all, int32_t n, uint64_t last, WaterPicture p);
bool nemi_fdg_water_told(fl_arr_WaterPicture all, int32_t n, uint64_t serial, double card);
int32_t nemi_fdg_ripple_mode(fl_str s);
fl_arr_str nemi_fdg_ripple_mode_names(void);
fl_arr_str nemi_fdg_ripple_why_names(void);
bool nemi_fdg_ripple_proven(fl_str card);
bool nemi_fdg_ripple_asks(int32_t mode, bool proven);
RippleWay nemi_fdg_ripple_way(int32_t mode, bool proven, bool there, bool slot, RippleWork w, float cpu, float card);
bool nemi_fdg_ripple_record(fl_arr_RippleTimes all, uint64_t now, RippleKind k, bool card, double ms, uint64_t seen);
RippleChoice nemi_fdg_ripple_choose(fl_arr_RippleTimes all, uint64_t now, RippleKind k);
int32_t nemi_fdg_ripple_pack(fl_arr_f32 rings, fl_arr_f32 shapes, fl_arr_f32 points, int32_t used, fl_arr_RipplePart parts, int32_t packs, fl_arr_int seats, fl_arr_RipplePart a7);
RippleSeat nemi_fdg_ripple_slot(fl_arr_RippleSlot all, uint64_t now, uint64_t done);
int32_t nemi_fdg_ripple_changes(fl_arr_f32 old, fl_arr_f32 points, fl_arr_RippleSpan a2);
int32_t nemi_fdg_water_mode(fl_str s);
fl_arr_str nemi_fdg_water_mode_names(void);
fl_arr_str nemi_fdg_water_why_names(void);
bool nemi_fdg_water_proven(int32_t what, fl_str card);
int32_t nemi_fdg_water_why(int32_t mode, bool gles, bool diagnostic, bool weak, bool proven);
int32_t nemi_fdg_water_waits(int32_t waves, int32_t light, bool both_proven);
bool nemi_fdg_water_lite(WaterDraw d);
int32_t nemi_fdg_ripples_to_front(fl_arr_f32 rings, fl_arr_f32 shapes);
bool nemi_fdg_water_follows(int64_t first, int64_t count, int64_t next, int64_t more, int64_t all);
bool nemi_fdg_water_same_plane(float y, float mirror, float tolerance);
bool nemi_fdg_water_box(fl_arr_SheetPoint points, fl_arr_u32 corners, int64_t first, int64_t count, fl_arr_f32 a4);
bool nemi_fdg_water_box_seen(fl_arr_f32 b, fl_arr_f32 model, fl_arr_f32 view, bool half);
bool nemi_fdg_scene_water_bounds(int32_t kind, fl_arr_Fix place, fl_arr_Fix nodes, fl_arr_f64 a3);
bool nemi_fdg_scene_water_bounds_float(int32_t kind, fl_arr_Float place, fl_arr_Float nodes, fl_arr_f64 a3);
bool nemi_fdg_scene_water_within(fl_arr_f64 b, double x, double z, double distance);
int32_t nemi_fdg_scene_water_detail(double d, double middle, double far, double slack, int32_t before, float budget);
double nemi_fdg_scene_water_anchor(double camera, double radius);
bool nemi_fdg_scene_fall_beyond(fl_arr_Fix points, Fix axis_x, Fix axis_z, bool foot, float far, Fix level, fl_arr_Fix a6);
bool nemi_fdg_scene_fall_beyond_float(fl_arr_Float points, Float axis_x, Float axis_z, bool foot, float far, Float level, fl_arr_Float a6);
bool nemi_fdg_scene_fall_fit(int32_t kind, fl_arr_Fix place, fl_arr_Fix nodes, bool river, fl_arr_Fix p, Fix axis_x, Fix axis_z, float blend, bool inside);
bool nemi_fdg_scene_fall_fit_float(int32_t kind, fl_arr_Float place, fl_arr_Float nodes, bool river, fl_arr_Float p, Float axis_x, Float axis_z, float blend, bool inside);
void nemi_fdg_scene_fall_seam(fl_arr_FallPoint points, int32_t steps, bool foot);
WaterWind nemi_fdg_scene_wind_sane(WaterWind w);
bool nemi_fdg_scene_wind_good(WaterGust g);
WaterWind nemi_fdg_scene_wind(WaterWind base, fl_arr_WaterGust gusts, double x, double z);
float nemi_fdg_scene_sunk(double depth);
float nemi_fdg_scene_sunk_light(double depth, float absorbs);
static inline S_real_Fix fl_in_Fix(Fix v) { S_real_Fix r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Fix) == sizeof(S_real_Fix));
static inline S_real_Float fl_in_Float(Float v) { S_real_Float r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Float) == sizeof(S_real_Float));
static inline WaterBudget fl_out_WaterBudget(S_water_budget_WaterBudget v) { WaterBudget r; memcpy(&r, &v, sizeof r); return r; }
static inline RingShare fl_out_RingShare(S_water_budget_RingShare v) { RingShare r; memcpy(&r, &v, sizeof r); return r; }
static inline S_water_budget_WaterPicture fl_in_WaterPicture(WaterPicture v) { S_water_budget_WaterPicture r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(WaterPicture) == sizeof(S_water_budget_WaterPicture));
static inline RippleWay fl_out_RippleWay(S_ripple_plan_RippleWay v) { RippleWay r; memcpy(&r, &v, sizeof r); return r; }
static inline S_ripple_plan_RippleWork fl_in_RippleWork(RippleWork v) { S_ripple_plan_RippleWork r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(RippleWork) == sizeof(S_ripple_plan_RippleWork));
static inline S_ripple_plan_RippleKind fl_in_RippleKind(RippleKind v) { S_ripple_plan_RippleKind r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(RippleKind) == sizeof(S_ripple_plan_RippleKind));
static inline RippleChoice fl_out_RippleChoice(S_ripple_plan_RippleChoice v) { RippleChoice r; memcpy(&r, &v, sizeof r); return r; }
static inline RippleSeat fl_out_RippleSeat(S_ripple_plan_RippleSeat v) { RippleSeat r; memcpy(&r, &v, sizeof r); return r; }
static inline S_water_looks_WaterDraw fl_in_WaterDraw(WaterDraw v) { S_water_looks_WaterDraw r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(WaterDraw) == sizeof(S_water_looks_WaterDraw));
static inline WaterWind fl_out_WaterWind(S_water_scene_WaterWind v) { WaterWind r; memcpy(&r, &v, sizeof r); return r; }
static inline S_water_scene_WaterWind fl_in_WaterWind(WaterWind v) { S_water_scene_WaterWind r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(WaterWind) == sizeof(S_water_scene_WaterWind));
static inline S_water_scene_WaterGust fl_in_WaterGust(WaterGust v) { S_water_scene_WaterGust r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(WaterGust) == sizeof(S_water_scene_WaterGust));
__attribute__((visibility("default"))) WaterBudget nemi_fdg_water_budget(int32_t fl_a0) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_water_budget_WaterBudget x = f_budget_water((int32_t)(fl_a0));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_WaterBudget(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		WaterBudget none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		S_water_budget_WaterBudget x = f_budget_water(q0);
		tn_lib_ok();
		WaterBudget r = fl_out_WaterBudget(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	WaterBudget r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_water_mark(int32_t fl_a0) {
	{
		tn_lib_ok(); // a short call
		float x = f_mark_water((int32_t)(fl_a0));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) float nemi_fdg_water_mark_of(float fl_a0) {
	{
		tn_lib_ok(); // a short call
		float x = f_mark_of_water((float)(fl_a0));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) uint64_t nemi_fdg_water_pair_bytes(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint64_t x = f_pair_bytes_water((int32_t)(fl_a0), (int32_t)(fl_a1), (int32_t)(fl_a2), (int32_t)(fl_a3));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (uint64_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		uint64_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		uint64_t x = f_pair_bytes_water(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_water_room_for_two(int32_t fl_a0, double fl_a1, bool fl_a2) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_room_for_two_water((int32_t)(fl_a0), (double)(fl_a1), (uint8_t)((fl_a2) != 0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) void nemi_fdg_water_fade_from(fl_arr_int fl_a0, int32_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_fade_from_water(&s0, (int32_t)(fl_a1));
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
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		f_fade_from_water(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_water_fade_on(fl_arr_int fl_a0, int32_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_fade_on_water(&s0, (int32_t)(fl_a1));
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
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		f_fade_on_water(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) float nemi_fdg_water_fade_weight(int32_t fl_a0) {
	{
		tn_lib_ok(); // a short call
		float x = f_fade_weight_water((int32_t)(fl_a0));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_water_faded(fl_arr_int fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_faded_water(&s0);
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
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		uint8_t x = f_faded_water(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_water_still(fl_arr_WaterBudget fl_a0, fl_arr_int fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_water_budget_WaterBudget));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		int32_t x = f_still_water(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_water_go(fl_arr_WaterBudget fl_a0, fl_arr_int fl_a1, int32_t fl_a2, int32_t fl_a3, bool fl_a4, uint64_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		uint64_t q5 = (uint64_t)(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_water_budget_WaterBudget));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		int32_t x = f_go_water(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) RingShare nemi_fdg_water_share(float fl_a0) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_water_budget_RingShare x = f_share_water((float)(fl_a0));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_RingShare(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		RingShare none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		S_water_budget_RingShare x = f_share_water(q0);
		tn_lib_ok();
		RingShare r = fl_out_RingShare(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	RingShare r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) RingShare nemi_fdg_water_share_at(float fl_a0, int64_t fl_a1, double fl_a2, double fl_a3, double fl_a4, double fl_a5, double fl_a6, double fl_a7) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_water_budget_RingShare x = f_share_at_water((float)(fl_a0), (int64_t)(fl_a1), (double)(fl_a2), (double)(fl_a3), (double)(fl_a4), (double)(fl_a5), (double)(fl_a6), (double)(fl_a7));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_RingShare(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		RingShare none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		double q2 = (double)(fl_a2);
		double q3 = (double)(fl_a3);
		double q4 = (double)(fl_a4);
		double q5 = (double)(fl_a5);
		double q6 = (double)(fl_a6);
		double q7 = (double)(fl_a7);
		S_water_budget_RingShare x = f_share_at_water(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		RingShare r = fl_out_RingShare(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	RingShare r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_water_guard_for(fl_arr_WaterGuard fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_water_budget_WaterGuard));
		f_guard_for_water(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_water_watch(fl_arr_WaterGuard fl_a0, uint64_t fl_a1, uint64_t fl_a2, double fl_a3, double fl_a4, bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		double q3 = (double)(fl_a3);
		double q4 = (double)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_water_budget_WaterGuard));
		uint8_t x = f_watch_water(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_water_ready(fl_arr_WaterPicture fl_a0, int32_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_ready_water(&s0, (int32_t)(fl_a1));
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
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_water_budget_WaterPicture));
		int32_t x = f_ready_water(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_water_wait(fl_arr_WaterPicture fl_a0, int32_t fl_a1, uint64_t fl_a2, WaterPicture fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		S_water_budget_WaterPicture q3 = fl_in_WaterPicture(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_water_budget_WaterPicture));
		uint8_t x = f_wait_water(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_water_told(fl_arr_WaterPicture fl_a0, int32_t fl_a1, uint64_t fl_a2, double fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		double q3 = (double)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_water_budget_WaterPicture));
		uint8_t x = f_told_water(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_ripple_mode(fl_str fl_a0) {
	if (TN_LIKELY(tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_ok(); // a short call
		int32_t x = f_ripple_mode((tn_str *)&s0);
		return (int32_t)(x);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_ripple_mode(q0);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_ripple_mode_names(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_ripple_mode_names();
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_ripple_why_names(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_ripple_why_names();
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_ripple_proven(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_ripple_proven(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_ripple_asks(int32_t fl_a0, bool fl_a1) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_ripple_asks((int32_t)(fl_a0), (uint8_t)((fl_a1) != 0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) RippleWay nemi_fdg_ripple_way(int32_t fl_a0, bool fl_a1, bool fl_a2, bool fl_a3, RippleWork fl_a4, float fl_a5, float fl_a6) {
	{
		tn_lib_ok(); // a short call
		S_ripple_plan_RippleWay x = f_ripple_way((int32_t)(fl_a0), (uint8_t)((fl_a1) != 0), (uint8_t)((fl_a2) != 0), (uint8_t)((fl_a3) != 0), fl_in_RippleWork(fl_a4), (float)(fl_a5), (float)(fl_a6));
		return fl_out_RippleWay(x);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_ripple_record(fl_arr_RippleTimes fl_a0, uint64_t fl_a1, RippleKind fl_a2, bool fl_a3, double fl_a4, uint64_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		S_ripple_plan_RippleKind q2 = fl_in_RippleKind(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		double q4 = (double)(fl_a4);
		uint64_t q5 = (uint64_t)(fl_a5);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_ripple_plan_RippleTimes));
		uint8_t x = f_ripple_record(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) RippleChoice nemi_fdg_ripple_choose(fl_arr_RippleTimes fl_a0, uint64_t fl_a1, RippleKind fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		S_ripple_plan_RippleKind q2 = fl_in_RippleKind(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_ripple_plan_RippleTimes));
		S_ripple_plan_RippleChoice x = f_ripple_choose(q0, q1, q2);
		tn_lib_ok();
		RippleChoice r = fl_out_RippleChoice(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	RippleChoice r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_ripple_pack(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, int32_t fl_a3, fl_arr_RipplePart fl_a4, int32_t fl_a5, fl_arr_int fl_a6, fl_arr_RipplePart fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_ripple_plan_RipplePart));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_ripple_plan_RipplePart));
		int32_t x = f_ripple_pack(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) RippleSeat nemi_fdg_ripple_slot(fl_arr_RippleSlot fl_a0, uint64_t fl_a1, uint64_t fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_ripple_plan_RippleSeat x = f_ripple_slot(&s0, (uint64_t)(fl_a1), (uint64_t)(fl_a2));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_RippleSeat(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		RippleSeat none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_ripple_plan_RippleSlot));
		S_ripple_plan_RippleSeat x = f_ripple_slot(q0, q1, q2);
		tn_lib_ok();
		RippleSeat r = fl_out_RippleSeat(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	RippleSeat r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_ripple_changes(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_RippleSpan fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_ripple_plan_RippleSpan));
		int32_t x = f_ripple_spans_water(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_water_mode(fl_str fl_a0) {
	if (TN_LIKELY(tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_ok(); // a short call
		int32_t x = f_water_mode((tn_str *)&s0);
		return (int32_t)(x);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_water_mode(q0);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_water_mode_names(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_water_mode_names();
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_water_why_names(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_water_why_names();
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_water_proven(int32_t fl_a0, fl_str fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t x = f_water_proven(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_water_why(int32_t fl_a0, bool fl_a1, bool fl_a2, bool fl_a3, bool fl_a4) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_water_why((int32_t)(fl_a0), (uint8_t)((fl_a1) != 0), (uint8_t)((fl_a2) != 0), (uint8_t)((fl_a3) != 0), (uint8_t)((fl_a4) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_water_waits(int32_t fl_a0, int32_t fl_a1, bool fl_a2) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_water_waits((int32_t)(fl_a0), (int32_t)(fl_a1), (uint8_t)((fl_a2) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_water_lite(WaterDraw fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_water_lite(fl_in_WaterDraw(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_ripples_to_front(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_ripples_to_front(&s0, &s1);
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
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		int32_t x = f_ripples_to_front(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_water_follows(int64_t fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3, int64_t fl_a4) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_water_follows((int64_t)(fl_a0), (int64_t)(fl_a1), (int64_t)(fl_a2), (int64_t)(fl_a3), (int64_t)(fl_a4));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_water_same_plane(float fl_a0, float fl_a1, float fl_a2) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_water_same_plane((float)(fl_a0), (float)(fl_a1), (float)(fl_a2));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_water_box(fl_arr_SheetPoint fl_a0, fl_arr_u32 fl_a1, int64_t fl_a2, int64_t fl_a3, fl_arr_f32 fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_water_box(&s0, &s1, (int64_t)(fl_a2), (int64_t)(fl_a3), &s4);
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
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_water_sheet_SheetPoint));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		uint8_t x = f_water_box(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_water_box_seen(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		uint8_t x = f_water_box_seen(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_scene_water_bounds(int32_t fl_a0, fl_arr_Fix fl_a1, fl_arr_Fix fl_a2, fl_arr_f64 fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len))) {
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_scene_bounds((int32_t)(fl_a0), &s1, &s2, &s3);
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
		int32_t q0 = (int32_t)(fl_a0);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Fix));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Fix));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		uint8_t x = f_scene_bounds(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_scene_water_bounds_float(int32_t fl_a0, fl_arr_Float fl_a1, fl_arr_Float fl_a2, fl_arr_f64 fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len))) {
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_scene_bounds_float((int32_t)(fl_a0), &s1, &s2, &s3);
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
		int32_t q0 = (int32_t)(fl_a0);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		uint8_t x = f_scene_bounds_float(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_scene_water_within(fl_arr_f64 fl_a0, double fl_a1, double fl_a2, double fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_scene_within(&s0, (double)(fl_a1), (double)(fl_a2), (double)(fl_a3));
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
		double q1 = (double)(fl_a1);
		double q2 = (double)(fl_a2);
		double q3 = (double)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(double));
		uint8_t x = f_scene_within(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_scene_water_detail(double fl_a0, double fl_a1, double fl_a2, double fl_a3, int32_t fl_a4, float fl_a5) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_scene_detail((double)(fl_a0), (double)(fl_a1), (double)(fl_a2), (double)(fl_a3), (int32_t)(fl_a4), (float)(fl_a5));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) double nemi_fdg_scene_water_anchor(double fl_a0, double fl_a1) {
	{
		tn_lib_ok(); // a short call
		double x = f_scene_anchor((double)(fl_a0), (double)(fl_a1));
		return (double)(x);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_scene_fall_beyond(fl_arr_Fix fl_a0, Fix fl_a1, Fix fl_a2, bool fl_a3, float fl_a4, Fix fl_a5, fl_arr_Fix fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_real_Fix q1 = fl_in_Fix(fl_a1);
		S_real_Fix q2 = fl_in_Fix(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		float q4 = (float)(fl_a4);
		S_real_Fix q5 = fl_in_Fix(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Fix));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_real_Fix));
		uint8_t x = f_fall_beyond(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) bool nemi_fdg_scene_fall_beyond_float(fl_arr_Float fl_a0, Float fl_a1, Float fl_a2, bool fl_a3, float fl_a4, Float fl_a5, fl_arr_Float fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_real_Float q1 = fl_in_Float(fl_a1);
		S_real_Float q2 = fl_in_Float(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		float q4 = (float)(fl_a4);
		S_real_Float q5 = fl_in_Float(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_real_Float));
		uint8_t x = f_fall_beyond_float(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) bool nemi_fdg_scene_fall_fit(int32_t fl_a0, fl_arr_Fix fl_a1, fl_arr_Fix fl_a2, bool fl_a3, fl_arr_Fix fl_a4, Fix fl_a5, Fix fl_a6, float fl_a7, bool fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		S_real_Fix q5 = fl_in_Fix(fl_a5);
		S_real_Fix q6 = fl_in_Fix(fl_a6);
		float q7 = (float)(fl_a7);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Fix));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Fix));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_real_Fix));
		uint8_t x = f_fall_fit(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) bool nemi_fdg_scene_fall_fit_float(int32_t fl_a0, fl_arr_Float fl_a1, fl_arr_Float fl_a2, bool fl_a3, fl_arr_Float fl_a4, Float fl_a5, Float fl_a6, float fl_a7, bool fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		S_real_Float q5 = fl_in_Float(fl_a5);
		S_real_Float q6 = fl_in_Float(fl_a6);
		float q7 = (float)(fl_a7);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_real_Float));
		uint8_t x = f_fall_fit_float(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) void nemi_fdg_scene_fall_seam(fl_arr_FallPoint fl_a0, int32_t fl_a1, bool fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_fall_seam(&s0, (int32_t)(fl_a1), (uint8_t)((fl_a2) != 0));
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
		int32_t q1 = (int32_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_water_sheet_FallPoint));
		f_fall_seam(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) WaterWind nemi_fdg_scene_wind_sane(WaterWind fl_a0) {
	{
		tn_lib_ok(); // a short call
		S_water_scene_WaterWind x = f_wind_sane(fl_in_WaterWind(fl_a0));
		return fl_out_WaterWind(x);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_scene_wind_good(WaterGust fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_wind_good(fl_in_WaterGust(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) WaterWind nemi_fdg_scene_wind(WaterWind fl_a0, fl_arr_WaterGust fl_a1, double fl_a2, double fl_a3) {
	if (TN_LIKELY(tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_ok(); // a short call
		S_water_scene_WaterWind x = f_scene_wind(fl_in_WaterWind(fl_a0), &s1, (double)(fl_a2), (double)(fl_a3));
		return fl_out_WaterWind(x);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_water_scene_WaterWind q0 = fl_in_WaterWind(fl_a0);
		double q2 = (double)(fl_a2);
		double q3 = (double)(fl_a3);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_water_scene_WaterGust));
		S_water_scene_WaterWind x = f_scene_wind(q0, q1, q2, q3);
		tn_lib_ok();
		WaterWind r = fl_out_WaterWind(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	WaterWind r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_scene_sunk(double fl_a0) {
	{
		tn_lib_ok(); // a short call
		float x = f_scene_sunk((double)(fl_a0));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) float nemi_fdg_scene_sunk_light(double fl_a0, float fl_a1) {
	{
		tn_lib_ok(); // a short call
		float x = f_scene_sunk_light((double)(fl_a0), (float)(fl_a1));
		return (float)(x);
	}
}
