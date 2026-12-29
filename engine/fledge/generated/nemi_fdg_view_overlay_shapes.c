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
typedef struct S_json_tree_Tree S_json_tree_Tree;
typedef struct S_overlay_look_OverlayTint S_overlay_look_OverlayTint;
typedef struct S_overlay_look_OverlayStyle S_overlay_look_OverlayStyle;
typedef struct S_overlay_look_OverlayEvent S_overlay_look_OverlayEvent;
typedef struct S_overlay_look_OverlayRow S_overlay_look_OverlayRow;
typedef struct S_overlay_look_Stop S_overlay_look_Stop;
typedef struct S_overlay_draw_ShapeMark S_overlay_draw_ShapeMark;
typedef struct S_overlay_draw_ShapeFrame S_overlay_draw_ShapeFrame;
typedef struct S_overlay_draw_PlaceRules S_overlay_draw_PlaceRules;
typedef struct S_overlay_draw_Cells S_overlay_draw_Cells;
typedef struct S_overlay_draw_Definitions S_overlay_draw_Definitions;
typedef struct S_overlay_draw_ShapeCorner S_overlay_draw_ShapeCorner;
typedef struct S_overlay_draw__Painter S_overlay_draw__Painter;
typedef struct S_overlay_draw__Foot S_overlay_draw__Foot;
typedef struct S_overlay_draw_ScreenPiece S_overlay_draw_ScreenPiece;
typedef struct S_overlay_draw__Sheet S_overlay_draw__Sheet;
typedef struct S_overlay_draw_Stops S_overlay_draw_Stops;
typedef struct S_vec3 S_vec3;
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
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
struct S_overlay_look_Stop { float f0; S_overlay_look_OverlayTint f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_Stop) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Stop, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Stop, f1) == 4, "layout");
_Static_assert(sizeof(struct S_overlay_look_Stop) == 20, "layout");
#endif
struct S_overlay_draw_ShapeMark { S_vec3 f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; float f13; float f14; int32_t f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; int32_t f20; int32_t f21; int32_t f22; int32_t f23; int32_t f24; int32_t f25; int32_t f26; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw_ShapeMark) + 7) / 8 == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f13) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f14) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f15) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f16) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f17) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f18) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f19) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f20) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f21) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f22) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f23) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f24) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f25) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeMark, f26) == 112, "layout");
_Static_assert(sizeof(struct S_overlay_draw_ShapeMark) == 116, "layout");
#endif
struct S_overlay_draw_ShapeFrame { S_vec3 f0; S_vec3 f1; float f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw_ShapeFrame) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeFrame, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeFrame, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeFrame, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeFrame, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeFrame, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeFrame, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeFrame, f6) == 40, "layout");
_Static_assert(sizeof(struct S_overlay_draw_ShapeFrame) == 44, "layout");
#endif
struct S_overlay_draw_PlaceRules { float f0; float f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw_PlaceRules) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_PlaceRules, f7) == 28, "layout");
_Static_assert(sizeof(struct S_overlay_draw_PlaceRules) == 32, "layout");
#endif
struct S_overlay_draw_ShapeCorner { float f0; float f1; float f2; float f3; float f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw_ShapeCorner) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeCorner, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeCorner, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeCorner, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeCorner, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeCorner, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ShapeCorner, f5) == 20, "layout");
_Static_assert(sizeof(struct S_overlay_draw_ShapeCorner) == 24, "layout");
#endif
struct S_overlay_draw__Foot { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; float f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw__Foot) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Foot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Foot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Foot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Foot, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Foot, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Foot, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Foot, f6) == 24, "layout");
_Static_assert(sizeof(struct S_overlay_draw__Foot) == 28, "layout");
#endif
struct S_overlay_draw_ScreenPiece { float f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw_ScreenPiece) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_ScreenPiece, f9) == 36, "layout");
_Static_assert(sizeof(struct S_overlay_draw_ScreenPiece) == 40, "layout");
struct S_json_tree_Tree { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_json_tree_Tree) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f0) == 24, "layout");
struct S_overlay_draw_Cells { tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; S_overlay_draw_PlaceRules f0; };
_Static_assert((sizeof(struct S_overlay_draw_Cells) + 7) / 8 == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f9) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f10) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f11) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Cells, f0) == 88, "layout");
#else
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
struct S_overlay_draw_Cells { S_overlay_draw_PlaceRules f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; };
#endif
struct S_overlay_draw_Definitions { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw_Definitions) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Definitions, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Definitions, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Definitions, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Definitions, f3) == 24, "layout");
struct S_overlay_draw__Painter { S_overlay_draw_Definitions * f0; S_overlay_draw_Cells * f2; void * f3; tn_arr * f4; void * f7; tn_arr * f16; S_overlay_draw_ShapeFrame f1; int32_t f5; int32_t f6; int32_t f8; float f9; float f10; float f14; float f17; float f18; float f19; float f20; uint8_t f11; uint8_t f12; uint8_t f13; uint8_t f15; };
_Static_assert((sizeof(struct S_overlay_draw__Painter) + 7) / 8 == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f16) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f5) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f6) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f8) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f9) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f10) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f17) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f18) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f19) == 124, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f20) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f11) == 132, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f12) == 133, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f13) == 134, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Painter, f15) == 135, "layout");
#else
struct S_overlay_draw__Painter { S_overlay_draw_Definitions * f0; S_overlay_draw_ShapeFrame f1; S_overlay_draw_Cells * f2; void * f3; tn_arr * f4; int32_t f5; int32_t f6; void * f7; int32_t f8; float f9; float f10; float f14; tn_arr * f16; float f17; float f18; float f19; float f20; uint8_t f11; uint8_t f12; uint8_t f13; uint8_t f15; };
#endif
struct S_overlay_draw__Sheet { S_overlay_draw_Definitions * f0; tn_arr * f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw__Sheet) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Sheet, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Sheet, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw__Sheet, f2) == 16, "layout");
#endif
struct S_overlay_draw_Stops { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_draw_Stops) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Stops, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_draw_Stops, f1) == 8, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
#define x_fmodf fmodf
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static S_overlay_draw_Definitions * f__definitions(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static void f_world_view_overlay_shapes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_overlay_draw_ShapeFrame v4, S_overlay_draw_PlaceRules v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19, tn_arr * v20, void * v21, void * v22);
static inline uint8_t f_cell_view_overlay_shapes(int32_t v0, int32_t v1, int32_t v2, S_overlay_draw_PlaceRules v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14);
static tn_arr * f_screen_view_overlay_shapes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, float v6, tn_arr * v7);
static tn_str * f_plan_view_overlay_shapes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, float v6, tn_arr * v7, tn_arr * v8, tn_arr * v9);
static inline float f_sinf(float v0);
static tn_str * f_quote_json(tn_str * v0);
static S_json_tree_Tree * f_text_json_tree(tn_str * v0);
static void f__put_json_tree(tn_arr * v0, S_json_tree_Tree * v1);
static tn_str * f_write_json_tree(S_json_tree_Tree * v0);
static tn_str * f_places_json_tree(double v0, int32_t v1);
static tn_str * f__large(double v0, int32_t v1);
static inline float f_fmodf_overlay_draw(float v0, float v1);
static inline uint8_t f__inside_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2);
static inline int32_t f__sight_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1);
static inline uint8_t f__field_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1);
static inline int32_t f__land_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1);
static inline uint8_t f__has_creep(S_overlay_draw_Cells * v0, int32_t v1);
static inline uint8_t f__in_reach_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2);
static inline uint8_t f__can_build(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_holds_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f__byte_overlay_draw(float v0);
static inline int32_t f__rgba_overlay_draw(float v0, float v1, float v2, float v3);
static inline int32_t f__packed_overlay_draw(S_overlay_look_OverlayTint v0);
static inline uint8_t f__seen_overlay_draw(int32_t v0);
static inline int32_t f__weaker(int32_t v0, float v1);
static inline float f__within_overlay_draw(float v0);
static inline S_overlay_look_OverlayTint f__of_player(S_overlay_draw_Definitions * v0, int32_t v1);
static inline float f__beat(S_overlay_draw_Definitions * v0, int32_t v1, float v2, float v3);
static inline S_overlay_look_OverlayTint f__own_colour(tn_arr * v0, int32_t v1, int32_t v2);
static inline S_overlay_look_OverlayTint f__colour_overlay_draw(S_overlay_draw_Definitions * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, float v5);
static inline int32_t f__with_overlay_draw(S_overlay_look_OverlayTint v0, float v1);
static inline S_vec3 f__v_overlay_draw(float v0, float v1, float v2);
static inline float f__ground_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2);
static inline S_vec3 f__on_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2);
static inline S_overlay_draw_ShapeCorner f__corner_overlay_draw(S_vec3 v0, int32_t v1);
static void f__room_overlay_draw(S_overlay_draw__Painter * v0, int32_t v1);
static void f__give_overlay_draw(S_overlay_draw__Painter * v0);
static void f__triangle_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, int32_t v4);
static inline S_vec3 f__cross_overlay_draw(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f__sized_overlay_draw(S_vec3 v0, float v1);
static inline float f__length_overlay_draw(S_vec3 v0);
static inline S_vec3 f__unit_overlay_draw(S_vec3 v0);
static inline S_vec3 f__between_overlay_draw(S_vec3 v0, S_vec3 v1, float v2);
static void f__line_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3);
static inline int32_t f__up_overlay_draw(float v0, int32_t v1, int32_t v2);
static inline int32_t f__ceil_overlay_draw(float v0);
static inline int32_t f__floor_overlay_draw(float v0);
static void f__stretch_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3, uint8_t v4);
static void f__piece_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3, uint8_t v4);
static void f__edge_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2, float v3, float v4, int32_t v5);
static inline S_vec3 f__ring_point(S_overlay_draw__Painter * v0, tn_arr * v1, S_vec3 v2, int32_t v3, float v4);
static void f__ring_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, int32_t v3, int32_t v4);
static void f__rect_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, float v3, float v4, float v5, int32_t v6, int32_t v7);
static void f__four_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, int32_t v5);
static void f__quad_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2, float v3, float v4, int32_t v5);
static inline float f__far_overlay_draw(S_overlay_draw__Foot v0, int32_t v1, int32_t v2);
static inline uint8_t f__under_overlay_draw(S_overlay_draw__Foot v0, int32_t v1, int32_t v2);
static inline uint8_t f__near_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw__Foot v1, int32_t v2, int32_t v3);
static inline int32_t f__round_overlay_draw(float v0);
static inline int32_t f__most_overlay_draw(S_overlay_draw__Painter * v0);
static void f__grid_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, float v3);
static inline int32_t f__kin_of(S_overlay_draw_Cells * v0, int32_t v1);
static void f__cells_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, float v3);
static void f__icon(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, int32_t v3, tn_arr * v4);
static void f__arrow_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3);
static void f__way_overlay_draw(S_overlay_draw__Painter * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4);
static inline float f__radius_overlay_draw(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1);
static inline float f__growth(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1);
static void f__set_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1);
static void f__single_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, int32_t v3);
static void f__shape_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, tn_arr * v2, tn_arr * v3);
static void f_world_overlay_draw(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeFrame v1, S_overlay_draw_Cells * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7, void * v8);
static void f__put_overlay_draw(S_overlay_draw__Sheet * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, float v7, int32_t v8, int32_t v9);
static inline int32_t f__behind_overlay_draw(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1);
static inline S_overlay_look_OverlayTint f__screen_colour(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1, float v2);
static inline int32_t f__shadow(S_overlay_look_OverlayTint v0);
static inline int32_t f__bar_colour(S_overlay_draw_Definitions * v0, S_overlay_draw_Stops * v1, S_overlay_draw_ShapeMark v2, float v3, float v4);
static inline float f__bar_width(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1);
static inline float f__pen(S_overlay_draw_Definitions * v0, int32_t v1);
static inline int32_t f__fill_or(S_overlay_draw_Definitions * v0, int32_t v1, int32_t v2);
static inline int32_t f__line_or(S_overlay_draw_Definitions * v0, int32_t v1, int32_t v2);
static tn_arr * f_screen_overlay_draw(S_overlay_draw_Definitions * v0, float v1, S_overlay_draw_Stops * v2, tn_arr * v3);
static tn_str * f__number_overlay_draw(float v0);
static inline int64_t f__unsigned(int32_t v0);
static tn_str * f__member_overlay_draw(tn_str * v0, uint8_t v1, int32_t v2);
static tn_str * f_plan_overlay_draw(S_overlay_draw_Definitions * v0, float v1, S_overlay_draw_Stops * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static tn_str * f__planned(S_overlay_draw_Definitions * v0, float v1, S_overlay_draw_Stops * v2, S_overlay_draw_ShapeMark v3, tn_str * v4, tn_str * v5);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static tn_str * f_escape_from(tn_str * v0, int32_t v1);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static S_overlay_draw_Definitions * f__definitions(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_overlay_draw_Definitions * t_1 = tn_alloc(sizeof(S_overlay_draw_Definitions));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
return t_1;
}
static void f_world_view_overlay_shapes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_overlay_draw_ShapeFrame v4, S_overlay_draw_PlaceRules v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15, tn_arr * v16, tn_arr * v17, tn_arr * v18, tn_arr * v19, tn_arr * v20, void * v21, void * v22) {
S_overlay_draw_Cells * v23;
S_overlay_draw_Cells * t_1 = tn_alloc(sizeof(S_overlay_draw_Cells));
t_1->f0 = v5;
t_1->f1 = v6;
t_1->f2 = v7;
t_1->f3 = v8;
t_1->f4 = v9;
t_1->f5 = v10;
t_1->f6 = v11;
t_1->f7 = v12;
t_1->f8 = v13;
t_1->f9 = v14;
t_1->f10 = v15;
t_1->f11 = v16;
v23 = t_1;
S_overlay_draw_Definitions * t_2 = f__definitions(v0, v1, v2, v3);
f_world_overlay_draw(t_2, v4, v23, v17, v18, v19, v20, v21, v22);
}
static inline uint8_t f_cell_view_overlay_shapes(int32_t v0, int32_t v1, int32_t v2, S_overlay_draw_PlaceRules v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14) {
S_overlay_draw_Cells * t_1 = tn_alloc(sizeof(S_overlay_draw_Cells));
t_1->f0 = v3;
t_1->f1 = v4;
t_1->f2 = v5;
t_1->f3 = v6;
t_1->f4 = v7;
t_1->f5 = v8;
t_1->f6 = v9;
t_1->f7 = v10;
t_1->f8 = v11;
t_1->f9 = v12;
t_1->f10 = v13;
t_1->f11 = v14;
uint8_t t_2 = f_holds_overlay_draw(t_1, v0, v1, v2);
return t_2;
}
static tn_arr * f_screen_view_overlay_shapes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, float v6, tn_arr * v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_overlay_draw_Definitions * t_1 = f__definitions(v0, v1, v2, v3);
S_overlay_draw_Stops * t_2 = tn_alloc(sizeof(S_overlay_draw_Stops));
t_2->f0 = v4;
t_2->f1 = v5;
tn_ks = ks; tn_ksd = 0;
tn_arr * t_3 = f_screen_overlay_draw(t_1, v6, t_2, v7);
return t_3;
}
static tn_str * f_plan_view_overlay_shapes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, float v6, tn_arr * v7, tn_arr * v8, tn_arr * v9) {
S_overlay_draw_Definitions * t_1 = f__definitions(v0, v1, v2, v3);
S_overlay_draw_Stops * t_2 = tn_alloc(sizeof(S_overlay_draw_Stops));
t_2->f0 = v4;
t_2->f1 = v5;
tn_str * t_3 = f_plan_overlay_draw(t_1, v6, t_2, v7, v8, v9);
return t_3;
}
static inline float f_sinf(float v0) { return x_sinf(v0); }
static tn_str * f_quote_json(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t t_1 = v0->len;
v1 = t_1;
int32_t t_2 = v1;
char *m_3 = tn_mark();
{
for (v2 = 0; v2 < t_2; v2++) { tn_release(m_3);
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 27581743595, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
v3 = t_5;
uint8_t t_6 = (v3 < 32);
if (!t_6) {
t_6 = (v3 == 34);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v3 == 92);
}
if (t_7) {
tn_str * t_8 = f_escape_from(v0, v2);
return t_8;
}
}
tn_release(m_3);
}

static const struct { int32_t len; char d[2]; } s_9 = { 1, { 34,0 } };
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 34,0 } };
tn_str * t_11 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_9), v0, ((tn_str *)&s_10) }, 3);
return t_11;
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
static __attribute__((always_inline)) inline void f__put_json_tree__2(tn_arr * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
int32_t t_2 = t_1;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3;
tn_str * t_4 = v1->f1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 102,97,108,115,101,0 } };
t_3 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,114,117,101,0 } };
t_3 = ((tn_str *)&s_8);
break;
}
}
tn_str * t_9 = tn_keep_ks(t_3, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_9;
break;
}
case INT64_C(2):
{
tn_str * t_10 = v1->f1;
tn_str * t_11 = tn_keep_ks(t_10, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_11;
break;
}
case INT64_C(3):
{
tn_str * t_12 = v1->f1;
tn_str * t_13 = f_quote_json(t_12);
tn_str * t_14 = tn_keep_ks(t_13, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_14;
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 91,0 } };
tn_str * t_16 = tn_keep_str(((tn_str *)&s_15), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_16;
tn_arr * t_17 = v1->f3;
int32_t t_18 = t_17->len;
int32_t t_19 = t_18;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 44,0 } };
tn_str * t_22 = tn_keep_str(((tn_str *)&s_21), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_22;
}
tn_arr * t_23 = v1->f3;
int64_t t_24 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 122641449035, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree(v0, t_25);
}
tn_release(m_20);
}
tn_side_exit(&sv0);
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 93,0 } };
tn_str * t_27 = tn_keep_str(((tn_str *)&s_26), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_27;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 123,0 } };
tn_str * t_29 = tn_keep_str(((tn_str *)&s_28), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_29;
tn_arr * t_30 = v1->f3;
int32_t t_31 = t_30->len;
int32_t t_32 = t_31;
tn_side sv1; tn_side_enter(&sv1);
char *m_33 = tn_mark();
{
for (v3 = 0; v3 < t_32; v3++) { tn_release(m_33);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 44,0 } };
tn_str * t_35 = tn_keep_str(((tn_str *)&s_34), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_35;
}
tn_arr * t_36 = v1->f2;
int64_t t_37 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 122641449043, t_37, t_36->len);
tn_str * t_38 = ((tn_str * *)t_36->p)[t_37];
tn_str * t_39 = f_quote_json(t_38);
tn_str * t_40 = tn_keep_ks(t_39, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_40;
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 58,0 } };
tn_str * t_42 = tn_keep_str(((tn_str *)&s_41), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
tn_arr * t_43 = v1->f3;
int64_t t_44 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 122641449045, t_44, t_43->len);
S_json_tree_Tree * t_45 = ((S_json_tree_Tree * *)t_43->p)[t_44];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree(v0, t_45);
}
tn_release(m_33);
}
tn_side_exit(&sv1);
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 125,0 } };
tn_str * t_47 = tn_keep_str(((tn_str *)&s_46), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_47;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_48 = { 4, { 110,117,108,108,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
}
}
static __attribute__((always_inline)) inline void f__put_json_tree__1(tn_arr * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
int32_t t_2 = t_1;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3;
tn_str * t_4 = v1->f1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 102,97,108,115,101,0 } };
t_3 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,114,117,101,0 } };
t_3 = ((tn_str *)&s_8);
break;
}
}
tn_str * t_9 = tn_keep_ks(t_3, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_9;
break;
}
case INT64_C(2):
{
tn_str * t_10 = v1->f1;
tn_str * t_11 = tn_keep_ks(t_10, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_11;
break;
}
case INT64_C(3):
{
tn_str * t_12 = v1->f1;
tn_str * t_13 = f_quote_json(t_12);
tn_str * t_14 = tn_keep_ks(t_13, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_14;
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 91,0 } };
tn_str * t_16 = tn_keep_str(((tn_str *)&s_15), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_16;
tn_arr * t_17 = v1->f3;
int32_t t_18 = t_17->len;
int32_t t_19 = t_18;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 44,0 } };
tn_str * t_22 = tn_keep_str(((tn_str *)&s_21), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_22;
}
tn_arr * t_23 = v1->f3;
int64_t t_24 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 122641449035, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree__2(v0, t_25);
}
tn_release(m_20);
}
tn_side_exit(&sv0);
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 93,0 } };
tn_str * t_27 = tn_keep_str(((tn_str *)&s_26), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_27;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 123,0 } };
tn_str * t_29 = tn_keep_str(((tn_str *)&s_28), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_29;
tn_arr * t_30 = v1->f3;
int32_t t_31 = t_30->len;
int32_t t_32 = t_31;
tn_side sv1; tn_side_enter(&sv1);
char *m_33 = tn_mark();
{
for (v3 = 0; v3 < t_32; v3++) { tn_release(m_33);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 44,0 } };
tn_str * t_35 = tn_keep_str(((tn_str *)&s_34), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_35;
}
tn_arr * t_36 = v1->f2;
int64_t t_37 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 122641449043, t_37, t_36->len);
tn_str * t_38 = ((tn_str * *)t_36->p)[t_37];
tn_str * t_39 = f_quote_json(t_38);
tn_str * t_40 = tn_keep_ks(t_39, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_40;
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 58,0 } };
tn_str * t_42 = tn_keep_str(((tn_str *)&s_41), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
tn_arr * t_43 = v1->f3;
int64_t t_44 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 122641449045, t_44, t_43->len);
S_json_tree_Tree * t_45 = ((S_json_tree_Tree * *)t_43->p)[t_44];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree__2(v0, t_45);
}
tn_release(m_33);
}
tn_side_exit(&sv1);
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 125,0 } };
tn_str * t_47 = tn_keep_str(((tn_str *)&s_46), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_47;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_48 = { 4, { 110,117,108,108,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
}
}
static void f__put_json_tree(tn_arr * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
int32_t t_2 = t_1;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3;
tn_str * t_4 = v1->f1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 102,97,108,115,101,0 } };
t_3 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,114,117,101,0 } };
t_3 = ((tn_str *)&s_8);
break;
}
}
tn_str * t_9 = tn_keep_ks(t_3, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_9;
break;
}
case INT64_C(2):
{
tn_str * t_10 = v1->f1;
tn_str * t_11 = tn_keep_ks(t_10, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_11;
break;
}
case INT64_C(3):
{
tn_str * t_12 = v1->f1;
tn_str * t_13 = f_quote_json(t_12);
tn_str * t_14 = tn_keep_ks(t_13, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_14;
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 91,0 } };
tn_str * t_16 = tn_keep_str(((tn_str *)&s_15), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_16;
tn_arr * t_17 = v1->f3;
int32_t t_18 = t_17->len;
int32_t t_19 = t_18;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 44,0 } };
tn_str * t_22 = tn_keep_str(((tn_str *)&s_21), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_22;
}
tn_arr * t_23 = v1->f3;
int64_t t_24 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 122641449035, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree__1(v0, t_25);
}
tn_release(m_20);
}
tn_side_exit(&sv0);
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 93,0 } };
tn_str * t_27 = tn_keep_str(((tn_str *)&s_26), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_27;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 123,0 } };
tn_str * t_29 = tn_keep_str(((tn_str *)&s_28), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_29;
tn_arr * t_30 = v1->f3;
int32_t t_31 = t_30->len;
int32_t t_32 = t_31;
tn_side sv1; tn_side_enter(&sv1);
char *m_33 = tn_mark();
{
for (v3 = 0; v3 < t_32; v3++) { tn_release(m_33);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 44,0 } };
tn_str * t_35 = tn_keep_str(((tn_str *)&s_34), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_35;
}
tn_arr * t_36 = v1->f2;
int64_t t_37 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 122641449043, t_37, t_36->len);
tn_str * t_38 = ((tn_str * *)t_36->p)[t_37];
tn_str * t_39 = f_quote_json(t_38);
tn_str * t_40 = tn_keep_ks(t_39, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_40;
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 58,0 } };
tn_str * t_42 = tn_keep_str(((tn_str *)&s_41), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
tn_arr * t_43 = v1->f3;
int64_t t_44 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 122641449045, t_44, t_43->len);
S_json_tree_Tree * t_45 = ((S_json_tree_Tree * *)t_43->p)[t_44];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree__1(v0, t_45);
}
tn_release(m_33);
}
tn_side_exit(&sv1);
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 125,0 } };
tn_str * t_47 = tn_keep_str(((tn_str *)&s_46), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_47;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_48 = { 4, { 110,117,108,108,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
}
}
static tn_str * f_write_json_tree(S_json_tree_Tree * v0) {
tn_arr * v1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 122641449055);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 122641449055);
#endif
v1 = t_1;
f__put_json_tree(v1, v0);
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = tn_join(v1, ((tn_str *)&s_2));
return t_3;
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
tn_str * t_8 = f__large(v5, v1);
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
static tn_str * f__large(double v0, int32_t v1) {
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
tn_arr * t_21 = tn_arr_new(2, 8, 122641449197);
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
int64_t l_25 = v6->len; void *d_25 = v6->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_24, l_25), 1, 1.0)) {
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
int64_t l_45 = v6->len; void *d_45 = v6->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_46 = tn_mark();
{
for (v12 = 1; v12 < t_44; v12++) { tn_release(m_46);
int32_t t_47 = v6->len;
int64_t t_48 = (((int64_t)t_47 - (int64_t)1) - (int64_t)v12);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_45, 0)) tn_panic(1, 122641449212, t_48, l_45);
int64_t t_49 = ((int64_t *)d_45)[t_48];
tn_str * t_50 = tn_str_int(t_49);
v13 = t_50;
static const struct { int32_t len; char d[10]; } s_51 = { 9, { 48,48,48,48,48,48,48,48,48,0 } };
int32_t t_52 = v13->len;
tn_str * t_53 = tn_slice(((tn_str *)&s_51), 0, (int64_t)(9 - t_52), 122641449213);
v11 = tn_append_in(v11, own11, t_53, &sv0); own11 = 1;
v11 = tn_append_in(v11, own11, v13, &sv0); own11 = 1;
}
tn_release(m_46);
}
tn_side_exit(&sv0);
own11 = 0;
return v11;
}
static inline float f_fmodf_overlay_draw(float v0, float v1) { return x_fmodf(v0, v1); }
static inline uint8_t f__inside_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2) {
uint8_t t_1 = (v1 >= 0);
if (t_1) {
t_1 = (v2 >= 0);
}
uint8_t t_2 = t_1;
if (t_2) {
int32_t t_3 = v0->f0.f6;
t_2 = (v1 < t_3);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0->f0.f7;
t_4 = (v2 < t_5);
}
return t_4;
}
static inline int32_t f__sight_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1) {
int32_t t_1;
tn_arr * t_2 = v0->f9;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_3 <= v1);
switch (t_4) {
case INT64_C(1):
{
t_1 = 2;
break;
}
default: {
tn_arr * t_5 = v0->f9;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17616076871, t_6, t_5->len);
int32_t t_7 = ((tn_u8 *)t_5->p)[t_6];
t_1 = t_7;
break;
}
}
return t_1;
}
static inline uint8_t f__field_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1) {
tn_arr * t_1 = v0->f4;
int32_t t_2 = t_1->len;
uint8_t t_3 = (t_2 > v1);
if (t_3) {
tn_arr * t_4 = v0->f4;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616076873, t_5, t_4->len);
int32_t t_6 = ((int16_t *)t_4->p)[t_5];
t_3 = (t_6 >= 0);
}
uint8_t t_7 = t_3;
if (t_7) {
tn_arr * t_8 = v0->f5;
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 17616076873, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
t_7 = (t_10 > INT64_C(0));
}
return t_7;
}
static inline int32_t f__land_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1) {
int32_t t_1;
tn_arr * t_2 = v0->f7;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_3 > v1);
switch (t_4) {
case INT64_C(1):
{
tn_arr * t_5 = v0->f7;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17616076875, t_6, t_5->len);
int32_t t_7 = ((tn_u8 *)t_5->p)[t_6];
t_1 = t_7;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline uint8_t f__has_creep(S_overlay_draw_Cells * v0, int32_t v1) {
tn_arr * t_1 = v0->f6;
int32_t t_2 = t_1->len;
uint8_t t_3 = (t_2 > v1);
if (t_3) {
tn_arr * t_4 = v0->f6;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616076877, t_5, t_4->len);
int32_t t_6 = ((tn_u8 *)t_4->p)[t_5];
t_3 = (t_6 > 0);
}
return t_3;
}
static inline uint8_t f__in_reach_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2) {
float v3;
float v4;
S_vec3 v5;
float v6;
float v7;
float v8;
float t_1 = v0->f0.f0;
if ((t_1 <= (0.0f))) {
return 1;
}
v3 = (((float)v1) + (0.5f));
v4 = (((float)v2) + (0.5f));
tn_arr * t_2 = v0->f10;
tn_arr * t_3 = t_2;
int32_t t_4 = t_3->len;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v5 = ((S_vec3 *)t_3->p)[it_3];
float t_5 = v5.f0;
v6 = (v3 - t_5);
float t_6 = v5.f1;
v7 = (v4 - t_6);
float t_7 = v5.f2;
float t_8 = v0->f0.f1;
v8 = (t_7 + t_8);
if ((((v6 * v6) + (v7 * v7)) <= (v8 * v8))) {
return 1;
}
}


