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
typedef struct S_game_data_TextSpot S_game_data_TextSpot;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_overlay_look_OverlayTint S_overlay_look_OverlayTint;
typedef struct S_overlay_look_OverlayStyle S_overlay_look_OverlayStyle;
typedef struct S_overlay_look_OverlayEvent S_overlay_look_OverlayEvent;
typedef struct S_overlay_look_OverlayRow S_overlay_look_OverlayRow;
typedef struct S_overlay_rules_OverlayKind S_overlay_rules_OverlayKind;
typedef struct S_overlay_rules_OverlayThing S_overlay_rules_OverlayThing;
typedef struct S_overlay_rules_OverlayFilter S_overlay_rules_OverlayFilter;
typedef struct S_overlay_rules_OverlayTest S_overlay_rules_OverlayTest;
typedef struct S_overlay_rules_OverlayParts S_overlay_rules_OverlayParts;
typedef struct S_overlay_rules_OverlayNow S_overlay_rules_OverlayNow;
typedef struct S_overlay_rules_Known S_overlay_rules_Known;
typedef struct S_overlay_rules_OverlayScene S_overlay_rules_OverlayScene;
typedef struct S_overlay_rules_OverlayFade S_overlay_rules_OverlayFade;
typedef struct S_overlay_rules_OverlaySpot S_overlay_rules_OverlaySpot;
typedef struct S_overlay_rules_OverlayPopup S_overlay_rules_OverlayPopup;
typedef struct S_overlay_rules_OverlayBounty S_overlay_rules_OverlayBounty;
typedef struct S_overlay_rules_OverlayNews S_overlay_rules_OverlayNews;
typedef struct S_overlay_rules_OverlayLeft S_overlay_rules_OverlayLeft;
typedef struct S_overlay_rules_Sight S_overlay_rules_Sight;
typedef struct S_overlay_rules_OverlayFacts S_overlay_rules_OverlayFacts;
typedef struct S_vec3 S_vec3;
typedef struct { int32_t tag; } tn_enum;
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_game_data_TextSpot { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data_TextSpot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f3) == 12, "layout");
_Static_assert(sizeof(struct S_game_data_TextSpot) == 16, "layout");
#endif
struct S_overlay_look_OverlayTint { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_OverlayTint) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayTint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayTint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayTint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayTint, f3) == 12, "layout");
_Static_assert(sizeof(struct S_overlay_look_OverlayTint) == 16, "layout");
#endif
struct S_overlay_look_OverlayStyle { S_overlay_look_OverlayTint f0; S_overlay_look_OverlayTint f1; S_overlay_look_OverlayTint f2; S_overlay_look_OverlayTint f3; S_overlay_look_OverlayTint f4; S_overlay_look_OverlayTint f5; S_overlay_look_OverlayTint f6; S_overlay_look_OverlayTint f7; S_overlay_look_OverlayTint f8; S_overlay_look_OverlayTint f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; float f16; float f17; float f18; float f19; float f20; float f21; float f22; float f23; float f24; float f25; float f26; float f27; float f28; float f29; float f30; float f31; float f32; float f33; float f34; float f35; int32_t f36; int32_t f37; int32_t f38; int32_t f39; int32_t f40; int32_t f41; int32_t f42; int32_t f43; int32_t f44; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_OverlayStyle) + 7) / 8 == 38, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f3) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f4) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f5) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f6) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f7) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f8) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f9) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f10) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f11) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f12) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f13) == 172, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f14) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f15) == 180, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f16) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f17) == 188, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f18) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f19) == 196, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f20) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f21) == 204, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f22) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f23) == 212, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f24) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f25) == 220, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f26) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f27) == 228, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f28) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f29) == 236, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f30) == 240, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f31) == 244, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f32) == 248, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f33) == 252, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f34) == 256, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f35) == 260, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f36) == 264, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f37) == 268, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f38) == 272, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f39) == 276, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f40) == 280, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f41) == 284, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f42) == 288, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f43) == 292, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayStyle, f44) == 296, "layout");
_Static_assert(sizeof(struct S_overlay_look_OverlayStyle) == 300, "layout");
#endif
struct S_overlay_look_OverlayEvent { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_OverlayEvent) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayEvent, f8) == 32, "layout");
_Static_assert(sizeof(struct S_overlay_look_OverlayEvent) == 36, "layout");
#endif
struct S_overlay_look_OverlayRow { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; float f7; float f8; float f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; float f14; float f15; float f16; int32_t f17; float f18; float f19; float f20; int32_t f21; int32_t f22; int32_t f23; float f24; float f25; float f26; int32_t f27; float f28; float f29; float f30; int32_t f31; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_OverlayRow) + 7) / 8 == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f14) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f15) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f16) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f17) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f18) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f19) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f20) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f21) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f22) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f23) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f24) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f25) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f26) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f27) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f28) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f29) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f30) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_OverlayRow, f31) == 124, "layout");
_Static_assert(sizeof(struct S_overlay_look_OverlayRow) == 128, "layout");
#endif
struct S_overlay_rules_OverlayKind { int64_t f0; float f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayKind) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayKind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayKind, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayKind, f2) == 12, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayKind) == 16, "layout");
#endif
struct S_overlay_rules_OverlayThing { S_vec3 f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayThing) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayThing, f10) == 48, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayThing) == 52, "layout");
#endif
struct S_overlay_rules_OverlayFilter { int64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; float f8; float f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayFilter) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFilter, f9) == 40, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayFilter) == 48, "layout");
#endif
struct S_overlay_rules_OverlayTest { S_overlay_rules_OverlayFilter f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; float f10; float f11; float f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayTest) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f2) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f3) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f4) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f5) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f6) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f7) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f8) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f9) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f10) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayTest, f12) == 92, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayTest) == 96, "layout");
#endif
struct S_overlay_rules_OverlayParts { S_overlay_rules_OverlayFilter f0; S_overlay_rules_OverlayFilter f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayParts) + 7) / 8 == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayParts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayParts, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayParts, f2) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayParts, f3) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayParts, f4) == 104, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayParts) == 112, "layout");
#endif
struct S_overlay_rules_OverlayNow { double f0; int64_t f1; S_vec3 f2; S_vec3 f3; S_vec3 f4; S_vec3 f5; float f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayNow) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f5) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f6) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f7) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f8) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f9) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f11) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f12) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f13) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f14) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNow, f15) == 100, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayNow) == 104, "layout");
#endif
struct S_overlay_rules_OverlayScene { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayScene) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayScene, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayScene, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayScene, f2) == 8, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayScene) == 12, "layout");
#endif
struct S_overlay_rules_OverlayFade { double f0; double f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayFade) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFade, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFade, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFade, f2) == 16, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayFade) == 24, "layout");
#endif
struct S_overlay_rules_OverlaySpot { S_vec3 f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlaySpot) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f13) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f14) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlaySpot, f15) == 68, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlaySpot) == 72, "layout");
#endif
struct S_overlay_rules_OverlayPopup { double f0; int64_t f1; S_vec3 f2; float f3; float f4; float f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayPopup) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayPopup, f12) == 64, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayPopup) == 72, "layout");
#endif
struct S_overlay_rules_OverlayBounty { int64_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayBounty) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayBounty, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayBounty, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayBounty, f2) == 12, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayBounty) == 16, "layout");
#endif
struct S_overlay_rules_OverlayNews { int64_t f0; int64_t f1; S_vec3 f2; float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayNews) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f13) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayNews, f14) == 72, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayNews) == 80, "layout");
#endif
struct S_overlay_rules_OverlayLeft { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayLeft) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayLeft, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayLeft, f1) == 4, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayLeft) == 8, "layout");
#endif
struct S_overlay_rules_OverlayFacts { int64_t f0; double f1; double f2; double f3; double f4; double f5; int32_t f6; int32_t f7; float f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_rules_OverlayFacts) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f7) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f9) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f10) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f11) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f12) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f13) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f14) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f15) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_OverlayFacts, f16) == 88, "layout");
_Static_assert(sizeof(struct S_overlay_rules_OverlayFacts) == 96, "layout");
#endif
struct S_game_rows_Doc { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Doc) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f2) == 16, "layout");
struct S_overlay_rules_Known { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; S_overlay_rules_OverlayNow f8; };
_Static_assert((sizeof(struct S_overlay_rules_Known) + 7) / 8 == 21, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Known, f8) == 64, "layout");
struct S_overlay_rules_Sight { tn_arr * f2; int32_t f0; int32_t f1; uint8_t f3; };
_Static_assert((sizeof(struct S_overlay_rules_Sight) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Sight, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Sight, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Sight, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_rules_Sight, f3) == 16, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_2;
_Static_assert((sizeof(V_93a359bc_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_2, f0) == 8, "layout");
#else
struct S_overlay_rules_Known { S_overlay_rules_OverlayNow f8; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; };
struct S_overlay_rules_Sight { int32_t f0; int32_t f1; tn_arr * f2; uint8_t f3; };
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_2;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
static S_overlay_rules_Known * f__known_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8);
static inline int32_t f_kin_view_overlay_rules(int32_t v0, int32_t v1, uint8_t v2);
static inline S_overlay_rules_OverlayScene f_around_view_overlay_rules(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_holds_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, int32_t v9, int32_t v10);
static inline int32_t f_spots_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, S_overlay_look_OverlayRow v9, S_overlay_look_OverlayStyle v10, S_overlay_look_OverlayEvent v11, S_overlay_rules_OverlayParts v12, int32_t v13, uint8_t v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19);
static inline int32_t f_most_view_overlay_rules(uint8_t v0, int32_t v1);
static tn_arr * f_on_units_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12);
static inline S_overlay_rules_OverlayLeft f_expire_view_overlay_rules(tn_arr * v0, double v1, tn_arr * v2, tn_arr * v3);
static tn_arr * f_happened_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, int32_t v13, int32_t v14, tn_arr * v15, uint8_t v16, tn_arr * v17, tn_arr * v18, void * v19);
static tn_str * f_said_view_overlay_rules(tn_str * v0, S_overlay_rules_OverlayFacts v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static tn_str * f_places_json_tree(double v0, int32_t v1);
static tn_str * f__large_json_tree(double v0, int32_t v1);
static inline int32_t f_kin_overlay_rules(int32_t v0, int32_t v1, uint8_t v2);
static inline int32_t f_flags_of(S_overlay_rules_OverlayKind v0, S_overlay_rules_OverlayThing v1);
static inline uint8_t f__listed_overlay_rules(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f__of_kind(S_overlay_rules_Known * v0, S_overlay_rules_OverlayFilter v1, int32_t v2, int64_t v3);
static inline uint8_t f_matches_overlay_rules(S_overlay_rules_Known * v0, S_overlay_rules_OverlayFilter v1, S_overlay_rules_OverlayThing v2);
static inline uint8_t f__down_overlay_rules(S_overlay_rules_Known * v0, int32_t v1);
static inline uint8_t f__held_overlay_rules(S_overlay_rules_Known * v0, int32_t v1);
static inline uint8_t f__compared_overlay_rules(double v0, int32_t v1, double v2);
static inline uint8_t f_holds_overlay_rules(S_overlay_rules_Known * v0, int32_t v1, int32_t v2);
static inline uint8_t f__every(S_overlay_rules_Known * v0, int32_t v1, int32_t v2, uint8_t v3);
static inline uint8_t f__chosen_overlay_rules(S_overlay_rules_Known * v0, S_overlay_rules_OverlayFilter v1, uint8_t v2);
static inline S_overlay_rules_OverlayScene f_look_around_overlay_rules(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline float f_fade_overlay_rules(tn_arr * v0, int32_t v1, uint8_t v2, double v3, float v4, float v5);
static inline S_overlay_rules_OverlaySpot f__spot_overlay_rules(S_overlay_rules_Known * v0, S_vec3 v1);
static inline S_overlay_rules_OverlaySpot f__at_thing(S_overlay_rules_Known * v0, int32_t v1);
static inline S_overlay_rules_OverlaySpot f__place_overlay_rules(S_vec3 v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f__put_overlay_rules(tn_arr * v0, int32_t v1, S_overlay_rules_OverlaySpot v2, int32_t v3);
static inline int32_t f_most_overlay_rules(uint8_t v0, int32_t v1);
static inline uint8_t f__of_units(int32_t v0);
static inline int32_t f_spots_overlay_rules(S_overlay_rules_Known * v0, S_overlay_look_OverlayRow v1, S_overlay_look_OverlayStyle v2, S_overlay_look_OverlayEvent v3, S_overlay_rules_OverlayParts v4, int32_t v5, uint8_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11);
static inline uint8_t f__wanted_overlay_rules(S_overlay_rules_Known * v0, S_overlay_rules_OverlayParts v1, int32_t v2, uint8_t v3);
static inline S_overlay_rules_OverlaySpot f__rising_overlay_rules(S_overlay_rules_OverlayPopup v0, int32_t v1, double v2, S_overlay_look_OverlayStyle v3, S_overlay_look_OverlayEvent v4);
static tn_arr * f_on_units_overlay_rules(S_overlay_rules_Known * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline S_overlay_rules_OverlayLeft f_expire_overlay_rules(tn_arr * v0, double v1, tn_arr * v2, tn_arr * v3);
static inline float f_aside(int32_t v0, int32_t v1);
static inline uint8_t f__in_sight(S_overlay_rules_Sight * v0, int32_t v1, int32_t v2);
static inline float f__amount_overlay_rules(int64_t v0);
static tn_arr * f_happened_overlay_rules(S_overlay_rules_Known * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_overlay_rules_Sight * v5, tn_arr * v6, tn_arr * v7, void * v8);
static inline uint8_t f__heard_overlay_rules(S_overlay_rules_Known * v0, int32_t v1, S_overlay_look_OverlayEvent v2, S_overlay_rules_OverlayFilter v3, S_overlay_rules_OverlayNews v4, tn_arr * v5, S_overlay_rules_Sight * v6, int32_t v7, tn_arr * v8, void * v9);
static void f__give_overlay_rules(S_overlay_rules_OverlayNews v0, tn_arr * v1, int32_t v2, void * v3);
static inline uint8_t f__pays(S_overlay_rules_OverlayNews v0, int64_t v1);
static inline int64_t f__paid(S_overlay_rules_OverlayNews v0, tn_arr * v1, int32_t v2);
static tn_str * f__number_overlay_rules(double v0);
static inline double f__round_overlay_rules(double v0);
static tn_str * f__word_overlay_rules(S_game_rows_Doc * v0, int32_t v1, int32_t v2);
static inline int32_t f__resource(S_game_rows_Doc * v0, tn_str * v1);
static tn_str * f_said_overlay_rules(tn_str * v0, S_overlay_rules_OverlayFacts v1, S_game_rows_Doc * v2, tn_arr * v3, void * v4);
static inline int32_t f__next_overlay_rules(tn_str * v0, int32_t v1, int32_t v2);
static tn_enum * f__fact_overlay_rules(tn_str * v0, S_overlay_rules_OverlayFacts v1, S_game_rows_Doc * v2, tn_arr * v3, void * v4);
static tn_str * f__gifts(S_game_rows_Doc * v0, tn_arr * v1);
static tn_str * f__gift(int32_t v0, tn_arr * v1);
static inline int64_t f_shader_u32(int64_t v0);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline int64_t f_shader_cvt_u32_u32(int64_t v0);
static inline int64_t f_shader_cvt_u32_int(int32_t v0);
static void f_happened_lambda(void * v0, S_overlay_rules_OverlayBounty v1);
static inline S_overlay_rules_Known * f__known_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8) {
S_overlay_rules_Known * t_1 = tn_alloc(sizeof(S_overlay_rules_Known));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
t_1->f4 = v4;
t_1->f5 = v5;
t_1->f6 = v6;
t_1->f7 = v7;
t_1->f8 = v8;
return t_1;
}
static inline int32_t f_kin_view_overlay_rules(int32_t v0, int32_t v1, uint8_t v2) {
int32_t t_1 = f_kin_overlay_rules(v0, v1, v2);
return t_1;
}
static inline S_overlay_rules_OverlayScene f_around_view_overlay_rules(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
S_overlay_rules_OverlayScene t_1 = f_look_around_overlay_rules(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_holds_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, int32_t v9, int32_t v10) {
S_overlay_rules_Known * t_1 = f__known_view_overlay_rules(v0, v1, v2, v3, v4, v5, v6, v7, v8);
uint8_t t_2 = f_holds_overlay_rules(t_1, v9, v10);
return t_2;
}
static inline int32_t f_spots_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, S_overlay_look_OverlayRow v9, S_overlay_look_OverlayStyle v10, S_overlay_look_OverlayEvent v11, S_overlay_rules_OverlayParts v12, int32_t v13, uint8_t v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19) {
S_overlay_rules_Known * v20;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_overlay_rules_Known * t_1 = f__known_view_overlay_rules(v0, v1, v2, v3, v4, v5, v6, v7, v8);
v20 = t_1;
tn_ks = ks; tn_ksd = 0;
int32_t t_2 = f_spots_overlay_rules(v20, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19);
return t_2;
}
static inline int32_t f_most_view_overlay_rules(uint8_t v0, int32_t v1) {
int32_t t_1 = f_most_overlay_rules(v0, v1);
return t_1;
}
static tn_arr * f_on_units_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12) {
S_overlay_rules_Known * t_1 = f__known_view_overlay_rules(v0, v1, v2, v3, v4, v5, v6, v7, v8);
tn_arr * t_2 = f_on_units_overlay_rules(t_1, v9, v10, v11, v12);
return t_2;
}
static inline S_overlay_rules_OverlayLeft f_expire_view_overlay_rules(tn_arr * v0, double v1, tn_arr * v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
S_overlay_rules_OverlayLeft t_1 = f_expire_overlay_rules(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_happened_view_overlay_rules(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, S_overlay_rules_OverlayNow v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, int32_t v13, int32_t v14, tn_arr * v15, uint8_t v16, tn_arr * v17, tn_arr * v18, void * v19) {
S_overlay_rules_Known * v20;
S_overlay_rules_OverlayBounty v21;
S_overlay_rules_Known * t_1 = f__known_view_overlay_rules(v0, v1, v2, v3, v4, v5, v6, v7, v8);
v20 = t_1;
S_overlay_rules_Sight * t_2 = tn_alloc(sizeof(S_overlay_rules_Sight));
t_2->f0 = v13;
t_2->f1 = v14;
t_2->f2 = v15;
t_2->f3 = v16;
#if __SIZEOF_POINTER__ == 8
void * t_3 = tn_alloc(16);
#else
void * t_3 = tn_alloc(12);
#endif
*(void **)t_3 = (void *)f_happened_lambda;
*(void * *)((char *)t_3 + 8) = v19;
tn_arr * t_4 = f_happened_overlay_rules(v20, v9, v10, v11, v12, t_2, v17, v18, t_3);
return t_4;
}
static tn_str * f_said_view_overlay_rules(tn_str * v0, S_overlay_rules_OverlayFacts v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v2;
t_1->f1 = v2;
t_1->f2 = v3;
tn_str * t_2 = f_said_overlay_rules(v0, v1, t_1, v4, v5);
return t_2;
}
static inline tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1) {
S_game_data_TextSpot v2;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824227, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4;
int32_t t_5 = v2.f3;
uint8_t t_6 = (t_5 > 0);
switch (t_6) {
case INT64_C(1):
{
tn_arr * t_7 = v0->f1;
t_4 = t_7;
break;
}
default: {
tn_arr * t_8 = v0->f0;
t_4 = t_8;
break;
}
}
int32_t t_9 = v2.f1;
int32_t t_10 = v2.f2;
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 5168, 81570824228);
tn_str * t_12 = tn_str_bytes(t_11);
return t_12;
}
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1) {
tn_arr * v2;
S_game_data_TextSpot v3;
int32_t v4;
int32_t v5;
S_game_data_TextSpot v6;
tn_arr * t_1 = v0->f2;
v2 = t_1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824234, t_2, v2->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)v2->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f0;
if ((t_4 < 4)) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 81570824235, 0, 0);
return t_5;
}
int32_t t_6 = v3.f2;
if ((t_6 > v1)) {
int32_t t_7 = v3.f2;
return t_7;
}
v4 = v1;
v5 = 1;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
for (;;) {
if (!(v5 > 0)) break;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824240, t_9, l_8);
S_game_data_TextSpot t_10 = ((S_game_data_TextSpot *)d_8)[t_9];
v6 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 81570824241, 0, 0);
v4 = t_11;
int32_t t_12 = v6.f0;
if ((t_12 == 6)) {
continue;
}
v5 = (v5 - 1);
int32_t t_13 = v6.f0;
if ((t_13 >= 4)) {
int32_t t_14 = v6.f3;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, t_14, &t_15), 0)) tn_panic(217, 81570824244, 0, 0);
v5 = t_15;
}
}


return v4;
}
static tn_str * f_places_json_tree(double v0, int32_t v1) {
int32_t v2;
int32_t v3;
double v4;
double v5;
double v6;
double v7;
double v8;
double v9;
double v10;
int64_t v11;
double v12;
tn_str * v13;
int32_t v14;
tn_str * v15;
int32_t v16;
tn_str * v17;
v2 = 1;
int32_t t_1 = v1;
{
for (v3 = 0; v3 < t_1; v3++) {
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v2, 10, &t_2), 0)) tn_panic(217, 122641449156, 0, 0);
v2 = t_2;
}

}

