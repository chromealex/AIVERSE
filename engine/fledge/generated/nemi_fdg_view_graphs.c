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
typedef struct S_game_data__Reader S_game_data__Reader;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_reflect_Reader S_reflect_Reader;
typedef struct S_fx_effect_Triple S_fx_effect_Triple;
typedef struct S_fx_effect_Paint S_fx_effect_Paint;
typedef struct S_fx_effect_Key S_fx_effect_Key;
typedef struct S_fx_effect_ColourKey S_fx_effect_ColourKey;
typedef struct S_fx_effect_Range S_fx_effect_Range;
typedef struct S_fx_effect_Burst S_fx_effect_Burst;
typedef struct S_fx_effect_Noise S_fx_effect_Noise;
typedef struct S_fx_effect_Plane S_fx_effect_Plane;
typedef struct S_fx_effect_Distances S_fx_effect_Distances;
typedef struct S_fx_effect_Collision S_fx_effect_Collision;
typedef struct S_fx_effect_SubEmitter S_fx_effect_SubEmitter;
typedef struct S_fx_effect_Trail S_fx_effect_Trail;
typedef struct S_fx_effect_Light S_fx_effect_Light;
typedef struct S_fx_effect_BySpeed S_fx_effect_BySpeed;
typedef struct S_fx_effect_VelocityOverLife S_fx_effect_VelocityOverLife;
typedef struct S_fx_effect_Force S_fx_effect_Force;
typedef struct S_fx_effect_Limits S_fx_effect_Limits;
typedef struct S_fx_effect_Inherit S_fx_effect_Inherit;
typedef struct S_fx_effect_Sphere S_fx_effect_Sphere;
typedef struct S_fx_effect_Trigger S_fx_effect_Trigger;
typedef struct S_fx_effect_Emitter S_fx_effect_Emitter;
typedef struct S_fx_effect_ForceField S_fx_effect_ForceField;
typedef struct S_fx_effect_MaterialTrack S_fx_effect_MaterialTrack;
typedef struct S_fx_effect_Model S_fx_effect_Model;
typedef struct S_fx_effect_Effect S_fx_effect_Effect;
typedef struct S_fx_write_Out S_fx_write_Out;
typedef struct S_graph_on_card_Sums S_graph_on_card_Sums;
typedef struct S_graph_play_Named S_graph_play_Named;
typedef struct S_graph_play_Play S_graph_play_Play;
typedef struct { int32_t tag; } tn_enum;
struct S_game_data_TextSpot { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data_TextSpot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f3) == 12, "layout");
_Static_assert(sizeof(struct S_game_data_TextSpot) == 16, "layout");
#endif
struct S_game_rows_At { int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_At) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_At, f0) == 0, "layout");
_Static_assert(sizeof(struct S_game_rows_At) == 4, "layout");
#endif
struct S_fx_effect_Triple { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Triple) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Triple, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Triple, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Triple, f2) == 8, "layout");
_Static_assert(sizeof(struct S_fx_effect_Triple) == 12, "layout");
#endif
struct S_fx_effect_Paint { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Paint) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f3) == 12, "layout");
_Static_assert(sizeof(struct S_fx_effect_Paint) == 16, "layout");
#endif
struct S_fx_effect_Key { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Key) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Key, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Key, f1) == 4, "layout");
_Static_assert(sizeof(struct S_fx_effect_Key) == 8, "layout");
#endif
struct S_fx_effect_ColourKey { float f0; S_fx_effect_Paint f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_ColourKey) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ColourKey, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ColourKey, f1) == 4, "layout");
_Static_assert(sizeof(struct S_fx_effect_ColourKey) == 20, "layout");
#endif
struct S_fx_effect_Plane { S_fx_effect_Triple f0; S_fx_effect_Triple f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Plane) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Plane, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Plane, f1) == 12, "layout");
_Static_assert(sizeof(struct S_fx_effect_Plane) == 24, "layout");
#endif
struct S_graph_on_card_Sums { uint64_t f0; uint64_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_on_card_Sums) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_on_card_Sums, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_on_card_Sums, f1) == 8, "layout");
_Static_assert(sizeof(struct S_graph_on_card_Sums) == 16, "layout");
struct S_game_data__Reader { tn_arr * f0; tn_str * f3; tn_arr * f4; tn_arr * f6; int32_t f1; int32_t f2; int32_t f5; int32_t f7; };
_Static_assert((sizeof(struct S_game_data__Reader) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f1) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f2) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Reader, f7) == 44, "layout");
#else
struct S_game_data__Reader { tn_arr * f0; int32_t f1; int32_t f2; tn_str * f3; tn_arr * f4; int32_t f5; tn_arr * f6; int32_t f7; };
#endif
struct S_game_rows_Doc { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Doc) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f2) == 16, "layout");
struct S_reflect_Reader { tn_arr * f0; tn_str * f3; int32_t f1; int32_t f2; int32_t f4; };
_Static_assert((sizeof(struct S_reflect_Reader) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f4) == 24, "layout");
struct S_fx_effect_Range { tn_arr * f2; tn_arr * f3; float f0; float f1; };
_Static_assert((sizeof(struct S_fx_effect_Range) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f1) == 20, "layout");
struct S_fx_effect_Burst { S_fx_effect_Range * f1; float f0; int32_t f2; float f3; float f4; };
_Static_assert((sizeof(struct S_fx_effect_Burst) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f4) == 20, "layout");
struct S_fx_effect_Noise { S_fx_effect_Range * f0; tn_arr * f11; S_fx_effect_Triple f1; float f2; float f3; int32_t f4; float f5; float f6; float f8; float f9; float f10; uint8_t f7; };
_Static_assert((sizeof(struct S_fx_effect_Noise) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f11) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f7) == 60, "layout");
struct S_fx_effect_Distances { tn_arr * f3; S_fx_effect_Triple f0; float f1; int32_t f2; };
_Static_assert((sizeof(struct S_fx_effect_Distances) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f2) == 24, "layout");
struct S_fx_effect_Collision { tn_arr * f8; S_fx_effect_Distances * f13; tn_str * f14; float f1; float f2; float f3; float f4; float f5; float f6; float f9; float f11; S_fx_effect_Triple f12; uint8_t f0; uint8_t f7; uint8_t f10; };
_Static_assert((sizeof(struct S_fx_effect_Collision) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f8) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f13) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f14) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f0) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f7) == 69, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f10) == 70, "layout");
struct S_fx_effect_SubEmitter { tn_str * f1; int32_t f0; float f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; };
_Static_assert((sizeof(struct S_fx_effect_SubEmitter) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f4) == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f5) == 18, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f6) == 19, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f7) == 20, "layout");
struct S_fx_effect_Trail { tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_str * f6; float f1; float f2; int32_t f7; int32_t f8; int32_t f13; float f14; float f15; int32_t f16; int32_t f18; uint8_t f0; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f17; };
_Static_assert((sizeof(struct S_fx_effect_Trail) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f1) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f2) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f13) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f14) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f15) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f16) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f18) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f0) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f9) == 69, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f10) == 70, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f11) == 71, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f12) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f17) == 73, "layout");
struct S_fx_effect_Light { tn_arr * f9; tn_arr * f10; S_fx_effect_Paint f1; float f2; float f3; float f4; int32_t f5; uint8_t f0; uint8_t f6; uint8_t f7; uint8_t f8; };
_Static_assert((sizeof(struct S_fx_effect_Light) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f9) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f10) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f5) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f0) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f6) == 49, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f7) == 50, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f8) == 51, "layout");
#else
struct S_reflect_Reader { tn_arr * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; };
struct S_fx_effect_Range { float f0; float f1; tn_arr * f2; tn_arr * f3; };
struct S_fx_effect_Burst { float f0; S_fx_effect_Range * f1; int32_t f2; float f3; float f4; };
struct S_fx_effect_Noise { S_fx_effect_Range * f0; S_fx_effect_Triple f1; float f2; float f3; int32_t f4; float f5; float f6; float f8; float f9; float f10; tn_arr * f11; uint8_t f7; };
struct S_fx_effect_Distances { S_fx_effect_Triple f0; float f1; int32_t f2; tn_arr * f3; };
struct S_fx_effect_Collision { float f1; float f2; float f3; float f4; float f5; float f6; tn_arr * f8; float f9; float f11; S_fx_effect_Triple f12; S_fx_effect_Distances * f13; tn_str * f14; uint8_t f0; uint8_t f7; uint8_t f10; };
struct S_fx_effect_SubEmitter { int32_t f0; tn_str * f1; float f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; };
struct S_fx_effect_Trail { float f1; float f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_str * f6; int32_t f7; int32_t f8; int32_t f13; float f14; float f15; int32_t f16; int32_t f18; uint8_t f0; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f17; };
struct S_fx_effect_Light { S_fx_effect_Paint f1; float f2; float f3; float f4; int32_t f5; tn_arr * f9; tn_arr * f10; uint8_t f0; uint8_t f6; uint8_t f7; uint8_t f8; };
#endif
struct S_fx_effect_BySpeed { S_fx_effect_Range * f1; tn_arr * f2; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_BySpeed) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_BySpeed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_BySpeed, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_BySpeed, f0) == 16, "layout");
struct S_fx_effect_VelocityOverLife { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; S_fx_effect_Range * f5; S_fx_effect_Range * f6; S_fx_effect_Range * f7; S_fx_effect_Range * f9; S_fx_effect_Range * f10; S_fx_effect_Triple f8; uint8_t f0; uint8_t f4; };
_Static_assert((sizeof(struct S_fx_effect_VelocityOverLife) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f0) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f4) == 77, "layout");
#else
struct S_fx_effect_VelocityOverLife { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; S_fx_effect_Range * f5; S_fx_effect_Range * f6; S_fx_effect_Range * f7; S_fx_effect_Triple f8; S_fx_effect_Range * f9; S_fx_effect_Range * f10; uint8_t f0; uint8_t f4; };
#endif
struct S_fx_effect_Force { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; uint8_t f0; uint8_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Force) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f4) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f5) == 26, "layout");
#endif
struct S_fx_effect_Limits { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; uint8_t f0; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Limits) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f4) == 25, "layout");
#endif
struct S_fx_effect_Inherit { S_fx_effect_Range * f2; uint8_t f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Inherit) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Inherit, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Inherit, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Inherit, f1) == 9, "layout");
#endif
struct S_fx_effect_Sphere { S_fx_effect_Triple f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Sphere) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Sphere, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Sphere, f1) == 12, "layout");
#endif
struct S_fx_effect_Trigger { tn_arr * f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; float f6; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Trigger) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f0) == 28, "layout");
struct S_fx_effect_Emitter { tn_str * f3; S_fx_effect_Range * f11; S_fx_effect_Range * f12; S_fx_effect_Range * f13; S_fx_effect_Range * f16; S_fx_effect_Range * f17; S_fx_effect_Range * f18; S_fx_effect_Range * f19; S_fx_effect_Range * f20; S_fx_effect_Range * f26; tn_arr * f28; tn_arr * f29; S_fx_effect_Range * f31; tn_arr * f33; tn_arr * f34; tn_arr * f36; S_fx_effect_Range * f41; S_fx_effect_Range * f42; S_fx_effect_Range * f43; tn_arr * f44; tn_arr * f45; S_fx_effect_Noise * f46; S_fx_effect_Range * f48; S_fx_effect_Collision * f54; tn_arr * f55; S_fx_effect_Trail * f56; S_fx_effect_Light * f57; tn_str * f62; S_fx_effect_Range * f73; S_fx_effect_Range * f74; S_fx_effect_Range * f76; S_fx_effect_Range * f77; S_fx_effect_Range * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; S_fx_effect_Range * f84; S_fx_effect_Range * f85; S_fx_effect_BySpeed * f86; S_fx_effect_VelocityOverLife * f87; S_fx_effect_Force * f88; S_fx_effect_Limits * f89; S_fx_effect_Inherit * f93; S_fx_effect_BySpeed * f94; S_fx_effect_Range * f97; S_fx_effect_Range * f98; tn_arr * f101; tn_arr * f108; S_fx_effect_Trigger * f110; int32_t f0; int32_t f4; int32_t f5; float f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; float f14; S_fx_effect_Triple f21; float f22; int32_t f23; float f24; S_fx_effect_Triple f25; float f27; int32_t f30; S_fx_effect_Triple f32; int32_t f39; S_fx_effect_Triple f40; float f47; float f49; float f50; float f51; S_fx_effect_Triple f53; float f59; float f60; int32_t f61; S_fx_effect_Triple f63; float f64; float f65; float f66; float f68; int32_t f69; float f70; float f71; float f90; float f95; int32_t f96; float f99; float f100; S_fx_effect_Triple f102; float f103; int32_t f104; int32_t f105; float f106; float f107; uint8_t f1; uint8_t f2; uint8_t f15; uint8_t f35; uint8_t f37; uint8_t f38; uint8_t f52; uint8_t f58; uint8_t f67; uint8_t f72; uint8_t f75; uint8_t f83; uint8_t f91; uint8_t f92; uint8_t f109; };
_Static_assert((sizeof(struct S_fx_effect_Emitter) + 7) / 8 == 82, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f11) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f12) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f13) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f16) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f17) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f18) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f19) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f20) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f26) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f28) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f29) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f31) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f33) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f34) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f36) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f41) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f42) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f43) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f44) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f45) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f46) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f48) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f54) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f55) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f56) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f57) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f62) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f73) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f74) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f76) == 240, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f77) == 248, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f78) == 256, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f79) == 264, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f80) == 272, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f81) == 280, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f82) == 288, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f84) == 296, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f85) == 304, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f86) == 312, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f87) == 320, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f88) == 328, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f89) == 336, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f93) == 344, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f94) == 352, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f97) == 360, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f98) == 368, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f101) == 376, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f108) == 384, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f110) == 392, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f0) == 400, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f4) == 404, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f5) == 408, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f6) == 412, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f7) == 416, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f8) == 420, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f9) == 424, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f10) == 428, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f14) == 432, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f21) == 436, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f22) == 448, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f23) == 452, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f24) == 456, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f25) == 460, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f27) == 472, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f30) == 476, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f32) == 480, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f39) == 492, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f40) == 496, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f47) == 508, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f49) == 512, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f50) == 516, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f51) == 520, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f53) == 524, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f59) == 536, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f60) == 540, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f61) == 544, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f63) == 548, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f64) == 560, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f65) == 564, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f66) == 568, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f68) == 572, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f69) == 576, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f70) == 580, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f71) == 584, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f90) == 588, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f95) == 592, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f96) == 596, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f99) == 600, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f100) == 604, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f102) == 608, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f103) == 620, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f104) == 624, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f105) == 628, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f106) == 632, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f107) == 636, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f1) == 640, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f2) == 641, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f15) == 642, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f35) == 643, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f37) == 644, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f38) == 645, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f52) == 646, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f58) == 647, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f67) == 648, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f72) == 649, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f75) == 650, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f83) == 651, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f91) == 652, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f92) == 653, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f109) == 654, "layout");
#else
struct S_fx_effect_Emitter { int32_t f0; tn_str * f3; int32_t f4; int32_t f5; float f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; S_fx_effect_Range * f11; S_fx_effect_Range * f12; S_fx_effect_Range * f13; float f14; S_fx_effect_Range * f16; S_fx_effect_Range * f17; S_fx_effect_Range * f18; S_fx_effect_Range * f19; S_fx_effect_Range * f20; S_fx_effect_Triple f21; float f22; int32_t f23; float f24; S_fx_effect_Triple f25; S_fx_effect_Range * f26; float f27; tn_arr * f28; tn_arr * f29; int32_t f30; S_fx_effect_Range * f31; S_fx_effect_Triple f32; tn_arr * f33; tn_arr * f34; tn_arr * f36; int32_t f39; S_fx_effect_Triple f40; S_fx_effect_Range * f41; S_fx_effect_Range * f42; S_fx_effect_Range * f43; tn_arr * f44; tn_arr * f45; S_fx_effect_Noise * f46; float f47; S_fx_effect_Range * f48; float f49; float f50; float f51; S_fx_effect_Triple f53; S_fx_effect_Collision * f54; tn_arr * f55; S_fx_effect_Trail * f56; S_fx_effect_Light * f57; float f59; float f60; int32_t f61; tn_str * f62; S_fx_effect_Triple f63; float f64; float f65; float f66; float f68; int32_t f69; float f70; float f71; S_fx_effect_Range * f73; S_fx_effect_Range * f74; S_fx_effect_Range * f76; S_fx_effect_Range * f77; S_fx_effect_Range * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; S_fx_effect_Range * f84; S_fx_effect_Range * f85; S_fx_effect_BySpeed * f86; S_fx_effect_VelocityOverLife * f87; S_fx_effect_Force * f88; S_fx_effect_Limits * f89; float f90; S_fx_effect_Inherit * f93; S_fx_effect_BySpeed * f94; float f95; int32_t f96; S_fx_effect_Range * f97; S_fx_effect_Range * f98; float f99; float f100; tn_arr * f101; S_fx_effect_Triple f102; float f103; int32_t f104; int32_t f105; float f106; float f107; tn_arr * f108; S_fx_effect_Trigger * f110; uint8_t f1; uint8_t f2; uint8_t f15; uint8_t f35; uint8_t f37; uint8_t f38; uint8_t f52; uint8_t f58; uint8_t f67; uint8_t f72; uint8_t f75; uint8_t f83; uint8_t f91; uint8_t f92; uint8_t f109; };
#endif
struct S_fx_effect_ForceField { S_fx_effect_Triple f0; float f2; float f3; float f4; S_fx_effect_Triple f5; float f6; float f7; float f8; float f9; float f10; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_ForceField) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f10) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f1) == 56, "layout");
struct S_fx_effect_MaterialTrack { tn_str * f0; tn_arr * f1; tn_arr * f4; tn_str * f5; float f2; float f3; };
_Static_assert((sizeof(struct S_fx_effect_MaterialTrack) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f3) == 36, "layout");
struct S_fx_effect_Model { tn_str * f0; tn_str * f1; tn_arr * f5; float f2; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_fx_effect_Model) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f4) == 29, "layout");
#else
struct S_fx_effect_MaterialTrack { tn_str * f0; tn_arr * f1; float f2; float f3; tn_arr * f4; tn_str * f5; };
struct S_fx_effect_Model { tn_str * f0; tn_str * f1; float f2; tn_arr * f5; uint8_t f3; uint8_t f4; };
#endif
struct S_fx_effect_Effect { tn_arr * f0; tn_arr * f1; S_fx_effect_Model * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Effect) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Effect, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Effect, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Effect, f2) == 16, "layout");
#endif
struct S_fx_write_Out { tn_arr * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_write_Out) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_write_Out, f0) == 0, "layout");
#endif
struct S_graph_play_Named { tn_str * f0; int32_t f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_play_Named) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f3) == 16, "layout");
struct S_graph_play_Play { void * f0; tn_arr * f1; int64_t f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; };
_Static_assert((sizeof(struct S_graph_play_Play) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f11) == 88, "layout");
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_afaa0ee1;
_Static_assert((sizeof(V_afaa0ee1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_afaa0ee1, f0) == 8, "layout");
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_afaa0ee1_2;
_Static_assert((sizeof(V_afaa0ee1_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_afaa0ee1_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_96;
_Static_assert((sizeof(V_93a359bc_96) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_96, f0) == 8, "layout");
typedef struct { int32_t tag; S_fx_effect_Effect * f0; } V_69a39021;
_Static_assert((sizeof(V_69a39021) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_69a39021, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_364;
_Static_assert((sizeof(V_93a359bc_364) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_364, f0) == 8, "layout");
#else
struct S_graph_play_Play { int64_t f2; void * f0; tn_arr * f1; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; };
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4;
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4_2;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_96;
typedef struct { int32_t tag; S_fx_effect_Effect * f0; } V_451337a6;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_364;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_encoding_f32_from fdg_encoding_f32_from
#define x_fdg_json_out fdg_json_out
#define x_fdg_json_text fdg_json_text
#define x_fdg_json_take fdg_json_take
#define x_fdg_reflect_f32_from fdg_reflect_f32_from
static void * f_graph_play_of(void * v0);
static tn_str * f_graph_card_fault(tn_arr * v0, int32_t v1, tn_str * v2, tn_str * v3, tn_arr * v4);
static tn_str * f_graph_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static tn_arr * f_graph_curves(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_graph_look_fault(tn_arr * v0, uint8_t v1, tn_arr * v2);
static inline int32_t f_graph_choice(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static tn_str * f_graph_choice_fault(int32_t v0);
static tn_str * f_graph_fingerprint(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6, tn_arr * v7);
static inline int32_t f_graph_take(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_graph_inputs_go_on(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__wrong_game_data(S_game_data__Reader * v0, tn_str * v1);
static inline uint8_t f__at_game_data(S_game_data__Reader * v0, int32_t v1);
static void f__skip_game_data(S_game_data__Reader * v0);
static inline uint8_t f__digit_game_data(int32_t v0);
static inline int32_t f__hex_game_data(int32_t v0);
static void f__give_game_data(S_game_data__Reader * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static inline uint8_t f__string_game_data(S_game_data__Reader * v0, int32_t v1);
static inline uint8_t f__escaped_string(S_game_data__Reader * v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f__word_game_data(S_game_data__Reader * v0, tn_str * v1);
static inline uint8_t f__value_game_data(S_game_data__Reader * v0);
static inline uint8_t f__many_game_data(S_game_data__Reader * v0, int32_t v1);
static tn_arr * f_bytes_of_game_data(tn_str * v0);
static inline int32_t f_most_rows(int32_t v0);
static tn_str * f_scan_game_data(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline double f_f32_from_bits(uint64_t v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_bits_gpu(float v0);
static inline float f_number_gpu(int64_t v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static tn_str * f_decimal_amounts(double v0, int32_t v1);
static tn_enum * f_open_game_rows(tn_arr * v0);
static tn_enum * f_read_game_rows(tn_arr * v0);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_quote_json(tn_str * v0);
static void * f_writer(void);
static tn_str * f_written_json(void * v0);
static void f_put_str_json(void * v0, tn_str * v1);
static S_reflect_Reader * f_reader_reflect(tn_arr * v0);
static void f_bad_reflect(S_reflect_Reader * v0, tn_str * v1);
static inline uint8_t f_need_reflect(S_reflect_Reader * v0, int32_t v1);
static void f_done_reflect(S_reflect_Reader * v0);
static inline uint64_t f_get_reflect(S_reflect_Reader * v0, int32_t v1);
static inline int32_t f_get_int(S_reflect_Reader * v0);
static inline float f_get_f32(S_reflect_Reader * v0);
static inline uint8_t f_get_bool(S_reflect_Reader * v0);
static inline int32_t f_get_len(S_reflect_Reader * v0);
static tn_str * f_get_str(S_reflect_Reader * v0);
static tn_str * f_word_fx_effect(tn_str * v0, int32_t v1);
static S_fx_effect_Range * f_between_fx_effect(float v0, float v1);
static S_fx_effect_Range * f_only_fx_effect(float v0);
static inline S_fx_effect_Triple f_point_fx_effect(float v0, float v1, float v2);
static tn_arr * f__fade_fx_effect(void);
static tn_arr * f__line_fx_effect(float v0, float v1);
static S_fx_effect_Noise * f_noise_fx_effect(void);
static S_fx_effect_Distances * f_no_distances(void);
static S_fx_effect_Collision * f_collision_fx_effect(void);
static S_fx_effect_Trail * f_trail_fx_effect(void);
static S_fx_effect_Light * f_light_fx_effect(void);
static S_fx_effect_BySpeed * f_by_speed(void);
static S_fx_effect_VelocityOverLife * f_velocity_over_life(void);
static S_fx_effect_Trigger * f_trigger(void);
static S_fx_effect_Emitter * f_emitter_fx_effect(int32_t v0);
static S_fx_effect_Effect * f_effect_fx_effect(void);
static inline uint8_t f_curved_fx_effect(S_fx_effect_Range * v0);
static inline uint8_t f_same_fx_effect(S_fx_effect_Range * v0, float v1, float v2);
static inline uint8_t f_noisy(S_fx_effect_Noise * v0);
static tn_str * f__real_fx_write(float v0);
static tn_str * f__list_fx_write(tn_arr * v0);
static tn_str * f__pair_fx_write(tn_str * v0, tn_str * v1);
static tn_str * f__three_fx_write(S_fx_effect_Triple v0);
static tn_str * f__keys_fx_write(tn_arr * v0);
static tn_str * f__range_fx_write(S_fx_effect_Range * v0);
static tn_str * f__channel_fx_write(float v0);
static tn_str * f_colour_fx_write(S_fx_effect_Paint v0);
static tn_str * f__colours_fx_write(tn_arr * v0);
static S_fx_write_Out * f__new_fx_write(void);
static void f__put_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2);
static tn_str * f__text_fx_write(S_fx_write_Out * v0);
static void f__word_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2);
static void f__choice_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3, tn_str * v4);
static void f__number_fx_write(S_fx_write_Out * v0, tn_str * v1, float v2, float v3);
static void f__whole_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3);
static void f__flag_fx_write(S_fx_write_Out * v0, tn_str * v1, uint8_t v2, uint8_t v3);
static void f__place_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Triple v2);
static void f__between_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2, float v3, float v4);
static void f__amount_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2);
static void f__curve_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2);
static void f__gradient_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2);
static void f__names_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2);
static void f__by_speed_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2, S_fx_effect_BySpeed * v3);
static void f__bursts_fx_write(S_fx_write_Out * v0, tn_arr * v1);
static void f__start_colour_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1);
static void f__noise_fx_write(S_fx_write_Out * v0, S_fx_effect_Noise * v1);
static void f__collision_fx_write(S_fx_write_Out * v0, S_fx_effect_Collision * v1);
static tn_str * f__sub_emitter(S_fx_effect_SubEmitter * v0);
static void f__trail_fx_write(S_fx_write_Out * v0, S_fx_effect_Trail * v1);
static void f__light_fx_write(S_fx_write_Out * v0, S_fx_effect_Light * v1);
static void f__motion_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1);
static void f__trigger_fx_write(S_fx_write_Out * v0, S_fx_effect_Trigger * v1);
static void f__modules_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1);
static tn_str * f__emitter_fx_write(S_fx_effect_Emitter * v0);
static tn_str * f__track_fx_write(S_fx_effect_MaterialTrack * v0);
static tn_str * f__model_fx_write(S_fx_effect_Model * v0);
static tn_str * f__field_fx_write(S_fx_effect_ForceField * v0);
static tn_str * f_write_fx_write(S_fx_effect_Effect * v0);
static inline int32_t f_take_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_is_inside_graph_inputs(float v0, float v1, float v2);
static inline uint8_t f_go_on_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_sound_particle_program(float v0);
static inline uint8_t f__are_sound(tn_arr * v0, int32_t v1, float v2);
static inline uint8_t f_sound_sizes(tn_arr * v0);
static inline uint8_t f_sound_drags(tn_arr * v0);
static inline uint8_t f_sound_colours(tn_arr * v0);
static inline uint8_t f__is_like(tn_arr * v0, tn_arr * v1);
static inline uint8_t f__is_usual_size(tn_arr * v0);
static inline uint8_t f__is_usual_colour(tn_arr * v0);
static tn_arr * f__keys_graph_on_card(tn_arr * v0);
static tn_arr * f__colours_graph_on_card(tn_arr * v0);
static inline int32_t f_customs_graph_on_card(S_fx_effect_Emitter * v0);
static inline uint8_t f__is_one_graph_on_card(S_fx_effect_Range * v0);
static tn_str * f_fault_graph_on_card(S_fx_effect_Effect * v0, int32_t v1, tn_str * v2, tn_str * v3);
static S_fx_effect_Effect * f__only_known(S_fx_effect_Emitter * v0, uint8_t v1);
static inline uint8_t f__in_graph_on_card(float v0, float v1, float v2);
static tn_str * f_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline float f__at_graph_on_card(tn_arr * v0, int32_t v1, int32_t v2, float v3, float v4);
static tn_arr * f_curves_graph_on_card(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f__source_graph_on_card(tn_str * v0);
static tn_str * f_look_fault(S_game_rows_Doc * v0, uint8_t v1, tn_arr * v2);
static inline int32_t f__whole_graph_on_card(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f_choice_graph_on_card(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static tn_str * f_choice_fault_graph_on_card(int32_t v0);
static tn_str * f__six_graph_on_card(float v0);
static tn_str * f_card_name_graph_on_card(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6);
static inline S_graph_on_card_Sums f__add_graph_on_card(S_graph_on_card_Sums v0, tn_arr * v1);
static tn_str * f_fingerprint(tn_str * v0, tn_arr * v1);
static void * f__float_at_graph_play(tn_arr * v0, int64_t v1);
static void * f__long_at_graph_play(tn_arr * v0, int64_t v1);
static void f__bring_graph_play(void * v0, void * v1, int64_t v2);
static S_graph_play_Play * f_play_graph_play(void * v0);
static inline int64_t f__ask_graph_play(S_graph_play_Play * v0, int32_t v1, int64_t v2, int64_t v3);
static void f__say_graph_play(S_graph_play_Play * v0, tn_str * v1);
static inline int64_t f__refuse_graph_play(S_graph_play_Play * v0, tn_str * v1);
static void f__keep_graph_play(S_graph_play_Play * v0, int64_t v1);
static void f__forget_graph_play(S_graph_play_Play * v0, uint8_t v1);
static void f_end_graph_play(S_graph_play_Play * v0);
static inline int64_t f__begin_graph_play(S_graph_play_Play * v0, int32_t v1);
static inline int64_t f_start_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2);
static void f__add_graph_play(S_graph_play_Play * v0, tn_str * v1);
static inline int64_t f_start_shared(S_graph_play_Play * v0, int32_t v1);
static inline int64_t f__bits_graph_play(float v0);
static inline int64_t f_param(S_graph_play_Play * v0, int32_t v1, float v2, uint8_t v3);
static inline int64_t f_named_graph_play(S_graph_play_Play * v0, tn_str * v1, float v2, uint8_t v3);
static inline uint8_t f__read_sources(S_graph_play_Play * v0, tn_arr * v1);
static inline uint8_t f__use_sources(S_graph_play_Play * v0);
static inline int64_t f_burst_graph_play(S_graph_play_Play * v0);
static void f__own_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2);
static inline int64_t f__on_card_graph_play(S_graph_play_Play * v0, int32_t v1);
static inline int64_t f_step_graph_play(S_graph_play_Play * v0);
static inline uint8_t f__has_card(S_graph_play_Play * v0);
static inline int64_t f_step_gas(S_graph_play_Play * v0);
static inline int64_t f_seed_graph_play(S_graph_play_Play * v0, int64_t v1);
static inline int64_t f__seed_card(S_graph_play_Play * v0, int32_t v1, int64_t v2, tn_str * v3);
static void f_clear_graph_play(S_graph_play_Play * v0);
static void * f__byte_at_graph_play(tn_arr * v0, int64_t v1);
static tn_str * f__text_graph_play(void * v0, int64_t v1);
static void f__names_graph_play(S_graph_play_Play * v0, void * v1, tn_str * v2);
static void f__sources_graph_play(S_graph_play_Play * v0, void * v1, int32_t v2);
static inline int64_t f_operate_graph_play(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
static inline int64_t f__often(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4);
static inline double f_f32_from_core(uint64_t v0);
static void * f_out_core(void);
static void f_text_core(void * v0, tn_str * v1, int64_t v2);
static tn_str * f_take_core(void * v0);
static inline float f_f32_from_core_n(int64_t v0);
static inline int64_t f_signed_core(int64_t v0);
static tn_arr * f_bd_Af32(S_reflect_Reader * v0);
static inline S_fx_effect_Key f_bd_s_n_28(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_19(S_reflect_Reader * v0);
static S_fx_effect_Range * f_bd_s_n_29(S_reflect_Reader * v0);
static inline S_fx_effect_Triple f_bd_s_n_30(S_reflect_Reader * v0);
static inline S_fx_effect_Paint f_bd_s_n_31(S_reflect_Reader * v0);
static inline S_fx_effect_ColourKey f_bd_s_n_32(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_20(S_reflect_Reader * v0);
static S_fx_effect_Burst * f_bd_s_n_33(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_21(S_reflect_Reader * v0);
static S_fx_effect_Noise * f_bd_s_n_34(S_reflect_Reader * v0);
static inline S_fx_effect_Plane f_bd_s_n_35(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_22(S_reflect_Reader * v0);
static S_fx_effect_Distances * f_bd_s_n_36(S_reflect_Reader * v0);
static S_fx_effect_Collision * f_bd_s_n_37(S_reflect_Reader * v0);
static S_fx_effect_SubEmitter * f_bd_s_n_38(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_23(S_reflect_Reader * v0);
static S_fx_effect_Trail * f_bd_s_n_39(S_reflect_Reader * v0);
static S_fx_effect_Light * f_bd_s_n_40(S_reflect_Reader * v0);
static S_fx_effect_BySpeed * f_bd_s_n_41(S_reflect_Reader * v0);
static S_fx_effect_VelocityOverLife * f_bd_s_n_42(S_reflect_Reader * v0);
static S_fx_effect_Force * f_bd_s_n_43(S_reflect_Reader * v0);
static S_fx_effect_Limits * f_bd_s_n_44(S_reflect_Reader * v0);
static S_fx_effect_Inherit * f_bd_s_n_45(S_reflect_Reader * v0);
static tn_arr * f_bd_Astr(S_reflect_Reader * v0);
static S_fx_effect_Sphere * f_bd_s_n_46(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_24(S_reflect_Reader * v0);
static S_fx_effect_Trigger * f_bd_s_n_47(S_reflect_Reader * v0);
static S_fx_effect_Emitter * f_bd_s_n_48(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_25(S_reflect_Reader * v0);
static S_fx_effect_ForceField * f_bd_s_n_49(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_26(S_reflect_Reader * v0);
static S_fx_effect_MaterialTrack * f_bd_s_n_50(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_27(S_reflect_Reader * v0);
static S_fx_effect_Model * f_bd_s_n_51(S_reflect_Reader * v0);
static S_fx_effect_Effect * f_bd_s_n_52(S_reflect_Reader * v0);
static tn_enum * f_decode_s_n_9(tn_arr * v0);
static inline int64_t f_graph_play_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
struct c_mesh_reduce_886 { S_fx_effect_Key * p_38; tn_str * *o_38; };
static void w_mesh_reduce_792(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_886 *c = c_;
S_fx_effect_Key * p_38 = c->p_38; tn_str * *o_38 = c->o_38;
S_fx_effect_Key v1;
for (int64_t i_38 = lo; i_38 < hi; i_38++) {
v1 = p_38[i_38];
float t_39 = v1.f0;
tn_str * t_40 = f__real_fx_write(t_39);
float t_41 = v1.f1;
tn_str * t_42 = f__real_fx_write(t_41);
tn_str * t_43 = f__pair_fx_write(t_40, t_42);
o_38[i_38] = t_43;
}
}
struct c_mesh_reduce_887 { S_fx_effect_ColourKey * p_44; tn_str * *o_44; };
static void w_mesh_reduce_793(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_887 *c = c_;
S_fx_effect_ColourKey * p_44 = c->p_44; tn_str * *o_44 = c->o_44;
S_fx_effect_ColourKey v4;
for (int64_t i_44 = lo; i_44 < hi; i_44++) {
v4 = p_44[i_44];
S_fx_effect_Paint t_45 = v4.f1;
tn_str * t_46 = f_colour_fx_write(t_45);
o_44[i_44] = t_46;
}
}
struct c_mesh_reduce_888 { float * p_47; tn_str * *o_47; };
static void w_mesh_reduce_794(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_888 *c = c_;
float * p_47 = c->p_47; tn_str * *o_47 = c->o_47;
float v5;
for (int64_t i_47 = lo; i_47 < hi; i_47++) {
v5 = p_47[i_47];
tn_str * t_48 = f__real_fx_write(v5);
o_47[i_47] = t_48;
}
}
struct c_mesh_reduce_889 { S_fx_effect_Plane * p_49; tn_str * *o_49; };
static void w_mesh_reduce_795(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_889 *c = c_;
S_fx_effect_Plane * p_49 = c->p_49; tn_str * *o_49 = c->o_49;
S_fx_effect_Plane v6;
for (int64_t i_49 = lo; i_49 < hi; i_49++) {
v6 = p_49[i_49];
static const struct { int32_t len; char d[10]; } s_50 = { 9, { 123,34,112,111,105,110,116,34,58,0 } };
S_fx_effect_Triple t_51 = v6.f0;
tn_str * t_52 = f__three_fx_write(t_51);
static const struct { int32_t len; char d[11]; } s_53 = { 10, { 44,34,110,111,114,109,97,108,34,58,0 } };
S_fx_effect_Triple t_54 = v6.f1;
tn_str * t_55 = f__three_fx_write(t_54);
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 125,0 } };
tn_str * t_57 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_50), t_52, ((tn_str *)&s_53), t_55, ((tn_str *)&s_56) }, 5);
o_49[i_49] = t_57;
}
}
struct c_mesh_reduce_890 { S_fx_effect_Sphere * * p_58; tn_str * *o_58; };
static void w_mesh_reduce_796(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_890 *c = c_;
S_fx_effect_Sphere * * p_58 = c->p_58; tn_str * *o_58 = c->o_58;
S_fx_effect_Sphere * v3;
for (int64_t i_58 = lo; i_58 < hi; i_58++) {
v3 = p_58[i_58];
static const struct { int32_t len; char d[11]; } s_59 = { 10, { 123,34,99,101,110,116,101,114,34,58,0 } };
S_fx_effect_Triple t_60 = v3->f0;
tn_str * t_61 = f__three_fx_write(t_60);
static const struct { int32_t len; char d[11]; } s_62 = { 10, { 44,34,114,97,100,105,117,115,34,58,0 } };
float t_63 = v3->f1;
tn_str * t_64 = f__real_fx_write(t_63);
static const struct { int32_t len; char d[2]; } s_65 = { 1, { 125,0 } };
tn_str * t_66 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), t_61, ((tn_str *)&s_62), t_64, ((tn_str *)&s_65) }, 5);
o_58[i_58] = t_66;
}
}
struct c_mesh_reduce_950 { int64_t a_353; tn_u8 *o_353; tn_arr * v0; tn_arr * v1; };
static void w_mesh_reduce_856(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_950 *c = c_;
int64_t a_353 = c->a_353; tn_u8 *o_353 = c->o_353;
tn_arr * v0 = c->v0;
tn_arr * v1 = c->v1;
int32_t v2;
for (int64_t i_353 = lo; i_353 < hi; i_353++) {
v2 = a_353 + i_353;
int64_t t_354 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_354 >= (uint64_t)v0->len, 0)) tn_panic(1, 16793993269, t_354, v0->len);
float t_355 = ((float *)v0->p)[t_354];
int64_t t_356 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_356 >= (uint64_t)v1->len, 0)) tn_panic(1, 16793993269, t_356, v1->len);
float t_357 = ((float *)v1->p)[t_356];
if (!(t_355 == t_357)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_951 { int64_t a_358; tn_str * *o_358; int32_t v5; tn_arr * v4; };
static void w_mesh_reduce_857(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_951 *c = c_;
int64_t a_358 = c->a_358; tn_str * *o_358 = c->o_358;
int32_t v5 = c->v5;
tn_arr * v4 = c->v4;
int32_t v9;
for (int64_t i_358 = lo; i_358 < hi; i_358++) {
v9 = a_358 + i_358;
tn_str * t_359;
uint8_t t_360 = (((v5 >> (v9 & 31)) & 1) != 0);
switch (t_360) {
case INT64_C(1):
{
int64_t t_361 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_361 >= (uint64_t)v4->len, 0)) tn_panic(1, 16793993524, t_361, v4->len);
float t_362 = ((float *)v4->p)[t_361];
int64_t t_363 = tn_f2i(t_362);
tn_str * t_364 = tn_str_int(t_363);
t_359 = t_364;
break;
}
default: {
int64_t t_365 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_365 >= (uint64_t)v4->len, 0)) tn_panic(1, 16793993524, t_365, v4->len);
float t_366 = ((float *)v4->p)[t_365];
tn_str * t_367 = f__six_graph_on_card(t_366);
t_359 = t_367;
break;
}
}
o_358[i_358] = t_359;
}
}
static void * f_graph_play_of(void * v0) {
S_graph_play_Play * v1;
uint8_t v2;
int64_t v3;
int64_t v4;
void * v5;
void * v6;
S_graph_play_Play * t_1 = f_play_graph_play(v0);
v1 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_graph_play_of_lambda;
*(S_graph_play_Play * *)((char *)t_2 + 8) = v1;
return t_2;
}
static tn_str * f_graph_card_fault(tn_arr * v0, int32_t v1, tn_str * v2, tn_str * v3, tn_arr * v4) {
S_fx_effect_Effect * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_enum * t_1 = f_decode_s_n_9(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_69a39021 *)t_2)->f0;
#else
v5 = ((V_451337a6 *)t_2)->f0;
#endif
tn_arr * t_3 = v5->f0;
int32_t t_4 = t_3->len;
if ((t_4 == 1)) {
int64_t t_5 = (int64_t)0;
tn_arr * t_6 = v5->f0;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 133093654546, t_7, t_6->len);
S_fx_effect_Emitter * t_8 = ((S_fx_effect_Emitter * *)t_6->p)[t_7];
int32_t t_9 = f_customs_graph_on_card(t_8);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v4->len, 0)) tn_panic(1, 133093654546, t_5, v4->len);
((int32_t *)v4->p)[t_5] = t_9;
}
tn_str * t_10 = f_fault_graph_on_card(v5, v1, v2, v3);
return t_10;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 110,111,32,101,102,102,101,99,116,0 } };
return ((tn_str *)&s_11);
}
static tn_str * f_graph_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
tn_str * t_1 = f_settings_fault(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_arr * f_graph_curves(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * t_1 = f_curves_graph_on_card(v0, v1, v2);
return t_1;
}
static tn_str * f_graph_look_fault(tn_arr * v0, uint8_t v1, tn_arr * v2) {
S_game_rows_Doc * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_enum * t_1 = f_open_game_rows(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_afaa0ee1 *)t_2)->f0;
#else
v3 = ((V_a6654ce4 *)t_2)->f0;
#endif
tn_str * t_3 = f_look_fault(v3, v1, v2);
return t_3;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[59]; } s_4 = { 58, { 71,80,85,32,109,97,116,101,114,105,97,108,32,110,101,101,100,115,32,97,32,112,97,114,116,105,99,108,101,45,100,111,109,97,105,110,32,115,104,97,100,101,114,71,114,97,112,104,32,118,101,114,115,105,111,110,32,49,0 } };
return ((tn_str *)&s_4);
}
static inline int32_t f_graph_choice(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
int32_t t_1 = f_choice_graph_on_card(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_graph_choice_fault(int32_t v0) {
tn_str * t_1 = f_choice_fault_graph_on_card(v0);
return t_1;
}
static tn_str * f_graph_fingerprint(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6, tn_arr * v7) {
tn_str * t_1 = f_card_name_graph_on_card(v0, v1, v2, v3, v4, v5, v6);
tn_str * t_2 = f_fingerprint(t_1, v7);
return t_2;
}
static inline int32_t f_graph_take(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t t_1 = f_take_graph_inputs(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_graph_inputs_go_on(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
uint8_t t_1 = f_go_on_graph_inputs(v0, v1, v2);
return t_1;
}
static inline uint8_t f__wrong_game_data(S_game_data__Reader * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_1, ((tn_str *)&s_2)))) {
return 0;
}
v2 = 1;
v3 = 1;
int32_t t_3 = v0->f1;
tn_arr * t_4 = v0->f0;
int32_t t_5 = t_4->len;
int32_t t_6 = t_5 < t_3 ? t_5 : t_3;
int32_t t_7 = t_6;
tn_arr *r_8 = v0->f0; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_7, l_8) && tn_counts_in(v2, INT64_C(1), 0, t_7), 1, 1.0)) {
for (v4 = 0; v4 < t_7; v4++) { 
int32_t t_9 = ((tn_u8 *)d_8)[(int64_t)v4];
if ((t_9 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 9395241079, 0, 0);
v3 = t_10;
}
}
} else {
for (v4 = 0; v4 < t_7; v4++) { 
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 9395241075, t_12, t_11->len);
int32_t t_13 = ((tn_u8 *)t_11->p)[t_12];
if ((t_13 == 10)) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_14), 0)) tn_panic(217, 9395241076, 0, 0);
v2 = t_14;
v3 = 1;
} else {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_15), 0)) tn_panic(217, 9395241079, 0, 0);
v3 = t_15;
}
}

}

static const struct { int32_t len; char d[15]; } s_16 = { 14, { 74,83,79,78,32,101,114,114,111,114,32,97,116,32,0 } };
_Alignas(8) char b_17[72];
tn_str * t_18 = tn_str_int_at(b_17, v2);
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 58,0 } };
_Alignas(8) char b_20[72];
tn_str * t_21 = tn_str_int_at(b_20, v3);
static const struct { int32_t len; char d[3]; } s_22 = { 2, { 58,32,0 } };
tn_str * t_23 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_16), t_18, ((tn_str *)&s_19), t_21, ((tn_str *)&s_22), v1 }, 6);
tn_str * t_24 = tn_keep_ks(t_23, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_24;
return 0;
}
static inline uint8_t f__at_game_data(S_game_data__Reader * v0, int32_t v1) {
int32_t t_1 = v0->f1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_1 < t_3);
if (t_4) {
tn_arr * t_5 = v0->f0;
int32_t t_6 = v0->f1;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 9395241087, t_7, t_5->len);
int32_t t_8 = ((tn_u8 *)t_5->p)[t_7];
t_4 = (t_8 == v1);
}
return t_4;
}
static void f__skip_game_data(S_game_data__Reader * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
tn_arr * t_1 = v0->f0;
v1 = t_1;
int32_t t_2 = v0->f1;
v2 = t_2;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
for (;;) { 
int32_t t_4 = v1->len;
if (!(v2 < t_4)) break;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241094, t_5, l_3);
int32_t t_6 = ((tn_u8 *)d_3)[t_5];
v3 = t_6;
uint8_t t_7 = (v3 == 32);
if (!t_7) {
t_7 = (v3 == 9);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v3 == 10);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v3 == 13);
}
if (t_9) {
v2 = (v2 + 1);
} else {
uint8_t t_10 = (v3 == 47);
if (t_10) {
int32_t t_11 = v1->len;
t_10 = ((v2 + 1) < t_11);
}
uint8_t t_12 = t_10;
if (t_12) {
int64_t t_13 = ((int64_t)v2 + (int64_t)1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241097, t_13, l_3);
int32_t t_14 = ((tn_u8 *)d_3)[t_13];
t_12 = (t_14 == 47);
}
if (t_12) {
for (;;) { 
int32_t t_15 = v1->len;
uint8_t t_16 = (v2 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241098, t_17, l_3);
int32_t t_18 = ((tn_u8 *)d_3)[t_17];
t_16 = (t_18 != 10);
}
if (!t_16) break;
v2 = (v2 + 1);
}


} else {
break;
}
}
}


v0->f1 = v2;
}
static inline uint8_t f__digit_game_data(int32_t v0) {
uint8_t t_1 = (v0 >= 48);
if (t_1) {
t_1 = (v0 <= 57);
}
return t_1;
}
static inline int32_t f__hex_game_data(int32_t v0) {
uint8_t t_1 = f__digit_game_data(v0);
if (t_1) {
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v0, 48, &t_2), 0)) tn_panic(217, 9395241111, 0, 0);
return t_2;
}
uint8_t t_3 = (v0 >= 97);
if (t_3) {
t_3 = (v0 <= 102);
}
if (t_3) {
return ((v0 - 97) + 10);
}
int32_t t_4;
uint8_t t_5 = (v0 >= 65);
if (t_5) {
t_5 = (v0 <= 70);
}
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t_7), 0)) tn_panic(217, 9395241113, 0, 0);
t_4 = (t_7 + 10);
break;
}
default: {
t_4 = (-1);
break;
}
}
return t_4;
}
static inline void f__give_game_data(S_game_data__Reader * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f4;
int32_t t_2 = v0->f5;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241117, t_3, t_1->len);
((S_game_data_TextSpot *)t_1->p)[t_3] = ((S_game_data_TextSpot){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4 });
int32_t t_4 = v0->f5;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 9395241118, 0, 0);
v0->f5 = t_5;
}
static inline uint8_t f__string_game_data(S_game_data__Reader * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 9395241124, 0, 0);
v3 = t_3;
v4 = v3;
for (;;) { 
int32_t t_4 = v2->len;
uint8_t t_5 = (v4 < t_4);
if (t_5) {
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 9395241126, t_6, v2->len);
int32_t t_7 = ((tn_u8 *)v2->p)[t_6];
t_5 = (t_7 != 34);
}
uint8_t t_8 = t_5;
if (t_8) {
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 9395241126, t_9, v2->len);
int32_t t_10 = ((tn_u8 *)v2->p)[t_9];
t_8 = (t_10 != 92);
}
if (!t_8) break;
v4 = (v4 + 1);
}


int32_t t_11 = v2->len;
uint8_t t_12 = (v4 < t_11);
if (t_12) {
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 9395241127, t_13, v2->len);
int32_t t_14 = ((tn_u8 *)v2->p)[t_13];
t_12 = (t_14 == 92);
}
if (t_12) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_15 = f__escaped_string(v0, v1, v3, v4);
return t_15;
}
v0->f1 = v4;
int32_t t_16 = v2->len;
if ((v4 >= t_16)) {
static const struct { int32_t len; char d[20]; } s_17 = { 19, { 117,110,116,101,114,109,105,110,97,116,101,100,32,115,116,114,105,110,103,0 } };
tn_ks = ks; tn_ksd = ksd;
uint8_t t_18 = f__wrong_game_data(v0, ((tn_str *)&s_17));
return t_18;
}
v0->f1 = (v4 + 1);
tn_ks = ks; tn_ksd = 0;
f__give_game_data(v0, v1, v3, v4, 0);
return 1;
}
static inline uint8_t f__escaped_string(S_game_data__Reader * v0, int32_t v1, int32_t v2, int32_t v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v4 = t_1;
tn_arr * t_2 = v0->f6;
v5 = t_2;
int32_t t_3 = v0->f7;
v6 = t_3;
v7 = v6;
int32_t t_4 = v3;
int64_t l_5 = v5->len; void *d_5 = (void *)v5->p;
int64_t l_6 = v4->len; void *d_6 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t_4, l_6) && tn_counts_in(v7, INT64_C(1), v2, t_4), 1, 1.0)) {
for (v8 = v2; v8 < t_4; v8++) { 
int64_t t_7 = (int64_t)v7;
int32_t t_8 = ((tn_u8 *)d_6)[(int64_t)v8];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 9395241143, t_7, l_5);
((tn_u8 *)d_5)[t_7] = t_8;
v7 = (v7 + 1);
}
} else {
for (v8 = v2; v8 < t_4; v8++) { 
int64_t t_9 = (int64_t)v7;
int64_t t_10 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 9395241143, t_10, l_6);
int32_t t_11 = ((tn_u8 *)d_6)[t_10];
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 9395241143, t_9, l_5);
((tn_u8 *)d_5)[t_9] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_12), 0)) tn_panic(217, 9395241144, 0, 0);
v7 = t_12;
}

}

v9 = v3;
int64_t l_13 = v4->len; void *d_13 = (void *)v4->p;
int64_t l_14 = v5->len; void *d_14 = (void *)v5->p;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
for (;;) { tn_release(m_15); tn_del_round(dr_16); tn_side_round(&sv0);
int32_t t_17 = v4->len;
if (!(v9 < t_17)) break;
int64_t t_18 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241148, t_18, l_13);
int32_t t_19 = ((tn_u8 *)d_13)[t_18];
v10 = t_19;
if ((v10 == 34)) {
break;
}
v9 = (v9 + 1);
if ((v10 != 92)) {
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241152, t_20, l_14);
((tn_u8 *)d_14)[t_20] = v10;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_21), 0)) tn_panic(217, 9395241153, 0, 0);
v7 = t_21;
continue;
}
v0->f1 = v9;
int32_t t_22 = v4->len;
if ((v9 >= t_22)) {
static const struct { int32_t len; char d[11]; } s_23 = { 10, { 98,97,100,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
uint8_t t_24 = f__wrong_game_data(v0, ((tn_str *)&s_23));
uint8_t t_25 = t_24;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_16);
return t_26;
}
int64_t t_27 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241158, t_27, l_13);
int32_t t_28 = ((tn_u8 *)d_13)[t_27];
v11 = t_28;
v9 = (v9 + 1);
if ((v11 != 117)) {
int64_t t_29 = (int64_t)v7;
int32_t t_30;
uint8_t t_31 = (v11 == 110);
switch (t_31) {
case INT64_C(1):
{
t_30 = 10;
break;
}
default: {
int32_t t_32;
uint8_t t_33 = (v11 == 116);
switch (t_33) {
case INT64_C(1):
{
t_32 = 9;
break;
}
default: {
int32_t t_34;
uint8_t t_35 = (v11 == 114);
switch (t_35) {
case INT64_C(1):
{
t_34 = 13;
break;
}
default: {
int32_t t_36;
uint8_t t_37 = (v11 == 98);
switch (t_37) {
case INT64_C(1):
{
t_36 = 8;
break;
}
default: {
int32_t t_38;
uint8_t t_39 = (v11 == 102);
switch (t_39) {
case INT64_C(1):
{
t_38 = 12;
break;
}
default: {
t_38 = v11;
break;
}
}
t_36 = t_38;
break;
}
}
t_34 = t_36;
break;
}
}
t_32 = t_34;
break;
}
}
t_30 = t_32;
break;
}
}
if (__builtin_expect((uint8_t)t_30 != t_30, 0)) tn_panic(17, 9395241161, t_30, 1);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241161, t_29, l_14);
((tn_u8 *)d_14)[t_29] = t_30;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_40), 0)) tn_panic(217, 9395241162, 0, 0);
v7 = t_40;
continue;
}
v0->f1 = v9;
v12 = 0;
tn_side sv1; tn_side_enter(&sv1);
char *m_41 = tn_mark();
int64_t dr_42 = tn_del_in();
int64_t t_43 = v9;
int64_t t_44 = INT64_C(0) + t_43;
if (__builtin_expect_with_probability(tn_fits_int(t_44, 0, 4) && tn_fits(t_44, 0, 4, l_13), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) { tn_release(m_41); tn_del_round(dr_42);
int32_t t_45;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_46), 0)) tn_panic(217, 9395241168, 0, 0);
int32_t t_47 = v4->len;
uint8_t t_48 = (t_46 <= t_47);
switch (t_48) {
case INT64_C(1):
{
int32_t t_49 = ((tn_u8 *)d_13)[((int64_t)v9 + (int64_t)v13)];
int32_t t_50 = f__hex_game_data(t_49);
t_45 = t_50;
break;
}
default: {
t_45 = (-1);
break;
}
}
v14 = t_45;
if ((v14 < 0)) {
static const struct { int32_t len; char d[14]; } s_51 = { 13, { 98,97,100,32,92,117,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
uint8_t t_52 = f__wrong_game_data(v0, ((tn_str *)&s_51));
uint8_t t_53 = t_52;
tn_side_exit(&sv1);
tn_side_exit(&sv0);
uint8_t t_54 = t_53;
tn_del_out(dr_16);
return t_54;
}
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t_55), 0)) tn_panic(217, 9395241170, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v14, &t_56), 0)) tn_panic(217, 9395241170, 0, 0);
v12 = t_56;
}
} else {
for (v13 = 0; v13 < 4; v13++) { tn_release(m_41); tn_del_round(dr_42);
int32_t t_57;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_58), 0)) tn_panic(217, 9395241168, 0, 0);
int32_t t_59 = v4->len;
uint8_t t_60 = (t_58 <= t_59);
switch (t_60) {
case INT64_C(1):
{
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v9, v13, &t_61), 0)) tn_panic(217, 9395241168, 0, 0);
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241168, t_62, l_13);
int32_t t_63 = ((tn_u8 *)d_13)[t_62];
int32_t t_64 = f__hex_game_data(t_63);
t_57 = t_64;
break;
}
default: {
t_57 = (-1);
break;
}
}
v14 = t_57;
if ((v14 < 0)) {
static const struct { int32_t len; char d[14]; } s_65 = { 13, { 98,97,100,32,92,117,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
uint8_t t_66 = f__wrong_game_data(v0, ((tn_str *)&s_65));
uint8_t t_67 = t_66;
tn_side_exit(&sv1);
tn_side_exit(&sv0);
uint8_t t_68 = t_67;
tn_del_out(dr_16);
return t_68;
}
int32_t t_69; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t_69), 0)) tn_panic(217, 9395241170, 0, 0);
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(t_69, v14, &t_70), 0)) tn_panic(217, 9395241170, 0, 0);
v12 = t_70;
}
tn_release(m_41); tn_del_round(dr_42);
}
tn_side_exit(&sv1); tn_del_out(dr_42);
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_71), 0)) tn_panic(217, 9395241172, 0, 0);
v9 = t_71;
if ((v12 >= 2048)) {
int64_t t_72 = (int64_t)v7;
int32_t t_73 = (224 | (v12 >> (12 & 31)));
if (__builtin_expect((uint8_t)t_73 != t_73, 0)) tn_panic(17, 9395241174, t_73, 1);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241174, t_72, l_14);
((tn_u8 *)d_14)[t_72] = t_73;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_74), 0)) tn_panic(217, 9395241175, 0, 0);
int64_t t_75 = (int64_t)t_74;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241175, t_75, l_14);
((tn_u8 *)d_14)[t_75] = (128 | ((v12 >> (6 & 31)) & 63));
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_76), 0)) tn_panic(217, 9395241176, 0, 0);
v7 = t_76;
} else {
if ((v12 >= 128)) {
int64_t t_77 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241178, t_77, l_14);
((tn_u8 *)d_14)[t_77] = (192 | (v12 >> (6 & 31)));
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_78), 0)) tn_panic(217, 9395241179, 0, 0);
v7 = t_78;
}
}
int64_t t_79 = (int64_t)v7;
int32_t t_80;
uint8_t t_81 = (v12 < 128);
switch (t_81) {
case INT64_C(1):
{
t_80 = v12;
break;
}
default: {
t_80 = (128 | (v12 & 63));
break;
}
}
if (__builtin_expect((uint8_t)t_80 != t_80, 0)) tn_panic(17, 9395241181, t_80, 1);
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241181, t_79, l_14);
((tn_u8 *)d_14)[t_79] = t_80;
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_82), 0)) tn_panic(217, 9395241182, 0, 0);
v7 = t_82;
}
tn_release(m_15); tn_del_round(dr_16); tn_side_round(&sv0);
tn_side_exit(&sv0); tn_del_out(dr_16);
v0->f1 = v9;
int32_t t_83 = v4->len;
if ((v9 >= t_83)) {
static const struct { int32_t len; char d[20]; } s_84 = { 19, { 117,110,116,101,114,109,105,110,97,116,101,100,32,115,116,114,105,110,103,0 } };
tn_ks = ks; tn_ksd = ksd;
uint8_t t_85 = f__wrong_game_data(v0, ((tn_str *)&s_84));
return t_85;
}
v0->f1 = (v9 + 1);
v0->f7 = v7;
tn_ks = ks; tn_ksd = 0;
f__give_game_data(v0, v1, v6, v7, 1);
return 1;
}
static inline uint8_t f__word_game_data(S_game_data__Reader * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = v0->f1;
int32_t t_2 = v1->len;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 9395241193, 0, 0);
tn_arr * t_4 = v0->f0;
int32_t t_5 = t_4->len;
if ((t_3 > t_5)) {
return 0;
}
int32_t t_6 = v1->len;
int32_t t_7 = t_6;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->d;
{
for (v2 = 0; v2 < t_7; v2++) { 
tn_arr * t_9 = v0->f0;
int32_t t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v2, &t_11), 0)) tn_panic(217, 9395241195, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241195, t_12, t_9->len);
int32_t t_13 = ((tn_u8 *)t_9->p)[t_12];
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_8, 0)) tn_panic(1, 9395241195, t_14, l_8);
int32_t t_15 = (uint8_t)((char *)d_8)[t_14];
if ((t_13 != t_15)) {
return 0;
}
}

}

int32_t t_16 = v0->f1;
int32_t t_17 = v1->len;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_16, t_17, &t_18), 0)) tn_panic(217, 9395241197, 0, 0);
v0->f1 = t_18;
return 1;
}
static inline uint8_t f__value_game_data(S_game_data__Reader * v0) {
int32_t v1;
int32_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f__skip_game_data(v0);
int32_t t_1 = v0->f1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
if ((t_1 >= t_3)) {
static const struct { int32_t len; char d[15]; } s_4 = { 14, { 117,110,101,120,112,101,99,116,101,100,32,101,110,100,0 } };
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f__wrong_game_data(v0, ((tn_str *)&s_4));
return t_5;
}
tn_arr * t_6 = v0->f0;
int32_t t_7 = v0->f1;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 9395241204, t_8, t_6->len);
int32_t t_9 = ((tn_u8 *)t_6->p)[t_8];
v1 = t_9;
uint8_t t_10 = (v1 == 123);
if (!t_10) {
t_10 = (v1 == 91);
}
if (t_10) {
int32_t t_11;
uint8_t t_12 = (v1 == 123);
switch (t_12) {
case INT64_C(1):
{
t_11 = 5;
break;
}
default: {
t_11 = 4;
break;
}
}
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__many_game_data(v0, t_11);
return t_13;
}
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_14 = f__string_game_data(v0, 3);
return t_14;
}
int32_t t_15 = v0->f1;
v2 = t_15;
uint8_t t_16 = f__digit_game_data(v1);
uint8_t t_17 = t_16;
if (!t_17) {
t_17 = (v1 == 45);
}
if (t_17) {
tn_arr * t_18 = v0->f0;
v3 = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_19), 0)) tn_panic(217, 9395241210, 0, 0);
v4 = t_19;
int64_t l_20 = v3->len; void *d_20 = (void *)v3->p;
for (;;) { 
int32_t t_21 = v3->len;
if (!(v4 < t_21)) break;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_20, 0)) tn_panic(1, 9395241212, t_22, l_20);
int32_t t_23 = ((tn_u8 *)d_20)[t_22];
v5 = t_23;
uint8_t t_24 = f__digit_game_data(v5);
uint8_t t_25 = (!t_24);
if (t_25) {
t_25 = (v5 != 46);
}
uint8_t t_26 = t_25;
if (t_26) {
t_26 = (v5 != 101);
}
uint8_t t_27 = t_26;
if (t_27) {
t_27 = (v5 != 69);
}
uint8_t t_28 = t_27;
if (t_28) {
t_28 = (v5 != 43);
}
uint8_t t_29 = t_28;
if (t_29) {
t_29 = (v5 != 45);
}
if (t_29) {
break;
}
v4 = (v4 + 1);
}


v0->f1 = v4;
tn_ks = ks; tn_ksd = 0;
f__give_game_data(v0, 2, v2, v4, 0);
} else {
uint8_t t_30 = (v1 == 116);
if (t_30) {
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 116,114,117,101,0 } };
uint8_t t_32 = f__word_game_data(v0, ((tn_str *)&s_31));
t_30 = t_32;
}
uint8_t t_33 = t_30;
if (!t_33) {
uint8_t t_34 = (v1 == 102);
if (t_34) {
static const struct { int32_t len; char d[6]; } s_35 = { 5, { 102,97,108,115,101,0 } };
uint8_t t_36 = f__word_game_data(v0, ((tn_str *)&s_35));
t_34 = t_36;
}
t_33 = t_34;
}
if (t_33) {
int32_t t_37 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f__give_game_data(v0, 1, v2, t_37, 0);
} else {
uint8_t t_38 = (v1 == 110);
if (t_38) {
static const struct { int32_t len; char d[5]; } s_39 = { 4, { 110,117,108,108,0 } };
uint8_t t_40 = f__word_game_data(v0, ((tn_str *)&s_39));
t_38 = t_40;
}
if (t_38) {
tn_ks = ks; tn_ksd = 0;
f__give_game_data(v0, 0, v2, v2, 0);
} else {
static const struct { int32_t len; char d[23]; } s_41 = { 22, { 117,110,101,120,112,101,99,116,101,100,32,99,104,97,114,97,99,116,101,114,32,39,0 } };
tn_str * t_42 = tn_chr(v1, 9395241223);
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 39,0 } };
tn_str * t_44 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), t_42, ((tn_str *)&s_43) }, 3);
tn_ks = ks; tn_ksd = ksd;
uint8_t t_45 = f__wrong_game_data(v0, t_44);
return t_45;
}
}
}
return 1;
}
static inline uint8_t f__many_game_data(S_game_data__Reader * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
if ((t_1 >= 256)) {
static const struct { int32_t len; char d[21]; } s_2 = { 20, { 110,101,115,116,105,110,103,32,100,101,101,112,101,114,32,116,104,97,110,32,0 } };
_Alignas(8) char b_3[72];
tn_str * t_4 = tn_str_int_at(b_3, 256);
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 32,108,101,118,101,108,115,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_4, ((tn_str *)&s_5) }, 3);
tn_ks = ks; tn_ksd = ksd;
uint8_t t_7 = f__wrong_game_data(v0, t_6);
return t_7;
}
int32_t t_8 = v0->f5;
v2 = t_8;
v3 = 0;
int32_t t_9 = v0->f1;
v4 = t_9;
tn_ks = ks; tn_ksd = 0;
f__give_game_data(v0, v1, v4, 0, 0);
int32_t t_10;
uint8_t t_11 = (v1 == 5);
switch (t_11) {
case INT64_C(1):
{
t_10 = 125;
break;
}
default: {
t_10 = 93;
break;
}
}
v5 = t_10;
int32_t t_12 = v0->f2;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 9395241236, 0, 0);
v0->f2 = t_13;
int32_t t_14 = v0->f1;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 9395241237, 0, 0);
v0->f1 = t_15;
f__skip_game_data(v0);
tn_side sv0; tn_side_enter_f(&sv0);
char *m_16 = tn_mark();
int64_t dr_17 = tn_del_in();
for (;;) { tn_release(m_16); tn_del_round(dr_17); tn_side_round(&sv0);
uint8_t t_18 = f__at_game_data(v0, v5);
if (!(!t_18)) break;
if ((v1 == 5)) {
uint8_t t_19 = f__at_game_data(v0, 34);
if ((!t_19)) {
static const struct { int32_t len; char d[13]; } s_20 = { 12, { 101,120,112,101,99,116,101,100,32,107,101,121,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
uint8_t t_21 = f__wrong_game_data(v0, ((tn_str *)&s_20));
uint8_t t_22 = t_21;
tn_side_exit(&sv0);
uint8_t t_23 = t_22;
tn_del_out(dr_17);
return t_23;
}
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
uint8_t t_24 = f__string_game_data(v0, 6);
if ((!t_24)) {
uint8_t t_25 = 0;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_17);
return t_26;
}
f__skip_game_data(v0);
uint8_t t_27 = f__at_game_data(v0, 58);
if ((!t_27)) {
static const struct { int32_t len; char d[13]; } s_28 = { 12, { 101,120,112,101,99,116,101,100,32,39,58,39,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
uint8_t t_29 = f__wrong_game_data(v0, ((tn_str *)&s_28));
uint8_t t_30 = t_29;
tn_side_exit(&sv0);
uint8_t t_31 = t_30;
tn_del_out(dr_17);
return t_31;
}
int32_t t_32 = v0->f1;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 9395241245, 0, 0);
v0->f1 = t_33;
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_34 = f__value_game_data(v0);
if ((!t_34)) {
uint8_t t_35 = 0;
tn_side_exit(&sv0);
uint8_t t_36 = t_35;
tn_del_out(dr_17);
return t_36;
}
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_37), 0)) tn_panic(217, 9395241248, 0, 0);
v3 = t_37;
f__skip_game_data(v0);
uint8_t t_38 = f__at_game_data(v0, 44);
if (t_38) {
int32_t t_39 = v0->f1;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, 1, &t_40), 0)) tn_panic(217, 9395241251, 0, 0);
v0->f1 = t_40;
f__skip_game_data(v0);
uint8_t t_41 = (v1 == 4);
if (t_41) {
int32_t t_42 = v0->f1;
tn_arr * t_43 = v0->f0;
int32_t t_44 = t_43->len;
t_41 = (t_42 >= t_44);
}
if (t_41) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_45 = f__value_game_data(v0);
uint8_t t_46 = t_45;
tn_side_exit(&sv0);
uint8_t t_47 = t_46;
tn_del_out(dr_17);
return t_47;
}
} else {
uint8_t t_48 = f__at_game_data(v0, v5);
if ((!t_48)) {
static const struct { int32_t len; char d[18]; } s_49 = { 17, { 101,120,112,101,99,116,101,100,32,39,44,39,32,111,114,32,39,0 } };
tn_str * t_50 = tn_chr(v5, 9395241256);
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 39,0 } };
tn_str * t_52 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_49), t_50, ((tn_str *)&s_51) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
uint8_t t_53 = f__wrong_game_data(v0, t_52);
uint8_t t_54 = t_53;
tn_side_exit(&sv0);
uint8_t t_55 = t_54;
tn_del_out(dr_17);
return t_55;
}
}
}
tn_release(m_16); tn_del_round(dr_17); tn_side_round(&sv0);
tn_side_exit(&sv0); tn_del_out(dr_17);
int32_t t_56 = v0->f2;
int32_t t_57; if (__builtin_expect(__builtin_sub_overflow(t_56, 1, &t_57), 0)) tn_panic(217, 9395241259, 0, 0);
v0->f2 = t_57;
int32_t t_58 = v0->f1;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 9395241260, 0, 0);
v0->f1 = t_59;
tn_arr * t_60 = v0->f4;
int64_t t_61 = (int64_t)v2;
int32_t t_62 = v0->f5;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 9395241261, t_61, t_60->len);
((S_game_data_TextSpot *)t_60->p)[t_61] = ((S_game_data_TextSpot){ .f0 = v1, .f1 = v4, .f2 = t_62, .f3 = v3 });
return 1;
}
static tn_arr * f_bytes_of_game_data(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_fill(t_1, &(uint8_t){ 0 }, 1, 9395241266);
v1 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_4, l_5), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) { 
int64_t t_7 = (int64_t)v2;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 9395241267, t_8, l_6);
int32_t t_9 = (uint8_t)((char *)d_6)[t_8];
((tn_u8 *)d_5)[t_7] = t_9;
}
} else {
for (v2 = 0; v2 < t_4; v2++) { 
int64_t t_10 = (int64_t)v2;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_6, 0)) tn_panic(1, 9395241267, t_11, l_6);
int32_t t_12 = (uint8_t)((char *)d_6)[t_11];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 9395241267, t_10, l_5);
((tn_u8 *)d_5)[t_10] = t_12;
}

}

return v1;
}
static inline int32_t f_most_rows(int32_t v0) {
return (((v0 / 2) + 256) + 2);
}
static tn_str * f_scan_game_data(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
S_game_data__Reader * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_game_data__Reader * t_2 = tn_alloc(sizeof(S_game_data__Reader));
t_2->f0 = v0;
t_2->f1 = 0;
t_2->f2 = 0;
t_2->f3 = ((tn_str *)&s_1);
t_2->f4 = v1;
t_2->f5 = 0;
t_2->f6 = v2;
t_2->f7 = 0;
v3 = t_2;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_3 = f__value_game_data(v3);
if (t_3) {
f__skip_game_data(v3);
int32_t t_4 = v3->f1;
int32_t t_5 = v0->len;
if ((t_4 != t_5)) {
static const struct { int32_t len; char d[20]; } s_6 = { 19, { 116,114,97,105,108,105,110,103,32,99,104,97,114,97,99,116,101,114,115,0 } };
tn_ks = ks; tn_ksd = ksd;
uint8_t t_7 = f__wrong_game_data(v3, ((tn_str *)&s_6));
}
}
tn_str * t_8 = v3->f3;
return t_8;
}
static inline double f_f32_from_bits(uint64_t v0) {
double t_1 = f_f32_from_core(v0);
return t_1;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__4(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__3(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__4((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__2(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__3((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__1(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__2((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static tn_str * f_decimal_amounts(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__1((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static tn_enum * f_open_game_rows(tn_arr * v0) {
S_game_rows_Doc * v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_enum * t_1 = f_read_game_rows(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_afaa0ee1_2 *)t_2)->f0;
tn_enum * t_3 = tn_alloc(sizeof(V_afaa0ee1));
#else
v1 = ((V_a6654ce4_2 *)t_2)->f0;
tn_enum * t_3 = tn_alloc(sizeof(V_a6654ce4));
#endif
t_3->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_afaa0ee1 *)t_3)->f0 = v1;
#else
((V_a6654ce4 *)t_3)->f0 = v1;
#endif
return t_3;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
break;
}
default: __builtin_unreachable();
}
}
static tn_enum * f_read_game_rows(tn_arr * v0) {
S_game_rows_Doc * v1;
tn_str * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_fill(t_1, &(uint8_t){ 0 }, 1, 81570824210);
int32_t t_3 = v0->len;
int32_t t_4 = f_most_rows(t_3);
tn_arr * t_5 = tn_arr_fill(t_4, (S_game_data_TextSpot[]){ ((S_game_data_TextSpot){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 }) }, sizeof(S_game_data_TextSpot), 81570824210);
S_game_rows_Doc * t_6 = tn_alloc(sizeof(S_game_rows_Doc));
t_6->f0 = v0;
t_6->f1 = t_2;
t_6->f2 = t_5;
v1 = t_6;
tn_arr * t_7 = v1->f2;
tn_arr * t_8 = v1->f1;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_9 = f_scan_game_data(v0, t_7, t_8);
v2 = t_9;
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v2, ((tn_str *)&s_10)))) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_96));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_96));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_96 *)t_11)->f0 = v2;
#else
((V_ea9277c9_96 *)t_11)->f0 = v2;
#endif
return t_11;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_afaa0ee1_2));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_a6654ce4_2));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_afaa0ee1_2 *)t_12)->f0 = v1;
#else
((V_a6654ce4_2 *)t_12)->f0 = v1;
#endif
return t_12;
}
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1;
int32_t t_2 = v1.f0;
uint8_t t_3 = (t_2 < 0);
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824216, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f0;
t_1 = t_7;
break;
}
}
return t_1;
}
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2) {
S_game_data_TextSpot v3;
tn_arr * v4;
int32_t v5;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824219, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f2;
int32_t t_5 = v3.f1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 81570824220, 0, 0);
int32_t t_7 = v2->len;
if ((t_6 != t_7)) {
return 0;
}
tn_arr * t_8;
int32_t t_9 = v3.f3;
uint8_t t_10 = (t_9 > 0);
switch (t_10) {
case INT64_C(1):
{
tn_arr * t_11 = v0->f1;
t_8 = t_11;
break;
}
default: {
tn_arr * t_12 = v0->f0;
t_8 = t_12;
break;
}
}
v4 = t_8;
int32_t t_13 = v2->len;
int32_t t_14 = t_13;
int64_t l_15 = v4->len; void *d_15 = (void *)v4->p;
int64_t l_16 = v2->len; void *d_16 = (void *)v2->d;
{
for (v5 = 0; v5 < t_14; v5++) { 
int32_t t_17 = v3.f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v5, &t_18), 0)) tn_panic(217, 81570824222, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824222, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824222, t_21, l_16);
int32_t t_22 = (uint8_t)((char *)d_16)[t_21];
if ((t_20 != t_22)) {
return 0;
}
}

}

return 1;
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
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 81570824228);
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
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2) {
int32_t t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == v2);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824249, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f3;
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
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t t_1 = f__count_game_rows(v0, v1, 4);
tn_arr * t_2 = tn_arr_fill(t_1, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824252);
v2 = t_2;
int32_t t_3 = v1.f0;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 81570824253, 0, 0);
v3 = t_4;
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_8 = (int64_t)v4;
((S_game_rows_At *)d_7)[t_8] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_9 = f_after_game_rows(v0, v3);
v3 = t_9;
}
} else {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824255, t_10, l_7);
((S_game_rows_At *)d_7)[t_10] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_11 = f_after_game_rows(v0, v3);
v3 = t_11;
}

}

return v2;
}
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
S_game_data_TextSpot v9;
S_game_data_TextSpot v10;
int32_t t_1 = f_kind_of_game_rows(v0, v1);
if ((t_1 != 5)) {
return ((S_game_rows_At){ .f0 = (-1) });
}
tn_arr * t_2 = v0->f2;
v3 = t_2;
int32_t t_3 = v2->len;
v4 = t_3;
int32_t t_4;
uint8_t t_5 = (v4 > 0);
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824292, t_6, v2->len);
int32_t t_7 = (uint8_t)v2->d[t_6];
t_4 = t_7;
break;
}
default: {
t_4 = 0;
break;
}
}
v5 = t_4;
tn_arr * t_8 = v0->f0;
v6 = t_8;
int32_t t_9 = v1.f0;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 81570824294, 0, 0);
v7 = t_10;
int32_t t_11 = v1.f0;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824295, t_12, v3->len);
int32_t t_13 = ((S_game_data_TextSpot *)v3->p)[t_12].f3;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
int64_t l_16 = v6->len; void *d_16 = (void *)v6->p;
{
for (v8 = 0; v8 < t_14; v8++) { 
int64_t t_17 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824296, t_17, l_15);
S_game_data_TextSpot t_18 = ((S_game_data_TextSpot *)d_15)[t_17];
v9 = t_18;
int32_t t_19 = v9.f2;
int32_t t_20 = v9.f1;
int32_t t_21; if (__builtin_expect(__builtin_sub_overflow(t_19, t_20, &t_21), 0)) tn_panic(217, 81570824297, 0, 0);
uint8_t t_22 = (t_21 == v4);
if (t_22) {
uint8_t t_23 = (v4 == 0);
if (!t_23) {
int32_t t_24 = v9.f3;
t_23 = (t_24 > 0);
}
uint8_t t_25 = t_23;
if (!t_25) {
int32_t t_26 = v9.f1;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824297, t_27, l_16);
int32_t t_28 = ((tn_u8 *)d_16)[t_27];
t_25 = (t_28 == v5);
}
t_22 = t_25;
}
uint8_t t_29 = t_22;
if (t_29) {
uint8_t t_30 = f_says_game_rows(v0, v7, v2);
t_29 = t_30;
}
if (t_29) {
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_31), 0)) tn_panic(217, 81570824297, 0, 0);
return ((S_game_rows_At){ .f0 = t_31 });
}
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_32), 0)) tn_panic(217, 81570824298, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824298, t_33, l_15);
S_game_data_TextSpot t_34 = ((S_game_data_TextSpot *)d_15)[t_33];
v10 = t_34;
int32_t t_35;
int32_t t_36 = v10.f0;
uint8_t t_37 = (t_36 < 4);
switch (t_37) {
case INT64_C(1):
{
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_38), 0)) tn_panic(217, 81570824299, 0, 0);
t_35 = t_38;
break;
}
default: {
int32_t t_39;
int32_t t_40 = v10.f2;
uint8_t t_41 = (t_40 > v7);
switch (t_41) {
case INT64_C(1):
{
int32_t t_42 = v10.f2;
t_39 = t_42;
break;
}
default: {
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_43), 0)) tn_panic(217, 81570824299, 0, 0);
int32_t t_44 = f_after_game_rows(v0, t_43);
t_39 = t_44;
break;
}
}
t_35 = t_39;
break;
}
}
v7 = t_35;
}

}

return ((S_game_rows_At){ .f0 = (-1) });
}
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
tn_str * t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 3);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v1.f0;
tn_str * t_5 = f_text_of_game_rows(v0, t_4);
t_1 = t_5;
break;
}
default: {
t_1 = v2;
break;
}
}
return t_1;
}
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
S_game_data_TextSpot v2;
tn_arr * v3;
int64_t v4;
double v5;
uint8_t v6;
int32_t v7;
int32_t v8;
double v9;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_kind_of_game_rows(v0, v1);
if ((t_2 != 2)) {
double t_3 = (0.0);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824358, t_6, t_4->len);
S_game_data_TextSpot t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6];
v2 = t_7;
tn_arr * t_8 = v0->f0;
v3 = t_8;
int32_t t_9 = v2.f2;
int32_t t_10 = v2.f1;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 81570824361, 0, 0);
if ((t_11 <= 16)) {
v4 = INT64_C(0);
v5 = (0.0);
v6 = 1;
int32_t t_12 = v2.f1;
int32_t t_13 = v2.f2;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t_12, t_14, l_15), 1, 1.0)) {
for (v7 = t_12; v7 < t_14; v7++) { 
int32_t t_16 = ((tn_u8 *)d_15)[(int64_t)v7];
v8 = t_16;
uint8_t t_17 = (v8 >= 48);
if (t_17) {
t_17 = (v8 <= 57);
}
if (t_17) {
v4 = ((v4 * INT64_C(10)) + (((int64_t)v8) - INT64_C(48)));
v5 = (v5 * (10.0));
} else {
uint8_t t_18 = (v8 == 46);
if (t_18) {
t_18 = (v5 == (0.0));
}
if (t_18) {
v5 = (1.0);
} else {
if ((v8 != 45)) {
v6 = 0;
}
}
}
}
} else {
for (v7 = t_12; v7 < t_14; v7++) { 
int64_t t_19 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824366, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
v8 = t_20;
uint8_t t_21 = (v8 >= 48);
if (t_21) {
t_21 = (v8 <= 57);
}
if (t_21) {
v4 = ((v4 * INT64_C(10)) + (((int64_t)v8) - INT64_C(48)));
v5 = (v5 * (10.0));
} else {
uint8_t t_22 = (v8 == 46);
if (t_22) {
t_22 = (v5 == (0.0));
}
if (t_22) {
v5 = (1.0);
} else {
if ((v8 != 45)) {
v6 = 0;
}
}
}
}

}

uint8_t t_23 = v6;
if (t_23) {
t_23 = (v5 <= (1000000000000000.0));
}
if (t_23) {
double t_24;
uint8_t t_25 = (v5 > (1.0));
switch (t_25) {
case INT64_C(1):
{
t_24 = (((double)v4) / v5);
break;
}
default: {
t_24 = ((double)v4);
break;
}
}
v9 = t_24;
double t_26;
int32_t t_27 = v2.f1;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824378, t_28, v3->len);
int32_t t_29 = ((tn_u8 *)v3->p)[t_28];
uint8_t t_30 = (t_29 == 45);
switch (t_30) {
case INT64_C(1):
{
t_26 = (- v9);
break;
}
default: {
t_26 = v9;
break;
}
}
double t_31 = t_26;
tn_release(mark); tn_del_out(dr_1); return t_31;
}
}
int32_t t_32 = v1.f0;
tn_str * t_33 = f_text_of_game_rows(v0, t_32);
double t_34 = tn_parse_float(t_33, 81570824381);
double t_35 = t_34;
tn_release(mark); tn_del_out(dr_1); return t_35;
}
static tn_str * f_quote_json(tn_str * v0) {
void * v1;
void * t_1 = f_writer();
v1 = t_1;
f_put_str_json(v1, v0);
tn_str * t_2 = f_written_json(v1);
return t_2;
}
static void * f_writer(void) {
void * t_1 = f_out_core();
return t_1;
}
static tn_str * f_written_json(void * v0) {
tn_str * t_1 = f_take_core(v0);
return t_1;
}
static void f_put_str_json(void * v0, tn_str * v1) {
int32_t t_1 = v1->len;
f_text_core(v0, v1, ((int64_t)((int64_t)t_1)));
}
static inline S_reflect_Reader * f_reader_reflect(tn_arr * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_reflect_Reader * t_3 = tn_alloc(sizeof(S_reflect_Reader));
t_3->f0 = v0;
t_3->f1 = 0;
t_3->f2 = t_1;
t_3->f3 = ((tn_str *)&s_2);
t_3->f4 = 0;
return t_3;
}
static inline void f_bad_reflect(S_reflect_Reader * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_1, ((tn_str *)&s_2)))) {
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 114,101,102,108,101,99,116,58,32,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 32,97,116,32,98,121,116,101,32,0 } };
int32_t t_5 = v0->f1;
_Alignas(8) char b_6[72];
tn_str * t_7 = tn_str_int_at(b_6, t_5);
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v1, ((tn_str *)&s_4), t_7 }, 4);
tn_str * t_9 = tn_keep_ks(t_8, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_9;
}
int32_t t_10 = v0->f2;
v0->f1 = t_10;
}
static inline uint8_t f_need_reflect(S_reflect_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 65179484190, 0, 0);
if ((t_3 >= v1)) {
return 1;
}
static const struct { int32_t len; char d[14]; } s_4 = { 13, { 116,104,101,32,100,97,116,97,32,101,110,100,115,0 } };
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, ((tn_str *)&s_4));
return 0;
}
static void f_done_reflect(S_reflect_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)tn_streq(t_1, ((tn_str *)&s_2)));
if (t_3) {
int32_t t_4 = v0->f1;
int32_t t_5 = v0->f2;
t_3 = (t_4 != t_5);
}
if (t_3) {
int32_t t_6 = v0->f2;
int32_t t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_6, t_7, &t_8), 0)) tn_panic(217, 65179484211, 0, 0);
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, t_8);
static const struct { int32_t len; char d[21]; } s_11 = { 20, { 32,98,121,116,101,115,32,97,114,101,32,108,101,102,116,32,111,118,101,114,0 } };
tn_str * t_12 = tn_concat(t_10, ((tn_str *)&s_11));
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, t_12);
}
}
static inline uint64_t f_get_reflect(S_reflect_Reader * v0, int32_t v1) {
uint64_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_need_reflect(v0, v1);
if ((!t_1)) {
return UINT64_C(0);
}
v2 = UINT64_C(0);
int32_t t_2 = v1;
{
for (v3 = 0; v3 < t_2; v3++) { 
tn_arr * t_3 = v0->f0;
int32_t t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, v3, &t_5), 0)) tn_panic(217, 65179484227, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 65179484227, t_6, t_3->len);
int32_t t_7 = ((tn_u8 *)t_3->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(8, v3, &t_8), 0)) tn_panic(217, 65179484227, 0, 0);
v2 = (v2 | ((uint64_t)((uint64_t)((uint64_t)((int64_t)t_7)) << (t_8 & 63))));
}

}

int32_t t_9 = v0->f1;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 65179484229, 0, 0);
v0->f1 = t_10;
return v2;
}
static inline int32_t f_get_int(S_reflect_Reader * v0) {
int64_t v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 4);
v1 = ((int64_t)t_1);
int64_t t_2 = f_signed_core(v1);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 65179484237, t_2, 4);
return ((int32_t)t_2);
}
static inline float f_get_f32(S_reflect_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 4);
float t_2 = f_f32_from_core_n(((int64_t)t_1));
return t_2;
}
static inline uint8_t f_get_bool(S_reflect_Reader * v0) {
uint64_t v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 1);
v1 = t_1;
if ((v1 > UINT64_C(1))) {
static const struct { int32_t len; char d[17]; } s_2 = { 16, { 97,32,98,111,111,108,32,105,115,32,48,32,111,114,32,49,0 } };
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, ((tn_str *)&s_2));
}
return (v1 == UINT64_C(1));
}
static inline int32_t f_get_len(S_reflect_Reader * v0) {
int64_t v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 4);
v1 = ((int64_t)t_1);
int32_t t_2 = v0->f2;
int32_t t_3 = v0->f1;
if ((v1 > ((int64_t)(((int64_t)t_2) - ((int64_t)t_3))))) {
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 97,32,99,111,117,110,116,32,111,102,32,0 } };
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, v1);
static const struct { int32_t len; char d[23]; } s_7 = { 22, { 32,105,115,32,109,111,114,101,32,116,104,97,110,32,116,104,101,32,100,97,116,97,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_6, ((tn_str *)&s_7) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, t_8);
return 0;
}
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 65179484309, v1, 4);
return ((int32_t)v1);
}
static tn_str * f_get_str(S_reflect_Reader * v0) {
int32_t v1;
tn_str * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
int32_t t_1 = f_get_len(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_need_reflect(v0, v1);
if ((!t_2)) {
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
return ((tn_str *)&s_3);
}
tn_arr * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int32_t t_6 = v0->f1;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v1, &t_7), 0)) tn_panic(217, 65179484320, 0, 0);
tn_arr * t_8 = tn_arr_slice(t_4, t_5, (int64_t)t_7, 1, 65179484320);
tn_str * t_9 = tn_str_bytes(t_8);
v2 = t_9;
int32_t t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v1, &t_11), 0)) tn_panic(217, 65179484321, 0, 0);
v0->f1 = t_11;
return v2;
}
static inline tn_str * f_word_fx_effect(tn_str * v0, int32_t v1) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 32,0 } };
tn_arr * t_2 = tn_split(v0, ((tn_str *)&s_1), 15586033936);
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 15586033936, t_3, t_2->len);
tn_str * t_4 = ((tn_str * *)t_2->p)[t_3];
return t_4;
}
static inline S_fx_effect_Range * f_between_fx_effect(float v0, float v1) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586033943);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586033943);
S_fx_effect_Range * t_3 = tn_alloc(sizeof(S_fx_effect_Range));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static S_fx_effect_Range * f_only_fx_effect(float v0) {
S_fx_effect_Range * t_1 = f_between_fx_effect(v0, v0);
return t_1;
}
static inline S_fx_effect_Triple f_point_fx_effect(float v0, float v1, float v2) {
return ((S_fx_effect_Triple){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline tn_arr * f__fade_fx_effect(void) {
tn_arr * t_1 = tn_arr_new(2, sizeof(S_fx_effect_ColourKey), 15586033950);
((S_fx_effect_ColourKey *)t_1->p)[0] = ((S_fx_effect_ColourKey){ .f0 = (0.0f), .f1 = ((S_fx_effect_Paint){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f), .f3 = (1.0f) }) });
((S_fx_effect_ColourKey *)t_1->p)[1] = ((S_fx_effect_ColourKey){ .f0 = (1.0f), .f1 = ((S_fx_effect_Paint){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f), .f3 = (0.0f) }) });
return t_1;
}
static inline tn_arr * f__line_fx_effect(float v0, float v1) {
tn_arr * t_1 = tn_arr_new(2, sizeof(S_fx_effect_Key), 15586033953);
((S_fx_effect_Key *)t_1->p)[0] = ((S_fx_effect_Key){ .f0 = (0.0f), .f1 = v0 });
((S_fx_effect_Key *)t_1->p)[1] = ((S_fx_effect_Key){ .f0 = (1.0f), .f1 = v1 });
return t_1;
}
static S_fx_effect_Noise * f_noise_fx_effect(void) {
S_fx_effect_Range * t_1 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_2 = f_point_fx_effect((1.0f), (1.0f), (1.0f));
tn_arr * t_3 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586033959);
S_fx_effect_Noise * t_4 = tn_alloc(sizeof(S_fx_effect_Noise));
t_4->f0 = t_1;
t_4->f1 = t_2;
t_4->f2 = (0.5f);
t_4->f3 = (0.0f);
t_4->f4 = 1;
t_4->f5 = (0.5f);
t_4->f6 = (2.0f);
t_4->f7 = 0;
t_4->f8 = (1.0f);
t_4->f9 = (0.0f);
t_4->f10 = (0.0f);
t_4->f11 = t_3;
return t_4;
}
static S_fx_effect_Distances * f_no_distances(void) {
S_fx_effect_Triple t_1 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5139, 15586033962);
S_fx_effect_Distances * t_3 = tn_alloc(sizeof(S_fx_effect_Distances));
t_3->f0 = t_1;
t_3->f1 = (1.0f);
t_3->f2 = 0;
t_3->f3 = t_2;
return t_3;
}
static S_fx_effect_Collision * f_collision_fx_effect(void) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Plane), 15586033965);
S_fx_effect_Triple t_2 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Distances * t_3 = f_no_distances();
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
S_fx_effect_Collision * t_5 = tn_alloc(sizeof(S_fx_effect_Collision));
t_5->f0 = 0;
t_5->f1 = (0.0f);
t_5->f2 = (0.5f);
t_5->f3 = (0.0f);
t_5->f4 = (0.0f);
t_5->f5 = (0.0f);
t_5->f6 = (0.0f);
t_5->f7 = 1;
t_5->f8 = t_1;
t_5->f9 = (0.0f);
t_5->f10 = 0;
t_5->f11 = (0.0f);
t_5->f12 = t_2;
t_5->f13 = t_3;
t_5->f14 = ((tn_str *)&s_4);
return t_5;
}
static S_fx_effect_Trail * f_trail_fx_effect(void) {
tn_arr * t_1 = f__line_fx_effect((1.0f), (0.0f));
tn_arr * t_2 = f__fade_fx_effect();
tn_arr * t_3 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15586033974);
static const struct { int32_t len; char d[13]; } s_4 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
S_fx_effect_Trail * t_5 = tn_alloc(sizeof(S_fx_effect_Trail));
t_5->f0 = 0;
t_5->f1 = (0.3f);
t_5->f2 = (0.0f);
t_5->f3 = t_1;
t_5->f4 = t_2;
t_5->f5 = t_3;
t_5->f6 = ((tn_str *)&s_4);
t_5->f7 = 1;
t_5->f8 = 0;
t_5->f9 = 1;
t_5->f10 = 1;
t_5->f11 = 0;
t_5->f12 = 0;
t_5->f13 = 1;
t_5->f14 = (1.0f);
t_5->f15 = (0.0f);
t_5->f16 = 0;
t_5->f17 = 1;
t_5->f18 = 2;
return t_5;
}
static inline S_fx_effect_Light * f_light_fx_effect(void) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586033981);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586033981);
S_fx_effect_Light * t_3 = tn_alloc(sizeof(S_fx_effect_Light));
t_3->f0 = 0;
t_3->f1 = ((S_fx_effect_Paint){ .f0 = (1.0f), .f1 = (0.8f), .f2 = (0.6f), .f3 = (1.0f) });
t_3->f2 = (3.0f);
t_3->f3 = (1.0f);
t_3->f4 = (1.0f);
t_3->f5 = 8;
t_3->f6 = 1;
t_3->f7 = 0;
t_3->f8 = 1;
t_3->f9 = t_1;
t_3->f10 = t_2;
return t_3;
}
static S_fx_effect_BySpeed * f_by_speed(void) {
S_fx_effect_Range * t_1 = f_between_fx_effect((0.0f), (1.0f));
tn_arr * t_2 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586033984);
S_fx_effect_BySpeed * t_3 = tn_alloc(sizeof(S_fx_effect_BySpeed));
t_3->f0 = 0;
t_3->f1 = t_1;
t_3->f2 = t_2;
return t_3;
}
static S_fx_effect_VelocityOverLife * f_velocity_over_life(void) {
S_fx_effect_Range * t_1 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_2 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_3 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_4 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_5 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_6 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_7 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_8 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_9 = f_only_fx_effect((1.0f));
S_fx_effect_VelocityOverLife * t_10 = tn_alloc(sizeof(S_fx_effect_VelocityOverLife));
t_10->f0 = 0;
t_10->f1 = t_1;
t_10->f2 = t_2;
t_10->f3 = t_3;
t_10->f4 = 0;
t_10->f5 = t_4;
t_10->f6 = t_5;
t_10->f7 = t_6;
t_10->f8 = t_7;
t_10->f9 = t_8;
t_10->f10 = t_9;
return t_10;
}
static inline S_fx_effect_Trigger * f_trigger(void) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15586033993);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15586033993);
#endif
S_fx_effect_Trigger * t_2 = tn_alloc(sizeof(S_fx_effect_Trigger));
t_2->f0 = 0;
t_2->f1 = t_1;
t_2->f2 = 0;
t_2->f3 = 0;
t_2->f4 = 0;
t_2->f5 = 0;
t_2->f6 = (0.0f);
return t_2;
}
static S_fx_effect_Emitter * f_emitter_fx_effect(int32_t v0) {
static const struct { int32_t len; char d[13]; } s_1 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
S_fx_effect_Range * t_2 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_3 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_4 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_5 = f_between_fx_effect((0.5f), (1.0f));
S_fx_effect_Range * t_6 = f_between_fx_effect((1.0f), (2.0f));
S_fx_effect_Range * t_7 = f_between_fx_effect((0.3f), (0.5f));
S_fx_effect_Range * t_8 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_9 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_10 = f_point_fx_effect((0.0f), (1.0f), (0.0f));
S_fx_effect_Triple t_11 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_12 = f_only_fx_effect((0.0f));
tn_arr * t_13 = f__line_fx_effect((1.0f), (1.0f));
tn_arr * t_14 = f__fade_fx_effect();
S_fx_effect_Range * t_15 = f_only_fx_effect((1.0f));
S_fx_effect_Triple t_16 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_17 = tn_arr_new(0, 8, 15586034000);
#else
tn_arr * t_17 = tn_arr_new(0, 4, 15586034000);
#endif
tn_arr * t_18 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15586034000);
tn_arr * t_19 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15586034000);
S_fx_effect_Triple t_20 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_21 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_22 = f_between_fx_effect((0.0f), (1.0f));
S_fx_effect_Range * t_23 = f_between_fx_effect((0.0f), (1.0f));
tn_arr * t_24 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15586034002);
tn_arr * t_25 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586034002);
S_fx_effect_Noise * t_26 = f_noise_fx_effect();
S_fx_effect_Range * t_27 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_28 = f_point_fx_effect((1.0f), (1.0f), (1.0f));
S_fx_effect_Collision * t_29 = f_collision_fx_effect();
#if __SIZEOF_POINTER__ == 8
tn_arr * t_30 = tn_arr_new(0, 8, 15586034003);
#else
tn_arr * t_30 = tn_arr_new(0, 4, 15586034003);
#endif
S_fx_effect_Trail * t_31 = f_trail_fx_effect();
S_fx_effect_Light * t_32 = f_light_fx_effect();
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
S_fx_effect_Triple t_34 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_35 = f_only_fx_effect((1.0f));
S_fx_effect_Range * t_36 = f_only_fx_effect((1.0f));
S_fx_effect_Range * t_37 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_38 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_39 = f_only_fx_effect((1.0f));
tn_arr * t_40 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15586034007);
tn_arr * t_41 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586034007);
tn_arr * t_42 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586034007);
tn_arr * t_43 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15586034007);
S_fx_effect_Range * t_44 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_45 = f_only_fx_effect((0.0f));
S_fx_effect_BySpeed * t_46 = f_by_speed();
S_fx_effect_VelocityOverLife * t_47 = f_velocity_over_life();
S_fx_effect_Range * t_48 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_49 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_50 = f_only_fx_effect((0.0f));
S_fx_effect_Force * t_51 = tn_alloc(sizeof(S_fx_effect_Force));
t_51->f0 = 0;
t_51->f1 = t_48;
t_51->f2 = t_49;
t_51->f3 = t_50;
t_51->f4 = 0;
t_51->f5 = 0;
S_fx_effect_Range * t_52 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_53 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_54 = f_only_fx_effect((0.0f));
S_fx_effect_Limits * t_55 = tn_alloc(sizeof(S_fx_effect_Limits));
t_55->f0 = 0;
t_55->f1 = t_52;
t_55->f2 = t_53;
t_55->f3 = t_54;
t_55->f4 = 0;
S_fx_effect_Range * t_56 = f_only_fx_effect((1.0f));
S_fx_effect_Inherit * t_57 = tn_alloc(sizeof(S_fx_effect_Inherit));
t_57->f0 = 0;
t_57->f1 = 0;
t_57->f2 = t_56;
S_fx_effect_BySpeed * t_58 = f_by_speed();
S_fx_effect_Range * t_59 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_60 = f_only_fx_effect((0.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_61 = tn_arr_new(0, 8, 15586034012);
#else
tn_arr * t_61 = tn_arr_new(0, 4, 15586034012);
#endif
S_fx_effect_Triple t_62 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_63 = tn_arr_new(0, 8, 15586034013);
#else
tn_arr * t_63 = tn_arr_new(0, 4, 15586034013);
#endif
S_fx_effect_Trigger * t_64 = f_trigger();
S_fx_effect_Emitter * t_65 = tn_alloc(sizeof(S_fx_effect_Emitter));
t_65->f0 = v0;
t_65->f1 = 0;
t_65->f2 = 0;
t_65->f3 = ((tn_str *)&s_1);
t_65->f4 = 1;
t_65->f5 = 1;
t_65->f6 = (0.0f);
t_65->f7 = 1;
t_65->f8 = 0;
t_65->f9 = 0;
t_65->f10 = 0;
t_65->f11 = t_2;
t_65->f12 = t_3;
t_65->f13 = t_4;
t_65->f14 = (0.0f);
t_65->f15 = 0;
t_65->f16 = t_5;
t_65->f17 = t_6;
t_65->f18 = t_7;
t_65->f19 = t_8;
t_65->f20 = t_9;
t_65->f21 = t_10;
t_65->f22 = (180.0f);
t_65->f23 = 0;
t_65->f24 = (0.0f);
t_65->f25 = t_11;
t_65->f26 = t_12;
t_65->f27 = (0.0f);
t_65->f28 = t_13;
t_65->f29 = t_14;
t_65->f30 = 1;
t_65->f31 = t_15;
t_65->f32 = t_16;
t_65->f33 = t_17;
t_65->f34 = t_18;
t_65->f35 = 0;
t_65->f36 = t_19;
t_65->f37 = 0;
t_65->f38 = 0;
t_65->f39 = 0;
t_65->f40 = t_20;
t_65->f41 = t_21;
t_65->f42 = t_22;
t_65->f43 = t_23;
t_65->f44 = t_24;
t_65->f45 = t_25;
t_65->f46 = t_26;
t_65->f47 = (1.0f);
t_65->f48 = t_27;
t_65->f49 = (360.0f);
t_65->f50 = (1.0f);
t_65->f51 = (0.0f);
t_65->f52 = 0;
t_65->f53 = t_28;
t_65->f54 = t_29;
t_65->f55 = t_30;
t_65->f56 = t_31;
t_65->f57 = t_32;
t_65->f58 = 0;
t_65->f59 = (0.2f);
t_65->f60 = (0.0f);
t_65->f61 = 0;
t_65->f62 = ((tn_str *)&s_33);
t_65->f63 = t_34;
t_65->f64 = (0.0f);
t_65->f65 = (0.0f);
t_65->f66 = (0.0f);
t_65->f67 = 0;
t_65->f68 = (0.0f);
t_65->f69 = 0;
t_65->f70 = (1.0f);
t_65->f71 = (0.0f);
t_65->f72 = 0;
t_65->f73 = t_35;
t_65->f74 = t_36;
t_65->f75 = 0;
t_65->f76 = t_37;
t_65->f77 = t_38;
t_65->f78 = t_39;
t_65->f79 = t_40;
t_65->f80 = t_41;
t_65->f81 = t_42;
t_65->f82 = t_43;
t_65->f83 = 0;
t_65->f84 = t_44;
t_65->f85 = t_45;
t_65->f86 = t_46;
t_65->f87 = t_47;
t_65->f88 = t_51;
t_65->f89 = t_55;
t_65->f90 = (1.0f);
t_65->f91 = 0;
t_65->f92 = 0;
t_65->f93 = t_57;
t_65->f94 = t_58;
t_65->f95 = (0.0f);
t_65->f96 = (-1);
t_65->f97 = t_59;
t_65->f98 = t_60;
t_65->f99 = (0.0f);
t_65->f100 = (0.0f);
t_65->f101 = t_61;
t_65->f102 = t_62;
t_65->f103 = (0.0f);
t_65->f104 = 0;
t_65->f105 = 0;
t_65->f106 = (0.0f);
t_65->f107 = (0.0f);
t_65->f108 = t_63;
t_65->f109 = 0;
t_65->f110 = t_64;
return t_65;
}
static inline S_fx_effect_Effect * f_effect_fx_effect(void) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15586034023);
tn_arr * t_2 = tn_arr_new(0, 8, 15586034023);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15586034023);
tn_arr * t_2 = tn_arr_new(0, 4, 15586034023);
#endif
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 15586034023);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 15586034023);
#endif
S_fx_effect_Model * t_6 = tn_alloc(sizeof(S_fx_effect_Model));
t_6->f0 = ((tn_str *)&s_3);
t_6->f1 = ((tn_str *)&s_4);
t_6->f2 = (1.0f);
t_6->f3 = 0;
t_6->f4 = 1;
t_6->f5 = t_5;
S_fx_effect_Effect * t_7 = tn_alloc(sizeof(S_fx_effect_Effect));
t_7->f0 = t_1;
t_7->f1 = t_2;
t_7->f2 = t_6;
return t_7;
}
static inline uint8_t f_curved_fx_effect(S_fx_effect_Range * v0) {
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
return (t_2 > 0);
}
static inline uint8_t f_same_fx_effect(S_fx_effect_Range * v0, float v1, float v2) {
uint8_t t_1 = f_curved_fx_effect(v0);
uint8_t t_2 = (!t_1);
if (t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 == 0);
}
uint8_t t_5 = t_2;
if (t_5) {
float t_6 = v0->f0;
t_5 = (t_6 == v1);
}
uint8_t t_7 = t_5;
if (t_7) {
float t_8 = v0->f1;
t_7 = (t_8 == v2);
}
return t_7;
}
static inline uint8_t f_noisy(S_fx_effect_Noise * v0) {
S_fx_effect_Range * t_1 = v0->f0;
float t_2 = t_1->f1;
uint8_t t_3 = ((uint8_t)tn_lt_f32((0.0f), t_2));
if (!t_3) {
S_fx_effect_Range * t_4 = v0->f0;
uint8_t t_5 = f_curved_fx_effect(t_4);
t_3 = t_5;
}
return t_3;
}
static tn_str * f__real_fx_write(float v0) {
double v1;
uint64_t v2;
double v3;
tn_str * v4;
int32_t v5;
tn_str * v6;
double t_1 = ((double)v0);
double t_2 = fabs(t_1);
v1 = (t_2 * (1000.0));
uint8_t t_3 = (v1 != v1);
if (!t_3) {
t_3 = (v1 > (9e18));
}
if (t_3) {
tn_str * t_4;
uint8_t t_5 = (v1 != v1);
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 48,0 } };
t_4 = ((tn_str *)&s_6);
break;
}
default: {
tn_str * t_7;
uint8_t t_8 = ((uint8_t)tn_lt_f32(v0, (0.0f)));
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 45,0 } };
t_7 = ((tn_str *)&s_9);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
t_7 = ((tn_str *)&s_10);
break;
}
}
double t_11 = ((double)v0);
double t_12 = fabs(t_11);
double t_13 = tn_min_f64(t_12, (1.8e19));
uint64_t t_14 = tn_f2u(t_13);
tn_str * t_15 = tn_str_u64(t_14);
tn_str * t_16 = tn_concat(t_7, t_15);
t_4 = t_16;
break;
}
}
return t_4;
}
uint64_t t_17 = tn_f2u(v1);
v2 = t_17;
v3 = (v1 - ((double)v2));
uint8_t t_18 = (v3 > (0.5));
if (!t_18) {
uint8_t t_19 = (v3 == (0.5));
if (t_19) {
uint64_t t_20 = UINT64_C(2);
if (__builtin_expect(t_20 == 0, 0)) tn_panic(2, 15619588107, 0, 0);
t_19 = ((v2 % t_20) == UINT64_C(1));
}
t_18 = t_19;
}
if (t_18) {
v2 = (v2 + UINT64_C(1));
}
if ((v2 == UINT64_C(0))) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 48,0 } };
return ((tn_str *)&s_21);
}
tn_str * t_22;
uint8_t t_23 = ((uint8_t)tn_lt_f32(v0, (0.0f)));
switch (t_23) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 45,0 } };
t_22 = ((tn_str *)&s_24);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
t_22 = ((tn_str *)&s_25);
break;
}
}
uint64_t t_26 = UINT64_C(1000);
if (__builtin_expect(t_26 == 0, 0)) tn_panic(2, 15619588109, 0, 0);
tn_str * t_27 = tn_str_u64((v2 / t_26));
tn_str * t_28 = tn_concat(t_22, t_27);
v4 = t_28;
uint64_t t_29 = UINT64_C(1000);
if (__builtin_expect(t_29 == 0, 0)) tn_panic(2, 15619588110, 0, 0);
uint64_t t_30 = (v2 % t_29);
if (__builtin_expect(t_30 > INT32_MAX, 0)) tn_panic(117, 15619588110, t_30, 4);
v5 = ((int32_t)t_30);
if ((v5 == 0)) {
return v4;
}
tn_str * t_31;
uint8_t t_32 = ((v5 % 100) == 0);
switch (t_32) {
case INT64_C(1):
{
tn_str * t_33 = tn_str_int((v5 / 100));
t_31 = t_33;
break;
}
default: {
tn_str * t_34;
uint8_t t_35 = ((v5 % 10) == 0);
switch (t_35) {
case INT64_C(1):
{
tn_str * t_36;
uint8_t t_37 = (v5 < 100);
switch (t_37) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_38 = { 1, { 48,0 } };
t_36 = ((tn_str *)&s_38);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_39 = { 0, { 0 } };
t_36 = ((tn_str *)&s_39);
break;
}
}
_Alignas(8) char b_40[72];
tn_str * t_41 = tn_str_int_at(b_40, (v5 / 10));
tn_str * t_42 = tn_concat(t_36, t_41);
t_34 = t_42;
break;
}
default: {
tn_str * t_43;
uint8_t t_44 = (v5 < 100);
switch (t_44) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_45 = { 1, { 48,0 } };
t_43 = ((tn_str *)&s_45);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_46 = { 0, { 0 } };
t_43 = ((tn_str *)&s_46);
break;
}
}
tn_str * t_47;
uint8_t t_48 = (v5 < 10);
switch (t_48) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_49 = { 1, { 48,0 } };
t_47 = ((tn_str *)&s_49);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
t_47 = ((tn_str *)&s_50);
break;
}
}
_Alignas(8) char b_51[72];
tn_str * t_52 = tn_str_int_at(b_51, v5);
tn_str * t_53 = tn_concat_n((tn_str *[]){ t_43, t_47, t_52 }, 3);
t_34 = t_53;
break;
}
}
t_31 = t_34;
break;
}
}
v6 = t_31;
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 46,0 } };
tn_str * t_55 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_54), v6 }, 3);
return t_55;
}
static inline tn_str * f__list_fx_write(tn_arr * v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 91,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 44,0 } };
tn_str * t_3 = tn_join(v0, ((tn_str *)&s_2));
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 93,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_3, ((tn_str *)&s_4) }, 3);
return t_5;
}
static inline tn_str * f__pair_fx_write(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 91,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 93,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 5);
return t_4;
}
static tn_str * f__three_fx_write(S_fx_effect_Triple v0) {
float t_1 = v0.f0;
tn_str * t_2 = f__real_fx_write(t_1);
float t_3 = v0.f1;
tn_str * t_4 = f__real_fx_write(t_3);
float t_5 = v0.f2;
tn_str * t_6 = f__real_fx_write(t_5);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(3, 8, 15619588120);
#else
tn_arr * t_7 = tn_arr_new(3, 4, 15619588120);
#endif
((tn_str * *)t_7->p)[0] = t_2;
((tn_str * *)t_7->p)[1] = t_4;
((tn_str * *)t_7->p)[2] = t_6;
tn_str * t_8 = f__list_fx_write(t_7);
return t_8;
}
static tn_str * f__keys_fx_write(tn_arr * v0) {
S_fx_effect_Key v1;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
S_fx_effect_Key *p_1 = x_1->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_1 = tn_arr_new(n_1, 8, 15619588122);
#else
tn_arr *t_1 = tn_arr_new(n_1, 4, 15619588122);
#endif
tn_str * *o_1 = t_1->p;
struct c_mesh_reduce_886 c_mesh_reduce_886 = { p_1, o_1 };
if (tn_par(w_mesh_reduce_792, &c_mesh_reduce_886, sizeof c_mesh_reduce_886, n_1, 2484, 0)) {
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v1 = p_1[i_1];
float t_2 = v1.f0;
tn_str * t_3 = f__real_fx_write(t_2);
float t_4 = v1.f1;
tn_str * t_5 = f__real_fx_write(t_4);
tn_str * t_6 = f__pair_fx_write(t_3, t_5);
o_1[i_1] = t_6;
}
}
tn_str * t_7 = f__list_fx_write(t_1);
return t_7;
}
static tn_str * f__range_fx_write(S_fx_effect_Range * v0) {
uint8_t t_1 = f_curved_fx_effect(v0);
if (t_1) {
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 123,34,99,117,114,118,101,34,58,0 } };
tn_arr * t_3 = v0->f2;
tn_str * t_4 = f__keys_fx_write(t_3);
tn_str * t_5;
tn_arr * t_6 = v0->f3;
int32_t t_7 = t_6->len;
uint8_t t_8 = (t_7 > 0);
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s_9 = { 12, { 44,34,99,117,114,118,101,77,105,110,34,58,0 } };
tn_arr * t_10 = v0->f3;
tn_str * t_11 = f__keys_fx_write(t_10);
tn_str * t_12 = tn_concat(((tn_str *)&s_9), t_11);
t_5 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_5 = ((tn_str *)&s_13);
break;
}
}
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 125,0 } };
tn_str * t_15 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_4, t_5, ((tn_str *)&s_14) }, 4);
return t_15;
}
tn_str * t_16;
float t_17 = v0->f0;
float t_18 = v0->f1;
uint8_t t_19 = (t_17 == t_18);
switch (t_19) {
case INT64_C(1):
{
float t_20 = v0->f0;
tn_str * t_21 = f__real_fx_write(t_20);
t_16 = t_21;
break;
}
default: {
float t_22 = v0->f0;
tn_str * t_23 = f__real_fx_write(t_22);
float t_24 = v0->f1;
tn_str * t_25 = f__real_fx_write(t_24);
tn_str * t_26 = f__pair_fx_write(t_23, t_25);
t_16 = t_26;
break;
}
}
return t_16;
}
static inline tn_str * f__channel_fx_write(float v0) {
int32_t v1;
float t_1 = tn_max_f32(v0, (0.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
double t_3 = floor((((double)(t_2 * (255.0f))) + (0.5)));
int32_t t_4 = tn_f2i32(t_3);
v1 = t_4;
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_6 = (int64_t)(v1 / 16);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)((tn_str *)&s_5)->len, 0)) tn_panic(1, 15619588133, t_6, ((tn_str *)&s_5)->len);
int32_t t_7 = (uint8_t)((tn_str *)&s_5)->d[t_6];
tn_str * t_8 = tn_chr(t_7, 15619588133);
static const struct { int32_t len; char d[17]; } s_9 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_10 = (int64_t)(v1 % 16);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)((tn_str *)&s_9)->len, 0)) tn_panic(1, 15619588133, t_10, ((tn_str *)&s_9)->len);
int32_t t_11 = (uint8_t)((tn_str *)&s_9)->d[t_10];
tn_str * t_12 = tn_chr(t_11, 15619588133);
tn_str * t_13 = tn_concat(t_8, t_12);
return t_13;
}
static tn_str * f_colour_fx_write(S_fx_effect_Paint v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 35,0 } };
float t_2 = v0.f0;
tn_str * t_3 = f__channel_fx_write(t_2);
float t_4 = v0.f1;
tn_str * t_5 = f__channel_fx_write(t_4);
float t_6 = v0.f2;
tn_str * t_7 = f__channel_fx_write(t_6);
float t_8 = v0.f3;
tn_str * t_9 = f__channel_fx_write(t_8);
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_3, t_5, t_7, t_9 }, 5);
return t_10;
}
static tn_str * f__colours_fx_write(tn_arr * v0) {
S_fx_effect_ColourKey v1;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_1 = tn_arr_new(v0->len, 8, 15619588138);
#else
tn_arr *t_1 = tn_arr_new(v0->len, 4, 15619588138);
#endif
t_1->len = 0;
for (int64_t i_1 = 0; i_1 < v0->len; i_1++) {
v1 = ((S_fx_effect_ColourKey *)v0->p)[i_1];
float t_2 = v1.f0;
tn_str * t_3 = f__real_fx_write(t_2);
S_fx_effect_Paint t_4 = v1.f1;
tn_str * t_5 = f_colour_fx_write(t_4);
tn_str * t_6 = f_quote_json(t_5);
tn_str * t_7 = f__pair_fx_write(t_3, t_6);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow(t_1, 8);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow(t_1, 4);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_7;

}
tn_str * t_8 = f__list_fx_write(t_1);
return t_8;
}
static inline S_fx_write_Out * f__new_fx_write(void) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15619588143);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15619588143);
#endif
S_fx_write_Out * t_2 = tn_alloc(sizeof(S_fx_write_Out));
t_2->f0 = t_1;
return t_2;
}
static inline void f__put_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 34,0 } };
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 34,58,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3), v2 }, 4);
tn_str * t_5 = tn_keep_ks(t_4, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_5;
}
static inline tn_str * f__text_fx_write(S_fx_write_Out * v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 123,0 } };
tn_arr * t_2 = v0->f0;
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 44,0 } };
tn_str * t_4 = tn_join(t_2, ((tn_str *)&s_3));
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 125,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_4, ((tn_str *)&s_5) }, 3);
return t_6;
}
static void f__word_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = f_quote_json(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
static void f__choice_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = f_word_fx_effect(v4, v2);
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, v1, t_1);
}
}
static void f__number_fx_write(S_fx_write_Out * v0, tn_str * v1, float v2, float v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = f__real_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
}
static void f__whole_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = tn_str_int(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
}
static void f__flag_fx_write(S_fx_write_Out * v0, tn_str * v1, uint8_t v2, uint8_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = tn_str_bool(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
}
static void f__place_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Triple v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v2.f0;
uint8_t t_2 = (t_1 != (0.0f));
if (!t_2) {
float t_3 = v2.f1;
t_2 = (t_3 != (0.0f));
}
uint8_t t_4 = t_2;
if (!t_4) {
float t_5 = v2.f2;
t_4 = (t_5 != (0.0f));
}
if (t_4) {
tn_str * t_6 = f__three_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_6);
}
}
static void f__between_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2, float v3, float v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_same_fx_effect(v2, v3, v4);
if ((!t_1)) {
tn_str * t_2 = f__range_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_2);
}
}
static void f__amount_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_curved_fx_effect(v2);
uint8_t t_2 = t_1;
if (!t_2) {
float t_3 = v2->f0;
t_2 = (t_3 != (0.0f));
}
uint8_t t_4 = t_2;
if (!t_4) {
float t_5 = v2->f1;
t_4 = (t_5 != (0.0f));
}
if (t_4) {
tn_str * t_6 = f__range_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_6);
}
}
static void f__curve_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
if ((t_1 > 0)) {
tn_str * t_2 = f__keys_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_2);
}
}
static void f__gradient_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
if ((t_1 > 0)) {
tn_str * t_2 = f__colours_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_2);
}
}
static void f__names_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2) {
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
if ((t_1 > 0)) {
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(v2->len, 8, 15619588188);
#else
tn_arr *t_2 = tn_arr_new(v2->len, 4, 15619588188);
#endif
t_2->len = 0;
for (int64_t i_2 = 0; i_2 < v2->len; i_2++) {
v3 = ((tn_str * *)v2->p)[i_2];
tn_str * t_3 = f_quote_json(v3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow(t_2, 8);
#else
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow(t_2, 4);
#endif
((tn_str * *)t_2->p)[t_2->len++] = t_3;

}
tn_str * t_4 = f__list_fx_write(t_2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_4);
}
}
static void f__by_speed_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2, S_fx_effect_BySpeed * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v3->f0;
if (t_1) {
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 123,34,115,112,101,101,100,34,58,0 } };
S_fx_effect_Range * t_3 = v3->f1;
tn_str * t_4 = f__range_fx_write(t_3);
static const struct { int32_t len; char d[3]; } s_5 = { 2, { 44,34,0 } };
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 34,58,0 } };
tn_arr * t_7 = v3->f2;
tn_str * t_8 = f__keys_fx_write(t_7);
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 125,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_4, ((tn_str *)&s_5), v2, ((tn_str *)&s_6), t_8, ((tn_str *)&s_9) }, 7);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_10);
}
}
static void f__bursts_fx_write(S_fx_write_Out * v0, tn_arr * v1) {
tn_arr * v2;
S_fx_effect_Burst * v3;
S_fx_write_Out * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
if ((t_1 == 0)) {
return;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 15619588197);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 15619588197);
#endif
v2 = t_2;
tn_arr * t_3 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((S_fx_effect_Burst * *)t_3->p)[it_3];
int32_t t_6 = v3->f2;
uint8_t t_7 = (t_6 == 1);
if (t_7) {
S_fx_effect_Range * t_8 = v3->f1;
uint8_t t_9 = f_curved_fx_effect(t_8);
t_7 = (!t_9);
}
uint8_t t_10 = t_7;
if (t_10) {
S_fx_effect_Range * t_11 = v3->f1;
float t_12 = t_11->f0;
S_fx_effect_Range * t_13 = v3->f1;
float t_14 = t_13->f1;
t_10 = (t_12 == t_14);
}
uint8_t t_15 = t_10;
if (t_15) {
float t_16 = v3->f4;
t_15 = (t_16 == (1.0f));
}
if (t_15) {
float t_17 = v3->f0;
tn_str * t_18 = f__real_fx_write(t_17);
S_fx_effect_Range * t_19 = v3->f1;
float t_20 = t_19->f0;
tn_str * t_21 = f__real_fx_write(t_20);
tn_str * t_22 = f__pair_fx_write(t_18, t_21);
tn_str * t_23 = tn_keep_str(t_22, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_23;
continue;
}
S_fx_write_Out * t_24 = f__new_fx_write();
v4 = t_24;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,105,109,101,0 } };
float t_26 = v3->f0;
tn_str * t_27 = f__real_fx_write(t_26);
f__put_fx_write(v4, ((tn_str *)&s_25), t_27);
static const struct { int32_t len; char d[6]; } s_28 = { 5, { 99,111,117,110,116,0 } };
S_fx_effect_Range * t_29 = v3->f1;
tn_str * t_30 = f__range_fx_write(t_29);
f__put_fx_write(v4, ((tn_str *)&s_28), t_30);
int32_t t_31 = v3->f2;
if ((t_31 != 1)) {
static const struct { int32_t len; char d[7]; } s_32 = { 6, { 99,121,99,108,101,115,0 } };
int32_t t_33 = v3->f2;
tn_str * t_34 = tn_str_int(t_33);
f__put_fx_write(v4, ((tn_str *)&s_32), t_34);
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 105,110,116,101,114,118,97,108,0 } };
float t_36 = v3->f3;
tn_str * t_37 = f__real_fx_write(t_36);
f__put_fx_write(v4, ((tn_str *)&s_35), t_37);
}
static const struct { int32_t len; char d[7]; } s_38 = { 6, { 99,104,97,110,99,101,0 } };
float t_39 = v3->f4;
f__number_fx_write(v4, ((tn_str *)&s_38), t_39, (1.0f));
tn_str * t_40 = f__text_fx_write(v4);
tn_str * t_41 = tn_keep_str(t_40, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_41;
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
static const struct { int32_t len; char d[7]; } s_42 = { 6, { 98,117,114,115,116,115,0 } };
tn_str * t_43 = f__list_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_42), t_43);
}
static void f__start_colour_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1) {
tn_arr * v2;
S_fx_write_Out * v3;
S_fx_effect_ColourKey v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f34;
v2 = t_1;
tn_arr * t_2 = v1->f36;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_3 > 0);
if (!t_4) {
uint8_t t_5 = v1->f37;
t_4 = t_5;
}
if (t_4) {
S_fx_write_Out * t_6 = f__new_fx_write();
v3 = t_6;
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 103,114,97,100,105,101,110,116,0 } };
tn_str * t_8 = f__colours_fx_write(v2);
f__put_fx_write(v3, ((tn_str *)&s_7), t_8);
static const struct { int32_t len; char d[12]; } s_9 = { 11, { 103,114,97,100,105,101,110,116,77,105,110,0 } };
tn_arr * t_10 = v1->f36;
f__gradient_fx_write(v3, ((tn_str *)&s_9), t_10);
static const struct { int32_t len; char d[9]; } s_11 = { 8, { 111,118,101,114,84,105,109,101,0 } };
uint8_t t_12 = v1->f37;
f__flag_fx_write(v3, ((tn_str *)&s_11), t_12, 0);
static const struct { int32_t len; char d[11]; } s_13 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
tn_str * t_14 = f__text_fx_write(v3);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_13), t_14);
} else {
int32_t t_15 = v2->len;
if ((t_15 == 1)) {
static const struct { int32_t len; char d[11]; } s_16 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 15619588225, t_17, v2->len);
S_fx_effect_Paint t_18 = ((S_fx_effect_ColourKey *)v2->p)[t_17].f1;
tn_str * t_19 = f_colour_fx_write(t_18);
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_16), t_19);
} else {
uint8_t t_20 = v1->f35;
uint8_t t_21 = t_20;
if (t_21) {
int32_t t_22 = v2->len;
t_21 = (t_22 == 2);
}
if (t_21) {
static const struct { int32_t len; char d[11]; } s_23 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
tn_arr *x_24 = v2;
int64_t n_24 = x_24->len;
S_fx_effect_ColourKey *p_24 = x_24->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_24 = tn_arr_new(n_24, 8, 15619588227);
#else
tn_arr *t_24 = tn_arr_new(n_24, 4, 15619588227);
#endif
tn_str * *o_24 = t_24->p;
struct c_mesh_reduce_887 c_mesh_reduce_887 = { p_24, o_24 };
if (tn_par(w_mesh_reduce_793, &c_mesh_reduce_887, sizeof c_mesh_reduce_887, n_24, 1110, 0)) {
} else {
for (int64_t i_24 = 0; i_24 < n_24; i_24++) {
v4 = p_24[i_24];
S_fx_effect_Paint t_25 = v4.f1;
tn_str * t_26 = f_colour_fx_write(t_25);
o_24[i_24] = t_26;
}
}
tn_ks = ks; tn_ksd = 0;
f__names_fx_write(v0, ((tn_str *)&s_23), t_24);
} else {
static const struct { int32_t len; char d[11]; } s_27 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
tn_ks = ks; tn_ksd = 0;
f__gradient_fx_write(v0, ((tn_str *)&s_27), v2);
}
}
}
}
static void f__noise_fx_write(S_fx_write_Out * v0, S_fx_effect_Noise * v1) {
S_fx_write_Out * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_noisy(v1);
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 115,116,114,101,110,103,116,104,0 } };
S_fx_effect_Range * t_4 = v1->f0;
tn_str * t_5 = f__range_fx_write(t_4);
f__put_fx_write(v2, ((tn_str *)&s_3), t_5);
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 102,114,101,113,117,101,110,99,121,0 } };
float t_7 = v1->f2;
tn_str * t_8 = f__real_fx_write(t_7);
f__put_fx_write(v2, ((tn_str *)&s_6), t_8);
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 115,99,114,111,108,108,0 } };
float t_10 = v1->f3;
f__number_fx_write(v2, ((tn_str *)&s_9), t_10, (0.0f));
float t_11 = v1->f1.f0;
uint8_t t_12 = (t_11 != (1.0f));
if (!t_12) {
float t_13 = v1->f1.f1;
t_12 = (t_13 != (1.0f));
}
uint8_t t_14 = t_12;
if (!t_14) {
float t_15 = v1->f1.f2;
t_14 = (t_15 != (1.0f));
}
if (t_14) {
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 97,120,101,115,0 } };
S_fx_effect_Triple t_17 = v1->f1;
tn_str * t_18 = f__three_fx_write(t_17);
f__put_fx_write(v2, ((tn_str *)&s_16), t_18);
}
int32_t t_19 = v1->f4;
if ((t_19 != 1)) {
static const struct { int32_t len; char d[8]; } s_20 = { 7, { 111,99,116,97,118,101,115,0 } };
int32_t t_21 = v1->f4;
tn_str * t_22 = tn_str_int(t_21);
f__put_fx_write(v2, ((tn_str *)&s_20), t_22);
static const struct { int32_t len; char d[17]; } s_23 = { 16, { 111,99,116,97,118,101,77,117,108,116,105,112,108,105,101,114,0 } };
float t_24 = v1->f5;
tn_str * t_25 = f__real_fx_write(t_24);
f__put_fx_write(v2, ((tn_str *)&s_23), t_25);
static const struct { int32_t len; char d[12]; } s_26 = { 11, { 111,99,116,97,118,101,83,99,97,108,101,0 } };
float t_27 = v1->f6;
tn_str * t_28 = f__real_fx_write(t_27);
f__put_fx_write(v2, ((tn_str *)&s_26), t_28);
}
static const struct { int32_t len; char d[8]; } s_29 = { 7, { 100,97,109,112,105,110,103,0 } };
uint8_t t_30 = v1->f7;
f__flag_fx_write(v2, ((tn_str *)&s_29), t_30, 0);
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 112,111,115,105,116,105,111,110,0 } };
float t_32 = v1->f8;
f__number_fx_write(v2, ((tn_str *)&s_31), t_32, (1.0f));
static const struct { int32_t len; char d[9]; } s_33 = { 8, { 114,111,116,97,116,105,111,110,0 } };
float t_34 = v1->f9;
f__number_fx_write(v2, ((tn_str *)&s_33), t_34, (0.0f));
static const struct { int32_t len; char d[5]; } s_35 = { 4, { 115,105,122,101,0 } };
float t_36 = v1->f10;
f__number_fx_write(v2, ((tn_str *)&s_35), t_36, (0.0f));
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 114,101,109,97,112,0 } };
tn_arr * t_38 = v1->f11;
f__curve_fx_write(v2, ((tn_str *)&s_37), t_38);
static const struct { int32_t len; char d[6]; } s_39 = { 5, { 110,111,105,115,101,0 } };
tn_str * t_40 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_39), t_40);
}
static void f__collision_fx_write(S_fx_write_Out * v0, S_fx_effect_Collision * v1) {
S_fx_write_Out * v2;
S_fx_effect_Distances * v3;
S_fx_write_Out * v4;
float v5;
S_fx_effect_Plane v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 104,101,105,103,104,116,0 } };
float t_4 = v1->f1;
f__number_fx_write(v2, ((tn_str *)&s_3), t_4, (0.0f));
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 98,111,117,110,99,101,0 } };
float t_6 = v1->f2;
tn_str * t_7 = f__real_fx_write(t_6);
f__put_fx_write(v2, ((tn_str *)&s_5), t_7);
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 100,97,109,112,101,110,0 } };
float t_9 = v1->f3;
f__number_fx_write(v2, ((tn_str *)&s_8), t_9, (0.0f));
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 108,105,102,101,76,111,115,115,0 } };
float t_11 = v1->f4;
f__number_fx_write(v2, ((tn_str *)&s_10), t_11, (0.0f));
static const struct { int32_t len; char d[13]; } s_12 = { 12, { 109,105,110,75,105,108,108,83,112,101,101,100,0 } };
float t_13 = v1->f5;
f__number_fx_write(v2, ((tn_str *)&s_12), t_13, (0.0f));
static const struct { int32_t len; char d[13]; } s_14 = { 12, { 109,97,120,75,105,108,108,83,112,101,101,100,0 } };
float t_15 = v1->f6;
f__number_fx_write(v2, ((tn_str *)&s_14), t_15, (0.0f));
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 103,114,111,117,110,100,0 } };
uint8_t t_17 = v1->f7;
f__flag_fx_write(v2, ((tn_str *)&s_16), t_17, 1);
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 115,99,101,110,101,0 } };
uint8_t t_19 = v1->f10;
f__flag_fx_write(v2, ((tn_str *)&s_18), t_19, 0);
float t_20 = v1->f11;
if (((uint8_t)tn_lt_f32((0.0f), t_20))) {
static const struct { int32_t len; char d[19]; } s_21 = { 18, { 115,116,97,116,105,99,83,112,104,101,114,101,82,97,100,105,117,115,0 } };
float t_22 = v1->f11;
tn_str * t_23 = f__real_fx_write(t_22);
f__put_fx_write(v2, ((tn_str *)&s_21), t_23);
static const struct { int32_t len; char d[19]; } s_24 = { 18, { 115,116,97,116,105,99,83,112,104,101,114,101,67,101,110,116,101,114,0 } };
S_fx_effect_Triple t_25 = v1->f12;
tn_str * t_26 = f__three_fx_write(t_25);
f__put_fx_write(v2, ((tn_str *)&s_24), t_26);
}
S_fx_effect_Distances * t_27 = v1->f13;
v3 = t_27;
tn_str * t_28 = v1->f14;
static const struct { int32_t len; char d[1]; } s_29 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_28, ((tn_str *)&s_29)))) {
static const struct { int32_t len; char d[10]; } s_30 = { 9, { 115,116,97,116,105,99,83,100,102,0 } };
tn_str * t_31 = v1->f14;
f__word_fx_write(v2, ((tn_str *)&s_30), t_31);
} else {
int32_t t_32 = v3->f2;
if ((t_32 > 0)) {
S_fx_write_Out * t_33 = f__new_fx_write();
v4 = t_33;
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 111,114,105,103,105,110,0 } };
S_fx_effect_Triple t_35 = v3->f0;
tn_str * t_36 = f__three_fx_write(t_35);
f__put_fx_write(v4, ((tn_str *)&s_34), t_36);
static const struct { int32_t len; char d[8]; } s_37 = { 7, { 115,112,97,99,105,110,103,0 } };
float t_38 = v3->f1;
tn_str * t_39 = f__real_fx_write(t_38);
f__put_fx_write(v4, ((tn_str *)&s_37), t_39);
static const struct { int32_t len; char d[10]; } s_40 = { 9, { 100,105,109,101,110,115,105,111,110,0 } };
int32_t t_41 = v3->f2;
tn_str * t_42 = tn_str_int(t_41);
f__put_fx_write(v4, ((tn_str *)&s_40), t_42);
static const struct { int32_t len; char d[8]; } s_43 = { 7, { 115,97,109,112,108,101,115,0 } };
tn_arr * t_44 = v3->f3;
tn_arr *x_45 = t_44;
int64_t n_45 = x_45->len;
float *p_45 = x_45->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_45 = tn_arr_new(n_45, 8, 15619588276);
#else
tn_arr *t_45 = tn_arr_new(n_45, 4, 15619588276);
#endif
tn_str * *o_45 = t_45->p;
struct c_mesh_reduce_888 c_mesh_reduce_888 = { p_45, o_45 };
if (tn_par(w_mesh_reduce_794, &c_mesh_reduce_888, sizeof c_mesh_reduce_888, n_45, 1078, 0)) {
} else {
for (int64_t i_45 = 0; i_45 < n_45; i_45++) {
v5 = p_45[i_45];
tn_str * t_46 = f__real_fx_write(v5);
o_45[i_45] = t_46;
}
}
tn_str * t_47 = f__list_fx_write(t_45);
f__put_fx_write(v4, ((tn_str *)&s_43), t_47);
static const struct { int32_t len; char d[10]; } s_48 = { 9, { 115,116,97,116,105,99,83,100,102,0 } };
tn_str * t_49 = f__text_fx_write(v4);
f__put_fx_write(v2, ((tn_str *)&s_48), t_49);
}
}
static const struct { int32_t len; char d[7]; } s_50 = { 6, { 114,97,100,105,117,115,0 } };
float t_51 = v1->f9;
f__number_fx_write(v2, ((tn_str *)&s_50), t_51, (0.0f));
tn_arr * t_52 = v1->f8;
int32_t t_53 = t_52->len;
if ((t_53 > 0)) {
static const struct { int32_t len; char d[7]; } s_54 = { 6, { 112,108,97,110,101,115,0 } };
tn_arr * t_55 = v1->f8;
tn_arr *x_56 = t_55;
int64_t n_56 = x_56->len;
S_fx_effect_Plane *p_56 = x_56->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_56 = tn_arr_new(n_56, 8, 15619588280);
#else
tn_arr *t_56 = tn_arr_new(n_56, 4, 15619588280);
#endif
tn_str * *o_56 = t_56->p;
struct c_mesh_reduce_889 c_mesh_reduce_889 = { p_56, o_56 };
if (tn_par(w_mesh_reduce_795, &c_mesh_reduce_889, sizeof c_mesh_reduce_889, n_56, 7576, 0)) {
} else {
for (int64_t i_56 = 0; i_56 < n_56; i_56++) {
v6 = p_56[i_56];
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 123,34,112,111,105,110,116,34,58,0 } };
S_fx_effect_Triple t_58 = v6.f0;
tn_str * t_59 = f__three_fx_write(t_58);
static const struct { int32_t len; char d[11]; } s_60 = { 10, { 44,34,110,111,114,109,97,108,34,58,0 } };
S_fx_effect_Triple t_61 = v6.f1;
tn_str * t_62 = f__three_fx_write(t_61);
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 125,0 } };
tn_str * t_64 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_57), t_59, ((tn_str *)&s_60), t_62, ((tn_str *)&s_63) }, 5);
o_56[i_56] = t_64;
}
}
tn_str * t_65 = f__list_fx_write(t_56);
f__put_fx_write(v2, ((tn_str *)&s_54), t_65);
}
static const struct { int32_t len; char d[10]; } s_66 = { 9, { 99,111,108,108,105,115,105,111,110,0 } };
tn_str * t_67 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_66), t_67);
}
static tn_str * f__sub_emitter(S_fx_effect_SubEmitter * v0) {
S_fx_write_Out * v1;
tn_arr * v2;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[3]; } s_2 = { 2, { 111,110,0 } };
static const struct { int32_t len; char d[37]; } s_3 = { 36, { 98,105,114,116,104,32,100,101,97,116,104,32,99,111,108,108,105,115,105,111,110,32,116,114,105,103,103,101,114,32,109,97,110,117,97,108,0 } };
int32_t t_4 = v0->f0;
tn_str * t_5 = f_word_fx_effect(((tn_str *)&s_3), t_4);
f__word_fx_write(v1, ((tn_str *)&s_2), t_5);
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 101,102,102,101,99,116,0 } };
tn_str * t_7 = v0->f1;
f__word_fx_write(v1, ((tn_str *)&s_6), t_7);
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 99,104,97,110,99,101,0 } };
float t_9 = v0->f2;
f__number_fx_write(v1, ((tn_str *)&s_8), t_9, (1.0f));
uint8_t t_10 = v0->f4;
uint8_t t_11 = t_10;
if (!t_11) {
uint8_t t_12 = v0->f5;
t_11 = t_12;
}
uint8_t t_13 = t_11;
if (!t_13) {
uint8_t t_14 = v0->f6;
t_13 = t_14;
}
uint8_t t_15 = t_13;
if (!t_15) {
uint8_t t_16 = v0->f7;
t_15 = t_16;
}
if (t_15) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_17 = tn_arr_new(0, 8, 15619588290);
#else
tn_arr * t_17 = tn_arr_new(0, 4, 15619588290);
#endif
v2 = t_17;
uint8_t t_18 = v0->f3;
if (t_18) {
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 99,111,108,111,114,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_19);
}
uint8_t t_20 = v0->f4;
if (t_20) {
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 115,105,122,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_21);
}
uint8_t t_22 = v0->f5;
if (t_22) {
static const struct { int32_t len; char d[9]; } s_23 = { 8, { 114,111,116,97,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_23);
}
uint8_t t_24 = v0->f6;
if (t_24) {
static const struct { int32_t len; char d[9]; } s_25 = { 8, { 108,105,102,101,116,105,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_25);
}
uint8_t t_26 = v0->f7;
if (t_26) {
static const struct { int32_t len; char d[9]; } s_27 = { 8, { 100,117,114,97,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_27);
}
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 105,110,104,101,114,105,116,0 } };
f__names_fx_write(v1, ((tn_str *)&s_28), v2);
} else {
static const struct { int32_t len; char d[13]; } s_29 = { 12, { 105,110,104,101,114,105,116,67,111,108,111,114,0 } };
uint8_t t_30 = v0->f3;
f__flag_fx_write(v1, ((tn_str *)&s_29), t_30, 0);
}
tn_str * t_31 = f__text_fx_write(v1);
return t_31;
}
static void f__trail_fx_write(S_fx_write_Out * v0, S_fx_effect_Trail * v1) {
S_fx_write_Out * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
uint8_t t_3 = v1->f12;
if (t_3) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 109,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 114,105,98,98,111,110,0 } };
f__word_fx_write(v2, ((tn_str *)&s_4), ((tn_str *)&s_5));
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 114,105,98,98,111,110,115,0 } };
int32_t t_7 = v1->f13;
f__whole_fx_write(v2, ((tn_str *)&s_6), t_7, 1);
}
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,105,109,101,0 } };
float t_9 = v1->f1;
f__number_fx_write(v2, ((tn_str *)&s_8), t_9, (0.3f));
float t_10 = v1->f2;
if (((uint8_t)tn_lt_f32((0.0f), t_10))) {
static const struct { int32_t len; char d[13]; } s_11 = { 12, { 108,105,102,101,70,114,97,99,116,105,111,110,0 } };
float t_12 = v1->f2;
tn_str * t_13 = f__real_fx_write(t_12);
f__put_fx_write(v2, ((tn_str *)&s_11), t_13);
}
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 119,105,100,116,104,0 } };
tn_arr * t_15 = v1->f3;
tn_str * t_16 = f__keys_fx_write(t_15);
f__put_fx_write(v2, ((tn_str *)&s_14), t_16);
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 99,111,108,111,114,0 } };
tn_arr * t_18 = v1->f4;
tn_str * t_19 = f__colours_fx_write(t_18);
f__put_fx_write(v2, ((tn_str *)&s_17), t_19);
static const struct { int32_t len; char d[10]; } s_20 = { 9, { 108,105,102,101,67,111,108,111,114,0 } };
tn_arr * t_21 = v1->f5;
f__gradient_fx_write(v2, ((tn_str *)&s_20), t_21);
tn_str * t_22 = v1->f6;
static const struct { int32_t len; char d[13]; } s_23 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
if (((uint8_t)!tn_streq(t_22, ((tn_str *)&s_23)))) {
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_str * t_25 = v1->f6;
f__word_fx_write(v2, ((tn_str *)&s_24), t_25);
}
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 98,108,101,110,100,0 } };
static const struct { int32_t len; char d[54]; } s_27 = { 53, { 97,108,112,104,97,32,97,100,100,105,116,105,118,101,32,112,114,101,109,117,108,116,105,112,108,105,101,100,32,109,117,108,116,105,112,108,121,32,115,117,98,116,114,97,99,116,32,111,112,97,113,117,101,0 } };
int32_t t_28 = v1->f7;
tn_str * t_29 = f_word_fx_effect(((tn_str *)&s_27), t_28);
f__word_fx_write(v2, ((tn_str *)&s_26), t_29);
static const struct { int32_t len; char d[11]; } s_30 = { 10, { 98,108,101,110,100,83,112,97,99,101,0 } };
static const struct { int32_t len; char d[15]; } s_31 = { 14, { 108,105,110,101,97,114,32,100,105,115,112,108,97,121,0 } };
int32_t t_32 = v1->f8;
tn_str * t_33 = f_word_fx_effect(((tn_str *)&s_31), t_32);
f__word_fx_write(v2, ((tn_str *)&s_30), t_33);
static const struct { int32_t len; char d[13]; } s_34 = { 12, { 105,110,104,101,114,105,116,67,111,108,111,114,0 } };
uint8_t t_35 = v1->f9;
f__flag_fx_write(v2, ((tn_str *)&s_34), t_35, 1);
static const struct { int32_t len; char d[17]; } s_36 = { 16, { 115,105,122,101,65,102,102,101,99,116,115,87,105,100,116,104,0 } };
uint8_t t_37 = v1->f10;
f__flag_fx_write(v2, ((tn_str *)&s_36), t_37, 1);
static const struct { int32_t len; char d[20]; } s_38 = { 19, { 115,105,122,101,65,102,102,101,99,116,115,76,105,102,101,116,105,109,101,0 } };
uint8_t t_39 = v1->f11;
f__flag_fx_write(v2, ((tn_str *)&s_38), t_39, 0);
static const struct { int32_t len; char d[6]; } s_40 = { 5, { 114,97,116,105,111,0 } };
float t_41 = v1->f14;
f__number_fx_write(v2, ((tn_str *)&s_40), t_41, (1.0f));
static const struct { int32_t len; char d[12]; } s_42 = { 11, { 109,105,110,68,105,115,116,97,110,99,101,0 } };
float t_43 = v1->f15;
f__number_fx_write(v2, ((tn_str *)&s_42), t_43, (0.0f));
static const struct { int32_t len; char d[12]; } s_44 = { 11, { 116,101,120,116,117,114,101,77,111,100,101,0 } };
int32_t t_45 = v1->f16;
static const struct { int32_t len; char d[24]; } s_46 = { 23, { 115,116,114,101,116,99,104,32,116,105,108,101,32,100,105,115,116,114,105,98,117,116,101,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_44), t_45, 0, ((tn_str *)&s_46));
static const struct { int32_t len; char d[17]; } s_47 = { 16, { 100,105,101,87,105,116,104,80,97,114,116,105,99,108,101,115,0 } };
uint8_t t_48 = v1->f17;
f__flag_fx_write(v2, ((tn_str *)&s_47), t_48, 1);
static const struct { int32_t len; char d[11]; } s_49 = { 10, { 109,105,110,81,117,97,108,105,116,121,0 } };
int32_t t_50 = v1->f18;
static const struct { int32_t len; char d[20]; } s_51 = { 19, { 111,102,102,32,108,111,119,32,109,101,100,105,117,109,32,104,105,103,104,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_49), t_50, 2, ((tn_str *)&s_51));
static const struct { int32_t len; char d[6]; } s_52 = { 5, { 116,114,97,105,108,0 } };
tn_str * t_53 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_52), t_53);
}
static void f__light_fx_write(S_fx_write_Out * v0, S_fx_effect_Light * v1) {
S_fx_write_Out * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 99,111,108,111,114,0 } };
S_fx_effect_Paint t_4 = v1->f1;
tn_str * t_5 = f_colour_fx_write(t_4);
tn_str * t_6 = tn_slice(t_5, 0, (int64_t)7, 15619588332);
f__word_fx_write(v2, ((tn_str *)&s_3), t_6);
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 114,97,100,105,117,115,0 } };
float t_8 = v1->f2;
tn_str * t_9 = f__real_fx_write(t_8);
f__put_fx_write(v2, ((tn_str *)&s_7), t_9);
static const struct { int32_t len; char d[10]; } s_10 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
float t_11 = v1->f3;
tn_str * t_12 = f__real_fx_write(t_11);
f__put_fx_write(v2, ((tn_str *)&s_10), t_12);
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 114,97,116,105,111,0 } };
float t_14 = v1->f4;
f__number_fx_write(v2, ((tn_str *)&s_13), t_14, (1.0f));
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 109,97,120,0 } };
int32_t t_16 = v1->f5;
f__whole_fx_write(v2, ((tn_str *)&s_15), t_16, 8);
static const struct { int32_t len; char d[17]; } s_17 = { 16, { 117,115,101,80,97,114,116,105,99,108,101,67,111,108,111,114,0 } };
uint8_t t_18 = v1->f6;
f__flag_fx_write(v2, ((tn_str *)&s_17), t_18, 1);
static const struct { int32_t len; char d[18]; } s_19 = { 17, { 115,105,122,101,65,102,102,101,99,116,115,82,97,100,105,117,115,0 } };
uint8_t t_20 = v1->f7;
f__flag_fx_write(v2, ((tn_str *)&s_19), t_20, 0);
static const struct { int32_t len; char d[22]; } s_21 = { 21, { 97,108,112,104,97,65,102,102,101,99,116,115,73,110,116,101,110,115,105,116,121,0 } };
uint8_t t_22 = v1->f8;
f__flag_fx_write(v2, ((tn_str *)&s_21), t_22, 1);
static const struct { int32_t len; char d[15]; } s_23 = { 14, { 114,97,100,105,117,115,79,118,101,114,76,105,102,101,0 } };
tn_arr * t_24 = v1->f9;
f__curve_fx_write(v2, ((tn_str *)&s_23), t_24);
static const struct { int32_t len; char d[18]; } s_25 = { 17, { 105,110,116,101,110,115,105,116,121,79,118,101,114,76,105,102,101,0 } };
tn_arr * t_26 = v1->f10;
f__curve_fx_write(v2, ((tn_str *)&s_25), t_26);
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 108,105,103,104,116,0 } };
tn_str * t_28 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_27), t_28);
}
static void f__motion_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1) {
S_fx_effect_VelocityOverLife * v2;
S_fx_write_Out * v3;
S_fx_effect_Force * v4;
S_fx_write_Out * v5;
S_fx_effect_Limits * v6;
S_fx_write_Out * v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_effect_VelocityOverLife * t_1 = v1->f87;
v2 = t_1;
uint8_t t_2 = v2->f0;
if (t_2) {
S_fx_write_Out * t_3 = f__new_fx_write();
v3 = t_3;
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 120,0 } };
S_fx_effect_Range * t_5 = v2->f1;
f__amount_fx_write(v3, ((tn_str *)&s_4), t_5);
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 121,0 } };
S_fx_effect_Range * t_7 = v2->f2;
f__amount_fx_write(v3, ((tn_str *)&s_6), t_7);
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 122,0 } };
S_fx_effect_Range * t_9 = v2->f3;
f__amount_fx_write(v3, ((tn_str *)&s_8), t_9);
uint8_t t_10 = v2->f4;
if (t_10) {
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 119,111,114,108,100,0 } };
f__word_fx_write(v3, ((tn_str *)&s_11), ((tn_str *)&s_12));
}
static const struct { int32_t len; char d[9]; } s_13 = { 8, { 111,114,98,105,116,97,108,88,0 } };
S_fx_effect_Range * t_14 = v2->f5;
f__amount_fx_write(v3, ((tn_str *)&s_13), t_14);
static const struct { int32_t len; char d[9]; } s_15 = { 8, { 111,114,98,105,116,97,108,89,0 } };
S_fx_effect_Range * t_16 = v2->f6;
f__amount_fx_write(v3, ((tn_str *)&s_15), t_16);
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 111,114,98,105,116,97,108,90,0 } };
S_fx_effect_Range * t_18 = v2->f7;
f__amount_fx_write(v3, ((tn_str *)&s_17), t_18);
static const struct { int32_t len; char d[14]; } s_19 = { 13, { 111,114,98,105,116,97,108,79,102,102,115,101,116,0 } };
S_fx_effect_Triple t_20 = v2->f8;
f__place_fx_write(v3, ((tn_str *)&s_19), t_20);
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 114,97,100,105,97,108,0 } };
S_fx_effect_Range * t_22 = v2->f9;
f__amount_fx_write(v3, ((tn_str *)&s_21), t_22);
static const struct { int32_t len; char d[14]; } s_23 = { 13, { 115,112,101,101,100,77,111,100,105,102,105,101,114,0 } };
S_fx_effect_Range * t_24 = v2->f10;
f__between_fx_write(v3, ((tn_str *)&s_23), t_24, (1.0f), (1.0f));
static const struct { int32_t len; char d[17]; } s_25 = { 16, { 118,101,108,111,99,105,116,121,79,118,101,114,76,105,102,101,0 } };
tn_str * t_26 = f__text_fx_write(v3);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_25), t_26);
}
S_fx_effect_Force * t_27 = v1->f88;
v4 = t_27;
uint8_t t_28 = v4->f0;
if (t_28) {
S_fx_write_Out * t_29 = f__new_fx_write();
v5 = t_29;
static const struct { int32_t len; char d[2]; } s_30 = { 1, { 120,0 } };
S_fx_effect_Range * t_31 = v4->f1;
f__amount_fx_write(v5, ((tn_str *)&s_30), t_31);
static const struct { int32_t len; char d[2]; } s_32 = { 1, { 121,0 } };
S_fx_effect_Range * t_33 = v4->f2;
f__amount_fx_write(v5, ((tn_str *)&s_32), t_33);
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 122,0 } };
S_fx_effect_Range * t_35 = v4->f3;
f__amount_fx_write(v5, ((tn_str *)&s_34), t_35);
uint8_t t_36 = v4->f4;
if ((!t_36)) {
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_38 = { 5, { 108,111,99,97,108,0 } };
f__word_fx_write(v5, ((tn_str *)&s_37), ((tn_str *)&s_38));
}
static const struct { int32_t len; char d[10]; } s_39 = { 9, { 114,97,110,100,111,109,105,122,101,0 } };
uint8_t t_40 = v4->f5;
f__flag_fx_write(v5, ((tn_str *)&s_39), t_40, 0);
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 102,111,114,99,101,0 } };
tn_str * t_42 = f__text_fx_write(v5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_41), t_42);
}
S_fx_effect_Limits * t_43 = v1->f89;
v6 = t_43;
uint8_t t_44 = v6->f0;
if (t_44) {
S_fx_write_Out * t_45 = f__new_fx_write();
v7 = t_45;
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 120,0 } };
S_fx_effect_Range * t_47 = v6->f1;
tn_str * t_48 = f__range_fx_write(t_47);
f__put_fx_write(v7, ((tn_str *)&s_46), t_48);
static const struct { int32_t len; char d[2]; } s_49 = { 1, { 121,0 } };
S_fx_effect_Range * t_50 = v6->f2;
tn_str * t_51 = f__range_fx_write(t_50);
f__put_fx_write(v7, ((tn_str *)&s_49), t_51);
static const struct { int32_t len; char d[2]; } s_52 = { 1, { 122,0 } };
S_fx_effect_Range * t_53 = v6->f3;
tn_str * t_54 = f__range_fx_write(t_53);
f__put_fx_write(v7, ((tn_str *)&s_52), t_54);
uint8_t t_55 = v6->f4;
if (t_55) {
static const struct { int32_t len; char d[6]; } s_56 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 119,111,114,108,100,0 } };
f__word_fx_write(v7, ((tn_str *)&s_56), ((tn_str *)&s_57));
}
static const struct { int32_t len; char d[15]; } s_58 = { 14, { 115,112,101,101,100,76,105,109,105,116,65,120,101,115,0 } };
tn_str * t_59 = f__text_fx_write(v7);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_58), t_59);
}
static const struct { int32_t len; char d[12]; } s_60 = { 11, { 108,105,109,105,116,68,97,109,112,101,110,0 } };
float t_61 = v1->f90;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_60), t_61, (1.0f));
static const struct { int32_t len; char d[11]; } s_62 = { 10, { 100,114,97,103,66,121,83,105,122,101,0 } };
uint8_t t_63 = v1->f91;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_62), t_63, 0);
static const struct { int32_t len; char d[12]; } s_64 = { 11, { 100,114,97,103,66,121,83,112,101,101,100,0 } };
uint8_t t_65 = v1->f92;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_64), t_65, 0);
S_fx_effect_Inherit * t_66 = v1->f93;
uint8_t t_67 = t_66->f0;
if (t_67) {
static const struct { int32_t len; char d[16]; } s_68 = { 15, { 105,110,104,101,114,105,116,86,101,108,111,99,105,116,121,0 } };
static const struct { int32_t len; char d[10]; } s_69 = { 9, { 123,34,109,111,100,101,34,58,34,0 } };
static const struct { int32_t len; char d[16]; } s_70 = { 15, { 105,110,105,116,105,97,108,32,99,117,114,114,101,110,116,0 } };
S_fx_effect_Inherit * t_71 = v1->f93;
uint8_t t_72 = t_71->f1;
tn_str * t_73 = f_word_fx_effect(((tn_str *)&s_70), ((int32_t)(t_72)));
static const struct { int32_t len; char d[12]; } s_74 = { 11, { 34,44,34,97,109,111,117,110,116,34,58,0 } };
S_fx_effect_Inherit * t_75 = v1->f93;
S_fx_effect_Range * t_76 = t_75->f2;
tn_str * t_77 = f__range_fx_write(t_76);
static const struct { int32_t len; char d[2]; } s_78 = { 1, { 125,0 } };
tn_str * t_79 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_69), t_73, ((tn_str *)&s_74), t_77, ((tn_str *)&s_78) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_68), t_79);
}
static const struct { int32_t len; char d[12]; } s_80 = { 11, { 108,105,102,101,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[7]; } s_81 = { 6, { 102,97,99,116,111,114,0 } };
S_fx_effect_BySpeed * t_82 = v1->f94;
tn_ks = ks; tn_ksd = 0;
f__by_speed_fx_write(v0, ((tn_str *)&s_80), ((tn_str *)&s_81), t_82);
static const struct { int32_t len; char d[15]; } s_83 = { 14, { 101,120,116,101,114,110,97,108,70,111,114,99,101,115,0 } };
float t_84 = v1->f95;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_83), t_84, (0.0f));
}
static void f__trigger_fx_write(S_fx_write_Out * v0, S_fx_effect_Trigger * v1) {
S_fx_write_Out * v2;
S_fx_effect_Sphere * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 118,111,108,117,109,101,115,0 } };
tn_arr * t_4 = v1->f1;
tn_arr *x_5 = t_4;
int64_t n_5 = x_5->len;
S_fx_effect_Sphere * *p_5 = x_5->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_5 = tn_arr_new(n_5, 8, 15619588391);
#else
tn_arr *t_5 = tn_arr_new(n_5, 4, 15619588391);
#endif
tn_str * *o_5 = t_5->p;
struct c_mesh_reduce_890 c_mesh_reduce_890 = { p_5, o_5 };
if (tn_par(w_mesh_reduce_796, &c_mesh_reduce_890, sizeof c_mesh_reduce_890, n_5, 5026, 0)) {
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v3 = p_5[i_5];
static const struct { int32_t len; char d[11]; } s_6 = { 10, { 123,34,99,101,110,116,101,114,34,58,0 } };
S_fx_effect_Triple t_7 = v3->f0;
tn_str * t_8 = f__three_fx_write(t_7);
static const struct { int32_t len; char d[11]; } s_9 = { 10, { 44,34,114,97,100,105,117,115,34,58,0 } };
float t_10 = v3->f1;
tn_str * t_11 = f__real_fx_write(t_10);
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 125,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), t_8, ((tn_str *)&s_9), t_11, ((tn_str *)&s_12) }, 5);
o_5[i_5] = t_13;
}
}
tn_str * t_14 = f__list_fx_write(t_5);
f__put_fx_write(v2, ((tn_str *)&s_3), t_14);
static const struct { int32_t len; char d[7]; } s_15 = { 6, { 105,110,115,105,100,101,0 } };
int32_t t_16 = v1->f2;
static const struct { int32_t len; char d[21]; } s_17 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_15), t_16, 0, ((tn_str *)&s_17));
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 111,117,116,115,105,100,101,0 } };
int32_t t_19 = v1->f3;
static const struct { int32_t len; char d[21]; } s_20 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_18), t_19, 0, ((tn_str *)&s_20));
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 101,110,116,101,114,0 } };
int32_t t_22 = v1->f4;
static const struct { int32_t len; char d[21]; } s_23 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_21), t_22, 0, ((tn_str *)&s_23));
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 101,120,105,116,0 } };
int32_t t_25 = v1->f5;
static const struct { int32_t len; char d[21]; } s_26 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_24), t_25, 0, ((tn_str *)&s_26));
static const struct { int32_t len; char d[7]; } s_27 = { 6, { 114,97,100,105,117,115,0 } };
float t_28 = v1->f6;
f__number_fx_write(v2, ((tn_str *)&s_27), t_28, (0.0f));
static const struct { int32_t len; char d[8]; } s_29 = { 7, { 116,114,105,103,103,101,114,0 } };
tn_str * t_30 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_29), t_30);
}
static void f__modules_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1) {
S_fx_effect_SubEmitter * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 97,115,112,101,99,116,0 } };
S_fx_effect_Range * t_2 = v1->f31;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_1), t_2, (1.0f), (1.0f));
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 111,102,102,115,101,116,0 } };
S_fx_effect_Triple t_4 = v1->f32;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_3), t_4);
tn_arr * t_5 = v1->f33;
tn_ks = ks; tn_ksd = 0;
f__bursts_fx_write(v0, t_5);
tn_ks = ks; tn_ksd = 0;
f__start_colour_fx_write(v0, v1);
uint8_t t_6 = v1->f38;
if (t_6) {
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 108,111,99,97,108,0 } };
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_7), ((tn_str *)&s_8));
}
static const struct { int32_t len; char d[13]; } s_9 = { 12, { 109,97,120,80,97,114,116,105,99,108,101,115,0 } };
int32_t t_10 = v1->f39;
tn_ks = ks; tn_ksd = 0;
f__whole_fx_write(v0, ((tn_str *)&s_9), t_10, 0);
static const struct { int32_t len; char d[9]; } s_11 = { 8, { 118,101,108,111,99,105,116,121,0 } };
S_fx_effect_Triple t_12 = v1->f40;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_11), t_12);
static const struct { int32_t len; char d[11]; } s_13 = { 10, { 115,112,101,101,100,76,105,109,105,116,0 } };
S_fx_effect_Range * t_14 = v1->f41;
tn_ks = ks; tn_ksd = 0;
f__amount_fx_write(v0, ((tn_str *)&s_13), t_14);
tn_arr * t_15 = v1->f44;
int32_t t_16 = t_15->len;
if ((t_16 > 0)) {
static const struct { int32_t len; char d[13]; } s_17 = { 12, { 99,111,108,111,114,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_18 = { 9, { 123,34,115,112,101,101,100,34,58,0 } };
S_fx_effect_Range * t_19 = v1->f42;
tn_str * t_20 = f__range_fx_write(t_19);
static const struct { int32_t len; char d[10]; } s_21 = { 9, { 44,34,99,111,108,111,114,34,58,0 } };
tn_arr * t_22 = v1->f44;
tn_str * t_23 = f__colours_fx_write(t_22);
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 125,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), t_20, ((tn_str *)&s_21), t_23, ((tn_str *)&s_24) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_17), t_25);
}
tn_arr * t_26 = v1->f45;
int32_t t_27 = t_26->len;
if ((t_27 > 0)) {
static const struct { int32_t len; char d[12]; } s_28 = { 11, { 115,105,122,101,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_29 = { 9, { 123,34,115,112,101,101,100,34,58,0 } };
S_fx_effect_Range * t_30 = v1->f43;
tn_str * t_31 = f__range_fx_write(t_30);
static const struct { int32_t len; char d[9]; } s_32 = { 8, { 44,34,115,105,122,101,34,58,0 } };
tn_arr * t_33 = v1->f45;
tn_str * t_34 = f__keys_fx_write(t_33);
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 125,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_29), t_31, ((tn_str *)&s_32), t_34, ((tn_str *)&s_35) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_28), t_36);
}
S_fx_effect_Noise * t_37 = v1->f46;
tn_ks = ks; tn_ksd = 0;
f__noise_fx_write(v0, t_37);
static const struct { int32_t len; char d[7]; } s_38 = { 6, { 99,121,99,108,101,115,0 } };
float t_39 = v1->f47;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_38), t_39, (1.0f));
static const struct { int32_t len; char d[11]; } s_40 = { 10, { 115,116,97,114,116,70,114,97,109,101,0 } };
S_fx_effect_Range * t_41 = v1->f48;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_40), t_41, (0.0f), (0.0f));
static const struct { int32_t len; char d[4]; } s_42 = { 3, { 97,114,99,0 } };
float t_43 = v1->f49;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_42), t_43, (360.0f));
static const struct { int32_t len; char d[10]; } s_44 = { 9, { 116,104,105,99,107,110,101,115,115,0 } };
float t_45 = v1->f50;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_44), t_45, (1.0f));
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 114,97,100,105,97,108,0 } };
float t_47 = v1->f51;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_46), t_47, (0.0f));
static const struct { int32_t len; char d[7]; } s_48 = { 6, { 104,105,100,100,101,110,0 } };
uint8_t t_49 = v1->f52;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_48), t_49, 0);
int32_t t_50 = v1->f23;
uint8_t t_51 = (t_50 == 6);
if (!t_51) {
float t_52 = v1->f53.f0;
t_51 = (t_52 != (1.0f));
}
uint8_t t_53 = t_51;
if (!t_53) {
float t_54 = v1->f53.f1;
t_53 = (t_54 != (1.0f));
}
uint8_t t_55 = t_53;
if (!t_55) {
float t_56 = v1->f53.f2;
t_55 = (t_56 != (1.0f));
}
if (t_55) {
static const struct { int32_t len; char d[4]; } s_57 = { 3, { 98,111,120,0 } };
S_fx_effect_Triple t_58 = v1->f53;
tn_str * t_59 = f__three_fx_write(t_58);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_57), t_59);
}
S_fx_effect_Collision * t_60 = v1->f54;
tn_ks = ks; tn_ksd = 0;
f__collision_fx_write(v0, t_60);
tn_arr * t_61 = v1->f55;
int32_t t_62 = t_61->len;
if ((t_62 > 0)) {
static const struct { int32_t len; char d[12]; } s_63 = { 11, { 115,117,98,69,109,105,116,116,101,114,115,0 } };
tn_arr * t_64 = v1->f55;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_65 = tn_arr_new(t_64->len, 8, 15619588420);
#else
tn_arr *t_65 = tn_arr_new(t_64->len, 4, 15619588420);
#endif
t_65->len = 0;
for (int64_t i_65 = 0; i_65 < t_64->len; i_65++) {
v2 = ((S_fx_effect_SubEmitter * *)t_64->p)[i_65];
tn_str * t_66 = f__sub_emitter(v2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 8);
#else
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 4);
#endif
((tn_str * *)t_65->p)[t_65->len++] = t_66;

}
tn_str * t_67 = f__list_fx_write(t_65);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_63), t_67);
}
S_fx_effect_Trail * t_68 = v1->f56;
tn_ks = ks; tn_ksd = 0;
f__trail_fx_write(v0, t_68);
S_fx_effect_Light * t_69 = v1->f57;
tn_ks = ks; tn_ksd = 0;
f__light_fx_write(v0, t_69);
static const struct { int32_t len; char d[8]; } s_70 = { 7, { 112,114,101,119,97,114,109,0 } };
uint8_t t_71 = v1->f58;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_70), t_71, 0);
int32_t t_72 = v1->f23;
uint8_t t_73 = (t_72 == 8);
if (!t_73) {
float t_74 = v1->f59;
t_73 = (t_74 != (0.2f));
}
if (t_73) {
static const struct { int32_t len; char d[12]; } s_75 = { 11, { 100,111,110,117,116,82,97,100,105,117,115,0 } };
float t_76 = v1->f59;
tn_str * t_77 = f__real_fx_write(t_76);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_75), t_77);
}
static const struct { int32_t len; char d[7]; } s_78 = { 6, { 108,101,110,103,116,104,0 } };
float t_79 = v1->f60;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_78), t_79, (0.0f));
static const struct { int32_t len; char d[9]; } s_80 = { 8, { 101,109,105,116,70,114,111,109,0 } };
int32_t t_81 = v1->f61;
static const struct { int32_t len; char d[34]; } s_82 = { 33, { 118,111,108,117,109,101,32,115,104,101,108,108,32,101,100,103,101,32,118,101,114,116,101,120,32,116,114,105,97,110,103,108,101,0 } };
tn_ks = ks; tn_ksd = 0;
f__choice_fx_write(v0, ((tn_str *)&s_80), t_81, 0, ((tn_str *)&s_82));
tn_str * t_83 = v1->f62;
static const struct { int32_t len; char d[1]; } s_84 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_83, ((tn_str *)&s_84)))) {
static const struct { int32_t len; char d[5]; } s_85 = { 4, { 109,101,115,104,0 } };
tn_str * t_86 = v1->f62;
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_85), t_86);
}
static const struct { int32_t len; char d[14]; } s_87 = { 13, { 115,104,97,112,101,82,111,116,97,116,105,111,110,0 } };
S_fx_effect_Triple t_88 = v1->f63;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_87), t_88);
static const struct { int32_t len; char d[16]; } s_89 = { 15, { 114,97,110,100,111,109,68,105,114,101,99,116,105,111,110,0 } };
float t_90 = v1->f64;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_89), t_90, (0.0f));
static const struct { int32_t len; char d[19]; } s_91 = { 18, { 115,112,104,101,114,105,99,97,108,68,105,114,101,99,116,105,111,110,0 } };
float t_92 = v1->f65;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_91), t_92, (0.0f));
static const struct { int32_t len; char d[15]; } s_93 = { 14, { 114,97,110,100,111,109,80,111,115,105,116,105,111,110,0 } };
float t_94 = v1->f66;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_93), t_94, (0.0f));
static const struct { int32_t len; char d[17]; } s_95 = { 16, { 97,108,105,103,110,84,111,68,105,114,101,99,116,105,111,110,0 } };
uint8_t t_96 = v1->f67;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_95), t_96, 0);
static const struct { int32_t len; char d[13]; } s_97 = { 12, { 102,108,105,112,82,111,116,97,116,105,111,110,0 } };
float t_98 = v1->f68;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_97), t_98, (0.0f));
int32_t t_99 = v1->f69;
if ((t_99 != 0)) {
static const struct { int32_t len; char d[8]; } s_100 = { 7, { 97,114,99,77,111,100,101,0 } };
static const struct { int32_t len; char d[28]; } s_101 = { 27, { 114,97,110,100,111,109,32,108,111,111,112,32,112,105,110,103,112,111,110,103,32,115,112,114,101,97,100,0 } };
int32_t t_102 = v1->f69;
tn_str * t_103 = f_word_fx_effect(((tn_str *)&s_101), t_102);
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_100), t_103);
static const struct { int32_t len; char d[9]; } s_104 = { 8, { 97,114,99,83,112,101,101,100,0 } };
float t_105 = v1->f70;
tn_str * t_106 = f__real_fx_write(t_105);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_104), t_106);
static const struct { int32_t len; char d[10]; } s_107 = { 9, { 97,114,99,83,112,114,101,97,100,0 } };
float t_108 = v1->f71;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_107), t_108, (0.0f));
}
uint8_t t_109 = v1->f72;
if (t_109) {
static const struct { int32_t len; char d[6]; } s_110 = { 5, { 115,105,122,101,89,0 } };
S_fx_effect_Range * t_111 = v1->f73;
tn_str * t_112 = f__range_fx_write(t_111);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_110), t_112);
static const struct { int32_t len; char d[6]; } s_113 = { 5, { 115,105,122,101,90,0 } };
S_fx_effect_Range * t_114 = v1->f74;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_113), t_114, (1.0f), (1.0f));
}
uint8_t t_115 = v1->f75;
if (t_115) {
static const struct { int32_t len; char d[11]; } s_116 = { 10, { 114,111,116,97,116,105,111,110,51,68,0 } };
static const struct { int32_t len; char d[6]; } s_117 = { 5, { 123,34,120,34,58,0 } };
S_fx_effect_Range * t_118 = v1->f76;
tn_str * t_119 = f__range_fx_write(t_118);
static const struct { int32_t len; char d[6]; } s_120 = { 5, { 44,34,121,34,58,0 } };
S_fx_effect_Range * t_121 = v1->f77;
tn_str * t_122 = f__range_fx_write(t_121);
static const struct { int32_t len; char d[2]; } s_123 = { 1, { 125,0 } };
tn_str * t_124 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_117), t_119, ((tn_str *)&s_120), t_122, ((tn_str *)&s_123) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_116), t_124);
}
static const struct { int32_t len; char d[13]; } s_125 = { 12, { 103,114,97,118,105,116,121,83,99,97,108,101,0 } };
S_fx_effect_Range * t_126 = v1->f78;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_125), t_126, (1.0f), (1.0f));
static const struct { int32_t len; char d[9]; } s_127 = { 8, { 99,111,108,111,114,77,105,110,0 } };
tn_arr * t_128 = v1->f79;
tn_ks = ks; tn_ksd = 0;
f__gradient_fx_write(v0, ((tn_str *)&s_127), t_128);
static const struct { int32_t len; char d[16]; } s_129 = { 15, { 115,105,122,101,79,118,101,114,76,105,102,101,77,105,110,0 } };
tn_arr * t_130 = v1->f80;
tn_ks = ks; tn_ksd = 0;
f__curve_fx_write(v0, ((tn_str *)&s_129), t_130);
static const struct { int32_t len; char d[14]; } s_131 = { 13, { 115,105,122,101,79,118,101,114,76,105,102,101,89,0 } };
tn_arr * t_132 = v1->f81;
tn_ks = ks; tn_ksd = 0;
f__curve_fx_write(v0, ((tn_str *)&s_131), t_132);
static const struct { int32_t len; char d[14]; } s_133 = { 13, { 115,105,122,101,79,118,101,114,76,105,102,101,90,0 } };
tn_arr * t_134 = v1->f82;
tn_ks = ks; tn_ksd = 0;
f__curve_fx_write(v0, ((tn_str *)&s_133), t_134);
uint8_t t_135 = v1->f83;
if (t_135) {
static const struct { int32_t len; char d[7]; } s_136 = { 6, { 115,112,105,110,51,68,0 } };
static const struct { int32_t len; char d[6]; } s_137 = { 5, { 123,34,120,34,58,0 } };
S_fx_effect_Range * t_138 = v1->f84;
tn_str * t_139 = f__range_fx_write(t_138);
static const struct { int32_t len; char d[6]; } s_140 = { 5, { 44,34,121,34,58,0 } };
S_fx_effect_Range * t_141 = v1->f85;
tn_str * t_142 = f__range_fx_write(t_141);
static const struct { int32_t len; char d[2]; } s_143 = { 1, { 125,0 } };
tn_str * t_144 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_137), t_139, ((tn_str *)&s_140), t_142, ((tn_str *)&s_143) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_136), t_144);
}
static const struct { int32_t len; char d[12]; } s_145 = { 11, { 115,112,105,110,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[5]; } s_146 = { 4, { 115,112,105,110,0 } };
S_fx_effect_BySpeed * t_147 = v1->f86;
tn_ks = ks; tn_ksd = 0;
f__by_speed_fx_write(v0, ((tn_str *)&s_145), ((tn_str *)&s_146), t_147);
tn_ks = ks; tn_ksd = 0;
f__motion_fx_write(v0, v1);
int32_t t_148 = v1->f96;
if ((t_148 == (-2))) {
static const struct { int32_t len; char d[4]; } s_149 = { 3, { 114,111,119,0 } };
static const struct { int32_t len; char d[7]; } s_150 = { 6, { 114,97,110,100,111,109,0 } };
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_149), ((tn_str *)&s_150));
} else {
int32_t t_151 = v1->f96;
if ((t_151 >= 0)) {
static const struct { int32_t len; char d[4]; } s_152 = { 3, { 114,111,119,0 } };
int32_t t_153 = v1->f96;
tn_str * t_154 = tn_str_int(t_153);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_152), t_154);
}
}
static const struct { int32_t len; char d[14]; } s_155 = { 13, { 102,114,97,109,101,79,118,101,114,84,105,109,101,0 } };
S_fx_effect_Range * t_156 = v1->f97;
tn_ks = ks; tn_ksd = 0;
f__amount_fx_write(v0, ((tn_str *)&s_155), t_156);
S_fx_effect_Range * t_157 = v1->f98;
float t_158 = t_157->f1;
if (((uint8_t)tn_lt_f32((0.0f), t_158))) {
static const struct { int32_t len; char d[14]; } s_159 = { 13, { 102,114,97,109,101,115,66,121,83,112,101,101,100,0 } };
S_fx_effect_Range * t_160 = v1->f98;
tn_str * t_161 = f__range_fx_write(t_160);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_159), t_161);
}
float t_162 = v1->f99;
uint8_t t_163 = (t_162 != (0.0f));
if (!t_163) {
float t_164 = v1->f100;
t_163 = (t_164 != (0.0f));
}
if (t_163) {
static const struct { int32_t len; char d[5]; } s_165 = { 4, { 102,108,105,112,0 } };
float t_166 = v1->f99;
tn_str * t_167 = f__real_fx_write(t_166);
float t_168 = v1->f100;
tn_str * t_169 = f__real_fx_write(t_168);
tn_str * t_170 = f__pair_fx_write(t_167, t_169);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_165), t_170);
}
static const struct { int32_t len; char d[8]; } s_171 = { 7, { 115,112,114,105,116,101,115,0 } };
tn_arr * t_172 = v1->f101;
tn_ks = ks; tn_ksd = 0;
f__names_fx_write(v0, ((tn_str *)&s_171), t_172);
static const struct { int32_t len; char d[6]; } s_173 = { 5, { 112,105,118,111,116,0 } };
S_fx_effect_Triple t_174 = v1->f102;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_173), t_174);
static const struct { int32_t len; char d[14]; } s_175 = { 13, { 99,97,109,101,114,97,83,116,114,101,116,99,104,0 } };
float t_176 = v1->f103;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_175), t_176, (0.0f));
static const struct { int32_t len; char d[5]; } s_177 = { 4, { 115,111,114,116,0 } };
int32_t t_178 = v1->f104;
static const struct { int32_t len; char d[35]; } s_179 = { 34, { 97,117,116,111,32,110,111,110,101,32,100,105,115,116,97,110,99,101,32,111,108,100,101,115,116,32,121,111,117,110,103,101,115,116,0 } };
tn_ks = ks; tn_ksd = 0;
f__choice_fx_write(v0, ((tn_str *)&s_177), t_178, 0, ((tn_str *)&s_179));
static const struct { int32_t len; char d[10]; } s_180 = { 9, { 115,111,114,116,79,114,100,101,114,0 } };
int32_t t_181 = v1->f105;
tn_ks = ks; tn_ksd = 0;
f__whole_fx_write(v0, ((tn_str *)&s_180), t_181, 0);
static const struct { int32_t len; char d[14]; } s_182 = { 13, { 109,105,110,83,99,114,101,101,110,83,105,122,101,0 } };
float t_183 = v1->f106;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_182), t_183, (0.0f));
static const struct { int32_t len; char d[14]; } s_184 = { 13, { 109,97,120,83,99,114,101,101,110,83,105,122,101,0 } };
float t_185 = v1->f107;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_184), t_185, (0.0f));
static const struct { int32_t len; char d[7]; } s_186 = { 6, { 109,101,115,104,101,115,0 } };
tn_arr * t_187 = v1->f108;
tn_ks = ks; tn_ksd = 0;
f__names_fx_write(v0, ((tn_str *)&s_186), t_187);
static const struct { int32_t len; char d[11]; } s_188 = { 10, { 114,105,110,103,66,117,102,102,101,114,0 } };
uint8_t t_189 = v1->f109;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_188), t_189, 0);
S_fx_effect_Trigger * t_190 = v1->f110;
tn_ks = ks; tn_ksd = 0;
f__trigger_fx_write(v0, t_190);
}
static tn_str * f__emitter_fx_write(S_fx_effect_Emitter * v0) {
S_fx_write_Out * v1;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
tn_str * t_2 = v0->f3;
static const struct { int32_t len; char d[13]; } s_3 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
if (((uint8_t)!tn_streq(t_2, ((tn_str *)&s_3)))) {
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_str * t_5 = v0->f3;
f__word_fx_write(v1, ((tn_str *)&s_4), t_5);
}
int32_t t_6 = v0->f4;
uint8_t t_7 = (t_6 != 1);
if (!t_7) {
int32_t t_8 = v0->f5;
t_7 = (t_8 != 1);
}
if (t_7) {
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 102,114,97,109,101,115,0 } };
int32_t t_10 = v0->f4;
tn_str * t_11 = tn_str_int(t_10);
int32_t t_12 = v0->f5;
tn_str * t_13 = tn_str_int(t_12);
tn_str * t_14 = f__pair_fx_write(t_11, t_13);
f__put_fx_write(v1, ((tn_str *)&s_9), t_14);
}
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 102,112,115,0 } };
float t_16 = v0->f6;
f__number_fx_write(v1, ((tn_str *)&s_15), t_16, (0.0f));
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 98,108,101,110,100,0 } };
static const struct { int32_t len; char d[54]; } s_18 = { 53, { 97,108,112,104,97,32,97,100,100,105,116,105,118,101,32,112,114,101,109,117,108,116,105,112,108,105,101,100,32,109,117,108,116,105,112,108,121,32,115,117,98,116,114,97,99,116,32,111,112,97,113,117,101,0 } };
int32_t t_19 = v0->f7;
tn_str * t_20 = f_word_fx_effect(((tn_str *)&s_18), t_19);
f__word_fx_write(v1, ((tn_str *)&s_17), t_20);
static const struct { int32_t len; char d[11]; } s_21 = { 10, { 98,108,101,110,100,83,112,97,99,101,0 } };
int32_t t_22 = v0->f8;
static const struct { int32_t len; char d[15]; } s_23 = { 14, { 108,105,110,101,97,114,32,100,105,115,112,108,97,121,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_21), t_22, 0, ((tn_str *)&s_23));
static const struct { int32_t len; char d[6]; } s_24 = { 5, { 97,108,105,103,110,0 } };
int32_t t_25 = v0->f9;
static const struct { int32_t len; char d[43]; } s_26 = { 42, { 99,97,109,101,114,97,32,118,101,108,111,99,105,116,121,32,103,114,111,117,110,100,32,117,112,114,105,103,104,116,32,119,111,114,108,100,32,108,111,99,97,108,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_24), t_25, 0, ((tn_str *)&s_26));
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 98,117,114,115,116,0 } };
int32_t t_28 = v0->f10;
f__whole_fx_write(v1, ((tn_str *)&s_27), t_28, 0);
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 114,97,116,101,0 } };
S_fx_effect_Range * t_30 = v0->f11;
f__amount_fx_write(v1, ((tn_str *)&s_29), t_30);
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 112,101,114,77,101,116,101,114,0 } };
S_fx_effect_Range * t_32 = v0->f12;
f__amount_fx_write(v1, ((tn_str *)&s_31), t_32);
static const struct { int32_t len; char d[6]; } s_33 = { 5, { 100,101,108,97,121,0 } };
S_fx_effect_Range * t_34 = v0->f13;
f__amount_fx_write(v1, ((tn_str *)&s_33), t_34);
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 100,117,114,97,116,105,111,110,0 } };
float t_36 = v0->f14;
f__number_fx_write(v1, ((tn_str *)&s_35), t_36, (0.0f));
static const struct { int32_t len; char d[5]; } s_37 = { 4, { 108,111,111,112,0 } };
uint8_t t_38 = v0->f15;
f__flag_fx_write(v1, ((tn_str *)&s_37), t_38, 0);
static const struct { int32_t len; char d[5]; } s_39 = { 4, { 108,105,102,101,0 } };
S_fx_effect_Range * t_40 = v0->f16;
tn_str * t_41 = f__range_fx_write(t_40);
f__put_fx_write(v1, ((tn_str *)&s_39), t_41);
static const struct { int32_t len; char d[6]; } s_42 = { 5, { 115,112,101,101,100,0 } };
S_fx_effect_Range * t_43 = v0->f17;
tn_str * t_44 = f__range_fx_write(t_43);
f__put_fx_write(v1, ((tn_str *)&s_42), t_44);
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 115,105,122,101,0 } };
S_fx_effect_Range * t_46 = v0->f18;
tn_str * t_47 = f__range_fx_write(t_46);
f__put_fx_write(v1, ((tn_str *)&s_45), t_47);
static const struct { int32_t len; char d[9]; } s_48 = { 8, { 114,111,116,97,116,105,111,110,0 } };
S_fx_effect_Range * t_49 = v0->f19;
f__between_fx_write(v1, ((tn_str *)&s_48), t_49, (0.0f), (0.0f));
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 115,112,105,110,0 } };
S_fx_effect_Range * t_51 = v0->f20;
f__between_fx_write(v1, ((tn_str *)&s_50), t_51, (0.0f), (0.0f));
float t_52 = v0->f21.f0;
uint8_t t_53 = (t_52 != (0.0f));
if (!t_53) {
float t_54 = v0->f21.f1;
t_53 = (t_54 != (1.0f));
}
uint8_t t_55 = t_53;
if (!t_55) {
float t_56 = v0->f21.f2;
t_55 = (t_56 != (0.0f));
}
if (t_55) {
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 100,105,114,101,99,116,105,111,110,0 } };
S_fx_effect_Triple t_58 = v0->f21;
tn_str * t_59 = f__three_fx_write(t_58);
f__put_fx_write(v1, ((tn_str *)&s_57), t_59);
}
static const struct { int32_t len; char d[7]; } s_60 = { 6, { 115,112,114,101,97,100,0 } };
float t_61 = v0->f22;
f__number_fx_write(v1, ((tn_str *)&s_60), t_61, (180.0f));
static const struct { int32_t len; char d[6]; } s_62 = { 5, { 115,104,97,112,101,0 } };
int32_t t_63 = v0->f23;
static const struct { int32_t len; char d[59]; } s_64 = { 58, { 112,111,105,110,116,32,115,112,104,101,114,101,32,100,105,115,99,32,114,105,110,103,32,104,101,109,105,115,112,104,101,114,101,32,99,111,110,101,32,98,111,120,32,108,105,110,101,32,100,111,110,117,116,32,109,101,115,104,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_62), t_63, 0, ((tn_str *)&s_64));
static const struct { int32_t len; char d[7]; } s_65 = { 6, { 114,97,100,105,117,115,0 } };
float t_66 = v0->f24;
f__number_fx_write(v1, ((tn_str *)&s_65), t_66, (0.0f));
static const struct { int32_t len; char d[8]; } s_67 = { 7, { 103,114,97,118,105,116,121,0 } };
S_fx_effect_Triple t_68 = v0->f25;
f__place_fx_write(v1, ((tn_str *)&s_67), t_68);
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 100,114,97,103,0 } };
S_fx_effect_Range * t_70 = v0->f26;
f__amount_fx_write(v1, ((tn_str *)&s_69), t_70);
static const struct { int32_t len; char d[8]; } s_71 = { 7, { 115,116,114,101,116,99,104,0 } };
float t_72 = v0->f27;
f__number_fx_write(v1, ((tn_str *)&s_71), t_72, (0.0f));
static const struct { int32_t len; char d[13]; } s_73 = { 12, { 115,105,122,101,79,118,101,114,76,105,102,101,0 } };
tn_arr * t_74 = v0->f28;
tn_str * t_75 = f__keys_fx_write(t_74);
f__put_fx_write(v1, ((tn_str *)&s_73), t_75);
static const struct { int32_t len; char d[6]; } s_76 = { 5, { 99,111,108,111,114,0 } };
tn_arr * t_77 = v0->f29;
tn_str * t_78 = f__colours_fx_write(t_77);
f__put_fx_write(v1, ((tn_str *)&s_76), t_78);
static const struct { int32_t len; char d[11]; } s_79 = { 10, { 109,105,110,81,117,97,108,105,116,121,0 } };
int32_t t_80 = v0->f30;
static const struct { int32_t len; char d[20]; } s_81 = { 19, { 111,102,102,32,108,111,119,32,109,101,100,105,117,109,32,104,105,103,104,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_79), t_80, 1, ((tn_str *)&s_81));
f__modules_fx_write(v1, v0);
tn_str * t_82 = f__text_fx_write(v1);
return t_82;
}
static tn_str * f__track_fx_write(S_fx_effect_MaterialTrack * v0) {
S_fx_write_Out * v1;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
tn_str * t_2 = v0->f0;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_2, ((tn_str *)&s_3)))) {
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 109,97,116,101,114,105,97,108,0 } };
tn_str * t_5 = v0->f0;
f__word_fx_write(v1, ((tn_str *)&s_4), t_5);
}
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 99,111,108,111,114,0 } };
tn_arr * t_7 = v0->f1;
f__gradient_fx_write(v1, ((tn_str *)&s_6), t_7);
tn_str * t_8 = v0->f5;
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_8, ((tn_str *)&s_9)))) {
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 98,108,101,110,100,0 } };
tn_str * t_11 = v0->f5;
f__word_fx_write(v1, ((tn_str *)&s_10), t_11);
}
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 117,118,83,112,101,101,100,0 } };
float t_13 = v0->f2;
tn_str * t_14 = f__real_fx_write(t_13);
float t_15 = v0->f3;
tn_str * t_16 = f__real_fx_write(t_15);
tn_str * t_17 = f__pair_fx_write(t_14, t_16);
f__put_fx_write(v1, ((tn_str *)&s_12), t_17);
static const struct { int32_t len; char d[9]; } s_18 = { 8, { 116,101,120,116,117,114,101,115,0 } };
tn_arr * t_19 = v0->f4;
f__names_fx_write(v1, ((tn_str *)&s_18), t_19);
tn_str * t_20 = f__text_fx_write(v1);
return t_20;
}
static tn_str * f__model_fx_write(S_fx_effect_Model * v0) {
S_fx_write_Out * v1;
S_fx_effect_MaterialTrack * v2;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 115,111,117,114,99,101,0 } };
tn_str * t_3 = v0->f0;
f__word_fx_write(v1, ((tn_str *)&s_2), t_3);
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 100,117,114,97,116,105,111,110,0 } };
float t_5 = v0->f2;
tn_str * t_6 = f__real_fx_write(t_5);
f__put_fx_write(v1, ((tn_str *)&s_4), t_6);
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 99,97,115,116,83,104,97,100,111,119,0 } };
uint8_t t_8 = v0->f4;
f__flag_fx_write(v1, ((tn_str *)&s_7), t_8, 1);
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 108,111,111,112,0 } };
uint8_t t_10 = v0->f3;
f__flag_fx_write(v1, ((tn_str *)&s_9), t_10, 0);
tn_str * t_11 = v0->f1;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_11, ((tn_str *)&s_12)))) {
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 99,108,105,112,0 } };
tn_str * t_14 = v0->f1;
f__word_fx_write(v1, ((tn_str *)&s_13), t_14);
}
tn_arr * t_15 = v0->f5;
int32_t t_16 = t_15->len;
if ((t_16 > 0)) {
static const struct { int32_t len; char d[10]; } s_17 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
tn_arr * t_18 = v0->f5;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_19 = tn_arr_new(t_18->len, 8, 15619588520);
#else
tn_arr *t_19 = tn_arr_new(t_18->len, 4, 15619588520);
#endif
t_19->len = 0;
for (int64_t i_19 = 0; i_19 < t_18->len; i_19++) {
v2 = ((S_fx_effect_MaterialTrack * *)t_18->p)[i_19];
tn_str * t_20 = f__track_fx_write(v2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((tn_str * *)t_19->p)[t_19->len++] = t_20;

}
tn_str * t_21 = f__list_fx_write(t_19);
f__put_fx_write(v1, ((tn_str *)&s_17), t_21);
}
tn_str * t_22 = f__text_fx_write(v1);
return t_22;
}
static tn_str * f__field_fx_write(S_fx_effect_ForceField * v0) {
S_fx_write_Out * v1;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 112,111,115,105,116,105,111,110,0 } };
S_fx_effect_Triple t_3 = v0->f0;
f__place_fx_write(v1, ((tn_str *)&s_2), t_3);
uint8_t t_4 = v0->f1;
if (t_4) {
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 115,104,97,112,101,0 } };
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 99,121,108,105,110,100,101,114,0 } };
f__word_fx_write(v1, ((tn_str *)&s_5), ((tn_str *)&s_6));
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 108,101,110,103,116,104,0 } };
float t_8 = v0->f4;
f__number_fx_write(v1, ((tn_str *)&s_7), t_8, (0.0f));
}
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 114,97,100,105,117,115,0 } };
float t_10 = v0->f2;
tn_str * t_11 = f__real_fx_write(t_10);
f__put_fx_write(v1, ((tn_str *)&s_9), t_11);
static const struct { int32_t len; char d[12]; } s_12 = { 11, { 115,116,97,114,116,82,97,100,105,117,115,0 } };
float t_13 = v0->f3;
f__number_fx_write(v1, ((tn_str *)&s_12), t_13, (0.0f));
static const struct { int32_t len; char d[10]; } s_14 = { 9, { 100,105,114,101,99,116,105,111,110,0 } };
S_fx_effect_Triple t_15 = v0->f5;
f__place_fx_write(v1, ((tn_str *)&s_14), t_15);
float t_16 = v0->f6;
if ((t_16 != (0.0f))) {
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 103,114,97,118,105,116,121,0 } };
float t_18 = v0->f6;
tn_str * t_19 = f__real_fx_write(t_18);
f__put_fx_write(v1, ((tn_str *)&s_17), t_19);
static const struct { int32_t len; char d[13]; } s_20 = { 12, { 103,114,97,118,105,116,121,70,111,99,117,115,0 } };
float t_21 = v0->f7;
f__number_fx_write(v1, ((tn_str *)&s_20), t_21, (0.0f));
}
float t_22 = v0->f8;
if ((t_22 != (0.0f))) {
static const struct { int32_t len; char d[9]; } s_23 = { 8, { 114,111,116,97,116,105,111,110,0 } };
float t_24 = v0->f8;
tn_str * t_25 = f__real_fx_write(t_24);
f__put_fx_write(v1, ((tn_str *)&s_23), t_25);
static const struct { int32_t len; char d[19]; } s_26 = { 18, { 114,111,116,97,116,105,111,110,65,116,116,114,97,99,116,105,111,110,0 } };
float t_27 = v0->f9;
f__number_fx_write(v1, ((tn_str *)&s_26), t_27, (0.0f));
}
static const struct { int32_t len; char d[5]; } s_28 = { 4, { 100,114,97,103,0 } };
float t_29 = v0->f10;
f__number_fx_write(v1, ((tn_str *)&s_28), t_29, (0.0f));
tn_str * t_30 = f__text_fx_write(v1);
return t_30;
}
static tn_str * f_write_fx_write(S_fx_effect_Effect * v0) {
S_fx_write_Out * v1;
S_fx_effect_Emitter * v2;
S_fx_effect_ForceField * v3;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 101,109,105,116,116,101,114,115,0 } };
tn_arr * t_3 = v0->f0;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_4 = tn_arr_new(t_3->len, 8, 15619588548);
#else
tn_arr *t_4 = tn_arr_new(t_3->len, 4, 15619588548);
#endif
t_4->len = 0;
for (int64_t i_4 = 0; i_4 < t_3->len; i_4++) {
v2 = ((S_fx_effect_Emitter * *)t_3->p)[i_4];
tn_str * t_5 = f__emitter_fx_write(v2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow(t_4, 8);
#else
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow(t_4, 4);
#endif
((tn_str * *)t_4->p)[t_4->len++] = t_5;

}
tn_str * t_6 = f__list_fx_write(t_4);
f__put_fx_write(v1, ((tn_str *)&s_2), t_6);
S_fx_effect_Model * t_7 = v0->f2;
tn_str * t_8 = t_7->f0;
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_8, ((tn_str *)&s_9)))) {
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 109,111,100,101,108,0 } };
S_fx_effect_Model * t_11 = v0->f2;
tn_str * t_12 = f__model_fx_write(t_11);
f__put_fx_write(v1, ((tn_str *)&s_10), t_12);
}
tn_arr * t_13 = v0->f1;
int32_t t_14 = t_13->len;
if ((t_14 > 0)) {
static const struct { int32_t len; char d[12]; } s_15 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
tn_arr * t_16 = v0->f1;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_17 = tn_arr_new(t_16->len, 8, 15619588550);
#else
tn_arr *t_17 = tn_arr_new(t_16->len, 4, 15619588550);
#endif
t_17->len = 0;
for (int64_t i_17 = 0; i_17 < t_16->len; i_17++) {
v3 = ((S_fx_effect_ForceField * *)t_16->p)[i_17];
tn_str * t_18 = f__field_fx_write(v3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;

}
tn_str * t_19 = f__list_fx_write(t_17);
f__put_fx_write(v1, ((tn_str *)&s_15), t_19);
}
tn_str * t_20 = f__text_fx_write(v1);
return t_20;
}
static inline int32_t f_take_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
double v7;
int64_t l_1 = v3->len; void *d_1 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 3, l_1), 1, 1.0)) {
for (v4 = 0; v4 < 3; v4++) { 
int64_t t_2 = (int64_t)v4;
((int32_t *)d_1)[t_2] = 0;
}
} else {
for (v4 = 0; v4 < 3; v4++) { 
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)l_1, 0)) tn_panic(1, 15686697051, t_3, l_1);
((int32_t *)d_1)[t_3] = 0;
}

}

int32_t t_4 = v0->len;
int32_t t_5 = (t_4 / 7);
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->p;
int64_t l_9 = v2->len; void *d_9 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_5, l_6), 1, 1.0)) {
for (v5 = 0; v5 < t_5; v5++) { 
v6 = (v5 * 7);
float t_10 = ((float *)d_6)[(int64_t)v5];
int64_t t_11 = ((int64_t)v6 + (int64_t)3);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697054, t_11, l_7);
float t_12 = ((float *)d_7)[t_11];
int64_t t_13 = ((int64_t)v6 + (int64_t)4);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697054, t_13, l_7);
float t_14 = ((float *)d_7)[t_13];
v7 = ((((double)t_10) * ((double)t_12)) + ((double)t_14));
int64_t t_15 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697055, t_15, l_7);
float t_16 = ((float *)d_7)[t_15];
uint8_t t_17 = (v7 >= ((double)t_16));
if (t_17) {
int64_t t_18 = ((int64_t)v6 + (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697055, t_18, l_7);
float t_19 = ((float *)d_7)[t_18];
t_17 = (v7 <= ((double)t_19));
}
uint8_t t_20 = t_17;
if (t_20) {
double t_21 = fabs(v7);
t_20 = (t_21 <= (10000000.0));
}
if (t_20) {
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_8, 0)) tn_panic(1, 15686697056, t_22, l_8);
int32_t t_23 = ((int32_t *)d_8)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 15686697056, 0, 0);
((int32_t *)d_8)[t_22] = t_24;
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697057, t_25, l_7);
float t_26 = ((float *)d_7)[t_25];
int32_t t_27 = tn_f2i32(t_26);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_9, 0)) tn_panic(1, 15686697057, t_28, l_9);
((float *)d_9)[t_28] = ((float)v7);
} else {
int64_t t_29 = ((int64_t)v6 + (int64_t)6);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697058, t_29, l_7);
float t_30 = ((float *)d_7)[t_29];
if ((t_30 != (0.0f))) {
int64_t t_31 = (int64_t)2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_8, 0)) tn_panic(1, 15686697059, t_31, l_8);
int32_t t_32 = ((int32_t *)d_8)[t_31];
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 15686697059, 0, 0);
((int32_t *)d_8)[t_31] = t_33;
return v5;
} else {
int64_t t_34 = (int64_t)1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_8, 0)) tn_panic(1, 15686697062, t_34, l_8);
int32_t t_35 = ((int32_t *)d_8)[t_34];
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, 1, &t_36), 0)) tn_panic(217, 15686697062, 0, 0);
((int32_t *)d_8)[t_34] = t_36;
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697063, t_37, l_7);
float t_38 = ((float *)d_7)[t_37];
int32_t t_39 = tn_f2i32(t_38);
int64_t t_40 = (int64_t)t_39;
int64_t t_41 = ((int64_t)v6 + (int64_t)5);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697063, t_41, l_7);
float t_42 = ((float *)d_7)[t_41];
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_9, 0)) tn_panic(1, 15686697063, t_40, l_9);
((float *)d_9)[t_40] = t_42;
}
}
}
} else {
for (v5 = 0; v5 < t_5; v5++) { 
v6 = (v5 * 7);
int64_t t_43 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_6, 0)) tn_panic(1, 15686697054, t_43, l_6);
float t_44 = ((float *)d_6)[t_43];
int64_t t_45 = ((int64_t)v6 + (int64_t)3);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697054, t_45, l_7);
float t_46 = ((float *)d_7)[t_45];
int64_t t_47 = ((int64_t)v6 + (int64_t)4);
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697054, t_47, l_7);
float t_48 = ((float *)d_7)[t_47];
v7 = ((((double)t_44) * ((double)t_46)) + ((double)t_48));
int64_t t_49 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697055, t_49, l_7);
float t_50 = ((float *)d_7)[t_49];
uint8_t t_51 = (v7 >= ((double)t_50));
if (t_51) {
int64_t t_52 = ((int64_t)v6 + (int64_t)2);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697055, t_52, l_7);
float t_53 = ((float *)d_7)[t_52];
t_51 = (v7 <= ((double)t_53));
}
uint8_t t_54 = t_51;
if (t_54) {
double t_55 = fabs(v7);
t_54 = (t_55 <= (10000000.0));
}
if (t_54) {
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_8, 0)) tn_panic(1, 15686697056, t_56, l_8);
int32_t t_57 = ((int32_t *)d_8)[t_56];
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_57, 1, &t_58), 0)) tn_panic(217, 15686697056, 0, 0);
((int32_t *)d_8)[t_56] = t_58;
int64_t t_59 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697057, t_59, l_7);
float t_60 = ((float *)d_7)[t_59];
int32_t t_61 = tn_f2i32(t_60);
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_9, 0)) tn_panic(1, 15686697057, t_62, l_9);
((float *)d_9)[t_62] = ((float)v7);
} else {
int64_t t_63 = ((int64_t)v6 + (int64_t)6);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697058, t_63, l_7);
float t_64 = ((float *)d_7)[t_63];
if ((t_64 != (0.0f))) {
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_8, 0)) tn_panic(1, 15686697059, t_65, l_8);
int32_t t_66 = ((int32_t *)d_8)[t_65];
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_66, 1, &t_67), 0)) tn_panic(217, 15686697059, 0, 0);
((int32_t *)d_8)[t_65] = t_67;
return v5;
} else {
int64_t t_68 = (int64_t)1;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_8, 0)) tn_panic(1, 15686697062, t_68, l_8);
int32_t t_69 = ((int32_t *)d_8)[t_68];
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(t_69, 1, &t_70), 0)) tn_panic(217, 15686697062, 0, 0);
((int32_t *)d_8)[t_68] = t_70;
int64_t t_71 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697063, t_71, l_7);
float t_72 = ((float *)d_7)[t_71];
int32_t t_73 = tn_f2i32(t_72);
int64_t t_74 = (int64_t)t_73;
int64_t t_75 = ((int64_t)v6 + (int64_t)5);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_7, 0)) tn_panic(1, 15686697063, t_75, l_7);
float t_76 = ((float *)d_7)[t_75];
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_9, 0)) tn_panic(1, 15686697063, t_74, l_9);
((float *)d_9)[t_74] = t_76;
}
}
}

}

return (-1);
}
static inline uint8_t f_is_inside_graph_inputs(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f_go_on_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
float v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 6);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
{
for (v3 = 0; v3 < t_2; v3++) { 
v4 = (v3 * 6);
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697076, t_5, l_3);
float t_6 = ((float *)d_3)[t_5];
uint8_t t_7 = (t_6 >= (0.0f));
if (t_7) {
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697076, t_8, l_3);
float t_9 = ((float *)d_3)[t_8];
t_7 = ((uint8_t)tn_lt_f32(t_9, ((float)8)));
}
if ((!t_7)) {
return 0;
}
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697077, t_10, l_3);
float t_11 = ((float *)d_3)[t_10];
int32_t t_12 = tn_f2i32(t_11);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 15686697077, t_13, l_4);
float t_14 = ((float *)d_4)[t_13];
v5 = t_14;
int64_t t_15 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_15, l_3);
float t_16 = ((float *)d_3)[t_15];
int64_t t_17 = ((int64_t)v4 + (int64_t)2);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_17, l_3);
float t_18 = ((float *)d_3)[t_17];
uint8_t t_19 = f_is_inside_graph_inputs(v5, t_16, t_18);
uint8_t t_20 = (!t_19);
if (!t_20) {
int64_t t_21 = ((int64_t)v4 + (int64_t)3);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_21, l_3);
float t_22 = ((float *)d_3)[t_21];
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_23, l_3);
float t_24 = ((float *)d_3)[t_23];
t_20 = (t_22 != t_24);
}
uint8_t t_25 = t_20;
if (!t_25) {
int64_t t_26 = ((int64_t)v4 + (int64_t)4);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_26, l_3);
float t_27 = ((float *)d_3)[t_26];
int64_t t_28 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_28, l_3);
float t_29 = ((float *)d_3)[t_28];
t_25 = ((uint8_t)tn_lt_f32(t_29, t_27));
}
uint8_t t_30 = t_25;
if (!t_30) {
int64_t t_31 = ((int64_t)v4 + (int64_t)5);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_31, l_3);
float t_32 = ((float *)d_3)[t_31];
int64_t t_33 = ((int64_t)v4 + (int64_t)2);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_33, l_3);
float t_34 = ((float *)d_3)[t_33];
t_30 = ((uint8_t)tn_lt_f32(t_32, t_34));
}
uint8_t t_35 = t_30;
if (!t_35) {
int64_t t_36 = ((int64_t)v4 + (int64_t)4);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_36, l_3);
float t_37 = ((float *)d_3)[t_36];
int64_t t_38 = ((int64_t)v4 + (int64_t)5);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_3, 0)) tn_panic(1, 15686697078, t_38, l_3);
float t_39 = ((float *)d_3)[t_38];
uint8_t t_40 = f_is_inside_graph_inputs(v5, t_37, t_39);
t_35 = (!t_40);
}
if (t_35) {
return 0;
}
}

}

v6 = 0;
int32_t t_41 = v1->len;
int32_t t_42 = (t_41 / 5);
int64_t l_43 = v1->len; void *d_43 = (void *)v1->p;
{
for (v7 = 0; v7 < t_42; v7++) { 
v8 = (v7 * 5);
int64_t t_44 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_43, 0)) tn_panic(1, 15686697083, t_44, l_43);
float t_45 = ((float *)d_43)[t_44];
uint8_t t_46 = (t_45 >= (0.0f));
if (t_46) {
int64_t t_47 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_43, 0)) tn_panic(1, 15686697083, t_47, l_43);
float t_48 = ((float *)d_43)[t_47];
t_46 = ((uint8_t)tn_lt_f32(t_48, ((float)8)));
}
uint8_t t_49 = (!t_46);
if (!t_49) {
int64_t t_50 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_43, 0)) tn_panic(1, 15686697083, t_50, l_43);
float t_51 = ((float *)d_43)[t_50];
int32_t t_52 = tn_f2i32(t_51);
t_49 = (((v6 >> (t_52 & 31)) & 1) != 0);
}
uint8_t t_53 = t_49;
if (!t_53) {
int64_t t_54 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_43, 0)) tn_panic(1, 15686697083, t_54, l_43);
float t_55 = ((float *)d_43)[t_54];
int64_t t_56 = ((int64_t)v8 + (int64_t)2);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_43, 0)) tn_panic(1, 15686697083, t_56, l_43);
float t_57 = ((float *)d_43)[t_56];
int64_t t_58 = ((int64_t)v8 + (int64_t)3);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_43, 0)) tn_panic(1, 15686697083, t_58, l_43);
float t_59 = ((float *)d_43)[t_58];
uint8_t t_60 = f_is_inside_graph_inputs(t_55, t_57, t_59);
t_53 = (!t_60);
}
if (t_53) {
return 0;
}
int64_t t_61 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_43, 0)) tn_panic(1, 15686697084, t_61, l_43);
float t_62 = ((float *)d_43)[t_61];
int32_t t_63 = tn_f2i32(t_62);
v6 = (v6 | ((int32_t)((uint32_t)1 << (t_63 & 31))));
}

}

int32_t t_64 = v1->len;
int32_t t_65 = (t_64 / 5);
int64_t l_66 = v1->len; void *d_66 = (void *)v1->p;
int64_t l_67 = v2->len; void *d_67 = (void *)v2->p;
int64_t t_68 = INT64_C(0) * 5;
int64_t t_69 = 4;
int64_t t_70 = t_68 + t_69;
int64_t t_71 = INT64_C(0) * 5;
if (__builtin_expect_with_probability(tn_fits(t_70, (int64_t)(0) * 5, ((int64_t)(t_65) - 1) * 5 + 1, l_66) && tn_fits(t_71, (int64_t)(0) * 5, ((int64_t)(t_65) - 1) * 5 + 1, l_66), 1, 1.0)) {
for (v9 = 0; v9 < t_65; v9++) { 
float t_72 = ((float *)d_66)[(((int64_t)v9 * (int64_t)5) + (int64_t)4)];
if ((t_72 != (0.0f))) {
float t_73 = ((float *)d_66)[((int64_t)v9 * (int64_t)5)];
int32_t t_74 = tn_f2i32(t_73);
int64_t t_75 = (int64_t)t_74;
int64_t t_76 = (((int64_t)v9 * (int64_t)5) + (int64_t)1);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_66, 0)) tn_panic(1, 15686697086, t_76, l_66);
float t_77 = ((float *)d_66)[t_76];
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_67, 0)) tn_panic(1, 15686697086, t_75, l_67);
((float *)d_67)[t_75] = t_77;
}
}
} else {
for (v9 = 0; v9 < t_65; v9++) { 
int64_t t_78 = (((int64_t)v9 * (int64_t)5) + (int64_t)4);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_66, 0)) tn_panic(1, 15686697086, t_78, l_66);
float t_79 = ((float *)d_66)[t_78];
if ((t_79 != (0.0f))) {
int64_t t_80 = ((int64_t)v9 * (int64_t)5);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_66, 0)) tn_panic(1, 15686697086, t_80, l_66);
float t_81 = ((float *)d_66)[t_80];
int32_t t_82 = tn_f2i32(t_81);
int64_t t_83 = (int64_t)t_82;
int64_t t_84 = (((int64_t)v9 * (int64_t)5) + (int64_t)1);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_66, 0)) tn_panic(1, 15686697086, t_84, l_66);
float t_85 = ((float *)d_66)[t_84];
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_67, 0)) tn_panic(1, 15686697086, t_83, l_67);
((float *)d_67)[t_83] = t_85;
}
}

}

return 1;
}
static inline uint8_t f_sound_particle_program(float v0) {
float t_1 = fabsf(v0);
return (t_1 <= (10000000.0f));
}
static inline uint8_t f__are_sound(tn_arr * v0, int32_t v1, float v2) {
float v3;
int32_t v4;
float v5;
int32_t v6;
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(64, v1, &t_2), 0)) tn_panic(217, 16793993252, 0, 0);
if ((t_1 > t_2)) {
return 0;
}
v3 = (-1.0f);
int32_t t_3 = v0->len;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 16793993254, 0, 0);
int32_t t_4 = (t_3 / v1);
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_6), 0)) tn_panic(217, 16793993255, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 16793993255, t_7, l_5);
float t_8 = ((float *)d_5)[t_7];
v5 = t_8;
uint8_t t_9 = (v5 >= (0.0f));
if (t_9) {
t_9 = (v5 <= (1.0f));
}
uint8_t t_10 = t_9;
if (t_10) {
t_10 = ((uint8_t)tn_lt_f32(v3, v5));
}
if ((!t_10)) {
return 0;
}
v3 = v5;
int32_t t_11 = v1;
int64_t t_12 = v4;
int64_t t_13 = v1;
int64_t t_14 = t_12 * t_13;
int64_t t_15 = INT64_C(0) + t_14;
int64_t t_16 = v4;
int64_t t_17 = v1;
int64_t t_18 = t_16 * t_17;
int64_t t_19 = INT64_C(0) + t_18;
if (__builtin_expect_with_probability(t_14 == (int32_t)t_14 && tn_fits_int(t_15, 1, t_11) && tn_fits(t_15, 1, t_11, l_5) && t_18 == (int32_t)t_18 && tn_fits_int(t_19, 1, t_11) && tn_fits(t_19, 1, t_11, l_5), 1, 1.0)) {
for (v6 = 1; v6 < t_11; v6++) { 
float t_20 = ((float *)d_5)[(((int64_t)v4 * (int64_t)v1) + (int64_t)v6)];
uint8_t t_21 = (t_20 >= (0.0f));
if (t_21) {
float t_22 = ((float *)d_5)[(((int64_t)v4 * (int64_t)v1) + (int64_t)v6)];
t_21 = (t_22 <= v2);
}
if ((!t_21)) {
return 0;
}
}
} else {
for (v6 = 1; v6 < t_11; v6++) { 
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_23), 0)) tn_panic(217, 16793993258, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, v6, &t_24), 0)) tn_panic(217, 16793993258, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_5, 0)) tn_panic(1, 16793993258, t_25, l_5);
float t_26 = ((float *)d_5)[t_25];
uint8_t t_27 = (t_26 >= (0.0f));
if (t_27) {
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_28), 0)) tn_panic(217, 16793993258, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, v6, &t_29), 0)) tn_panic(217, 16793993258, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_5, 0)) tn_panic(1, 16793993258, t_30, l_5);
float t_31 = ((float *)d_5)[t_30];
t_27 = (t_31 <= v2);
}
if ((!t_27)) {
return 0;
}
}

}

}

}

return 1;
}
static inline uint8_t f_sound_sizes(tn_arr * v0) {
uint8_t t_1 = f__are_sound(v0, 2, (1000.0f));
return t_1;
}
static inline uint8_t f_sound_drags(tn_arr * v0) {
uint8_t t_1 = f__are_sound(v0, 2, (50.0f));
return t_1;
}
static inline uint8_t f_sound_colours(tn_arr * v0) {
uint8_t t_1 = f__are_sound(v0, 5, (1.0f));
return t_1;
}
static inline uint8_t f__is_like(tn_arr * v0, tn_arr * v1) {
int32_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
int32_t t_3 = v1->len;
uint8_t t_4 = (t_2 == t_3);
if (t_4) {
int32_t t_5 = v0->len;
int64_t a_6 = 0, n_6 = tn_range_len(a_6, t_5, 16793993269);
uint8_t t_6 = 1;
struct c_mesh_reduce_950 c_mesh_reduce_950 = { a_6, 0, v0, v1 };
if (tn_par(w_mesh_reduce_856, &c_mesh_reduce_950, sizeof c_mesh_reduce_950, n_6, 7, 1)) {
t_6 = !tn_par_any();
} else {
for (int64_t i_6 = 0; i_6 < n_6; i_6++) {
v2 = a_6 + i_6;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16793993269, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16793993269, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
if (!(t_8 == t_10)) { t_6 = 0; break; }
}
}
t_4 = t_6;
}
uint8_t t_11 = t_4;
tn_release(mark); tn_del_out(dr_1); return t_11;
}
static inline uint8_t f__is_usual_size(tn_arr * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
uint8_t t_3 = (t_2 == 0);
if (!t_3) {
tn_arr * t_4 = tn_del_arr_new(0, 4, 4, 5139, 16793993271);
((float *)t_4->p)[0] = (0.0f);
((float *)t_4->p)[1] = (1.0f);
((float *)t_4->p)[2] = (1.0f);
((float *)t_4->p)[3] = (1.0f);
uint8_t t_5 = f__is_like(v0, t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline uint8_t f__is_usual_colour(tn_arr * v0) {
tn_arr * t_1 = tn_del_arr_new(0, 10, 4, 5139, 16793993273);
((float *)t_1->p)[0] = (0.0f);
((float *)t_1->p)[1] = (1.0f);
((float *)t_1->p)[2] = (1.0f);
((float *)t_1->p)[3] = (1.0f);
((float *)t_1->p)[4] = (1.0f);
((float *)t_1->p)[5] = (1.0f);
((float *)t_1->p)[6] = (1.0f);
((float *)t_1->p)[7] = (1.0f);
((float *)t_1->p)[8] = (1.0f);
((float *)t_1->p)[9] = (0.0f);
uint8_t t_2 = f__is_like(v0, t_1);
return t_2;
}
static tn_arr * f__keys_graph_on_card(tn_arr * v0) {
tn_arr * v1;
S_fx_effect_Key v2;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5139, 16793993276);
v1 = t_1;
tn_arr * t_2 = v0;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { 
v2 = ((S_fx_effect_Key *)t_2->p)[it_2];
float t_3 = v2.f0;
tn_del_alive(v1, 0, 16793993278);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_3;
float t_4 = v2.f1;
tn_del_alive(v1, 0, 16793993279);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_4;
}


return v1;
}
static tn_arr * f__colours_graph_on_card(tn_arr * v0) {
tn_arr * v1;
S_fx_effect_ColourKey v2;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5139, 16793993285);
v1 = t_1;
tn_arr * t_2 = v0;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { 
v2 = ((S_fx_effect_ColourKey *)t_2->p)[it_2];
float t_3 = v2.f0;
tn_del_alive(v1, 0, 16793993287);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_3;
float t_4 = v2.f1.f0;
tn_del_alive(v1, 0, 16793993288);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_4;
float t_5 = v2.f1.f1;
tn_del_alive(v1, 0, 16793993289);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_5;
float t_6 = v2.f1.f2;
tn_del_alive(v1, 0, 16793993290);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_6;
float t_7 = v2.f1.f3;
tn_del_alive(v1, 0, 16793993291);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_7;
}


return v1;
}
static inline int32_t f_customs_graph_on_card(S_fx_effect_Emitter * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2;
tn_arr * t_3 = v0->f28;
tn_arr * t_4 = f__keys_graph_on_card(t_3);
uint8_t t_5 = f__is_usual_size(t_4);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_2 = 0;
break;
}
default: {
t_2 = 1;
break;
}
}
int32_t t_7;
tn_arr * t_8 = v0->f29;
tn_arr * t_9 = f__colours_graph_on_card(t_8);
uint8_t t_10 = f__is_usual_colour(t_9);
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_7 = 0;
break;
}
default: {
t_7 = 2;
break;
}
}
int32_t t_12;
S_fx_effect_Range * t_13 = v0->f26;
uint8_t t_14 = f_curved_fx_effect(t_13);
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_12 = 4;
break;
}
default: {
t_12 = 0;
break;
}
}
int32_t t_16 = ((t_2 | t_7) | t_12);
tn_release(mark); tn_del_out(dr_1); return t_16;
}
static inline uint8_t f__is_one_graph_on_card(S_fx_effect_Range * v0) {
uint8_t t_1 = f_curved_fx_effect(v0);
uint8_t t_2 = (!t_1);
if (t_2) {
float t_3 = v0->f0;
float t_4 = v0->f1;
t_2 = (t_3 == t_4);
}
return t_2;
}
static tn_str * f_fault_graph_on_card(S_fx_effect_Effect * v0, int32_t v1, tn_str * v2, tn_str * v3) {
S_fx_effect_Emitter * v4;
S_fx_effect_Collision * v5;
uint8_t v6;
uint8_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
if ((t_2 != 1)) {
static const struct { int32_t len; char d[40]; } s_3 = { 39, { 71,80,85,32,118,49,32,110,101,101,100,115,32,101,120,97,99,116,108,121,32,111,110,101,32,115,112,114,105,116,101,32,101,109,105,116,116,101,114,0 } };
return ((tn_str *)&s_3);
}
tn_arr * t_4 = v0->f1;
int32_t t_5 = t_4->len;
if ((t_5 > 0)) {
static const struct { int32_t len; char d[34]; } s_6 = { 33, { 71,80,85,32,118,49,32,104,97,115,32,110,111,32,101,102,102,101,99,116,32,102,111,114,99,101,32,102,105,101,108,100,115,0 } };
return ((tn_str *)&s_6);
}
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16793993312, t_8, t_7->len);
S_fx_effect_Emitter * t_9 = ((S_fx_effect_Emitter * *)t_7->p)[t_8];
v4 = t_9;
if (((v1 & (1 | 2)) != 0)) {
uint8_t t_10 = ((v1 & 32) == 0);
if (!t_10) {
t_10 = ((v1 & 1) == 0);
}
if (t_10) {
static const struct { int32_t len; char d[73]; } s_11 = { 72, { 115,104,97,100,101,114,71,114,97,112,104,32,114,101,113,117,105,114,101,115,32,111,112,116,45,105,110,32,103,112,117,77,97,116,101,114,105,97,108,32,97,110,100,32,97,32,99,111,109,112,108,101,116,101,32,112,97,114,116,105,99,108,101,32,109,97,116,101,114,105,97,108,0 } };
return ((tn_str *)&s_11);
}
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v2, ((tn_str *)&s_12)))) {
return v2;
}
}
if (((v1 & 4) != 0)) {
if (((v1 & 64) == 0)) {
static const struct { int32_t len; char d[60]; } s_13 = { 59, { 112,97,114,116,105,99,108,101,32,86,77,32,110,101,101,100,115,32,101,120,112,108,105,99,105,116,32,71,80,85,32,112,114,111,103,114,97,109,32,111,112,116,45,105,110,59,32,67,80,85,32,102,97,108,108,98,97,99,107,0 } };
return ((tn_str *)&s_13);
}
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
return v3;
}
}
int32_t t_15 = v4->f10;
uint8_t t_16 = (t_15 <= 0);
if (!t_16) {
int32_t t_17 = v4->f10;
t_16 = (t_17 > 64);
}
if (t_16) {
static const struct { int32_t len; char d[56]; } s_18 = { 55, { 71,80,85,32,118,49,32,115,117,112,112,111,114,116,115,32,111,110,108,121,32,111,110,101,45,115,104,111,116,32,98,117,114,115,116,115,32,111,102,32,49,46,46,54,52,32,112,97,114,116,105,99,108,101,115,0 } };
return ((tn_str *)&s_18);
}
S_fx_effect_Range * t_19 = v4->f16;
uint8_t t_20 = f__is_one_graph_on_card(t_19);
uint8_t t_21 = (!t_20);
if (!t_21) {
S_fx_effect_Range * t_22 = v4->f17;
uint8_t t_23 = f__is_one_graph_on_card(t_22);
t_21 = (!t_23);
}
uint8_t t_24 = t_21;
if (!t_24) {
S_fx_effect_Range * t_25 = v4->f18;
uint8_t t_26 = f__is_one_graph_on_card(t_25);
t_24 = (!t_26);
}
uint8_t t_27 = t_24;
if (!t_27) {
S_fx_effect_Range * t_28 = v4->f26;
uint8_t t_29 = f__is_one_graph_on_card(t_28);
uint8_t t_30 = (!t_29);
if (t_30) {
S_fx_effect_Range * t_31 = v4->f26;
uint8_t t_32 = f_curved_fx_effect(t_31);
t_30 = (!t_32);
}
t_27 = t_30;
}
if (t_27) {
static const struct { int32_t len; char d[62]; } s_33 = { 61, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,101,120,101,99,117,116,101,32,114,97,110,100,111,109,105,122,101,100,32,111,114,32,101,109,105,116,116,101,114,45,116,105,109,101,32,98,105,114,116,104,32,114,97,110,103,101,115,0 } };
return ((tn_str *)&s_33);
}
int32_t t_34 = v4->f8;
if ((t_34 == 1)) {
static const struct { int32_t len; char d[54]; } s_35 = { 53, { 100,105,115,112,108,97,121,45,115,112,97,99,101,32,98,108,101,110,100,105,110,103,32,117,115,101,115,32,116,104,101,32,67,80,85,32,112,114,101,115,101,110,116,97,116,105,111,110,32,112,97,116,104,0 } };
return ((tn_str *)&s_35);
}
tn_str * t_36 = v4->f3;
static const struct { int32_t len; char d[13]; } s_37 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
uint8_t t_38 = ((uint8_t)!tn_streq(t_36, ((tn_str *)&s_37)));
if (!t_38) {
int32_t t_39 = v4->f7;
t_38 = (t_39 != 1);
}
uint8_t t_40 = t_38;
if (!t_40) {
int32_t t_41 = v4->f9;
t_40 = (t_41 != 0);
}
uint8_t t_42 = t_40;
if (!t_42) {
int32_t t_43 = v4->f23;
t_42 = (t_43 != 0);
}
if (t_42) {
static const struct { int32_t len; char d[63]; } s_44 = { 62, { 71,80,85,32,118,49,32,115,117,112,112,111,114,116,115,32,111,110,108,121,32,97,100,100,105,116,105,118,101,32,115,111,102,116,32,99,97,109,101,114,97,45,102,97,99,105,110,103,32,112,111,105,110,116,32,115,112,114,105,116,101,115,0 } };
return ((tn_str *)&s_44);
}
S_fx_effect_Collision * t_45 = v4->f54;
v5 = t_45;
uint8_t t_46 = v5->f0;
uint8_t t_47 = t_46;
if (t_47) {
float t_48 = v5->f11;
t_47 = ((uint8_t)tn_lt_f32((0.0f), t_48));
}
v6 = t_47;
uint8_t t_49 = v5->f0;
uint8_t t_50 = t_49;
if (t_50) {
t_50 = ((v1 & 8) != 0);
}
v7 = t_50;
if (((v1 & 16) == 0)) {
static const struct { int32_t len; char d[26]; } s_51 = { 25, { 105,110,118,97,108,105,100,32,115,116,97,116,105,99,32,83,68,70,32,118,111,108,117,109,101,0 } };
return ((tn_str *)&s_51);
}
uint8_t t_52 = v5->f0;
uint8_t t_53 = t_52;
if (t_53) {
uint8_t t_54 = (v6 == v7);
if (!t_54) {
uint8_t t_55 = v5->f7;
t_54 = t_55;
}
uint8_t t_56 = t_54;
if (!t_56) {
uint8_t t_57 = v5->f10;
t_56 = t_57;
}
uint8_t t_58 = t_56;
if (!t_58) {
tn_arr * t_59 = v5->f8;
int32_t t_60 = t_59->len;
t_58 = (t_60 > 0);
}
uint8_t t_61 = t_58;
if (!t_61) {
float t_62 = v5->f1;
t_61 = (t_62 != (0.0f));
}
uint8_t t_63 = t_61;
if (!t_63) {
float t_64 = v5->f4;
t_63 = (t_64 != (0.0f));
}
uint8_t t_65 = t_63;
if (!t_65) {
float t_66 = v5->f5;
t_65 = (t_66 != (0.0f));
}
uint8_t t_67 = t_65;
if (!t_67) {
float t_68 = v5->f6;
t_67 = (t_68 != (0.0f));
}
uint8_t t_69 = t_67;
if (!t_69) {
t_69 = ((v1 & 4) != 0);
}
uint8_t t_70 = t_69;
if (!t_70) {
S_fx_effect_Range * t_71 = v4->f26;
float t_72 = t_71->f0;
t_70 = (t_72 != (0.0f));
}
t_53 = t_70;
}
if (t_53) {
static const struct { int32_t len; char d[112]; } s_73 = { 111, { 71,80,85,32,115,116,97,116,105,99,32,99,111,108,108,105,115,105,111,110,32,114,101,113,117,105,114,101,115,32,101,120,97,99,116,108,121,32,111,110,101,32,115,112,104,101,114,101,32,111,114,32,115,97,109,112,108,101,100,32,83,68,70,44,32,110,111,32,100,114,97,103,44,32,86,77,44,32,115,99,101,110,101,47,103,114,111,117,110,100,32,111,114,32,108,105,102,101,116,105,109,101,32,114,101,115,112,111,110,115,101,0 } };
return ((tn_str *)&s_73);
}
uint8_t t_74 = v4->f52;
uint8_t t_75 = t_74;
if (!t_75) {
S_fx_effect_Noise * t_76 = v4->f46;
uint8_t t_77 = f_noisy(t_76);
t_75 = t_77;
}
uint8_t t_78 = t_75;
if (!t_78) {
S_fx_effect_Trail * t_79 = v4->f56;
uint8_t t_80 = t_79->f0;
t_78 = t_80;
}
uint8_t t_81 = t_78;
if (!t_81) {
S_fx_effect_Light * t_82 = v4->f57;
uint8_t t_83 = t_82->f0;
t_81 = t_83;
}
uint8_t t_84 = t_81;
if (!t_84) {
S_fx_effect_Trigger * t_85 = v4->f110;
uint8_t t_86 = t_85->f0;
t_84 = t_86;
}
uint8_t t_87 = t_84;
if (!t_87) {
tn_arr * t_88 = v4->f55;
int32_t t_89 = t_88->len;
t_87 = (t_89 > 0);
}
uint8_t t_90 = t_87;
if (!t_90) {
S_fx_effect_Force * t_91 = v4->f88;
uint8_t t_92 = t_91->f0;
t_90 = t_92;
}
uint8_t t_93 = t_90;
if (!t_93) {
S_fx_effect_VelocityOverLife * t_94 = v4->f87;
uint8_t t_95 = t_94->f0;
t_93 = t_95;
}
uint8_t t_96 = t_93;
if (!t_96) {
S_fx_effect_Inherit * t_97 = v4->f93;
uint8_t t_98 = t_97->f0;
t_96 = t_98;
}
uint8_t t_99 = t_96;
if (!t_99) {
tn_arr * t_100 = v4->f108;
int32_t t_101 = t_100->len;
t_99 = (t_101 > 0);
}
uint8_t t_102 = t_99;
if (!t_102) {
tn_arr * t_103 = v4->f101;
int32_t t_104 = t_103->len;
t_102 = (t_104 > 0);
}
if (t_102) {
static const struct { int32_t len; char d[69]; } s_105 = { 68, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,101,120,101,99,117,116,101,32,99,117,115,116,111,109,32,115,104,97,100,101,114,115,44,32,109,111,100,117,108,101,115,44,32,116,114,97,105,108,115,32,111,114,32,115,117,98,45,101,102,102,101,99,116,115,0 } };
return ((tn_str *)&s_105);
}
S_fx_effect_Range * t_106 = v4->f16;
tn_arr * t_107 = t_106->f3;
int32_t t_108 = t_107->len;
S_fx_effect_Range * t_109 = v4->f17;
tn_arr * t_110 = t_109->f3;
int32_t t_111 = t_110->len;
int32_t t_112; if (__builtin_expect(__builtin_add_overflow(t_108, t_111, &t_112), 0)) tn_panic(217, 16793993335, 0, 0);
S_fx_effect_Range * t_113 = v4->f18;
tn_arr * t_114 = t_113->f3;
int32_t t_115 = t_114->len;
int32_t t_116; if (__builtin_expect(__builtin_add_overflow(t_112, t_115, &t_116), 0)) tn_panic(217, 16793993335, 0, 0);
S_fx_effect_Range * t_117 = v4->f26;
tn_arr * t_118 = t_117->f3;
int32_t t_119 = t_118->len;
int32_t t_120; if (__builtin_expect(__builtin_add_overflow(t_116, t_119, &t_120), 0)) tn_panic(217, 16793993335, 0, 0);
if ((t_120 > 0)) {
static const struct { int32_t len; char d[43]; } s_121 = { 42, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,101,120,101,99,117,116,101,32,77,105,110,77,97,120,67,117,114,118,101,32,118,97,114,105,97,110,116,115,0 } };
return ((tn_str *)&s_121);
}
float t_122 = v4->f22;
if ((t_122 != (0.0f))) {
static const struct { int32_t len; char d[38]; } s_123 = { 37, { 71,80,85,32,118,49,32,104,97,115,32,110,111,32,115,112,114,101,97,100,47,114,97,110,100,111,109,32,100,105,114,101,99,116,105,111,110,0 } };
return ((tn_str *)&s_123);
}
float t_124 = v4->f25.f0;
uint8_t t_125 = (t_124 != (0.0f));
if (!t_125) {
float t_126 = v4->f25.f2;
t_125 = (t_126 != (0.0f));
}
if (t_125) {
static const struct { int32_t len; char d[39]; } s_127 = { 38, { 71,80,85,32,118,49,32,105,109,112,108,101,109,101,110,116,115,32,111,110,108,121,32,119,111,114,108,100,32,89,32,103,114,97,118,105,116,121,0 } };
return ((tn_str *)&s_127);
}
tn_arr * t_128 = v4->f28;
tn_arr * t_129 = f__keys_graph_on_card(t_128);
uint8_t t_130 = f_sound_sizes(t_129);
uint8_t t_131 = (!t_130);
if (!t_131) {
tn_arr * t_132 = v4->f29;
tn_arr * t_133 = f__colours_graph_on_card(t_132);
uint8_t t_134 = f_sound_colours(t_133);
t_131 = (!t_134);
}
uint8_t t_135 = t_131;
if (!t_135) {
S_fx_effect_Range * t_136 = v4->f26;
tn_arr * t_137 = t_136->f2;
tn_arr * t_138 = f__keys_graph_on_card(t_137);
uint8_t t_139 = f_sound_drags(t_138);
t_135 = (!t_139);
}
uint8_t t_140 = t_135;
if (!t_140) {
tn_arr * t_141 = v4->f79;
int32_t t_142 = t_141->len;
t_140 = (t_142 > 0);
}
uint8_t t_143 = t_140;
if (!t_143) {
tn_arr * t_144 = v4->f80;
int32_t t_145 = t_144->len;
t_143 = (t_145 > 0);
}
if (t_143) {
static const struct { int32_t len; char d[60]; } s_146 = { 59, { 71,80,85,32,108,101,103,97,99,121,32,99,117,114,118,101,115,32,114,101,113,117,105,114,101,32,102,105,110,105,116,101,32,111,114,100,101,114,101,100,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,107,101,121,115,0 } };
return ((tn_str *)&s_146);
}
int32_t t_147 = f_customs_graph_on_card(v4);
uint8_t t_148 = (t_147 != 0);
if (t_148) {
uint8_t t_149 = v5->f0;
uint8_t t_150 = t_149;
if (!t_150) {
t_150 = ((v1 & (128 | 512)) != 0);
}
t_148 = t_150;
}
if (t_148) {
static const struct { int32_t len; char d[60]; } s_151 = { 59, { 71,80,85,32,108,101,103,97,99,121,32,99,117,114,118,101,115,32,114,101,113,117,105,114,101,32,110,111,110,45,99,111,108,108,105,100,105,110,103,32,98,105,108,108,98,111,97,114,100,32,112,97,114,116,105,99,108,101,115,0 } };
return ((tn_str *)&s_151);
}
tn_str * t_152 = f_write_fx_write(v0);
uint8_t t_153 = v6;
if (!t_153) {
t_153 = v7;
}
tn_ks = ks; tn_ksd = 0;
S_fx_effect_Effect * t_154 = f__only_known(v4, t_153);
tn_str * t_155 = f_write_fx_write(t_154);
if (((uint8_t)!tn_streq(t_152, t_155))) {
static const struct { int32_t len; char d[69]; } s_156 = { 68, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,112,114,101,115,101,114,118,101,32,101,118,101,114,121,32,101,109,105,116,116,101,114,32,109,111,100,117,108,101,59,32,117,115,101,32,116,104,101,32,102,117,108,108,32,67,80,85,32,101,102,102,101,99,116,0 } };
return ((tn_str *)&s_156);
}
static const struct { int32_t len; char d[1]; } s_157 = { 0, { 0 } };
return ((tn_str *)&s_157);
}
static S_fx_effect_Effect * f__only_known(S_fx_effect_Emitter * v0, uint8_t v1) {
S_fx_effect_Effect * v2;
S_fx_effect_Emitter * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_effect_Effect * t_1 = f_effect_fx_effect();
v2 = t_1;
S_fx_effect_Emitter * t_2 = f_emitter_fx_effect(0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_3[] = { 0, 3, 656, 50, 0, 104, 8, 105, 16, 105, 24, 105, 32, 105, 40, 105, 48, 105, 56, 105, 64, 105, 72, 105, 80, 112, 88, 115, 96, 105, 104, 118, 112, 115, 120, 115, 128, 105, 136, 105, 144, 105, 152, 115, 160, 112, 168, 126, 176, 105, 184, 133, 192, 153, 200, 161, 208, 172, 216, 104, 224, 105, 232, 105, 240, 105, 248, 105, 256, 105, 264, 115, 272, 112, 280, 112, 288, 112, 296, 105, 304, 105, 312, 179, 320, 186, 328, 205, 336, 214, 344, 223, 352, 179, 360, 105, 368, 105, 376, 228, 384, 228, 392, 231, 1, 3, 24, 2, 0, 112, 8, 112, 2, 8, 0, 2, 20, 0, 2, 8, 121, 3, 24, 1, 0, 105, 3, 64, 2, 0, 105, 8, 112, 3, 72, 3, 0, 142, 8, 145, 16, 104, 2, 24, 0, 3, 32, 1, 0, 150, 2, 4, 0, 2, 8, 156, 3, 21, 1, 0, 104, 3, 74, 4, 0, 112, 8, 115, 16, 115, 24, 104, 3, 56, 2, 0, 112, 8, 112, 3, 17, 2, 0, 105, 8, 112, 3, 80, 8, 0, 105, 8, 105, 16, 105, 24, 105, 32, 105, 40, 105, 48, 105, 56, 105, 3, 27, 3, 0, 105, 8, 105, 16, 105, 3, 26, 3, 0, 105, 8, 105, 16, 105, 3, 10, 1, 0, 105, 2, 8, 104, 3, 29, 1, 0, 236, 2, 8, 239, 3, 16, 0 };
#else
static const int32_t D_3[] = { 0, 3, 456, 50, 4, 104, 36, 105, 40, 105, 44, 105, 52, 105, 56, 105, 60, 105, 64, 105, 68, 105, 108, 105, 116, 112, 120, 115, 128, 105, 144, 118, 148, 115, 152, 115, 172, 105, 176, 105, 180, 105, 184, 115, 188, 112, 192, 126, 200, 105, 228, 133, 232, 153, 236, 161, 240, 172, 256, 104, 300, 105, 304, 105, 308, 105, 312, 105, 316, 105, 320, 115, 324, 112, 328, 112, 332, 112, 336, 105, 340, 105, 344, 179, 348, 186, 352, 205, 356, 214, 364, 223, 368, 179, 380, 105, 384, 105, 396, 228, 432, 228, 436, 231, 1, 3, 16, 2, 8, 112, 12, 112, 2, 8, 0, 2, 20, 0, 2, 4, 121, 3, 20, 1, 4, 105, 3, 56, 2, 0, 105, 48, 112, 3, 60, 3, 24, 142, 48, 145, 52, 104, 2, 24, 0, 3, 24, 1, 20, 150, 2, 4, 0, 2, 4, 156, 3, 17, 1, 4, 104, 3, 58, 4, 8, 112, 12, 115, 16, 115, 20, 104, 3, 44, 2, 32, 112, 36, 112, 3, 9, 2, 0, 105, 4, 112, 3, 48, 8, 0, 105, 4, 105, 8, 105, 12, 105, 16, 105, 20, 105, 36, 105, 40, 105, 3, 15, 3, 0, 105, 4, 105, 8, 105, 3, 14, 3, 0, 105, 4, 105, 8, 105, 3, 8, 1, 0, 105, 2, 4, 104, 3, 25, 1, 0, 236, 2, 4, 239, 3, 16, 0 };
#endif
S_fx_effect_Emitter * t_4 = tn_keep_made(t_2, ks, D_3);
v3 = t_4;
int32_t t_5 = v0->f10;
v3->f10 = t_5;
S_fx_effect_Range * t_6 = v0->f16;
v3->f16 = t_6;
S_fx_effect_Range * t_7 = v0->f17;
v3->f17 = t_7;
S_fx_effect_Range * t_8 = v0->f18;
v3->f18 = t_8;
v3->f22 = (0.0f);
S_fx_effect_Triple t_9 = v0->f25;
v3->f25 = t_9;
S_fx_effect_Range * t_10 = v0->f26;
v3->f26 = t_10;
tn_arr * t_11 = v0->f28;
v3->f28 = t_11;
tn_arr * t_12 = v0->f29;
v3->f29 = t_12;
if (v1) {
S_fx_effect_Collision * t_13 = v0->f54;
v3->f54 = t_13;
}
tn_arr * t_14 = v2->f0;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_14->len == t_14->cap, 0)) tn_grow_in(t_14, 8, ks);
#else
if (__builtin_expect(t_14->len == t_14->cap, 0)) tn_grow_in(t_14, 4, ks);
#endif
((S_fx_effect_Emitter * *)t_14->p)[t_14->len++] = v3;
return v2;
}
static inline uint8_t f__in_graph_on_card(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static tn_str * f_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
uint8_t v7;
uint8_t v8;
uint8_t v9;
uint8_t v10;
int32_t v11;
v7 = ((v2 & 128) != 0);
v8 = ((v2 & 1024) != 0);
int64_t t_1 = (int64_t)5;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993384, t_1, v3->len);
float t_2 = ((float *)v3->p)[t_1];
v9 = ((uint8_t)tn_lt_f32((0.0f), t_2));
v10 = ((v2 & 8) != 0);
uint8_t t_3 = ((v2 & 256) == 0);
if (!t_3) {
uint8_t t_4 = v7;
if (t_4) {
uint8_t t_5 = (!v8);
if (!t_5) {
t_5 = ((v2 & ((32 | 1) | 2)) != 0);
}
t_4 = t_5;
}
t_3 = t_4;
}
if (t_3) {
static const struct { int32_t len; char d[67]; } s_6 = { 66, { 86,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,115,32,114,101,113,117,105,114,101,32,100,101,100,105,99,97,116,101,100,32,71,80,85,32,109,97,116,101,114,105,97,108,32,97,110,100,32,82,101,113,117,105,114,101,71,112,117,0 } };
return ((tn_str *)&s_6);
}
uint8_t t_7 = (v0 == INT64_C(0));
if (!t_7) {
t_7 = (v0 > INT64_C(262144));
}
if (t_7) {
static const struct { int32_t len; char d[55]; } s_8 = { 54, { 71,80,85,32,101,109,105,116,116,101,114,32,99,97,112,97,99,105,116,121,32,101,120,99,101,101,100,115,32,97,108,108,111,99,97,116,105,111,110,32,115,97,102,101,116,121,32,99,101,105,108,105,110,103,0 } };
return ((tn_str *)&s_8);
}
uint8_t t_9 = (v1 == INT64_C(0));
if (!t_9) {
t_9 = (v1 > INT64_C(64));
}
if (t_9) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 71,80,85,32,101,109,105,116,116,101,114,32,98,117,114,115,116,32,109,117,115,116,32,98,101,32,49,46,46,54,52,0 } };
return ((tn_str *)&s_10);
}
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993389, t_11, v3->len);
float t_12 = ((float *)v3->p)[t_11];
uint8_t t_13 = f__in_graph_on_card(t_12, (0.01f), (60.0f));
if ((!t_13)) {
static const struct { int32_t len; char d[17]; } s_14 = { 16, { 105,110,118,97,108,105,100,32,108,105,102,101,116,105,109,101,0 } };
return ((tn_str *)&s_14);
}
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993390, t_15, v3->len);
float t_16 = ((float *)v3->p)[t_15];
uint8_t t_17 = f__in_graph_on_card(t_16, (0.0f), (500.0f));
if ((!t_17)) {
static const struct { int32_t len; char d[14]; } s_18 = { 13, { 105,110,118,97,108,105,100,32,115,112,101,101,100,0 } };
return ((tn_str *)&s_18);
}
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993391, t_19, v3->len);
float t_20 = ((float *)v3->p)[t_19];
uint8_t t_21 = ((uint8_t)tn_lt_f32((0.0f), t_20));
if (t_21) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993391, t_22, v3->len);
float t_23 = ((float *)v3->p)[t_22];
t_21 = (t_23 <= (100.0f));
}
if ((!t_21)) {
static const struct { int32_t len; char d[13]; } s_24 = { 12, { 105,110,118,97,108,105,100,32,115,105,122,101,0 } };
return ((tn_str *)&s_24);
}
int64_t t_25 = (int64_t)3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993392, t_25, v3->len);
float t_26 = ((float *)v3->p)[t_25];
uint8_t t_27 = f__in_graph_on_card(t_26, (-1000.0f), (1000.0f));
if ((!t_27)) {
static const struct { int32_t len; char d[16]; } s_28 = { 15, { 105,110,118,97,108,105,100,32,103,114,97,118,105,116,121,0 } };
return ((tn_str *)&s_28);
}
int64_t t_29 = (int64_t)4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993393, t_29, v3->len);
float t_30 = ((float *)v3->p)[t_29];
uint8_t t_31 = f__in_graph_on_card(t_30, (0.0f), (50.0f));
if ((!t_31)) {
static const struct { int32_t len; char d[13]; } s_32 = { 12, { 105,110,118,97,108,105,100,32,100,114,97,103,0 } };
return ((tn_str *)&s_32);
}
uint8_t t_33 = f_sound_sizes(v4);
uint8_t t_34 = (!t_33);
if (!t_34) {
uint8_t t_35 = f_sound_colours(v5);
t_34 = (!t_35);
}
uint8_t t_36 = t_34;
if (!t_36) {
uint8_t t_37 = f_sound_drags(v6);
t_36 = (!t_37);
}
uint8_t t_38 = t_36;
if (!t_38) {
uint8_t t_39 = ((v2 & 2048) == 0);
if (t_39) {
int32_t t_40 = v5->len;
t_39 = (t_40 > 0);
}
t_38 = t_39;
}
if (t_38) {
static const struct { int32_t len; char d[36]; } s_41 = { 35, { 105,110,118,97,108,105,100,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,108,101,103,97,99,121,32,99,117,114,118,101,115,0 } };
return ((tn_str *)&s_41);
}
int32_t t_42 = v4->len;
uint8_t t_43 = (t_42 > 0);
if (!t_43) {
t_43 = ((v2 & 2048) != 0);
}
uint8_t t_44 = t_43;
if (!t_44) {
int32_t t_45 = v6->len;
t_44 = (t_45 > 0);
}
uint8_t t_46 = t_44;
if (t_46) {
uint8_t t_47 = ((v2 & ((128 | 4096) | 512)) != 0);
if (!t_47) {
t_47 = v10;
}
uint8_t t_48 = t_47;
if (!t_48) {
t_48 = v9;
}
t_46 = t_48;
}
if (t_46) {
static const struct { int32_t len; char d[68]; } s_49 = { 67, { 108,101,103,97,99,121,32,99,117,114,118,101,115,32,114,101,113,117,105,114,101,32,105,110,100,101,112,101,110,100,101,110,116,32,110,111,110,45,99,111,108,108,105,100,105,110,103,32,98,105,108,108,98,111,97,114,100,32,112,97,114,116,105,99,108,101,115,0 } };
return ((tn_str *)&s_49);
}
if ((v1 > v0)) {
static const struct { int32_t len; char d[34]; } s_50 = { 33, { 111,110,101,32,98,117,114,115,116,32,101,120,99,101,101,100,115,32,97,118,97,105,108,97,98,108,101,32,115,108,111,116,115,0 } };
return ((tn_str *)&s_50);
}
int32_t t_51 = (6 + 3);
int64_t l_52 = v3->len; void *d_52 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 6, t_51, l_52), 1, 1.0)) {
for (v11 = 6; v11 < t_51; v11++) { 
float t_53 = ((float *)d_52)[(int64_t)v11];
uint8_t t_54 = f__in_graph_on_card(t_53, (-1000000.0f), (1000000.0f));
if ((!t_54)) {
static const struct { int32_t len; char d[34]; } s_55 = { 33, { 105,110,118,97,108,105,100,32,97,110,97,108,121,116,105,99,32,115,112,104,101,114,101,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_55);
}
}
} else {
for (v11 = 6; v11 < t_51; v11++) { 
int64_t t_56 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_52, 0)) tn_panic(1, 16793993399, t_56, l_52);
float t_57 = ((float *)d_52)[t_56];
uint8_t t_58 = f__in_graph_on_card(t_57, (-1000000.0f), (1000000.0f));
if ((!t_58)) {
static const struct { int32_t len; char d[34]; } s_59 = { 33, { 105,110,118,97,108,105,100,32,97,110,97,108,121,116,105,99,32,115,112,104,101,114,101,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_59);
}
}

}

int64_t t_60 = (int64_t)5;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993400, t_60, v3->len);
float t_61 = ((float *)v3->p)[t_60];
uint8_t t_62 = f__in_graph_on_card(t_61, (0.0f), (10000.0f));
uint8_t t_63 = (!t_62);
if (!t_63) {
int64_t t_64 = (int64_t)9;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993400, t_64, v3->len);
float t_65 = ((float *)v3->p)[t_64];
uint8_t t_66 = f__in_graph_on_card(t_65, (0.0f), (2.0f));
t_63 = (!t_66);
}
uint8_t t_67 = t_63;
if (!t_67) {
int64_t t_68 = (int64_t)10;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993400, t_68, v3->len);
float t_69 = ((float *)v3->p)[t_68];
uint8_t t_70 = f__in_graph_on_card(t_69, (0.0f), (1.0f));
t_67 = (!t_70);
}
uint8_t t_71 = t_67;
if (!t_71) {
int64_t t_72 = (int64_t)11;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993400, t_72, v3->len);
float t_73 = ((float *)v3->p)[t_72];
uint8_t t_74 = f__in_graph_on_card(t_73, (0.0f), (10.0f));
t_71 = (!t_74);
}
if (t_71) {
static const struct { int32_t len; char d[34]; } s_75 = { 33, { 105,110,118,97,108,105,100,32,97,110,97,108,121,116,105,99,32,115,112,104,101,114,101,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_75);
}
uint8_t t_76 = ((v2 & 4096) != 0);
if (t_76) {
uint8_t t_77 = (!v8);
if (!t_77) {
t_77 = v10;
}
uint8_t t_78 = t_77;
if (!t_78) {
t_78 = v9;
}
uint8_t t_79 = t_78;
if (!t_79) {
t_79 = ((v2 & 4) != 0);
}
t_76 = t_79;
}
if (t_76) {
static const struct { int32_t len; char d[70]; } s_80 = { 69, { 100,101,112,116,104,32,99,111,108,108,105,115,105,111,110,32,114,101,113,117,105,114,101,115,32,110,97,116,105,118,101,32,82,101,113,117,105,114,101,71,112,117,32,97,110,100,32,110,111,32,115,116,97,116,105,99,47,86,77,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_80);
}
uint8_t t_81 = ((v2 & 16) == 0);
if (!t_81) {
uint8_t t_82 = v10;
if (t_82) {
t_82 = v9;
}
t_81 = t_82;
}
if (t_81) {
static const struct { int32_t len; char d[38]; } s_83 = { 37, { 105,110,118,97,108,105,100,32,111,114,32,99,111,109,98,105,110,101,100,32,115,116,97,116,105,99,32,83,68,70,32,118,111,108,117,109,101,0 } };
return ((tn_str *)&s_83);
}
static const struct { int32_t len; char d[1]; } s_84 = { 0, { 0 } };
return ((tn_str *)&s_84);
}
static inline float f__at_graph_on_card(tn_arr * v0, int32_t v1, int32_t v2, float v3, float v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t t_1 = v0->len;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 16793993408, 0, 0);
v5 = (t_1 / v1);
if ((v5 == 0)) {
return v4;
}
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16793993410, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
if ((v3 <= t_3)) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16793993410, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
return t_5;
}
int32_t t_6 = v5;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
{
for (v6 = 1; v6 < t_6; v6++) { 
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow((v6 - 1), v1, &t_8), 0)) tn_panic(217, 16793993412, 0, 0);
v7 = t_8;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v6, v1, &t_9), 0)) tn_panic(217, 16793993413, 0, 0);
v8 = t_9;
int64_t t_10 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 16793993414, t_10, l_7);
float t_11 = ((float *)d_7)[t_10];
if (((uint8_t)tn_lt_f32(v3, t_11))) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, v2, &t_12), 0)) tn_panic(217, 16793993414, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_7, 0)) tn_panic(1, 16793993414, t_13, l_7);
float t_14 = ((float *)d_7)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v8, v2, &t_15), 0)) tn_panic(217, 16793993414, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_7, 0)) tn_panic(1, 16793993414, t_16, l_7);
float t_17 = ((float *)d_7)[t_16];
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v7, v2, &t_18), 0)) tn_panic(217, 16793993414, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_7, 0)) tn_panic(1, 16793993414, t_19, l_7);
float t_20 = ((float *)d_7)[t_19];
int64_t t_21 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_7, 0)) tn_panic(1, 16793993414, t_21, l_7);
float t_22 = ((float *)d_7)[t_21];
int64_t t_23 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_7, 0)) tn_panic(1, 16793993414, t_23, l_7);
float t_24 = ((float *)d_7)[t_23];
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_7, 0)) tn_panic(1, 16793993414, t_25, l_7);
float t_26 = ((float *)d_7)[t_25];
float t_27 = tn_max_f32((1e-6f), (t_24 - t_26));
return (t_14 + ((t_17 - t_20) * ((v3 - t_22) / t_27)));
}
}

}

int32_t t_28; if (__builtin_expect(__builtin_mul_overflow((v5 - 1), v1, &t_28), 0)) tn_panic(217, 16793993416, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, v2, &t_29), 0)) tn_panic(217, 16793993416, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 16793993416, t_30, v0->len);
float t_31 = ((float *)v0->p)[t_30];
return t_31;
}
static tn_arr * f_curves_graph_on_card(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
float v5;
int32_t v6;
float v7;
uint8_t t_1 = f_sound_sizes(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f_sound_colours(v1);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f_sound_drags(v2);
t_4 = (!t_5);
}
if (t_4) {
tn_arr * t_6 = tn_del_arr_new(0, 0, 4, 5139, 16793993421);
return t_6;
}
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5139, 16793993422);
v3 = t_7;
{
for (v4 = 0; v4 < 32; v4++) { 
v5 = (((float)v4) / ((float)(32 - 1)));
float t_8 = f__at_graph_on_card(v0, 2, 1, v5, (1.0f));
tn_del_alive(v3, 0, 16793993425);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = t_8;
{
for (v6 = 1; v6 < 5; v6++) { 
float t_9 = f__at_graph_on_card(v1, 5, v6, v5, (1.0f));
tn_del_alive(v3, 0, 16793993426);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = t_9;
}

}

}

}

int32_t t_10 = v2->len;
int64_t t_11 = ((int64_t)t_10);
int64_t t_12 = INT64_C(2);
double t_13 = f_f32_from_bits(((uint64_t)(t_11 / t_12)));
tn_del_alive(v3, 0, 16793993428);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = ((float)t_13);
tn_arr * t_14 = v2;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) { 
v7 = ((float *)t_14->p)[it_14];
tn_del_alive(v3, 0, 16793993429);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = v7;
}


return v3;
}
static inline int32_t f__source_graph_on_card(tn_str * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = v0;
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 97,103,101,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 108,105,102,101,116,105,109,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 114,97,110,100,111,109,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 122,101,114,111,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
int32_t t_7 = 0;
tn_release(mark); tn_del_out(dr_1); return t_7;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
int32_t t_8 = 1;
tn_release(mark); tn_del_out(dr_1); return t_8;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
int32_t t_9 = 2;
tn_release(mark); tn_del_out(dr_1); return t_9;
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
int32_t t_10 = 3;
tn_release(mark); tn_del_out(dr_1); return t_10;
} else
if (1) {
} else
__builtin_unreachable();
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v1 = 0; v1 < 8; v1++) { tn_release(m_11); tn_del_round(dr_12);
static const struct { int32_t len; char d[10]; } s_13 = { 9, { 97,116,116,114,105,98,117,116,101,0 } };
_Alignas(8) char b_14[72];
tn_str * t_15 = tn_str_int_at(b_14, v1);
tn_str * t_16 = tn_concat(((tn_str *)&s_13), t_15);
if (((uint8_t)tn_streq(v0, t_16))) {
int32_t t_17 = (4 + v1);
tn_release(mark); tn_del_out(dr_1); return t_17;
}
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 112,97,114,97,109,0 } };
_Alignas(8) char b_19[72];
tn_str * t_20 = tn_str_int_at(b_19, v1);
tn_str * t_21 = tn_concat(((tn_str *)&s_18), t_20);
if (((uint8_t)tn_streq(v0, t_21))) {
int32_t t_22 = (12 + v1);
tn_release(mark); tn_del_out(dr_1); return t_22;
}
}
tn_release(m_11); tn_del_round(dr_12);
}
 tn_del_out(dr_12);
int32_t t_23 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_23;
}
static tn_str * f_look_fault(S_game_rows_Doc * v0, uint8_t v1, tn_arr * v2) {
tn_arr * v3;
S_game_rows_At v4;
S_game_rows_At v5;
S_game_rows_At v6;
int32_t v7;
S_game_rows_At v8;
S_game_rows_At v9;
tn_str * v10;
tn_arr * v11;
int32_t v12;
tn_arr * v13;
int32_t v14;
tn_str * v15;
tn_arr * t_1 = f_list_of_game_rows(v0, ((S_game_rows_At){ .f0 = 0 }));
v3 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993457, t_2, v3->len);
S_game_rows_At t_3 = ((S_game_rows_At *)v3->p)[t_2];
v4 = t_3;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 16793993458, t_4, v3->len);
S_game_rows_At t_5 = ((S_game_rows_At *)v3->p)[t_4];
v5 = t_5;
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 118,101,114,115,105,111,110,0 } };
S_game_rows_At t_7 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_6));
int32_t t_8 = f__whole_graph_on_card(v0, t_7);
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 100,111,109,97,105,110,0 } };
S_game_rows_At t_11 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_10));
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
tn_str * t_13 = f_word_game_rows(v0, t_11, ((tn_str *)&s_12));
static const struct { int32_t len; char d[9]; } s_14 = { 8, { 112,97,114,116,105,99,108,101,0 } };
t_9 = ((uint8_t)!tn_streq(t_13, ((tn_str *)&s_14)));
}
if (t_9) {
static const struct { int32_t len; char d[59]; } s_15 = { 58, { 71,80,85,32,109,97,116,101,114,105,97,108,32,110,101,101,100,115,32,97,32,112,97,114,116,105,99,108,101,45,100,111,109,97,105,110,32,115,104,97,100,101,114,71,114,97,112,104,32,118,101,114,115,105,111,110,32,49,0 } };
return ((tn_str *)&s_15);
}
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 110,111,100,101,115,0 } };
S_game_rows_At t_17 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_16));
v6 = t_17;
int32_t t_18;
int32_t t_19 = f_kind_of_game_rows(v0, v6);
uint8_t t_20 = (t_19 == 4);
switch (t_20) {
case INT64_C(1):
{
tn_arr * t_21 = v0->f2;
int32_t t_22 = v6.f0;
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16793993463, t_23, t_21->len);
int32_t t_24 = ((S_game_data_TextSpot *)t_21->p)[t_23].f3;
t_18 = t_24;
break;
}
default: {
t_18 = 0;
break;
}
}
v7 = t_18;
uint8_t t_25 = (v7 == 0);
if (!t_25) {
t_25 = (v7 > 32);
}
if (t_25) {
static const struct { int32_t len; char d[54]; } s_26 = { 53, { 71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,32,115,117,112,112,111,114,116,115,32,49,46,46,51,50,32,112,117,114,101,32,102,114,97,103,109,101,110,116,32,110,111,100,101,115,0 } };
return ((tn_str *)&s_26);
}
static const struct { int32_t len; char d[8]; } s_27 = { 7, { 111,117,116,112,117,116,115,0 } };
S_game_rows_At t_28 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_27));
v8 = t_28;
int32_t t_29 = f_kind_of_game_rows(v0, v8);
uint8_t t_30 = (t_29 != 5);
if (!t_30) {
tn_arr * t_31 = v0->f2;
int32_t t_32 = v8.f0;
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16793993466, t_33, t_31->len);
int32_t t_34 = ((S_game_data_TextSpot *)t_31->p)[t_33].f3;
t_30 = (t_34 != 1);
}
uint8_t t_35 = t_30;
if (!t_35) {
static const struct { int32_t len; char d[6]; } s_36 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_37 = f_value_of_game_rows(v0, v8, ((tn_str *)&s_36));
int32_t t_38 = f_kind_of_game_rows(v0, t_37);
t_35 = (t_38 != 3);
}
if (t_35) {
static const struct { int32_t len; char d[53]; } s_39 = { 52, { 71,80,85,32,109,97,116,101,114,105,97,108,32,115,117,112,112,111,114,116,115,32,111,110,108,121,32,116,104,101,32,102,114,97,103,109,101,110,116,32,99,111,108,111,114,32,111,117,116,112,117,116,0 } };
return ((tn_str *)&s_39);
}
tn_arr * t_40 = f_list_of_game_rows(v0, v6);
tn_arr * t_41 = t_40;
int32_t t_42 = t_41->len;
char *m_43 = tn_mark();
int64_t dr_44 = tn_del_in();
for (int64_t it_41 = 0; it_41 < t_42; it_41++) { tn_release(m_43); tn_del_round(dr_44);
v9 = ((S_game_rows_At *)t_41->p)[it_41];
static const struct { int32_t len; char d[3]; } s_45 = { 2, { 111,112,0 } };
S_game_rows_At t_46 = f_value_of_game_rows(v0, v9, ((tn_str *)&s_45));
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
tn_str * t_48 = f_word_game_rows(v0, t_46, ((tn_str *)&s_47));
v10 = t_48;
static const struct { int32_t len; char d[1]; } s_49 = { 0, { 0 } };
uint8_t t_50 = ((uint8_t)tn_streq(v10, ((tn_str *)&s_49)));
if (!t_50) {
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 32,0 } };
uint8_t t_52 = tn_find(v10, ((tn_str *)&s_51)) >= 0;
t_50 = t_52;
}
uint8_t t_53 = t_50;
if (!t_53) {
static const struct { int32_t len; char d[195]; } s_54 = { 194, { 32,99,111,110,115,116,97,110,116,32,112,97,114,97,109,101,116,101,114,32,105,110,112,117,116,32,117,118,32,116,101,120,116,117,114,101,32,118,101,114,116,101,120,67,111,108,111,114,32,112,97,114,116,105,99,108,101,65,103,101,32,112,97,114,116,105,99,108,101,76,105,102,101,116,105,109,101,32,112,97,114,116,105,99,108,101,65,103,101,48,49,32,112,97,114,116,105,99,108,101,82,97,110,100,111,109,32,97,100,100,32,115,117,98,116,114,97,99,116,32,109,117,108,116,105,112,108,121,32,109,105,110,32,109,97,120,32,99,108,97,109,112,32,111,110,101,77,105,110,117,115,32,109,105,120,32,114,101,100,32,103,114,101,101,110,32,98,108,117,101,32,97,108,112,104,97,32,99,111,109,98,105,110,101,32,115,101,116,65,108,112,104,97,32,0 } };
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 32,0 } };
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 32,0 } };
tn_str * t_57 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_55), v10, ((tn_str *)&s_56) }, 3);
uint8_t t_58 = tn_find(((tn_str *)&s_54), t_57) >= 0;
t_53 = (!t_58);
}
if (t_53) {
static const struct { int32_t len; char d[43]; } s_59 = { 42, { 71,80,85,32,109,97,116,101,114,105,97,108,32,100,111,101,115,32,110,111,116,32,115,117,112,112,111,114,116,32,103,114,97,112,104,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 39,0 } };
tn_str * t_61 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), v10, ((tn_str *)&s_60) }, 3);
tn_str * t_62 = t_61;
tn_del_out(dr_44);
return t_62;
}
static const struct { int32_t len; char d[15]; } s_63 = { 14, { 112,97,114,116,105,99,108,101,82,97,110,100,111,109,0 } };
uint8_t t_64 = ((uint8_t)tn_streq(v10, ((tn_str *)&s_63)));
if (t_64) {
int32_t t_65 = f_kind_of_game_rows(v0, v5);
t_64 = (t_65 == 0);
}
if (t_64) {
static const struct { int32_t len; char d[68]; } s_66 = { 67, { 71,80,85,32,109,97,116,101,114,105,97,108,32,110,101,101,100,115,32,101,120,112,108,105,99,105,116,32,103,114,97,112,104,73,110,112,117,116,115,32,102,111,114,32,116,104,101,32,112,97,114,116,105,99,108,101,82,97,110,100,111,109,32,108,97,110,101,0 } };
tn_str * t_67 = ((tn_str *)&s_66);
tn_del_out(dr_44);
return t_67;
}
}
tn_release(m_43); tn_del_round(dr_44);
 tn_del_out(dr_44);
tn_arr * t_68 = tn_del_arr_new(0, 4, 4, 5136, 16793993474);
((int32_t *)t_68->p)[0] = 0;
((int32_t *)t_68->p)[1] = 1;
((int32_t *)t_68->p)[2] = 3;
((int32_t *)t_68->p)[3] = 3;
v11 = t_68;
int64_t l_69 = v2->len; void *d_69 = (void *)v2->p;
int64_t l_70 = v11->len; void *d_70 = (void *)v11->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 4, l_69) && tn_fits(INT64_C(0), 0, 4, l_70), 1, 1.0)) {
for (v12 = 0; v12 < 4; v12++) { 
int64_t t_71 = (int64_t)v12;
int32_t t_72 = ((int32_t *)d_70)[(int64_t)v12];
((int32_t *)d_69)[t_71] = t_72;
}
} else {
for (v12 = 0; v12 < 4; v12++) { 
int64_t t_73 = (int64_t)v12;
int64_t t_74 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_70, 0)) tn_panic(1, 16793993475, t_74, l_70);
int32_t t_75 = ((int32_t *)d_70)[t_74];
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_69, 0)) tn_panic(1, 16793993475, t_73, l_69);
((int32_t *)d_69)[t_73] = t_75;
}

}

int32_t t_76 = f_kind_of_game_rows(v0, v5);
if ((t_76 == 0)) {
static const struct { int32_t len; char d[1]; } s_77 = { 0, { 0 } };
return ((tn_str *)&s_77);
}
tn_arr * t_78;
int32_t t_79 = f_kind_of_game_rows(v0, v5);
uint8_t t_80 = (t_79 == 4);
switch (t_80) {
case INT64_C(1):
{
tn_arr * t_81 = f_list_of_game_rows(v0, v5);
t_78 = t_81;
break;
}
default: {
tn_arr * t_82 = tn_arr_new(0, sizeof(S_game_rows_At), 16793993477);
t_78 = t_82;
break;
}
}
v13 = t_78;
int32_t t_83 = v13->len;
if ((t_83 != 4)) {
static const struct { int32_t len; char d[62]; } s_84 = { 61, { 71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,73,110,112,117,116,115,32,114,101,113,117,105,114,101,115,32,101,120,97,99,116,108,121,32,102,111,117,114,32,115,111,117,114,99,101,32,115,116,114,105,110,103,115,0 } };
return ((tn_str *)&s_84);
}
int64_t l_85 = v13->len; void *d_85 = (void *)v13->p;
int64_t l_86 = v2->len; void *d_86 = (void *)v2->p;
char *m_87 = tn_mark();
int64_t dr_88 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 4, l_85) && tn_fits(INT64_C(0), 0, 4, l_86), 1, 1.0)) {
for (v14 = 0; v14 < 4; v14++) { tn_release(m_87); tn_del_round(dr_88);
S_game_rows_At t_89 = ((S_game_rows_At *)d_85)[(int64_t)v14];
int32_t t_90 = f_kind_of_game_rows(v0, t_89);
if ((t_90 != 3)) {
static const struct { int32_t len; char d[37]; } s_91 = { 36, { 71,80,85,32,109,97,116,101,114,105,97,108,32,115,111,117,114,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_92 = ((tn_str *)&s_91);
tn_del_out(dr_88);
return t_92;
}
int64_t t_93 = (int64_t)v14;
int32_t t_94 = ((S_game_rows_At *)d_85)[t_93].f0;
tn_str * t_95 = f_text_of_game_rows(v0, t_94);
v15 = t_95;
int64_t t_96 = (int64_t)v14;
int32_t t_97 = f__source_graph_on_card(v15);
((int32_t *)d_86)[t_96] = t_97;
int32_t t_98 = ((int32_t *)d_86)[(int64_t)v14];
uint8_t t_99 = (t_98 == 2);
if (t_99) {
t_99 = (!v1);
}
if (t_99) {
static const struct { int32_t len; char d[59]; } s_100 = { 58, { 115,116,97,98,108,101,32,112,97,114,116,105,99,108,101,32,114,97,110,100,111,109,32,115,111,117,114,99,101,32,105,115,32,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,32,105,110,32,71,80,85,32,86,77,0 } };
tn_str * t_101 = ((tn_str *)&s_100);
tn_del_out(dr_88);
return t_101;
}
int32_t t_102 = ((int32_t *)d_86)[(int64_t)v14];
if ((t_102 < 0)) {
static const struct { int32_t len; char d[39]; } s_103 = { 38, { 117,110,115,117,112,112,111,114,116,101,100,32,71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,32,105,110,112,117,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_104 = { 1, { 39,0 } };
tn_str * t_105 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_103), v15, ((tn_str *)&s_104) }, 3);
tn_str * t_106 = t_105;
tn_del_out(dr_88);
return t_106;
}
}
} else {
for (v14 = 0; v14 < 4; v14++) { tn_release(m_87); tn_del_round(dr_88);
int64_t t_107 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_85, 0)) tn_panic(1, 16793993480, t_107, l_85);
S_game_rows_At t_108 = ((S_game_rows_At *)d_85)[t_107];
int32_t t_109 = f_kind_of_game_rows(v0, t_108);
if ((t_109 != 3)) {
static const struct { int32_t len; char d[37]; } s_110 = { 36, { 71,80,85,32,109,97,116,101,114,105,97,108,32,115,111,117,114,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_111 = ((tn_str *)&s_110);
tn_del_out(dr_88);
return t_111;
}
int64_t t_112 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)l_85, 0)) tn_panic(1, 16793993481, t_112, l_85);
int32_t t_113 = ((S_game_rows_At *)d_85)[t_112].f0;
tn_str * t_114 = f_text_of_game_rows(v0, t_113);
v15 = t_114;
int64_t t_115 = (int64_t)v14;
int32_t t_116 = f__source_graph_on_card(v15);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)l_86, 0)) tn_panic(1, 16793993482, t_115, l_86);
((int32_t *)d_86)[t_115] = t_116;
int64_t t_117 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_86, 0)) tn_panic(1, 16793993483, t_117, l_86);
int32_t t_118 = ((int32_t *)d_86)[t_117];
uint8_t t_119 = (t_118 == 2);
if (t_119) {
t_119 = (!v1);
}
if (t_119) {
static const struct { int32_t len; char d[59]; } s_120 = { 58, { 115,116,97,98,108,101,32,112,97,114,116,105,99,108,101,32,114,97,110,100,111,109,32,115,111,117,114,99,101,32,105,115,32,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,32,105,110,32,71,80,85,32,86,77,0 } };
tn_str * t_121 = ((tn_str *)&s_120);
tn_del_out(dr_88);
return t_121;
}
int64_t t_122 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_86, 0)) tn_panic(1, 16793993484, t_122, l_86);
int32_t t_123 = ((int32_t *)d_86)[t_122];
if ((t_123 < 0)) {
static const struct { int32_t len; char d[39]; } s_124 = { 38, { 117,110,115,117,112,112,111,114,116,101,100,32,71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,32,105,110,112,117,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_125 = { 1, { 39,0 } };
tn_str * t_126 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_124), v15, ((tn_str *)&s_125) }, 3);
tn_str * t_127 = t_126;
tn_del_out(dr_88);
return t_127;
}
}
tn_release(m_87); tn_del_round(dr_88);
}
 tn_del_out(dr_88);
static const struct { int32_t len; char d[1]; } s_128 = { 0, { 0 } };
return ((tn_str *)&s_128);
}
static inline int32_t f__whole_graph_on_card(S_game_rows_Doc * v0, S_game_rows_At v1) {
double v2;
double t_1 = f_number_game_rows(v0, v1);
v2 = t_1;
int32_t t_2;
double t_3 = fabs(v2);
uint8_t t_4 = (t_3 < (2000000000.0));
switch (t_4) {
case INT64_C(1):
{
int32_t t_5 = tn_f2i32(v2);
t_2 = t_5;
break;
}
default: {
t_2 = 0;
break;
}
}
return t_2;
}
static inline int32_t f_choice_graph_on_card(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
int32_t v4;
uint8_t t_1 = v1;
if (t_1) {
t_1 = (v0 == 1);
}
if (t_1) {
return (-1);
}
int32_t t_2;
uint8_t t_3 = v1;
switch (t_3) {
case INT64_C(1):
{
t_2 = 3;
break;
}
default: {
t_2 = v0;
break;
}
}
v4 = t_2;
uint8_t t_4 = (!v2);
if (!t_4) {
t_4 = v3;
}
if (t_4) {
return v4;
}
int32_t t_5;
uint8_t t_6 = (v4 == 3);
switch (t_6) {
case INT64_C(1):
{
t_5 = (-2);
break;
}
default: {
t_5 = 1;
break;
}
}
return t_5;
}
static inline tn_str * f_choice_fault_graph_on_card(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 == (-1));
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[33]; } s_3 = { 32, { 86,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,115,32,114,101,113,117,105,114,101,32,71,80,85,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[80]; } s_4 = { 79, { 114,117,110,116,105,109,101,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,115,32,110,101,101,100,32,97,110,32,101,110,97,98,108,101,100,32,71,80,85,32,86,77,32,112,114,111,103,114,97,109,59,32,82,101,113,117,105,114,101,71,112,117,32,114,101,106,101,99,116,101,100,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
return t_1;
}
static tn_str * f__six_graph_on_card(float v0) {
tn_str * t_1;
uint8_t t_2 = (v0 == (0.0f));
if (t_2) {
t_2 = ((uint8_t)tn_lt_f32(((1.0f) / v0), (0.0f)));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 45,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
t_1 = ((tn_str *)&s_5);
break;
}
}
tn_str * t_6 = f_decimal_amounts(((double)v0), 6);
tn_str * t_7 = tn_concat(t_1, t_6);
return t_7;
}
static tn_str * f_card_name_graph_on_card(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6) {
tn_str * v7;
int64_t v8;
int32_t v9;
int own7 = 0;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 83,80,70,82,49,124,0 } };
v7 = ((tn_str *)&s_1);
own7 = 0;
tn_arr * t_2 = v2;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v8 = ((int64_t *)t_2->p)[it_2];
_Alignas(8) char b_4[72];
tn_str * t_5 = tn_str_int_at(b_4, v8);
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 124,0 } };
v7 = tn_append(v7, own7, t_5); own7 = 1;
v7 = tn_append(v7, own7, ((tn_str *)&s_6)); own7 = 1;
}


static const struct { int32_t len; char d[2]; } s_7 = { 1, { 10,0 } };
v7 = tn_append(v7, own7, v0); own7 = 1;
v7 = tn_append(v7, own7, ((tn_str *)&s_7)); own7 = 1;
v7 = tn_append(v7, own7, v1); own7 = 1;
if (v3) {
static const struct { int32_t len; char d[20]; } s_8 = { 19, { 10,97,108,108,111,99,97,116,111,114,61,111,119,110,101,100,45,118,50,0 } };
v7 = tn_append(v7, own7, ((tn_str *)&s_8)); own7 = 1;
}
int32_t t_9 = v4->len;
if ((t_9 > 0)) {
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 10,118,111,108,117,109,101,61,0 } };
int32_t t_11 = v4->len;
int64_t a_12 = 0, n_12 = tn_range_len(a_12, t_11, 16793993524);
#if __SIZEOF_POINTER__ == 8
tn_arr *t_12 = tn_arr_new(n_12, 8, 16793993524);
#else
tn_arr *t_12 = tn_arr_new(n_12, 4, 16793993524);
#endif
tn_str * *o_12 = t_12->p;
struct c_mesh_reduce_951 c_mesh_reduce_951 = { a_12, o_12, v5, v4 };
if (tn_par(w_mesh_reduce_857, &c_mesh_reduce_951, sizeof c_mesh_reduce_951, n_12, 0, 2)) {
} else {
for (int64_t i_12 = 0; i_12 < n_12; i_12++) {
v9 = a_12 + i_12;
tn_str * t_13;
uint8_t t_14 = (((v5 >> (v9 & 31)) & 1) != 0);
switch (t_14) {
case INT64_C(1):
{
int64_t t_15 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16793993524, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
int64_t t_17 = tn_f2i(t_16);
tn_str * t_18 = tn_str_int(t_17);
t_13 = t_18;
break;
}
default: {
int64_t t_19 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 16793993524, t_19, v4->len);
float t_20 = ((float *)v4->p)[t_19];
tn_str * t_21 = f__six_graph_on_card(t_20);
t_13 = t_21;
break;
}
}
o_12[i_12] = t_13;
}
}
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_join(t_12, ((tn_str *)&s_22));
v7 = tn_append(v7, own7, ((tn_str *)&s_10)); own7 = 1;
v7 = tn_append(v7, own7, t_23); own7 = 1;
}
if ((v6 >= INT64_C(0))) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 10,83,80,86,84,61,0 } };
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v6);
v7 = tn_append(v7, own7, ((tn_str *)&s_24)); own7 = 1;
v7 = tn_append(v7, own7, t_26); own7 = 1;
}
own7 = 0;
return v7;
}
static inline S_graph_on_card_Sums f__add_graph_on_card(S_graph_on_card_Sums v0, tn_arr * v1) {
uint64_t v2;
uint64_t v3;
int32_t v4;
uint64_t t_1 = v0.f0;
v2 = t_1;
uint64_t t_2 = v0.f1;
v3 = t_2;
tn_arr * t_3 = v1;
int32_t t_4 = t_3->len;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v4 = ((tn_u8 *)t_3->p)[it_3];
if (1) {
v2 = ((v2 ^ ((uint64_t)((int64_t)v4))) * UINT64_C(1099511628211));
v3 = ((v3 ^ ((uint64_t)((int64_t)v4))) * UINT64_C(14029467366897019727));
}
}


return ((S_graph_on_card_Sums){ .f0 = v2, .f1 = v3 });
}
static tn_str * f_fingerprint(tn_str * v0, tn_arr * v1) {
S_graph_on_card_Sums v2;
tn_arr * t_1 = f_bytes_of_game_data(v0);
S_graph_on_card_Sums t_2 = f__add_graph_on_card(((S_graph_on_card_Sums){ .f0 = UINT64_C(14695981039346656037), .f1 = UINT64_C(7809847782465536322) }), t_1);
S_graph_on_card_Sums t_3 = f__add_graph_on_card(t_2, v1);
v2 = t_3;
static const struct { int32_t len; char d[19]; } s_4 = { 18, { 83,80,70,82,49,45,102,105,110,103,101,114,112,114,105,110,116,124,0 } };
uint64_t t_5 = v2.f0;
tn_str * t_6 = tn_str_u64(t_5);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 124,0 } };
uint64_t t_8 = v2.f1;
tn_str * t_9 = tn_str_u64(t_8);
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_6, ((tn_str *)&s_7), t_9 }, 4);
return t_10;
}
static inline void * f__float_at_graph_play(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_graph_play(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void f__bring_graph_play(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline S_graph_play_Play * f_play_graph_play(void * v0) {
tn_arr * t_1 = tn_arr_fill(6, &(int64_t){ INT64_C(0) }, 8, 16810770535);
tn_arr * t_2 = tn_arr_fill(8, &(float){ (0.0f) }, 4, 16810770535);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(0, 8, 16810770535);
#else
tn_arr * t_3 = tn_arr_new(0, 4, 16810770535);
#endif
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 5136, 16810770535);
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 5139, 16810770535);
tn_arr * t_6 = tn_del_arr_new(0, 0, 4, 5139, 16810770535);
tn_arr * t_7 = tn_del_arr_new(0, 3, 4, 5136, 16810770535);
((int32_t *)t_7->p)[0] = 0;
((int32_t *)t_7->p)[1] = 0;
((int32_t *)t_7->p)[2] = 0;
tn_arr * t_8 = tn_del_arr_new(0, 0, 8, 5140, 16810770535);
tn_arr * t_9 = tn_del_arr_new(0, 1, 4, 5136, 16810770535);
((int32_t *)t_9->p)[0] = 0;
tn_arr * t_10 = tn_del_arr_new(0, 1, 4, 5136, 16810770535);
((int32_t *)t_10->p)[0] = 0;
S_graph_play_Play * t_11 = tn_alloc(sizeof(S_graph_play_Play));
t_11->f0 = v0;
t_11->f1 = t_1;
t_11->f2 = INT64_C(-1);
t_11->f3 = t_2;
t_11->f4 = t_3;
t_11->f5 = t_4;
t_11->f6 = t_5;
t_11->f7 = t_6;
t_11->f8 = t_7;
t_11->f9 = t_8;
t_11->f10 = t_9;
t_11->f11 = t_10;
return t_11;
}
static inline int64_t f__ask_graph_play(S_graph_play_Play * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, v1, v2, v3);
return t_2;
}
static void f__say_graph_play(S_graph_play_Play * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 1, 8, 5140, 16810770540);
((int64_t *)t_3->p)[0] = INT64_C(0);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f__refuse_graph_play(S_graph_play_Play * v0, tn_str * v1) {
f__say_graph_play(v0, v1);
return INT64_C(0);
}
static void f__keep_graph_play(S_graph_play_Play * v0, int64_t v1) {
int64_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770550, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4 = v0->f11;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16810770551, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
if ((t_6 >= 65536)) {
tn_arr * t_7 = v0->f9;
tn_arr * t_8 = v0->f10;
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16810770552, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16810770552, t_11, t_7->len);
int64_t t_12 = ((int64_t *)t_7->p)[t_11];
int64_t t_13 = f__ask_graph_play(v0, 12, v2, t_12);
tn_arr * t_14 = v0->f9;
tn_arr * t_15 = v0->f10;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16810770553, t_16, t_15->len);
int32_t t_17 = ((int32_t *)t_15->p)[t_16];
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16810770553, t_18, t_14->len);
((int64_t *)t_14->p)[t_18] = v1;
tn_arr * t_19 = v0->f10;
int64_t t_20 = (int64_t)0;
tn_arr * t_21 = v0->f10;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16810770554, t_22, t_21->len);
int32_t t_23 = ((int32_t *)t_21->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 16810770554, 0, 0);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16810770554, t_20, t_19->len);
((int32_t *)t_19->p)[t_20] = (t_24 % 65536);
return;
}
tn_arr * t_25 = v0->f11;
int64_t t_26 = (int64_t)0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16810770557, t_26, t_25->len);
int32_t t_27 = ((int32_t *)t_25->p)[t_26];
tn_arr * t_28 = v0->f9;
int32_t t_29 = t_28->len;
if ((t_27 < t_29)) {
tn_arr * t_30 = v0->f9;
tn_arr * t_31 = v0->f11;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16810770557, t_32, t_31->len);
int32_t t_33 = ((int32_t *)t_31->p)[t_32];
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16810770557, t_34, t_30->len);
((int64_t *)t_30->p)[t_34] = v1;
} else {
tn_arr * t_35 = v0->f9;
tn_del_alive(t_35, 0, 16810770557);
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow_in(t_35, 8, ks);
((int64_t *)t_35->p)[t_35->len++] = v1;
}
tn_arr * t_36 = v0->f11;
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16810770558, t_37, t_36->len);
int32_t t_38 = ((int32_t *)t_36->p)[t_37];
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 16810770558, 0, 0);
((int32_t *)t_36->p)[t_37] = t_39;
}
static void f__forget_graph_play(S_graph_play_Play * v0, uint8_t v1) {
int32_t v2;
if (v1) {
tn_arr * t_1 = v0->f11;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770562, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
int32_t t_4 = t_3;
{
for (v2 = 0; v2 < t_4; v2++) { 
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810770562, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
tn_arr * t_8 = v0->f9;
tn_arr * t_9 = v0->f10;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16810770562, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v2, &t_12), 0)) tn_panic(217, 16810770562, 0, 0);
int64_t t_13 = (int64_t)(t_12 % 65536);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16810770562, t_13, t_8->len);
int64_t t_14 = ((int64_t *)t_8->p)[t_13];
int64_t t_15 = f__ask_graph_play(v0, 12, t_7, t_14);
}

}

}
tn_arr * t_16 = v0->f11;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16810770563, t_17, t_16->len);
((int32_t *)t_16->p)[t_17] = 0;
tn_arr * t_18 = v0->f10;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16810770564, t_19, t_18->len);
((int32_t *)t_18->p)[t_19] = 0;
}
static void f_end_graph_play(S_graph_play_Play * v0) {
int32_t v1;
int32_t v2;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770568, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
f__forget_graph_play(v0, (t_3 == INT64_C(3)));
tn_arr *r_4 = v0->f3; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 8, l_4), 1, 1.0)) {
for (v1 = 0; v1 < 8; v1++) { 
int64_t t_5 = (int64_t)v1;
((float *)d_4)[t_5] = (0.0f);
}
} else {
for (v1 = 0; v1 < 8; v1++) { 
tn_arr * t_6 = v0->f3;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16810770569, t_7, t_6->len);
((float *)t_6->p)[t_7] = (0.0f);
}

}

for (;;) { 
tn_arr * t_8 = v0->f4;
int32_t t_9 = t_8->len;
if (!(t_9 > 0)) break;
tn_arr * t_10 = v0->f4;
if (__builtin_expect(t_10->len == 0, 0)) tn_panic(4, 16810770570, 0, 0);
S_graph_play_Named * t_11 = ((S_graph_play_Named * *)t_10->p)[--t_10->len];
}


for (;;) { 
tn_arr * t_12 = v0->f5;
int32_t t_13 = t_12->len;
if (!(t_13 > 0)) break;
tn_arr * t_14 = v0->f5;
if (__builtin_expect(t_14->len == 0, 0)) tn_panic(4, 16810770571, 0, 0);
int32_t t_15 = ((int32_t *)t_14->p)[--t_14->len];
}


for (;;) { 
tn_arr * t_16 = v0->f6;
int32_t t_17 = t_16->len;
if (!(t_17 > 0)) break;
tn_arr * t_18 = v0->f6;
if (__builtin_expect(t_18->len == 0, 0)) tn_panic(4, 16810770572, 0, 0);
float t_19 = ((float *)t_18->p)[--t_18->len];
}


for (;;) { 
tn_arr * t_20 = v0->f7;
int32_t t_21 = t_20->len;
if (!(t_21 > 0)) break;
tn_arr * t_22 = v0->f7;
if (__builtin_expect(t_22->len == 0, 0)) tn_panic(4, 16810770573, 0, 0);
float t_23 = ((float *)t_22->p)[--t_22->len];
}


tn_arr *r_24 = v0->f1; int64_t l_24 = r_24 ? r_24->len : 0; void *d_24 = r_24 ? r_24->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 6, l_24), 1, 1.0)) {
for (v2 = 0; v2 < 6; v2++) { 
int64_t t_25 = (int64_t)v2;
((int64_t *)d_24)[t_25] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 6; v2++) { 
tn_arr * t_26 = v0->f1;
int64_t t_27 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16810770574, t_27, t_26->len);
((int64_t *)t_26->p)[t_27] = INT64_C(0);
}

}

int64_t t_28 = f__ask_graph_play(v0, 6, INT64_C(1), INT64_C(0));
int64_t t_29 = f__ask_graph_play(v0, 7, INT64_C(1), INT64_C(0));
v0->f2 = INT64_C(-1);
}
static inline int64_t f__begin_graph_play(S_graph_play_Play * v0, int32_t v1) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770581, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = ((int64_t)v1);
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16810770582, t_4, t_3->len);
((int64_t *)t_3->p)[t_4] = INT64_C(1);
return INT64_C(1);
}
static inline int64_t f_start_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2) {
if ((v1 == 1)) {
static const struct { int32_t len; char d[24]; } s_1 = { 23, { 67,80,85,32,101,120,112,108,105,99,105,116,108,121,32,115,101,108,101,99,116,101,100,0 } };
f__say_graph_play(v0, ((tn_str *)&s_1));
} else {
if (((v2 & 1) == 0)) {
int64_t t_2 = f__ask_graph_play(v0, 2, INT64_C(0), INT64_C(0));
} else {
uint8_t t_3 = ((v2 & 2) == 0);
if (!t_3) {
int64_t t_4 = f__ask_graph_play(v0, 5, INT64_C(0), INT64_C(0));
t_3 = (t_4 == INT64_C(0));
}
if (t_3) {
static const struct { int32_t len; char d[55]; } s_5 = { 54, { 71,80,85,32,99,111,109,112,117,116,101,32,117,110,97,118,97,105,108,97,98,108,101,32,111,114,32,71,80,85,32,113,117,97,108,105,116,121,32,105,115,32,98,101,108,111,119,32,77,101,100,105,117,109,0 } };
f__say_graph_play(v0, ((tn_str *)&s_5));
} else {
int64_t t_6 = f__ask_graph_play(v0, 6, INT64_C(0), INT64_C(0));
uint8_t t_7 = (t_6 != INT64_C(0));
if (t_7) {
int64_t t_8 = f__ask_graph_play(v0, 6, INT64_C(4), INT64_C(0));
t_7 = (t_8 != INT64_C(0));
}
if (t_7) {
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)2;
int64_t t_11 = f__ask_graph_play(v0, 6, INT64_C(2), INT64_C(0));
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16810770597, t_10, t_9->len);
((int64_t *)t_9->p)[t_10] = t_11;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_12));
int64_t t_13 = f__begin_graph_play(v0, 2);
return t_13;
}
static const struct { int32_t len; char d[38]; } s_14 = { 37, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,105,110,105,116,105,97,108,105,122,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
f__say_graph_play(v0, ((tn_str *)&s_14));
int64_t t_15 = f__ask_graph_play(v0, 3, INT64_C(1), INT64_C(0));
int64_t t_16 = f__ask_graph_play(v0, 6, INT64_C(1), INT64_C(0));
}
}
}
uint8_t t_17 = (v1 == 3);
if (!t_17) {
t_17 = ((v2 & 4) != 0);
}
if (t_17) {
return INT64_C(0);
}
int64_t t_18 = f__ask_graph_play(v0, 7, INT64_C(0), INT64_C(0));
if ((t_18 == INT64_C(0))) {
static const struct { int32_t len; char d[29]; } s_19 = { 28, { 59,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,58,58,105,110,105,116,58,32,0 } };
f__add_graph_play(v0, ((tn_str *)&s_19));
int64_t t_20 = f__ask_graph_play(v0, 4, INT64_C(0), INT64_C(0));
return INT64_C(0);
}
int64_t t_21 = f__ask_graph_play(v0, 7, INT64_C(7), INT64_C(0));
v0->f2 = t_21;
int64_t t_22 = v0->f2;
if ((t_22 < INT64_C(0))) {
static const struct { int32_t len; char d[46]; } s_23 = { 45, { 59,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,32,114,101,106,101,99,116,101,100,32,99,111,109,112,105,108,101,100,32,101,102,102,101,99,116,0 } };
f__add_graph_play(v0, ((tn_str *)&s_23));
int64_t t_24 = f__ask_graph_play(v0, 7, INT64_C(1), INT64_C(0));
return INT64_C(0);
}
int64_t t_25 = f__begin_graph_play(v0, 1);
return t_25;
}
static void f__add_graph_play(S_graph_play_Play * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 1, 8, 5140, 16810770621);
((int64_t *)t_3->p)[0] = INT64_C(0);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 1, INT64_C(0), t_3, t_4, INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f_start_shared(S_graph_play_Play * v0, int32_t v1) {
if ((v1 == 3)) {
static const struct { int32_t len; char d[107]; } s_1 = { 106, { 115,104,97,114,101,100,32,99,114,111,115,115,45,105,110,115,116,97,110,99,101,32,98,97,116,99,104,105,110,103,32,99,117,114,114,101,110,116,108,121,32,117,115,101,115,32,116,104,101,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,59,32,82,101,113,117,105,114,101,71,112,117,32,99,97,110,110,111,116,32,115,105,108,101,110,116,108,121,32,102,97,108,108,32,98,97,99,107,0 } };
int64_t t_2 = f__refuse_graph_play(v0, ((tn_str *)&s_1));
return t_2;
}
int64_t t_3 = f__ask_graph_play(v0, 8, INT64_C(0), INT64_C(0));
if ((t_3 == INT64_C(0))) {
static const struct { int32_t len; char d[47]; } s_4 = { 46, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,66,97,116,99,104,87,111,114,108,100,32,105,115,32,110,111,116,32,105,110,105,116,105,97,108,105,122,101,100,0 } };
int64_t t_5 = f__refuse_graph_play(v0, ((tn_str *)&s_4));
return t_5;
}
int64_t t_6 = f__ask_graph_play(v0, 8, INT64_C(1), INT64_C(0));
v0->f2 = t_6;
int64_t t_7;
int64_t t_8 = v0->f2;
uint8_t t_9 = (t_8 < INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
t_7 = INT64_C(0);
break;
}
default: {
int64_t t_10 = f__begin_graph_play(v0, 3);
t_7 = t_10;
break;
}
}
return t_7;
}
static inline int64_t f__bits_graph_play(float v0) {
int64_t t_1 = f_bits_gpu(v0);
return t_1;
}
static inline int64_t f_param(S_graph_play_Play * v0, int32_t v1, float v2, uint8_t v3) {
int64_t v4;
int64_t v5;
int32_t v6;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770635, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
t_4 = (v1 < 0);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v1 >= 8);
}
uint8_t t_6 = t_5;
if (!t_6) {
uint8_t t_7 = f_sound_particle_program(v2);
t_6 = (!t_7);
}
if (t_6) {
static const struct { int32_t len; char d[81]; } s_8 = { 80, { 83,112,101,99,116,114,97,70,88,32,112,101,114,45,115,111,117,114,99,101,32,86,77,32,112,97,114,97,109,101,116,101,114,115,32,110,101,101,100,32,97,110,32,105,110,105,116,105,97,108,105,122,101,100,32,114,117,110,116,105,109,101,32,97,110,100,32,102,105,110,105,116,101,32,115,99,97,108,97,114,0 } };
int64_t t_9 = f__refuse_graph_play(v0, ((tn_str *)&s_8));
return t_9;
}
int64_t t_10 = f__bits_graph_play(v2);
int64_t t_11;
uint8_t t_12 = v3;
switch (t_12) {
case INT64_C(1):
{
t_11 = INT64_C(256);
break;
}
default: {
t_11 = INT64_C(0);
break;
}
}
v4 = ((((int64_t)((uint64_t)t_10 << (32 & 63))) | t_11) | ((int64_t)((int64_t)v1)));
tn_arr * t_13 = v0->f1;
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16810770639, t_14, t_13->len);
int64_t t_15 = ((int64_t *)t_13->p)[t_14];
v5 = t_15;
if ((v5 == INT64_C(2))) {
int64_t t_16 = f__ask_graph_play(v0, 9, INT64_C(0), v4);
if ((t_16 == INT64_C(0))) {
static const struct { int32_t len; char d[52]; } s_17 = { 51, { 77,101,116,97,108,32,86,77,32,112,97,114,97,109,101,116,101,114,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,98,121,32,116,104,105,115,32,71,80,85,32,101,102,102,101,99,116,0 } };
int64_t t_18 = f__refuse_graph_play(v0, ((tn_str *)&s_17));
return t_18;
}
} else {
if (v3) {
tn_arr * t_19 = v0->f11;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16810770643, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int32_t t_22 = t_21;
{
for (v6 = 0; v6 < t_22; v6++) { 
tn_arr * t_23 = v0->f9;
tn_arr * t_24 = v0->f10;
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16810770643, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, v6, &t_27), 0)) tn_panic(217, 16810770643, 0, 0);
int64_t t_28 = (int64_t)(t_27 % 65536);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16810770643, t_28, t_23->len);
int64_t t_29 = ((int64_t *)t_23->p)[t_28];
int64_t t_30 = f__ask_graph_play(v0, 13, (((int64_t)((uint64_t)t_29 << (2 & 63))) | v5), v4);
}

}

}
}
tn_arr * t_31 = v0->f3;
int64_t t_32 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16810770645, t_32, t_31->len);
((float *)t_31->p)[t_32] = v2;
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_33));
return INT64_C(1);
}
static inline int64_t f_named_graph_play(S_graph_play_Play * v0, tn_str * v1, float v2, uint8_t v3) {
S_graph_play_Named * v4;
tn_arr * t_1 = v0->f4;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v4 = ((S_graph_play_Named * *)t_2->p)[it_2];
tn_str * t_6 = v4->f0;
if (((uint8_t)!tn_streq(t_6, v1))) {
continue;
}
float t_7 = v4->f2;
float t_8 = v4->f3;
uint8_t t_9 = f_is_inside_graph_inputs(v2, t_7, t_8);
if ((!t_9)) {
static const struct { int32_t len; char d[44]; } s_10 = { 43, { 111,117,116,45,111,102,45,114,97,110,103,101,32,83,112,101,99,116,114,97,70,88,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
int64_t t_13 = f__refuse_graph_play(v0, t_12);
int64_t t_14 = t_13;
tn_del_out(dr_5);
return t_14;
}
int32_t t_15 = v4->f1;
int64_t t_16 = f_param(v0, t_15, v2, v3);
int64_t t_17 = t_16;
tn_del_out(dr_5);
return t_17;
}
tn_release(m_4); tn_del_round(dr_5);
 tn_del_out(dr_5);
static const struct { int32_t len; char d[39]; } s_18 = { 38, { 117,110,107,110,111,119,110,32,83,112,101,99,116,114,97,70,88,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 39,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), v1, ((tn_str *)&s_19) }, 3);
int64_t t_21 = f__refuse_graph_play(v0, t_20);
return t_21;
}
static inline uint8_t f__read_sources(S_graph_play_Play * v0, tn_arr * v1) {
int32_t v2;
int64_t v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f5;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v2 = 0; v2 < t_4; v2++) { 
int64_t t_5 = f__ask_graph_play(v0, 10, ((int64_t)v2), INT64_C(0));
v3 = t_5;
tn_arr * t_6 = v0->f7;
int64_t t_7 = (int64_t)v2;
float t_8;
uint8_t t_9 = ((v3 >> (32 & 63)) != INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
float t_10 = f_number_gpu(v3);
t_8 = t_10;
break;
}
default: {
float t_11 = f_number_gpu(INT64_C(2143289344));
t_8 = t_11;
break;
}
}
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16810770663, t_7, t_6->len);
((float *)t_6->p)[t_7] = t_8;
}

}

tn_arr * t_12 = v0->f6;
tn_arr * t_13 = v0->f7;
tn_arr * t_14 = v0->f8;
int32_t t_15 = f_take_graph_inputs(t_12, t_13, v1, t_14);
v4 = t_15;
int64_t t_16 = 3;
int64_t t_17 = INT64_C(0) + t_16;
tn_arr *r_18 = v0->f1; int64_t l_18 = r_18 ? r_18->len : 0; void *d_18 = r_18 ? r_18->p : 0;
tn_arr *r_19 = v0->f8; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(tn_fits(t_17, 0, 3, l_18) && tn_fits(INT64_C(0), 0, 3, l_19), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) { 
int64_t t_20 = ((int64_t)3 + (int64_t)v5);
int32_t t_21 = ((int32_t *)d_19)[(int64_t)v5];
((int64_t *)d_18)[t_20] = ((int64_t)t_21);
}
} else {
for (v5 = 0; v5 < 3; v5++) { 
tn_arr * t_22 = v0->f1;
int64_t t_23 = ((int64_t)3 + (int64_t)v5);
tn_arr * t_24 = v0->f8;
int64_t t_25 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16810770666, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16810770666, t_23, t_22->len);
((int64_t *)t_22->p)[t_23] = ((int64_t)t_26);
}

}

if ((v4 < 0)) {
uint8_t t_27 = 1;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
static const struct { int32_t len; char d[79]; } s_28 = { 78, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,114,101,113,117,105,114,101,100,32,112,114,111,118,105,100,101,114,47,99,104,97,110,110,101,108,32,111,114,32,118,97,108,117,101,32,117,110,97,118,97,105,108,97,98,108,101,32,102,111,114,32,39,0 } };
tn_arr * t_29 = v0->f4;
tn_arr * t_30 = v0->f5;
int64_t t_31 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16810770668, t_31, t_30->len);
int32_t t_32 = ((int32_t *)t_30->p)[t_31];
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16810770668, t_33, t_29->len);
S_graph_play_Named * t_34 = ((S_graph_play_Named * *)t_29->p)[t_33];
tn_str * t_35 = t_34->f0;
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 39,0 } };
tn_str * t_37 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), t_35, ((tn_str *)&s_36) }, 3);
f__say_graph_play(v0, t_37);
uint8_t t_38 = 0;
tn_release(mark); tn_del_out(dr_1); return t_38;
}
static inline uint8_t f__use_sources(S_graph_play_Play * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f5;
int32_t t_3 = t_2->len;
if ((t_3 == 0)) {
uint8_t t_4 = 1;
tn_release(mark); tn_del_out(dr_1); return t_4;
}
tn_arr * t_5 = v0->f3;
tn_arr * t_6 = tn_arr_slice(t_5, 0, (int64_t)8, 4, 16810770675);
v1 = t_6;
tn_arr * t_7 = v0->f3;
tn_arr * t_8 = tn_arr_slice(t_7, 0, (int64_t)8, 4, 16810770676);
v2 = t_8;
uint8_t t_9 = f__read_sources(v0, v2);
if ((!t_9)) {
uint8_t t_10 = 0;
tn_release(mark); tn_del_out(dr_1); return t_10;
}
tn_arr * t_11 = v0->f5;
int32_t t_12 = t_11->len;
int32_t t_13 = t_12;
int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
int64_t l_15 = v1->len; void *d_15 = (void *)v1->p;
char *m_16 = tn_mark();
int64_t dr_17 = tn_del_in();
{
for (v3 = 0; v3 < t_13; v3++) { tn_release(m_16); tn_del_round(dr_17);
tn_arr * t_18 = v0->f4;
tn_arr * t_19 = v0->f5;
int64_t t_20 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16810770679, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16810770679, t_22, t_18->len);
S_graph_play_Named * t_23 = ((S_graph_play_Named * *)t_18->p)[t_22];
int32_t t_24 = t_23->f1;
v4 = t_24;
int64_t t_25 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_14, 0)) tn_panic(1, 16810770680, t_25, l_14);
float t_26 = ((float *)d_14)[t_25];
int64_t t_27 = f_param(v0, v4, t_26, 0);
if ((t_27 != INT64_C(0))) {
continue;
}
int32_t t_28 = v3;
{
for (v5 = 0; v5 < t_28; v5++) { 
tn_arr * t_29 = v0->f4;
tn_arr * t_30 = v0->f5;
int64_t t_31 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16810770682, t_31, t_30->len);
int32_t t_32 = ((int32_t *)t_30->p)[t_31];
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16810770682, t_33, t_29->len);
S_graph_play_Named * t_34 = ((S_graph_play_Named * *)t_29->p)[t_33];
int32_t t_35 = t_34->f1;
v6 = t_35;
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_15, 0)) tn_panic(1, 16810770683, t_36, l_15);
float t_37 = ((float *)d_15)[t_36];
int64_t t_38 = f_param(v0, v6, t_37, 0);
}

}

static const struct { int32_t len; char d[55]; } s_39 = { 54, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,98,97,99,107,101,110,100,32,114,101,106,101,99,116,101,100,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
tn_arr * t_40 = v0->f4;
tn_arr * t_41 = v0->f5;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16810770685, t_42, t_41->len);
int32_t t_43 = ((int32_t *)t_41->p)[t_42];
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16810770685, t_44, t_40->len);
S_graph_play_Named * t_45 = ((S_graph_play_Named * *)t_40->p)[t_44];
tn_str * t_46 = t_45->f0;
static const struct { int32_t len; char d[55]; } s_47 = { 54, { 39,58,32,77,101,116,97,108,32,86,77,32,112,97,114,97,109,101,116,101,114,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,98,121,32,116,104,105,115,32,71,80,85,32,101,102,102,101,99,116,0 } };
tn_str * t_48 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_39), t_46, ((tn_str *)&s_47) }, 3);
f__say_graph_play(v0, t_48);
uint8_t t_49 = 0;
tn_release(mark); tn_del_out(dr_1); return t_49;
}
tn_release(m_16); tn_del_round(dr_17);
}
 tn_del_out(dr_17);
uint8_t t_50 = 1;
tn_release(mark); tn_del_out(dr_1); return t_50;
}
static inline int64_t f_burst_graph_play(S_graph_play_Play * v0) {
uint8_t v1;
int32_t v2;
int64_t v3;
int64_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770692, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return INT64_C(0);
}
v1 = 0;
{
for (v2 = 0; v2 < 1; v2++) { 
uint8_t t_4 = f__use_sources(v0);
v1 = t_4;
}

}

if ((!v1)) {
return INT64_C(0);
}
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810770696, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
v3 = t_7;
if ((v3 == INT64_C(2))) {
int64_t t_8 = f__ask_graph_play(v0, 6, INT64_C(5), INT64_C(0));
return t_8;
}
void * t_9 = v0->f0;
int64_t t_10 = v0->f2;
tn_arr * t_11 = v0->f3;
void * t_12 = f__float_at_graph_play(t_11, INT64_C(0));
int64_t t_13 = f_data_at(t_9, 11, v3, t_10, t_12, (INT64_C(4) * INT64_C(8)));
v4 = t_13;
if ((v4 == INT64_C(0))) {
return INT64_C(0);
}
tn_ks = ks; tn_ksd = 0;
f__keep_graph_play(v0, v4);
return INT64_C(1);
}
static void f__own_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770708, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810770708, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 == INT64_C(3));
}
if (t_4) {
return;
}
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16810770709, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
if ((t_10 == INT64_C(2))) {
int64_t t_11 = f__ask_graph_play(v0, 6, ((int64_t)v1), INT64_C(0));
} else {
int64_t t_12 = f__ask_graph_play(v0, 7, ((int64_t)v2), INT64_C(0));
}
}
static inline int64_t f__on_card_graph_play(S_graph_play_Play * v0, int32_t v1) {
int64_t v2;
int64_t t_1 = f__ask_graph_play(v0, 6, ((int64_t)v1), INT64_C(0));
v2 = t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)2;
int64_t t_4 = f__ask_graph_play(v0, 6, INT64_C(2), INT64_C(0));
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16810770714, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = t_4;
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)0;
int64_t t_7 = f__ask_graph_play(v0, 6, INT64_C(3), INT64_C(0));
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810770715, t_6, t_5->len);
((int64_t *)t_5->p)[t_6] = t_7;
if ((v2 == INT64_C(0))) {
int64_t t_8 = f__ask_graph_play(v0, 3, INT64_C(0), INT64_C(0));
}
return v2;
}
static inline int64_t f_step_graph_play(S_graph_play_Play * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770721, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return INT64_C(0);
}
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16810770722, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if ((t_6 == INT64_C(2))) {
int64_t t_7 = f__on_card_graph_play(v0, 7);
return t_7;
}
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16810770723, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
if ((t_10 == INT64_C(1))) {
int64_t t_11 = f__ask_graph_play(v0, 7, INT64_C(3), INT64_C(0));
}
return INT64_C(1);
}
static inline uint8_t f__has_card(S_graph_play_Play * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770727, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810770727, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 == INT64_C(2));
}
uint8_t t_8 = t_4;
if (t_8) {
int64_t t_9 = f__ask_graph_play(v0, 6, INT64_C(4), INT64_C(0));
t_8 = (t_9 != INT64_C(0));
}
return t_8;
}
static inline int64_t f_step_gas(S_graph_play_Play * v0) {
int64_t v1;
uint8_t t_1 = f__has_card(v0);
if ((!t_1)) {
static const struct { int32_t len; char d[56]; } s_2 = { 55, { 80,97,114,116,105,99,108,101,32,118,111,108,117,109,101,32,99,111,117,112,108,105,110,103,32,114,101,113,117,105,114,101,115,32,100,101,100,105,99,97,116,101,100,32,71,80,85,32,114,117,110,116,105,109,101,0 } };
int64_t t_3 = f__refuse_graph_play(v0, ((tn_str *)&s_2));
return t_3;
}
int64_t t_4 = f__on_card_graph_play(v0, 8);
v1 = t_4;
if ((v1 != INT64_C(0))) {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_5));
}
return v1;
}
static inline int64_t f_seed_graph_play(S_graph_play_Play * v0, int64_t v1) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770737, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810770737, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 != INT64_C(1));
}
if (t_4) {
static const struct { int32_t len; char d[66]; } s_8 = { 65, { 68,101,116,101,114,109,105,110,105,115,116,105,99,32,114,101,112,108,97,121,32,115,101,101,100,32,114,101,113,117,105,114,101,115,32,97,32,100,101,100,105,99,97,116,101,100,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,0 } };
int64_t t_9 = f__refuse_graph_play(v0, ((tn_str *)&s_8));
return t_9;
}
int64_t t_10 = f__ask_graph_play(v0, 7, INT64_C(5), v1);
f__forget_graph_play(v0, 0);
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_11));
return INT64_C(1);
}
static inline int64_t f__seed_card(S_graph_play_Play * v0, int32_t v1, int64_t v2, tn_str * v3) {
uint8_t t_1 = f__has_card(v0);
if ((!t_1)) {
int64_t t_2 = f__refuse_graph_play(v0, v3);
return t_2;
}
int64_t t_3 = f__ask_graph_play(v0, 6, ((int64_t)v1), v2);
if ((t_3 == INT64_C(0))) {
int64_t t_4 = f__ask_graph_play(v0, 3, INT64_C(0), INT64_C(0));
return INT64_C(0);
}
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_5));
return INT64_C(1);
}
static void f_clear_graph_play(S_graph_play_Play * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770756, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return;
}
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16810770757, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if ((t_6 != INT64_C(2))) {
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16810770757, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
f__forget_graph_play(v0, (t_9 == INT64_C(3)));
}
f__own_graph_play(v0, 12, 6);
}
static inline void * f__byte_at_graph_play(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_str * f__text_graph_play(void * v0, int64_t v1) {
tn_arr * v2;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16810770766, v1, 4);
tn_arr * t_1 = tn_arr_fill(((int32_t)v1), &(uint8_t){ 0 }, 1, 16810770766);
v2 = t_1;
if ((v1 > INT64_C(0))) {
void * t_2 = f__byte_at_graph_play(v2, INT64_C(0));
f__bring_graph_play(t_2, v0, v1);
}
tn_str * t_3 = tn_str_bytes(v2);
return t_3;
}
static void f__names_graph_play(S_graph_play_Play * v0, void * v1, tn_str * v2) {
tn_arr * v3;
tn_arr * v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 10,0 } };
tn_arr * t_2 = tn_split(v2, ((tn_str *)&s_1), 16810770773);
v3 = t_2;
int32_t t_3 = v3->len;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(3, t_3, &t_4), 0)) tn_panic(217, 16810770774, 0, 0);
tn_arr * t_5 = tn_arr_fill(t_4, &(float){ (0.0f) }, 4, 16810770774);
v4 = t_5;
void * t_6 = f__float_at_graph_play(v4, INT64_C(0));
int32_t t_7 = v3->len;
f__bring_graph_play(t_6, v1, (INT64_C(12) * ((int64_t)(((int64_t)t_7) - INT64_C(1)))));
int32_t t_8 = v3->len;
int32_t t_9 = (t_8 - 1);
{
for (v5 = 0; v5 < t_9; v5++) { 
tn_arr * t_10 = v0->f4;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 16810770776, t_11, v3->len);
tn_str * t_12 = ((tn_str * *)v3->p)[t_11];
tn_str * t_13 = tn_keep_ks(t_12, ks);
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(3, v5, &t_14), 0)) tn_panic(217, 16810770776, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770776, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
int32_t t_17 = tn_f2i32(t_16);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(3, v5, &t_18), 0)) tn_panic(217, 16810770776, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 16810770776, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770776, t_20, v4->len);
float t_21 = ((float *)v4->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(3, v5, &t_22), 0)) tn_panic(217, 16810770776, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 2, &t_23), 0)) tn_panic(217, 16810770776, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770776, t_24, v4->len);
float t_25 = ((float *)v4->p)[t_24];
S_graph_play_Named * t_26 = tn_alloc_in(ks, sizeof(S_graph_play_Named));
t_26->f0 = t_13;
t_26->f1 = t_17;
t_26->f2 = t_21;
t_26->f3 = t_25;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow_in(t_10, 8, ks);
#else
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow_in(t_10, 4, ks);
#endif
((S_graph_play_Named * *)t_10->p)[t_10->len++] = t_26;
}

}

}
static void f__sources_graph_play(S_graph_play_Play * v0, void * v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow((7 + 1), v2, &t_1), 0)) tn_panic(217, 16810770781, 0, 0);
tn_arr * t_2 = tn_arr_fill(t_1, &(float){ (0.0f) }, 4, 16810770781);
v3 = t_2;
void * t_3 = f__float_at_graph_play(v3, INT64_C(0));
int32_t t_4 = v3->len;
f__bring_graph_play(t_3, v1, (INT64_C(4) * ((int64_t)((int64_t)t_4))));
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(7, v2, &t_5), 0)) tn_panic(217, 16810770783, 0, 0);
int32_t t_6 = t_5;
{
for (v4 = 0; v4 < t_6; v4++) { 
tn_arr * t_7 = v0->f6;
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 16810770783, t_8, v3->len);
float t_9 = ((float *)v3->p)[t_8];
tn_del_alive(t_7, 0, 16810770783);
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow_in(t_7, 4, ks);
((float *)t_7->p)[t_7->len++] = t_9;
}

}

int32_t t_10 = v2;
{
for (v5 = 0; v5 < t_10; v5++) { 
tn_arr * t_11 = v0->f5;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(7, v2, &t_12), 0)) tn_panic(217, 16810770785, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v5, &t_13), 0)) tn_panic(217, 16810770785, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 16810770785, t_14, v3->len);
float t_15 = ((float *)v3->p)[t_14];
int32_t t_16 = tn_f2i32(t_15);
tn_del_alive(t_11, 0, 16810770785);
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow_in(t_11, 4, ks);
((int32_t *)t_11->p)[t_11->len++] = t_16;
tn_arr * t_17 = v0->f7;
tn_del_alive(t_17, 0, 16810770786);
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow_in(t_17, 4, ks);
((float *)t_17->p)[t_17->len++] = (0.0f);
}

}

}
static inline int64_t f_operate_graph_play(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
int64_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
tn_arr * t_2 = v0->f1;
void * t_3 = f__long_at_graph_play(t_2, INT64_C(0));
int64_t t_4 = f_address_gpu(t_3);
return t_4;
break;
}
case INT64_C(1):
{
f_end_graph_play(v0);
break;
}
case INT64_C(2):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810770795, v2, 4);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16810770795, v3, 4);
int64_t t_5 = f_start_graph_play(v0, ((int32_t)v2), ((int32_t)v3));
return t_5;
break;
}
case INT64_C(3):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810770796, v2, 4);
int64_t t_6 = f_start_shared(v0, ((int32_t)v2));
return t_6;
break;
}
case INT64_C(4):
{
tn_str * t_7 = f__text_graph_play(v5, v2);
tn_ks = ks; tn_ksd = 0;
f__names_graph_play(v0, v4, t_7);
break;
}
case INT64_C(5):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810770798, v2, 4);
tn_ks = ks; tn_ksd = 0;
f__sources_graph_play(v0, v4, ((int32_t)v2));
break;
}
case INT64_C(8):
{
tn_ks = ks; tn_ksd = 0;
int64_t t_8 = f_burst_graph_play(v0);
return t_8;
break;
}
default: {
v6 = INT64_C(0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_9); tn_del_round(dr_10);
int64_t t_11 = f__often(v0, v1, v2, v3, v5);
v6 = t_11;
}
tn_release(m_9); tn_del_round(dr_10);
}
 tn_del_out(dr_10);
return v6;
break;
}
}
return INT64_C(0);
}
static inline int64_t f__often(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4) {
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(6):
{
int32_t t_2;
uint8_t t_3 = (v2 >= INT64_C(8));
switch (t_3) {
case INT64_C(1):
{
t_2 = 8;
break;
}
default: {
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810770811, v2, 4);
t_2 = ((int32_t)v2);
break;
}
}
float t_4 = f_number_gpu(v3);
int64_t t_5 = f_param(v0, t_2, t_4, (((v3 >> (32 & 63)) & INT64_C(1)) != INT64_C(0)));
return t_5;
break;
}
case INT64_C(7):
{
tn_str * t_6 = f__text_graph_play(v4, v2);
float t_7 = f_number_gpu(v3);
int64_t t_8 = f_named_graph_play(v0, t_6, t_7, (((v3 >> (32 & 63)) & INT64_C(1)) != INT64_C(0)));
return t_8;
break;
}
case INT64_C(9):
{
f__own_graph_play(v0, 6, 2);
break;
}
case INT64_C(10):
{
int64_t t_9 = f_step_graph_play(v0);
return t_9;
break;
}
case INT64_C(11):
{
int64_t t_10 = f_step_gas(v0);
return t_10;
break;
}
case INT64_C(12):
{
f__own_graph_play(v0, 9, 4);
break;
}
case INT64_C(13):
{
int64_t t_11 = f_seed_graph_play(v0, v2);
return t_11;
break;
}
case INT64_C(14):
{
static const struct { int32_t len; char d[60]; } s_12 = { 59, { 71,80,85,32,97,108,108,111,99,97,116,105,111,110,32,115,101,101,100,32,114,101,113,117,105,114,101,115,32,100,101,100,105,99,97,116,101,100,32,97,99,116,105,118,101,32,77,101,116,97,108,32,101,109,105,116,116,101,114,0 } };
int64_t t_13 = f__seed_card(v0, 10, v2, ((tn_str *)&s_12));
return t_13;
break;
}
case INT64_C(15):
{
static const struct { int32_t len; char d[56]; } s_14 = { 55, { 71,80,85,32,115,104,97,100,101,114,32,115,101,101,100,32,114,101,113,117,105,114,101,115,32,100,101,100,105,99,97,116,101,100,32,97,99,116,105,118,101,32,77,101,116,97,108,32,101,109,105,116,116,101,114,0 } };
int64_t t_15 = f__seed_card(v0, 11, v2, ((tn_str *)&s_14));
return t_15;
break;
}
case INT64_C(16):
{
f_clear_graph_play(v0);
break;
}
default: {
break;
}
}
return INT64_C(0);
}
static inline double f_f32_from_core(uint64_t v0) { return x_fdg_encoding_f32_from(v0); }
static inline void * f_out_core(void) { return x_fdg_json_out(); }
static inline void f_text_core(void * v0, tn_str * v1, int64_t v2) { x_fdg_json_text(v0, (const char *)v1->d, v2); }
static inline tn_str * f_take_core(void * v0) { return tn_from_cstr(x_fdg_json_take(v0)); }
static inline float f_f32_from_core_n(int64_t v0) { return x_fdg_reflect_f32_from(v0); }
static inline int64_t f_signed_core(int64_t v0) {
if ((v0 >= INT64_C(2147483648))) {
return (v0 - INT64_C(4294967296));
}
return v0;
}
static tn_arr * f_bd_Af32(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5139, 22531801912);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
float t_6 = f_get_f32(v0);
tn_del_alive(v1, 0, 22531801914);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
((float *)v1->p)[v1->len++] = t_6;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static inline S_fx_effect_Key f_bd_s_n_28(S_reflect_Reader * v0) {
float v1;
float v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
return ((S_fx_effect_Key){ .f0 = v1, .f1 = v2 });
}
static tn_arr * f_bd_As_n_19(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Key), 22531802952);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) { 
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Key t_4 = f_bd_s_n_28(v0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, sizeof(S_fx_effect_Key));
((S_fx_effect_Key *)v1->p)[v1->len++] = t_4;
}

}

return v1;
}
static S_fx_effect_Range * f_bd_s_n_29(S_reflect_Reader * v0) {
float v1;
float v2;
tn_arr * v3;
tn_arr * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_3 = f_bd_As_n_19(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_4 = f_bd_As_n_19(v0);
v4 = t_4;
S_fx_effect_Range * t_5 = tn_alloc(sizeof(S_fx_effect_Range));
t_5->f0 = v1;
t_5->f1 = v2;
t_5->f2 = v3;
t_5->f3 = v4;
return t_5;
}
static inline S_fx_effect_Triple f_bd_s_n_30(S_reflect_Reader * v0) {
float v1;
float v2;
float v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
return ((S_fx_effect_Triple){ .f0 = v1, .f1 = v2, .f2 = v3 });
}
static inline S_fx_effect_Paint f_bd_s_n_31(S_reflect_Reader * v0) {
float v1;
float v2;
float v3;
float v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
return ((S_fx_effect_Paint){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4 });
}
static inline S_fx_effect_ColourKey f_bd_s_n_32(S_reflect_Reader * v0) {
float v1;
S_fx_effect_Paint v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Paint t_2 = f_bd_s_n_31(v0);
v2 = t_2;
return ((S_fx_effect_ColourKey){ .f0 = v1, .f1 = v2 });
}
static tn_arr * f_bd_As_n_20(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 22531802989);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) { 
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_ColourKey t_4 = f_bd_s_n_32(v0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, sizeof(S_fx_effect_ColourKey));
((S_fx_effect_ColourKey *)v1->p)[v1->len++] = t_4;
}

}

return v1;
}
static S_fx_effect_Burst * f_bd_s_n_33(S_reflect_Reader * v0) {
float v1;
S_fx_effect_Range * v2;
int32_t v3;
float v4;
float v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
int32_t t_3 = f_get_int(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
S_fx_effect_Burst * t_6 = tn_alloc(sizeof(S_fx_effect_Burst));
t_6->f0 = v1;
t_6->f1 = v2;
t_6->f2 = v3;
t_6->f3 = v4;
t_6->f4 = v5;
return t_6;
}
static tn_arr * f_bd_As_n_21(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22531803006);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22531803006);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_Burst * t_6 = f_bd_s_n_33(v0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_7[] = { 0, 3, 24, 1, 0, 6, 3, 24, 2, 0, 13, 8, 13, 2, 8, 0 };
#else
static const int32_t D_7[] = { 0, 3, 20, 1, 4, 6, 3, 16, 2, 8, 13, 12, 13, 2, 8, 0 };
#endif
S_fx_effect_Burst * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_Burst * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Noise * f_bd_s_n_34(S_reflect_Reader * v0) {
S_fx_effect_Range * v1;
S_fx_effect_Triple v2;
float v3;
float v4;
int32_t v5;
float v6;
float v7;
uint8_t v8;
float v9;
float v10;
float v11;
tn_arr * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_1 = f_bd_s_n_29(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_2 = f_bd_s_n_30(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
int32_t t_5 = f_get_int(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
float t_6 = f_get_f32(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
float t_9 = f_get_f32(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
float t_10 = f_get_f32(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
float t_11 = f_get_f32(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_12 = f_bd_As_n_19(v0);
v12 = t_12;
S_fx_effect_Noise * t_13 = tn_alloc(sizeof(S_fx_effect_Noise));
t_13->f0 = v1;
t_13->f1 = v2;
t_13->f2 = v3;
t_13->f3 = v4;
t_13->f4 = v5;
t_13->f5 = v6;
t_13->f6 = v7;
t_13->f7 = v8;
t_13->f8 = v9;
t_13->f9 = v10;
t_13->f10 = v11;
t_13->f11 = v12;
return t_13;
}
static inline S_fx_effect_Plane f_bd_s_n_35(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
S_fx_effect_Triple v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_2 = f_bd_s_n_30(v0);
v2 = t_2;
return ((S_fx_effect_Plane){ .f0 = v1, .f1 = v2 });
}
static tn_arr * f_bd_As_n_22(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Plane), 22531803036);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) { 
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Plane t_4 = f_bd_s_n_35(v0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, sizeof(S_fx_effect_Plane));
((S_fx_effect_Plane *)v1->p)[v1->len++] = t_4;
}

}

return v1;
}
static S_fx_effect_Distances * f_bd_s_n_36(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
float v2;
int32_t v3;
tn_arr * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
int32_t t_3 = f_get_int(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_4 = f_bd_Af32(v0);
v4 = t_4;
S_fx_effect_Distances * t_5 = tn_alloc(sizeof(S_fx_effect_Distances));
t_5->f0 = v1;
t_5->f1 = v2;
t_5->f2 = v3;
t_5->f3 = v4;
return t_5;
}
static S_fx_effect_Collision * f_bd_s_n_37(S_reflect_Reader * v0) {
uint8_t v1;
float v2;
float v3;
float v4;
float v5;
float v6;
float v7;
uint8_t v8;
tn_arr * v9;
float v10;
uint8_t v11;
float v12;
S_fx_effect_Triple v13;
S_fx_effect_Distances * v14;
tn_str * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
float t_6 = f_get_f32(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_9 = f_bd_As_n_22(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
float t_10 = f_get_f32(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_11 = f_get_bool(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
float t_12 = f_get_f32(v0);
v12 = t_12;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_13 = f_bd_s_n_30(v0);
v13 = t_13;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Distances * t_14 = f_bd_s_n_36(v0);
v14 = t_14;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_15 = f_get_str(v0);
v15 = t_15;
S_fx_effect_Collision * t_16 = tn_alloc(sizeof(S_fx_effect_Collision));
t_16->f0 = v1;
t_16->f1 = v2;
t_16->f2 = v3;
t_16->f3 = v4;
t_16->f4 = v5;
t_16->f5 = v6;
t_16->f6 = v7;
t_16->f7 = v8;
t_16->f8 = v9;
t_16->f9 = v10;
t_16->f10 = v11;
t_16->f11 = v12;
t_16->f12 = v13;
t_16->f13 = v14;
t_16->f14 = v15;
return t_16;
}
static S_fx_effect_SubEmitter * f_bd_s_n_38(S_reflect_Reader * v0) {
int32_t v1;
tn_str * v2;
float v3;
uint8_t v4;
uint8_t v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
int32_t t_1 = f_get_int(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_2 = f_get_str(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_4 = f_get_bool(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_6 = f_get_bool(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_7 = f_get_bool(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool(v0);
v8 = t_8;
S_fx_effect_SubEmitter * t_9 = tn_alloc(sizeof(S_fx_effect_SubEmitter));
t_9->f0 = v1;
t_9->f1 = v2;
t_9->f2 = v3;
t_9->f3 = v4;
t_9->f4 = v5;
t_9->f5 = v6;
t_9->f6 = v7;
t_9->f7 = v8;
return t_9;
}
static tn_arr * f_bd_As_n_23(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22531803083);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22531803083);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_SubEmitter * t_6 = f_bd_s_n_38(v0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_7[] = { 0, 3, 21, 1, 0, 6, 1 };
#else
static const int32_t D_7[] = { 0, 3, 17, 1, 4, 6, 1 };
#endif
S_fx_effect_SubEmitter * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_SubEmitter * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Trail * f_bd_s_n_39(S_reflect_Reader * v0) {
uint8_t v1;
float v2;
float v3;
tn_arr * v4;
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
int32_t v8;
int32_t v9;
uint8_t v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
int32_t v14;
float v15;
float v16;
int32_t v17;
uint8_t v18;
int32_t v19;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_4 = f_bd_As_n_19(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_5 = f_bd_As_n_20(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_6 = f_bd_As_n_20(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_7 = f_get_str(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
int32_t t_8 = f_get_int(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
int32_t t_9 = f_get_int(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_10 = f_get_bool(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_11 = f_get_bool(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_12 = f_get_bool(v0);
v12 = t_12;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_13 = f_get_bool(v0);
v13 = t_13;
tn_ks = ks; tn_ksd = ksd;
int32_t t_14 = f_get_int(v0);
v14 = t_14;
tn_ks = ks; tn_ksd = ksd;
float t_15 = f_get_f32(v0);
v15 = t_15;
tn_ks = ks; tn_ksd = ksd;
float t_16 = f_get_f32(v0);
v16 = t_16;
tn_ks = ks; tn_ksd = ksd;
int32_t t_17 = f_get_int(v0);
v17 = t_17;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_18 = f_get_bool(v0);
v18 = t_18;
tn_ks = ks; tn_ksd = ksd;
int32_t t_19 = f_get_int(v0);
v19 = t_19;
S_fx_effect_Trail * t_20 = tn_alloc(sizeof(S_fx_effect_Trail));
t_20->f0 = v1;
t_20->f1 = v2;
t_20->f2 = v3;
t_20->f3 = v4;
t_20->f4 = v5;
t_20->f5 = v6;
t_20->f6 = v7;
t_20->f7 = v8;
t_20->f8 = v9;
t_20->f9 = v10;
t_20->f10 = v11;
t_20->f11 = v12;
t_20->f12 = v13;
t_20->f13 = v14;
t_20->f14 = v15;
t_20->f15 = v16;
t_20->f16 = v17;
t_20->f17 = v18;
t_20->f18 = v19;
return t_20;
}
static S_fx_effect_Light * f_bd_s_n_40(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Paint v2;
float v3;
float v4;
float v5;
int32_t v6;
uint8_t v7;
uint8_t v8;
uint8_t v9;
tn_arr * v10;
tn_arr * v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Paint t_2 = f_bd_s_n_31(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
int32_t t_6 = f_get_int(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_7 = f_get_bool(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_9 = f_get_bool(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_10 = f_bd_As_n_19(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_11 = f_bd_As_n_19(v0);
v11 = t_11;
S_fx_effect_Light * t_12 = tn_alloc(sizeof(S_fx_effect_Light));
t_12->f0 = v1;
t_12->f1 = v2;
t_12->f2 = v3;
t_12->f3 = v4;
t_12->f4 = v5;
t_12->f5 = v6;
t_12->f6 = v7;
t_12->f7 = v8;
t_12->f8 = v9;
t_12->f9 = v10;
t_12->f10 = v11;
return t_12;
}
static S_fx_effect_BySpeed * f_bd_s_n_41(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
tn_arr * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_3 = f_bd_As_n_19(v0);
v3 = t_3;
S_fx_effect_BySpeed * t_4 = tn_alloc(sizeof(S_fx_effect_BySpeed));
t_4->f0 = v1;
t_4->f1 = v2;
t_4->f2 = v3;
return t_4;
}
static S_fx_effect_VelocityOverLife * f_bd_s_n_42(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
S_fx_effect_Range * v3;
S_fx_effect_Range * v4;
uint8_t v5;
S_fx_effect_Range * v6;
S_fx_effect_Range * v7;
S_fx_effect_Range * v8;
S_fx_effect_Triple v9;
S_fx_effect_Range * v10;
S_fx_effect_Range * v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_4 = f_bd_s_n_29(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_6 = f_bd_s_n_29(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_7 = f_bd_s_n_29(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_8 = f_bd_s_n_29(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_9 = f_bd_s_n_30(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_10 = f_bd_s_n_29(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_11 = f_bd_s_n_29(v0);
v11 = t_11;
S_fx_effect_VelocityOverLife * t_12 = tn_alloc(sizeof(S_fx_effect_VelocityOverLife));
t_12->f0 = v1;
t_12->f1 = v2;
t_12->f2 = v3;
t_12->f3 = v4;
t_12->f4 = v5;
t_12->f5 = v6;
t_12->f6 = v7;
t_12->f7 = v8;
t_12->f8 = v9;
t_12->f9 = v10;
t_12->f10 = v11;
return t_12;
}
static S_fx_effect_Force * f_bd_s_n_43(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
S_fx_effect_Range * v3;
S_fx_effect_Range * v4;
uint8_t v5;
uint8_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_4 = f_bd_s_n_29(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_6 = f_get_bool(v0);
v6 = t_6;
S_fx_effect_Force * t_7 = tn_alloc(sizeof(S_fx_effect_Force));
t_7->f0 = v1;
t_7->f1 = v2;
t_7->f2 = v3;
t_7->f3 = v4;
t_7->f4 = v5;
t_7->f5 = v6;
return t_7;
}
static S_fx_effect_Limits * f_bd_s_n_44(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
S_fx_effect_Range * v3;
S_fx_effect_Range * v4;
uint8_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_4 = f_bd_s_n_29(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool(v0);
v5 = t_5;
S_fx_effect_Limits * t_6 = tn_alloc(sizeof(S_fx_effect_Limits));
t_6->f0 = v1;
t_6->f1 = v2;
t_6->f2 = v3;
t_6->f3 = v4;
t_6->f4 = v5;
return t_6;
}
static S_fx_effect_Inherit * f_bd_s_n_45(S_reflect_Reader * v0) {
uint8_t v1;
uint8_t v2;
S_fx_effect_Range * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_get_bool(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
S_fx_effect_Inherit * t_4 = tn_alloc(sizeof(S_fx_effect_Inherit));
t_4->f0 = v1;
t_4->f1 = v2;
t_4->f2 = v3;
return t_4;
}
static tn_arr * f_bd_Astr(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22531803177);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22531803177);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
tn_str * t_6 = f_get_str(v0);
tn_str * t_7 = tn_keep_new(t_6, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((tn_str * *)v1->p)[v1->len++] = t_7;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Sphere * f_bd_s_n_46(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
float v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
S_fx_effect_Sphere * t_3 = tn_alloc(sizeof(S_fx_effect_Sphere));
t_3->f0 = v1;
t_3->f1 = v2;
return t_3;
}
static tn_arr * f_bd_As_n_24(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22531803191);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22531803191);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_Sphere * t_6 = f_bd_s_n_46(v0);
static const int32_t D_7[] = { 0, 3, 16, 0 };
S_fx_effect_Sphere * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_Sphere * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Trigger * f_bd_s_n_47(S_reflect_Reader * v0) {
uint8_t v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_2 = f_bd_As_n_24(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
int32_t t_3 = f_get_int(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
int32_t t_4 = f_get_int(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
int32_t t_5 = f_get_int(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
int32_t t_6 = f_get_int(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
S_fx_effect_Trigger * t_8 = tn_alloc(sizeof(S_fx_effect_Trigger));
t_8->f0 = v1;
t_8->f1 = v2;
t_8->f2 = v3;
t_8->f3 = v4;
t_8->f4 = v5;
t_8->f5 = v6;
t_8->f6 = v7;
return t_8;
}
static S_fx_effect_Emitter * f_bd_s_n_48(S_reflect_Reader * v0) {
int32_t v1;
uint8_t v2;
uint8_t v3;
tn_str * v4;
int32_t v5;
int32_t v6;
float v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
S_fx_effect_Range * v12;
S_fx_effect_Range * v13;
S_fx_effect_Range * v14;
float v15;
uint8_t v16;
S_fx_effect_Range * v17;
S_fx_effect_Range * v18;
S_fx_effect_Range * v19;
S_fx_effect_Range * v20;
S_fx_effect_Range * v21;
S_fx_effect_Triple v22;
float v23;
int32_t v24;
float v25;
S_fx_effect_Triple v26;
S_fx_effect_Range * v27;
float v28;
tn_arr * v29;
tn_arr * v30;
int32_t v31;
S_fx_effect_Range * v32;
S_fx_effect_Triple v33;
tn_arr * v34;
tn_arr * v35;
uint8_t v36;
tn_arr * v37;
uint8_t v38;
uint8_t v39;
int32_t v40;
S_fx_effect_Triple v41;
S_fx_effect_Range * v42;
S_fx_effect_Range * v43;
S_fx_effect_Range * v44;
tn_arr * v45;
tn_arr * v46;
S_fx_effect_Noise * v47;
float v48;
S_fx_effect_Range * v49;
float v50;
float v51;
float v52;
uint8_t v53;
S_fx_effect_Triple v54;
S_fx_effect_Collision * v55;
tn_arr * v56;
S_fx_effect_Trail * v57;
S_fx_effect_Light * v58;
uint8_t v59;
float v60;
float v61;
int32_t v62;
tn_str * v63;
S_fx_effect_Triple v64;
float v65;
float v66;
float v67;
uint8_t v68;
float v69;
int32_t v70;
float v71;
float v72;
uint8_t v73;
S_fx_effect_Range * v74;
S_fx_effect_Range * v75;
uint8_t v76;
S_fx_effect_Range * v77;
S_fx_effect_Range * v78;
S_fx_effect_Range * v79;
tn_arr * v80;
tn_arr * v81;
tn_arr * v82;
tn_arr * v83;
uint8_t v84;
S_fx_effect_Range * v85;
S_fx_effect_Range * v86;
S_fx_effect_BySpeed * v87;
S_fx_effect_VelocityOverLife * v88;
S_fx_effect_Force * v89;
S_fx_effect_Limits * v90;
float v91;
uint8_t v92;
uint8_t v93;
S_fx_effect_Inherit * v94;
S_fx_effect_BySpeed * v95;
float v96;
int32_t v97;
S_fx_effect_Range * v98;
S_fx_effect_Range * v99;
float v100;
float v101;
tn_arr * v102;
S_fx_effect_Triple v103;
float v104;
int32_t v105;
int32_t v106;
float v107;
float v108;
tn_arr * v109;
uint8_t v110;
S_fx_effect_Trigger * v111;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
int32_t t_1 = f_get_int(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_get_bool(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_3 = f_get_bool(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_4 = f_get_str(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
int32_t t_5 = f_get_int(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
int32_t t_6 = f_get_int(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
int32_t t_8 = f_get_int(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
int32_t t_9 = f_get_int(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
int32_t t_10 = f_get_int(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
int32_t t_11 = f_get_int(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_12 = f_bd_s_n_29(v0);
v12 = t_12;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_13 = f_bd_s_n_29(v0);
v13 = t_13;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_14 = f_bd_s_n_29(v0);
v14 = t_14;
tn_ks = ks; tn_ksd = ksd;
float t_15 = f_get_f32(v0);
v15 = t_15;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_16 = f_get_bool(v0);
v16 = t_16;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_17 = f_bd_s_n_29(v0);
v17 = t_17;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_18 = f_bd_s_n_29(v0);
v18 = t_18;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_19 = f_bd_s_n_29(v0);
v19 = t_19;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_20 = f_bd_s_n_29(v0);
v20 = t_20;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_21 = f_bd_s_n_29(v0);
v21 = t_21;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_22 = f_bd_s_n_30(v0);
v22 = t_22;
tn_ks = ks; tn_ksd = ksd;
float t_23 = f_get_f32(v0);
v23 = t_23;
tn_ks = ks; tn_ksd = ksd;
int32_t t_24 = f_get_int(v0);
v24 = t_24;
tn_ks = ks; tn_ksd = ksd;
float t_25 = f_get_f32(v0);
v25 = t_25;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_26 = f_bd_s_n_30(v0);
v26 = t_26;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_27 = f_bd_s_n_29(v0);
v27 = t_27;
tn_ks = ks; tn_ksd = ksd;
float t_28 = f_get_f32(v0);
v28 = t_28;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_29 = f_bd_As_n_19(v0);
v29 = t_29;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_30 = f_bd_As_n_20(v0);
v30 = t_30;
tn_ks = ks; tn_ksd = ksd;
int32_t t_31 = f_get_int(v0);
v31 = t_31;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_32 = f_bd_s_n_29(v0);
v32 = t_32;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_33 = f_bd_s_n_30(v0);
v33 = t_33;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_34 = f_bd_As_n_21(v0);
v34 = t_34;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_35 = f_bd_As_n_20(v0);
v35 = t_35;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_36 = f_get_bool(v0);
v36 = t_36;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_37 = f_bd_As_n_20(v0);
v37 = t_37;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_38 = f_get_bool(v0);
v38 = t_38;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_39 = f_get_bool(v0);
v39 = t_39;
tn_ks = ks; tn_ksd = ksd;
int32_t t_40 = f_get_int(v0);
v40 = t_40;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_41 = f_bd_s_n_30(v0);
v41 = t_41;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_42 = f_bd_s_n_29(v0);
v42 = t_42;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_43 = f_bd_s_n_29(v0);
v43 = t_43;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_44 = f_bd_s_n_29(v0);
v44 = t_44;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_45 = f_bd_As_n_20(v0);
v45 = t_45;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_46 = f_bd_As_n_19(v0);
v46 = t_46;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Noise * t_47 = f_bd_s_n_34(v0);
v47 = t_47;
tn_ks = ks; tn_ksd = ksd;
float t_48 = f_get_f32(v0);
v48 = t_48;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_49 = f_bd_s_n_29(v0);
v49 = t_49;
tn_ks = ks; tn_ksd = ksd;
float t_50 = f_get_f32(v0);
v50 = t_50;
tn_ks = ks; tn_ksd = ksd;
float t_51 = f_get_f32(v0);
v51 = t_51;
tn_ks = ks; tn_ksd = ksd;
float t_52 = f_get_f32(v0);
v52 = t_52;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_53 = f_get_bool(v0);
v53 = t_53;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_54 = f_bd_s_n_30(v0);
v54 = t_54;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Collision * t_55 = f_bd_s_n_37(v0);
v55 = t_55;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_56 = f_bd_As_n_23(v0);
v56 = t_56;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Trail * t_57 = f_bd_s_n_39(v0);
v57 = t_57;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Light * t_58 = f_bd_s_n_40(v0);
v58 = t_58;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_59 = f_get_bool(v0);
v59 = t_59;
tn_ks = ks; tn_ksd = ksd;
float t_60 = f_get_f32(v0);
v60 = t_60;
tn_ks = ks; tn_ksd = ksd;
float t_61 = f_get_f32(v0);
v61 = t_61;
tn_ks = ks; tn_ksd = ksd;
int32_t t_62 = f_get_int(v0);
v62 = t_62;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_63 = f_get_str(v0);
v63 = t_63;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_64 = f_bd_s_n_30(v0);
v64 = t_64;
tn_ks = ks; tn_ksd = ksd;
float t_65 = f_get_f32(v0);
v65 = t_65;
tn_ks = ks; tn_ksd = ksd;
float t_66 = f_get_f32(v0);
v66 = t_66;
tn_ks = ks; tn_ksd = ksd;
float t_67 = f_get_f32(v0);
v67 = t_67;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_68 = f_get_bool(v0);
v68 = t_68;
tn_ks = ks; tn_ksd = ksd;
float t_69 = f_get_f32(v0);
v69 = t_69;
tn_ks = ks; tn_ksd = ksd;
int32_t t_70 = f_get_int(v0);
v70 = t_70;
tn_ks = ks; tn_ksd = ksd;
float t_71 = f_get_f32(v0);
v71 = t_71;
tn_ks = ks; tn_ksd = ksd;
float t_72 = f_get_f32(v0);
v72 = t_72;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_73 = f_get_bool(v0);
v73 = t_73;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_74 = f_bd_s_n_29(v0);
v74 = t_74;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_75 = f_bd_s_n_29(v0);
v75 = t_75;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_76 = f_get_bool(v0);
v76 = t_76;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_77 = f_bd_s_n_29(v0);
v77 = t_77;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_78 = f_bd_s_n_29(v0);
v78 = t_78;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_79 = f_bd_s_n_29(v0);
v79 = t_79;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_80 = f_bd_As_n_20(v0);
v80 = t_80;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_81 = f_bd_As_n_19(v0);
v81 = t_81;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_82 = f_bd_As_n_19(v0);
v82 = t_82;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_83 = f_bd_As_n_19(v0);
v83 = t_83;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_84 = f_get_bool(v0);
v84 = t_84;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_85 = f_bd_s_n_29(v0);
v85 = t_85;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_86 = f_bd_s_n_29(v0);
v86 = t_86;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_BySpeed * t_87 = f_bd_s_n_41(v0);
v87 = t_87;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_VelocityOverLife * t_88 = f_bd_s_n_42(v0);
v88 = t_88;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Force * t_89 = f_bd_s_n_43(v0);
v89 = t_89;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Limits * t_90 = f_bd_s_n_44(v0);
v90 = t_90;
tn_ks = ks; tn_ksd = ksd;
float t_91 = f_get_f32(v0);
v91 = t_91;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_92 = f_get_bool(v0);
v92 = t_92;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_93 = f_get_bool(v0);
v93 = t_93;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Inherit * t_94 = f_bd_s_n_45(v0);
v94 = t_94;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_BySpeed * t_95 = f_bd_s_n_41(v0);
v95 = t_95;
tn_ks = ks; tn_ksd = ksd;
float t_96 = f_get_f32(v0);
v96 = t_96;
tn_ks = ks; tn_ksd = ksd;
int32_t t_97 = f_get_int(v0);
v97 = t_97;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_98 = f_bd_s_n_29(v0);
v98 = t_98;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_99 = f_bd_s_n_29(v0);
v99 = t_99;
tn_ks = ks; tn_ksd = ksd;
float t_100 = f_get_f32(v0);
v100 = t_100;
tn_ks = ks; tn_ksd = ksd;
float t_101 = f_get_f32(v0);
v101 = t_101;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_102 = f_bd_Astr(v0);
v102 = t_102;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_103 = f_bd_s_n_30(v0);
v103 = t_103;
tn_ks = ks; tn_ksd = ksd;
float t_104 = f_get_f32(v0);
v104 = t_104;
tn_ks = ks; tn_ksd = ksd;
int32_t t_105 = f_get_int(v0);
v105 = t_105;
tn_ks = ks; tn_ksd = ksd;
int32_t t_106 = f_get_int(v0);
v106 = t_106;
tn_ks = ks; tn_ksd = ksd;
float t_107 = f_get_f32(v0);
v107 = t_107;
tn_ks = ks; tn_ksd = ksd;
float t_108 = f_get_f32(v0);
v108 = t_108;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_109 = f_bd_Astr(v0);
v109 = t_109;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_110 = f_get_bool(v0);
v110 = t_110;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Trigger * t_111 = f_bd_s_n_47(v0);
v111 = t_111;
S_fx_effect_Emitter * t_112 = tn_alloc(sizeof(S_fx_effect_Emitter));
t_112->f0 = v1;
t_112->f1 = v2;
t_112->f2 = v3;
t_112->f3 = v4;
t_112->f4 = v5;
t_112->f5 = v6;
t_112->f6 = v7;
t_112->f7 = v8;
t_112->f8 = v9;
t_112->f9 = v10;
t_112->f10 = v11;
t_112->f11 = v12;
t_112->f12 = v13;
t_112->f13 = v14;
t_112->f14 = v15;
t_112->f15 = v16;
t_112->f16 = v17;
t_112->f17 = v18;
t_112->f18 = v19;
t_112->f19 = v20;
t_112->f20 = v21;
t_112->f21 = v22;
t_112->f22 = v23;
t_112->f23 = v24;
t_112->f24 = v25;
t_112->f25 = v26;
t_112->f26 = v27;
t_112->f27 = v28;
t_112->f28 = v29;
t_112->f29 = v30;
t_112->f30 = v31;
t_112->f31 = v32;
t_112->f32 = v33;
t_112->f33 = v34;
t_112->f34 = v35;
t_112->f35 = v36;
t_112->f36 = v37;
t_112->f37 = v38;
t_112->f38 = v39;
t_112->f39 = v40;
t_112->f40 = v41;
t_112->f41 = v42;
t_112->f42 = v43;
t_112->f43 = v44;
t_112->f44 = v45;
t_112->f45 = v46;
t_112->f46 = v47;
t_112->f47 = v48;
t_112->f48 = v49;
t_112->f49 = v50;
t_112->f50 = v51;
t_112->f51 = v52;
t_112->f52 = v53;
t_112->f53 = v54;
t_112->f54 = v55;
t_112->f55 = v56;
t_112->f56 = v57;
t_112->f57 = v58;
t_112->f58 = v59;
t_112->f59 = v60;
t_112->f60 = v61;
t_112->f61 = v62;
t_112->f62 = v63;
t_112->f63 = v64;
t_112->f64 = v65;
t_112->f65 = v66;
t_112->f66 = v67;
t_112->f67 = v68;
t_112->f68 = v69;
t_112->f69 = v70;
t_112->f70 = v71;
t_112->f71 = v72;
t_112->f72 = v73;
t_112->f73 = v74;
t_112->f74 = v75;
t_112->f75 = v76;
t_112->f76 = v77;
t_112->f77 = v78;
t_112->f78 = v79;
t_112->f79 = v80;
t_112->f80 = v81;
t_112->f81 = v82;
t_112->f82 = v83;
t_112->f83 = v84;
t_112->f84 = v85;
t_112->f85 = v86;
t_112->f86 = v87;
t_112->f87 = v88;
t_112->f88 = v89;
t_112->f89 = v90;
t_112->f90 = v91;
t_112->f91 = v92;
t_112->f92 = v93;
t_112->f93 = v94;
t_112->f94 = v95;
t_112->f95 = v96;
t_112->f96 = v97;
t_112->f97 = v98;
t_112->f98 = v99;
t_112->f99 = v100;
t_112->f100 = v101;
t_112->f101 = v102;
t_112->f102 = v103;
t_112->f103 = v104;
t_112->f104 = v105;
t_112->f105 = v106;
t_112->f106 = v107;
t_112->f107 = v108;
t_112->f108 = v109;
t_112->f109 = v110;
t_112->f110 = v111;
return t_112;
}
static tn_arr * f_bd_As_n_25(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22531803325);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22531803325);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) { 
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Emitter * t_4 = f_bd_s_n_48(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((S_fx_effect_Emitter * *)v1->p)[v1->len++] = t_4;
}

}

return v1;
}
static S_fx_effect_ForceField * f_bd_s_n_49(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
uint8_t v2;
float v3;
float v4;
float v5;
S_fx_effect_Triple v6;
float v7;
float v8;
float v9;
float v10;
float v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_get_bool(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_6 = f_bd_s_n_30(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
float t_8 = f_get_f32(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
float t_9 = f_get_f32(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
float t_10 = f_get_f32(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
float t_11 = f_get_f32(v0);
v11 = t_11;
S_fx_effect_ForceField * t_12 = tn_alloc(sizeof(S_fx_effect_ForceField));
t_12->f0 = v1;
t_12->f1 = v2;
t_12->f2 = v3;
t_12->f3 = v4;
t_12->f4 = v5;
t_12->f5 = v6;
t_12->f6 = v7;
t_12->f7 = v8;
t_12->f8 = v9;
t_12->f9 = v10;
t_12->f10 = v11;
return t_12;
}
static tn_arr * f_bd_As_n_26(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22531803348);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22531803348);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_ForceField * t_6 = f_bd_s_n_49(v0);
static const int32_t D_7[] = { 0, 3, 60, 0 };
S_fx_effect_ForceField * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_ForceField * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_MaterialTrack * f_bd_s_n_50(S_reflect_Reader * v0) {
tn_str * v1;
tn_arr * v2;
float v3;
float v4;
tn_arr * v5;
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_1 = f_get_str(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_2 = f_bd_As_n_20(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_5 = f_bd_Astr(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_6 = f_get_str(v0);
v6 = t_6;
S_fx_effect_MaterialTrack * t_7 = tn_alloc(sizeof(S_fx_effect_MaterialTrack));
t_7->f0 = v1;
t_7->f1 = v2;
t_7->f2 = v3;
t_7->f3 = v4;
t_7->f4 = v5;
t_7->f5 = v6;
return t_7;
}
static tn_arr * f_bd_As_n_27(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22531803366);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22531803366);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_MaterialTrack * t_6 = f_bd_s_n_50(v0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_7[] = { 0, 3, 40, 4, 0, 12, 8, 13, 16, 16, 24, 12, 1, 2, 20, 0, 2, 8, 12 };
#else
static const int32_t D_7[] = { 0, 3, 24, 4, 0, 12, 4, 13, 16, 16, 20, 12, 1, 2, 20, 0, 2, 4, 12 };
#endif
S_fx_effect_MaterialTrack * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_MaterialTrack * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Model * f_bd_s_n_51(S_reflect_Reader * v0) {
tn_str * v1;
tn_str * v2;
float v3;
uint8_t v4;
uint8_t v5;
tn_arr * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_1 = f_get_str(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_2 = f_get_str(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_4 = f_get_bool(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_6 = f_bd_As_n_27(v0);
v6 = t_6;
S_fx_effect_Model * t_7 = tn_alloc(sizeof(S_fx_effect_Model));
t_7->f0 = v1;
t_7->f1 = v2;
t_7->f2 = v3;
t_7->f3 = v4;
t_7->f4 = v5;
t_7->f5 = v6;
return t_7;
}
static S_fx_effect_Effect * f_bd_s_n_52(S_reflect_Reader * v0) {
tn_arr * v1;
tn_arr * v2;
S_fx_effect_Model * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_1 = f_bd_As_n_25(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_2 = f_bd_As_n_26(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Model * t_3 = f_bd_s_n_51(v0);
v3 = t_3;
S_fx_effect_Effect * t_4 = tn_alloc(sizeof(S_fx_effect_Effect));
t_4->f0 = v1;
t_4->f1 = v2;
t_4->f2 = v3;
return t_4;
}
static tn_enum * f_decode_s_n_9(tn_arr * v0) {
S_reflect_Reader * v1;
S_fx_effect_Effect * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_reflect_Reader * t_1 = f_reader_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Effect * t_2 = f_bd_s_n_52(v1);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
f_done_reflect(v1);
tn_str * t_3 = v1->f3;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)))) {
tn_str * t_5 = v1->f3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_364));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_364));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_364 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_364 *)t_6)->f0 = t_5;
#endif
return t_6;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_69a39021));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_451337a6));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_69a39021 *)t_7)->f0 = v2;
#else
((V_451337a6 *)t_7)->f0 = v2;
#endif
return t_7;
}
static inline int64_t f_graph_play_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_graph_play_Play * t_1 = *(S_graph_play_Play * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_graph_play(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t PlayDo;
enum { PlayDo_FACTS = 0, PlayDo_END = 1, PlayDo_START = 2, PlayDo_START_SHARED = 3, PlayDo_NAMES = 4, PlayDo_SOURCES = 5, PlayDo_PARAM = 6, PlayDo_NAMED = 7, PlayDo_BURST = 8, PlayDo_VIEW = 9, PlayDo_STEP = 10, PlayDo_STEP_GAS = 11, PlayDo_DRAW = 12, PlayDo_SEED = 13, PlayDo_CARD_PLACES = 14, PlayDo_CARD_LOOKS = 15, PlayDo_CLEAR = 16 };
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
#ifndef FL_TYPE_fl_fn_PlayDo_long_long_ptr_ptr__long
#define FL_TYPE_fl_fn_PlayDo_long_long_ptr_ptr__long
typedef struct { int64_t (*fn)(void *ctx, PlayDo, int64_t, int64_t, void *, void *); void *ctx; } fl_fn_PlayDo_long_long_ptr_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_PlayDo_long_long_ptr_ptr__long) == FL_ALIGNOF(void *));
#endif
fl_fn_PlayDo_long_long_ptr_ptr__long nemi_fdg_graph_play(void *host);
fl_str nemi_fdg_graph_card_fault(fl_arr_u8 effect, int32_t has, fl_str look, fl_str program, fl_arr_int customs);
fl_str nemi_fdg_graph_settings_fault(int64_t room, int64_t burst, int32_t has, fl_arr_f32 numbers, fl_arr_f32 sizes, fl_arr_f32 colours, fl_arr_f32 drags);
fl_arr_f32 nemi_fdg_graph_curves(fl_arr_f32 sizes, fl_arr_f32 colours, fl_arr_f32 drags);
fl_str nemi_fdg_graph_look_fault(fl_arr_u8 text, bool birth_random, fl_arr_int sources);
int32_t nemi_fdg_graph_choice(int32_t wants, bool is_cloud, bool has_names, bool serves);
fl_str nemi_fdg_graph_choice_fault(int32_t n);
fl_str nemi_fdg_graph_fingerprint(fl_str graph, fl_str changes, fl_arr_long flags, bool owned, fl_arr_f32 cloud, int32_t whole, int64_t volume, fl_arr_u8 files);
int32_t nemi_fdg_graph_take(fl_arr_f32 rows, fl_arr_f32 given, fl_arr_f32 next, fl_arr_int counts);
bool nemi_fdg_graph_inputs_go_on(fl_arr_f32 old, fl_arr_f32 a1, fl_arr_f32 values);
static int64_t fl_shim_43d4c605(void *ctx, PlayDo a0, int64_t a1, int64_t a2, void * a3, void * a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *, void *))*(void **)ctx)(ctx, (uint8_t)(a0), (int64_t)(a1), (int64_t)(a2), (void *)(a3), (void *)(a4));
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
__attribute__((visibility("default"))) fl_fn_PlayDo_long_long_ptr_ptr__long nemi_fdg_graph_play(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_graph_play_of(q0);
		tn_lib_ok();
		fl_fn_PlayDo_long_long_ptr_ptr__long r = (fl_fn_PlayDo_long_long_ptr_ptr__long){ fl_shim_43d4c605, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_PlayDo_long_long_ptr_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_card_fault(fl_arr_u8 fl_a0, int32_t fl_a1, fl_str fl_a2, fl_str fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_str * x = f_graph_card_fault(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_settings_fault(int64_t fl_a0, int64_t fl_a1, int32_t fl_a2, fl_arr_f32 fl_a3, fl_arr_f32 fl_a4, fl_arr_f32 fl_a5, fl_arr_f32 fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(4);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_str * x = f_graph_settings_fault(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) fl_arr_f32 nemi_fdg_graph_curves(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * x = f_graph_curves(q0, q1, q2);
		tn_lib_ok();
		fl_arr_f32 r = (fl_arr_f32){ (float *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_f32 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_look_fault(fl_arr_u8 fl_a0, bool fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_str * x = f_graph_look_fault(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_graph_choice(int32_t fl_a0, bool fl_a1, bool fl_a2, bool fl_a3) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_graph_choice((int32_t)(fl_a0), (uint8_t)((fl_a1) != 0), (uint8_t)((fl_a2) != 0), (uint8_t)((fl_a3) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_choice_fault(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_graph_choice_fault(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_fingerprint(fl_str fl_a0, fl_str fl_a1, fl_arr_long fl_a2, bool fl_a3, fl_arr_f32 fl_a4, int32_t fl_a5, int64_t fl_a6, fl_arr_u8 fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int32_t q5 = (int32_t)(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_str * x = f_graph_fingerprint(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_graph_take(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, fl_arr_int fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_graph_take(&s0, &s1, &s2, &s3);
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
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		int32_t x = f_graph_take(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_graph_inputs_go_on(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_graph_inputs_go_on(&s0, &s1, &s2);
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
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		uint8_t x = f_graph_inputs_go_on(q0, q1, q2);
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