return 0;
}
static inline uint8_t f__can_build(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17616076893, t_2, t_1->len);
int32_t t_3 = ((tn_u8 *)t_1->p)[t_2];
v4 = t_3;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616076894, t_5, t_4->len);
int32_t t_6 = ((uint16_t *)t_4->p)[t_5];
uint8_t t_7 = (t_6 > 0);
if (!t_7) {
t_7 = ((v4 & 1) == 0);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = ((v4 & 4) != 0);
}
uint8_t t_9 = t_8;
if (!t_9) {
uint8_t t_10 = f__field_overlay_draw(v0, v3);
t_9 = t_10;
}
if (t_9) {
return 0;
}
int32_t t_11 = v0->f0.f5;
uint8_t t_12 = (t_11 >= 0);
if (t_12) {
tn_arr * t_13 = v0->f3;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 17616076895, t_14, t_13->len);
int32_t t_15 = ((uint16_t *)t_13->p)[t_14];
int32_t t_16 = v0->f0.f5;
t_12 = (t_15 > t_16);
}
if (t_12) {
return 0;
}
int32_t t_17 = f__sight_overlay_draw(v0, v3);
if ((t_17 < 1)) {
return 0;
}
int32_t t_18 = v0->f0.f2;
uint8_t t_19 = (t_18 == 1);
if (t_19) {
t_19 = ((v4 & 16) == 0);
}
uint8_t t_20 = t_19;
if (!t_20) {
int32_t t_21 = v0->f0.f2;
uint8_t t_22 = (t_21 == 2);
if (t_22) {
uint8_t t_23 = f__has_creep(v0, v3);
t_22 = (!t_23);
}
t_20 = t_22;
}
if (t_20) {
return 0;
}
int32_t t_24 = v0->f0.f3;
uint8_t t_25 = (t_24 != 0);
if (t_25) {
int32_t t_26 = v0->f0.f4;
t_25 = (t_26 != 0);
}
uint8_t t_27 = t_25;
if (t_27) {
tn_arr * t_28 = v0->f7;
int32_t t_29 = t_28->len;
t_27 = (t_29 > v3);
}
uint8_t t_30 = t_27;
if (t_30) {
int32_t t_31 = f__land_overlay_draw(v0, v3);
int32_t t_32 = v0->f0.f4;
t_30 = (t_31 != t_32);
}
if (t_30) {
return 0;
}
float t_33 = v0->f0.f0;
uint8_t t_34 = (t_33 <= (0.0f));
if (!t_34) {
tn_arr * t_35 = v0->f10;
int32_t t_36 = t_35->len;
t_34 = (t_36 == 0);
}
uint8_t t_37 = t_34;
if (!t_37) {
uint8_t t_38 = f__in_reach_overlay_draw(v0, v1, v2);
t_37 = t_38;
}
return t_37;
}
static inline uint8_t f_holds_overlay_draw(S_overlay_draw_Cells * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
uint8_t t_1 = f__inside_overlay_draw(v0, v2, v3);
if ((!t_1)) {
return 0;
}
int32_t t_2 = v0->f0.f6;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v3, t_2, &t_3), 0)) tn_panic(217, 17616076905, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, v2, &t_4), 0)) tn_panic(217, 17616076905, 0, 0);
v4 = t_4;
if ((v1 <= 1)) {
return 1;
}
if ((v1 == 2)) {
uint8_t t_5 = f__can_build(v0, v2, v3, v4);
return t_5;
}
if ((v1 == 3)) {
uint8_t t_6 = f__can_build(v0, v2, v3, v4);
return (!t_6);
}
if ((v1 == 4)) {
uint8_t t_7 = f__in_reach_overlay_draw(v0, v2, v3);
return t_7;
}
if ((v1 == 5)) {
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 17616076910, t_9, t_8->len);
int32_t t_10 = ((tn_u8 *)t_8->p)[t_9];
uint8_t t_11 = ((t_10 & 1) != 0);
if (t_11) {
tn_arr * t_12 = v0->f2;
int32_t t_13 = t_12->len;
uint8_t t_14 = (t_13 <= v4);
if (!t_14) {
tn_arr * t_15 = v0->f2;
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 17616076910, t_16, t_15->len);
int32_t t_17 = ((uint16_t *)t_15->p)[t_16];
t_14 = (t_17 == 0);
}
t_11 = t_14;
}
return t_11;
}
if ((v1 == 6)) {
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 17616076911, t_19, t_18->len);
int32_t t_20 = ((tn_u8 *)t_18->p)[t_19];
return ((t_20 & 2) != 0);
}
if ((v1 == 7)) {
uint8_t t_21 = f__field_overlay_draw(v0, v4);
uint8_t t_22 = t_21;
if (t_22) {
int32_t t_23 = f__sight_overlay_draw(v0, v4);
t_22 = (t_23 >= 1);
}
return t_22;
}
if ((v1 == 8)) {
uint8_t t_24 = f__has_creep(v0, v4);
return t_24;
}
if ((v1 == 9)) {
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 17616076914, t_26, t_25->len);
int32_t t_27 = ((tn_u8 *)t_25->p)[t_26];
return ((t_27 & 32) != 0);
}
if ((v1 == 10)) {
tn_arr * t_28 = v0->f8;
int32_t t_29 = t_28->len;
uint8_t t_30 = (t_29 > v4);
if (t_30) {
tn_arr * t_31 = v0->f8;
int64_t t_32 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 17616076915, t_32, t_31->len);
int32_t t_33 = ((int16_t *)t_31->p)[t_32];
t_30 = (t_33 >= 0);
}
return t_30;
}
int32_t t_34 = f__land_overlay_draw(v0, v4);
v5 = t_34;
int32_t t_35 = f__sight_overlay_draw(v0, v4);
v6 = t_35;
if ((v1 == 11)) {
int32_t t_36 = v0->f0.f4;
uint8_t t_37 = (t_36 != 0);
if (t_37) {
tn_arr * t_38 = v0->f7;
int32_t t_39 = t_38->len;
t_37 = (t_39 > v4);
}
uint8_t t_40 = t_37;
if (t_40) {
int32_t t_41 = v0->f0.f4;
t_40 = (v5 == t_41);
}
uint8_t t_42 = t_40;
if (t_42) {
t_42 = (v6 >= 1);
}
return t_42;
}
if ((v1 == 12)) {
uint8_t t_43 = (v5 != 0);
if (t_43) {
tn_arr * t_44 = v0->f11;
int64_t t_45 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 17616076919, t_45, t_44->len);
int32_t t_46 = ((tn_u8 *)t_44->p)[t_45];
t_43 = ((t_46 & 4) != 0);
}
uint8_t t_47 = t_43;
if (t_47) {
t_47 = (v6 >= 1);
}
return t_47;
}
uint8_t t_48 = (v1 == 13);
if (!t_48) {
t_48 = (v1 == 14);
}
if (t_48) {
uint8_t t_49 = (v5 != 0);
if (t_49) {
t_49 = (v6 >= 1);
}
return t_49;
}
if ((v1 == 15)) {
return (v6 == 2);
}
if ((v1 == 16)) {
return (v6 >= 1);
}
uint8_t t_50;
uint8_t t_51 = (v1 == 17);
switch (t_51) {
case INT64_C(1):
{
t_50 = (v6 == 1);
break;
}
default: {
t_50 = (v6 == 0);
break;
}
}
return t_50;
}
static inline int32_t f__byte_overlay_draw(float v0) {
int32_t t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32((0.0f), v0));
switch (t_2) {
case INT64_C(1):
{
int32_t t_3;
uint8_t t_4 = (v0 < (1.0f));
switch (t_4) {
case INT64_C(1):
{
int32_t t_5 = tn_f2i32(((v0 * (255.0f)) + (0.5f)));
t_3 = t_5;
break;
}
default: {
t_3 = 255;
break;
}
}
t_1 = t_3;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline int32_t f__rgba_overlay_draw(float v0, float v1, float v2, float v3) {
int32_t t_1 = f__byte_overlay_draw(v3);
int32_t t_2 = f__byte_overlay_draw(v2);
int32_t t_3 = f__byte_overlay_draw(v1);
int32_t t_4 = (((int32_t)((uint32_t)t_1 << (24 & 31))) | ((int32_t)((uint32_t)t_2 << (16 & 31)))) | ((int32_t)((uint32_t)t_3 << (8 & 31)));
int32_t t_5 = f__byte_overlay_draw(v0);
return (t_4 | t_5);
}
static inline int32_t f__packed_overlay_draw(S_overlay_look_OverlayTint v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
int32_t t_5 = f__rgba_overlay_draw(t_1, t_2, t_3, t_4);
return t_5;
}
static inline uint8_t f__seen_overlay_draw(int32_t v0) {
return ((v0 & (-16777216)) != 0);
}
static inline int32_t f__weaker(int32_t v0, float v1) {
float v2;
float t_1 = f__within_overlay_draw(v1);
v2 = (((float)((v0 >> (24 & 31)) & 255)) * t_1);
int32_t t_2 = tn_f2i32((v2 + (0.5f)));
return ((v0 & 16777215) | ((int32_t)((uint32_t)t_2 << (24 & 31))));
}
static inline float f__within_overlay_draw(float v0) {
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v0, (0.0f)));
switch (t_2) {
case INT64_C(1):
{
t_1 = (0.0f);
break;
}
default: {
float t_3;
uint8_t t_4 = ((1.0f) < v0);
switch (t_4) {
case INT64_C(1):
{
t_3 = (1.0f);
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
static inline S_overlay_look_OverlayTint f__of_player(S_overlay_draw_Definitions * v0, int32_t v1) {
tn_arr * t_1 = v0->f3;
int32_t t_2;
uint8_t t_3 = (v1 >= 0);
if (t_3) {
t_3 = (v1 < 9);
}
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
t_2 = v1;
break;
}
default: {
t_2 = 0;
break;
}
}
int64_t t_5 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17616076950, t_5, t_1->len);
S_overlay_look_OverlayTint t_6 = ((S_overlay_look_OverlayTint *)t_1->p)[t_5];
return t_6;
}
static inline float f__beat(S_overlay_draw_Definitions * v0, int32_t v1, float v2, float v3) {
float v4;
float v5;
float v6;
float v7;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17616076953, t_2, t_1->len);
float t_3 = ((S_overlay_look_OverlayStyle *)t_1->p)[t_2].f18;
v4 = (t_3 * v2);
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616076954, t_5, t_4->len);
float t_6 = ((S_overlay_look_OverlayStyle *)t_4->p)[t_5].f23;
v5 = t_6;
if ((!((uint8_t)tn_lt_f32((0.0f), v5)))) {
return v4;
}
v6 = ((0.5f) + ((0.5f) * (f_sinf(((v3 * (6.2831855f)) * v5)))));
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 17616076957, t_8, t_7->len);
float t_9 = ((S_overlay_look_OverlayStyle *)t_7->p)[t_8].f24;
v7 = t_9;
return (v4 * (v7 + (((1.0f) - v7) * v6)));
}
static inline S_overlay_look_OverlayTint f__own_colour(tn_arr * v0, int32_t v1, int32_t v2) {
if ((v2 == 0)) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17616076962, t_1, v0->len);
S_overlay_look_OverlayTint t_2 = ((S_overlay_look_OverlayStyle *)v0->p)[t_1].f1;
return t_2;
}
if ((v2 == 1)) {
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17616076963, t_3, v0->len);
S_overlay_look_OverlayTint t_4 = ((S_overlay_look_OverlayStyle *)v0->p)[t_3].f2;
return t_4;
}
if ((v2 == 2)) {
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17616076964, t_5, v0->len);
S_overlay_look_OverlayTint t_6 = ((S_overlay_look_OverlayStyle *)v0->p)[t_5].f3;
return t_6;
}
if ((v2 == 3)) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17616076965, t_7, v0->len);
S_overlay_look_OverlayTint t_8 = ((S_overlay_look_OverlayStyle *)v0->p)[t_7].f4;
return t_8;
}
S_overlay_look_OverlayTint t_9;
uint8_t t_10 = (v2 == 4);
switch (t_10) {
case INT64_C(1):
{
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17616076966, t_11, v0->len);
S_overlay_look_OverlayTint t_12 = ((S_overlay_look_OverlayStyle *)v0->p)[t_11].f5;
t_9 = t_12;
break;
}
default: {
int64_t t_13 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 17616076966, t_13, v0->len);
S_overlay_look_OverlayTint t_14 = ((S_overlay_look_OverlayStyle *)v0->p)[t_13].f6;
t_9 = t_14;
break;
}
}
return t_9;
}
static inline S_overlay_look_OverlayTint f__colour_overlay_draw(S_overlay_draw_Definitions * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, float v5) {
int32_t v6;
S_overlay_look_OverlayTint v7;
S_overlay_look_OverlayTint v8;
int32_t v9;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17616076971, t_2, t_1->len);
int32_t t_3 = ((S_overlay_look_OverlayStyle *)t_1->p)[t_2].f10;
v6 = t_3;
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616076972, t_5, t_4->len);
S_overlay_look_OverlayTint t_6 = ((S_overlay_look_OverlayStyle *)t_4->p)[t_5].f0;
v7 = t_6;
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 17616076973, t_8, t_7->len);
int32_t t_9 = ((S_overlay_look_OverlayStyle *)t_7->p)[t_8].f11;
if ((t_9 != 0)) {
S_overlay_look_OverlayTint t_10 = f__of_player(v0, v3);
v8 = t_10;
float t_11 = v8.f0;
float t_12 = v8.f1;
float t_13 = v8.f2;
float t_14 = v7.f3;
v7 = ((S_overlay_look_OverlayTint){ .f0 = t_11, .f1 = t_12, .f2 = t_13, .f3 = t_14 });
}
if ((v6 != 0)) {
int32_t t_15;
uint8_t t_16 = (v2 == 1);
switch (t_16) {
case INT64_C(1):
{
t_15 = 2;
break;
}
default: {
int32_t t_17;
uint8_t t_18 = (v2 == 2);
switch (t_18) {
case INT64_C(1):
{
t_17 = 3;
break;
}
default: {
int32_t t_19;
uint8_t t_20 = (v2 == 4);
switch (t_20) {
case INT64_C(1):
{
t_19 = 4;
break;
}
default: {
t_19 = 5;
break;
}
}
t_17 = t_19;
break;
}
}
t_15 = t_17;
break;
}
}
v9 = t_15;
if ((((v6 >> (v9 & 31)) & 1) != 0)) {
tn_arr * t_21 = v0->f1;
S_overlay_look_OverlayTint t_22 = f__own_colour(t_21, v1, v9);
v7 = t_22;
}
uint8_t t_23 = (v4 >= 0);
if (t_23) {
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(1, v4, &t_24), 0)) tn_panic(217, 17616076980, 0, 0);
t_23 = (((v6 >> (t_24 & 31)) & 1) != 0);
}
if (t_23) {
tn_arr * t_25 = v0->f1;
S_overlay_look_OverlayTint t_26 = f__own_colour(t_25, v1, (1 - v4));
v7 = t_26;
}
}
float t_27 = v7.f3;
v7.f3 = (t_27 * v5);
return v7;
}
static inline int32_t f__with_overlay_draw(S_overlay_look_OverlayTint v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
int32_t t_5 = f__rgba_overlay_draw(t_1, t_2, t_3, (t_4 * v1));
return t_5;
}
static inline S_vec3 f__v_overlay_draw(float v0, float v1, float v2) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float(v0, v1, v2);
return t_1;
}
static inline float f__ground_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2) {
void * v3;
uint8_t t_1 = v0->f11;
if (t_1) {
void * t_2 = v0->f3;
v3 = t_2;
float t_3;
int32_t t_4 = v0->f1.f6;
uint8_t t_5 = (t_4 != 0);
switch (t_5) {
case INT64_C(1):
{
float t_6 = ((float (*)(void *, float, float))*(void **)v3)(v3, v1, v2);
float t_7 = v0->f9;
t_3 = (t_6 + t_7);
break;
}
default: {
float t_8 = v0->f9;
t_3 = t_8;
break;
}
}
return t_3;
}
float t_9;
uint8_t t_10 = v0->f12;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
float t_12 = v0->f10;
float t_13 = v0->f9;
t_9 = (t_12 + t_13);
break;
}
default: {
float t_14 = v0->f9;
t_9 = t_14;
break;
}
}
return t_9;
}
static inline S_vec3 f__on_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2) {
float t_1 = f__ground_overlay_draw(v0, v1, v2);
S_vec3 t_2 = f__v_overlay_draw(v1, t_1, v2);
return t_2;
}
static inline S_overlay_draw_ShapeCorner f__corner_overlay_draw(S_vec3 v0, int32_t v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_overlay_draw_ShapeCorner){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = (0.0f), .f4 = (0.0f), .f5 = v1 });
}
static void f__room_overlay_draw(S_overlay_draw__Painter * v0, int32_t v1) {
int32_t t_1 = v0->f5;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v1, &t_2), 0)) tn_panic(217, 17616077034, 0, 0);
tn_arr * t_3 = v0->f4;
int32_t t_4 = t_3->len;
if ((t_2 > t_4)) {
f__give_overlay_draw(v0);
}
}
static void f__give_overlay_draw(S_overlay_draw__Painter * v0) {
void * v1;
void * t_1 = v0->f7;
v1 = t_1;
int32_t t_2 = v0->f5;
if ((t_2 > 0)) {
int32_t t_3 = v0->f6;
int32_t t_4 = v0->f5;
((void (*)(void *, int32_t, int32_t))*(void **)v1)(v1, t_3, t_4);
}
v0->f5 = 0;
}
static void f__triangle_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, int32_t v4) {
tn_arr * v5;
int32_t v6;
uint8_t t_1 = f__seen_overlay_draw(v4);
if ((!t_1)) {
return;
}
f__room_overlay_draw(v0, 3);
tn_arr * t_2 = v0->f4;
v5 = t_2;
int32_t t_3 = v0->f5;
v6 = t_3;
int64_t t_4 = (int64_t)v6;
S_overlay_draw_ShapeCorner t_5 = f__corner_overlay_draw(v1, v4);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v5->len, 0)) tn_panic(1, 17616077048, t_4, v5->len);
((S_overlay_draw_ShapeCorner *)v5->p)[t_4] = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_6), 0)) tn_panic(217, 17616077049, 0, 0);
int64_t t_7 = (int64_t)t_6;
S_overlay_draw_ShapeCorner t_8 = f__corner_overlay_draw(v2, v4);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v5->len, 0)) tn_panic(1, 17616077049, t_7, v5->len);
((S_overlay_draw_ShapeCorner *)v5->p)[t_7] = t_8;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_9), 0)) tn_panic(217, 17616077050, 0, 0);
int64_t t_10 = (int64_t)t_9;
S_overlay_draw_ShapeCorner t_11 = f__corner_overlay_draw(v3, v4);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v5->len, 0)) tn_panic(1, 17616077050, t_10, v5->len);
((S_overlay_draw_ShapeCorner *)v5->p)[t_10] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_12), 0)) tn_panic(217, 17616077051, 0, 0);
v0->f5 = t_12;
}
static inline S_vec3 f__cross_overlay_draw(S_vec3 v0, S_vec3 v1) {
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
S_vec3 t_13 = f__v_overlay_draw(((t_1 * t_2) - (t_3 * t_4)), ((t_5 * t_6) - (t_7 * t_8)), ((t_9 * t_10) - (t_11 * t_12)));
return t_13;
}
static inline S_vec3 f__sized_overlay_draw(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
S_vec3 t_4 = f__v_overlay_draw((t_1 * v1), (t_2 * v1), (t_3 * v1));
return t_4;
}
static inline float f__length_overlay_draw(S_vec3 v0) {
float t_1 = v0.f0;
float t_2 = v0.f0;
float t_3 = v0.f1;
float t_4 = v0.f1;
float t_5 = v0.f2;
float t_6 = v0.f2;
float t_7 = sqrtf((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)));
return t_7;
}
static inline S_vec3 f__unit_overlay_draw(S_vec3 v0) {
float v1;
float t_1 = f__length_overlay_draw(v0);
v1 = t_1;
S_vec3 t_2;
uint8_t t_3 = (v1 > (1e-8f));
switch (t_3) {
case INT64_C(1):
{
S_vec3 t_4 = f__sized_overlay_draw(v0, ((1.0f) / v1));
t_2 = t_4;
break;
}
default: {
S_vec3 t_5 = f__v_overlay_draw((0.0f), (1.0f), (0.0f));
t_2 = t_5;
break;
}
}
return t_2;
}
static inline S_vec3 f__between_overlay_draw(S_vec3 v0, S_vec3 v1, float v2) {
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
S_vec3 t_2 = f__sized_overlay_draw(t_1, v2);
S_vec3 t_3 = f_shader_add_vec3_vec3(v0, t_2);
return t_3;
}
static void f__line_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3) {
float v4;
tn_arr * v5;
int32_t v6;
S_vec3 v7;
float v8;
float v9;
float v10;
float t_1 = v0->f14;
v4 = t_1;
if ((v4 <= (0.0f))) {
int32_t t_2 = v0->f1.f5;
uint8_t t_3 = (t_2 != 0);
if (!t_3) {
uint8_t t_4 = v0->f15;
t_3 = (!t_4);
}
if (t_3) {
f__room_overlay_draw(v0, 3);
tn_arr * t_5 = v0->f4;
v5 = t_5;
int32_t t_6 = v0->f5;
v6 = t_6;
int64_t t_7 = (int64_t)v6;
S_overlay_draw_ShapeCorner t_8 = f__corner_overlay_draw(v1, v3);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v5->len, 0)) tn_panic(1, 17616077074, t_7, v5->len);
((S_overlay_draw_ShapeCorner *)v5->p)[t_7] = t_8;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_9), 0)) tn_panic(217, 17616077075, 0, 0);
int64_t t_10 = (int64_t)t_9;
S_overlay_draw_ShapeCorner t_11 = f__corner_overlay_draw(v2, v3);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v5->len, 0)) tn_panic(1, 17616077075, t_10, v5->len);
((S_overlay_draw_ShapeCorner *)v5->p)[t_10] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_12), 0)) tn_panic(217, 17616077076, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v5->len, 0)) tn_panic(1, 17616077076, t_13, v5->len);
((S_overlay_draw_ShapeCorner *)v5->p)[t_13] = ((S_overlay_draw_ShapeCorner){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = (-1.0f), .f4 = (0.0f), .f5 = v3 });
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_14), 0)) tn_panic(217, 17616077077, 0, 0);
v0->f5 = t_14;
return;
}
v4 = (0.035f);
}
S_vec3 t_15 = f__v_overlay_draw((0.0f), (0.0f), (0.0f));
v7 = t_15;
uint8_t t_16 = v0->f13;
if (t_16) {
S_vec3 t_17 = f_shader_sub_vec3_vec3(v2, v1);
S_vec3 t_18 = v0->f1.f0;
S_vec3 t_19 = v0->f1.f1;
S_vec3 t_20 = f__cross_overlay_draw(t_18, t_19);
S_vec3 t_21 = f__cross_overlay_draw(t_17, t_20);
S_vec3 t_22 = f__unit_overlay_draw(t_21);
v7 = t_22;
} else {
float t_23 = v2.f0;
float t_24 = v1.f0;
v8 = (t_23 - t_24);
float t_25 = v2.f2;
float t_26 = v1.f2;
v9 = (t_25 - t_26);
float t_27 = sqrtf(((v8 * v8) + (v9 * v9)));
v10 = t_27;
if ((v10 < (1e-5f))) {
return;
}
S_vec3 t_28 = f__v_overlay_draw(((- v9) / v10), (0.0f), (v8 / v10));
v7 = t_28;
}
S_vec3 t_29 = f__sized_overlay_draw(v7, (v4 * (0.5f)));
v7 = t_29;
S_vec3 t_30 = f_shader_sub_vec3_vec3(v1, v7);
S_vec3 t_31 = f_shader_add_vec3_vec3(v1, v7);
S_vec3 t_32 = f_shader_add_vec3_vec3(v2, v7);
f__triangle_overlay_draw(v0, t_30, t_31, t_32, v3);
S_vec3 t_33 = f_shader_sub_vec3_vec3(v1, v7);
S_vec3 t_34 = f_shader_add_vec3_vec3(v2, v7);
S_vec3 t_35 = f_shader_sub_vec3_vec3(v2, v7);
f__triangle_overlay_draw(v0, t_33, t_34, t_35, v3);
}
static inline int32_t f__up_overlay_draw(float v0, int32_t v1, int32_t v2) {
int32_t t_1;
uint8_t t_2 = (v0 <= ((float)v1));
switch (t_2) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 >= ((float)v2));
switch (t_4) {
case INT64_C(1):
{
t_3 = v2;
break;
}
default: {
int32_t t_5 = f__ceil_overlay_draw(v0);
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
static inline int32_t f__ceil_overlay_draw(float v0) {
int32_t v1;
int32_t t_1 = tn_f2i32(v0);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = ((uint8_t)tn_lt_f32(((float)v1), v0));
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 17616077099, 0, 0);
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
static inline int32_t f__floor_overlay_draw(float v0) {
int32_t v1;
int32_t t_1 = tn_f2i32(v0);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = ((uint8_t)tn_lt_f32(v0, ((float)v1)));
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_4), 0)) tn_panic(217, 17616077104, 0, 0);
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
static void f__stretch_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3, uint8_t v4) {
S_vec3 v5;
float v6;
int32_t v7;
S_vec3 v8;
int32_t v9;
S_vec3 v10;
S_vec3 v11;
int32_t v12;
float v13;
float v14;
S_vec3 v15;
S_vec3 v16;
float v17;
float v18;
float v19;
float v20;
float v21;
uint8_t t_1 = f__seen_overlay_draw(v3);
if ((!t_1)) {
return;
}
S_vec3 t_2 = f_shader_sub_vec3_vec3(v2, v1);
v5 = t_2;
float t_3;
uint8_t t_4 = v4;
switch (t_4) {
case INT64_C(1):
{
float t_5 = v5.f0;
float t_6 = v5.f0;
float t_7 = v5.f2;
float t_8 = v5.f2;
float t_9 = sqrtf(((t_5 * t_6) + (t_7 * t_8)));
t_3 = t_9;
break;
}
default: {
float t_10 = f__length_overlay_draw(v5);
t_3 = t_10;
break;
}
}
v6 = t_3;
if ((v6 < (1e-6f))) {
return;
}
int32_t t_11;
uint8_t t_12 = v4;
if (t_12) {
uint8_t t_13 = v0->f11;
t_12 = t_13;
}
uint8_t t_14 = t_12;
switch (t_14) {
case INT64_C(1):
{
int32_t t_15 = f__up_overlay_draw((v6 / (0.5f)), 1, 256);
t_11 = t_15;
break;
}
default: {
t_11 = 1;
break;
}
}
v7 = t_11;
float t_16 = v0->f18;
if ((t_16 <= (0.0f))) {
S_vec3 t_17;
uint8_t t_18 = v4;
switch (t_18) {
case INT64_C(1):
{
float t_19 = v1.f0;
float t_20 = v1.f2;
S_vec3 t_21 = f__on_overlay_draw(v0, t_19, t_20);
t_17 = t_21;
break;
}
default: {
t_17 = v1;
break;
}
}
v8 = t_17;
int32_t t_22 = v7;
{
for (v9 = 0; v9 < t_22; v9++) { 
S_vec3 t_23 = f__between_overlay_draw(v1, v2, (((float)(v9 + 1)) / ((float)v7)));
v10 = t_23;
S_vec3 t_24;
uint8_t t_25 = v4;
switch (t_25) {
case INT64_C(1):
{
float t_26 = v10.f0;
float t_27 = v10.f2;
S_vec3 t_28 = f__on_overlay_draw(v0, t_26, t_27);
t_24 = t_28;
break;
}
default: {
t_24 = v10;
break;
}
}
v11 = t_24;
f__line_overlay_draw(v0, v8, v11, v3);
v8 = v11;
}

}

return;
}
int32_t t_29 = v7;
{
for (v12 = 0; v12 < t_29; v12++) { 
v13 = (((float)v12) / ((float)v7));
v14 = (((float)(v12 + 1)) / ((float)v7));
S_vec3 t_30 = f__between_overlay_draw(v1, v2, v13);
v15 = t_30;
S_vec3 t_31 = f__between_overlay_draw(v1, v2, v14);
v16 = t_31;
v17 = (v6 * (v14 - v13));
v18 = (0.0f);
for (;;) { 
if (!((uint8_t)tn_lt_f32(v18, v17))) break;
float t_32 = v0->f20;
float t_33 = v0->f18;
float t_34 = f_fmodf_overlay_draw((t_32 + v18), t_33);
v19 = t_34;
float t_35;
float t_36 = v0->f17;
uint8_t t_37 = ((uint8_t)tn_lt_f32(v19, t_36));
switch (t_37) {
case INT64_C(1):
{
float t_38 = v0->f17;
t_35 = (t_38 - v19);
break;
}
default: {
float t_39 = v0->f18;
t_35 = (t_39 - v19);
break;
}
}
v20 = t_35;
float t_40 = tn_min_f32(v20, (v17 - v18));
v21 = t_40;
float t_41 = v0->f17;
if (((uint8_t)tn_lt_f32(v19, t_41))) {
S_vec3 t_42 = f__between_overlay_draw(v15, v16, (v18 / v17));
S_vec3 t_43 = f__between_overlay_draw(v15, v16, ((v18 + v21) / v17));
f__piece_overlay_draw(v0, t_42, t_43, v3, v4);
}
float t_44 = tn_max_f32(v21, (0.0001f));
v18 = (v18 + t_44);
}


float t_45 = v0->f20;
v0->f20 = (t_45 + v17);
}

}

}
static void f__piece_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3, uint8_t v4) {
if (v4) {
float t_1 = v1.f0;
float t_2 = v1.f2;
S_vec3 t_3 = f__on_overlay_draw(v0, t_1, t_2);
float t_4 = v2.f0;
float t_5 = v2.f2;
S_vec3 t_6 = f__on_overlay_draw(v0, t_4, t_5);
f__line_overlay_draw(v0, t_3, t_6, v3);
} else {
f__line_overlay_draw(v0, v1, v2, v3);
}
}
static void f__edge_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2, float v3, float v4, int32_t v5) {
float t_1 = v0->f19;
v0->f20 = t_1;
S_vec3 t_2 = f__v_overlay_draw(v1, (0.0f), v2);
S_vec3 t_3 = f__v_overlay_draw(v3, (0.0f), v4);
f__stretch_overlay_draw(v0, t_2, t_3, v5, 1);
}
static inline S_vec3 f__ring_point(S_overlay_draw__Painter * v0, tn_arr * v1, S_vec3 v2, int32_t v3, float v4) {
S_vec3 v5;
int64_t t_1 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 17616077153, t_1, v1->len);
S_vec3 t_2 = ((S_vec3 *)v1->p)[t_1];
v5 = t_2;
uint8_t t_3 = v0->f13;
if (t_3) {
S_vec3 t_4 = f_shader_sub_vec3_vec3(v5, v2);
S_vec3 t_5 = f__sized_overlay_draw(t_4, v4);
S_vec3 t_6 = f_shader_add_vec3_vec3(v2, t_5);
return t_6;
}
float t_7 = v2.f0;
float t_8 = v5.f0;
float t_9 = v2.f0;
float t_10 = v2.f2;
float t_11 = v5.f2;
float t_12 = v2.f2;
S_vec3 t_13 = f__on_overlay_draw(v0, (t_7 + ((t_8 - t_9) * v4)), (t_10 + ((t_11 - t_12) * v4)));
return t_13;
}
static void f__ring_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, int32_t v3, int32_t v4) {
int32_t v5;
float v6;
S_vec3 v7;
tn_arr * v8;
int32_t v9;
float v10;
float v11;
float v12;
int32_t v13;
int32_t v14;
float v15;
float v16;
S_vec3 v17;
S_vec3 v18;
int32_t v19;
S_vec3 v20;
S_vec3 v21;
int32_t v22;
if ((!((uint8_t)tn_lt_f32((0.0f), v2)))) {
return;
}
S_overlay_draw_Definitions * t_1 = v0->f0;
tn_arr * t_2 = t_1->f1;
int32_t t_3 = v0->f8;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077160, t_4, t_2->len);
int32_t t_5 = ((S_overlay_look_OverlayStyle *)t_2->p)[t_4].f36;
v5 = t_5;
S_overlay_draw_Definitions * t_6 = v0->f0;
tn_arr * t_7 = t_6->f0;
int32_t t_8 = v0->f8;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 17616077161, t_9, t_7->len);
int32_t t_10 = ((S_overlay_look_OverlayRow *)t_7->p)[t_9].f1;
uint8_t t_11 = (t_10 == 0);
if (t_11) {
int32_t t_12 = v0->f1.f3;
t_11 = (t_12 != 0);
}
if (t_11) {
int32_t t_13 = (v5 / 2);
int32_t t_14 = t_13 > 12 ? t_13 : 12;
v5 = t_14;
}
float t_15 = v0->f1.f2;
S_overlay_draw_Definitions * t_16 = v0->f0;
tn_arr * t_17 = t_16->f1;
int32_t t_18 = v0->f8;
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 17616077162, t_19, t_17->len);
float t_20 = ((S_overlay_look_OverlayStyle *)t_17->p)[t_19].f25;
v6 = (t_15 * t_20);
S_vec3 t_21;
uint8_t t_22 = v0->f13;
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
float t_24 = v1.f0.f0;
float t_25 = v0->f10;
float t_26 = v0->f9;
float t_27 = v1.f0.f2;
S_vec3 t_28 = f__v_overlay_draw(t_24, (t_25 + t_26), t_27);
t_21 = t_28;
break;
}
default: {
S_vec3 t_29 = v1.f0;
t_21 = t_29;
break;
}
}
v7 = t_21;
tn_arr * t_30 = v0->f16;
v8 = t_30;
for (;;) { 
int32_t t_31 = v8->len;
if (!(t_31 <= v5)) break;
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, sizeof(S_vec3));
((S_vec3 *)v8->p)[v8->len++] = v7;
}