v4 = ((double)v2);
double t_3 = fabs(v0);
v5 = t_3;
v6 = (v5 * v4);
if ((!(v6 < (9007199254740992.0)))) {
tn_str * t_4;
uint8_t t_5 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 45,0 } };
t_4 = ((tn_str *)&s_6);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
t_4 = ((tn_str *)&s_7);
break;
}
}
tn_str * t_8 = f__large_json_tree(v5, v1);
tn_str * t_9 = tn_concat(t_4, t_8);
return t_9;
}
v7 = ((134217729.0) * v5);
v8 = (v7 - (v7 - v5));
v9 = (v5 - v8);
v10 = (((v8 * v4) - v6) + (v9 * v4));
double t_10 = floor(v6);
int64_t t_11 = tn_f2i(t_10);
v11 = t_11;
double t_12 = floor(v6);
v12 = ((v6 - t_12) - (0.5));
uint8_t t_13 = ((uint8_t)tn_lt_f64((0.0), (v12 + v10)));
if (!t_13) {
uint8_t t_14 = ((v12 + v10) == (0.0));
if (t_14) {
int64_t t_15 = INT64_C(2);
t_14 = ((v11 % t_15) == INT64_C(1));
}
t_13 = t_14;
}
if (t_13) {
v11 = (v11 + INT64_C(1));
}
tn_str * t_16;
uint8_t t_17 = ((uint8_t)tn_lt_f64(v0, (0.0)));
if (t_17) {
t_17 = (v11 != INT64_C(0));
}
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_16 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_16 = ((tn_str *)&s_20);
break;
}
}
v13 = t_16;
int64_t t_21 = ((int64_t)v2);
if (__builtin_expect(t_21 == 0, 0)) tn_panic(2, 122641449170, 0, 0);
if (__builtin_expect(t_21 == -1 && v11 == INT64_MIN, 0)) tn_panic(3, 122641449170, 0, 0);
v14 = ((int32_t)(v11 % t_21));
int64_t t_22 = ((int64_t)v2);
if (__builtin_expect(t_22 == 0, 0)) tn_panic(2, 122641449171, 0, 0);
if (__builtin_expect(t_22 == -1 && v11 == INT64_MIN, 0)) tn_panic(3, 122641449171, 0, 0);
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_int_at(b_23, (v11 / t_22));
tn_str * t_25 = tn_concat(v13, t_24);
v15 = t_25;
if ((v14 == 0)) {
return v15;
}
v16 = v1;
for (;;) {
if (!((v14 % 10) == 0)) break;
v14 = (v14 / 10);
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(v16, 1, &t_26), 0)) tn_panic(217, 122641449176, 0, 0);
v16 = t_26;
}


tn_str * t_27 = tn_str_int(v14);
v17 = t_27;
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 46,0 } };
static const struct { int32_t len; char d[10]; } s_29 = { 9, { 48,48,48,48,48,48,48,48,48,0 } };
int32_t t_30 = v17->len;
int32_t t_31; if (__builtin_expect(__builtin_sub_overflow(v16, t_30, &t_31), 0)) tn_panic(217, 122641449179, 0, 0);
tn_str * t_32 = tn_slice(((tn_str *)&s_29), 0, (int64_t)t_31, 122641449179);
tn_str * t_33 = tn_concat_n((tn_str *[]){ v15, ((tn_str *)&s_28), t_32, v17 }, 4);
return t_33;
}
static tn_str * f__large_json_tree(double v0, int32_t v1) {
double v2;
tn_str * v3;
double v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int64_t v8;
int32_t v9;
int64_t v10;
tn_str * v11;
int32_t v12;
tn_str * v13;
int own11 = 0;
if (((v0 - v0) != (0.0))) {
tn_str * t_1;
uint8_t t_2 = (v0 == v0);
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 105,110,102,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[4]; } s_4 = { 3, { 110,97,110,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
return t_1;
}
if ((v0 < (9007199254740992.0))) {
double t_5 = floor(v0);
v2 = t_5;
tn_str * t_6 = f_places_json_tree((v0 - v2), v1);
v3 = t_6;
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 49,0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s_7)))) {
int64_t t_8 = tn_f2i(v2);
tn_str * t_9 = tn_str_int((t_8 + INT64_C(1)));
return t_9;
}
int64_t t_10 = tn_f2i(v2);
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, t_10);
int32_t t_13 = v3->len;
tn_str * t_14 = tn_slice(v3, 1, (int64_t)t_13, 122641449189);
tn_str * t_15 = tn_concat(t_12, t_14);
return t_15;
}
v4 = v0;
v5 = 0;
for (;;) {
if (!(v4 >= (9007199254740992.0))) break;
v4 = (v4 * (0.5));
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 122641449195, 0, 0);
v5 = t_16;
}


int64_t t_17 = tn_f2i(v4);
int64_t t_18 = INT64_C(1000000000);
int64_t t_19 = tn_f2i(v4);
int64_t t_20 = INT64_C(1000000000);
tn_arr * t_21 = tn_del_arr_new(0, 2, 8, 5177, 122641449197);
((int64_t *)t_21->p)[0] = (t_17 % t_18);
((int64_t *)t_21->p)[1] = (t_19 / t_20);
v6 = t_21;
for (;;) {
if (!(v5 > 0)) break;
int32_t t_22 = 29 < v5 ? 29 : v5;
v7 = t_22;
v5 = (v5 - v7);
v8 = INT64_C(0);
int32_t t_23 = v6->len;
int32_t t_24 = t_23;
int64_t l_25 = v6->len; void *d_25 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_24, l_25), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_24; v9++) {
int64_t t_26 = ((int64_t *)d_25)[(int64_t)v9];
v10 = ((t_26 * ((int64_t)((uint64_t)INT64_C(1) << (v7 & 63)))) + v8);
int64_t t_27 = (int64_t)v9;
int64_t t_28 = INT64_C(1000000000);
((int64_t *)d_25)[t_27] = (v10 % t_28);
int64_t t_29 = INT64_C(1000000000);
v8 = (v10 / t_29);
}
} else {
for (v9 = 0; v9 < t_24; v9++) {
int64_t t_30 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_25, 0)) tn_panic(1, 122641449203, t_30, l_25);
int64_t t_31 = ((int64_t *)d_25)[t_30];
v10 = ((t_31 * ((int64_t)((uint64_t)INT64_C(1) << (v7 & 63)))) + v8);
int64_t t_32 = (int64_t)v9;
int64_t t_33 = INT64_C(1000000000);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_25, 0)) tn_panic(1, 122641449204, t_32, l_25);
((int64_t *)d_25)[t_32] = (v10 % t_33);
int64_t t_34 = INT64_C(1000000000);
v8 = (v10 / t_34);
}

}

if ((v8 > INT64_C(0))) {
tn_del_alive(v6, 0, 122641449207);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
((int64_t *)v6->p)[v6->len++] = v8;
}
}


for (;;) {
int32_t t_35 = v6->len;
int64_t t_36 = ((int64_t)t_35 - (int64_t)1);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v6->len, 0)) tn_panic(1, 122641449209, t_36, v6->len);
int64_t t_37 = ((int64_t *)v6->p)[t_36];
if (!(t_37 == INT64_C(0))) break;
if (__builtin_expect(v6->len == 0, 0)) tn_panic(4, 122641449209, 0, 0);
int64_t t_38 = ((int64_t *)v6->p)[--v6->len];
}


int32_t t_39 = v6->len;
int64_t t_40 = ((int64_t)t_39 - (int64_t)1);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 122641449210, t_40, v6->len);
int64_t t_41 = ((int64_t *)v6->p)[t_40];
tn_str * t_42 = tn_str_int(t_41);
v11 = t_42;
own11 = 0;
int32_t t_43 = v6->len;
int32_t t_44 = t_43;
int64_t l_45 = v6->len; void *d_45 = (void *)v6->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_46 = tn_mark();
int64_t dr_47 = tn_del_in();
{
for (v12 = 1; v12 < t_44; v12++) { tn_release(m_46); tn_del_round(dr_47);
int32_t t_48 = v6->len;
int64_t t_49 = (((int64_t)t_48 - (int64_t)1) - (int64_t)v12);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_45, 0)) tn_panic(1, 122641449212, t_49, l_45);
int64_t t_50 = ((int64_t *)d_45)[t_49];
tn_str * t_51 = tn_str_int(t_50);
v13 = t_51;
static const struct { int32_t len; char d[10]; } s_52 = { 9, { 48,48,48,48,48,48,48,48,48,0 } };
int32_t t_53 = v13->len;
tn_str * t_54 = tn_slice(((tn_str *)&s_52), 0, (int64_t)(9 - t_53), 122641449213);
v11 = tn_append_in(v11, own11, t_54, &sv0); own11 = 1;
v11 = tn_append_in(v11, own11, v13, &sv0); own11 = 1;
}
tn_release(m_46); tn_del_round(dr_47);
}
tn_side_exit(&sv0); tn_del_out(dr_47);
own11 = 0;
return v11;
}
static inline int32_t f_kin_overlay_rules(int32_t v0, int32_t v1, uint8_t v2) {
if ((v1 == 0)) {
return 8;
}
uint8_t t_1 = (v0 != 0);
if (t_1) {
t_1 = (v1 == v0);
}
if (t_1) {
return 1;
}
int32_t t_2;
uint8_t t_3 = (v0 != 0);
if (t_3) {
t_3 = v2;
}
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
t_2 = 2;
break;
}
default: {
t_2 = 4;
break;
}
}
return t_2;
}
static inline int32_t f_flags_of(S_overlay_rules_OverlayKind v0, S_overlay_rules_OverlayThing v1) {
int32_t v2;
int32_t t_1 = v0.f2;
v2 = t_1;
float t_2 = v1.f2;
if ((t_2 < (1.0f))) {
v2 = (v2 | 4);
}
float t_3 = v1.f1;
if ((t_3 < (0.999f))) {
v2 = (v2 | 8);
}
int32_t t_4 = v1.f4;
if ((t_4 >= 0)) {
v2 = (v2 | 16);
}
int32_t t_5 = v1.f8;
if (((t_5 & 1) != 0)) {
v2 = (v2 | 32);
}
int32_t t_6 = v1.f8;
if (((t_6 & 2) != 0)) {
v2 = (v2 | 64);
}
int32_t t_7 = v1.f8;
if (((t_7 & (((1 | 2) | 4) | 8)) == 0)) {
v2 = (v2 | 128);
}
float t_8 = v1.f3;
if (((uint8_t)tn_lt_f32((0.0f), t_8))) {
v2 = (v2 | 4096);
}
int32_t t_9 = v1.f8;
if (((t_9 & 8) != 0)) {
v2 = (v2 | 8192);
}
return v2;
}
static inline uint8_t f__listed_overlay_rules(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 16458449021, 0, 0);
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_2, l_3), 1), 1, 1.0)) {
for (v4 = v1; v4 < t_2; v4++) {
int32_t t_4 = ((int32_t *)d_3)[(int64_t)v4];
if ((t_4 == v3)) {
return 1;
}
}
} else {
for (v4 = v1; v4 < t_2; v4++) {
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 16458449021, t_5, l_3);
int32_t t_6 = ((int32_t *)d_3)[t_5];
if ((t_6 == v3)) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f__of_kind(S_overlay_rules_Known * v0, S_overlay_rules_OverlayFilter v1, int32_t v2, int64_t v3) {
int32_t t_1 = v1.f2;
uint8_t t_2 = (t_1 == 0);
if (t_2) {
int64_t t_3 = v1.f0;
t_2 = (t_3 == INT64_C(0));
}
uint8_t t_4 = t_2;
if (!t_4) {
tn_arr * t_5 = v0->f1;
int32_t t_6 = v1.f1;
int32_t t_7 = v1.f2;
uint8_t t_8 = f__listed_overlay_rules(t_5, t_6, t_7, v2);
t_4 = t_8;
}
uint8_t t_9 = t_4;
if (!t_9) {
int64_t t_10 = v1.f0;
t_9 = ((t_10 & v3) != INT64_C(0));
}
return t_9;
}
static inline uint8_t f_matches_overlay_rules(S_overlay_rules_Known * v0, S_overlay_rules_OverlayFilter v1, S_overlay_rules_OverlayThing v2) {
S_overlay_rules_OverlayKind v3;
int32_t v4;
int32_t v5;
int32_t t_1 = v2.f5;
if ((t_1 < 0)) {
return 0;
}
tn_arr * t_2 = v0->f4;
int32_t t_3 = v2.f5;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16458449031, t_4, t_2->len);
S_overlay_rules_OverlayKind t_5 = ((S_overlay_rules_OverlayKind *)t_2->p)[t_4];
v3 = t_5;
int32_t t_6 = v2.f5;
int64_t t_7 = v3.f0;
uint8_t t_8 = f__of_kind(v0, v1, t_6, t_7);
if ((!t_8)) {
return 0;
}
int32_t t_9 = v1.f5;
uint8_t t_10 = (t_9 != 0);
if (t_10) {
int32_t t_11 = v1.f5;
int32_t t_12 = v2.f7;
t_10 = ((t_11 & t_12) == 0);
}
if (t_10) {
return 0;
}
int32_t t_13 = v1.f6;
uint8_t t_14 = (t_13 != 0);
if (!t_14) {
int32_t t_15 = v1.f7;
t_14 = (t_15 != 0);
}
if (t_14) {
int32_t t_16 = f_flags_of(v3, v2);
v4 = t_16;
int32_t t_17 = v1.f6;
int32_t t_18 = v1.f6;
uint8_t t_19 = ((v4 & t_17) != t_18);
if (!t_19) {
int32_t t_20 = v1.f7;
t_19 = ((v4 & t_20) != 0);
}
if (t_19) {
return 0;
}
}
float t_21 = v2.f1;
float t_22 = v1.f8;
uint8_t t_23 = ((uint8_t)tn_lt_f32(t_21, t_22));
if (!t_23) {
float t_24 = v2.f1;
float t_25 = v1.f9;
t_23 = (t_24 >= t_25);
}
if (t_23) {
return 0;
}
int32_t t_26 = v1.f4;
if ((t_26 == 0)) {
return 1;
}
int32_t t_27 = v2.f9;
int32_t t_28 = v2.f9;
int32_t t_29 = v2.f10;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_28, t_29, &t_30), 0)) tn_panic(217, 16458449040, 0, 0);
int32_t t_31 = t_30;
tn_arr *r_32 = v0->f6; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_27, t_31, l_32), 1), 1, 1.0)) {
for (v5 = t_27; v5 < t_31; v5++) {
tn_arr * t_33 = v0->f1;
int32_t t_34 = v1.f3;
int32_t t_35 = v1.f4;
int32_t t_36 = ((int32_t *)d_32)[(int64_t)v5];
uint8_t t_37 = f__listed_overlay_rules(t_33, t_34, t_35, t_36);
if (t_37) {
return 1;
}
}
} else {
for (v5 = t_27; v5 < t_31; v5++) {
tn_arr * t_38 = v0->f1;
int32_t t_39 = v1.f3;
int32_t t_40 = v1.f4;
tn_arr * t_41 = v0->f6;
int64_t t_42 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16458449041, t_42, t_41->len);
int32_t t_43 = ((int32_t *)t_41->p)[t_42];
uint8_t t_44 = f__listed_overlay_rules(t_38, t_39, t_40, t_43);
if (t_44) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f__down_overlay_rules(S_overlay_rules_Known * v0, int32_t v1) {
tn_arr * t_1 = v0->f3;
int32_t t_2 = t_1->len;
uint8_t t_3 = (v1 < t_2);
if (t_3) {
tn_arr * t_4 = v0->f3;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16458449050, t_5, t_4->len);
int32_t t_6 = ((tn_u8 *)t_4->p)[t_5];
t_3 = (t_6 != 0);
}
return t_3;
}
static inline uint8_t f__held_overlay_rules(S_overlay_rules_Known * v0, int32_t v1) {
int32_t v2;
uint8_t t_1 = (v1 < 1000);
if (!t_1) {
t_1 = (v1 > (1000 + 3));
}
if (t_1) {
uint8_t t_2 = f__down_overlay_rules(v0, v1);
return t_2;
}
v2 = (52 + ((v1 - 1000) * 2));
uint8_t t_3 = f__down_overlay_rules(v0, v2);
uint8_t t_4 = t_3;
if (!t_4) {
uint8_t t_5 = f__down_overlay_rules(v0, (v2 + 1));
t_4 = t_5;
}
return t_4;
}
static inline uint8_t f__compared_overlay_rules(double v0, int32_t v1, double v2) {
uint8_t t_1;
int32_t t_2 = v1;
switch (t_2) {
case INT64_C(1):
{
t_1 = (v0 == v2);
break;
}
case INT64_C(2):
{
t_1 = (v0 != v2);
break;
}
case INT64_C(3):
{
t_1 = ((uint8_t)tn_lt_f64(v0, v2));
break;
}
case INT64_C(4):
{
t_1 = (v0 <= v2);
break;
}
case INT64_C(5):
{
t_1 = ((uint8_t)tn_lt_f64(v2, v0));
break;
}
case INT64_C(6):
{
t_1 = (v0 >= v2);
break;
}
default: {
t_1 = (v0 != (0.0));
break;
}
}
return t_1;
}
static __attribute__((always_inline)) inline uint8_t f_holds_overlay_rules__2(S_overlay_rules_Known * v0, int32_t v1, int32_t v2) {
S_overlay_rules_OverlayTest v3;
uint8_t v4;
S_overlay_rules_OverlayThing v5;
uint8_t v6;
S_overlay_rules_OverlayThing v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16458449074, t_2, t_1->len);
S_overlay_rules_OverlayTest t_3 = ((S_overlay_rules_OverlayTest *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f1;
int32_t t_5 = t_4;
switch (t_5) {
case INT64_C(0):
{
uint8_t t_6 = f__every(v0, v1, v2, 0);
return t_6;
break;
}
case INT64_C(1):
{
uint8_t t_7 = f__every(v0, v1, v2, 1);
return (!t_7);
break;
}
case INT64_C(2):
{
int32_t t_8 = v3.f3;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_9), 0)) tn_panic(217, 16458449078, 0, 0);
uint8_t t_10 = (t_8 == t_9);
if (!t_10) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_11), 0)) tn_panic(217, 16458449078, 0, 0);
uint8_t t_12 = f_holds_overlay_rules(v0, t_11, v2);
t_10 = (!t_12);
}
return t_10;
break;
}
case INT64_C(3):
{
return 1;
break;
}
case INT64_C(4):
{
return 0;
break;
}
case INT64_C(5):
{
int32_t t_13 = v0->f8.f8;
uint8_t t_14 = (t_13 >= 0);
if (t_14) {
S_overlay_rules_OverlayFilter t_15 = v3.f0;
int32_t t_16 = v0->f8.f8;
int64_t t_17 = v0->f8.f1;
uint8_t t_18 = f__of_kind(v0, t_15, t_16, t_17);
t_14 = t_18;
}
return t_14;
break;
}
case INT64_C(6):
case INT64_C(7):
{
int32_t t_19 = v3.f1;
v4 = (t_19 == 6);
if ((v2 >= 0)) {
tn_arr * t_20 = v0->f5;
int64_t t_21 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16458449085, t_21, t_20->len);
S_overlay_rules_OverlayThing t_22 = ((S_overlay_rules_OverlayThing *)t_20->p)[t_21];
v5 = t_22;
int32_t t_23 = v5.f8;
int32_t t_24;
uint8_t t_25 = v4;
switch (t_25) {
case INT64_C(1):
{
t_24 = 32;
break;
}
default: {
t_24 = 64;
break;
}
}
v6 = ((t_23 & t_24) != 0);
uint8_t t_26;
int32_t t_27 = v3.f2;
uint8_t t_28 = (t_27 != 0);
switch (t_28) {
case INT64_C(1):
{
uint8_t t_29 = v6;
if (t_29) {
S_overlay_rules_OverlayFilter t_30 = v3.f0;
uint8_t t_31 = f_matches_overlay_rules(v0, t_30, v5);
t_29 = t_31;
}
t_26 = t_29;
break;
}
default: {
t_26 = (!v6);
break;
}
}
return t_26;
}
S_overlay_rules_OverlayFilter t_32 = v3.f0;
uint8_t t_33 = f__chosen_overlay_rules(v0, t_32, v4);
int32_t t_34 = v3.f2;
return (t_33 == (t_34 != 0));
break;
}
case INT64_C(8):
{
if ((v2 >= 0)) {
S_overlay_rules_OverlayFilter t_35 = v3.f0;
tn_arr * t_36 = v0->f5;
int64_t t_37 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16458449092, t_37, t_36->len);
S_overlay_rules_OverlayThing t_38 = ((S_overlay_rules_OverlayThing *)t_36->p)[t_37];
uint8_t t_39 = f_matches_overlay_rules(v0, t_35, t_38);
return t_39;
}
tn_arr * t_40 = v0->f5;
tn_arr * t_41 = t_40;
int32_t t_42 = t_41->len;
for (int64_t it_41 = 0; it_41 < t_42; it_41++) {
v7 = ((S_overlay_rules_OverlayThing *)t_41->p)[it_41];
int32_t t_43 = v7.f8;
uint8_t t_44 = ((t_43 & 16) != 0);
if (t_44) {
S_overlay_rules_OverlayFilter t_45 = v3.f0;
uint8_t t_46 = f_matches_overlay_rules(v0, t_45, v7);
t_44 = t_46;
}
if (t_44) {
return 1;
}
}


return 0;
break;
}
case INT64_C(9):
{
int32_t t_47 = v3.f4;
int32_t t_48 = v3.f4;
int32_t t_49 = v3.f5;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_48, t_49, &t_50), 0)) tn_panic(217, 16458449097, 0, 0);
int32_t t_51 = t_50;
tn_arr *r_52 = v0->f1; int64_t l_52 = r_52 ? r_52->len : 0; void *d_52 = r_52 ? r_52->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_47, t_51, l_52), 1), 1, 1.0)) {
for (v8 = t_47; v8 < t_51; v8++) {
int32_t t_53 = ((int32_t *)d_52)[(int64_t)v8];
uint8_t t_54 = f__held_overlay_rules(v0, t_53);
if ((!t_54)) {
return 0;
}
}
} else {
for (v8 = t_47; v8 < t_51; v8++) {
tn_arr * t_55 = v0->f1;
int64_t t_56 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16458449097, t_56, t_55->len);
int32_t t_57 = ((int32_t *)t_55->p)[t_56];
uint8_t t_58 = f__held_overlay_rules(v0, t_57);
if ((!t_58)) {
return 0;
}
}

}