int32_t t_32 = (v5 + 1);
int64_t l_33 = v8->len; void *d_33 = v8->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_32, l_33), 1, 1.0)) {
for (v9 = 0; v9 < t_32; v9++) { 
v10 = (((((2.0f) * (3.1415927f)) * ((float)v9)) / ((float)v5)) + v6);
v11 = (f_cos2f(v10));
v12 = (f_sin2f(v10));
int64_t t_34 = (int64_t)v9;
S_vec3 t_35;
uint8_t t_36 = v0->f13;
uint8_t t_37 = t_36;
switch (t_37) {
case INT64_C(1):
{
S_vec3 t_38 = v0->f1.f0;
S_vec3 t_39 = f__sized_overlay_draw(t_38, (v11 * v2));
S_vec3 t_40 = f_shader_add_vec3_vec3(v7, t_39);
S_vec3 t_41 = v0->f1.f1;
S_vec3 t_42 = f__sized_overlay_draw(t_41, (v12 * v2));
S_vec3 t_43 = f_shader_add_vec3_vec3(t_40, t_42);
t_35 = t_43;
break;
}
default: {
float t_44 = v7.f0;
float t_45 = v7.f2;
S_vec3 t_46 = f__v_overlay_draw((t_44 + (v11 * v2)), (0.0f), (t_45 + (v12 * v2)));
t_35 = t_46;
break;
}
}
((S_vec3 *)d_33)[t_34] = t_35;
}
} else {
for (v9 = 0; v9 < t_32; v9++) { 
v10 = (((((2.0f) * (3.1415927f)) * ((float)v9)) / ((float)v5)) + v6);
v11 = (f_cos2f(v10));
v12 = (f_sin2f(v10));
int64_t t_47 = (int64_t)v9;
S_vec3 t_48;
uint8_t t_49 = v0->f13;
uint8_t t_50 = t_49;
switch (t_50) {
case INT64_C(1):
{
S_vec3 t_51 = v0->f1.f0;
S_vec3 t_52 = f__sized_overlay_draw(t_51, (v11 * v2));
S_vec3 t_53 = f_shader_add_vec3_vec3(v7, t_52);
S_vec3 t_54 = v0->f1.f1;
S_vec3 t_55 = f__sized_overlay_draw(t_54, (v12 * v2));
S_vec3 t_56 = f_shader_add_vec3_vec3(t_53, t_55);
t_48 = t_56;
break;
}
default: {
float t_57 = v7.f0;
float t_58 = v7.f2;
S_vec3 t_59 = f__v_overlay_draw((t_57 + (v11 * v2)), (0.0f), (t_58 + (v12 * v2)));
t_48 = t_59;
break;
}
}
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_33, 0)) tn_panic(1, 17616077171, t_47, l_33);
((S_vec3 *)d_33)[t_47] = t_48;
}

}

uint8_t t_60 = f__seen_overlay_draw(v4);
if (t_60) {
int32_t t_61;
uint8_t t_62 = v0->f13;
uint8_t t_63 = t_62;
if (!t_63) {
uint8_t t_64 = v0->f11;
t_63 = (!t_64);
}
uint8_t t_65 = t_63;
switch (t_65) {
case INT64_C(1):
{
t_61 = 1;
break;
}
default: {
int32_t t_66 = f__up_overlay_draw((v2 / (1.5f)), 1, 8);
t_61 = t_66;
break;
}
}
v13 = t_61;
int32_t t_67 = v13;
{
for (v14 = 0; v14 < t_67; v14++) { 
v15 = (((float)v14) / ((float)v13));
v16 = (((float)(v14 + 1)) / ((float)v13));
S_vec3 t_68 = f__ring_point(v0, v8, v7, 0, v15);
v17 = t_68;
S_vec3 t_69 = f__ring_point(v0, v8, v7, 0, v16);
v18 = t_69;
int32_t t_70 = v5;
{
for (v19 = 0; v19 < t_70; v19++) { 
S_vec3 t_71;
uint8_t t_72 = (v14 == 0);
switch (t_72) {
case INT64_C(1):
{
t_71 = v17;
break;
}
default: {
S_vec3 t_73 = f__ring_point(v0, v8, v7, (v19 + 1), v15);
t_71 = t_73;
break;
}
}
v20 = t_71;
S_vec3 t_74 = f__ring_point(v0, v8, v7, (v19 + 1), v16);
v21 = t_74;
f__triangle_overlay_draw(v0, v17, v18, v21, v4);
if ((v14 > 0)) {
f__triangle_overlay_draw(v0, v17, v21, v20, v4);
}
v17 = v20;
v18 = v21;
}

}

}

}

}
uint8_t t_75 = f__seen_overlay_draw(v3);
if ((!t_75)) {
return;
}
float t_76 = v0->f19;
v0->f20 = t_76;
int32_t t_77 = v5;
{
for (v22 = 0; v22 < t_77; v22++) { 
int64_t t_78 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v8->len, 0)) tn_panic(1, 17616077192, t_78, v8->len);
S_vec3 t_79 = ((S_vec3 *)v8->p)[t_78];
int64_t t_80 = ((int64_t)v22 + (int64_t)1);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v8->len, 0)) tn_panic(1, 17616077192, t_80, v8->len);
S_vec3 t_81 = ((S_vec3 *)v8->p)[t_80];
uint8_t t_82 = v0->f13;
f__stretch_overlay_draw(v0, t_79, t_81, v3, (!t_82));
}

}

}
static void f__rect_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, float v3, float v4, float v5, int32_t v6, int32_t v7) {
S_vec3 v8;
S_vec3 v9;
S_vec3 v10;
tn_arr * v11;
int32_t v12;
float v13;
int32_t v14;
int32_t v15;
int32_t v16;
float v17;
float v18;
S_vec3 v19;
S_vec3 v20;
int32_t v21;
float v22;
S_vec3 v23;
S_vec3 v24;
uint8_t t_1 = v0->f13;
if (t_1) {
float t_2 = v1.f0.f0;
float t_3 = v0->f10;
float t_4 = v0->f9;
float t_5 = v1.f0.f2;
S_vec3 t_6 = f__v_overlay_draw(t_2, (t_3 + t_4), t_5);
v8 = t_6;
S_vec3 t_7 = v0->f1.f0;
S_vec3 t_8 = f__sized_overlay_draw(t_7, ((v4 - v2) * (0.5f)));
v9 = t_8;
S_vec3 t_9 = v0->f1.f1;
S_vec3 t_10 = f__sized_overlay_draw(t_9, ((v5 - v3) * (0.5f)));
v10 = t_10;
S_vec3 t_11 = f_shader_sub_vec3_vec3(v8, v9);
S_vec3 t_12 = f_shader_sub_vec3_vec3(t_11, v10);
S_vec3 t_13 = f_shader_add_vec3_vec3(v8, v9);
S_vec3 t_14 = f_shader_sub_vec3_vec3(t_13, v10);
S_vec3 t_15 = f_shader_add_vec3_vec3(v8, v9);
S_vec3 t_16 = f_shader_add_vec3_vec3(t_15, v10);
S_vec3 t_17 = f_shader_sub_vec3_vec3(v8, v9);
S_vec3 t_18 = f_shader_add_vec3_vec3(t_17, v10);
tn_arr * t_19 = tn_arr_new(4, sizeof(S_vec3), 17616077200);
((S_vec3 *)t_19->p)[0] = t_12;
((S_vec3 *)t_19->p)[1] = t_14;
((S_vec3 *)t_19->p)[2] = t_16;
((S_vec3 *)t_19->p)[3] = t_18;
v11 = t_19;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077201, t_20, v11->len);
S_vec3 t_21 = ((S_vec3 *)v11->p)[t_20];
int64_t t_22 = (int64_t)1;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077201, t_22, v11->len);
S_vec3 t_23 = ((S_vec3 *)v11->p)[t_22];
int64_t t_24 = (int64_t)2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077201, t_24, v11->len);
S_vec3 t_25 = ((S_vec3 *)v11->p)[t_24];
f__triangle_overlay_draw(v0, t_21, t_23, t_25, v7);
int64_t t_26 = (int64_t)0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077202, t_26, v11->len);
S_vec3 t_27 = ((S_vec3 *)v11->p)[t_26];
int64_t t_28 = (int64_t)2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077202, t_28, v11->len);
S_vec3 t_29 = ((S_vec3 *)v11->p)[t_28];
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077202, t_30, v11->len);
S_vec3 t_31 = ((S_vec3 *)v11->p)[t_30];
f__triangle_overlay_draw(v0, t_27, t_29, t_31, v7);
float t_32 = v0->f19;
v0->f20 = t_32;
{
for (v12 = 0; v12 < 4; v12++) { 
int64_t t_33 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077204, t_33, v11->len);
S_vec3 t_34 = ((S_vec3 *)v11->p)[t_33];
int64_t t_35 = (int64_t)((v12 + 1) & 3);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v11->len, 0)) tn_panic(1, 17616077204, t_35, v11->len);
S_vec3 t_36 = ((S_vec3 *)v11->p)[t_35];
f__stretch_overlay_draw(v0, t_34, t_36, v6, 0);
}

}

return;
}
uint8_t t_37 = f__seen_overlay_draw(v7);
if (t_37) {
uint8_t t_38 = v0->f11;
if ((!t_38)) {
float t_39 = f__ground_overlay_draw(v0, v2, v3);
v13 = t_39;
S_vec3 t_40 = f__v_overlay_draw(v2, v13, v3);
S_vec3 t_41 = f__v_overlay_draw(v2, v13, v5);
S_vec3 t_42 = f__v_overlay_draw(v4, v13, v5);
f__triangle_overlay_draw(v0, t_40, t_41, t_42, v7);
S_vec3 t_43 = f__v_overlay_draw(v2, v13, v3);
S_vec3 t_44 = f__v_overlay_draw(v4, v13, v5);
S_vec3 t_45 = f__v_overlay_draw(v4, v13, v3);
f__triangle_overlay_draw(v0, t_43, t_44, t_45, v7);
} else {
int32_t t_46 = f__up_overlay_draw((v4 - v2), 1, 64);
v14 = t_46;
int32_t t_47 = f__up_overlay_draw((v5 - v3), 1, 64);
v15 = t_47;
int32_t t_48 = v15;
{
for (v16 = 0; v16 < t_48; v16++) { 
v17 = (v3 + (((v5 - v3) * ((float)v16)) / ((float)v15)));
v18 = (v3 + (((v5 - v3) * ((float)(v16 + 1))) / ((float)v15)));
S_vec3 t_49 = f__on_overlay_draw(v0, v2, v17);
v19 = t_49;
S_vec3 t_50 = f__on_overlay_draw(v0, v2, v18);
v20 = t_50;
int32_t t_51 = v14;
{
for (v21 = 0; v21 < t_51; v21++) { 
v22 = (v2 + (((v4 - v2) * ((float)(v21 + 1))) / ((float)v14)));
S_vec3 t_52 = f__on_overlay_draw(v0, v22, v17);
v23 = t_52;
S_vec3 t_53 = f__on_overlay_draw(v0, v22, v18);
v24 = t_53;
f__four_overlay_draw(v0, v19, v20, v24, v23, v7);
v19 = v23;
v20 = v24;
}

}

}

}

}
}
uint8_t t_54 = f__seen_overlay_draw(v6);
if ((!t_54)) {
return;
}
float t_55 = v0->f19;
v0->f20 = t_55;
S_vec3 t_56 = f__v_overlay_draw(v2, (0.0f), v3);
S_vec3 t_57 = f__v_overlay_draw(v4, (0.0f), v3);
f__stretch_overlay_draw(v0, t_56, t_57, v6, 1);
S_vec3 t_58 = f__v_overlay_draw(v4, (0.0f), v3);
S_vec3 t_59 = f__v_overlay_draw(v4, (0.0f), v5);
f__stretch_overlay_draw(v0, t_58, t_59, v6, 1);
S_vec3 t_60 = f__v_overlay_draw(v4, (0.0f), v5);
S_vec3 t_61 = f__v_overlay_draw(v2, (0.0f), v5);
f__stretch_overlay_draw(v0, t_60, t_61, v6, 1);
S_vec3 t_62 = f__v_overlay_draw(v2, (0.0f), v5);
S_vec3 t_63 = f__v_overlay_draw(v2, (0.0f), v3);
f__stretch_overlay_draw(v0, t_62, t_63, v6, 1);
}
static void f__four_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_vec3 v4, int32_t v5) {
f__triangle_overlay_draw(v0, v1, v2, v3, v5);
f__triangle_overlay_draw(v0, v1, v3, v4, v5);
}
static void f__quad_overlay_draw(S_overlay_draw__Painter * v0, float v1, float v2, float v3, float v4, int32_t v5) {
S_vec3 t_1 = f__on_overlay_draw(v0, v1, v2);
S_vec3 t_2 = f__on_overlay_draw(v0, v1, v4);
S_vec3 t_3 = f__on_overlay_draw(v0, v3, v4);
S_vec3 t_4 = f__on_overlay_draw(v0, v3, v2);
f__four_overlay_draw(v0, t_1, t_2, t_3, t_4, v5);
}
static inline float f__far_overlay_draw(S_overlay_draw__Foot v0, int32_t v1, int32_t v2) {
float v3;
float v4;
float v5;
float v6;
v3 = (((float)v1) + (0.5f));
v4 = (((float)v2) + (0.5f));
int32_t t_1 = v0.f0;
int32_t t_2 = v0.f0;
int32_t t_3 = v0.f2;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_2, t_3, &t_4), 0)) tn_panic(217, 17616077258, 0, 0);
float t_5 = tn_max_f32((((float)t_1) - v3), (v3 - ((float)t_4)));
float t_6 = tn_max_f32((0.0f), t_5);
v5 = t_6;
int32_t t_7 = v0.f1;
int32_t t_8 = v0.f1;
int32_t t_9 = v0.f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_8, t_9, &t_10), 0)) tn_panic(217, 17616077259, 0, 0);
float t_11 = tn_max_f32((((float)t_7) - v4), (v4 - ((float)t_10)));
float t_12 = tn_max_f32((0.0f), t_11);
v6 = t_12;
float t_13;
uint8_t t_14 = v0.f6;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
float t_16 = tn_max_f32(v5, v6);
t_13 = t_16;
break;
}
default: {
float t_17 = sqrtf(((v5 * v5) + (v6 * v6)));
t_13 = t_17;
break;
}
}
return t_13;
}
static inline uint8_t f__under_overlay_draw(S_overlay_draw__Foot v0, int32_t v1, int32_t v2) {
int32_t t_1 = v0.f0;
uint8_t t_2 = (v1 >= t_1);
if (t_2) {
int32_t t_3 = v0.f0;
int32_t t_4 = v0.f2;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_3, t_4, &t_5), 0)) tn_panic(217, 17616077263, 0, 0);
t_2 = (v1 < t_5);
}
uint8_t t_6 = t_2;
if (t_6) {
int32_t t_7 = v0.f1;
t_6 = (v2 >= t_7);
}
uint8_t t_8 = t_6;
if (t_8) {
int32_t t_9 = v0.f1;
int32_t t_10 = v0.f3;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 17616077263, 0, 0);
t_8 = (v2 < t_11);
}
return t_8;
}
static inline uint8_t f__near_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw__Foot v1, int32_t v2, int32_t v3) {
int32_t t_1 = v1.f0;
int32_t t_2 = v1.f4;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 17616077266, 0, 0);
uint8_t t_4 = (v2 < t_3);
if (!t_4) {
int32_t t_5 = v1.f1;
int32_t t_6 = v1.f4;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 17616077266, 0, 0);
t_4 = (v3 < t_7);
}
uint8_t t_8 = t_4;
if (!t_8) {
int32_t t_9 = v1.f0;
int32_t t_10 = v1.f2;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 17616077266, 0, 0);
int32_t t_12 = v1.f4;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_11, t_12, &t_13), 0)) tn_panic(217, 17616077266, 0, 0);
t_8 = (v2 >= t_13);
}
uint8_t t_14 = t_8;
if (!t_14) {
int32_t t_15 = v1.f1;
int32_t t_16 = v1.f3;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_15, t_16, &t_17), 0)) tn_panic(217, 17616077266, 0, 0);
int32_t t_18 = v1.f4;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_17, t_18, &t_19), 0)) tn_panic(217, 17616077266, 0, 0);
t_14 = (v3 >= t_19);
}
uint8_t t_20 = t_14;
if (!t_20) {
S_overlay_draw_Cells * t_21 = v0->f2;
uint8_t t_22 = f__inside_overlay_draw(t_21, v2, v3);
t_20 = (!t_22);
}
if (t_20) {
return 0;
}
float t_23 = f__far_overlay_draw(v1, v2, v3);
float t_24 = v1.f5;
float t_25;
uint8_t t_26 = v1.f6;
uint8_t t_27 = t_26;
switch (t_27) {
case INT64_C(1):
{
t_25 = (0.0f);
break;
}
default: {
t_25 = (0.5f);
break;
}
}
uint8_t t_28 = (t_23 <= ((t_24 + t_25) - (0.0001f)));
if (!t_28) {
uint8_t t_29 = f__under_overlay_draw(v1, v2, v3);
t_28 = t_29;
}
return t_28;
}
static inline int32_t f__round_overlay_draw(float v0) {
int32_t t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v0, (0.0f)));
switch (t_2) {
case INT64_C(1):
{
int32_t t_3 = tn_f2i32(((0.5f) - v0));
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(0, t_3, &t_4), 0)) tn_panic(217, 17616077270, 0, 0);
t_1 = t_4;
break;
}
default: {
int32_t t_5 = tn_f2i32((v0 + (0.5f)));
t_1 = t_5;
break;
}
}
return t_1;
}
static inline int32_t f__most_overlay_draw(S_overlay_draw__Painter * v0) {
int32_t t_1;
S_overlay_draw_Definitions * t_2 = v0->f0;
tn_arr * t_3 = t_2->f0;
int32_t t_4 = v0->f8;
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 17616077272, t_5, t_3->len);
int32_t t_6 = ((S_overlay_look_OverlayRow *)t_3->p)[t_5].f1;
uint8_t t_7 = (t_6 != 0);
switch (t_7) {
case INT64_C(1):
{
t_1 = 2147483647;
break;
}
default: {
int32_t t_8 = v0->f1.f4;
t_1 = t_8;
break;
}
}
return t_1;
}
static void f__grid_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, float v3) {
S_overlay_look_OverlayRow v4;
int32_t v5;
int32_t v6;
int32_t v7;
float v8;
S_overlay_draw__Foot v9;
int32_t v10;
uint8_t v11;
uint8_t v12;
int32_t v13;
float v14;
tn_arr * v15;
int32_t v16;
int32_t v17;
int32_t v18;
float v19;
float v20;
int32_t v21;
float v22;
float v23;
S_overlay_look_OverlayTint v24;
int32_t v25;
S_overlay_draw_Definitions * t_1 = v0->f0;
tn_arr * t_2 = t_1->f0;
int32_t t_3 = v0->f8;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077277, t_4, t_2->len);
S_overlay_look_OverlayRow t_5 = ((S_overlay_look_OverlayRow *)t_2->p)[t_4];
v4 = t_5;
float t_6 = v4.f20;
int32_t t_7 = f__round_overlay_draw(t_6);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(2, t_7, &t_8), 0)) tn_panic(217, 17616077278, 0, 0);
v5 = t_8;
int32_t t_9;
int32_t t_10 = v1.f21;
uint8_t t_11 = (t_10 != 0);
switch (t_11) {
case INT64_C(1):
{
int32_t t_12 = v1.f22;
t_9 = t_12;
break;
}
default: {
t_9 = 1;
break;
}
}
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_9, v5, &t_13), 0)) tn_panic(217, 17616077279, 0, 0);
v6 = t_13;
int32_t t_14;
int32_t t_15 = v1.f21;
uint8_t t_16 = (t_15 != 0);
switch (t_16) {
case INT64_C(1):
{
int32_t t_17 = v1.f23;
t_14 = t_17;
break;
}
default: {
t_14 = 1;
break;
}
}
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_14, v5, &t_18), 0)) tn_panic(217, 17616077280, 0, 0);
v7 = t_18;
float t_19 = tn_max_f32((0.0f), v2);
v8 = t_19;
float t_20 = v1.f0.f0;
int32_t t_21 = f__floor_overlay_draw(((t_20 - (((float)v6) * (0.5f))) + (0.01f)));
float t_22 = v1.f0.f2;
int32_t t_23 = f__floor_overlay_draw(((t_22 - (((float)v7) * (0.5f))) + (0.01f)));
int32_t t_24 = f__ceil_overlay_draw(v8);
int32_t t_25 = v4.f21;
v9 = ((S_overlay_draw__Foot){ .f0 = t_21, .f1 = t_23, .f2 = v6, .f3 = v7, .f4 = t_24, .f5 = v8, .f6 = (t_25 != 0) });
S_overlay_draw_Definitions * t_26 = v0->f0;
tn_arr * t_27 = t_26->f1;
int32_t t_28 = v0->f8;
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_27->len, 0)) tn_panic(1, 17616077283, t_29, t_27->len);
int32_t t_30 = ((S_overlay_look_OverlayStyle *)t_27->p)[t_29].f10;
v10 = t_30;
S_overlay_draw_Definitions * t_31 = v0->f0;
tn_arr * t_32 = t_31->f1;
int32_t t_33 = v0->f8;
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 17616077284, t_34, t_32->len);
int32_t t_35 = ((S_overlay_look_OverlayStyle *)t_32->p)[t_34].f37;
v11 = (t_35 != 0);
S_overlay_draw_Definitions * t_36 = v0->f0;
tn_arr * t_37 = t_36->f1;
int32_t t_38 = v0->f8;
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_37->len, 0)) tn_panic(1, 17616077285, t_39, t_37->len);
int32_t t_40 = ((S_overlay_look_OverlayStyle *)t_37->p)[t_39].f42;
uint8_t t_41 = (t_40 != 0);
if (t_41) {
t_41 = ((uint8_t)tn_lt_f32((0.0f), v8));
}
uint8_t t_42 = t_41;
if (t_42) {
uint8_t t_43 = v9.f6;
t_42 = (!t_43);
}
v12 = t_42;
int32_t t_44;
S_overlay_draw_Definitions * t_45 = v0->f0;
tn_arr * t_46 = t_45->f1;
int32_t t_47 = v0->f8;
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_46->len, 0)) tn_panic(1, 17616077286, t_48, t_46->len);
int32_t t_49 = ((S_overlay_look_OverlayStyle *)t_46->p)[t_48].f13;
uint8_t t_50 = (t_49 != 0);
switch (t_50) {
case INT64_C(1):
{
S_overlay_draw_Definitions * t_51 = v0->f0;
tn_arr * t_52 = t_51->f1;
int32_t t_53 = v0->f8;
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_52->len, 0)) tn_panic(1, 17616077286, t_54, t_52->len);
S_overlay_look_OverlayTint t_55 = ((S_overlay_look_OverlayStyle *)t_52->p)[t_54].f8;
int32_t t_56 = f__with_overlay_draw(t_55, v3);
t_44 = t_56;
break;
}
default: {
t_44 = 0;
break;
}
}
v13 = t_44;
float t_57;
int32_t t_58 = v1.f20;
uint8_t t_59 = (t_58 != 0);
switch (t_59) {
case INT64_C(1):
{
S_overlay_draw_Definitions * t_60 = v0->f0;
tn_arr * t_61 = t_60->f1;
int32_t t_62 = v0->f8;
int64_t t_63 = (int64_t)t_62;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_61->len, 0)) tn_panic(1, 17616077287, t_63, t_61->len);
float t_64 = ((S_overlay_look_OverlayStyle *)t_61->p)[t_63].f35;
t_57 = t_64;
break;
}
default: {
t_57 = (1.0f);
break;
}
}
v14 = t_57;
S_overlay_draw_Definitions * t_65 = v0->f0;
int32_t t_66 = v0->f8;
int32_t t_67 = v1.f16;
int32_t t_68 = v1.f17;
S_overlay_look_OverlayTint t_69 = f__colour_overlay_draw(t_65, t_66, t_67, t_68, 0, v3);
S_overlay_draw_Definitions * t_70 = v0->f0;
int32_t t_71 = v0->f8;
int32_t t_72 = v1.f16;
int32_t t_73 = v1.f17;
S_overlay_look_OverlayTint t_74 = f__colour_overlay_draw(t_70, t_71, t_72, t_73, 1, v3);
S_overlay_draw_Definitions * t_75 = v0->f0;
int32_t t_76 = v0->f8;
int32_t t_77 = v1.f16;
int32_t t_78 = v1.f17;
S_overlay_look_OverlayTint t_79 = f__colour_overlay_draw(t_75, t_76, t_77, t_78, (-1), v3);
tn_arr * t_80 = tn_arr_new(3, sizeof(S_overlay_look_OverlayTint), 17616077289);
((S_overlay_look_OverlayTint *)t_80->p)[0] = t_69;
((S_overlay_look_OverlayTint *)t_80->p)[1] = t_74;
((S_overlay_look_OverlayTint *)t_80->p)[2] = t_79;
v15 = t_80;
int32_t t_81 = f__most_overlay_draw(v0);
v16 = t_81;
int32_t t_82 = v9.f1;
int32_t t_83 = v9.f4;
int32_t t_84; if (__builtin_expect(__builtin_sub_overflow(t_82, t_83, &t_84), 0)) tn_panic(217, 17616077291, 0, 0);
int32_t t_85 = v9.f1;
int32_t t_86; if (__builtin_expect(__builtin_add_overflow(t_85, v7, &t_86), 0)) tn_panic(217, 17616077291, 0, 0);
int32_t t_87 = v9.f4;
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(t_86, t_87, &t_88), 0)) tn_panic(217, 17616077291, 0, 0);
int32_t t_89 = t_88;
{
for (v17 = t_84; v17 < t_89; v17++) { 
int32_t t_90 = v9.f0;
int32_t t_91 = v9.f4;
int32_t t_92; if (__builtin_expect(__builtin_sub_overflow(t_90, t_91, &t_92), 0)) tn_panic(217, 17616077292, 0, 0);
int32_t t_93 = v9.f0;
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(t_93, v6, &t_94), 0)) tn_panic(217, 17616077292, 0, 0);
int32_t t_95 = v9.f4;
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(t_94, t_95, &t_96), 0)) tn_panic(217, 17616077292, 0, 0);
int32_t t_97 = t_96;
{
for (v18 = t_92; v18 < t_97; v18++) { 
uint8_t t_98 = f__near_overlay_draw(v0, v9, v18, v17);
if ((!t_98)) {
continue;
}
if ((v16 <= 0)) {
return;
}
v16 = (v16 - 1);
v19 = (1.0f);
int32_t t_99 = v4.f22;
uint8_t t_100 = (t_99 != 0);
if (t_100) {
int32_t t_101 = v1.f20;
t_100 = (t_101 != 0);
}
uint8_t t_102 = t_100;
if (t_102) {
uint8_t t_103 = f__under_overlay_draw(v9, v18, v17);
t_102 = t_103;
}
if ((!t_102)) {
v19 = v14;
if (v12) {
float t_104 = f__far_overlay_draw(v9, v18, v17);
v20 = (t_104 / (v8 + (1.0f)));
float t_105 = tn_max_f32((0.0f), ((1.0f) - (v20 * v20)));
v19 = (v19 * t_105);
}
}
int32_t t_106;
int32_t t_107 = v4.f12;
uint8_t t_108 = (t_107 == 0);
switch (t_108) {
case INT64_C(1):
{
t_106 = (-1);
break;
}
default: {
int32_t t_109;
uint8_t t_110;
int32_t t_111 = v4.f12;
uint8_t t_112 = (t_111 == 1);
switch (t_112) {
case INT64_C(1):
{
int32_t t_113 = v1.f18;
t_110 = (t_113 != 0);
break;
}
default: {
S_overlay_draw_Cells * t_114 = v0->f2;
int32_t t_115 = v4.f12;
uint8_t t_116 = f_holds_overlay_draw(t_114, t_115, v18, v17);
t_110 = t_116;
break;
}
}
uint8_t t_117 = t_110;
switch (t_117) {
case INT64_C(1):
{
t_109 = 1;
break;
}
default: {
t_109 = 0;
break;
}
}
t_106 = t_109;
break;
}
}
v21 = t_106;
v22 = ((float)v18);
v23 = ((float)v17);
uint8_t t_118 = v11;
if (t_118) {
uint8_t t_119 = (v21 < 0);
if (!t_119) {
int32_t t_120; if (__builtin_expect(__builtin_sub_overflow(1, v21, &t_120), 0)) tn_panic(217, 17616077307, 0, 0);
t_119 = (((v10 >> (t_120 & 31)) & 1) != 0);
}
uint8_t t_121 = t_119;
if (!t_121) {
uint8_t t_122 = (v21 == 1);
if (t_122) {
t_122 = ((v10 & 3) == 0);
}
t_121 = t_122;
}
t_118 = t_121;
}
if (t_118) {
int32_t t_123;
uint8_t t_124 = (v21 < 0);
switch (t_124) {
case INT64_C(1):
{
t_123 = 2;
break;
}
default: {
t_123 = v21;
break;
}
}
int64_t t_125 = (int64_t)t_123;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v15->len, 0)) tn_panic(1, 17616077308, t_125, v15->len);
S_overlay_look_OverlayTint t_126 = ((S_overlay_look_OverlayTint *)v15->p)[t_125];
v24 = t_126;
float t_127 = v24.f3;
if (((uint8_t)tn_lt_f32((0.0f), t_127))) {
float t_128 = v24.f0;
float t_129 = v24.f1;
float t_130 = v24.f2;
float t_131 = v24.f3;
int32_t t_132 = f__rgba_overlay_draw(t_128, t_129, t_130, (t_131 * v19));
f__quad_overlay_draw(v0, (v22 + (0.04f)), (v23 + (0.04f)), ((v22 + (1.0f)) - (0.04f)), ((v23 + (1.0f)) - (0.04f)), t_132);
}
}
uint8_t t_133 = f__seen_overlay_draw(v13);
if (t_133) {
int32_t t_134 = f__weaker(v13, v19);
v25 = t_134;
f__edge_overlay_draw(v0, v22, v23, (v22 + (1.0f)), v23, v25);
f__edge_overlay_draw(v0, v22, (v23 + (1.0f)), v22, v23, v25);
uint8_t t_135 = f__near_overlay_draw(v0, v9, (v18 + 1), v17);
if ((!t_135)) {
f__edge_overlay_draw(v0, (v22 + (1.0f)), v23, (v22 + (1.0f)), (v23 + (1.0f)), v25);
}
uint8_t t_136 = f__near_overlay_draw(v0, v9, v18, (v17 + 1));
if ((!t_136)) {
f__edge_overlay_draw(v0, (v22 + (1.0f)), (v23 + (1.0f)), v22, (v23 + (1.0f)), v25);
}
}
}

}

}

}

}
static inline int32_t f__kin_of(S_overlay_draw_Cells * v0, int32_t v1) {
int32_t t_1;
tn_arr * t_2 = v0->f11;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_3 > v1);
switch (t_4) {
case INT64_C(1):
{
tn_arr * t_5 = v0->f11;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17616077322, t_6, t_5->len);
int32_t t_7 = ((tn_u8 *)t_5->p)[t_6];
t_1 = t_7;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static void f__cells_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, float v3) {
float v4;
S_overlay_draw_PlaceRules v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
uint8_t v14;
float v15;
tn_arr * v16;
uint8_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
S_vec3 v21;
S_vec3 v22;
int32_t v23;
float v24;
float v25;
float v26;
float v27;
float v28;
float v29;
uint8_t v30;
int32_t v31;
int32_t v32;
int32_t v33;
int32_t v34;
int32_t v35;
float v36;
float v37;
float v38;
float v39;
int32_t v40;
int32_t v41;
int32_t v42;
S_vec3 v43;
S_vec3 v44;
float t_1;
uint8_t t_2 = (v2 <= (1.0f));
switch (t_2) {
case INT64_C(1):
{
t_1 = (24.0f);
break;
}
default: {
t_1 = v2;
break;
}
}
v4 = t_1;
S_overlay_draw_Cells * t_3 = v0->f2;
S_overlay_draw_PlaceRules t_4 = t_3->f0;
v5 = t_4;
float t_5 = v1.f0.f0;
int32_t t_6 = f__floor_overlay_draw(t_5);
v6 = t_6;
float t_7 = v1.f0.f2;
int32_t t_8 = f__floor_overlay_draw(t_7);
v7 = t_8;
int32_t t_9 = f__ceil_overlay_draw(v4);
v8 = t_9;
S_overlay_draw_Definitions * t_10 = v0->f0;
tn_arr * t_11 = t_10->f0;
int32_t t_12 = v0->f8;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 17616077330, t_13, t_11->len);
int32_t t_14 = ((S_overlay_look_OverlayRow *)t_11->p)[t_13].f12;
v9 = t_14;
S_overlay_draw_Definitions * t_15 = v0->f0;
tn_arr * t_16 = t_15->f1;
int32_t t_17 = v0->f8;
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 17616077331, t_18, t_16->len);
int32_t t_19 = ((S_overlay_look_OverlayStyle *)t_16->p)[t_18].f10;
v10 = t_19;
S_overlay_draw_Definitions * t_20 = v0->f0;
tn_arr * t_21 = t_20->f1;
int32_t t_22 = v0->f8;
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 17616077332, t_23, t_21->len);
int32_t t_24 = ((S_overlay_look_OverlayStyle *)t_21->p)[t_23].f42;
v11 = (t_24 != 0);
S_overlay_draw_Definitions * t_25 = v0->f0;
tn_arr * t_26 = t_25->f1;
int32_t t_27 = v0->f8;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_26->len, 0)) tn_panic(1, 17616077333, t_28, t_26->len);
int32_t t_29 = ((S_overlay_look_OverlayStyle *)t_26->p)[t_28].f11;
v12 = (t_29 != 0);
S_overlay_draw_Definitions * t_30 = v0->f0;
tn_arr * t_31 = t_30->f1;
int32_t t_32 = v0->f8;
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_31->len, 0)) tn_panic(1, 17616077334, t_33, t_31->len);
int32_t t_34 = ((S_overlay_look_OverlayStyle *)t_31->p)[t_33].f37;
v13 = (t_34 != 0);
S_overlay_draw_Definitions * t_35 = v0->f0;
tn_arr * t_36 = t_35->f1;
int32_t t_37 = v0->f8;
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_36->len, 0)) tn_panic(1, 17616077335, t_38, t_36->len);
int32_t t_39 = ((S_overlay_look_OverlayStyle *)t_36->p)[t_38].f38;
v14 = (t_39 != 0);
float t_40 = v0->f14;
float t_41 = tn_max_f32((0.02f), (t_40 * (0.5f)));
v15 = t_41;
S_overlay_draw_Definitions * t_42 = v0->f0;
int32_t t_43 = v0->f8;
int32_t t_44 = v1.f16;
int32_t t_45 = v1.f17;
S_overlay_look_OverlayTint t_46 = f__colour_overlay_draw(t_42, t_43, t_44, t_45, 0, v3);
int32_t t_47 = f__packed_overlay_draw(t_46);
S_overlay_draw_Definitions * t_48 = v0->f0;
int32_t t_49 = v0->f8;
int32_t t_50 = v1.f16;
int32_t t_51 = v1.f17;
S_overlay_look_OverlayTint t_52 = f__colour_overlay_draw(t_48, t_49, t_50, t_51, 1, v3);
int32_t t_53 = f__packed_overlay_draw(t_52);
tn_arr * t_54 = tn_arr_new(2, 4, 17616077337);
((int32_t *)t_54->p)[0] = t_47;
((int32_t *)t_54->p)[1] = t_53;
v16 = t_54;
uint8_t t_55 = v12;
if (t_55) {
S_overlay_draw_Cells * t_56 = v0->f2;
tn_arr * t_57 = t_56->f7;
int32_t t_58 = t_57->len;
t_55 = (t_58 > 0);
}
v17 = t_55;
int32_t t_59 = f__most_overlay_draw(v0);
v18 = t_59;
int32_t t_60; if (__builtin_expect(__builtin_sub_overflow(v7, v8, &t_60), 0)) tn_panic(217, 17616077340, 0, 0);
int32_t t_61 = t_60 > 0 ? t_60 : 0;
int32_t t_62 = v5.f7;
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_63), 0)) tn_panic(217, 17616077340, 0, 0);
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(t_63, 1, &t_64), 0)) tn_panic(217, 17616077340, 0, 0);
int32_t t_65 = t_64 < t_62 ? t_64 : t_62;
int32_t t_66 = t_65;
{
for (v19 = t_61; v19 < t_66; v19++) { 
v20 = (-1);
S_vec3 t_67 = f__v_overlay_draw((0.0f), (0.0f), (0.0f));
v21 = t_67;
v22 = v21;
int32_t t_68; if (__builtin_expect(__builtin_sub_overflow(v6, v8, &t_68), 0)) tn_panic(217, 17616077344, 0, 0);
int32_t t_69 = t_68 > 0 ? t_68 : 0;
int32_t t_70 = v5.f6;
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v6, v8, &t_71), 0)) tn_panic(217, 17616077344, 0, 0);
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(t_71, 1, &t_72), 0)) tn_panic(217, 17616077344, 0, 0);
int32_t t_73 = t_72 < t_70 ? t_72 : t_70;
int32_t t_74 = t_73;
{
for (v23 = t_69; v23 < t_74; v23++) { 
v24 = ((float)v23);
v25 = ((float)v19);
float t_75 = v1.f0.f0;
v26 = ((v24 + (0.5f)) - t_75);
float t_76 = v1.f0.f2;
v27 = ((v25 + (0.5f)) - t_76);
float t_77 = sqrtf(((v26 * v26) + (v27 * v27)));
v28 = t_77;
if (((uint8_t)tn_lt_f32(v4, v28))) {
continue;
}
float t_78;
uint8_t t_79 = v11;
switch (t_79) {
case INT64_C(1):
{
float t_80 = tn_max_f32((0.0f), ((1.0f) - ((v28 / v4) * (v28 / v4))));
t_78 = t_80;
break;
}
default: {
t_78 = (1.0f);
break;
}
}
v29 = t_78;
S_overlay_draw_Cells * t_81 = v0->f2;
uint8_t t_82 = f_holds_overlay_draw(t_81, v9, v23, v19);
v30 = t_82;
if ((v9 == 14)) {
if ((!v30)) {
continue;
}
S_overlay_draw_Cells * t_83 = v0->f2;
int32_t t_84 = v5.f6;
int32_t t_85; if (__builtin_expect(__builtin_mul_overflow(v19, t_84, &t_85), 0)) tn_panic(217, 17616077355, 0, 0);
int32_t t_86; if (__builtin_expect(__builtin_add_overflow(t_85, v23, &t_86), 0)) tn_panic(217, 17616077355, 0, 0);
int32_t t_87 = f__land_overlay_draw(t_83, t_86);
v31 = t_87;
S_overlay_draw_Definitions * t_88 = v0->f0;
int32_t t_89 = v0->f8;
S_overlay_draw_Cells * t_90 = v0->f2;
int32_t t_91 = f__kin_of(t_90, v31);
S_overlay_look_OverlayTint t_92 = f__colour_overlay_draw(t_88, t_89, t_91, v31, (-1), v3);
int32_t t_93 = f__packed_overlay_draw(t_92);
int32_t t_94 = f__weaker(t_93, v29);
v32 = t_94;
{
for (v33 = 0; v33 < 4; v33++) { 
int32_t t_95;
uint8_t t_96 = (v33 == 1);
switch (t_96) {
case INT64_C(1):
{
t_95 = 1;
break;
}
default: {
int32_t t_97;
uint8_t t_98 = (v33 == 3);
switch (t_98) {
case INT64_C(1):
{
t_97 = (-1);
break;
}
default: {
t_97 = 0;
break;
}
}
t_95 = t_97;
break;
}
}
v34 = t_95;
int32_t t_99;
uint8_t t_100 = (v33 == 0);
switch (t_100) {
case INT64_C(1):
{
t_99 = (-1);
break;
}
default: {
int32_t t_101;
uint8_t t_102 = (v33 == 2);
switch (t_102) {
case INT64_C(1):
{
t_101 = 1;
break;
}
default: {
t_101 = 0;
break;
}
}
t_99 = t_101;
break;
}
}
v35 = t_99;
S_overlay_draw_Cells * t_103 = v0->f2;
int32_t t_104; if (__builtin_expect(__builtin_add_overflow(v23, v34, &t_104), 0)) tn_panic(217, 17616077361, 0, 0);
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(v19, v35, &t_105), 0)) tn_panic(217, 17616077361, 0, 0);
uint8_t t_106 = f__inside_overlay_draw(t_103, t_104, t_105);
uint8_t t_107 = t_106;
if (t_107) {
S_overlay_draw_Cells * t_108 = v0->f2;
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(v19, v35, &t_109), 0)) tn_panic(217, 17616077361, 0, 0);
int32_t t_110 = v5.f6;
int32_t t_111; if (__builtin_expect(__builtin_mul_overflow(t_109, t_110, &t_111), 0)) tn_panic(217, 17616077361, 0, 0);
int32_t t_112; if (__builtin_expect(__builtin_add_overflow(t_111, v23, &t_112), 0)) tn_panic(217, 17616077361, 0, 0);
int32_t t_113; if (__builtin_expect(__builtin_add_overflow(t_112, v34, &t_113), 0)) tn_panic(217, 17616077361, 0, 0);
int32_t t_114 = f__land_overlay_draw(t_108, t_113);
t_107 = (t_114 == v31);
}
if (t_107) {
continue;
}
if ((v18 <= 0)) {
return;
}
v18 = (v18 - 1);
float t_115;
uint8_t t_116 = (v33 == 1);
if (!t_116) {
t_116 = (v33 == 2);
}
uint8_t t_117 = t_116;
switch (t_117) {
case INT64_C(1):
{
t_115 = (v24 + (1.0f));
break;
}
default: {
t_115 = v24;
break;
}
}
v36 = (t_115 - (((float)v34) * v15));
float t_118;
uint8_t t_119 = (v33 >= 2);
switch (t_119) {
case INT64_C(1):
{
t_118 = (v25 + (1.0f));
break;
}
default: {
t_118 = v25;
break;
}
}
v37 = (t_118 - (((float)v35) * v15));
float t_120;
uint8_t t_121 = (v33 <= 1);
switch (t_121) {
case INT64_C(1):
{
t_120 = (v24 + (1.0f));
break;
}
default: {
t_120 = v24;
break;
}
}
v38 = (t_120 - (((float)v34) * v15));
float t_122;
uint8_t t_123 = (v33 == 1);
if (!t_123) {
t_123 = (v33 == 2);
}
uint8_t t_124 = t_123;
switch (t_124) {
case INT64_C(1):
{
t_122 = (v25 + (1.0f));
break;
}
default: {
t_122 = v25;
break;
}
}
v39 = (t_122 - (((float)v35) * v15));
f__edge_overlay_draw(v0, v36, v37, v38, v39, v32);
}

}