return 1;
break;
}
case INT64_C(10):
{
int32_t t_59 = v3.f8;
int32_t t_60 = v0->f8.f11;
return ((t_59 & t_60) != 0);
break;
}
case INT64_C(11):
{
double t_61;
int32_t t_62 = v3.f7;
uint8_t t_63 = (t_62 > 0);
switch (t_63) {
case INT64_C(1):
{
tn_arr * t_64 = v0->f2;
int32_t t_65 = v3.f6;
int64_t t_66 = (int64_t)t_65;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16458449101, t_66, t_64->len);
double t_67 = ((double *)t_64->p)[t_66];
t_61 = t_67;
break;
}
default: {
t_61 = (0.0);
break;
}
}
int32_t t_68 = v3.f9;
float t_69 = v3.f10;
uint8_t t_70 = f__compared_overlay_rules(t_61, t_68, ((double)t_69));
return t_70;
break;
}
case INT64_C(12):
{
float t_71 = v0->f8.f6;
float t_72 = v3.f11;
uint8_t t_73 = (t_71 >= t_72);
if (t_73) {
float t_74 = v0->f8.f6;
float t_75 = v3.f12;
t_73 = (t_74 <= t_75);
}
return t_73;
break;
}
case INT64_C(13):
{
int32_t t_76 = v0->f8.f10;
int32_t t_77 = v3.f2;
return (t_76 == t_77);
break;
}
case INT64_C(14):
{
int32_t t_78 = v3.f6;
int32_t t_79 = v3.f6;
int32_t t_80 = v3.f7;
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(t_79, t_80, &t_81), 0)) tn_panic(217, 16458449105, 0, 0);
int32_t t_82 = t_81;
tn_arr *r_83 = v0->f2; int64_t l_83 = r_83 ? r_83->len : 0; void *d_83 = r_83 ? r_83->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_78, t_82, l_83), 1), 1, 1.0)) {
for (v9 = t_78; v9 < t_82; v9++) {
double t_84 = ((double *)d_83)[(int64_t)v9];
if ((t_84 != (0.0))) {
return 1;
}
}
} else {
for (v9 = t_78; v9 < t_82; v9++) {
tn_arr * t_85 = v0->f2;
int64_t t_86 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16458449105, t_86, t_85->len);
double t_87 = ((double *)t_85->p)[t_86];
if ((t_87 != (0.0))) {
return 1;
}
}

}

return 0;
break;
}
default: {
return 0;
break;
}
}
}
static __attribute__((always_inline)) inline uint8_t f_holds_overlay_rules__1(S_overlay_rules_Known * v0, int32_t v1, int32_t v2) {
S_overlay_rules_OverlayTest v3;
uint8_t v4;
S_overlay_rules_OverlayThing v5;
uint8_t v6;
S_overlay_rules_OverlayThing v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16458449074, t_2, t_1->len);
S_overlay_rules_OverlayTest t_3 = ((S_overlay_rules_OverlayTest *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f1;
int32_t t_5 = t_4;
switch (t_5) {
case INT64_C(0):
{
uint8_t t_6 = f__every(v0, v1, v2, 0);
return t_6;
break;
}
case INT64_C(1):
{
uint8_t t_7 = f__every(v0, v1, v2, 1);
return (!t_7);
break;
}
case INT64_C(2):
{
int32_t t_8 = v3.f3;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_9), 0)) tn_panic(217, 16458449078, 0, 0);
uint8_t t_10 = (t_8 == t_9);
if (!t_10) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_11), 0)) tn_panic(217, 16458449078, 0, 0);
uint8_t t_12 = f_holds_overlay_rules__2(v0, t_11, v2);
t_10 = (!t_12);
}
return t_10;
break;
}
case INT64_C(3):
{
return 1;
break;
}
case INT64_C(4):
{
return 0;
break;
}
case INT64_C(5):
{
int32_t t_13 = v0->f8.f8;
uint8_t t_14 = (t_13 >= 0);
if (t_14) {
S_overlay_rules_OverlayFilter t_15 = v3.f0;
int32_t t_16 = v0->f8.f8;
int64_t t_17 = v0->f8.f1;
uint8_t t_18 = f__of_kind(v0, t_15, t_16, t_17);
t_14 = t_18;
}
return t_14;
break;
}
case INT64_C(6):
case INT64_C(7):
{
int32_t t_19 = v3.f1;
v4 = (t_19 == 6);
if ((v2 >= 0)) {
tn_arr * t_20 = v0->f5;
int64_t t_21 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16458449085, t_21, t_20->len);
S_overlay_rules_OverlayThing t_22 = ((S_overlay_rules_OverlayThing *)t_20->p)[t_21];
v5 = t_22;
int32_t t_23 = v5.f8;
int32_t t_24;
uint8_t t_25 = v4;
switch (t_25) {
case INT64_C(1):
{
t_24 = 32;
break;
}
default: {
t_24 = 64;
break;
}
}
v6 = ((t_23 & t_24) != 0);
uint8_t t_26;
int32_t t_27 = v3.f2;
uint8_t t_28 = (t_27 != 0);
switch (t_28) {
case INT64_C(1):
{
uint8_t t_29 = v6;
if (t_29) {
S_overlay_rules_OverlayFilter t_30 = v3.f0;
uint8_t t_31 = f_matches_overlay_rules(v0, t_30, v5);
t_29 = t_31;
}
t_26 = t_29;
break;
}
default: {
t_26 = (!v6);
break;
}
}
return t_26;
}
S_overlay_rules_OverlayFilter t_32 = v3.f0;
uint8_t t_33 = f__chosen_overlay_rules(v0, t_32, v4);
int32_t t_34 = v3.f2;
return (t_33 == (t_34 != 0));
break;
}
case INT64_C(8):
{
if ((v2 >= 0)) {
S_overlay_rules_OverlayFilter t_35 = v3.f0;
tn_arr * t_36 = v0->f5;
int64_t t_37 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16458449092, t_37, t_36->len);
S_overlay_rules_OverlayThing t_38 = ((S_overlay_rules_OverlayThing *)t_36->p)[t_37];
uint8_t t_39 = f_matches_overlay_rules(v0, t_35, t_38);
return t_39;
}
tn_arr * t_40 = v0->f5;
tn_arr * t_41 = t_40;
int32_t t_42 = t_41->len;
for (int64_t it_41 = 0; it_41 < t_42; it_41++) {
v7 = ((S_overlay_rules_OverlayThing *)t_41->p)[it_41];
int32_t t_43 = v7.f8;
uint8_t t_44 = ((t_43 & 16) != 0);
if (t_44) {
S_overlay_rules_OverlayFilter t_45 = v3.f0;
uint8_t t_46 = f_matches_overlay_rules(v0, t_45, v7);
t_44 = t_46;
}
if (t_44) {
return 1;
}
}


return 0;
break;
}
case INT64_C(9):
{
int32_t t_47 = v3.f4;
int32_t t_48 = v3.f4;
int32_t t_49 = v3.f5;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_48, t_49, &t_50), 0)) tn_panic(217, 16458449097, 0, 0);
int32_t t_51 = t_50;
tn_arr *r_52 = v0->f1; int64_t l_52 = r_52 ? r_52->len : 0; void *d_52 = r_52 ? r_52->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_47, t_51, l_52), 1), 1, 1.0)) {
for (v8 = t_47; v8 < t_51; v8++) {
int32_t t_53 = ((int32_t *)d_52)[(int64_t)v8];
uint8_t t_54 = f__held_overlay_rules(v0, t_53);
if ((!t_54)) {
return 0;
}
}
} else {
for (v8 = t_47; v8 < t_51; v8++) {
tn_arr * t_55 = v0->f1;
int64_t t_56 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16458449097, t_56, t_55->len);
int32_t t_57 = ((int32_t *)t_55->p)[t_56];
uint8_t t_58 = f__held_overlay_rules(v0, t_57);
if ((!t_58)) {
return 0;
}
}

}

return 1;
break;
}
case INT64_C(10):
{
int32_t t_59 = v3.f8;
int32_t t_60 = v0->f8.f11;
return ((t_59 & t_60) != 0);
break;
}
case INT64_C(11):
{
double t_61;
int32_t t_62 = v3.f7;
uint8_t t_63 = (t_62 > 0);
switch (t_63) {
case INT64_C(1):
{
tn_arr * t_64 = v0->f2;
int32_t t_65 = v3.f6;
int64_t t_66 = (int64_t)t_65;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16458449101, t_66, t_64->len);
double t_67 = ((double *)t_64->p)[t_66];
t_61 = t_67;
break;
}
default: {
t_61 = (0.0);
break;
}
}
int32_t t_68 = v3.f9;
float t_69 = v3.f10;
uint8_t t_70 = f__compared_overlay_rules(t_61, t_68, ((double)t_69));
return t_70;
break;
}
case INT64_C(12):
{
float t_71 = v0->f8.f6;
float t_72 = v3.f11;
uint8_t t_73 = (t_71 >= t_72);
if (t_73) {
float t_74 = v0->f8.f6;
float t_75 = v3.f12;
t_73 = (t_74 <= t_75);
}
return t_73;
break;
}
case INT64_C(13):
{
int32_t t_76 = v0->f8.f10;
int32_t t_77 = v3.f2;
return (t_76 == t_77);
break;
}
case INT64_C(14):
{
int32_t t_78 = v3.f6;
int32_t t_79 = v3.f6;
int32_t t_80 = v3.f7;
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(t_79, t_80, &t_81), 0)) tn_panic(217, 16458449105, 0, 0);
int32_t t_82 = t_81;
tn_arr *r_83 = v0->f2; int64_t l_83 = r_83 ? r_83->len : 0; void *d_83 = r_83 ? r_83->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_78, t_82, l_83), 1), 1, 1.0)) {
for (v9 = t_78; v9 < t_82; v9++) {
double t_84 = ((double *)d_83)[(int64_t)v9];
if ((t_84 != (0.0))) {
return 1;
}
}
} else {
for (v9 = t_78; v9 < t_82; v9++) {
tn_arr * t_85 = v0->f2;
int64_t t_86 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16458449105, t_86, t_85->len);
double t_87 = ((double *)t_85->p)[t_86];
if ((t_87 != (0.0))) {
return 1;
}
}

}

return 0;
break;
}
default: {
return 0;
break;
}
}
}
static inline uint8_t f_holds_overlay_rules(S_overlay_rules_Known * v0, int32_t v1, int32_t v2) {
S_overlay_rules_OverlayTest v3;
uint8_t v4;
S_overlay_rules_OverlayThing v5;
uint8_t v6;
S_overlay_rules_OverlayThing v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16458449074, t_2, t_1->len);
S_overlay_rules_OverlayTest t_3 = ((S_overlay_rules_OverlayTest *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f1;
int32_t t_5 = t_4;
switch (t_5) {
case INT64_C(0):
{
uint8_t t_6 = f__every(v0, v1, v2, 0);
return t_6;
break;
}
case INT64_C(1):
{
uint8_t t_7 = f__every(v0, v1, v2, 1);
return (!t_7);
break;
}
case INT64_C(2):
{
int32_t t_8 = v3.f3;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_9), 0)) tn_panic(217, 16458449078, 0, 0);
uint8_t t_10 = (t_8 == t_9);
if (!t_10) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_11), 0)) tn_panic(217, 16458449078, 0, 0);
uint8_t t_12 = f_holds_overlay_rules__1(v0, t_11, v2);
t_10 = (!t_12);
}
return t_10;
break;
}
case INT64_C(3):
{
return 1;
break;
}
case INT64_C(4):
{
return 0;
break;
}
case INT64_C(5):
{
int32_t t_13 = v0->f8.f8;
uint8_t t_14 = (t_13 >= 0);
if (t_14) {
S_overlay_rules_OverlayFilter t_15 = v3.f0;
int32_t t_16 = v0->f8.f8;
int64_t t_17 = v0->f8.f1;
uint8_t t_18 = f__of_kind(v0, t_15, t_16, t_17);
t_14 = t_18;
}
return t_14;
break;
}
case INT64_C(6):
case INT64_C(7):
{
int32_t t_19 = v3.f1;
v4 = (t_19 == 6);
if ((v2 >= 0)) {
tn_arr * t_20 = v0->f5;
int64_t t_21 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16458449085, t_21, t_20->len);
S_overlay_rules_OverlayThing t_22 = ((S_overlay_rules_OverlayThing *)t_20->p)[t_21];
v5 = t_22;
int32_t t_23 = v5.f8;
int32_t t_24;
uint8_t t_25 = v4;
switch (t_25) {
case INT64_C(1):
{
t_24 = 32;
break;
}
default: {
t_24 = 64;
break;
}
}
v6 = ((t_23 & t_24) != 0);
uint8_t t_26;
int32_t t_27 = v3.f2;
uint8_t t_28 = (t_27 != 0);
switch (t_28) {
case INT64_C(1):
{
uint8_t t_29 = v6;
if (t_29) {
S_overlay_rules_OverlayFilter t_30 = v3.f0;
uint8_t t_31 = f_matches_overlay_rules(v0, t_30, v5);
t_29 = t_31;
}
t_26 = t_29;
break;
}
default: {
t_26 = (!v6);
break;
}
}
return t_26;
}
S_overlay_rules_OverlayFilter t_32 = v3.f0;
uint8_t t_33 = f__chosen_overlay_rules(v0, t_32, v4);
int32_t t_34 = v3.f2;
return (t_33 == (t_34 != 0));
break;
}
case INT64_C(8):
{
if ((v2 >= 0)) {
S_overlay_rules_OverlayFilter t_35 = v3.f0;
tn_arr * t_36 = v0->f5;
int64_t t_37 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16458449092, t_37, t_36->len);
S_overlay_rules_OverlayThing t_38 = ((S_overlay_rules_OverlayThing *)t_36->p)[t_37];
uint8_t t_39 = f_matches_overlay_rules(v0, t_35, t_38);
return t_39;
}
tn_arr * t_40 = v0->f5;
tn_arr * t_41 = t_40;
int32_t t_42 = t_41->len;
for (int64_t it_41 = 0; it_41 < t_42; it_41++) {
v7 = ((S_overlay_rules_OverlayThing *)t_41->p)[it_41];
int32_t t_43 = v7.f8;
uint8_t t_44 = ((t_43 & 16) != 0);
if (t_44) {
S_overlay_rules_OverlayFilter t_45 = v3.f0;
uint8_t t_46 = f_matches_overlay_rules(v0, t_45, v7);
t_44 = t_46;
}
if (t_44) {
return 1;
}
}


return 0;
break;
}
case INT64_C(9):
{
int32_t t_47 = v3.f4;
int32_t t_48 = v3.f4;
int32_t t_49 = v3.f5;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_48, t_49, &t_50), 0)) tn_panic(217, 16458449097, 0, 0);
int32_t t_51 = t_50;
tn_arr *r_52 = v0->f1; int64_t l_52 = r_52 ? r_52->len : 0; void *d_52 = r_52 ? r_52->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_47, t_51, l_52), 1), 1, 1.0)) {
for (v8 = t_47; v8 < t_51; v8++) {
int32_t t_53 = ((int32_t *)d_52)[(int64_t)v8];
uint8_t t_54 = f__held_overlay_rules(v0, t_53);
if ((!t_54)) {
return 0;
}
}
} else {
for (v8 = t_47; v8 < t_51; v8++) {
tn_arr * t_55 = v0->f1;
int64_t t_56 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16458449097, t_56, t_55->len);
int32_t t_57 = ((int32_t *)t_55->p)[t_56];
uint8_t t_58 = f__held_overlay_rules(v0, t_57);
if ((!t_58)) {
return 0;
}
}

}

return 1;
break;
}
case INT64_C(10):
{
int32_t t_59 = v3.f8;
int32_t t_60 = v0->f8.f11;
return ((t_59 & t_60) != 0);
break;
}
case INT64_C(11):
{
double t_61;
int32_t t_62 = v3.f7;
uint8_t t_63 = (t_62 > 0);
switch (t_63) {
case INT64_C(1):
{
tn_arr * t_64 = v0->f2;
int32_t t_65 = v3.f6;
int64_t t_66 = (int64_t)t_65;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16458449101, t_66, t_64->len);
double t_67 = ((double *)t_64->p)[t_66];
t_61 = t_67;
break;
}
default: {
t_61 = (0.0);
break;
}
}
int32_t t_68 = v3.f9;
float t_69 = v3.f10;
uint8_t t_70 = f__compared_overlay_rules(t_61, t_68, ((double)t_69));
return t_70;
break;
}
case INT64_C(12):
{
float t_71 = v0->f8.f6;
float t_72 = v3.f11;
uint8_t t_73 = (t_71 >= t_72);
if (t_73) {
float t_74 = v0->f8.f6;
float t_75 = v3.f12;
t_73 = (t_74 <= t_75);
}
return t_73;
break;
}
case INT64_C(13):
{
int32_t t_76 = v0->f8.f10;
int32_t t_77 = v3.f2;
return (t_76 == t_77);
break;
}
case INT64_C(14):
{
int32_t t_78 = v3.f6;
int32_t t_79 = v3.f6;
int32_t t_80 = v3.f7;
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(t_79, t_80, &t_81), 0)) tn_panic(217, 16458449105, 0, 0);
int32_t t_82 = t_81;
tn_arr *r_83 = v0->f2; int64_t l_83 = r_83 ? r_83->len : 0; void *d_83 = r_83 ? r_83->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_78, t_82, l_83), 1), 1, 1.0)) {
for (v9 = t_78; v9 < t_82; v9++) {
double t_84 = ((double *)d_83)[(int64_t)v9];
if ((t_84 != (0.0))) {
return 1;
}
}
} else {
for (v9 = t_78; v9 < t_82; v9++) {
tn_arr * t_85 = v0->f2;
int64_t t_86 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16458449105, t_86, t_85->len);
double t_87 = ((double *)t_85->p)[t_86];
if ((t_87 != (0.0))) {
return 1;
}
}

}

return 0;
break;
}
default: {
return 0;
break;
}
}
}
static inline uint8_t f__every(S_overlay_rules_Known * v0, int32_t v1, int32_t v2, uint8_t v3) {
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 16458449114, 0, 0);
v4 = t_1;
for (;;) {
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16458449115, t_3, t_2->len);
int32_t t_4 = ((S_overlay_rules_OverlayTest *)t_2->p)[t_3].f3;
if (!(v4 < t_4)) break;
uint8_t t_5 = f_holds_overlay_rules(v0, v4, v2);
if ((t_5 == v3)) {
return 0;
}
tn_arr * t_6 = v0->f0;
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16458449117, t_7, t_6->len);
int32_t t_8 = ((S_overlay_rules_OverlayTest *)t_6->p)[t_7].f3;
v4 = t_8;
}


return 1;
}
static inline uint8_t f__chosen_overlay_rules(S_overlay_rules_Known * v0, S_overlay_rules_OverlayFilter v1, uint8_t v2) {
int32_t v3;
if ((!v2)) {
int32_t t_1 = v0->f8.f12;
uint8_t t_2 = (t_1 >= 0);
if (t_2) {
tn_arr * t_3 = v0->f5;
int32_t t_4 = v0->f8.f12;
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16458449123, t_5, t_3->len);
S_overlay_rules_OverlayThing t_6 = ((S_overlay_rules_OverlayThing *)t_3->p)[t_5];
uint8_t t_7 = f_matches_overlay_rules(v0, v1, t_6);
t_2 = t_7;
}
return t_2;
}
tn_arr * t_8 = v0->f7;
tn_arr * t_9 = t_8;
int32_t t_10 = t_9->len;
for (int64_t it_9 = 0; it_9 < t_10; it_9++) {
v3 = ((int32_t *)t_9->p)[it_9];
tn_arr * t_11 = v0->f5;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16458449124, t_12, t_11->len);
S_overlay_rules_OverlayThing t_13 = ((S_overlay_rules_OverlayThing *)t_11->p)[t_12];
uint8_t t_14 = f_matches_overlay_rules(v0, v1, t_13);
if (t_14) {
return 1;
}
}


return 0;
}
static inline S_overlay_rules_OverlayScene f_look_around_overlay_rules(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
S_overlay_rules_OverlayScene v5;
int32_t v6;
S_overlay_rules_OverlayThing v7;
float v8;
v5 = ((S_overlay_rules_OverlayScene){ .f0 = 0, .f1 = (-1), .f2 = 0 });
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v3->len; void *d_4 = (void *)v3->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t l_6 = v4->len; void *d_6 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) {
S_overlay_rules_OverlayThing t_7 = ((S_overlay_rules_OverlayThing *)d_3)[(int64_t)v6];
v7 = t_7;
int32_t t_8 = v7.f8;
uint8_t t_9 = ((t_8 & 16) == 0);
if (!t_9) {
int32_t t_10 = v7.f5;
t_9 = (t_10 < 0);
}
if (t_9) {
continue;
}
int32_t t_11 = v7.f8;
if (((t_11 & 32) != 0)) {
int32_t t_12 = v5.f0;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 16458449139, t_13, l_4);
((int32_t *)d_4)[t_13] = v6;
int32_t t_14 = v5.f0;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 16458449140, 0, 0);
v5.f0 = t_15;
}
int32_t t_16 = v7.f8;
uint8_t t_17 = ((t_16 & 64) != 0);
if (t_17) {
int32_t t_18 = v5.f1;
t_17 = (t_18 < 0);
}
if (t_17) {
v5.f1 = v6;
}
int32_t t_19 = v7.f5;
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_5, 0)) tn_panic(1, 16458449143, t_20, l_5);
float t_21 = ((S_overlay_rules_OverlayKind *)d_5)[t_20].f1;
v8 = t_21;
uint8_t t_22 = (v8 >= (0.0f));
if (t_22) {
t_22 = (v2 != 0);
}
uint8_t t_23 = t_22;
if (t_23) {
int32_t t_24 = v7.f6;
t_23 = (t_24 == v2);
}
if (t_23) {
int32_t t_25 = v5.f2;
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_6, 0)) tn_panic(1, 16458449145, t_26, l_6);
float t_27 = v7.f0.f0;
float t_28 = v7.f0.f2;
S_vec3 t_29 = f_shader_new_vec3_float_float_float(t_27, t_28, v8);
((S_vec3 *)d_6)[t_26] = t_29;
int32_t t_30 = v5.f2;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 1, &t_31), 0)) tn_panic(217, 16458449146, 0, 0);
v5.f2 = t_31;
}
}
} else {
for (v6 = 0; v6 < t_2; v6++) {
int64_t t_32 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_3, 0)) tn_panic(1, 16458449136, t_32, l_3);
S_overlay_rules_OverlayThing t_33 = ((S_overlay_rules_OverlayThing *)d_3)[t_32];
v7 = t_33;
int32_t t_34 = v7.f8;
uint8_t t_35 = ((t_34 & 16) == 0);
if (!t_35) {
int32_t t_36 = v7.f5;
t_35 = (t_36 < 0);
}
if (t_35) {
continue;
}
int32_t t_37 = v7.f8;
if (((t_37 & 32) != 0)) {
int32_t t_38 = v5.f0;
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_4, 0)) tn_panic(1, 16458449139, t_39, l_4);
((int32_t *)d_4)[t_39] = v6;
int32_t t_40 = v5.f0;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, 1, &t_41), 0)) tn_panic(217, 16458449140, 0, 0);
v5.f0 = t_41;
}
int32_t t_42 = v7.f8;
uint8_t t_43 = ((t_42 & 64) != 0);
if (t_43) {
int32_t t_44 = v5.f1;
t_43 = (t_44 < 0);
}
if (t_43) {
v5.f1 = v6;
}
int32_t t_45 = v7.f5;
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_5, 0)) tn_panic(1, 16458449143, t_46, l_5);
float t_47 = ((S_overlay_rules_OverlayKind *)d_5)[t_46].f1;
v8 = t_47;
uint8_t t_48 = (v8 >= (0.0f));
if (t_48) {
t_48 = (v2 != 0);
}
uint8_t t_49 = t_48;
if (t_49) {
int32_t t_50 = v7.f6;
t_49 = (t_50 == v2);
}
if (t_49) {
int32_t t_51 = v5.f2;
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_6, 0)) tn_panic(1, 16458449145, t_52, l_6);
float t_53 = v7.f0.f0;
float t_54 = v7.f0.f2;
S_vec3 t_55 = f_shader_new_vec3_float_float_float(t_53, t_54, v8);
((S_vec3 *)d_6)[t_52] = t_55;
int32_t t_56 = v5.f2;
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(t_56, 1, &t_57), 0)) tn_panic(217, 16458449146, 0, 0);
v5.f2 = t_57;
}
}

}