continue;
}
uint8_t t_125 = (!v30);
if (t_125) {
t_125 = ((v10 & 2) == 0);
}
if (t_125) {
continue;
}
if ((v18 <= 0)) {
return;
}
v18 = (v18 - 1);
int32_t t_126;
uint8_t t_127 = v30;
switch (t_127) {
case INT64_C(1):
{
t_126 = 1;
break;
}
default: {
t_126 = 0;
break;
}
}
int64_t t_128 = (int64_t)t_126;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v16->len, 0)) tn_panic(1, 17616077375, t_128, v16->len);
int32_t t_129 = ((int32_t *)v16->p)[t_128];
v40 = t_129;
if (v17) {
S_overlay_draw_Cells * t_130 = v0->f2;
int32_t t_131 = v5.f6;
int32_t t_132; if (__builtin_expect(__builtin_mul_overflow(v19, t_131, &t_132), 0)) tn_panic(217, 17616077377, 0, 0);
int32_t t_133; if (__builtin_expect(__builtin_add_overflow(t_132, v23, &t_133), 0)) tn_panic(217, 17616077377, 0, 0);
int32_t t_134 = f__land_overlay_draw(t_130, t_133);
v41 = t_134;
S_overlay_draw_Definitions * t_135 = v0->f0;
int32_t t_136 = v0->f8;
S_overlay_draw_Cells * t_137 = v0->f2;
int32_t t_138 = f__kin_of(t_137, v41);
int32_t t_139;
uint8_t t_140 = v30;
switch (t_140) {
case INT64_C(1):
{
t_139 = 1;
break;
}
default: {
t_139 = 0;
break;
}
}
S_overlay_look_OverlayTint t_141 = f__colour_overlay_draw(t_135, t_136, t_138, v41, t_139, v3);
int32_t t_142 = f__packed_overlay_draw(t_141);
v40 = t_142;
}
int32_t t_143 = f__weaker(v40, v29);
v42 = t_143;
uint8_t t_144 = f__seen_overlay_draw(v42);
if ((!t_144)) {
continue;
}
if (v13) {
if ((v20 != v23)) {
S_vec3 t_145 = f__on_overlay_draw(v0, v24, v25);
v21 = t_145;
S_vec3 t_146 = f__on_overlay_draw(v0, v24, (v25 + (1.0f)));
v22 = t_146;
}
S_vec3 t_147 = f__on_overlay_draw(v0, (v24 + (1.0f)), v25);
v43 = t_147;
S_vec3 t_148 = f__on_overlay_draw(v0, (v24 + (1.0f)), (v25 + (1.0f)));
v44 = t_148;
f__four_overlay_draw(v0, v21, v22, v44, v43, v42);
v21 = v43;
v22 = v44;
v20 = (v23 + 1);
}
if (v14) {
float t_149 = v0->f19;
v0->f20 = t_149;
S_vec3 t_150 = f__v_overlay_draw(v24, (0.0f), v25);
S_vec3 t_151 = f__v_overlay_draw((v24 + (1.0f)), (0.0f), v25);
f__stretch_overlay_draw(v0, t_150, t_151, v42, 1);
S_vec3 t_152 = f__v_overlay_draw((v24 + (1.0f)), (0.0f), v25);
S_vec3 t_153 = f__v_overlay_draw((v24 + (1.0f)), (0.0f), (v25 + (1.0f)));
f__stretch_overlay_draw(v0, t_152, t_153, v42, 1);
S_vec3 t_154 = f__v_overlay_draw((v24 + (1.0f)), (0.0f), (v25 + (1.0f)));
S_vec3 t_155 = f__v_overlay_draw(v24, (0.0f), (v25 + (1.0f)));
f__stretch_overlay_draw(v0, t_154, t_155, v42, 1);
S_vec3 t_156 = f__v_overlay_draw(v24, (0.0f), (v25 + (1.0f)));
S_vec3 t_157 = f__v_overlay_draw(v24, (0.0f), v25);
f__stretch_overlay_draw(v0, t_156, t_157, v42, 1);
}
}

}

}

}

}
static void f__icon(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, int32_t v3, tn_arr * v4) {
float v5;
float v6;
float v7;
float v8;
S_vec3 v9;
S_vec3 v10;
S_vec3 v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
float v19;
float v20;
S_vec3 v21;
float v22;
uint8_t t_1 = f__seen_overlay_draw(v3);
if ((!t_1)) {
return;
}
v5 = (v2 * (0.5f));
float t_2 = v0->f1.f2;
S_overlay_draw_Definitions * t_3 = v0->f0;
tn_arr * t_4 = t_3->f1;
int32_t t_5 = v0->f8;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616077408, t_6, t_4->len);
float t_7 = ((S_overlay_look_OverlayStyle *)t_4->p)[t_6].f25;
v6 = (t_2 * t_7);
v7 = (f_cos2f(v6));
v8 = (f_sin2f(v6));
S_vec3 t_8;
uint8_t t_9 = v0->f13;
uint8_t t_10 = t_9;
switch (t_10) {
case INT64_C(1):
{
float t_11 = v1.f0.f0;
float t_12 = v0->f10;
float t_13 = v0->f9;
float t_14 = v1.f0.f2;
S_vec3 t_15 = f__v_overlay_draw(t_11, (t_12 + t_13), t_14);
t_8 = t_15;
break;
}
default: {
S_vec3 t_16 = v1.f0;
t_8 = t_16;
break;
}
}
v9 = t_8;
S_vec3 t_17;
uint8_t t_18 = v0->f13;
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
S_vec3 t_20 = v0->f1.f0;
S_vec3 t_21 = f__sized_overlay_draw(t_20, v5);
t_17 = t_21;
break;
}
default: {
S_vec3 t_22 = f__v_overlay_draw((v7 * v5), (0.0f), (v8 * v5));
t_17 = t_22;
break;
}
}
v10 = t_17;
S_vec3 t_23;
uint8_t t_24 = v0->f13;
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
S_vec3 t_26 = v0->f1.f1;
S_vec3 t_27 = f__sized_overlay_draw(t_26, v5);
t_23 = t_27;
break;
}
default: {
S_vec3 t_28 = f__v_overlay_draw(((- v8) * v5), (0.0f), (v7 * v5));
t_23 = t_28;
break;
}
}
v11 = t_23;
int32_t t_29;
uint8_t t_30 = v0->f13;
uint8_t t_31 = t_30;
if (!t_31) {
uint8_t t_32 = v0->f11;
t_31 = (!t_32);
}
uint8_t t_33 = t_31;
switch (t_33) {
case INT64_C(1):
{
t_29 = 1;
break;
}
default: {
int32_t t_34 = f__up_overlay_draw((v2 / (1.5f)), 1, 4);
t_29 = t_34;
break;
}
}
v12 = t_29;
int32_t t_35 = v0->f8;
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(t_35, 4, &t_36), 0)) tn_panic(217, 17616077415, 0, 0);
v13 = t_36;
int32_t t_37 = v12;
{
for (v14 = 0; v14 < t_37; v14++) { 
int32_t t_38 = v12;
{
for (v15 = 0; v15 < t_38; v15++) { 
f__room_overlay_draw(v0, 6);
{
for (v16 = 0; v16 < 6; v16++) { 
int32_t t_39;
uint8_t t_40 = (v16 == 1);
if (!t_40) {
t_40 = (v16 == 2);
}
uint8_t t_41 = t_40;
if (!t_41) {
t_41 = (v16 == 4);
}
uint8_t t_42 = t_41;
switch (t_42) {
case INT64_C(1):
{
t_39 = 1;
break;
}
default: {
t_39 = 0;
break;
}
}
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v15, t_39, &t_43), 0)) tn_panic(217, 17616077420, 0, 0);
v17 = t_43;
int32_t t_44;
uint8_t t_45 = (v16 == 2);
if (!t_45) {
t_45 = (v16 >= 4);
}
uint8_t t_46 = t_45;
switch (t_46) {
case INT64_C(1):
{
t_44 = 1;
break;
}
default: {
t_44 = 0;
break;
}
}
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v14, t_44, &t_47), 0)) tn_panic(217, 17616077421, 0, 0);
v18 = t_47;
v19 = (((float)v17) / ((float)v12));
v20 = (((float)v18) / ((float)v12));
S_vec3 t_48 = f__sized_overlay_draw(v10, ((v19 * (2.0f)) - (1.0f)));
S_vec3 t_49 = f_shader_add_vec3_vec3(v9, t_48);
S_vec3 t_50 = f__sized_overlay_draw(v11, ((v20 * (2.0f)) - (1.0f)));
S_vec3 t_51 = f_shader_add_vec3_vec3(t_49, t_50);
v21 = t_51;
uint8_t t_52 = v0->f13;
if ((!t_52)) {
float t_53 = v21.f0;
float t_54 = v21.f2;
S_vec3 t_55 = f__on_overlay_draw(v0, t_53, t_54);
v21 = t_55;
}
float t_56;
uint8_t t_57 = v0->f13;
uint8_t t_58 = t_57;
switch (t_58) {
case INT64_C(1):
{
t_56 = ((1.0f) - v20);
break;
}
default: {
t_56 = v20;
break;
}
}
v22 = t_56;
tn_arr * t_59 = v0->f4;
int32_t t_60 = v0->f5;
int64_t t_61 = (int64_t)t_60;
float t_62 = v21.f0;
float t_63 = v21.f1;
float t_64 = v21.f2;
int64_t t_65 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v4->len, 0)) tn_panic(1, 17616077428, t_65, v4->len);
float t_66 = ((float *)v4->p)[t_65];
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v13, 2, &t_67), 0)) tn_panic(217, 17616077428, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v4->len, 0)) tn_panic(1, 17616077428, t_68, v4->len);
float t_69 = ((float *)v4->p)[t_68];
int64_t t_70 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v4->len, 0)) tn_panic(1, 17616077428, t_70, v4->len);
float t_71 = ((float *)v4->p)[t_70];
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_72), 0)) tn_panic(217, 17616077428, 0, 0);
int64_t t_73 = (int64_t)t_72;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v4->len, 0)) tn_panic(1, 17616077428, t_73, v4->len);
float t_74 = ((float *)v4->p)[t_73];
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v13, 3, &t_75), 0)) tn_panic(217, 17616077428, 0, 0);
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v4->len, 0)) tn_panic(1, 17616077428, t_76, v4->len);
float t_77 = ((float *)v4->p)[t_76];
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_78), 0)) tn_panic(217, 17616077428, 0, 0);
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v4->len, 0)) tn_panic(1, 17616077428, t_79, v4->len);
float t_80 = ((float *)v4->p)[t_79];
S_overlay_draw_ShapeCorner t_81 = (S_overlay_draw_ShapeCorner){ .f0 = t_62, .f1 = t_63, .f2 = t_64, .f3 = (t_66 + ((t_69 - t_71) * v19)), .f4 = (t_74 + ((t_77 - t_80) * v22)), .f5 = v3 };
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_59->len, 0)) tn_panic(1, 17616077427, t_61, t_59->len);
((S_overlay_draw_ShapeCorner *)t_59->p)[t_61] = t_81;
int32_t t_82 = v0->f5;
int32_t t_83; if (__builtin_expect(__builtin_add_overflow(t_82, 1, &t_83), 0)) tn_panic(217, 17616077430, 0, 0);
v0->f5 = t_83;
}

}

}

}

}

}

}
static void f__arrow_overlay_draw(S_overlay_draw__Painter * v0, S_vec3 v1, S_vec3 v2, int32_t v3) {
float v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
S_vec3 v11;
S_vec3 v12;
S_vec3 v13;
float t_1 = v2.f0;
float t_2 = v1.f0;
v4 = (t_1 - t_2);
float t_3 = v2.f2;
float t_4 = v1.f2;
v5 = (t_3 - t_4);
float t_5 = sqrtf(((v4 * v4) + (v5 * v5)));
v6 = t_5;
uint8_t t_6 = (v6 < (0.0001f));
if (!t_6) {
uint8_t t_7 = f__seen_overlay_draw(v3);
t_6 = (!t_7);
}
if (t_6) {
return;
}
v4 = (v4 / v6);
v5 = (v5 / v6);
S_overlay_draw_Definitions * t_8 = v0->f0;
tn_arr * t_9 = t_8->f0;
int32_t t_10 = v0->f8;
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 17616077443, t_11, t_9->len);
float t_12 = ((S_overlay_look_OverlayRow *)t_9->p)[t_11].f30;
float t_13 = tn_min_f32(t_12, v6);
v7 = t_13;
v8 = (v7 * (0.55f));
float t_14 = v2.f0;
v9 = (t_14 - (v4 * v7));
float t_15 = v2.f2;
v10 = (t_15 - (v5 * v7));
float t_16 = v2.f0;
float t_17 = v2.f2;
S_vec3 t_18 = f__on_overlay_draw(v0, t_16, t_17);
v11 = t_18;
S_vec3 t_19 = f__on_overlay_draw(v0, (v9 - (v5 * v8)), (v10 + (v4 * v8)));
v12 = t_19;
S_vec3 t_20 = f__on_overlay_draw(v0, (v9 + (v5 * v8)), (v10 - (v4 * v8)));
v13 = t_20;
float t_21 = v0->f14;
if (((uint8_t)tn_lt_f32((0.0f), t_21))) {
f__triangle_overlay_draw(v0, v11, v12, v13, v3);
} else {
f__line_overlay_draw(v0, v11, v12, v3);
f__line_overlay_draw(v0, v11, v13, v3);
}
}
static void f__way_overlay_draw(S_overlay_draw__Painter * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4) {
int32_t v5;
float t_1 = v0->f19;
v0->f20 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_2), 0)) tn_panic(217, 17616077458, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 17616077458, 0, 0);
int32_t t_4 = t_3;
{
for (v5 = v2; v5 < t_4; v5++) { 
int64_t t_5 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 17616077458, t_5, v1->len);
S_vec3 t_6 = ((S_vec3 *)v1->p)[t_5];
int64_t t_7 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 17616077458, t_7, v1->len);
S_vec3 t_8 = ((S_vec3 *)v1->p)[t_7];
f__stretch_overlay_draw(v0, t_6, t_8, v4, 1);
}

}

S_overlay_draw_Definitions * t_9 = v0->f0;
tn_arr * t_10 = t_9->f0;
int32_t t_11 = v0->f8;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 17616077459, t_12, t_10->len);
int32_t t_13 = ((S_overlay_look_OverlayRow *)t_10->p)[t_12].f11;
if ((t_13 == 6)) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_14), 0)) tn_panic(217, 17616077459, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(t_14, 2, &t_15), 0)) tn_panic(217, 17616077459, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 17616077459, t_16, v1->len);
S_vec3 t_17 = ((S_vec3 *)v1->p)[t_16];
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_18), 0)) tn_panic(217, 17616077459, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 17616077459, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 17616077459, t_20, v1->len);
S_vec3 t_21 = ((S_vec3 *)v1->p)[t_20];
f__arrow_overlay_draw(v0, t_17, t_21, v4);
}
}
static inline float f__radius_overlay_draw(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1) {
float v2;
float t_1 = v1.f7;
tn_arr * t_2 = v0->f0;
int32_t t_3 = v1.f15;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077463, t_4, t_2->len);
float t_5 = ((S_overlay_look_OverlayRow *)t_2->p)[t_4].f16;
tn_arr * t_6 = v0->f0;
int32_t t_7 = v1.f15;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 17616077463, t_8, t_6->len);
float t_9 = ((S_overlay_look_OverlayRow *)t_6->p)[t_8].f15;
v2 = ((t_1 * t_5) + t_9);
float t_10;
int32_t t_11 = v1.f19;
uint8_t t_12 = (t_11 != 0);
switch (t_12) {
case INT64_C(1):
{
tn_arr * t_13 = v0->f2;
int32_t t_14 = v1.f15;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 17616077464, t_15, t_13->len);
float t_16 = ((S_overlay_look_OverlayEvent *)t_13->p)[t_15].f2;
float t_17 = v1.f9;
t_10 = (v2 + (t_16 * t_17));
break;
}
default: {
t_10 = v2;
break;
}
}
return t_10;
}
static inline float f__growth(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1) {
float t_1;
int32_t t_2 = v1.f19;
uint8_t t_3 = (t_2 != 0);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f15;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616077467, t_6, t_4->len);
float t_7 = ((S_overlay_look_OverlayEvent *)t_4->p)[t_6].f2;
float t_8 = v1.f9;
t_1 = (t_7 * t_8);
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return t_1;
}
static void f__set_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1) {
int32_t v2;
int32_t v3;
float v4;
float v5;
float v6;
void * v7;
int32_t t_1 = v1.f15;
v2 = t_1;
S_overlay_draw_Definitions * t_2 = v0->f0;
tn_arr * t_3 = t_2->f1;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 17616077471, t_4, t_3->len);
int32_t t_5 = ((S_overlay_look_OverlayStyle *)t_3->p)[t_4].f44;
v3 = t_5;
v0->f8 = v2;
S_overlay_draw_Definitions * t_6 = v0->f0;
tn_arr * t_7 = t_6->f1;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 17616077473, t_8, t_7->len);
float t_9 = ((S_overlay_look_OverlayStyle *)t_7->p)[t_8].f28;
float t_10;
int32_t t_11 = v1.f19;
uint8_t t_12 = (t_11 != 0);
switch (t_12) {
case INT64_C(1):
{
S_overlay_draw_Definitions * t_13 = v0->f0;
tn_arr * t_14 = t_13->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 17616077473, t_15, t_14->len);
float t_16 = ((S_overlay_look_OverlayEvent *)t_14->p)[t_15].f1;
float t_17 = v1.f9;
t_10 = (t_16 * t_17);
break;
}
default: {
t_10 = (0.0f);
break;
}
}
v0->f9 = (t_9 + t_10);
v0->f11 = (v3 == 0);
v0->f12 = (v3 == 1);
S_overlay_draw_Definitions * t_18 = v0->f0;
tn_arr * t_19 = t_18->f1;
int64_t t_20 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 17616077476, t_20, t_19->len);
int32_t t_21 = ((S_overlay_look_OverlayStyle *)t_19->p)[t_20].f43;
v0->f13 = (t_21 == 1);
S_overlay_draw_Definitions * t_22 = v0->f0;
tn_arr * t_23 = t_22->f1;
int64_t t_24 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 17616077477, t_24, t_23->len);
float t_25 = ((S_overlay_look_OverlayStyle *)t_23->p)[t_24].f19;
v0->f14 = t_25;
S_overlay_draw_Definitions * t_26 = v0->f0;
tn_arr * t_27 = t_26->f1;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 17616077478, t_28, t_27->len);
float t_29 = ((S_overlay_look_OverlayStyle *)t_27->p)[t_28].f20;
v4 = t_29;
S_overlay_draw_Definitions * t_30 = v0->f0;
tn_arr * t_31 = t_30->f1;
int64_t t_32 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 17616077479, t_32, t_31->len);
float t_33 = ((S_overlay_look_OverlayStyle *)t_31->p)[t_32].f21;
v5 = t_33;
float t_34;
uint8_t t_35 = ((uint8_t)tn_lt_f32((0.0f), v4));
if (t_35) {
t_35 = ((uint8_t)tn_lt_f32((0.0f), v5));
}
uint8_t t_36 = t_35;
switch (t_36) {
case INT64_C(1):
{
t_34 = (v4 + v5);
break;
}
default: {
t_34 = (0.0f);
break;
}
}
v0->f18 = t_34;
v0->f17 = v4;
float t_37 = v0->f18;
if (((uint8_t)tn_lt_f32((0.0f), t_37))) {
float t_38 = v0->f1.f2;
S_overlay_draw_Definitions * t_39 = v0->f0;
tn_arr * t_40 = t_39->f1;
int64_t t_41 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 17616077483, t_41, t_40->len);
float t_42 = ((S_overlay_look_OverlayStyle *)t_40->p)[t_41].f22;
float t_43 = f_fmodf_overlay_draw((t_38 * t_42), (v4 + v5));
v6 = (- t_43);
float t_44;
uint8_t t_45 = ((uint8_t)tn_lt_f32(v6, (0.0f)));
switch (t_45) {
case INT64_C(1):
{
t_44 = (v6 + (v4 + v5));
break;
}
default: {
t_44 = v6;
break;
}
}
v0->f19 = t_44;
}
S_overlay_draw_Definitions * t_46 = v0->f0;
tn_arr * t_47 = t_46->f1;
int64_t t_48 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 17616077486, t_48, t_47->len);
int32_t t_49 = ((S_overlay_look_OverlayStyle *)t_47->p)[t_48].f39;
uint8_t t_50 = (t_49 != 0);
if (!t_50) {
S_overlay_draw_Definitions * t_51 = v0->f0;
tn_arr * t_52 = t_51->f1;
int64_t t_53 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 17616077486, t_53, t_52->len);
int32_t t_54 = ((S_overlay_look_OverlayStyle *)t_52->p)[t_53].f40;
t_50 = (t_54 != 0);
}
v0->f15 = t_50;
void * t_55 = v0->f3;
v7 = t_55;
float t_56;
int32_t t_57 = v0->f1.f6;
uint8_t t_58 = (t_57 != 0);
if (t_58) {
uint8_t t_59 = v0->f12;
uint8_t t_60 = t_59;
if (!t_60) {
uint8_t t_61 = v0->f13;
t_60 = t_61;
}
t_58 = t_60;
}
uint8_t t_62 = t_58;
switch (t_62) {
case INT64_C(1):
{
float t_63 = v1.f0.f0;
float t_64 = v1.f0.f2;
float t_65 = ((float (*)(void *, float, float))*(void **)v7)(v7, t_63, t_64);
t_56 = t_65;
break;
}
default: {
t_56 = (0.0f);
break;
}
}
v0->f10 = t_56;
}
static void f__single_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, float v2, int32_t v3) {
f__room_overlay_draw(v0, 1);
tn_arr * t_1 = v0->f4;
int32_t t_2 = v0->f5;
int64_t t_3 = (int64_t)t_2;
float t_4 = v1.f0.f0;
float t_5 = v1.f0.f2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17616077493, t_3, t_1->len);
((S_overlay_draw_ShapeCorner *)t_1->p)[t_3] = ((S_overlay_draw_ShapeCorner){ .f0 = t_4, .f1 = v2, .f2 = t_5, .f3 = (0.0f), .f4 = (0.0f), .f5 = v3 });
int32_t t_6 = v0->f5;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 17616077494, 0, 0);
v0->f5 = t_7;
}
static void f__shape_overlay_draw(S_overlay_draw__Painter * v0, S_overlay_draw_ShapeMark v1, tn_arr * v2, tn_arr * v3) {
S_overlay_draw_Definitions * v4;
int32_t v5;
S_overlay_look_OverlayRow v6;
int32_t v7;
float v8;
int32_t v9;
int32_t v10;
uint8_t v11;
uint8_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
float v16;
float v17;
float v18;
float v19;
float v20;
float v21;
S_overlay_draw_Definitions * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = v1.f15;
v5 = t_2;
tn_arr * t_3 = v4->f0;
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 17616077500, t_4, t_3->len);
S_overlay_look_OverlayRow t_5 = ((S_overlay_look_OverlayRow *)t_3->p)[t_4];
v6 = t_5;
int32_t t_6 = v6.f11;
v7 = t_6;
f__set_overlay_draw(v0, v1);
float t_7 = v1.f8;
float t_8 = v0->f1.f2;
float t_9 = f__beat(v4, v5, t_7, t_8);
v8 = t_9;
tn_arr * t_10 = v4->f1;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 17616077504, t_11, t_10->len);
int32_t t_12 = ((S_overlay_look_OverlayStyle *)t_10->p)[t_11].f43;
if ((t_12 != 3)) {
if ((v7 == 0)) {
float t_13 = f__radius_overlay_draw(v4, v1);
f__grid_overlay_draw(v0, v1, t_13, v8);
return;
}
if ((v7 == 8)) {
float t_14 = f__radius_overlay_draw(v4, v1);
f__cells_overlay_draw(v0, v1, t_14, v8);
return;
}
}
int32_t t_15;
int32_t t_16 = v6.f12;
uint8_t t_17 = (t_16 == 0);
if (!t_17) {
t_17 = (v7 == 0);
}
uint8_t t_18 = t_17;
if (!t_18) {
t_18 = (v7 == 8);
}
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
t_15 = (-1);
break;
}
default: {
int32_t t_20;
uint8_t t_21;
int32_t t_22 = v6.f12;
uint8_t t_23 = (t_22 == 1);
switch (t_23) {
case INT64_C(1):
{
int32_t t_24 = v1.f18;
t_21 = (t_24 != 0);
break;
}
default: {
S_overlay_draw_Cells * t_25 = v0->f2;
int32_t t_26 = v6.f12;
float t_27 = v1.f0.f0;
int32_t t_28 = f__floor_overlay_draw(t_27);
float t_29 = v1.f0.f2;
int32_t t_30 = f__floor_overlay_draw(t_29);
uint8_t t_31 = f_holds_overlay_draw(t_25, t_26, t_28, t_30);
t_21 = t_31;
break;
}
}
uint8_t t_32 = t_21;
switch (t_32) {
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
t_15 = t_20;
break;
}
}
v9 = t_15;
int32_t t_33 = v1.f16;
int32_t t_34 = v1.f17;
S_overlay_look_OverlayTint t_35 = f__colour_overlay_draw(v4, v5, t_33, t_34, v9, v8);
int32_t t_36 = f__packed_overlay_draw(t_35);
v10 = t_36;
tn_arr * t_37 = v4->f1;
int64_t t_38 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 17616077516, t_38, t_37->len);
int32_t t_39 = ((S_overlay_look_OverlayStyle *)t_37->p)[t_38].f38;
v11 = (t_39 != 0);
tn_arr * t_40 = v4->f1;
int64_t t_41 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 17616077517, t_41, t_40->len);
int32_t t_42 = ((S_overlay_look_OverlayStyle *)t_40->p)[t_41].f37;
v12 = (t_42 != 0);
tn_arr * t_43 = v4->f1;
int64_t t_44 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 17616077518, t_44, t_43->len);
int32_t t_45 = ((S_overlay_look_OverlayStyle *)t_43->p)[t_44].f43;
if ((t_45 == 3)) {
float t_46;
uint8_t t_47 = (v7 == 3);
switch (t_47) {
case INT64_C(1):
{
float t_48 = v6.f18;
float t_49 = v6.f19;
float t_50 = tn_max_f32(t_48, t_49);
t_46 = (t_50 * (0.5f));
break;
}
default: {
float t_51 = f__radius_overlay_draw(v4, v1);
t_46 = t_51;
break;
}
}
f__single_overlay_draw(v0, v1, t_46, v10);
return;
}
int32_t t_52;
tn_arr * t_53 = v4->f1;
int64_t t_54 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 17616077522, t_54, t_53->len);
int32_t t_55 = ((S_overlay_look_OverlayStyle *)t_53->p)[t_54].f13;
uint8_t t_56 = (t_55 != 0);
switch (t_56) {
case INT64_C(1):
{
tn_arr * t_57 = v4->f1;
int64_t t_58 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 17616077522, t_58, t_57->len);
S_overlay_look_OverlayTint t_59 = ((S_overlay_look_OverlayStyle *)t_57->p)[t_58].f8;
int32_t t_60 = f__with_overlay_draw(t_59, v8);
t_52 = t_60;
break;
}
default: {
t_52 = v10;
break;
}
}
v13 = t_52;
int32_t t_61;
uint8_t t_62 = (!v12);
switch (t_62) {
case INT64_C(1):
{
t_61 = 0;
break;
}
default: {
int32_t t_63;
tn_arr * t_64 = v4->f1;
int64_t t_65 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 17616077523, t_65, t_64->len);
int32_t t_66 = ((S_overlay_look_OverlayStyle *)t_64->p)[t_65].f12;
uint8_t t_67 = (t_66 != 0);
switch (t_67) {
case INT64_C(1):
{
tn_arr * t_68 = v4->f1;
int64_t t_69 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 17616077523, t_69, t_68->len);
S_overlay_look_OverlayTint t_70 = ((S_overlay_look_OverlayStyle *)t_68->p)[t_69].f7;
int32_t t_71 = f__with_overlay_draw(t_70, v8);
t_63 = t_71;
break;
}
default: {
int32_t t_72;
uint8_t t_73 = v11;
if (t_73) {
t_73 = (v7 != 1);
}
uint8_t t_74 = t_73;
switch (t_74) {
case INT64_C(1):
{
int32_t t_75 = f__weaker(v10, (0.3f));
t_72 = t_75;
break;
}
default: {
t_72 = v10;
break;
}
}
t_63 = t_72;
break;
}
}
t_61 = t_63;
break;
}
}
v14 = t_61;
int32_t t_76;
uint8_t t_77 = (!v11);
switch (t_77) {
case INT64_C(1):
{
t_76 = 0;
break;
}
default: {
int32_t t_78;
uint8_t t_79 = v12;
switch (t_79) {
case INT64_C(1):
{
t_78 = v13;
break;
}
default: {
t_78 = v10;
break;
}
}
t_76 = t_78;
break;
}
}
v15 = t_76;
if ((v7 == 2)) {
float t_80 = f__radius_overlay_draw(v4, v1);
f__ring_overlay_draw(v0, v1, t_80, v10, v14);
} else {
if ((v7 == 1)) {
float t_81 = f__radius_overlay_draw(v4, v1);
int32_t t_82;
uint8_t t_83 = v11;
switch (t_83) {
case INT64_C(1):
{
t_82 = v13;
break;
}
default: {
t_82 = 0;
break;
}
}
f__ring_overlay_draw(v0, v1, t_81, t_82, v14);
} else {
if ((v7 == 3)) {
int32_t t_84 = v6.f3;
if ((t_84 == 5)) {
float t_85 = v1.f3;
float t_86 = v1.f4;
float t_87 = v1.f3;
float t_88 = v1.f5;
float t_89 = v1.f4;
float t_90 = v1.f6;
f__rect_overlay_draw(v0, v1, t_85, t_86, (t_87 + t_88), (t_89 + t_90), v15, v14);
} else {
float t_91 = f__growth(v4, v1);
v16 = t_91;
float t_92 = v1.f0.f0;
float t_93 = v6.f18;
float t_94 = v1.f0.f2;
float t_95 = v6.f19;
float t_96 = v1.f0.f0;
float t_97 = v6.f18;
float t_98 = v1.f0.f2;
float t_99 = v6.f19;
f__rect_overlay_draw(v0, v1, ((t_92 - (t_93 * (0.5f))) - v16), ((t_94 - (t_95 * (0.5f))) - v16), ((t_96 + (t_97 * (0.5f))) + v16), ((t_98 + (t_99 * (0.5f))) + v16), v15, v14);
}
} else {
if ((v7 == 4)) {
int32_t t_100 = v1.f22;
if ((t_100 > 0)) {
int32_t t_101 = v1.f22;
float t_102 = v6.f20;
v17 = (((float)t_101) + ((2.0f) * t_102));
int32_t t_103 = v1.f23;
float t_104 = v6.f20;
v18 = (((float)t_103) + ((2.0f) * t_104));
float t_105 = v1.f0.f0;
v19 = (t_105 - (v17 * (0.5f)));
float t_106 = v1.f0.f2;
v20 = (t_106 - (v18 * (0.5f)));
f__rect_overlay_draw(v0, v1, v19, v20, (v19 + v17), (v20 + v18), v15, v14);
}
} else {
uint8_t t_107 = (v7 == 5);
if (!t_107) {
t_107 = (v7 == 6);
}
uint8_t t_108 = t_107;
if (!t_108) {
t_108 = (v7 == 7);
}
if (t_108) {
int32_t t_109 = v1.f25;
if ((t_109 >= 2)) {
int32_t t_110 = v1.f24;
int32_t t_111 = v1.f25;
f__way_overlay_draw(v0, v2, t_110, t_111, v10);
} else {
int32_t t_112 = v1.f26;
if ((t_112 != 0)) {
S_vec3 t_113 = v1.f0;
float t_114 = v1.f1;
float t_115 = v1.f2;
S_vec3 t_116 = f__v_overlay_draw(t_114, (0.0f), t_115);
tn_arr * t_117 = tn_arr_new(2, sizeof(S_vec3), 17616077543);
((S_vec3 *)t_117->p)[0] = t_113;
((S_vec3 *)t_117->p)[1] = t_116;
f__way_overlay_draw(v0, t_117, 0, 2, v10);
}
}
} else {
if ((v7 == 10)) {
float t_118 = v6.f18;
float t_119 = f__growth(v4, v1);
v21 = (t_118 + t_119);
int32_t t_120 = v0->f1.f5;
if ((t_120 != 0)) {
f__single_overlay_draw(v0, v1, v21, v10);
} else {
f__icon(v0, v1, v21, v10, v3);
}
}
}
}
}
}
}
}
static void f_world_overlay_draw(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeFrame v1, S_overlay_draw_Cells * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7, void * v8) {
S_overlay_draw__Painter * v9;
int32_t v10;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_vec3), 17616077554);
S_overlay_draw__Painter * t_2 = tn_alloc(sizeof(S_overlay_draw__Painter));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = v8;
t_2->f4 = v6;
t_2->f5 = 0;
t_2->f6 = 0;
t_2->f7 = v7;
t_2->f8 = 0;
t_2->f9 = (0.0f);
t_2->f10 = (0.0f);
t_2->f11 = 0;
t_2->f12 = 0;
t_2->f13 = 0;
t_2->f14 = (0.0f);
t_2->f15 = 0;
t_2->f16 = t_1;
t_2->f17 = (0.0f);
t_2->f18 = (0.0f);
t_2->f19 = (0.0f);
t_2->f20 = (0.0f);
v9 = t_2;
int32_t t_3 = v3->len;
int32_t t_4 = t_3;
{
for (v10 = 0; v10 < t_4; v10++) { 
v9->f6 = v10;
int64_t t_5 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 17616077559, t_5, v3->len);
S_overlay_draw_ShapeMark t_6 = ((S_overlay_draw_ShapeMark *)v3->p)[t_5];
f__shape_overlay_draw(v9, t_6, v4, v5);
f__give_overlay_draw(v9);
}

}

}
static void f__put_overlay_draw(S_overlay_draw__Sheet * v0, int32_t v1, float v2, float v3, float v4, float v5, float v6, float v7, int32_t v8, int32_t v9) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int32_t t_2 = v0->f2;
S_overlay_draw_ScreenPiece t_3 = (S_overlay_draw_ScreenPiece){ .f0 = v2, .f1 = v3, .f2 = v4, .f3 = v5, .f4 = v6, .f5 = v7, .f6 = v8, .f7 = v1, .f8 = v9, .f9 = t_2 };
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, sizeof(S_overlay_draw_ScreenPiece), ks);
((S_overlay_draw_ScreenPiece *)t_1->p)[t_1->len++] = t_3;
}
static inline int32_t f__behind_overlay_draw(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1) {
int32_t v2;
uint8_t v3;
S_overlay_look_OverlayTint v4;
float v5;
int32_t t_1 = v1.f15;
v2 = t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077590, t_3, t_2->len);
int32_t t_4 = ((S_overlay_look_OverlayStyle *)t_2->p)[t_3].f15;
v3 = (t_4 != 0);
S_overlay_look_OverlayTint t_5;
uint8_t t_6 = v3;
switch (t_6) {
case INT64_C(1):
{
int32_t t_7 = v1.f17;
S_overlay_look_OverlayTint t_8 = f__of_player(v0, t_7);
t_5 = t_8;
break;
}
default: {
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 17616077591, t_10, t_9->len);
S_overlay_look_OverlayTint t_11 = ((S_overlay_look_OverlayStyle *)t_9->p)[t_10].f9;
t_5 = t_11;
break;
}
}
v4 = t_5;
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 17616077592, t_13, t_12->len);
float t_14 = ((S_overlay_look_OverlayStyle *)t_12->p)[t_13].f16;
v5 = t_14;
float t_15 = v4.f0;
float t_16 = v4.f1;
float t_17 = v4.f2;
float t_18;
uint8_t t_19 = v3;
switch (t_19) {
case INT64_C(1):
{
t_18 = (1.0f);
break;
}
default: {
float t_20 = v4.f3;
t_18 = t_20;
break;
}
}
tn_arr * t_21 = v0->f1;
int64_t t_22 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 17616077593, t_22, t_21->len);
float t_23 = ((S_overlay_look_OverlayStyle *)t_21->p)[t_22].f17;
float t_24 = v1.f8;
int32_t t_25 = f__rgba_overlay_draw((t_15 * v5), (t_16 * v5), (t_17 * v5), ((t_18 * t_23) * t_24));
return t_25;
}
static inline S_overlay_look_OverlayTint f__screen_colour(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1, float v2) {
int32_t t_1 = v1.f15;
int32_t t_2 = v1.f16;
int32_t t_3 = v1.f17;
int32_t t_4;
tn_arr * t_5 = v0->f0;
int32_t t_6 = v1.f15;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17616077597, t_7, t_5->len);
int32_t t_8 = ((S_overlay_look_OverlayRow *)t_5->p)[t_7].f12;
uint8_t t_9 = (t_8 == 1);
switch (t_9) {
case INT64_C(1):
{
int32_t t_10;
int32_t t_11 = v1.f18;
uint8_t t_12 = (t_11 != 0);
switch (t_12) {
case INT64_C(1):
{
t_10 = 1;
break;
}
default: {
t_10 = 0;
break;
}
}
t_4 = t_10;
break;
}
default: {
t_4 = (-1);
break;
}
}
S_overlay_look_OverlayTint t_13 = f__colour_overlay_draw(v0, t_1, t_2, t_3, t_4, v2);
return t_13;
}
static inline int32_t f__shadow(S_overlay_look_OverlayTint v0) {
float t_1 = v0.f3;
int32_t t_2 = f__rgba_overlay_draw((0.0f), (0.0f), (0.0f), (t_1 * (0.75f)));
return t_2;
}
static inline int32_t f__bar_colour(S_overlay_draw_Definitions * v0, S_overlay_draw_Stops * v1, S_overlay_draw_ShapeMark v2, float v3, float v4) {
int32_t v5;
int32_t v6;
int32_t v7;
tn_arr * t_1 = v1->f1;
int32_t t_2 = v2.f15;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17616077608, t_3, t_1->len);
int32_t t_4 = ((int32_t *)t_1->p)[t_3];
v5 = t_4;
tn_arr * t_5 = v1->f1;
int32_t t_6 = v2.f15;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 17616077609, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17616077609, t_8, t_5->len);
int32_t t_9 = ((int32_t *)t_5->p)[t_8];
v6 = t_9;
if ((v5 == v6)) {
S_overlay_look_OverlayTint t_10 = f__screen_colour(v0, v2, v4);
int32_t t_11 = f__packed_overlay_draw(t_10);
return t_11;
}
v7 = v5;
for (;;) { 
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_12), 0)) tn_panic(217, 17616077612, 0, 0);
uint8_t t_13 = (v7 < t_12);
if (t_13) {
tn_arr * t_14 = v1->f0;
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 17616077612, t_15, t_14->len);
float t_16 = ((S_overlay_look_Stop *)t_14->p)[t_15].f0;
t_13 = ((uint8_t)tn_lt_f32(t_16, v3));
}
if (!t_13) break;
v7 = (v7 + 1);
}