return v5;
}
static inline float f_fade_overlay_rules(tn_arr * v0, int32_t v1, uint8_t v2, double v3, float v4, float v5) {
S_overlay_rules_OverlayFade v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16458449164, t_1, v0->len);
S_overlay_rules_OverlayFade t_2 = ((S_overlay_rules_OverlayFade *)v0->p)[t_1];
v6 = t_2;
if (v2) {
int32_t t_3 = v6.f2;
if ((t_3 == 0)) {
v6.f2 = 1;
v6.f0 = v3;
}
v6.f1 = v3;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16458449171, t_4, v0->len);
((S_overlay_rules_OverlayFade *)v0->p)[t_4] = v6;
float t_5;
uint8_t t_6 = ((uint8_t)tn_lt_f32((0.0f), v4));
switch (t_6) {
case INT64_C(1):
{
double t_7 = v6.f0;
double t_8 = tn_max_f64(((v3 - t_7) / ((double)v4)), (0.0));
double t_9 = tn_min_f64(t_8, (1.0));
t_5 = ((float)t_9);
break;
}
default: {
t_5 = (1.0f);
break;
}
}
return t_5;
}
v6.f2 = 0;
int64_t t_10 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16458449175, t_10, v0->len);
((S_overlay_rules_OverlayFade *)v0->p)[t_10] = v6;
uint8_t t_11 = ((uint8_t)tn_lt_f32((0.0f), v5));
if (t_11) {
double t_12 = v6.f1;
t_11 = (t_12 >= (0.0));
}
uint8_t t_13 = t_11;
if (t_13) {
double t_14 = v6.f1;
t_13 = ((uint8_t)tn_lt_f64((v3 - t_14), ((double)v5)));
}
if (t_13) {
double t_15 = v6.f1;
return ((float)((1.0) - ((v3 - t_15) / ((double)v5))));
}
return (-1.0f);
}
static inline S_overlay_rules_OverlaySpot f__spot_overlay_rules(S_overlay_rules_Known * v0, S_vec3 v1) {
int32_t t_1 = v0->f8.f7;
S_overlay_rules_OverlaySpot t_2 = f__place_overlay_rules(v1, (-1), (-1), t_1);
return t_2;
}
static inline S_overlay_rules_OverlaySpot f__at_thing(S_overlay_rules_Known * v0, int32_t v1) {
tn_arr * t_1 = v0->f5;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16458449194, t_2, t_1->len);
S_vec3 t_3 = ((S_overlay_rules_OverlayThing *)t_1->p)[t_2].f0;
tn_arr * t_4 = v0->f5;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16458449194, t_5, t_4->len);
int32_t t_6 = ((S_overlay_rules_OverlayThing *)t_4->p)[t_5].f5;
tn_arr * t_7 = v0->f5;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16458449194, t_8, t_7->len);
int32_t t_9 = ((S_overlay_rules_OverlayThing *)t_7->p)[t_8].f6;
S_overlay_rules_OverlaySpot t_10 = f__place_overlay_rules(t_3, v1, t_6, t_9);
return t_10;
}
static inline S_overlay_rules_OverlaySpot f__place_overlay_rules(S_vec3 v0, int32_t v1, int32_t v2, int32_t v3) {
S_overlay_rules_OverlaySpot t_1 = (S_overlay_rules_OverlaySpot){ .f0 = v0, .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = (0.0f), .f7 = (1.0f), .f8 = (0.0f), .f9 = v1, .f10 = (-1), .f11 = v2, .f12 = v3, .f13 = 1, .f14 = 0, .f15 = 0 };
return t_1;
}
static inline int32_t f__put_overlay_rules(tn_arr * v0, int32_t v1, S_overlay_rules_OverlaySpot v2, int32_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 >= v3)) {
return v1;
}
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16458449204, t_1, v0->len);
((S_overlay_rules_OverlaySpot *)v0->p)[t_1] = v2;
return (v1 + 1);
}
static inline int32_t f_most_overlay_rules(uint8_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = 2147483647;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v1 == 0);
switch (t_4) {
case INT64_C(1):
{
t_3 = 48;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v1 == 1);
switch (t_6) {
case INT64_C(1):
{
t_5 = 192;
break;
}
default: {
t_5 = 1024;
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
static inline uint8_t f__of_units(int32_t v0) {
uint8_t t_1 = (v0 == 1);
if (!t_1) {
t_1 = (v0 == 2);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 3);
}
return t_2;
}
static inline int32_t f_spots_overlay_rules(S_overlay_rules_Known * v0, S_overlay_look_OverlayRow v1, S_overlay_look_OverlayStyle v2, S_overlay_look_OverlayEvent v3, S_overlay_rules_OverlayParts v4, int32_t v5, uint8_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11) {
S_overlay_rules_OverlayNow v12;
int32_t v13;
float v14;
uint8_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
S_overlay_rules_OverlayThing v20;
S_vec3 v21;
S_overlay_rules_OverlaySpot v22;
S_overlay_rules_OverlaySpot v23;
S_overlay_rules_OverlaySpot v24;
S_vec3 v25;
int32_t v26;
int32_t v27;
int32_t v28;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_overlay_rules_OverlayNow t_1 = v0->f8;
v12 = t_1;
int32_t t_2 = v1.f3;
v13 = t_2;
v14 = (1.0f);
uint8_t t_3 = f__of_units(v13);
if ((!t_3)) {
uint8_t t_4 = v6;
if (!t_4) {
int32_t t_5 = v4.f2;
uint8_t t_6 = f_holds_overlay_rules(v0, t_5, (-1));
t_4 = t_6;
}
v15 = t_4;
if ((v13 != 13)) {
double t_7 = v12.f0;
float t_8 = v2.f26;
float t_9 = v2.f27;
tn_ks = ks; tn_ksd = 0;
float t_10 = f_fade_overlay_rules(v7, v5, v15, t_7, t_8, t_9);
v14 = t_10;
if (((uint8_t)tn_lt_f32(v14, (0.0f)))) {
return 0;
}
} else {
if ((!v15)) {
return 0;
}
}
}
int32_t t_11 = v1.f1;
int32_t t_12 = v12.f15;
int32_t t_13 = f_most_overlay_rules((t_11 != 0), t_12);
int32_t t_14 = v11->len;
int32_t t_15 = t_14 < t_13 ? t_14 : t_13;
v16 = t_15;
v17 = 0;
int32_t t_16 = v13;
switch (t_16) {
case INT64_C(1):
case INT64_C(2):
case INT64_C(3):
{
if ((v13 == 2)) {
int32_t t_17 = v12.f12;
uint8_t t_18 = (t_17 >= 0);
if (t_18) {
int32_t t_19 = v12.f12;
uint8_t t_20 = f__wanted_overlay_rules(v0, v4, t_19, v6);
t_18 = t_20;
}
if (t_18) {
int32_t t_21 = v12.f12;
S_overlay_rules_OverlaySpot t_22 = f__at_thing(v0, t_21);
tn_ks = ks; tn_ksd = 0;
int32_t t_23 = f__put_overlay_rules(v11, v17, t_22, v16);
v17 = t_23;
}
} else {
uint8_t t_24 = (v13 == 1);
if (t_24) {
tn_arr * t_25 = v0->f7;
int32_t t_26 = t_25->len;
uint8_t t_27 = (t_26 > 0);
if (!t_27) {
t_27 = (!v6);
}
t_24 = t_27;
}
if (t_24) {
tn_arr * t_28 = v0->f7;
tn_arr * t_29 = t_28;
int32_t t_30 = t_29->len;
for (int64_t it_29 = 0; it_29 < t_30; it_29++) {
v18 = ((int32_t *)t_29->p)[it_29];
if ((v17 >= v16)) {
break;
}
uint8_t t_31 = f__wanted_overlay_rules(v0, v4, v18, v6);
if (t_31) {
S_overlay_rules_OverlaySpot t_32 = f__at_thing(v0, v18);
tn_ks = ks; tn_ksd = 0;
int32_t t_33 = f__put_overlay_rules(v11, v17, t_32, v16);
v17 = t_33;
}
}


} else {
tn_arr * t_34 = v0->f5;
int32_t t_35 = t_34->len;
int32_t t_36 = t_35;
{
for (v19 = 0; v19 < t_36; v19++) {
tn_arr * t_37 = v0->f5;
int64_t t_38 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16458449242, t_38, t_37->len);
S_overlay_rules_OverlayThing t_39 = ((S_overlay_rules_OverlayThing *)t_37->p)[t_38];
v20 = t_39;
if ((v17 >= v16)) {
break;
}
int32_t t_40 = v20.f8;
uint8_t t_41 = ((t_40 & 16) != 0);
if (t_41) {
uint8_t t_42 = f__wanted_overlay_rules(v0, v4, v19, v6);
t_41 = t_42;
}
if (t_41) {
S_overlay_rules_OverlaySpot t_43 = f__at_thing(v0, v19);
tn_ks = ks; tn_ksd = 0;
int32_t t_44 = f__put_overlay_rules(v11, v17, t_43, v16);
v17 = t_44;
}
}

}

}
}
return v17;
break;
}
case INT64_C(0):
{
int32_t t_45 = v12.f10;
if ((t_45 == 0)) {
return 0;
}
S_vec3 t_46 = v12.f2;
v21 = t_46;
S_vec3 t_47;
int32_t t_48 = v1.f10;
uint8_t t_49 = (t_48 != 0);
switch (t_49) {
case INT64_C(1):
{
float t_50 = v21.f0;
float t_51 = floorf(t_50);
float t_52 = v21.f1;
float t_53 = v21.f2;
float t_54 = floorf(t_53);
S_vec3 t_55 = f_shader_new_vec3_float_float_float((t_51 + (0.5f)), t_52, (t_54 + (0.5f)));
t_47 = t_55;
break;
}
default: {
t_47 = v21;
break;
}
}
S_overlay_rules_OverlaySpot t_56 = f__spot_overlay_rules(v0, t_47);
tn_ks = ks; tn_ksd = 0;
int32_t t_57 = f__put_overlay_rules(v11, v17, t_56, v16);
v17 = t_57;
break;
}
case INT64_C(4):
{
int32_t t_58 = v12.f8;
if ((t_58 < 0)) {
return 0;
}
S_vec3 t_59 = v12.f3;
S_overlay_rules_OverlaySpot t_60 = f__spot_overlay_rules(v0, t_59);
v22 = t_60;
int32_t t_61 = v12.f8;
v22.f11 = t_61;
int32_t t_62 = v12.f9;
v22.f13 = t_62;
tn_ks = ks; tn_ksd = 0;
int32_t t_63 = f__put_overlay_rules(v11, v17, v22, v16);
v17 = t_63;
break;
}
case INT64_C(5):
{
int32_t t_64 = v10->len;
if ((t_64 < 4)) {
return 0;
}
int64_t t_65 = (int64_t)0;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449263, t_65, v10->len);
float t_66 = ((float *)v10->p)[t_65];
int64_t t_67 = (int64_t)2;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449263, t_67, v10->len);
float t_68 = ((float *)v10->p)[t_67];
int64_t t_69 = (int64_t)1;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449263, t_69, v10->len);
float t_70 = ((float *)v10->p)[t_69];
int64_t t_71 = (int64_t)3;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449263, t_71, v10->len);
float t_72 = ((float *)v10->p)[t_71];
S_vec3 t_73 = f_shader_new_vec3_float_float_float((t_66 + (t_68 * (0.5f))), (0.0f), (t_70 + (t_72 * (0.5f))));
S_overlay_rules_OverlaySpot t_74 = f__spot_overlay_rules(v0, t_73);
v23 = t_74;
int64_t t_75 = (int64_t)0;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449264, t_75, v10->len);
float t_76 = ((float *)v10->p)[t_75];
v23.f1 = t_76;
int64_t t_77 = (int64_t)1;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449265, t_77, v10->len);
float t_78 = ((float *)v10->p)[t_77];
v23.f2 = t_78;
int64_t t_79 = (int64_t)2;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449266, t_79, v10->len);
float t_80 = ((float *)v10->p)[t_79];
v23.f3 = t_80;
int64_t t_81 = (int64_t)3;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449267, t_81, v10->len);
float t_82 = ((float *)v10->p)[t_81];
v23.f4 = t_82;
tn_ks = ks; tn_ksd = 0;
int32_t t_83 = f__put_overlay_rules(v11, v17, v23, v16);
v17 = t_83;
break;
}
case INT64_C(6):
{
float t_84 = v1.f8;
float t_85 = v1.f9;
S_vec3 t_86 = f_shader_new_vec3_float_float_float(t_84, (0.0f), t_85);
S_overlay_rules_OverlaySpot t_87 = f__spot_overlay_rules(v0, t_86);
tn_ks = ks; tn_ksd = 0;
int32_t t_88 = f__put_overlay_rules(v11, v17, t_87, v16);
v17 = t_88;
break;
}
case INT64_C(7):
{
S_vec3 t_89 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_overlay_rules_OverlaySpot t_90 = f__spot_overlay_rules(v0, t_89);
v24 = t_90;
float t_91 = v1.f8;
v24.f5 = t_91;
float t_92 = v1.f9;
v24.f6 = t_92;
tn_ks = ks; tn_ksd = 0;
int32_t t_93 = f__put_overlay_rules(v11, v17, v24, v16);
v17 = t_93;
break;
}
case INT64_C(12):
{
S_vec3 t_94 = v12.f4;
S_overlay_rules_OverlaySpot t_95 = f__spot_overlay_rules(v0, t_94);
tn_ks = ks; tn_ksd = 0;
int32_t t_96 = f__put_overlay_rules(v11, v17, t_95, v16);
v17 = t_96;
break;
}
case INT64_C(11):
{
tn_arr * t_97 = v9;
int32_t t_98 = t_97->len;
for (int64_t it_97 = 0; it_97 < t_98; it_97++) {
v25 = ((S_vec3 *)t_97->p)[it_97];
S_overlay_rules_OverlaySpot t_99 = f__spot_overlay_rules(v0, v25);
tn_ks = ks; tn_ksd = 0;
int32_t t_100 = f__put_overlay_rules(v11, v17, t_99, v16);
v17 = t_100;
}


break;
}
case INT64_C(13):
{
int32_t t_101 = v8->len;
int32_t t_102 = t_101;
int64_t l_103 = v8->len; void *d_103 = (void *)v8->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_102, l_103), 1), 1, 1.0)) {
for (v26 = 0; v26 < t_102; v26++) {
int64_t t_104 = (int64_t)v26;
int32_t t_105 = ((S_overlay_rules_OverlayPopup *)d_103)[t_104].f6;
if ((t_105 == v5)) {
S_overlay_rules_OverlayPopup t_106 = ((S_overlay_rules_OverlayPopup *)d_103)[(int64_t)v26];
double t_107 = v12.f0;
S_overlay_rules_OverlaySpot t_108 = f__rising_overlay_rules(t_106, v26, t_107, v2, v3);
int32_t t_109 = v11->len;
tn_ks = ks; tn_ksd = 0;
int32_t t_110 = f__put_overlay_rules(v11, v17, t_108, t_109);
v17 = t_110;
}
}
} else {
for (v26 = 0; v26 < t_102; v26++) {
int64_t t_111 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)l_103, 0)) tn_panic(1, 16458449280, t_111, l_103);
int32_t t_112 = ((S_overlay_rules_OverlayPopup *)d_103)[t_111].f6;
if ((t_112 == v5)) {
int64_t t_113 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)l_103, 0)) tn_panic(1, 16458449280, t_113, l_103);
S_overlay_rules_OverlayPopup t_114 = ((S_overlay_rules_OverlayPopup *)d_103)[t_113];
double t_115 = v12.f0;
S_overlay_rules_OverlaySpot t_116 = f__rising_overlay_rules(t_114, v26, t_115, v2, v3);
int32_t t_117 = v11->len;
tn_ks = ks; tn_ksd = 0;
int32_t t_118 = f__put_overlay_rules(v11, v17, t_116, t_117);
v17 = t_118;
}
}

}

break;
}
default: {
tn_arr * t_119 = v0->f7;
tn_arr * t_120 = t_119;
int32_t t_121 = t_120->len;
for (int64_t it_120 = 0; it_120 < t_121; it_120++) {
v27 = ((int32_t *)t_120->p)[it_120];
uint8_t t_122 = v6;
if (!t_122) {
int32_t t_123 = v4.f2;
uint8_t t_124 = f_holds_overlay_rules(v0, t_123, v27);
t_122 = t_124;
}
if (t_122) {
S_overlay_rules_OverlaySpot t_125 = f__at_thing(v0, v27);
int32_t t_126 = v11->len;
tn_ks = ks; tn_ksd = 0;
int32_t t_127 = f__put_overlay_rules(v11, v17, t_125, t_126);
v17 = t_127;
}
}


break;
}
}
if ((v14 < (1.0f))) {
int32_t t_128 = v17;
int64_t l_129 = v11->len; void *d_129 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_128, l_129), 1), 1, 1.0)) {
for (v28 = 0; v28 < t_128; v28++) {
int64_t t_130 = (int64_t)v28;
float t_131 = ((S_overlay_rules_OverlaySpot *)d_129)[t_130].f7;
((S_overlay_rules_OverlaySpot *)d_129)[t_130].f7 = (t_131 * v14);
}
} else {
for (v28 = 0; v28 < t_128; v28++) {
int64_t t_132 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_129, 0)) tn_panic(1, 16458449284, t_132, l_129);
float t_133 = ((S_overlay_rules_OverlaySpot *)d_129)[t_132].f7;
((S_overlay_rules_OverlaySpot *)d_129)[t_132].f7 = (t_133 * v14);
}

}

}
return v17;
}
static inline uint8_t f__wanted_overlay_rules(S_overlay_rules_Known * v0, S_overlay_rules_OverlayParts v1, int32_t v2, uint8_t v3) {
S_overlay_rules_OverlayFilter t_1 = v1.f0;
tn_arr * t_2 = v0->f5;
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16458449289, t_3, t_2->len);
S_overlay_rules_OverlayThing t_4 = ((S_overlay_rules_OverlayThing *)t_2->p)[t_3];
uint8_t t_5 = f_matches_overlay_rules(v0, t_1, t_4);
uint8_t t_6 = t_5;
if (t_6) {
uint8_t t_7 = v3;
if (!t_7) {
int32_t t_8 = v1.f2;
uint8_t t_9 = f_holds_overlay_rules(v0, t_8, v2);
t_7 = t_9;
}
t_6 = t_7;
}
return t_6;
}
static inline S_overlay_rules_OverlaySpot f__rising_overlay_rules(S_overlay_rules_OverlayPopup v0, int32_t v1, double v2, S_overlay_look_OverlayStyle v3, S_overlay_look_OverlayEvent v4) {
float v5;
float v6;
S_overlay_rules_OverlaySpot v7;
double t_1 = v0.f0;
v5 = ((float)(v2 - t_1));
v6 = (1.0f);
float t_2 = v3.f27;
if (((uint8_t)tn_lt_f32((0.0f), t_2))) {
float t_3 = v4.f0;
float t_4 = v3.f27;
float t_5 = tn_max_f32(((t_3 - v5) / t_4), (0.0f));
float t_6 = tn_min_f32(t_5, (1.0f));
v6 = t_6;
}
float t_7 = v3.f26;
if (((uint8_t)tn_lt_f32((0.0f), t_7))) {
float t_8 = v3.f26;
float t_9 = tn_max_f32((v5 / t_8), (0.0f));
float t_10 = tn_min_f32(t_9, (1.0f));
v6 = (v6 * t_10);
}
float t_11 = v0.f2.f0;
float t_12 = v0.f4;
float t_13 = v0.f2.f1;
float t_14 = v0.f2.f2;
float t_15 = v0.f5;
S_vec3 t_16 = f_shader_new_vec3_float_float_float((t_11 + t_12), t_13, (t_14 + t_15));
int32_t t_17 = v0.f10;
int32_t t_18 = v0.f8;
S_overlay_rules_OverlaySpot t_19 = f__place_overlay_rules(t_16, (-1), t_17, t_18);
v7 = t_19;
v7.f7 = v6;
v7.f8 = v5;
v7.f10 = v1;
return v7;
}
static tn_arr * f_on_units_overlay_rules(S_overlay_rules_Known * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
tn_arr * v5;
int32_t v6;
S_overlay_rules_OverlayThing v7;
int32_t v8;
S_overlay_look_OverlayRow v9;
uint8_t v10;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5173, 16458449306);
v5 = t_1;
tn_arr * t_2 = v0->f5;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v6 = 0; v6 < t_4; v6++) {
tn_arr * t_5 = v0->f5;
int64_t t_6 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16458449308, t_6, t_5->len);
S_overlay_rules_OverlayThing t_7 = ((S_overlay_rules_OverlayThing *)t_5->p)[t_6];
v7 = t_7;
int32_t t_8 = v7.f8;
uint8_t t_9 = ((t_8 & 16) == 0);
if (!t_9) {
int32_t t_10 = v7.f5;
t_9 = (t_10 < 0);
}
if (t_9) {
continue;
}
tn_arr * t_11 = v3;
for (int64_t it_11 = 0; it_11 < t_11->len; it_11++) {
v8 = ((int32_t *)t_11->p)[it_11];
int64_t t_12 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16458449311, t_12, v1->len);
S_overlay_look_OverlayRow t_13 = ((S_overlay_look_OverlayRow *)v1->p)[t_12];
v9 = t_13;
int32_t t_14 = v9.f0;
if ((t_14 == 0)) {
continue;
}
int32_t t_15 = v4->len;
uint8_t t_16 = (v8 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 16458449313, t_17, v4->len);
int32_t t_18 = ((tn_u8 *)v4->p)[t_17];
t_16 = (t_18 != 0);
}
v10 = t_16;
int32_t t_19 = v9.f3;
uint8_t t_20 = (t_19 == 1);
if (t_20) {
int32_t t_21 = v7.f8;
t_20 = ((t_21 & 32) == 0);
}
uint8_t t_22 = t_20;
if (t_22) {
uint8_t t_23 = v10;
if (t_23) {
tn_arr * t_24 = v0->f7;
int32_t t_25 = t_24->len;
t_23 = (t_25 == 0);
}
t_22 = (!t_23);
}
if (t_22) {
continue;
}
int32_t t_26 = v9.f3;
uint8_t t_27 = (t_26 == 2);
if (t_27) {
int32_t t_28 = v0->f8.f12;
t_27 = (v6 != t_28);
}
if (t_27) {
continue;
}
int64_t t_29 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16458449316, t_29, v2->len);
S_overlay_rules_OverlayParts t_30 = ((S_overlay_rules_OverlayParts *)v2->p)[t_29];
uint8_t t_31 = f__wanted_overlay_rules(v0, t_30, v6, v10);
if ((!t_31)) {
continue;
}
tn_del_alive(v5, 0, 16458449317);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = v6;
tn_del_alive(v5, 0, 16458449318);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = v8;
}


}

}