tn_arr * t_17 = v1->f0;
int64_t t_18 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 17616077613, t_18, t_17->len);
S_overlay_look_OverlayTint t_19 = ((S_overlay_look_Stop *)t_17->p)[t_18].f1;
int32_t t_20 = f__with_overlay_draw(t_19, v4);
return t_20;
}
static inline float f__bar_width(S_overlay_draw_Definitions * v0, S_overlay_draw_ShapeMark v1) {
float t_1;
int32_t t_2 = v1.f21;
uint8_t t_3 = (t_2 != 0);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f0;
int32_t t_5 = v1.f15;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17616077616, t_6, t_4->len);
float t_7 = ((S_overlay_look_OverlayRow *)t_4->p)[t_6].f25;
t_1 = t_7;
break;
}
default: {
tn_arr * t_8 = v0->f0;
int32_t t_9 = v1.f15;
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 17616077616, t_10, t_8->len);
float t_11 = ((S_overlay_look_OverlayRow *)t_8->p)[t_10].f24;
t_1 = t_11;
break;
}
}
return t_1;
}
static inline float f__pen(S_overlay_draw_Definitions * v0, int32_t v1) {
float t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077618, t_3, t_2->len);
float t_4 = ((S_overlay_look_OverlayStyle *)t_2->p)[t_3].f19;
uint8_t t_5 = ((uint8_t)tn_lt_f32((0.0f), t_4));
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 17616077618, t_7, t_6->len);
float t_8 = ((S_overlay_look_OverlayStyle *)t_6->p)[t_7].f19;
t_1 = t_8;
break;
}
default: {
t_1 = (1.5f);
break;
}
}
return t_1;
}
static inline int32_t f__fill_or(S_overlay_draw_Definitions * v0, int32_t v1, int32_t v2) {
int32_t t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077620, t_3, t_2->len);
int32_t t_4 = ((S_overlay_look_OverlayStyle *)t_2->p)[t_3].f12;
uint8_t t_5 = (t_4 != 0);
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 17616077620, t_7, t_6->len);
S_overlay_look_OverlayTint t_8 = ((S_overlay_look_OverlayStyle *)t_6->p)[t_7].f7;
int32_t t_9 = f__packed_overlay_draw(t_8);
t_1 = t_9;
break;
}
default: {
t_1 = v2;
break;
}
}
return t_1;
}
static inline int32_t f__line_or(S_overlay_draw_Definitions * v0, int32_t v1, int32_t v2) {
int32_t t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077622, t_3, t_2->len);
int32_t t_4 = ((S_overlay_look_OverlayStyle *)t_2->p)[t_3].f13;
uint8_t t_5 = (t_4 != 0);
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 17616077622, t_7, t_6->len);
S_overlay_look_OverlayTint t_8 = ((S_overlay_look_OverlayStyle *)t_6->p)[t_7].f8;
int32_t t_9 = f__packed_overlay_draw(t_8);
t_1 = t_9;
break;
}
default: {
t_1 = v2;
break;
}
}
return t_1;
}
static tn_arr * f_screen_overlay_draw(S_overlay_draw_Definitions * v0, float v1, S_overlay_draw_Stops * v2, tn_arr * v3) {
S_overlay_draw__Sheet * v4;
int32_t v5;
S_overlay_draw_ShapeMark v6;
int32_t v7;
int32_t v8;
float v9;
float v10;
float v11;
float v12;
float v13;
float v14;
float v15;
S_overlay_look_OverlayTint v16;
int32_t v17;
float v18;
float v19;
float v20;
float v21;
float v22;
float v23;
float v24;
float v25;
int32_t v26;
float v27;
float v28;
float v29;
float v30;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_overlay_draw_ScreenPiece), 17616077626);
S_overlay_draw__Sheet * t_2 = tn_alloc(sizeof(S_overlay_draw__Sheet));
t_2->f0 = v0;
t_2->f1 = t_1;
t_2->f2 = 0;
v4 = t_2;
int32_t t_3 = v3->len;
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
{
for (v5 = 0; v5 < t_4; v5++) { tn_release(m_5);
int64_t t_6 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 17616077628, t_6, v3->len);
S_overlay_draw_ShapeMark t_7 = ((S_overlay_draw_ShapeMark *)v3->p)[t_6];
v6 = t_7;
int32_t t_8 = v6.f15;
v7 = t_8;
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 17616077630, t_10, t_9->len);
int32_t t_11 = ((S_overlay_look_OverlayRow *)t_9->p)[t_10].f11;
v8 = t_11;
float t_12 = v6.f10;
tn_arr * t_13 = v0->f1;
int64_t t_14 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 17616077631, t_14, t_13->len);
float t_15 = ((S_overlay_look_OverlayStyle *)t_13->p)[t_14].f33;
v9 = (t_12 + t_15);
float t_16 = v6.f11;
tn_arr * t_17 = v0->f1;
int64_t t_18 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 17616077632, t_18, t_17->len);
float t_19 = ((S_overlay_look_OverlayStyle *)t_17->p)[t_18].f34;
v10 = (t_16 + t_19);
float t_20 = v6.f8;
float t_21 = f__beat(v0, v7, t_20, v1);
v11 = t_21;
v4->f2 = v5;
if ((v8 == 11)) {
float t_22 = f__bar_width(v0, v6);
v12 = (t_22 * (0.5f));
tn_arr * t_23 = v0->f0;
int64_t t_24 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 17616077637, t_24, t_23->len);
float t_25 = ((S_overlay_look_OverlayRow *)t_23->p)[t_24].f26;
v13 = t_25;
float t_26 = v6.f12;
float t_27 = f__within_overlay_draw(t_26);
v14 = t_27;
tn_arr * t_28 = v0->f1;
int64_t t_29 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 17616077639, t_29, t_28->len);
float t_30 = ((S_overlay_look_OverlayStyle *)t_28->p)[t_29].f32;
v15 = t_30;
tn_arr * t_31 = v0->f1;
int64_t t_32 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 17616077640, t_32, t_31->len);
int32_t t_33 = ((S_overlay_look_OverlayStyle *)t_31->p)[t_32].f14;
if ((t_33 != 0)) {
int32_t t_34 = f__behind_overlay_draw(v0, v6);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 0, ((v9 - v12) - v15), (v10 - v15), ((v9 + v12) + v15), ((v10 + v13) + v15), (0.0f), (0.0f), t_34, 0);
}
int32_t t_35 = f__bar_colour(v0, v2, v6, v14, v11);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 0, (v9 - v12), v10, ((v9 - v12) + ((v12 * (2.0f)) * v14)), (v10 + v13), (0.0f), (0.0f), t_35, 0);
continue;
}
S_overlay_look_OverlayTint t_36 = f__screen_colour(v0, v6, v11);
v16 = t_36;
int32_t t_37 = f__packed_overlay_draw(v16);
v17 = t_37;
if ((v8 == 9)) {
tn_arr * t_38 = v0->f1;
int64_t t_39 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 17616077647, t_39, t_38->len);
float t_40 = ((S_overlay_look_OverlayStyle *)t_38->p)[t_39].f30;
v18 = t_40;
tn_arr * t_41 = v0->f1;
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 17616077648, t_42, t_41->len);
float t_43 = ((S_overlay_look_OverlayStyle *)t_41->p)[t_42].f31;
v19 = t_43;
float t_44 = v6.f13;
v20 = t_44;
float t_45 = v6.f14;
v21 = t_45;
v22 = (v9 - (v20 * (0.5f)));
v23 = (v10 - (v21 * (0.5f)));
tn_arr * t_46 = v0->f0;
int64_t t_47 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 17616077654, t_47, t_46->len);
int32_t t_48 = ((S_overlay_look_OverlayRow *)t_46->p)[t_47].f3;
if ((t_48 == 7)) {
float t_49;
tn_arr * t_50 = v0->f0;
int64_t t_51 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 17616077655, t_51, t_50->len);
float t_52 = ((S_overlay_look_OverlayRow *)t_50->p)[t_51].f8;
uint8_t t_53 = ((uint8_t)tn_lt_f32(t_52, (0.0f)));
switch (t_53) {
case INT64_C(1):
{
t_49 = ((v9 - v20) - v18);
break;
}
default: {
t_49 = (v9 + v18);
break;
}
}
v22 = t_49;
float t_54;
tn_arr * t_55 = v0->f0;
int64_t t_56 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 17616077656, t_56, t_55->len);
float t_57 = ((S_overlay_look_OverlayRow *)t_55->p)[t_56].f9;
uint8_t t_58 = ((uint8_t)tn_lt_f32(t_57, (0.0f)));
switch (t_58) {
case INT64_C(1):
{
t_54 = ((v10 - v21) - v19);
break;
}
default: {
t_54 = (v10 + v19);
break;
}
}
v23 = t_54;
}
tn_arr * t_59 = v0->f1;
int64_t t_60 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 17616077658, t_60, t_59->len);
int32_t t_61 = ((S_overlay_look_OverlayStyle *)t_59->p)[t_60].f14;
if ((t_61 != 0)) {
tn_arr * t_62 = v0->f1;
int64_t t_63 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 17616077658, t_63, t_62->len);
float t_64 = ((S_overlay_look_OverlayStyle *)t_62->p)[t_63].f29;
int32_t t_65 = f__behind_overlay_draw(v0, v6);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 0, (v22 - v18), (v23 - v19), ((v22 + v20) + v18), ((v23 + v21) + v19), t_64, (0.0f), t_65, 0);
}
tn_arr * t_66 = v0->f1;
int64_t t_67 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)t_66->len, 0)) tn_panic(1, 17616077659, t_67, t_66->len);
int32_t t_68 = ((S_overlay_look_OverlayStyle *)t_66->p)[t_67].f41;
if ((t_68 != 0)) {
int32_t t_69 = f__shadow(v16);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 4, (v22 + (1.0f)), (v23 + (1.0f)), (0.0f), (0.0f), (0.0f), (0.0f), t_69, 0);
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 4, v22, v23, (0.0f), (0.0f), (0.0f), (0.0f), v17, 0);
} else {
if ((v8 == 10)) {
tn_arr * t_70 = v0->f0;
int64_t t_71 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_70->len, 0)) tn_panic(1, 17616077662, t_71, t_70->len);
float t_72 = ((S_overlay_look_OverlayRow *)t_70->p)[t_71].f18;
float t_73 = f__growth(v0, v6);
v24 = ((t_72 + t_73) * (0.5f));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 5, (v9 - v24), (v10 - v24), (v9 + v24), (v10 + v24), (0.0f), (0.0f), v17, 0);
} else {
uint8_t t_74 = (v8 == 1);
if (!t_74) {
t_74 = (v8 == 2);
}
if (t_74) {
float t_75 = f__radius_overlay_draw(v0, v6);
v25 = t_75;
if ((v25 <= (0.0f))) {
continue;
}
tn_arr * t_76 = v0->f1;
int64_t t_77 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 17616077667, t_77, t_76->len);
int32_t t_78 = ((S_overlay_look_OverlayStyle *)t_76->p)[t_77].f36;
v26 = t_78;
uint8_t t_79 = (v8 == 1);
if (!t_79) {
tn_arr * t_80 = v0->f1;
int64_t t_81 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 17616077668, t_81, t_80->len);
int32_t t_82 = ((S_overlay_look_OverlayStyle *)t_80->p)[t_81].f37;
t_79 = (t_82 != 0);
}
if (t_79) {
int32_t t_83 = f__fill_or(v0, v7, v17);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 2, v9, v10, v25, (0.0f), (0.0f), (0.0f), t_83, v26);
}
uint8_t t_84 = (v8 == 2);
if (!t_84) {
tn_arr * t_85 = v0->f1;
int64_t t_86 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 17616077669, t_86, t_85->len);
int32_t t_87 = ((S_overlay_look_OverlayStyle *)t_85->p)[t_86].f38;
t_84 = (t_87 != 0);
}
if (t_84) {
float t_88 = f__pen(v0, v7);
int32_t t_89 = f__line_or(v0, v7, v17);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 3, v9, v10, v25, (0.0f), (0.0f), t_88, t_89, v26);
}
} else {
if ((v8 == 3)) {
float t_90 = f__growth(v0, v6);
v27 = t_90;
tn_arr * t_91 = v0->f0;
int64_t t_92 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)t_91->len, 0)) tn_panic(1, 17616077672, t_92, t_91->len);
float t_93 = ((S_overlay_look_OverlayRow *)t_91->p)[t_92].f18;
v28 = ((t_93 * (0.5f)) + v27);
tn_arr * t_94 = v0->f0;
int64_t t_95 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)t_94->len, 0)) tn_panic(1, 17616077673, t_95, t_94->len);
float t_96 = ((S_overlay_look_OverlayRow *)t_94->p)[t_95].f19;
v29 = ((t_96 * (0.5f)) + v27);
tn_arr * t_97 = v0->f1;
int64_t t_98 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 17616077674, t_98, t_97->len);
float t_99 = ((S_overlay_look_OverlayStyle *)t_97->p)[t_98].f29;
v30 = t_99;
tn_arr * t_100 = v0->f1;
int64_t t_101 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 17616077675, t_101, t_100->len);
int32_t t_102 = ((S_overlay_look_OverlayStyle *)t_100->p)[t_101].f37;
if ((t_102 != 0)) {
int32_t t_103 = f__fill_or(v0, v7, v17);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 0, (v9 - v28), (v10 - v29), (v9 + v28), (v10 + v29), v30, (0.0f), t_103, 0);
}
tn_arr * t_104 = v0->f1;
int64_t t_105 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)t_104->len, 0)) tn_panic(1, 17616077676, t_105, t_104->len);
int32_t t_106 = ((S_overlay_look_OverlayStyle *)t_104->p)[t_105].f38;
if ((t_106 != 0)) {
float t_107 = f__pen(v0, v7);
int32_t t_108 = f__line_or(v0, v7, v17);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_draw(v4, 1, (v9 - v28), (v10 - v29), (v9 + v28), (v10 + v29), v30, t_107, t_108, 0);
}
}
}
}
}
}
tn_release(m_5);
}
tn_side_exit(&sv0);
tn_arr * t_109 = v4->f1;
return t_109;
}
static tn_str * f__number_overlay_draw(float v0) {
tn_str * t_1 = f_places_json_tree(((double)v0), 3);
return t_1;
}
static inline int64_t f__unsigned(int32_t v0) {
return (((int64_t)((int64_t)v0)) & INT64_C(4294967295));
}
static tn_str * f__member_overlay_draw(tn_str * v0, uint8_t v1, int32_t v2) {
if ((!v1)) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
return ((tn_str *)&s_1);
}
static const struct { int32_t len; char d[3]; } s_2 = { 2, { 44,34,0 } };
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 34,58,0 } };
int64_t t_4 = f__unsigned(v2);
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, t_4);
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v0, ((tn_str *)&s_3), t_6 }, 4);
return t_7;
}
static tn_str * f_plan_overlay_draw(S_overlay_draw_Definitions * v0, float v1, S_overlay_draw_Stops * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
S_overlay_draw_ShapeMark v8;
tn_str * v9;
int32_t v10;
uint8_t v11;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 91,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(1, 8, 17616077695);
#else
tn_arr * t_2 = tn_arr_new(1, 4, 17616077695);
#endif
((tn_str * *)t_2->p)[0] = ((tn_str *)&s_1);
v6 = t_2;
int32_t t_3 = v3->len;
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
{
for (v7 = 0; v7 < t_4; v7++) { tn_release(m_5);
int64_t t_6 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 17616077697, t_6, v3->len);
S_overlay_draw_ShapeMark t_7 = ((S_overlay_draw_ShapeMark *)v3->p)[t_6];
v8 = t_7;
int64_t t_8 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 17616077698, t_8, v4->len);
tn_str * t_9 = ((tn_str * *)v4->p)[t_8];
int32_t t_10 = v8.f15;
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v5->len, 0)) tn_panic(1, 17616077698, t_11, v5->len);
tn_str * t_12 = ((tn_str * *)v5->p)[t_11];
tn_str * t_13 = f__planned(v0, v1, v2, v8, t_9, t_12);
v9 = t_13;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)tn_streq(v9, ((tn_str *)&s_14)))) {
continue;
}
int32_t t_15 = v8.f15;
v10 = t_15;
tn_arr * t_16 = v0->f0;
int64_t t_17 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 17616077701, t_17, t_16->len);
int32_t t_18 = ((S_overlay_look_OverlayRow *)t_16->p)[t_17].f3;
v11 = (t_18 == 7);
int32_t t_19 = v6->len;
if ((t_19 > 1)) {
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 44,0 } };
tn_str * t_21 = tn_keep_str(((tn_str *)&s_20), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, &sv0);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv0);
#endif
((tn_str * *)v6->p)[v6->len++] = t_21;
}
static const struct { int32_t len; char d[7]; } s_22 = { 6, { 123,34,100,120,34,58,0 } };
tn_arr * t_23 = v0->f1;
int64_t t_24 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 17616077703, t_24, t_23->len);
float t_25 = ((S_overlay_look_OverlayStyle *)t_23->p)[t_24].f33;
tn_str * t_26 = f__number_overlay_draw(t_25);
static const struct { int32_t len; char d[7]; } s_27 = { 6, { 44,34,100,121,34,58,0 } };
tn_arr * t_28 = v0->f1;
int64_t t_29 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 17616077703, t_29, t_28->len);
float t_30 = ((S_overlay_look_OverlayStyle *)t_28->p)[t_29].f34;
tn_str * t_31 = f__number_overlay_draw(t_30);
static const struct { int32_t len; char d[13]; } s_32 = { 12, { 44,34,114,111,117,110,100,105,110,103,34,58,0 } };
tn_arr * t_33 = v0->f1;
int64_t t_34 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 17616077703, t_34, t_33->len);
float t_35 = ((S_overlay_look_OverlayStyle *)t_33->p)[t_34].f29;
tn_str * t_36 = f__number_overlay_draw(t_35);
static const struct { int32_t len; char d[2]; } s_37 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_38 = { 1, { 44,0 } };
tn_str * t_39 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), t_26, ((tn_str *)&s_27), t_31, ((tn_str *)&s_32), t_36, ((tn_str *)&s_37), v9, ((tn_str *)&s_38) }, 9);
tn_str * t_40 = tn_keep_str(t_39, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, &sv0);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv0);
#endif
((tn_str * *)v6->p)[v6->len++] = t_40;
static const struct { int32_t len; char d[7]; } s_41 = { 6, { 34,104,117,100,34,58,0 } };
tn_str * t_42 = tn_str_bool(v11);
static const struct { int32_t len; char d[6]; } s_43 = { 5, { 44,34,120,34,58,0 } };
float t_44;
uint8_t t_45 = v11;
switch (t_45) {
case INT64_C(1):
{
float t_46 = v8.f10;
t_44 = t_46;
break;
}
default: {
float t_47 = v8.f0.f0;
t_44 = t_47;
break;
}
}
tn_str * t_48 = f__number_overlay_draw(t_44);
static const struct { int32_t len; char d[6]; } s_49 = { 5, { 44,34,122,34,58,0 } };
float t_50;
uint8_t t_51 = v11;
switch (t_51) {
case INT64_C(1):
{
float t_52 = v8.f11;
t_50 = t_52;
break;
}
default: {
float t_53 = v8.f0.f2;
t_50 = t_53;
break;
}
}
tn_str * t_54 = f__number_overlay_draw(t_50);
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 125,0 } };
tn_str * t_56 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), t_42, ((tn_str *)&s_43), t_48, ((tn_str *)&s_49), t_54, ((tn_str *)&s_55) }, 7);
tn_str * t_57 = tn_keep_str(t_56, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, &sv0);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv0);
#endif
((tn_str * *)v6->p)[v6->len++] = t_57;
}
tn_release(m_5);
}
tn_side_exit(&sv0);
static const struct { int32_t len; char d[2]; } s_58 = { 1, { 93,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = ((tn_str *)&s_58);
static const struct { int32_t len; char d[1]; } s_59 = { 0, { 0 } };
tn_str * t_60 = tn_join(v6, ((tn_str *)&s_59));
return t_60;
}
static tn_str * f__planned(S_overlay_draw_Definitions * v0, float v1, S_overlay_draw_Stops * v2, S_overlay_draw_ShapeMark v3, tn_str * v4, tn_str * v5) {
int32_t v6;
int32_t v7;
float v8;
S_overlay_look_OverlayTint v9;
int32_t v10;
tn_str * v11;
tn_str * v12;
tn_str * v13;
float v14;
int64_t v15;
tn_str * v16;
uint8_t v17;
float v18;
tn_str * v19;
tn_str * v20;
tn_str * v21;
float v22;
int32_t t_1 = v3.f15;
v6 = t_1;
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 17616077712, t_3, t_2->len);
int32_t t_4 = ((S_overlay_look_OverlayRow *)t_2->p)[t_3].f11;
v7 = t_4;
float t_5 = v3.f8;
float t_6 = f__beat(v0, v6, t_5, v1);
v8 = t_6;
S_overlay_look_OverlayTint t_7 = f__screen_colour(v0, v3, v8);
v9 = t_7;
int32_t t_8 = f__packed_overlay_draw(v9);
v10 = t_8;
static const struct { int32_t len; char d[11]; } s_9 = { 10, { 98,97,99,107,103,114,111,117,110,100,0 } };
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 17616077716, t_11, t_10->len);
int32_t t_12 = ((S_overlay_look_OverlayStyle *)t_10->p)[t_11].f14;
int32_t t_13 = f__behind_overlay_draw(v0, v3);
tn_str * t_14 = f__member_overlay_draw(((tn_str *)&s_9), (t_12 != 0), t_13);
v11 = t_14;
if ((v7 == 9)) {
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_15)))) {
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
return ((tn_str *)&s_16);
}
static const struct { int32_t len; char d[7]; } s_17 = { 6, { 115,104,97,100,111,119,0 } };
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 17616077719, t_19, t_18->len);
int32_t t_20 = ((S_overlay_look_OverlayStyle *)t_18->p)[t_19].f41;
int32_t t_21 = f__shadow(v9);
tn_str * t_22 = f__member_overlay_draw(((tn_str *)&s_17), (t_20 != 0), t_21);
v12 = t_22;
S_json_tree_Tree * t_23 = f_text_json_tree(v4);
tn_str * t_24 = f_write_json_tree(t_23);
v13 = t_24;
static const struct { int32_t len; char d[23]; } s_25 = { 22, { 34,115,104,97,112,101,34,58,34,116,101,120,116,34,44,34,116,101,120,116,34,58,0 } };
static const struct { int32_t len; char d[9]; } s_26 = { 8, { 44,34,115,105,122,101,34,58,0 } };
tn_arr * t_27 = v0->f0;
int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 17616077721, t_28, t_27->len);
float t_29 = ((S_overlay_look_OverlayRow *)t_27->p)[t_28].f18;
tn_str * t_30 = f__number_overlay_draw(t_29);
static const struct { int32_t len; char d[10]; } s_31 = { 9, { 44,34,99,111,108,111,114,34,58,0 } };
int64_t t_32 = f__unsigned(v10);
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, t_32);
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 44,34,112,97,100,88,34,58,0 } };
tn_arr * t_36 = v0->f1;
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 17616077721, t_37, t_36->len);
float t_38 = ((S_overlay_look_OverlayStyle *)t_36->p)[t_37].f30;
tn_str * t_39 = f__number_overlay_draw(t_38);
static const struct { int32_t len; char d[9]; } s_40 = { 8, { 44,34,112,97,100,89,34,58,0 } };
tn_arr * t_41 = v0->f1;
int64_t t_42 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 17616077721, t_42, t_41->len);
float t_43 = ((S_overlay_look_OverlayStyle *)t_41->p)[t_42].f31;
tn_str * t_44 = f__number_overlay_draw(t_43);
tn_str * t_45 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), v13, ((tn_str *)&s_26), t_30, ((tn_str *)&s_31), t_34, v12, v11, ((tn_str *)&s_35), t_39, ((tn_str *)&s_40), t_44 }, 12);
return t_45;
}
if ((v7 == 11)) {
float t_46 = v3.f12;
float t_47 = f__within_overlay_draw(t_46);
v14 = t_47;
int32_t t_48 = f__bar_colour(v0, v2, v3, v14, v8);
int64_t t_49 = f__unsigned(t_48);
v15 = t_49;
static const struct { int32_t len; char d[19]; } s_50 = { 18, { 34,115,104,97,112,101,34,58,34,98,97,114,34,44,34,119,34,58,0 } };
float t_51 = f__bar_width(v0, v3);
tn_str * t_52 = f__number_overlay_draw(t_51);
static const struct { int32_t len; char d[6]; } s_53 = { 5, { 44,34,104,34,58,0 } };
tn_arr * t_54 = v0->f0;
int64_t t_55 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 17616077726, t_55, t_54->len);
float t_56 = ((S_overlay_look_OverlayRow *)t_54->p)[t_55].f26;
tn_str * t_57 = f__number_overlay_draw(t_56);
static const struct { int32_t len; char d[13]; } s_58 = { 12, { 44,34,102,114,97,99,116,105,111,110,34,58,0 } };
tn_str * t_59 = f__number_overlay_draw(v14);
static const struct { int32_t len; char d[10]; } s_60 = { 9, { 44,34,99,111,108,111,114,34,58,0 } };
_Alignas(8) char b_61[72];
tn_str * t_62 = tn_str_int_at(b_61, v15);
static const struct { int32_t len; char d[11]; } s_63 = { 10, { 44,34,98,111,114,100,101,114,34,58,0 } };
tn_arr * t_64 = v0->f1;
int64_t t_65 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 17616077726, t_65, t_64->len);
float t_66 = ((S_overlay_look_OverlayStyle *)t_64->p)[t_65].f32;
tn_str * t_67 = f__number_overlay_draw(t_66);
tn_str * t_68 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_50), t_52, ((tn_str *)&s_53), t_57, ((tn_str *)&s_58), t_59, ((tn_str *)&s_60), t_62, ((tn_str *)&s_63), t_67, v11 }, 11);
return t_68;
}
if ((v7 == 10)) {
S_json_tree_Tree * t_69 = f_text_json_tree(v5);
tn_str * t_70 = f_write_json_tree(t_69);
v16 = t_70;
static const struct { int32_t len; char d[24]; } s_71 = { 23, { 34,115,104,97,112,101,34,58,34,105,99,111,110,34,44,34,105,109,97,103,101,34,58,0 } };
static const struct { int32_t len; char d[10]; } s_72 = { 9, { 44,34,99,111,108,111,114,34,58,0 } };
int64_t t_73 = f__unsigned(v10);
_Alignas(8) char b_74[72];
tn_str * t_75 = tn_str_int_at(b_74, t_73);
static const struct { int32_t len; char d[9]; } s_76 = { 8, { 44,34,115,105,122,101,34,58,0 } };
tn_arr * t_77 = v0->f0;
int64_t t_78 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 17616077730, t_78, t_77->len);
float t_79 = ((S_overlay_look_OverlayRow *)t_77->p)[t_78].f18;
float t_80 = f__growth(v0, v3);
tn_str * t_81 = f__number_overlay_draw((t_79 + t_80));
tn_str * t_82 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_71), v16, ((tn_str *)&s_72), t_75, ((tn_str *)&s_76), t_81 }, 6);
return t_82;
}
uint8_t t_83 = (v7 == 1);
if (!t_83) {
t_83 = (v7 == 2);
}
v17 = t_83;
uint8_t t_84 = (!v17);
if (t_84) {
t_84 = (v7 != 3);
}
if (t_84) {
static const struct { int32_t len; char d[1]; } s_85 = { 0, { 0 } };
return ((tn_str *)&s_85);
}
float t_86 = f__radius_overlay_draw(v0, v3);
v18 = t_86;
uint8_t t_87 = v17;
if (t_87) {
t_87 = (v18 <= (0.0f));
}
if (t_87) {
static const struct { int32_t len; char d[1]; } s_88 = { 0, { 0 } };
return ((tn_str *)&s_88);
}
static const struct { int32_t len; char d[5]; } s_89 = { 4, { 102,105,108,108,0 } };
tn_arr * t_90 = v0->f1;
int64_t t_91 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 17616077736, t_91, t_90->len);
int32_t t_92 = ((S_overlay_look_OverlayStyle *)t_90->p)[t_91].f37;
uint8_t t_93 = (t_92 != 0);
if (!t_93) {
t_93 = (v7 == 1);
}
int32_t t_94 = f__fill_or(v0, v6, v10);
tn_str * t_95 = f__member_overlay_draw(((tn_str *)&s_89), t_93, t_94);
v19 = t_95;
static const struct { int32_t len; char d[5]; } s_96 = { 4, { 108,105,110,101,0 } };
tn_arr * t_97 = v0->f1;
int64_t t_98 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 17616077737, t_98, t_97->len);
int32_t t_99 = ((S_overlay_look_OverlayStyle *)t_97->p)[t_98].f38;
uint8_t t_100 = (t_99 != 0);
if (!t_100) {
t_100 = (v7 == 2);
}
int32_t t_101 = f__line_or(v0, v6, v10);
tn_str * t_102 = f__member_overlay_draw(((tn_str *)&s_96), t_100, t_101);
v20 = t_102;
static const struct { int32_t len; char d[14]; } s_103 = { 13, { 44,34,116,104,105,99,107,110,101,115,115,34,58,0 } };
float t_104 = f__pen(v0, v6);
tn_str * t_105 = f__number_overlay_draw(t_104);
tn_str * t_106 = tn_concat_n((tn_str *[]){ v19, v20, ((tn_str *)&s_103), t_105 }, 4);
v21 = t_106;
if (v17) {
static const struct { int32_t len; char d[27]; } s_107 = { 26, { 34,115,104,97,112,101,34,58,34,99,105,114,99,108,101,34,44,34,114,97,100,105,117,115,34,58,0 } };
tn_str * t_108 = f__number_overlay_draw(v18);
static const struct { int32_t len; char d[13]; } s_109 = { 12, { 44,34,115,101,103,109,101,110,116,115,34,58,0 } };
tn_arr * t_110 = v0->f1;
int64_t t_111 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_110->len, 0)) tn_panic(1, 17616077739, t_111, t_110->len);
int32_t t_112 = ((S_overlay_look_OverlayStyle *)t_110->p)[t_111].f36;
_Alignas(8) char b_113[72];
tn_str * t_114 = tn_str_int_at(b_113, t_112);
tn_str * t_115 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_107), t_108, ((tn_str *)&s_109), t_114, v21 }, 5);
return t_115;
}
float t_116 = f__growth(v0, v3);
v22 = t_116;
static const struct { int32_t len; char d[20]; } s_117 = { 19, { 34,115,104,97,112,101,34,58,34,114,101,99,116,34,44,34,119,34,58,0 } };
tn_arr * t_118 = v0->f0;
int64_t t_119 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)t_118->len, 0)) tn_panic(1, 17616077741, t_119, t_118->len);
float t_120 = ((S_overlay_look_OverlayRow *)t_118->p)[t_119].f18;
tn_str * t_121 = f__number_overlay_draw((t_120 + ((2.0f) * v22)));
static const struct { int32_t len; char d[6]; } s_122 = { 5, { 44,34,104,34,58,0 } };
tn_arr * t_123 = v0->f0;
int64_t t_124 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)t_123->len, 0)) tn_panic(1, 17616077741, t_124, t_123->len);
float t_125 = ((S_overlay_look_OverlayRow *)t_123->p)[t_124].f19;
tn_str * t_126 = f__number_overlay_draw((t_125 + ((2.0f) * v22)));
tn_str * t_127 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_117), t_121, ((tn_str *)&s_122), t_126, v21 }, 5);
return t_127;
}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static tn_str * f_escape_from(tn_str * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 34,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(1, 8, 11341398123);
#else
tn_arr * t_2 = tn_arr_new(1, 4, 11341398123);
#endif
((tn_str * *)t_2->p)[0] = ((tn_str *)&s_1);
v2 = t_2;
v3 = 0;
int32_t t_3 = v0->len;
v4 = t_3;
int32_t t_4 = v4;
{
for (v5 = v1; v5 < t_4; v5++) { 
int64_t t_5 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 11341398127, t_5, v0->len);
int32_t t_6 = (uint8_t)v0->d[t_5];
v6 = t_6;
uint8_t t_7 = (v6 < 32);
if (!t_7) {
t_7 = (v6 == 34);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v6 == 92);
}
if (t_8) {
if ((v3 < v5)) {
tn_str * t_9 = tn_slice(v0, v3, (int64_t)v5, 11341398129);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = t_9;
}
v3 = (v5 + 1);
if ((v6 == 34)) {
static const struct { int32_t len; char d[3]; } s_10 = { 2, { 92,34,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_10);
} else {
if ((v6 == 92)) {
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 92,92,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_11);
} else {
if ((v6 == 10)) {
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 92,110,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_12);
} else {
if ((v6 == 9)) {
static const struct { int32_t len; char d[3]; } s_13 = { 2, { 92,116,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_13);
} else {
if ((v6 == 13)) {
static const struct { int32_t len; char d[3]; } s_14 = { 2, { 92,114,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_14);
} else {
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 92,117,48,48,0 } };
static const struct { int32_t len; char d[17]; } s_16 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_17 = (int64_t)(v6 >> (4 & 31));
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)((tn_str *)&s_16)->len, 0)) tn_panic(1, 11341398142, t_17, ((tn_str *)&s_16)->len);
int32_t t_18 = (uint8_t)((tn_str *)&s_16)->d[t_17];
tn_str * t_19 = tn_chr(t_18, 11341398142);
static const struct { int32_t len; char d[17]; } s_20 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_21 = (int64_t)(v6 & 15);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)((tn_str *)&s_20)->len, 0)) tn_panic(1, 11341398142, t_21, ((tn_str *)&s_20)->len);
int32_t t_22 = (uint8_t)((tn_str *)&s_20)->d[t_21];
tn_str * t_23 = tn_chr(t_22, 11341398142);
tn_str * t_24 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_15), t_19, t_23 }, 3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
}
}
}
}
}
}
}

}