return v5;
}
static inline S_overlay_rules_OverlayLeft f_expire_overlay_rules(tn_arr * v0, double v1, tn_arr * v2, tn_arr * v3) {
S_overlay_rules_OverlayLeft v4;
int32_t v5;
int32_t v6;
S_overlay_rules_OverlayPopup v7;
uint8_t v8;
S_overlay_rules_OverlayBounty v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v4 = ((S_overlay_rules_OverlayLeft){ .f0 = 0, .f1 = 0 });
v5 = 0;
int32_t t_1 = v2->len;
int32_t t_2 = t_1;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
{
for (v6 = 0; v6 < t_2; v6++) {
int64_t t_6 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 16458449369, t_6, l_3);
S_overlay_rules_OverlayPopup t_7 = ((S_overlay_rules_OverlayPopup *)d_3)[t_6];
v7 = t_7;
int32_t t_8 = v7.f6;
int32_t t_9 = v0->len;
uint8_t t_10 = (t_8 < t_9);
if (t_10) {
double t_11 = v7.f0;
int32_t t_12 = v7.f6;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 16458449370, t_13, l_4);
float t_14 = ((S_overlay_look_OverlayEvent *)d_4)[t_13].f0;
t_10 = (!((uint8_t)tn_lt_f64(((double)t_14), (v1 - t_11))));
}
v8 = t_10;
for (;;) {
int32_t t_15 = v3->len;
uint8_t t_16 = (v5 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_5, 0)) tn_panic(1, 16458449371, t_17, l_5);
int32_t t_18 = ((S_overlay_rules_OverlayBounty *)d_5)[t_17].f2;
t_16 = (t_18 == v6);
}
if (!t_16) break;
if (v8) {
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_5, 0)) tn_panic(1, 16458449373, t_19, l_5);
S_overlay_rules_OverlayBounty t_20 = ((S_overlay_rules_OverlayBounty *)d_5)[t_19];
v9 = t_20;
int32_t t_21 = v4.f0;
v9.f2 = t_21;
int32_t t_22 = v4.f1;
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_5, 0)) tn_panic(1, 16458449375, t_23, l_5);
((S_overlay_rules_OverlayBounty *)d_5)[t_23] = v9;
int32_t t_24 = v4.f1;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 16458449376, 0, 0);
v4.f1 = t_25;
}
v5 = (v5 + 1);
}


if ((!v8)) {
continue;
}
int32_t t_26 = v4.f0;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_3, 0)) tn_panic(1, 16458449381, t_27, l_3);
((S_overlay_rules_OverlayPopup *)d_3)[t_27] = v7;
int32_t t_28 = v4.f0;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, 1, &t_29), 0)) tn_panic(217, 16458449382, 0, 0);
v4.f0 = t_29;
}

}

return v4;
}
static inline float f_aside(int32_t v0, int32_t v1) {
int64_t v2;
int64_t v3;
if (1) {
int64_t t_1 = f_shader_cvt_u32_int(v0);
v2 = t_1;
int64_t t_2 = f_shader_cvt_u32_u32(INT64_C(2654435761));
int64_t t_3 = f_shader_u32((v2 * t_2));
int64_t t_4 = f_shader_cvt_u32_int(v1);
int64_t t_5 = f_shader_cvt_u32_u32(INT64_C(2654435769));
int64_t t_6 = f_shader_u32((t_4 + t_5));
int64_t t_7 = f_shader_u32(((int64_t)((uint64_t)v2 << (6 & 63))));
int64_t t_8 = f_shader_u32((t_6 + t_7));
int64_t t_9 = f_shader_u32((t_8 + (v2 >> (2 & 63))));
v3 = (t_3 ^ t_9);
int64_t t_10 = f_shader_cvt_u32_u32(INT64_C(2246822519));
int64_t t_11 = f_shader_u32(((v3 ^ (v3 >> (15 & 63))) * t_10));
v3 = t_11;
v3 = (v3 ^ (v3 >> (13 & 63)));
int64_t t_12 = f_shader_cvt_u32_int(65535);
return ((((float)((int32_t)((v3 & t_12)))) / (32767.5f)) - (1.0f));
}
}
static inline uint8_t f__in_sight(S_overlay_rules_Sight * v0, int32_t v1, int32_t v2) {
uint8_t t_1 = v0->f3;
if ((!t_1)) {
return 1;
}
uint8_t t_2 = (v1 >= 0);
if (t_2) {
t_2 = (v2 >= 0);
}
uint8_t t_3 = t_2;
if (t_3) {
int32_t t_4 = v0->f0;
t_3 = (v1 < t_4);
}
uint8_t t_5 = t_3;
if (t_5) {
int32_t t_6 = v0->f1;
t_5 = (v2 < t_6);
}
uint8_t t_7 = t_5;
if (t_7) {
int32_t t_8 = v0->f0;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v2, t_8, &t_9), 0)) tn_panic(217, 16458449407, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 16458449407, 0, 0);
tn_arr * t_11 = v0->f2;
int32_t t_12 = t_11->len;
t_7 = (t_10 < t_12);
}
uint8_t t_13 = t_7;
if (t_13) {
tn_arr * t_14 = v0->f2;
int32_t t_15 = v0->f0;
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v2, t_15, &t_16), 0)) tn_panic(217, 16458449407, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v1, &t_17), 0)) tn_panic(217, 16458449407, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16458449407, t_18, t_14->len);
int32_t t_19 = ((tn_u8 *)t_14->p)[t_18];
t_13 = (t_19 == 2);
}
return t_13;
}
static inline float f__amount_overlay_rules(int64_t v0) {
return ((float)(((double)v0) / (65536.0)));
}
static tn_arr * f_happened_overlay_rules(S_overlay_rules_Known * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_overlay_rules_Sight * v5, tn_arr * v6, tn_arr * v7, void * v8) {
tn_arr * v9;
tn_arr * v10;
S_overlay_rules_OverlayPopup v11;
int32_t v12;
S_overlay_rules_OverlayNews v13;
int32_t v14;
S_overlay_look_OverlayRow v15;
int32_t v16;
S_overlay_look_OverlayEvent v17;
S_overlay_rules_OverlayParts v18;
uint8_t v19;
S_overlay_rules_OverlayPopup v20;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_overlay_rules_OverlayPopup), 16458449418);
v9 = t_1;
int32_t t_2 = v1->len;
tn_arr * t_3 = tn_del_arr_fill(t_2, &(int32_t){ 0 }, 4, 5173, 16458449419);
v10 = t_3;
tn_arr * t_4 = v6;
int32_t t_5 = t_4->len;
int64_t l_6 = v10->len; void *d_6 = (void *)v10->p;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) {
v11 = ((S_overlay_rules_OverlayPopup *)t_4->p)[it_4];
int32_t t_7 = v11.f6;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 16458449420, t_8, l_6);
int32_t t_9 = ((int32_t *)d_6)[t_8];
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 16458449420, 0, 0);
((int32_t *)d_6)[t_8] = t_10;
}


int32_t t_11;
int32_t t_12 = v0->f8.f15;
uint8_t t_13 = (t_12 == 0);
switch (t_13) {
case INT64_C(1):
{
t_11 = 24;
break;
}
default: {
int32_t t_14;
int32_t t_15 = v0->f8.f15;
uint8_t t_16 = (t_15 == 1);
switch (t_16) {
case INT64_C(1):
{
t_14 = 96;
break;
}
default: {
t_14 = 256;
break;
}
}
t_11 = t_14;
break;
}
}
v12 = t_11;
tn_arr * t_17 = v4;
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) {
v13 = ((S_overlay_rules_OverlayNews *)t_17->p)[it_17];
int32_t t_18 = v1->len;
int32_t t_19 = t_18;
{
for (v14 = 0; v14 < t_19; v14++) {
int64_t t_20 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 16458449424, t_20, v1->len);
S_overlay_look_OverlayRow t_21 = ((S_overlay_look_OverlayRow *)v1->p)[t_20];
v15 = t_21;
int32_t t_22 = v15.f0;
uint8_t t_23 = (t_22 == 0);
if (!t_23) {
int32_t t_24 = v15.f31;
t_23 = (t_24 == 0);
}
uint8_t t_25 = t_23;
if (!t_25) {
tn_arr * t_26 = v0->f1;
int64_t t_27 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16458449425, t_27, v3->len);
int32_t t_28 = ((S_overlay_rules_OverlayParts *)v3->p)[t_27].f3;
int64_t t_29 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v3->len, 0)) tn_panic(1, 16458449425, t_29, v3->len);
int32_t t_30 = ((S_overlay_rules_OverlayParts *)v3->p)[t_29].f4;
int32_t t_31 = v13.f4;
uint8_t t_32 = f__listed_overlay_rules(t_26, t_28, t_30, t_31);
t_25 = (!t_32);
}
if (t_25) {
continue;
}
int64_t t_33 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449426, t_33, v10->len);
int32_t t_34 = ((int32_t *)v10->p)[t_33];
int64_t t_35 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v2->len, 0)) tn_panic(1, 16458449426, t_35, v2->len);
int32_t t_36 = ((S_overlay_look_OverlayEvent *)v2->p)[t_35].f6;
uint8_t t_37 = (t_34 >= t_36);
if (!t_37) {
int32_t t_38 = v15.f1;
uint8_t t_39 = (t_38 == 0);
if (t_39) {
int32_t t_40 = v6->len;
int32_t t_41 = v9->len;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_40, t_41, &t_42), 0)) tn_panic(217, 16458449426, 0, 0);
t_39 = (t_42 >= v12);
}
t_37 = t_39;
}
if (t_37) {
continue;
}
int64_t t_43 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 16458449427, t_43, v2->len);
S_overlay_look_OverlayEvent t_44 = ((S_overlay_look_OverlayEvent *)v2->p)[t_43];
int64_t t_45 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v3->len, 0)) tn_panic(1, 16458449427, t_45, v3->len);
S_overlay_rules_OverlayFilter t_46 = ((S_overlay_rules_OverlayParts *)v3->p)[t_45].f1;
int32_t t_47 = v6->len;
int32_t t_48 = v9->len;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_47, t_48, &t_49), 0)) tn_panic(217, 16458449427, 0, 0);
uint8_t t_50 = f__heard_overlay_rules(v0, v14, t_44, t_46, v13, v4, v5, t_49, v9, v8);
if (t_50) {
int64_t t_51 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449427, t_51, v10->len);
int32_t t_52 = ((int32_t *)v10->p)[t_51];
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 16458449427, 0, 0);
((int32_t *)v10->p)[t_51] = t_53;
}
}

}

}


int32_t t_54 = v7->len;
int32_t t_55 = v1->len;
int32_t t_56 = t_55 < t_54 ? t_55 : t_54;
int32_t t_57 = t_56;
{
for (v16 = 0; v16 < t_57; v16++) {
int64_t t_58 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v7->len, 0)) tn_panic(1, 16458449431, t_58, v7->len);
int32_t t_59 = ((tn_u8 *)v7->p)[t_58];
uint8_t t_60 = (t_59 == 0);
if (!t_60) {
int64_t t_61 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v1->len, 0)) tn_panic(1, 16458449431, t_61, v1->len);
int32_t t_62 = ((S_overlay_look_OverlayRow *)v1->p)[t_61].f31;
t_60 = (t_62 == 0);
}
uint8_t t_63 = t_60;
if (!t_63) {
int64_t t_64 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v10->len, 0)) tn_panic(1, 16458449431, t_64, v10->len);
int32_t t_65 = ((int32_t *)v10->p)[t_64];
t_63 = (t_65 > 0);
}
if (t_63) {
continue;
}
int64_t t_66 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v2->len, 0)) tn_panic(1, 16458449432, t_66, v2->len);
S_overlay_look_OverlayEvent t_67 = ((S_overlay_look_OverlayEvent *)v2->p)[t_66];
v17 = t_67;
int64_t t_68 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v3->len, 0)) tn_panic(1, 16458449433, t_68, v3->len);
S_overlay_rules_OverlayParts t_69 = ((S_overlay_rules_OverlayParts *)v3->p)[t_68];
v18 = t_69;
int32_t t_70 = v0->f8.f10;
uint8_t t_71 = (t_70 == 0);
if (t_71) {
tn_arr * t_72 = v0->f5;
int32_t t_73 = t_72->len;
t_71 = (t_73 > 0);
}
v19 = t_71;
double t_74 = v0->f8.f0;
int32_t t_75 = v0->f8.f7;
int32_t t_76 = v0->f8.f7;
int32_t t_77;
uint8_t t_78 = v19;
switch (t_78) {
case INT64_C(1):
{
tn_arr * t_79 = v0->f5;
int64_t t_80 = (int64_t)0;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16458449436, t_80, t_79->len);
int32_t t_81 = ((S_overlay_rules_OverlayThing *)t_79->p)[t_80].f5;
t_77 = t_81;
break;
}
default: {
t_77 = (-1);
break;
}
}
int32_t t_82;
int32_t t_83 = v18.f4;
uint8_t t_84 = (t_83 > 0);
switch (t_84) {
case INT64_C(1):
{
tn_arr * t_85 = v0->f1;
int32_t t_86 = v18.f3;
int64_t t_87 = (int64_t)t_86;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16458449437, t_87, t_85->len);
int32_t t_88 = ((int32_t *)t_85->p)[t_87];
t_82 = t_88;
break;
}
default: {
t_82 = 0;
break;
}
}
int32_t t_89;
int32_t t_90 = v17.f7;
uint8_t t_91 = (t_90 == 1);
switch (t_91) {
case INT64_C(1):
{
t_89 = 1;
break;
}
default: {
t_89 = 0;
break;
}
}
S_vec3 t_92;
int32_t t_93 = v0->f8.f10;
uint8_t t_94 = (t_93 != 0);
switch (t_94) {
case INT64_C(1):
{
S_vec3 t_95 = v0->f8.f2;
t_92 = t_95;
break;
}
default: {
S_vec3 t_96;
uint8_t t_97 = v19;
switch (t_97) {
case INT64_C(1):
{
tn_arr * t_98 = v0->f5;
int64_t t_99 = (int64_t)0;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)t_98->len, 0)) tn_panic(1, 16458449438, t_99, t_98->len);
S_vec3 t_100 = ((S_overlay_rules_OverlayThing *)t_98->p)[t_99].f0;
t_96 = t_100;
break;
}
default: {
S_vec3 t_101 = v0->f8.f5;
t_96 = t_101;
break;
}
}
t_92 = t_96;
break;
}
}
S_overlay_rules_OverlayPopup t_102 = (S_overlay_rules_OverlayPopup){ .f0 = t_74, .f1 = INT64_C(12), .f3 = (12.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = v16, .f7 = 0, .f8 = t_75, .f9 = t_76, .f10 = t_77, .f11 = t_82, .f12 = t_89, .f2 = t_92 };
v20 = t_102;
int32_t t_103 = v20.f11;
uint8_t t_104 = (t_103 == 2);
if (!t_104) {
int32_t t_105 = v20.f11;
t_104 = (t_105 == 110);
}
uint8_t t_106 = t_104;
if (t_106) {
int32_t t_107 = v0->f8.f14;
t_106 = (t_107 > 0);
}
if (t_106) {
int32_t t_108 = v17.f8;
int32_t t_109 = 0 > t_108 ? 0 : t_108;
v20.f7 = t_109;
int32_t t_110 = v20.f7;
int32_t t_111 = v6->len;
int32_t t_112 = v9->len;
int32_t t_113; if (__builtin_expect(__builtin_add_overflow(t_111, t_112, &t_113), 0)) tn_panic(217, 16458449442, 0, 0);
((void (*)(void *, S_overlay_rules_OverlayBounty))*(void **)v8)(v8, ((S_overlay_rules_OverlayBounty){ .f0 = (INT64_C(12) * INT64_C(65536)), .f1 = t_110, .f2 = t_113 }));
}
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, sizeof(S_overlay_rules_OverlayPopup));
((S_overlay_rules_OverlayPopup *)v9->p)[v9->len++] = v20;
}

}

return v9;
}
static inline uint8_t f__heard_overlay_rules(S_overlay_rules_Known * v0, int32_t v1, S_overlay_look_OverlayEvent v2, S_overlay_rules_OverlayFilter v3, S_overlay_rules_OverlayNews v4, tn_arr * v5, S_overlay_rules_Sight * v6, int32_t v7, tn_arr * v8, void * v9) {
int32_t v10;
uint8_t v11;
int64_t v12;
S_overlay_rules_OverlayPopup v13;
int32_t t_1;
int32_t t_2 = v4.f4;
uint8_t t_3 = (t_2 == 2);
if (t_3) {
int64_t t_4 = v4.f0;
t_3 = (t_4 >= INT64_C(0));
}
uint8_t t_5 = t_3;
if (t_5) {
int64_t t_6 = v4.f0;
int32_t t_7 = v0->f8.f13;
t_5 = (t_6 < ((int64_t)((int64_t)t_7)));
}
uint8_t t_8 = t_5;
switch (t_8) {
case INT64_C(1):
{
int64_t t_9 = v4.f0;
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16458449453, t_9, 4);
t_1 = ((int32_t)t_9);
break;
}
default: {
int32_t t_10 = v4.f9;
t_1 = t_10;
break;
}
}
v10 = t_1;
int32_t t_11 = v4.f4;
uint8_t t_12 = (t_11 == 4);
if (t_12) {
int32_t t_13 = v4.f11;
t_12 = (t_13 != 0);
}
v11 = t_12;
int32_t t_14 = v2.f7;
uint8_t t_15 = (t_14 >= 0);
if (t_15) {
int32_t t_16 = v4.f4;
uint8_t t_17 = (t_16 != 4);
if (!t_17) {
int32_t t_18 = v2.f7;
t_17 = (v11 != (t_18 == 1));
}
t_15 = t_17;
}
if (t_15) {
return 0;
}
v12 = INT64_C(0);
int32_t t_19 = v2.f8;
if ((t_19 >= 0)) {
int32_t t_20 = v2.f8;
int64_t t_21 = f__paid(v4, v5, t_20);
v12 = t_21;
if ((v12 <= INT64_C(0))) {
return 0;
}
}
int32_t t_22 = v2.f4;
uint8_t t_23 = (t_22 != 0);
if (t_23) {
int32_t t_24 = v2.f4;
int32_t t_25 = v4.f6;
t_23 = ((t_24 & t_25) == 0);
}
if (t_23) {
return 0;
}
int32_t t_26 = v2.f5;
uint8_t t_27 = (t_26 != 0);
if (t_27) {
int32_t t_28 = v2.f5;
int32_t t_29 = v4.f8;
t_27 = ((t_28 & t_29) == 0);
}
if (t_27) {
return 0;
}
int32_t t_30 = v3.f2;
uint8_t t_31 = (t_30 > 0);
if (!t_31) {
int64_t t_32 = v3.f0;
t_31 = (t_32 != INT64_C(0));
}
uint8_t t_33 = t_31;
if (t_33) {
uint8_t t_34 = (v10 < 0);
if (!t_34) {
tn_arr * t_35 = v0->f4;
int64_t t_36 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16458449463, t_36, t_35->len);
int64_t t_37 = ((S_overlay_rules_OverlayKind *)t_35->p)[t_36].f0;
uint8_t t_38 = f__of_kind(v0, v3, v10, t_37);
t_34 = (!t_38);
}
t_33 = t_34;
}
if (t_33) {
return 0;
}
int32_t t_39 = v4.f4;
uint8_t t_40 = (t_39 != 1001);
if (t_40) {
int32_t t_41 = v4.f12;
int32_t t_42 = v4.f13;
uint8_t t_43 = f__in_sight(v6, t_41, t_42);
t_40 = (!t_43);
}
if (t_40) {
return 0;
}
double t_44 = v0->f8.f0;
int64_t t_45 = v4.f0;
S_vec3 t_46 = v4.f2;
int32_t t_47 = v4.f7;
int32_t t_48 = v4.f5;
int32_t t_49 = v4.f4;
int32_t t_50;
uint8_t t_51 = v11;
switch (t_51) {
case INT64_C(1):
{
t_50 = 1;
break;
}
default: {
t_50 = 0;
break;
}
}
S_overlay_rules_OverlayPopup t_52 = (S_overlay_rules_OverlayPopup){ .f0 = t_44, .f1 = t_45, .f2 = t_46, .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = v1, .f7 = (-1), .f8 = t_47, .f9 = t_48, .f10 = v10, .f11 = t_49, .f12 = t_50 };
v13 = t_52;
int32_t t_53 = v4.f4;
if ((t_53 == 110)) {
int32_t t_54 = v4.f10;
v13.f7 = t_54;
int64_t t_55 = v4.f0;
float t_56 = f__amount_overlay_rules(t_55);
v13.f3 = t_56;
}
int32_t t_57 = v2.f8;
if ((t_57 >= 0)) {
int32_t t_58 = v2.f8;
v13.f7 = t_58;
float t_59 = f__amount_overlay_rules(v12);
v13.f3 = t_59;
}
int32_t t_60 = v4.f4;
if ((t_60 == 4)) {
int64_t t_61 = v4.f0;
float t_62 = f__amount_overlay_rules(t_61);
v13.f3 = t_62;
}
int32_t t_63 = v4.f4;
if ((t_63 == 9)) {
int64_t t_64 = v4.f0;
if (__builtin_expect((int32_t)t_64 != t_64, 0)) tn_panic(17, 16458449479, t_64, 4);
v13.f7 = ((int32_t)t_64);
float t_65 = v4.f3;
v13.f3 = t_65;
}
float t_66 = v2.f3;
if (((uint8_t)tn_lt_f32((0.0f), t_66))) {
int32_t t_67 = v4.f14;
float t_68 = f_aside(t_67, 1);
float t_69 = v2.f3;
v13.f4 = (t_68 * t_69);
int32_t t_70 = v4.f14;
float t_71 = f_aside(t_70, 2);
float t_72 = v2.f3;
v13.f5 = (t_71 * t_72);
}
f__give_overlay_rules(v4, v5, v7, v9);
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, sizeof(S_overlay_rules_OverlayPopup));
((S_overlay_rules_OverlayPopup *)v8->p)[v8->len++] = v13;
return 1;
}
static void f__give_overlay_rules(S_overlay_rules_OverlayNews v0, tn_arr * v1, int32_t v2, void * v3) {
int32_t v4;
S_overlay_rules_OverlayNews v5;
uint8_t v6;
int32_t v7;
int32_t t_1 = v0.f4;
uint8_t t_2 = (t_1 == 110);
if (t_2) {
int32_t t_3 = v0.f10;
t_2 = (t_3 >= 0);
}
uint8_t t_4 = t_2;
if (t_4) {
int64_t t_5 = v0.f0;
t_4 = (t_5 > INT64_C(0));
}
if (t_4) {
int64_t t_6 = v0.f0;
int32_t t_7 = v0.f10;
((void (*)(void *, S_overlay_rules_OverlayBounty))*(void **)v3)(v3, ((S_overlay_rules_OverlayBounty){ .f0 = t_6, .f1 = t_7, .f2 = v2 }));
}
int32_t t_8 = v0.f4;
uint8_t t_9 = (t_8 != 2);
if (!t_9) {
int64_t t_10 = v0.f1;
t_9 = (t_10 == INT64_C(-1));
}
if (t_9) {
return;
}
int32_t t_11 = v1->len;
int32_t t_12 = t_11;
{
for (v4 = 0; v4 < t_12; v4++) {
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16458449496, t_13, v1->len);
S_overlay_rules_OverlayNews t_14 = ((S_overlay_rules_OverlayNews *)v1->p)[t_13];
v5 = t_14;
int64_t t_15 = v0.f1;
uint8_t t_16 = f__pays(v5, t_15);
if ((!t_16)) {
continue;
}
v6 = 1;
int32_t t_17 = v4;
int64_t l_18 = v1->len; void *d_18 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_17, l_18), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_17; v7++) {
S_overlay_rules_OverlayNews t_19 = ((S_overlay_rules_OverlayNews *)d_18)[(int64_t)v7];
int64_t t_20 = v0.f1;
uint8_t t_21 = f__pays(t_19, t_20);
uint8_t t_22 = t_21;
if (t_22) {
int64_t t_23 = (int64_t)v7;
int32_t t_24 = ((S_overlay_rules_OverlayNews *)d_18)[t_23].f10;
int32_t t_25 = v5.f10;
t_22 = (t_24 == t_25);
}
if (t_22) {
v6 = 0;
}
}
} else {
for (v7 = 0; v7 < t_17; v7++) {
int64_t t_26 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_18, 0)) tn_panic(1, 16458449499, t_26, l_18);
S_overlay_rules_OverlayNews t_27 = ((S_overlay_rules_OverlayNews *)d_18)[t_26];
int64_t t_28 = v0.f1;
uint8_t t_29 = f__pays(t_27, t_28);
uint8_t t_30 = t_29;
if (t_30) {
int64_t t_31 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_18, 0)) tn_panic(1, 16458449499, t_31, l_18);
int32_t t_32 = ((S_overlay_rules_OverlayNews *)d_18)[t_31].f10;
int32_t t_33 = v5.f10;
t_30 = (t_32 == t_33);
}
if (t_30) {
v6 = 0;
}
}

}

if (v6) {
int32_t t_34 = v5.f10;
int64_t t_35 = f__paid(v0, v1, t_34);
int32_t t_36 = v5.f10;
((void (*)(void *, S_overlay_rules_OverlayBounty))*(void **)v3)(v3, ((S_overlay_rules_OverlayBounty){ .f0 = t_35, .f1 = t_36, .f2 = v2 }));
}
}

}

}
static inline uint8_t f__pays(S_overlay_rules_OverlayNews v0, int64_t v1) {
int32_t t_1 = v0.f4;
uint8_t t_2 = (t_1 == 110);
if (t_2) {
int64_t t_3 = v0.f1;
t_2 = (t_3 == v1);
}
uint8_t t_4 = t_2;
if (t_4) {
t_4 = (v1 != INT64_C(-1));
}
uint8_t t_5 = t_4;
if (t_5) {
int32_t t_6 = v0.f10;
t_5 = (t_6 >= 0);
}
uint8_t t_7 = t_5;
if (t_7) {
int64_t t_8 = v0.f0;
t_7 = (t_8 > INT64_C(0));
}
return t_7;
}
static inline int64_t f__paid(S_overlay_rules_OverlayNews v0, tn_arr * v1, int32_t v2) {
int64_t v3;
S_overlay_rules_OverlayNews v4;
int32_t t_1 = v0.f4;
if ((t_1 == 110)) {
int64_t t_2;
int32_t t_3 = v0.f10;
uint8_t t_4 = (t_3 == v2);
if (t_4) {
int64_t t_5 = v0.f0;
t_4 = (t_5 > INT64_C(0));
}
uint8_t t_6 = t_4;
switch (t_6) {
case INT64_C(1):
{
int64_t t_7 = v0.f0;
t_2 = t_7;
break;
}
default: {
t_2 = INT64_C(0);
break;
}
}
return t_2;
}
v3 = INT64_C(0);
int32_t t_8 = v0.f4;
if ((t_8 == 2)) {
tn_arr * t_9 = v1;
int32_t t_10 = t_9->len;
for (int64_t it_9 = 0; it_9 < t_10; it_9++) {
v4 = ((S_overlay_rules_OverlayNews *)t_9->p)[it_9];
int64_t t_11 = v0.f1;
uint8_t t_12 = f__pays(v4, t_11);
uint8_t t_13 = t_12;
if (t_13) {
int32_t t_14 = v4.f10;
t_13 = (t_14 == v2);
}
if (t_13) {
int64_t t_15 = v4.f0;
v3 = (v3 + t_15);
}
}


}
return v3;
}
static tn_str * f__number_overlay_rules(double v0) {
double v1;
double t_1 = f__round_overlay_rules(v0);
v1 = t_1;
tn_str * t_2;
double t_3 = (v0 - v1);
double t_4 = fabs(t_3);
uint8_t t_5 = (t_4 < (0.05));
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = tn_f2i(v1);
tn_str * t_7 = tn_str_int(t_6);
t_2 = t_7;
break;
}
default: {
tn_str * t_8 = f_places_json_tree(v0, 1);
t_2 = t_8;
break;
}
}
return t_2;
}
static inline double f__round_overlay_rules(double v0) {
double v1;
double v2;
double t_1 = fabs(v0);
double t_2 = floor(t_1);
v1 = t_2;
double t_3;
double t_4 = fabs(v0);
uint8_t t_5 = ((t_4 - v1) >= (0.5));
switch (t_5) {
case INT64_C(1):
{
t_3 = (v1 + (1.0));
break;
}
default: {
t_3 = v1;
break;
}
}
v2 = t_3;
double t_6;
uint8_t t_7 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_7) {
case INT64_C(1):
{
t_6 = (- v2);
break;
}
default: {
t_6 = v2;
break;
}
}
return t_6;
}
static tn_str * f__word_overlay_rules(S_game_rows_Doc * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
v3 = 1;
int32_t t_1 = v1;
{
for (v4 = 0; v4 < t_1; v4++) {
int32_t t_2 = f_after_game_rows(v0, v3);
v3 = t_2;
}

}

tn_str * t_3;
uint8_t t_4 = (v2 >= 0);
if (t_4) {
tn_arr * t_5 = v0->f2;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16458449545, t_6, t_5->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_5->p)[t_6].f3;
t_4 = (v2 < t_7);
}
uint8_t t_8 = t_4;
switch (t_8) {
case INT64_C(1):
{
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_9), 0)) tn_panic(217, 16458449545, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v2, &t_10), 0)) tn_panic(217, 16458449545, 0, 0);
tn_str * t_11 = f_text_of_game_rows(v0, t_10);
t_3 = t_11;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
t_3 = ((tn_str *)&s_12);
break;
}
}
return t_3;
}
static inline int32_t f__resource(S_game_rows_Doc * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_after_game_rows(v0, 1);
v2 = t_2;
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16458449550, t_4, t_3->len);
int32_t t_5 = ((S_game_data_TextSpot *)t_3->p)[t_4].f3;
int32_t t_6 = t_5;
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v3 = 0; v3 < t_6; v3++) { tn_release(m_7); tn_del_round(dr_8);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_9), 0)) tn_panic(217, 16458449550, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v3, &t_10), 0)) tn_panic(217, 16458449550, 0, 0);
tn_str * t_11 = f_text_of_game_rows(v0, t_10);
if (((uint8_t)tn_streq(t_11, v1))) {
int32_t t_12 = v3;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
}
tn_release(m_7); tn_del_round(dr_8);
}
 tn_del_out(dr_8);
int32_t t_13 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_13;
}
static tn_str * f_said_overlay_rules(tn_str * v0, S_overlay_rules_OverlayFacts v1, S_game_rows_Doc * v2, tn_arr * v3, void * v4) {
tn_str * v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_str * v9;
int own5 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v5 = ((tn_str *)&s_1);
own5 = 0;
v6 = 0;
for (;;) {
int32_t t_2 = v0->len;
if (!(v6 < t_2)) break;
int32_t t_3 = f__next_overlay_rules(v0, 123, v6);
v7 = t_3;
int32_t t_4 = f__next_overlay_rules(v0, 125, v7);
v8 = t_4;
int32_t t_5 = v0->len;
if ((v8 == t_5)) {
break;
}
if (1) {
tn_str * t_6 = tn_slice(v0, v6, (int64_t)v7, 16458449563);
v5 = tn_append(v5, own5, t_6); own5 = 1;
}
if (1) {
tn_str * t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_8), 0)) tn_panic(217, 16458449564, 0, 0);
tn_str * t_9 = tn_slice(v0, t_8, (int64_t)v8, 16458449564);
tn_enum * t_10 = f__fact_overlay_rules(t_9, v1, v2, v3, v4);
tn_enum * t_11 = t_10;
switch (t_11->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_2 *)t_11)->f0;
#else
v9 = ((V_ea9277c9_2 *)t_11)->f0;
#endif
t_7 = v9;
break;
}
case INT64_C(1):
{
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_12), 0)) tn_panic(217, 16458449564, 0, 0);
tn_str * t_13 = tn_slice(v0, v7, (int64_t)t_12, 16458449564);
t_7 = t_13;
break;
}
default: __builtin_unreachable();
}
v5 = tn_append(v5, own5, t_7); own5 = 1;
}
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_14), 0)) tn_panic(217, 16458449565, 0, 0);
v6 = t_14;
}


if (1) {
int32_t t_15 = v0->len;
tn_str * t_16 = tn_slice(v0, v6, (int64_t)t_15, 16458449567);
v5 = tn_append(v5, own5, t_16); own5 = 1;
}
own5 = 0;
return v5;
}
static inline int32_t f__next_overlay_rules(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->d;
{
for (v3 = v2; v3 < t_2; v3++) {
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 16458449572, t_4, l_3);
int32_t t_5 = (uint8_t)((char *)d_3)[t_4];
if ((t_5 == v1)) {
return v3;
}
}

}