if ((v3 < v4)) {
tn_str * t_25 = tn_slice(v0, v3, (int64_t)v4, 11341398146);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = t_25;
}
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 34,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_26);
static const struct { int32_t len; char d[1]; } s_27 = { 0, { 0 } };
tn_str * t_28 = tn_join(v2, ((tn_str *)&s_27));
return t_28;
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
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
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
typedef struct ShapeFrame { vec3 right; vec3 up; float time; int32_t few; int32_t cells; int32_t plan; int32_t ground; } ShapeFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShapeFrame) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(ShapeFrame) == 4);
FL_STATIC_ASSERT(offsetof(ShapeFrame, right) == 0);
FL_STATIC_ASSERT(offsetof(ShapeFrame, up) == 12);
FL_STATIC_ASSERT(offsetof(ShapeFrame, time) == 24);
FL_STATIC_ASSERT(offsetof(ShapeFrame, few) == 28);
FL_STATIC_ASSERT(offsetof(ShapeFrame, cells) == 32);
FL_STATIC_ASSERT(offsetof(ShapeFrame, plan) == 36);
FL_STATIC_ASSERT(offsetof(ShapeFrame, ground) == 40);
typedef struct PlaceRules { float reach; float size; int32_t needs; int32_t own_ground; int32_t player; int32_t slope; int32_t w; int32_t h; } PlaceRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceRules) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceRules) == 4);
FL_STATIC_ASSERT(offsetof(PlaceRules, reach) == 0);
FL_STATIC_ASSERT(offsetof(PlaceRules, size) == 4);
FL_STATIC_ASSERT(offsetof(PlaceRules, needs) == 8);
FL_STATIC_ASSERT(offsetof(PlaceRules, own_ground) == 12);
FL_STATIC_ASSERT(offsetof(PlaceRules, player) == 16);
FL_STATIC_ASSERT(offsetof(PlaceRules, slope) == 20);
FL_STATIC_ASSERT(offsetof(PlaceRules, w) == 24);
FL_STATIC_ASSERT(offsetof(PlaceRules, h) == 28);
typedef struct ShapeMark { vec3 pos; float to_x; float to_z; float area_x; float area_z; float area_w; float area_h; float radius; float alpha; float age; float screen_x; float screen_y; float share; float text_w; float text_h; int32_t item; int32_t kin; int32_t owner; int32_t ok; int32_t popup; int32_t typed; int32_t structure; int32_t foot_w; int32_t foot_h; int32_t from; int32_t count; int32_t reaches; } ShapeMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShapeMark) == 116);
FL_STATIC_ASSERT(FL_ALIGNOF(ShapeMark) == 4);
FL_STATIC_ASSERT(offsetof(ShapeMark, pos) == 0);
FL_STATIC_ASSERT(offsetof(ShapeMark, to_x) == 12);
FL_STATIC_ASSERT(offsetof(ShapeMark, to_z) == 16);
FL_STATIC_ASSERT(offsetof(ShapeMark, area_x) == 20);
FL_STATIC_ASSERT(offsetof(ShapeMark, area_z) == 24);
FL_STATIC_ASSERT(offsetof(ShapeMark, area_w) == 28);
FL_STATIC_ASSERT(offsetof(ShapeMark, area_h) == 32);
FL_STATIC_ASSERT(offsetof(ShapeMark, radius) == 36);
FL_STATIC_ASSERT(offsetof(ShapeMark, alpha) == 40);
FL_STATIC_ASSERT(offsetof(ShapeMark, age) == 44);
FL_STATIC_ASSERT(offsetof(ShapeMark, screen_x) == 48);
FL_STATIC_ASSERT(offsetof(ShapeMark, screen_y) == 52);
FL_STATIC_ASSERT(offsetof(ShapeMark, share) == 56);
FL_STATIC_ASSERT(offsetof(ShapeMark, text_w) == 60);
FL_STATIC_ASSERT(offsetof(ShapeMark, text_h) == 64);
FL_STATIC_ASSERT(offsetof(ShapeMark, item) == 68);
FL_STATIC_ASSERT(offsetof(ShapeMark, kin) == 72);
FL_STATIC_ASSERT(offsetof(ShapeMark, owner) == 76);
FL_STATIC_ASSERT(offsetof(ShapeMark, ok) == 80);
FL_STATIC_ASSERT(offsetof(ShapeMark, popup) == 84);
FL_STATIC_ASSERT(offsetof(ShapeMark, typed) == 88);
FL_STATIC_ASSERT(offsetof(ShapeMark, structure) == 92);
FL_STATIC_ASSERT(offsetof(ShapeMark, foot_w) == 96);
FL_STATIC_ASSERT(offsetof(ShapeMark, foot_h) == 100);
FL_STATIC_ASSERT(offsetof(ShapeMark, from) == 104);
FL_STATIC_ASSERT(offsetof(ShapeMark, count) == 108);
FL_STATIC_ASSERT(offsetof(ShapeMark, reaches) == 112);
typedef struct ShapeCorner { float x; float y; float z; float u; float v; int32_t colour; } ShapeCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShapeCorner) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ShapeCorner) == 4);
FL_STATIC_ASSERT(offsetof(ShapeCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(ShapeCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(ShapeCorner, z) == 8);
FL_STATIC_ASSERT(offsetof(ShapeCorner, u) == 12);
FL_STATIC_ASSERT(offsetof(ShapeCorner, v) == 16);
FL_STATIC_ASSERT(offsetof(ShapeCorner, colour) == 20);
typedef struct ScreenPiece { float x0; float y0; float x1; float y1; float round; float thick; int32_t colour; int32_t kind; int32_t sides; int32_t mark; } ScreenPiece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenPiece) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenPiece) == 4);
FL_STATIC_ASSERT(offsetof(ScreenPiece, x0) == 0);
FL_STATIC_ASSERT(offsetof(ScreenPiece, y0) == 4);
FL_STATIC_ASSERT(offsetof(ScreenPiece, x1) == 8);
FL_STATIC_ASSERT(offsetof(ScreenPiece, y1) == 12);
FL_STATIC_ASSERT(offsetof(ScreenPiece, round) == 16);
FL_STATIC_ASSERT(offsetof(ScreenPiece, thick) == 20);
FL_STATIC_ASSERT(offsetof(ScreenPiece, colour) == 24);
FL_STATIC_ASSERT(offsetof(ScreenPiece, kind) == 28);
FL_STATIC_ASSERT(offsetof(ScreenPiece, sides) == 32);
FL_STATIC_ASSERT(offsetof(ScreenPiece, mark) == 36);
typedef struct Stop { float from; OverlayTint colour; } Stop; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop) == 4);
FL_STATIC_ASSERT(offsetof(Stop, from) == 0);
FL_STATIC_ASSERT(offsetof(Stop, colour) == 4);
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
#ifndef FL_TYPE_fl_arr_u16
#define FL_TYPE_fl_arr_u16
typedef struct { uint16_t *ptr; int64_t len; } fl_arr_u16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__void
#define FL_TYPE_fl_fn_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_OverlayStyle
#define FL_TYPE_fl_arr_OverlayStyle
typedef struct { OverlayStyle *ptr; int64_t len; } fl_arr_OverlayStyle;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayStyle) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayEvent
#define FL_TYPE_fl_arr_OverlayEvent
typedef struct { OverlayEvent *ptr; int64_t len; } fl_arr_OverlayEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OverlayTint
#define FL_TYPE_fl_arr_OverlayTint
typedef struct { OverlayTint *ptr; int64_t len; } fl_arr_OverlayTint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayTint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShapeMark
#define FL_TYPE_fl_arr_ShapeMark
typedef struct { ShapeMark *ptr; int64_t len; } fl_arr_ShapeMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShapeMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShapeCorner
#define FL_TYPE_fl_arr_ShapeCorner
typedef struct { ShapeCorner *ptr; int64_t len; } fl_arr_ShapeCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShapeCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenPiece
#define FL_TYPE_fl_arr_ScreenPiece
typedef struct { ScreenPiece *ptr; int64_t len; } fl_arr_ScreenPiece;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenPiece) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop
#define FL_TYPE_fl_arr_Stop
typedef struct { Stop *ptr; int64_t len; } fl_arr_Stop;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop) == FL_ALIGNOF(int64_t));
#endif
void nemi_fdg_overlay_world(fl_arr_OverlayRow rows, fl_arr_OverlayStyle style, fl_arr_OverlayEvent event, fl_arr_OverlayTint players, ShapeFrame frame, PlaceRules rules, fl_arr_u8 flags, fl_arr_u16 blocked, fl_arr_u16 slope, fl_arr_i16 field, fl_arr_long amount, fl_arr_u8 creep, fl_arr_u8 land, fl_arr_i16 region, fl_arr_u8 seen, fl_arr_vec3 bases, fl_arr_u8 kin, fl_arr_ShapeMark marks, fl_arr_vec3 points, fl_arr_f32 uv, fl_arr_ShapeCorner room, fl_fn_int_int__void take, fl_fn_f32_f32__f32 height);
bool nemi_fdg_overlay_cell(int32_t what, int32_t x, int32_t y, PlaceRules rules, fl_arr_u8 flags, fl_arr_u16 blocked, fl_arr_u16 slope, fl_arr_i16 field, fl_arr_long amount, fl_arr_u8 creep, fl_arr_u8 land, fl_arr_i16 region, fl_arr_u8 seen, fl_arr_vec3 bases, fl_arr_u8 kin);
fl_arr_ScreenPiece nemi_fdg_overlay_screen(fl_arr_OverlayRow rows, fl_arr_OverlayStyle style, fl_arr_OverlayEvent event, fl_arr_OverlayTint players, fl_arr_Stop stops, fl_arr_int stops_from, float time, fl_arr_ShapeMark marks);
fl_str nemi_fdg_overlay_plan(fl_arr_OverlayRow rows, fl_arr_OverlayStyle style, fl_arr_OverlayEvent event, fl_arr_OverlayTint players, fl_arr_Stop stops, fl_arr_int stops_from, float time, fl_arr_ShapeMark marks, fl_arr_str texts, fl_arr_str images);
static inline S_overlay_draw_ShapeFrame fl_in_ShapeFrame(ShapeFrame v) { S_overlay_draw_ShapeFrame r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(ShapeFrame) == sizeof(S_overlay_draw_ShapeFrame));
static inline S_overlay_draw_PlaceRules fl_in_PlaceRules(PlaceRules v) { S_overlay_draw_PlaceRules r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PlaceRules) == sizeof(S_overlay_draw_PlaceRules));
static float fl_tramp_4ff75b80(void *self, float b0, float b1) {
	float r = ((float (*)(void *, float, float))((void **)self)[1])(((void **)self)[2], (float)(b0), (float)(b1));
	return (float)(r);
}
static void fl_tramp_9e63f27b(void *self, int32_t b0, int32_t b1) {
	((void (*)(void *, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1));
}
__attribute__((visibility("default"))) void nemi_fdg_overlay_world(fl_arr_OverlayRow fl_a0, fl_arr_OverlayStyle fl_a1, fl_arr_OverlayEvent fl_a2, fl_arr_OverlayTint fl_a3, ShapeFrame fl_a4, PlaceRules fl_a5, fl_arr_u8 fl_a6, fl_arr_u16 fl_a7, fl_arr_u16 fl_a8, fl_arr_i16 fl_a9, fl_arr_long fl_a10, fl_arr_u8 fl_a11, fl_arr_u8 fl_a12, fl_arr_i16 fl_a13, fl_arr_u8 fl_a14, fl_arr_vec3 fl_a15, fl_arr_u8 fl_a16, fl_arr_ShapeMark fl_a17, fl_arr_vec3 fl_a18, fl_arr_f32 fl_a19, fl_arr_ShapeCorner fl_a20, fl_fn_int_int__void fl_a21, fl_fn_f32_f32__f32 fl_a22) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_look_OverlayRow));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_overlay_look_OverlayStyle));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_overlay_look_OverlayEvent));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_overlay_look_OverlayTint));
		S_overlay_draw_ShapeFrame q4 = fl_in_ShapeFrame(fl_a4);
		S_overlay_draw_PlaceRules q5 = fl_in_PlaceRules(fl_a5);
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(uint16_t));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(uint16_t));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(int16_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(int64_t));
		tn_arr * q11 = tn_lib_view((fl_a11).ptr, (fl_a11).len, sizeof(uint8_t));
		tn_arr * q12 = tn_lib_view((fl_a12).ptr, (fl_a12).len, sizeof(uint8_t));
		tn_arr * q13 = tn_lib_view((fl_a13).ptr, (fl_a13).len, sizeof(int16_t));
		tn_arr * q14 = tn_lib_view((fl_a14).ptr, (fl_a14).len, sizeof(uint8_t));
		tn_arr * q15 = tn_lib_view((fl_a15).ptr, (fl_a15).len, sizeof(S_vec3));
		tn_arr * q16 = tn_lib_view((fl_a16).ptr, (fl_a16).len, sizeof(uint8_t));
		tn_arr * q17 = tn_lib_view((fl_a17).ptr, (fl_a17).len, sizeof(S_overlay_draw_ShapeMark));
		tn_arr * q18 = tn_lib_view((fl_a18).ptr, (fl_a18).len, sizeof(S_vec3));
		tn_arr * q19 = tn_lib_view((fl_a19).ptr, (fl_a19).len, sizeof(float));
		tn_arr * q20 = tn_lib_view((fl_a20).ptr, (fl_a20).len, sizeof(S_overlay_draw_ShapeCorner));
		void * q21 = tn_lib_closure((void *)fl_tramp_9e63f27b, (void *)(fl_a21).fn, (fl_a21).ctx);
		void * q22 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a22).fn, (fl_a22).ctx);
		f_world_view_overlay_shapes(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15, q16, q17, q18, q19, q20, q21, q22);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_overlay_cell(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2, PlaceRules fl_a3, fl_arr_u8 fl_a4, fl_arr_u16 fl_a5, fl_arr_u16 fl_a6, fl_arr_i16 fl_a7, fl_arr_long fl_a8, fl_arr_u8 fl_a9, fl_arr_u8 fl_a10, fl_arr_i16 fl_a11, fl_arr_u8 fl_a12, fl_arr_vec3 fl_a13, fl_arr_u8 fl_a14) {
	tn_lib_frame fr;
	volatile bool r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		S_overlay_draw_PlaceRules q3 = fl_in_PlaceRules(fl_a3);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(uint16_t));
		tn_arr * q6 = tn_lib_view((fl_a6).ptr, (fl_a6).len, sizeof(uint16_t));
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(int16_t));
		tn_arr * q8 = tn_lib_view((fl_a8).ptr, (fl_a8).len, sizeof(int64_t));
		tn_arr * q9 = tn_lib_view((fl_a9).ptr, (fl_a9).len, sizeof(uint8_t));
		tn_arr * q10 = tn_lib_view((fl_a10).ptr, (fl_a10).len, sizeof(uint8_t));
		tn_arr * q11 = tn_lib_view((fl_a11).ptr, (fl_a11).len, sizeof(int16_t));
		tn_arr * q12 = tn_lib_view((fl_a12).ptr, (fl_a12).len, sizeof(uint8_t));
		tn_arr * q13 = tn_lib_view((fl_a13).ptr, (fl_a13).len, sizeof(S_vec3));
		tn_arr * q14 = tn_lib_view((fl_a14).ptr, (fl_a14).len, sizeof(uint8_t));
		uint8_t x = f_cell_view_overlay_shapes(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14);
		tn_lib_ok();
		r = ((x) != 0);
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_arr_ScreenPiece nemi_fdg_overlay_screen(fl_arr_OverlayRow fl_a0, fl_arr_OverlayStyle fl_a1, fl_arr_OverlayEvent fl_a2, fl_arr_OverlayTint fl_a3, fl_arr_Stop fl_a4, fl_arr_int fl_a5, float fl_a6, fl_arr_ShapeMark fl_a7) {
	tn_lib_frame fr;
	volatile fl_arr_ScreenPiece r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_look_OverlayRow));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_overlay_look_OverlayStyle));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_overlay_look_OverlayEvent));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_overlay_look_OverlayTint));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_look_Stop));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		float q6 = (float)(fl_a6);
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(S_overlay_draw_ShapeMark));
		tn_arr * x = f_screen_view_overlay_shapes(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		r = (fl_arr_ScreenPiece){ (ScreenPiece *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_overlay_plan(fl_arr_OverlayRow fl_a0, fl_arr_OverlayStyle fl_a1, fl_arr_OverlayEvent fl_a2, fl_arr_OverlayTint fl_a3, fl_arr_Stop fl_a4, fl_arr_int fl_a5, float fl_a6, fl_arr_ShapeMark fl_a7, fl_arr_str fl_a8, fl_arr_str fl_a9) {
	tn_lib_frame fr;
	volatile fl_str r;
	memset((void *)&r, 0, sizeof r);
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_overlay_look_OverlayRow));
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_overlay_look_OverlayStyle));
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_overlay_look_OverlayEvent));
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(S_overlay_look_OverlayTint));
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_look_Stop));
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		float q6 = (float)(fl_a6);
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(S_overlay_draw_ShapeMark));
		tn_arr * q8 = tn_lib_strs((fl_a8).ptr, (fl_a8).len);
		tn_arr * q9 = tn_lib_strs((fl_a9).ptr, (fl_a9).len);
		tn_str * x = f_plan_view_overlay_shapes(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
	return r;
}