int32_t t_6 = v0->len;
return t_6;
}
static tn_enum * f__fact_overlay_rules(tn_str * v0, S_overlay_rules_OverlayFacts v1, S_game_rows_Doc * v2, tn_arr * v3, void * v4) {
uint8_t v5;
uint8_t v6;
int32_t t_1 = v1.f13;
v5 = (t_1 >= 0);
int32_t t_2 = v1.f15;
v6 = (t_2 != 0);
tn_enum * t_3;
tn_str * t_4 = v0;
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 118,97,108,117,101,0 } };
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 97,109,111,117,110,116,0 } };
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 114,101,115,111,117,114,99,101,0 } };
static const struct { int32_t len; char d[9]; } s_8 = { 8, { 99,114,105,116,105,99,97,108,0 } };
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 98,111,117,110,116,121,0 } };
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 104,112,0 } };
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 109,97,120,72,112,0 } };
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 101,110,101,114,103,121,0 } };
static const struct { int32_t len; char d[9]; } s_14 = { 8, { 103,97,114,114,105,115,111,110,0 } };
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 98,117,105,108,100,0 } };
static const struct { int32_t len; char d[9]; } s_16 = { 8, { 115,101,108,101,99,116,101,100,0 } };
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 111,119,110,101,114,0 } };
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 112,108,97,121,101,114,0 } };
if (tn_streq(t_4, ((tn_str *)&s_5))) {
tn_enum * t_19;
uint8_t t_20 = (!v5);
switch (t_20) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_22->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_22)->f0 = ((tn_str *)&s_21);
#else
((V_ea9277c9_2 *)t_22)->f0 = ((tn_str *)&s_21);
#endif
t_19 = t_22;
break;
}
default: {
tn_enum * t_23;
int32_t t_24 = v1.f13;
uint8_t t_25 = (t_24 == 4);
if (!t_25) {
int32_t t_26 = v1.f13;
t_25 = (t_26 == 110);
}
uint8_t t_27 = t_25;
switch (t_27) {
case INT64_C(1):
{
double t_28 = v1.f1;
tn_str * t_29 = f__number_overlay_rules(t_28);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_30->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_2 *)t_30)->f0 = t_29;
#endif
t_23 = t_30;
break;
}
default: {
int64_t t_31 = v1.f0;
tn_str * t_32 = f__number_overlay_rules(((double)t_31));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_33 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_33 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_33->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_33)->f0 = t_32;
#else
((V_ea9277c9_2 *)t_33)->f0 = t_32;
#endif
t_23 = t_33;
break;
}
}
t_19 = t_23;
break;
}
}
t_3 = t_19;
} else
if (tn_streq(t_4, ((tn_str *)&s_6))) {
tn_enum * t_34;
uint8_t t_35 = v5;
switch (t_35) {
case INT64_C(1):
{
double t_36 = v1.f1;
tn_str * t_37 = f__number_overlay_rules(t_36);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_38->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_38)->f0 = t_37;
#else
((V_ea9277c9_2 *)t_38)->f0 = t_37;
#endif
t_34 = t_38;
break;
}
default: {
tn_enum * t_39;
uint8_t t_40 = v6;
switch (t_40) {
case INT64_C(1):
{
double t_41 = v1.f5;
tn_str * t_42 = f__number_overlay_rules(t_41);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_43)->f0 = t_42;
#else
((V_ea9277c9_2 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_44 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_45 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_45 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_45->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_45)->f0 = ((tn_str *)&s_44);
#else
((V_ea9277c9_2 *)t_45)->f0 = ((tn_str *)&s_44);
#endif
t_39 = t_45;
break;
}
}
t_34 = t_39;
break;
}
}
t_3 = t_34;
} else
if (tn_streq(t_4, ((tn_str *)&s_7))) {
int32_t t_46 = v1.f11;
tn_str * t_47 = f__word_overlay_rules(v2, 0, t_46);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_48 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_48 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_48->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_48)->f0 = t_47;
#else
((V_ea9277c9_2 *)t_48)->f0 = t_47;
#endif
t_3 = t_48;
} else
if (tn_streq(t_4, ((tn_str *)&s_8))) {
tn_enum * t_49;
uint8_t t_50 = v5;
switch (t_50) {
case INT64_C(1):
{
int32_t t_51 = v1.f14;
tn_str * t_52 = tn_str_int(t_51);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_53->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_53)->f0 = t_52;
#else
((V_ea9277c9_2 *)t_53)->f0 = t_52;
#endif
t_49 = t_53;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_54 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_55 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_55 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_55->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_55)->f0 = ((tn_str *)&s_54);
#else
((V_ea9277c9_2 *)t_55)->f0 = ((tn_str *)&s_54);
#endif
t_49 = t_55;
break;
}
}
t_3 = t_49;
} else
if (tn_streq(t_4, ((tn_str *)&s_9))) {
tn_str * t_56 = f__gifts(v2, v3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_57 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_57 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_57->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_57)->f0 = t_56;
#else
((V_ea9277c9_2 *)t_57)->f0 = t_56;
#endif
t_3 = t_57;
} else
if (tn_streq(t_4, ((tn_str *)&s_10))) {
int32_t t_58 = v1.f12;
tn_str * t_59 = f__word_overlay_rules(v2, 2, t_58);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_60->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_60)->f0 = t_59;
#else
((V_ea9277c9_2 *)t_60)->f0 = t_59;
#endif
t_3 = t_60;
} else
if (tn_streq(t_4, ((tn_str *)&s_11))) {
tn_enum * t_61;
uint8_t t_62 = v6;
if (t_62) {
int32_t t_63 = v1.f12;
t_62 = (t_63 >= 0);
}
uint8_t t_64 = t_62;
switch (t_64) {
case INT64_C(1):
{
float t_65 = v1.f8;
double t_66 = v1.f3;
double t_67 = f__round_overlay_rules((((double)t_65) * t_66));
tn_str * t_68 = f__number_overlay_rules(t_67);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_69 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_69 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_69->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_69)->f0 = t_68;
#else
((V_ea9277c9_2 *)t_69)->f0 = t_68;
#endif
t_61 = t_69;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_71 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_71 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_71->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_71)->f0 = ((tn_str *)&s_70);
#else
((V_ea9277c9_2 *)t_71)->f0 = ((tn_str *)&s_70);
#endif
t_61 = t_71;
break;
}
}
t_3 = t_61;
} else
if (tn_streq(t_4, ((tn_str *)&s_12))) {
tn_enum * t_72;
int32_t t_73 = v1.f12;
uint8_t t_74 = (t_73 >= 0);
switch (t_74) {
case INT64_C(1):
{
double t_75 = v1.f3;
tn_str * t_76 = f__number_overlay_rules(t_75);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_77 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_77 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_77->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_77)->f0 = t_76;
#else
((V_ea9277c9_2 *)t_77)->f0 = t_76;
#endif
t_72 = t_77;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_78 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_79 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_79 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_79->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_79)->f0 = ((tn_str *)&s_78);
#else
((V_ea9277c9_2 *)t_79)->f0 = ((tn_str *)&s_78);
#endif
t_72 = t_79;
break;
}
}
t_3 = t_72;
} else
if (tn_streq(t_4, ((tn_str *)&s_13))) {
tn_enum * t_80;
int32_t t_81 = v1.f16;
uint8_t t_82 = (t_81 != 0);
switch (t_82) {
case INT64_C(1):
{
double t_83 = v1.f2;
double t_84 = floor(t_83);
tn_str * t_85 = f__number_overlay_rules(t_84);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_86 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_86 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_86->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_86)->f0 = t_85;
#else
((V_ea9277c9_2 *)t_86)->f0 = t_85;
#endif
t_80 = t_86;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_87 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_88 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_88 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_88->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_88)->f0 = ((tn_str *)&s_87);
#else
((V_ea9277c9_2 *)t_88)->f0 = ((tn_str *)&s_87);
#endif
t_80 = t_88;
break;
}
}
t_3 = t_80;
} else
if (tn_streq(t_4, ((tn_str *)&s_14))) {
tn_enum * t_89;
uint8_t t_90 = v6;
switch (t_90) {
case INT64_C(1):
{
int32_t t_91 = v1.f7;
tn_str * t_92 = tn_str_int(t_91);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_93 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_93 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_93->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_93)->f0 = t_92;
#else
((V_ea9277c9_2 *)t_93)->f0 = t_92;
#endif
t_89 = t_93;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_94 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_95 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_95 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_95->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_95)->f0 = ((tn_str *)&s_94);
#else
((V_ea9277c9_2 *)t_95)->f0 = ((tn_str *)&s_94);
#endif
t_89 = t_95;
break;
}
}
t_3 = t_89;
} else
if (tn_streq(t_4, ((tn_str *)&s_15))) {
tn_enum * t_96;
uint8_t t_97 = v6;
switch (t_97) {
case INT64_C(1):
{
double t_98 = v1.f4;
double t_99 = floor(t_98);
tn_str * t_100 = f__number_overlay_rules(t_99);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_101 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_101 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_101->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_101)->f0 = t_100;
#else
((V_ea9277c9_2 *)t_101)->f0 = t_100;
#endif
t_96 = t_101;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_102 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_103 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_103 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_103->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_103)->f0 = ((tn_str *)&s_102);
#else
((V_ea9277c9_2 *)t_103)->f0 = ((tn_str *)&s_102);
#endif
t_96 = t_103;
break;
}
}
t_3 = t_96;
} else
if (tn_streq(t_4, ((tn_str *)&s_16))) {
int32_t t_104 = v1.f6;
tn_str * t_105 = tn_str_int(t_104);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_106 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_106 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_106->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_106)->f0 = t_105;
#else
((V_ea9277c9_2 *)t_106)->f0 = t_105;
#endif
t_3 = t_106;
} else
if (tn_streq(t_4, ((tn_str *)&s_17))) {
int32_t t_107 = v1.f9;
tn_str * t_108 = tn_str_int(t_107);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_109 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_109 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_109->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_109)->f0 = t_108;
#else
((V_ea9277c9_2 *)t_109)->f0 = t_108;
#endif
t_3 = t_109;
} else
if (tn_streq(t_4, ((tn_str *)&s_18))) {
int32_t t_110 = v1.f10;
tn_str * t_111 = tn_str_int(t_110);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_112 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_112 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_112->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_112)->f0 = t_111;
#else
((V_ea9277c9_2 *)t_112)->f0 = t_111;
#endif
t_3 = t_112;
} else
if (1) {
tn_enum * t_113;
static const struct { int32_t len; char d[8]; } s_114 = { 7, { 98,111,117,110,116,121,58,0 } };
uint8_t t_115 = tn_starts(v0, ((tn_str *)&s_114));
uint8_t t_116 = t_115;
switch (t_116) {
case INT64_C(1):
{
int32_t t_117 = v0->len;
tn_str * t_118 = tn_slice(v0, 7, (int64_t)t_117, 16458449594);
int32_t t_119 = f__resource(v2, t_118);
tn_str * t_120 = f__gift(t_119, v3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_121 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_121 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_121->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_121)->f0 = t_120;
#else
((V_ea9277c9_2 *)t_121)->f0 = t_120;
#endif
t_113 = t_121;
break;
}
default: {
tn_enum * t_122;
static const struct { int32_t len; char d[5]; } s_123 = { 4, { 118,97,114,58,0 } };
uint8_t t_124 = tn_starts(v0, ((tn_str *)&s_123));
uint8_t t_125 = t_124;
switch (t_125) {
case INT64_C(1):
{
int32_t t_126 = v0->len;
tn_str * t_127 = tn_slice(v0, 4, (int64_t)t_126, 16458449594);
double t_128 = ((double (*)(void *, tn_str *))*(void **)v4)(v4, t_127);
tn_str * t_129 = f__number_overlay_rules(t_128);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_130 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_130 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_130->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_130)->f0 = t_129;
#else
((V_ea9277c9_2 *)t_130)->f0 = t_129;
#endif
t_122 = t_130;
break;
}
default: {
t_122 = ((tn_enum *)&tags[1]);
break;
}
}
t_113 = t_122;
break;
}
}
t_3 = t_113;
} else
__builtin_unreachable();
return t_3;
}
static tn_str * f__gifts(S_game_rows_Doc * v0, tn_arr * v1) {
tn_str * v2;
S_overlay_rules_OverlayBounty v3;
uint8_t v4;
int own2 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v2 = ((tn_str *)&s_1);
own2 = 0;
v4 = 0;
tn_arr * t_2 = v1;
int32_t t_3 = t_2->len;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((S_overlay_rules_OverlayBounty *)t_2->p)[it_2];
if (1) {
if (v4) {
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 44,32,0 } };
v2 = tn_append_in(v2, own2, ((tn_str *)&s_6), &sv0); own2 = 1;
}
int64_t t_7 = v3.f0;
tn_str * t_8 = f__number_overlay_rules((((double)t_7) / (65536.0)));
tn_str * t_9;
int32_t t_10 = v3.f1;
tn_arr * t_11 = v0->f2;
int64_t t_12 = (int64_t)1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16458449601, t_12, t_11->len);
int32_t t_13 = ((S_game_data_TextSpot *)t_11->p)[t_12].f3;
uint8_t t_14 = (t_10 < t_13);
switch (t_14) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 32,0 } };
int32_t t_16 = v3.f1;
tn_str * t_17 = f__word_overlay_rules(v0, 0, t_16);
tn_str * t_18 = tn_concat(((tn_str *)&s_15), t_17);
t_9 = t_18;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_19 = { 0, { 0 } };
t_9 = ((tn_str *)&s_19);
break;
}
}
v2 = tn_append_in(v2, own2, t_8, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_9, &sv0); own2 = 1;
v4 = 1;
}
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
own2 = 0;
return v2;
}
static tn_str * f__gift(int32_t v0, tn_arr * v1) {
int64_t v2;
S_overlay_rules_OverlayBounty v3;
v2 = INT64_C(0);
if ((v0 >= 0)) {
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((S_overlay_rules_OverlayBounty *)t_1->p)[it_1];
int32_t t_3 = v3.f1;
if ((t_3 == v0)) {
int64_t t_4 = v3.f0;
v2 = (v2 + t_4);
}
}


}
tn_str * t_5 = f__number_overlay_rules((((double)v2) / (65536.0)));
return t_5;
}
static inline int64_t f_shader_u32(int64_t v0) {
return (v0 & INT64_C(4294967295));
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline int64_t f_shader_cvt_u32_u32(int64_t v0) {
return (((int64_t)v0) & INT64_C(4294967295));
}
static inline int64_t f_shader_cvt_u32_int(int32_t v0) {
return (((int64_t)((int64_t)v0)) & INT64_C(4294967295));
}
static inline void f_happened_lambda(void * v0, S_overlay_rules_OverlayBounty v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
int32_t t_2 = v1.f2;
int32_t t_3 = v1.f1;
int64_t t_4 = v1.f0;
((void (*)(void *, int32_t, int32_t, int64_t))*(void **)t_1)(t_1, t_2, t_3, t_4);
}
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct OverlayRow { int32_t enabled; int32_t builtin; int32_t order; int32_t anchor; float area_x; float area_z; float area_w; float area_h; float x; float z; int32_t snap; int32_t shape; int32_t pred; int32_t radius_from; float radius; float radius_add; float radius_scale; int32_t index; float size_x; float size_z; float margin; int32_t square; int32_t highlight; int32_t value; float bar; float bar_structure; float bar_height; int32_t to; float to_x; float to_z; float head; int32_t has_event; } OverlayRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayRow) == 128);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayRow) == 4);
FL_STATIC_ASSERT(offsetof(OverlayRow, enabled) == 0);
FL_STATIC_ASSERT(offsetof(OverlayRow, builtin) == 4);
FL_STATIC_ASSERT(offsetof(OverlayRow, order) == 8);
FL_STATIC_ASSERT(offsetof(OverlayRow, anchor) == 12);
FL_STATIC_ASSERT(offsetof(OverlayRow, area_x) == 16);
FL_STATIC_ASSERT(offsetof(OverlayRow, area_z) == 20);
FL_STATIC_ASSERT(offsetof(OverlayRow, area_w) == 24);
FL_STATIC_ASSERT(offsetof(OverlayRow, area_h) == 28);
FL_STATIC_ASSERT(offsetof(OverlayRow, x) == 32);
FL_STATIC_ASSERT(offsetof(OverlayRow, z) == 36);
FL_STATIC_ASSERT(offsetof(OverlayRow, snap) == 40);
FL_STATIC_ASSERT(offsetof(OverlayRow, shape) == 44);
FL_STATIC_ASSERT(offsetof(OverlayRow, pred) == 48);
FL_STATIC_ASSERT(offsetof(OverlayRow, radius_from) == 52);
FL_STATIC_ASSERT(offsetof(OverlayRow, radius) == 56);
FL_STATIC_ASSERT(offsetof(OverlayRow, radius_add) == 60);
FL_STATIC_ASSERT(offsetof(OverlayRow, radius_scale) == 64);
FL_STATIC_ASSERT(offsetof(OverlayRow, index) == 68);
FL_STATIC_ASSERT(offsetof(OverlayRow, size_x) == 72);
FL_STATIC_ASSERT(offsetof(OverlayRow, size_z) == 76);
FL_STATIC_ASSERT(offsetof(OverlayRow, margin) == 80);
FL_STATIC_ASSERT(offsetof(OverlayRow, square) == 84);
FL_STATIC_ASSERT(offsetof(OverlayRow, highlight) == 88);
FL_STATIC_ASSERT(offsetof(OverlayRow, value) == 92);
FL_STATIC_ASSERT(offsetof(OverlayRow, bar) == 96);
FL_STATIC_ASSERT(offsetof(OverlayRow, bar_structure) == 100);
FL_STATIC_ASSERT(offsetof(OverlayRow, bar_height) == 104);
FL_STATIC_ASSERT(offsetof(OverlayRow, to) == 108);
FL_STATIC_ASSERT(offsetof(OverlayRow, to_x) == 112);
FL_STATIC_ASSERT(offsetof(OverlayRow, to_z) == 116);
FL_STATIC_ASSERT(offsetof(OverlayRow, head) == 120);
FL_STATIC_ASSERT(offsetof(OverlayRow, has_event) == 124);
typedef struct OverlayTint { float r; float g; float b; float a; } OverlayTint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayTint) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayTint) == 4);
FL_STATIC_ASSERT(offsetof(OverlayTint, r) == 0);
FL_STATIC_ASSERT(offsetof(OverlayTint, g) == 4);
FL_STATIC_ASSERT(offsetof(OverlayTint, b) == 8);
FL_STATIC_ASSERT(offsetof(OverlayTint, a) == 12);
typedef struct OverlayStyle { OverlayTint colour; OverlayTint good; OverlayTint bad; OverlayTint own; OverlayTint ally; OverlayTint enemy; OverlayTint neutral; OverlayTint fill_colour; OverlayTint line_colour; OverlayTint background; int32_t has_colour; int32_t player_colour; int32_t has_fill; int32_t has_line; int32_t has_background; int32_t background_player; float background_shade; float background_alpha; float alpha; float thickness; float dash_on; float dash_off; float scroll; float pulse; float pulse_min; float rotate; float fade_in; float fade_out; float lift; float rounding; float pad_x; float pad_y; float border; float offset_x; float offset_y; float outer_alpha; int32_t segments; int32_t fill; int32_t outline; int32_t on_top; int32_t additive; int32_t shadow; int32_t falloff; int32_t space; int32_t ground; } OverlayStyle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayStyle) == 300);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayStyle) == 4);
FL_STATIC_ASSERT(offsetof(OverlayStyle, colour) == 0);
FL_STATIC_ASSERT(offsetof(OverlayStyle, good) == 16);
FL_STATIC_ASSERT(offsetof(OverlayStyle, bad) == 32);
FL_STATIC_ASSERT(offsetof(OverlayStyle, own) == 48);
FL_STATIC_ASSERT(offsetof(OverlayStyle, ally) == 64);
FL_STATIC_ASSERT(offsetof(OverlayStyle, enemy) == 80);
FL_STATIC_ASSERT(offsetof(OverlayStyle, neutral) == 96);
FL_STATIC_ASSERT(offsetof(OverlayStyle, fill_colour) == 112);
FL_STATIC_ASSERT(offsetof(OverlayStyle, line_colour) == 128);
FL_STATIC_ASSERT(offsetof(OverlayStyle, background) == 144);
FL_STATIC_ASSERT(offsetof(OverlayStyle, has_colour) == 160);
FL_STATIC_ASSERT(offsetof(OverlayStyle, player_colour) == 164);
FL_STATIC_ASSERT(offsetof(OverlayStyle, has_fill) == 168);
FL_STATIC_ASSERT(offsetof(OverlayStyle, has_line) == 172);
FL_STATIC_ASSERT(offsetof(OverlayStyle, has_background) == 176);
FL_STATIC_ASSERT(offsetof(OverlayStyle, background_player) == 180);
FL_STATIC_ASSERT(offsetof(OverlayStyle, background_shade) == 184);
FL_STATIC_ASSERT(offsetof(OverlayStyle, background_alpha) == 188);
FL_STATIC_ASSERT(offsetof(OverlayStyle, alpha) == 192);
FL_STATIC_ASSERT(offsetof(OverlayStyle, thickness) == 196);
FL_STATIC_ASSERT(offsetof(OverlayStyle, dash_on) == 200);
FL_STATIC_ASSERT(offsetof(OverlayStyle, dash_off) == 204);
FL_STATIC_ASSERT(offsetof(OverlayStyle, scroll) == 208);
FL_STATIC_ASSERT(offsetof(OverlayStyle, pulse) == 212);
FL_STATIC_ASSERT(offsetof(OverlayStyle, pulse_min) == 216);
FL_STATIC_ASSERT(offsetof(OverlayStyle, rotate) == 220);
FL_STATIC_ASSERT(offsetof(OverlayStyle, fade_in) == 224);
FL_STATIC_ASSERT(offsetof(OverlayStyle, fade_out) == 228);
FL_STATIC_ASSERT(offsetof(OverlayStyle, lift) == 232);
FL_STATIC_ASSERT(offsetof(OverlayStyle, rounding) == 236);
FL_STATIC_ASSERT(offsetof(OverlayStyle, pad_x) == 240);
FL_STATIC_ASSERT(offsetof(OverlayStyle, pad_y) == 244);
FL_STATIC_ASSERT(offsetof(OverlayStyle, border) == 248);
FL_STATIC_ASSERT(offsetof(OverlayStyle, offset_x) == 252);
FL_STATIC_ASSERT(offsetof(OverlayStyle, offset_y) == 256);
FL_STATIC_ASSERT(offsetof(OverlayStyle, outer_alpha) == 260);
FL_STATIC_ASSERT(offsetof(OverlayStyle, segments) == 264);
FL_STATIC_ASSERT(offsetof(OverlayStyle, fill) == 268);
FL_STATIC_ASSERT(offsetof(OverlayStyle, outline) == 272);
FL_STATIC_ASSERT(offsetof(OverlayStyle, on_top) == 276);
FL_STATIC_ASSERT(offsetof(OverlayStyle, additive) == 280);
FL_STATIC_ASSERT(offsetof(OverlayStyle, shadow) == 284);
FL_STATIC_ASSERT(offsetof(OverlayStyle, falloff) == 288);
FL_STATIC_ASSERT(offsetof(OverlayStyle, space) == 292);
FL_STATIC_ASSERT(offsetof(OverlayStyle, ground) == 296);
typedef struct OverlayEvent { float lifetime; float rise; float grow; float spread; int32_t by; int32_t on; int32_t most; int32_t critical; int32_t bounty; } OverlayEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayEvent) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayEvent) == 4);
FL_STATIC_ASSERT(offsetof(OverlayEvent, lifetime) == 0);
FL_STATIC_ASSERT(offsetof(OverlayEvent, rise) == 4);
FL_STATIC_ASSERT(offsetof(OverlayEvent, grow) == 8);
FL_STATIC_ASSERT(offsetof(OverlayEvent, spread) == 12);
FL_STATIC_ASSERT(offsetof(OverlayEvent, by) == 16);
FL_STATIC_ASSERT(offsetof(OverlayEvent, on) == 20);
FL_STATIC_ASSERT(offsetof(OverlayEvent, most) == 24);
FL_STATIC_ASSERT(offsetof(OverlayEvent, critical) == 28);
FL_STATIC_ASSERT(offsetof(OverlayEvent, bounty) == 32);
typedef struct OverlayScene { int32_t selected; int32_t hovered; int32_t bases; } OverlayScene; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayScene) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayScene) == 4);
FL_STATIC_ASSERT(offsetof(OverlayScene, selected) == 0);
FL_STATIC_ASSERT(offsetof(OverlayScene, hovered) == 4);
FL_STATIC_ASSERT(offsetof(OverlayScene, bases) == 8);
typedef struct OverlayKind { int64_t tags; float base; int32_t flags; } OverlayKind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayKind) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayKind) == 8);
FL_STATIC_ASSERT(offsetof(OverlayKind, tags) == 0);
FL_STATIC_ASSERT(offsetof(OverlayKind, base) == 8);
FL_STATIC_ASSERT(offsetof(OverlayKind, flags) == 12);
typedef struct OverlayThing { vec3 pos; float hp; float build; float carry; int32_t garrison; int32_t kind; int32_t owner; int32_t kin; int32_t bits; int32_t statuses_from; int32_t statuses; } OverlayThing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayThing) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayThing) == 4);
FL_STATIC_ASSERT(offsetof(OverlayThing, pos) == 0);
FL_STATIC_ASSERT(offsetof(OverlayThing, hp) == 12);
FL_STATIC_ASSERT(offsetof(OverlayThing, build) == 16);
FL_STATIC_ASSERT(offsetof(OverlayThing, carry) == 20);
FL_STATIC_ASSERT(offsetof(OverlayThing, garrison) == 24);
FL_STATIC_ASSERT(offsetof(OverlayThing, kind) == 28);
FL_STATIC_ASSERT(offsetof(OverlayThing, owner) == 32);
FL_STATIC_ASSERT(offsetof(OverlayThing, kin) == 36);
FL_STATIC_ASSERT(offsetof(OverlayThing, bits) == 40);
FL_STATIC_ASSERT(offsetof(OverlayThing, statuses_from) == 44);
FL_STATIC_ASSERT(offsetof(OverlayThing, statuses) == 48);
typedef struct OverlayFilter { int64_t tags; int32_t kinds_from; int32_t kinds; int32_t statuses_from; int32_t statuses; int32_t relations; int32_t on; int32_t off; float hp_min; float hp_max; } OverlayFilter; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayFilter) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayFilter) == 8);
FL_STATIC_ASSERT(offsetof(OverlayFilter, tags) == 0);
FL_STATIC_ASSERT(offsetof(OverlayFilter, kinds_from) == 8);
FL_STATIC_ASSERT(offsetof(OverlayFilter, kinds) == 12);
FL_STATIC_ASSERT(offsetof(OverlayFilter, statuses_from) == 16);
FL_STATIC_ASSERT(offsetof(OverlayFilter, statuses) == 20);
FL_STATIC_ASSERT(offsetof(OverlayFilter, relations) == 24);
FL_STATIC_ASSERT(offsetof(OverlayFilter, on) == 28);
FL_STATIC_ASSERT(offsetof(OverlayFilter, off) == 32);
FL_STATIC_ASSERT(offsetof(OverlayFilter, hp_min) == 36);
FL_STATIC_ASSERT(offsetof(OverlayFilter, hp_max) == 40);
typedef struct OverlayTest { OverlayFilter filter; int32_t kind; int32_t want; int32_t after; int32_t keys_from; int32_t keys; int32_t names_from; int32_t names; int32_t states; int32_t compare; float amount; float low; float high; } OverlayTest; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayTest) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayTest) == 8);
FL_STATIC_ASSERT(offsetof(OverlayTest, filter) == 0);
FL_STATIC_ASSERT(offsetof(OverlayTest, kind) == 48);
FL_STATIC_ASSERT(offsetof(OverlayTest, want) == 52);
FL_STATIC_ASSERT(offsetof(OverlayTest, after) == 56);
FL_STATIC_ASSERT(offsetof(OverlayTest, keys_from) == 60);
FL_STATIC_ASSERT(offsetof(OverlayTest, keys) == 64);
FL_STATIC_ASSERT(offsetof(OverlayTest, names_from) == 68);
FL_STATIC_ASSERT(offsetof(OverlayTest, names) == 72);
FL_STATIC_ASSERT(offsetof(OverlayTest, states) == 76);
FL_STATIC_ASSERT(offsetof(OverlayTest, compare) == 80);
FL_STATIC_ASSERT(offsetof(OverlayTest, amount) == 84);
FL_STATIC_ASSERT(offsetof(OverlayTest, low) == 88);
FL_STATIC_ASSERT(offsetof(OverlayTest, high) == 92);
typedef struct OverlayNow { double time; int64_t place_tags; vec3 cursor; vec3 place_at; vec3 camera; vec3 middle; float zoom; int32_t player; int32_t place; int32_t place_ok; int32_t has_cursor; int32_t state; int32_t hovered; int32_t kinds; int32_t resources; int32_t quality; } OverlayNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayNow) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayNow) == 8);
FL_STATIC_ASSERT(offsetof(OverlayNow, time) == 0);
FL_STATIC_ASSERT(offsetof(OverlayNow, place_tags) == 8);
FL_STATIC_ASSERT(offsetof(OverlayNow, cursor) == 16);
FL_STATIC_ASSERT(offsetof(OverlayNow, place_at) == 28);
FL_STATIC_ASSERT(offsetof(OverlayNow, camera) == 40);
FL_STATIC_ASSERT(offsetof(OverlayNow, middle) == 52);
FL_STATIC_ASSERT(offsetof(OverlayNow, zoom) == 64);
FL_STATIC_ASSERT(offsetof(OverlayNow, player) == 68);
FL_STATIC_ASSERT(offsetof(OverlayNow, place) == 72);
FL_STATIC_ASSERT(offsetof(OverlayNow, place_ok) == 76);
FL_STATIC_ASSERT(offsetof(OverlayNow, has_cursor) == 80);
FL_STATIC_ASSERT(offsetof(OverlayNow, state) == 84);
FL_STATIC_ASSERT(offsetof(OverlayNow, hovered) == 88);
FL_STATIC_ASSERT(offsetof(OverlayNow, kinds) == 92);
FL_STATIC_ASSERT(offsetof(OverlayNow, resources) == 96);
FL_STATIC_ASSERT(offsetof(OverlayNow, quality) == 100);
typedef struct OverlayParts { OverlayFilter of; OverlayFilter event; int32_t when; int32_t events_from; int32_t events; } OverlayParts; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayParts) == 112);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayParts) == 8);
FL_STATIC_ASSERT(offsetof(OverlayParts, of) == 0);
FL_STATIC_ASSERT(offsetof(OverlayParts, event) == 48);
FL_STATIC_ASSERT(offsetof(OverlayParts, when) == 96);
FL_STATIC_ASSERT(offsetof(OverlayParts, events_from) == 100);
FL_STATIC_ASSERT(offsetof(OverlayParts, events) == 104);
typedef struct OverlayFade { double since; double last; int32_t on; } OverlayFade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayFade) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayFade) == 8);
FL_STATIC_ASSERT(offsetof(OverlayFade, since) == 0);
FL_STATIC_ASSERT(offsetof(OverlayFade, last) == 8);
FL_STATIC_ASSERT(offsetof(OverlayFade, on) == 16);
typedef struct OverlayPopup { double born; int64_t value; vec3 pos; float amount; float aside_x; float aside_z; int32_t item; int32_t resource; int32_t owner; int32_t player; int32_t kind; int32_t event; int32_t critical; } OverlayPopup; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayPopup) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayPopup) == 8);
FL_STATIC_ASSERT(offsetof(OverlayPopup, born) == 0);
FL_STATIC_ASSERT(offsetof(OverlayPopup, value) == 8);
FL_STATIC_ASSERT(offsetof(OverlayPopup, pos) == 16);
FL_STATIC_ASSERT(offsetof(OverlayPopup, amount) == 28);
FL_STATIC_ASSERT(offsetof(OverlayPopup, aside_x) == 32);
FL_STATIC_ASSERT(offsetof(OverlayPopup, aside_z) == 36);
FL_STATIC_ASSERT(offsetof(OverlayPopup, item) == 40);
FL_STATIC_ASSERT(offsetof(OverlayPopup, resource) == 44);
FL_STATIC_ASSERT(offsetof(OverlayPopup, owner) == 48);
FL_STATIC_ASSERT(offsetof(OverlayPopup, player) == 52);
FL_STATIC_ASSERT(offsetof(OverlayPopup, kind) == 56);
FL_STATIC_ASSERT(offsetof(OverlayPopup, event) == 60);
FL_STATIC_ASSERT(offsetof(OverlayPopup, critical) == 64);
typedef struct OverlaySpot { vec3 pos; float area_x; float area_z; float area_w; float area_h; float x; float y; float alpha; float age; int32_t thing; int32_t popup; int32_t kind; int32_t owner; int32_t ok; int32_t way_from; int32_t way; } OverlaySpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlaySpot) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlaySpot) == 4);
FL_STATIC_ASSERT(offsetof(OverlaySpot, pos) == 0);
FL_STATIC_ASSERT(offsetof(OverlaySpot, area_x) == 12);
FL_STATIC_ASSERT(offsetof(OverlaySpot, area_z) == 16);
FL_STATIC_ASSERT(offsetof(OverlaySpot, area_w) == 20);
FL_STATIC_ASSERT(offsetof(OverlaySpot, area_h) == 24);
FL_STATIC_ASSERT(offsetof(OverlaySpot, x) == 28);
FL_STATIC_ASSERT(offsetof(OverlaySpot, y) == 32);
FL_STATIC_ASSERT(offsetof(OverlaySpot, alpha) == 36);
FL_STATIC_ASSERT(offsetof(OverlaySpot, age) == 40);
FL_STATIC_ASSERT(offsetof(OverlaySpot, thing) == 44);
FL_STATIC_ASSERT(offsetof(OverlaySpot, popup) == 48);
FL_STATIC_ASSERT(offsetof(OverlaySpot, kind) == 52);
FL_STATIC_ASSERT(offsetof(OverlaySpot, owner) == 56);
FL_STATIC_ASSERT(offsetof(OverlaySpot, ok) == 60);
FL_STATIC_ASSERT(offsetof(OverlaySpot, way_from) == 64);
FL_STATIC_ASSERT(offsetof(OverlaySpot, way) == 68);
typedef struct OverlayLeft { int32_t popups; int32_t bounties; } OverlayLeft; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayLeft) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayLeft) == 4);
FL_STATIC_ASSERT(offsetof(OverlayLeft, popups) == 0);
FL_STATIC_ASSERT(offsetof(OverlayLeft, bounties) == 4);
typedef struct OverlayBounty { int64_t amount; int32_t resource; int32_t popup; } OverlayBounty; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayBounty) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayBounty) == 8);
FL_STATIC_ASSERT(offsetof(OverlayBounty, amount) == 0);
FL_STATIC_ASSERT(offsetof(OverlayBounty, resource) == 8);
FL_STATIC_ASSERT(offsetof(OverlayBounty, popup) == 12);
typedef struct OverlayNews { int64_t value; int64_t subject; vec3 pos; float carried; int32_t event; int32_t player; int32_t player_kin; int32_t owner; int32_t owner_kin; int32_t kind; int32_t resource; int32_t critical; int32_t cell_x; int32_t cell_z; int32_t salt; } OverlayNews; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayNews) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayNews) == 8);
FL_STATIC_ASSERT(offsetof(OverlayNews, value) == 0);
FL_STATIC_ASSERT(offsetof(OverlayNews, subject) == 8);
FL_STATIC_ASSERT(offsetof(OverlayNews, pos) == 16);
FL_STATIC_ASSERT(offsetof(OverlayNews, carried) == 28);
FL_STATIC_ASSERT(offsetof(OverlayNews, event) == 32);
FL_STATIC_ASSERT(offsetof(OverlayNews, player) == 36);
FL_STATIC_ASSERT(offsetof(OverlayNews, player_kin) == 40);
FL_STATIC_ASSERT(offsetof(OverlayNews, owner) == 44);
FL_STATIC_ASSERT(offsetof(OverlayNews, owner_kin) == 48);
FL_STATIC_ASSERT(offsetof(OverlayNews, kind) == 52);
FL_STATIC_ASSERT(offsetof(OverlayNews, resource) == 56);
FL_STATIC_ASSERT(offsetof(OverlayNews, critical) == 60);
FL_STATIC_ASSERT(offsetof(OverlayNews, cell_x) == 64);
FL_STATIC_ASSERT(offsetof(OverlayNews, cell_z) == 68);
FL_STATIC_ASSERT(offsetof(OverlayNews, salt) == 72);
typedef struct OverlayFacts { int64_t value; double amount; double energy; double most_hp; double build; double carry; int32_t selected; int32_t garrison; float hp; int32_t owner; int32_t player; int32_t resource; int32_t kind; int32_t event; int32_t critical; int32_t thing; int32_t live; } OverlayFacts; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OverlayFacts) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(OverlayFacts) == 8);
FL_STATIC_ASSERT(offsetof(OverlayFacts, value) == 0);
FL_STATIC_ASSERT(offsetof(OverlayFacts, amount) == 8);
FL_STATIC_ASSERT(offsetof(OverlayFacts, energy) == 16);
FL_STATIC_ASSERT(offsetof(OverlayFacts, most_hp) == 24);
FL_STATIC_ASSERT(offsetof(OverlayFacts, build) == 32);
FL_STATIC_ASSERT(offsetof(OverlayFacts, carry) == 40);
FL_STATIC_ASSERT(offsetof(OverlayFacts, selected) == 48);
FL_STATIC_ASSERT(offsetof(OverlayFacts, garrison) == 52);
FL_STATIC_ASSERT(offsetof(OverlayFacts, hp) == 56);
FL_STATIC_ASSERT(offsetof(OverlayFacts, owner) == 60);
FL_STATIC_ASSERT(offsetof(OverlayFacts, player) == 64);
FL_STATIC_ASSERT(offsetof(OverlayFacts, resource) == 68);
FL_STATIC_ASSERT(offsetof(OverlayFacts, kind) == 72);
FL_STATIC_ASSERT(offsetof(OverlayFacts, event) == 76);
FL_STATIC_ASSERT(offsetof(OverlayFacts, critical) == 80);
FL_STATIC_ASSERT(offsetof(OverlayFacts, thing) == 84);
FL_STATIC_ASSERT(offsetof(OverlayFacts, live) == 88);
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
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TextSpot
#define FL_TYPE_fl_arr_TextSpot
typedef struct { TextSpot *ptr; int64_t len; } fl_arr_TextSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TextSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec3
#define FL_TYPE_fl_arr_vec3
typedef struct { vec3 *ptr; int64_t len; } fl_arr_vec3;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec3) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayRow
#define FL_TYPE_fl_arr_OverlayRow
typedef struct { OverlayRow *ptr; int64_t len; } fl_arr_OverlayRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayEvent
#define FL_TYPE_fl_arr_OverlayEvent
typedef struct { OverlayEvent *ptr; int64_t len; } fl_arr_OverlayEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayKind
#define FL_TYPE_fl_arr_OverlayKind
typedef struct { OverlayKind *ptr; int64_t len; } fl_arr_OverlayKind;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayKind) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayThing
#define FL_TYPE_fl_arr_OverlayThing
typedef struct { OverlayThing *ptr; int64_t len; } fl_arr_OverlayThing;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayThing) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayTest
#define FL_TYPE_fl_arr_OverlayTest
typedef struct { OverlayTest *ptr; int64_t len; } fl_arr_OverlayTest;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayTest) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayFade
#define FL_TYPE_fl_arr_OverlayFade
typedef struct { OverlayFade *ptr; int64_t len; } fl_arr_OverlayFade;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayFade) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayPopup
#define FL_TYPE_fl_arr_OverlayPopup
typedef struct { OverlayPopup *ptr; int64_t len; } fl_arr_OverlayPopup;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayPopup) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlaySpot
#define FL_TYPE_fl_arr_OverlaySpot
typedef struct { OverlaySpot *ptr; int64_t len; } fl_arr_OverlaySpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlaySpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayParts
#define FL_TYPE_fl_arr_OverlayParts
typedef struct { OverlayParts *ptr; int64_t len; } fl_arr_OverlayParts;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayParts) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayBounty
#define FL_TYPE_fl_arr_OverlayBounty
typedef struct { OverlayBounty *ptr; int64_t len; } fl_arr_OverlayBounty;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayBounty) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayNews
#define FL_TYPE_fl_arr_OverlayNews
typedef struct { OverlayNews *ptr; int64_t len; } fl_arr_OverlayNews;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayNews) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int_long__void
#define FL_TYPE_fl_fn_int_int_long__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t, int64_t); void *ctx; } fl_fn_int_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__f64
#define FL_TYPE_fl_fn_str__f64
typedef struct { double (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__f64) == FL_ALIGNOF(void *));
#endif
int32_t nemi_fdg_overlay_kin(int32_t player, int32_t owner, bool allied);
OverlayScene nemi_fdg_overlay_around(fl_arr_OverlayKind kinds, fl_arr_OverlayThing things, int32_t player, fl_arr_int selected, fl_arr_vec3 bases);
bool nemi_fdg_overlay_holds(fl_arr_OverlayTest tests, fl_arr_int lists, fl_arr_f64 names, fl_arr_u8 keys, fl_arr_OverlayKind kinds, fl_arr_OverlayThing things, fl_arr_int statuses, fl_arr_int selected, OverlayNow now, int32_t at, int32_t thing);
int32_t nemi_fdg_overlay_spots(fl_arr_OverlayTest tests, fl_arr_int lists, fl_arr_f64 names, fl_arr_u8 keys, fl_arr_OverlayKind kinds, fl_arr_OverlayThing things, fl_arr_int statuses, fl_arr_int selected, OverlayNow now, OverlayRow row, OverlayStyle style, OverlayEvent event, OverlayParts parts, int32_t at, bool shown, fl_arr_OverlayFade fades, fl_arr_OverlayPopup popups, fl_arr_vec3 markers, fl_arr_f32 area, fl_arr_OverlaySpot to);
int32_t nemi_fdg_overlay_most(bool builtin, int32_t quality);
fl_arr_int nemi_fdg_overlay_on_units(fl_arr_OverlayTest tests, fl_arr_int lists, fl_arr_f64 names, fl_arr_u8 keys, fl_arr_OverlayKind kinds, fl_arr_OverlayThing things, fl_arr_int statuses, fl_arr_int selected, OverlayNow now, fl_arr_OverlayRow rows, fl_arr_OverlayParts parts, fl_arr_int items, fl_arr_u8 shown);
OverlayLeft nemi_fdg_overlay_expire(fl_arr_OverlayEvent events, double time, fl_arr_OverlayPopup popups, fl_arr_OverlayBounty bounties);
fl_arr_OverlayPopup nemi_fdg_overlay_happened(fl_arr_OverlayTest tests, fl_arr_int lists, fl_arr_f64 names, fl_arr_u8 keys, fl_arr_OverlayKind kinds, fl_arr_OverlayThing things, fl_arr_int statuses, fl_arr_int selected, OverlayNow now, fl_arr_OverlayRow rows, fl_arr_OverlayEvent events, fl_arr_OverlayParts parts, fl_arr_OverlayNews news, int32_t w, int32_t h, fl_arr_u8 cells, bool dark, fl_arr_OverlayPopup popups, fl_arr_u8 shown, fl_fn_int_int_long__void gave);
fl_str nemi_fdg_overlay_said(fl_str text, OverlayFacts f, fl_arr_u8 texts, fl_arr_TextSpot spots, fl_arr_OverlayBounty bounties, fl_fn_str__f64 variable);
static inline S_overlay_look_OverlayRow fl_in_OverlayRow(OverlayRow v) { S_overlay_look_OverlayRow r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(OverlayRow) == sizeof(S_overlay_look_OverlayRow));
static inline S_overlay_look_OverlayStyle fl_in_OverlayStyle(OverlayStyle v) { S_overlay_look_OverlayStyle r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(OverlayStyle) == sizeof(S_overlay_look_OverlayStyle));
static inline S_overlay_look_OverlayEvent fl_in_OverlayEvent(OverlayEvent v) { S_overlay_look_OverlayEvent r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(OverlayEvent) == sizeof(S_overlay_look_OverlayEvent));
static inline OverlayScene fl_out_OverlayScene(S_overlay_rules_OverlayScene v) { OverlayScene r; memcpy(&r, &v, sizeof r); return r; }
static inline S_overlay_rules_OverlayNow fl_in_OverlayNow(OverlayNow v) { S_overlay_rules_OverlayNow r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(OverlayNow) == sizeof(S_overlay_rules_OverlayNow));
static inline S_overlay_rules_OverlayParts fl_in_OverlayParts(OverlayParts v) { S_overlay_rules_OverlayParts r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(OverlayParts) == sizeof(S_overlay_rules_OverlayParts));
static inline OverlayLeft fl_out_OverlayLeft(S_overlay_rules_OverlayLeft v) { OverlayLeft r; memcpy(&r, &v, sizeof r); return r; }
static inline S_overlay_rules_OverlayFacts fl_in_OverlayFacts(OverlayFacts v) { S_overlay_rules_OverlayFacts r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(OverlayFacts) == sizeof(S_overlay_rules_OverlayFacts));
static void fl_tramp_256797fe(void *self, int32_t b0, int32_t b1, int64_t b2) {
	((void (*)(void *, int32_t, int32_t, int64_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1), (int64_t)(b2));
}
static double fl_tramp_63cd5273(void *self, tn_str * b0) {
	double r = ((double (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
	return (double)(r);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_overlay_kin(int32_t fl_a0, int32_t fl_a1, bool fl_a2) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_kin_view_overlay_rules((int32_t)(fl_a0), (int32_t)(fl_a1), (uint8_t)((fl_a2) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) OverlayScene nemi_fdg_overlay_around(fl_arr_OverlayKind fl_a0, fl_arr_OverlayThing fl_a1, int32_t fl_a2, fl_arr_int fl_a3, fl_arr_vec3 fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_overlay_rules_OverlayScene x = f_around_view_overlay_rules(&s0, &s1, (int32_t)(fl_a2), &s3, &s4);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_OverlayScene(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		OverlayScene none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_rules_OverlayKind));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_overlay_rules_OverlayThing));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_vec3));
		S_overlay_rules_OverlayScene x = f_around_view_overlay_rules(q0, q1, q2, q3, q4);
		tn_lib_ok();
		OverlayScene r = fl_out_OverlayScene(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	OverlayScene r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_overlay_holds(fl_arr_OverlayTest fl_a0, fl_arr_int fl_a1, fl_arr_f64 fl_a2, fl_arr_u8 fl_a3, fl_arr_OverlayKind fl_a4, fl_arr_OverlayThing fl_a5, fl_arr_int fl_a6, fl_arr_int fl_a7, OverlayNow fl_a8, int32_t fl_a9, int32_t fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_overlay_rules_OverlayNow q8 = fl_in_OverlayNow(fl_a8);
		int32_t q9 = (int32_t)(fl_a9);
		int32_t q10 = (int32_t)(fl_a10);
		int room = tn_lib_room(8);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_rules_OverlayTest));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_rules_OverlayKind));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_overlay_rules_OverlayThing));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		uint8_t x = f_holds_view_overlay_rules(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_overlay_spots(fl_arr_OverlayTest fl_a0, fl_arr_int fl_a1, fl_arr_f64 fl_a2, fl_arr_u8 fl_a3, fl_arr_OverlayKind fl_a4, fl_arr_OverlayThing fl_a5, fl_arr_int fl_a6, fl_arr_int fl_a7, OverlayNow fl_a8, OverlayRow fl_a9, OverlayStyle fl_a10, OverlayEvent fl_a11, OverlayParts fl_a12, int32_t fl_a13, bool fl_a14, fl_arr_OverlayFade fl_a15, fl_arr_OverlayPopup fl_a16, fl_arr_vec3 fl_a17, fl_arr_f32 fl_a18, fl_arr_OverlaySpot fl_a19) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_overlay_rules_OverlayNow q8 = fl_in_OverlayNow(fl_a8);
		S_overlay_look_OverlayRow q9 = fl_in_OverlayRow(fl_a9);
		S_overlay_look_OverlayStyle q10 = fl_in_OverlayStyle(fl_a10);
		S_overlay_look_OverlayEvent q11 = fl_in_OverlayEvent(fl_a11);
		S_overlay_rules_OverlayParts q12 = fl_in_OverlayParts(fl_a12);
		int32_t q13 = (int32_t)(fl_a13);
		uint8_t q14 = (uint8_t)((fl_a14) != 0);
		int room = tn_lib_room(13);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_rules_OverlayTest));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_rules_OverlayKind));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_overlay_rules_OverlayThing));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(S_overlay_rules_OverlayFade));
		tn_arr * q16 = tn_lib_view_in(&room, (fl_a16).ptr, (fl_a16).len, sizeof(S_overlay_rules_OverlayPopup));
		tn_arr * q17 = tn_lib_view_in(&room, (fl_a17).ptr, (fl_a17).len, sizeof(S_vec3));
		tn_arr * q18 = tn_lib_view_in(&room, (fl_a18).ptr, (fl_a18).len, sizeof(float));
		tn_arr * q19 = tn_lib_view_in(&room, (fl_a19).ptr, (fl_a19).len, sizeof(S_overlay_rules_OverlaySpot));
		int32_t x = f_spots_view_overlay_rules(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18, q19);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_overlay_most(bool fl_a0, int32_t fl_a1) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_most_view_overlay_rules((uint8_t)((fl_a0) != 0), (int32_t)(fl_a1));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_overlay_on_units(fl_arr_OverlayTest fl_a0, fl_arr_int fl_a1, fl_arr_f64 fl_a2, fl_arr_u8 fl_a3, fl_arr_OverlayKind fl_a4, fl_arr_OverlayThing fl_a5, fl_arr_int fl_a6, fl_arr_int fl_a7, OverlayNow fl_a8, fl_arr_OverlayRow fl_a9, fl_arr_OverlayParts fl_a10, fl_arr_int fl_a11, fl_arr_u8 fl_a12) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_overlay_rules_OverlayNow q8 = fl_in_OverlayNow(fl_a8);
		int room = tn_lib_room(12);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_rules_OverlayTest));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_rules_OverlayKind));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_overlay_rules_OverlayThing));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_overlay_look_OverlayRow));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(S_overlay_rules_OverlayParts));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(int32_t));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(uint8_t));
		tn_arr * x = f_on_units_view_overlay_rules(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12);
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
__attribute__((visibility("default"))) OverlayLeft nemi_fdg_overlay_expire(fl_arr_OverlayEvent fl_a0, double fl_a1, fl_arr_OverlayPopup fl_a2, fl_arr_OverlayBounty fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q1 = (double)(fl_a1);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_look_OverlayEvent));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_overlay_rules_OverlayPopup));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_overlay_rules_OverlayBounty));
		S_overlay_rules_OverlayLeft x = f_expire_view_overlay_rules(q0, q1, q2, q3);
		tn_lib_ok();
		OverlayLeft r = fl_out_OverlayLeft(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	OverlayLeft r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_OverlayPopup nemi_fdg_overlay_happened(fl_arr_OverlayTest fl_a0, fl_arr_int fl_a1, fl_arr_f64 fl_a2, fl_arr_u8 fl_a3, fl_arr_OverlayKind fl_a4, fl_arr_OverlayThing fl_a5, fl_arr_int fl_a6, fl_arr_int fl_a7, OverlayNow fl_a8, fl_arr_OverlayRow fl_a9, fl_arr_OverlayEvent fl_a10, fl_arr_OverlayParts fl_a11, fl_arr_OverlayNews fl_a12, int32_t fl_a13, int32_t fl_a14, fl_arr_u8 fl_a15, bool fl_a16, fl_arr_OverlayPopup fl_a17, fl_arr_u8 fl_a18, fl_fn_int_int_long__void fl_a19) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_overlay_rules_OverlayNow q8 = fl_in_OverlayNow(fl_a8);
		int32_t q13 = (int32_t)(fl_a13);
		int32_t q14 = (int32_t)(fl_a14);
		uint8_t q16 = (uint8_t)((fl_a16) != 0);
		void * q19 = tn_lib_closure((void *)fl_tramp_256797fe, (void *)(fl_a19).fn, (fl_a19).ctx);
		int room = tn_lib_room(15);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_rules_OverlayTest));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_rules_OverlayKind));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_overlay_rules_OverlayThing));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_overlay_look_OverlayRow));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(S_overlay_look_OverlayEvent));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(S_overlay_rules_OverlayParts));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(S_overlay_rules_OverlayNews));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(uint8_t));
		tn_arr * q17 = tn_lib_view_in(&room, (fl_a17).ptr, (fl_a17).len, sizeof(S_overlay_rules_OverlayPopup));
		tn_arr * q18 = tn_lib_view_in(&room, (fl_a18).ptr, (fl_a18).len, sizeof(uint8_t));
		tn_arr * x = f_happened_view_overlay_rules(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18, q19);
		tn_lib_ok();
		fl_arr_OverlayPopup r = (fl_arr_OverlayPopup){ (OverlayPopup *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_OverlayPopup r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_overlay_said(fl_str fl_a0, OverlayFacts fl_a1, fl_arr_u8 fl_a2, fl_arr_TextSpot fl_a3, fl_arr_OverlayBounty fl_a4, fl_fn_str__f64 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		S_overlay_rules_OverlayFacts q1 = fl_in_OverlayFacts(fl_a1);
		void * q5 = tn_lib_closure((void *)fl_tramp_63cd5273, (void *)(fl_a5).fn, (fl_a5).ctx);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_rules_OverlayBounty));
		tn_str * x = f_said_view_overlay_rules(q0, q1, q2, q3, q4, q5);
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
