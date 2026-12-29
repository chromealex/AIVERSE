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
typedef struct S_real_Fix S_real_Fix;
typedef struct S_real__Digits S_real__Digits;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_scene_lights2_Glow S_scene_lights2_Glow;
typedef struct S_scene_lights2_MapLamp S_scene_lights2_MapLamp;
typedef struct S_scene_lights2_Flash S_scene_lights2_Flash;
typedef struct S_scene_lights2_SkyPalette S_scene_lights2_SkyPalette;
typedef struct S_scene_lights2_SkyRules S_scene_lights2_SkyRules;
typedef struct S_scene_lights2_SkyLight S_scene_lights2_SkyLight;
typedef struct S_scene_lights2_SkyNow S_scene_lights2_SkyNow;
typedef struct S_scene_lights2_SkyPreview S_scene_lights2_SkyPreview;
typedef struct S_scene_lights2_LitType S_scene_lights2_LitType;
typedef struct S_scene_lights2_AbilityEffect S_scene_lights2_AbilityEffect;
typedef struct S_scene_lights2_TypeLights S_scene_lights2_TypeLights;
typedef struct S_scene_lights2_LampPlace S_scene_lights2_LampPlace;
typedef struct S_scene_lights2_Lamp S_scene_lights2_Lamp;
typedef struct S_scene_lights2_SkyMood S_scene_lights2_SkyMood;
typedef struct S_scene_lights2__Read S_scene_lights2__Read;
typedef struct S_scene_lights2__Preset S_scene_lights2__Preset;
typedef struct S_scene_lights2__Pick S_scene_lights2__Pick;
typedef struct S_view_fields_Block S_view_fields_Block;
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
struct S_real_Fix { int64_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Fix) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Fix, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Fix) == 8, "layout");
#endif
struct S_real__Digits { int64_t f1; int64_t f2; int64_t f3; double f4; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real__Digits) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_real__Digits, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_real__Digits, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_real__Digits, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_real__Digits, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_real__Digits, f0) == 32, "layout");
_Static_assert(sizeof(struct S_real__Digits) == 40, "layout");
#endif
struct S_game_rows_At { int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_At) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_At, f0) == 0, "layout");
_Static_assert(sizeof(struct S_game_rows_At) == 4, "layout");
#endif
struct S_scene_lights2_Glow { S_vec3 f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; int32_t f7; float f8; float f9; float f10; float f11; float f12; float f13; float f14; float f15; float f16; int32_t f17; float f18; int32_t f19; int32_t f20; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_Glow) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f13) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f14) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f15) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f16) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f17) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f18) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f19) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Glow, f20) == 88, "layout");
_Static_assert(sizeof(struct S_scene_lights2_Glow) == 92, "layout");
#endif
struct S_scene_lights2_MapLamp { S_scene_lights2_Glow f0; float f1; float f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_MapLamp) + 7) / 8 == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_MapLamp, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_MapLamp, f1) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_MapLamp, f2) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_MapLamp, f3) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_MapLamp, f4) == 104, "layout");
_Static_assert(sizeof(struct S_scene_lights2_MapLamp) == 108, "layout");
#endif
struct S_scene_lights2_Flash { int32_t f0; S_vec3 f1; float f2; float f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_Flash) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Flash, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Flash, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Flash, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Flash, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Flash, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Flash, f5) == 28, "layout");
_Static_assert(sizeof(struct S_scene_lights2_Flash) == 32, "layout");
#endif
struct S_scene_lights2_SkyPalette { S_vec3 f0; S_vec3 f1; S_vec3 f2; S_vec3 f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_SkyPalette) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPalette, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPalette, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPalette, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPalette, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPalette, f4) == 48, "layout");
_Static_assert(sizeof(struct S_scene_lights2_SkyPalette) == 52, "layout");
#endif
struct S_scene_lights2_SkyRules { S_scene_lights2_SkyPalette f0; S_scene_lights2_SkyPalette f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; float f7; float f8; float f9; float f10; float f11; float f12; float f13; float f14; float f15; float f16; int32_t f17; S_vec3 f18; float f19; float f20; int32_t f21; S_vec3 f22; S_vec3 f23; float f24; float f25; int32_t f26; int32_t f27; S_vec3 f28; float f29; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_SkyRules) + 7) / 8 == 31, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f1) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f2) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f3) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f4) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f5) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f6) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f7) == 124, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f8) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f9) == 132, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f10) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f11) == 140, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f12) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f13) == 148, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f14) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f15) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f16) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f17) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f18) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f19) == 180, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f20) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f21) == 188, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f22) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f23) == 204, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f24) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f25) == 220, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f26) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f27) == 228, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f28) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyRules, f29) == 244, "layout");
_Static_assert(sizeof(struct S_scene_lights2_SkyRules) == 248, "layout");
#endif
struct S_scene_lights2_SkyLight { S_vec3 f0; float f1; S_vec3 f2; S_vec3 f3; S_vec3 f4; S_vec3 f5; float f6; float f7; S_vec3 f8; float f9; S_vec3 f10; float f11; float f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_SkyLight) + 7) / 8 == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f5) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f6) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f7) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f8) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f9) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f10) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f11) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f12) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f13) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f15) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyLight, f16) == 120, "layout");
_Static_assert(sizeof(struct S_scene_lights2_SkyLight) == 124, "layout");
#endif
struct S_scene_lights2_SkyNow { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_SkyNow) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyNow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyNow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyNow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyNow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyNow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyNow, f5) == 20, "layout");
_Static_assert(sizeof(struct S_scene_lights2_SkyNow) == 24, "layout");
#endif
struct S_scene_lights2_SkyPreview { int32_t f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_SkyPreview) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPreview, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPreview, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPreview, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyPreview, f3) == 12, "layout");
_Static_assert(sizeof(struct S_scene_lights2_SkyPreview) == 16, "layout");
#endif
struct S_scene_lights2_LitType { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_LitType) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LitType, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LitType, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LitType, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LitType, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LitType, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LitType, f5) == 20, "layout");
_Static_assert(sizeof(struct S_scene_lights2_LitType) == 24, "layout");
#endif
struct S_scene_lights2_AbilityEffect { int32_t f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_AbilityEffect) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_AbilityEffect, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_AbilityEffect, f1) == 4, "layout");
_Static_assert(sizeof(struct S_scene_lights2_AbilityEffect) == 8, "layout");
#endif
struct S_scene_lights2_TypeLights { int32_t f0; int32_t f1; float f2; int32_t f3; S_scene_lights2_Flash f4; S_scene_lights2_Flash f5; S_scene_lights2_Flash f6; S_scene_lights2_Flash f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_TypeLights) + 7) / 8 == 18, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f5) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f6) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_TypeLights, f7) == 112, "layout");
_Static_assert(sizeof(struct S_scene_lights2_TypeLights) == 144, "layout");
#endif
struct S_scene_lights2_LampPlace { S_vec3 f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_LampPlace) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_LampPlace, f9) == 44, "layout");
_Static_assert(sizeof(struct S_scene_lights2_LampPlace) == 48, "layout");
#endif
struct S_scene_lights2_Lamp { S_vec3 f0; float f1; S_vec3 f2; float f3; float f4; float f5; float f6; S_vec3 f7; float f8; float f9; float f10; float f11; int32_t f12; float f13; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_Lamp) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f9) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f10) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f11) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f12) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_Lamp, f13) == 76, "layout");
_Static_assert(sizeof(struct S_scene_lights2_Lamp) == 80, "layout");
#endif
struct S_scene_lights2_SkyMood { S_vec3 f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2_SkyMood) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2_SkyMood, f8) == 40, "layout");
_Static_assert(sizeof(struct S_scene_lights2_SkyMood) == 44, "layout");
#endif
struct S_scene_lights2__Read { uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2__Read) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Read, f0) == 0, "layout");
_Static_assert(sizeof(struct S_scene_lights2__Read) == 1, "layout");
#endif
struct S_scene_lights2__Preset { float f0; float f1; float f2; float f3; float f4; S_scene_lights2_SkyPalette f5; S_scene_lights2_SkyPalette f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2__Preset) + 7) / 8 == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Preset, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Preset, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Preset, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Preset, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Preset, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Preset, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Preset, f6) == 72, "layout");
_Static_assert(sizeof(struct S_scene_lights2__Preset) == 124, "layout");
#endif
typedef struct { int32_t tag; S_real__Digits v0_0; } E_6f35766f;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_6f35766f) == 48, "layout");
_Static_assert(__builtin_offsetof(E_6f35766f, v0_0) == 8, "layout");
#endif
typedef struct { int32_t tag; S_real_Fix v0_0; } E_51123c24;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_51123c24) == 16, "layout");
_Static_assert(__builtin_offsetof(E_51123c24, v0_0) == 8, "layout");
#endif
struct S_game_rows_Doc { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Doc) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f2) == 16, "layout");
#endif
struct S_scene_lights2__Pick { S_view_fields_Block * f1; S_view_fields_Block * f2; S_scene_lights2__Read f0; uint8_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_lights2__Pick) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Pick, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Pick, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Pick, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Pick, f3) == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_lights2__Pick, f4) == 18, "layout");
struct S_view_fields_Block { S_game_rows_Doc * f0; int64_t f5; S_game_rows_At f1; int32_t f2; int32_t f3; int32_t f4; int32_t f6; };
_Static_assert((sizeof(struct S_view_fields_Block) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Block, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Block, f5) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Block, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Block, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Block, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Block, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Block, f6) == 32, "layout");
#else
struct S_view_fields_Block { int64_t f5; S_game_rows_Doc * f0; S_game_rows_At f1; int32_t f2; int32_t f3; int32_t f4; int32_t f6; };
#endif
typedef struct { int32_t tag; S_scene_lights2__Preset f0; } V_33e86e17;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_33e86e17) + 7) / 8 == 16, "layout");
_Static_assert(__builtin_offsetof(V_33e86e17, f0) == 4, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_55;
_Static_assert((sizeof(V_caa9cd69_55) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_55, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_55;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_atan2f atan2f
#define x_expf expf
#define x_fmodf fmodf
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static S_game_rows_Doc * f__rows_of_scene_lights(tn_arr * v0, tn_arr * v1);
static tn_arr * f_types_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, uint8_t v8);
static void f_glow(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3);
static tn_arr * f_of_map(tn_arr * v0, tn_arr * v1, int32_t v2, uint8_t v3);
static tn_str * f_rules_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, uint8_t v4, tn_arr * v5);
static void f_sky_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, double v4, float v5);
static void f_mood_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, double v3, double v4, float v5, tn_arr * v6);
static void f_lamps_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, float v4, tn_arr * v5, uint8_t v6);
static void f_lamp_scene_lights(tn_arr * v0, S_vec3 v1, float v2, float v3, float v4, float v5, tn_arr * v6);
static inline float f_level_scene_lights(tn_arr * v0, float v1, float v2, float v3, uint8_t v4, float v5);
static inline S_vec3 f_sun(S_vec3 v0, float v1);
static inline float f_lightning_scene_lights(double v0, float v1);
static E_6f35766f f__digits_real(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline float f_sinf(float v0);
static inline float f_cosf(float v0);
static inline float f_atan2f_math(float v0, float v1);
static inline float f_expf(float v0);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline float f_fmodf_scene_lights(float v0, float v1);
static inline float f__within_scene_lights(float v0, float v1, float v2);
static inline S_vec3 f__mix_scene_lights(S_vec3 v0, S_vec3 v1, float v2);
static inline S_vec3 f__times_scene_lights(S_vec3 v0, float v1);
static inline float f__smooth_scene_lights(float v0, float v1, float v2);
static inline S_vec3 f__unit_scene_lights(S_vec3 v0);
static inline float f__part_scene_lights(float v0);
static inline float f__number_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, tn_str * v2, float v3);
static inline S_vec3 f__three_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, tn_str * v2, S_vec3 v3);
static inline float f__halo(S_scene_lights2__Read v0, S_view_fields_Block * v1, float v2);
static inline S_scene_lights2_Flash f__flash(S_scene_lights2__Read v0, S_game_rows_Doc * v1, S_game_rows_At v2, S_scene_lights2_Flash v3);
static inline S_scene_lights2_Glow f__glow_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1);
static inline S_scene_lights2_Glow f_glow_of(S_game_rows_Doc * v0, uint8_t v1);
static tn_arr * f_map_lamps(S_game_rows_Doc * v0, int32_t v1, uint8_t v2);
static inline S_scene_lights2_Flash f__ability(tn_arr * v0, int32_t v1, int32_t v2);
static tn_arr * f_types_scene_lights_n(S_game_rows_Doc * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, uint8_t v7);
static void f__lamp_on(S_scene_lights2__Read v0, S_game_rows_Doc * v1, S_game_rows_At v2, tn_arr * v3);
static inline S_scene_lights2_SkyPalette f__no_day(void);
static tn_enum * f__preset(tn_str * v0);
static inline float f__pick_scene_lights(S_scene_lights2__Pick * v0, tn_str * v1, float v2, float v3);
static inline int32_t f__pick_flag(S_scene_lights2__Pick * v0, tn_str * v1, uint8_t v2);
static tn_enum * f__pick_list(S_scene_lights2__Pick * v0, tn_str * v1, int32_t v2);
static inline S_scene_lights2_SkyPalette f__colours_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, S_scene_lights2_SkyPalette v2, float v3);
static inline S_vec3 f__bright_scene_lights(S_vec3 v0);
static tn_str * f_rules_scene_lights_n(S_game_rows_Doc * v0, S_scene_lights2_SkyLight v1, tn_arr * v2, uint8_t v3, tn_arr * v4);
static inline float f__said_scene_lights(float v0, float v1);
static inline uint8_t f__any_scene_lights(tn_arr * v0);
static inline S_vec3 f_sun_at(S_vec3 v0, float v1);
static inline float f__height_scene_lights(float v0);
static inline S_vec3 f__sun_at(S_vec3 v0, float v1, float v2);
static inline float f_lightning_scene_lights_n(double v0, float v1);
static void f_sky_scene_lights_n(S_scene_lights2_SkyRules v0, tn_arr * v1, tn_arr * v2, S_scene_lights2_SkyPreview v3, double v4, float v5);
static inline S_scene_lights2_SkyMood f_mood_scene_lights_n(S_scene_lights2_SkyRules v0, S_scene_lights2_SkyNow v1, S_scene_lights2_SkyPreview v2, double v3, double v4, float v5);
static inline float f__hash_scene_lights(float v0);
static inline float f_level_scene_lights_n(S_scene_lights2_Glow v0, float v1, float v2, float v3, uint8_t v4, float v5);
static inline S_scene_lights2_Lamp f_lamp_scene_lights_n(S_scene_lights2_Glow v0, S_vec3 v1, float v2, float v3, float v4, float v5);
static void f_lamps_scene_lights_n(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, float v4, S_scene_lights2_SkyMood v5, uint8_t v6);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static inline uint8_t f_is_object_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_text_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_number_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int64_t f__mark_view_fields(int32_t v0, int32_t v1);
static S_view_fields_Block * f_open_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f__is_view_fields(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static inline S_game_rows_At f_part_view_fields(S_view_fields_Block * v0, tn_str * v1);
static S_view_fields_Block * f_below_view_fields(S_view_fields_Block * v0, tn_str * v1);
static inline uint8_t f_has_view_fields(S_view_fields_Block * v0, tn_str * v1);
static tn_str * f_word_view_fields(S_view_fields_Block * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_flag_view_fields(S_view_fields_Block * v0, tn_str * v1, uint8_t v2);
static inline float f_exact_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, float v3);
static tn_enum * f_list_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline double f_float_real(S_real_Fix v0);
static E_51123c24 f_read_real(S_real_Fix v0, tn_arr * v1, int32_t v2, int32_t v3);
static S_game_rows_Doc * f__rows_of_scene_lights(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
return t_1;
}
static tn_arr * f_types_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, uint8_t v8) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = f__rows_of_scene_lights(v0, v1);
tn_ks = ks; tn_ksd = 0;
tn_arr * t_2 = f_types_scene_lights_n(t_1, v2, v3, v4, v5, v6, v7, v8);
return t_2;
}
static void f_glow(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
S_game_rows_Doc * t_2 = f__rows_of_scene_lights(v0, v1);
S_scene_lights2_Glow t_3 = f_glow_of(t_2, v2);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 30299652110, t_1, v3->len);
((S_scene_lights2_Glow *)v3->p)[t_1] = t_3;
}
static tn_arr * f_of_map(tn_arr * v0, tn_arr * v1, int32_t v2, uint8_t v3) {
S_game_rows_Doc * t_1 = f__rows_of_scene_lights(v0, v1);
tn_arr * t_2 = f_map_lamps(t_1, v2, v3);
return t_2;
}
static tn_str * f_rules_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, uint8_t v4, tn_arr * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = f__rows_of_scene_lights(v0, v1);
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 30299652119, t_2, v2->len);
S_scene_lights2_SkyLight t_3 = ((S_scene_lights2_SkyLight *)v2->p)[t_2];
tn_ks = ks; tn_ksd = 0;
tn_str * t_4 = f_rules_scene_lights_n(t_1, t_3, v3, v4, v5);
return t_4;
}
static void f_sky_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, double v4, float v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 30299652123, t_1, v0->len);
S_scene_lights2_SkyRules t_2 = ((S_scene_lights2_SkyRules *)v0->p)[t_1];
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 30299652123, t_3, v3->len);
S_scene_lights2_SkyPreview t_4 = ((S_scene_lights2_SkyPreview *)v3->p)[t_3];
tn_ks = ks; tn_ksd = 0;
f_sky_scene_lights_n(t_2, v1, v2, t_4, v4, v5);
}
static void f_mood_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, double v3, double v4, float v5, tn_arr * v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 30299652127, t_2, v0->len);
S_scene_lights2_SkyRules t_3 = ((S_scene_lights2_SkyRules *)v0->p)[t_2];
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 30299652127, t_4, v1->len);
S_scene_lights2_SkyNow t_5 = ((S_scene_lights2_SkyNow *)v1->p)[t_4];
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 30299652127, t_6, v2->len);
S_scene_lights2_SkyPreview t_7 = ((S_scene_lights2_SkyPreview *)v2->p)[t_6];
S_scene_lights2_SkyMood t_8 = f_mood_scene_lights_n(t_3, t_5, t_7, v3, v4, v5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v6->len, 0)) tn_panic(1, 30299652127, t_1, v6->len);
((S_scene_lights2_SkyMood *)v6->p)[t_1] = t_8;
}
static void f_lamps_scene_lights(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, float v4, tn_arr * v5, uint8_t v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v5->len, 0)) tn_panic(1, 30299652131, t_1, v5->len);
S_scene_lights2_SkyMood t_2 = ((S_scene_lights2_SkyMood *)v5->p)[t_1];
tn_ks = ks; tn_ksd = 0;
f_lamps_scene_lights_n(v0, v1, v2, v3, v4, t_2, v6);
}
static void f_lamp_scene_lights(tn_arr * v0, S_vec3 v1, float v2, float v3, float v4, float v5, tn_arr * v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 30299652134, t_2, v0->len);
S_scene_lights2_Glow t_3 = ((S_scene_lights2_Glow *)v0->p)[t_2];
S_scene_lights2_Lamp t_4 = f_lamp_scene_lights_n(t_3, v1, v2, v3, v4, v5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v6->len, 0)) tn_panic(1, 30299652134, t_1, v6->len);
((S_scene_lights2_Lamp *)v6->p)[t_1] = t_4;
}
static inline float f_level_scene_lights(tn_arr * v0, float v1, float v2, float v3, uint8_t v4, float v5) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 30299652138, t_1, v0->len);
S_scene_lights2_Glow t_2 = ((S_scene_lights2_Glow *)v0->p)[t_1];
float t_3 = f_level_scene_lights_n(t_2, v1, v2, v3, v4, v5);
return t_3;
}
static inline S_vec3 f_sun(S_vec3 v0, float v1) {
S_vec3 t_1 = f_sun_at(v0, v1);
return t_1;
}
static inline float f_lightning_scene_lights(double v0, float v1) {
float t_1 = f_lightning_scene_lights_n(v0, v1);
return t_1;
}
static E_6f35766f f__digits_real(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3) {
uint8_t v4;
int32_t v5;
int32_t v6;
int64_t v7;
double v8;
int32_t v9;
int64_t v10;
int64_t v11;
int32_t v12;
uint8_t t_1 = (v1 < v2);
if (t_1) {
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 124000403588, t_2, v0->len);
int32_t t_3 = ((tn_u8 *)v0->p)[t_2];
t_1 = (t_3 == 45);
}
v4 = t_1;
int32_t t_4;
uint8_t t_5 = v4;
if (!t_5) {
uint8_t t_6 = (v1 < v2);
if (t_6) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 124000403589, t_7, v0->len);
int32_t t_8 = ((tn_u8 *)v0->p)[t_7];
t_6 = (t_8 == 43);
}
t_5 = t_6;
}
uint8_t t_9 = t_5;
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_10), 0)) tn_panic(217, 124000403589, 0, 0);
t_4 = t_10;
break;
}
default: {
t_4 = v1;
break;
}
}
v5 = t_4;
v6 = v5;
v7 = INT64_C(0);
int64_t l_11 = v0->len; void *d_11 = v0->p;
for (;;) { 
uint8_t t_12 = (v6 < v2);
if (t_12) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 18, &t_13), 0)) tn_panic(217, 124000403592, 0, 0);
t_12 = (v6 < t_13);
}
uint8_t t_14 = t_12;
if (t_14) {
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_11, 0)) tn_panic(1, 124000403592, t_15, l_11);
int32_t t_16 = ((tn_u8 *)d_11)[t_15];
t_14 = (t_16 >= 48);
}
uint8_t t_17 = t_14;
if (t_17) {
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_11, 0)) tn_panic(1, 124000403592, t_18, l_11);
int32_t t_19 = ((tn_u8 *)d_11)[t_18];
t_17 = (t_19 <= 57);
}
if (!t_17) break;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_11, 0)) tn_panic(1, 124000403593, t_20, l_11);
int32_t t_21 = ((tn_u8 *)d_11)[t_20];
v7 = ((v7 * INT64_C(10)) + (((int64_t)t_21) - INT64_C(48)));
v6 = (v6 + 1);
}


v8 = ((double)v7);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v5, 18, &t_22), 0)) tn_panic(217, 124000403597, 0, 0);
if ((v6 == t_22)) {
v8 = (0.0);
v6 = v5;
int64_t l_23 = v0->len; void *d_23 = v0->p;
for (;;) { 
uint8_t t_24 = (v6 < v2);
if (t_24) {
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_23, 0)) tn_panic(1, 124000403600, t_25, l_23);
int32_t t_26 = ((tn_u8 *)d_23)[t_25];
t_24 = (t_26 >= 48);
}
uint8_t t_27 = t_24;
if (t_27) {
int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_23, 0)) tn_panic(1, 124000403600, t_28, l_23);
int32_t t_29 = ((tn_u8 *)d_23)[t_28];
t_27 = (t_29 <= 57);
}
if (!t_27) break;
int64_t t_30 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_23, 0)) tn_panic(1, 124000403601, t_30, l_23);
int32_t t_31 = ((tn_u8 *)d_23)[t_30];
v8 = ((v8 * (10.0)) + ((double)(t_31 - 48)));
v6 = (v6 + 1);
}


}
int32_t t_32; if (__builtin_expect(__builtin_sub_overflow(v6, v5, &t_32), 0)) tn_panic(217, 124000403605, 0, 0);
v9 = t_32;
v10 = INT64_C(0);
v11 = INT64_C(1);
uint8_t t_33 = (v6 < v2);
if (t_33) {
int64_t t_34 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 124000403608, t_34, v0->len);
int32_t t_35 = ((tn_u8 *)v0->p)[t_34];
t_33 = (t_35 == 46);
}
if (t_33) {
v6 = (v6 + 1);
v12 = v6;
int64_t l_36 = v0->len; void *d_36 = v0->p;
for (;;) { 
uint8_t t_37 = (v6 < v2);
if (t_37) {
int64_t t_38 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_36, 0)) tn_panic(1, 124000403611, t_38, l_36);
int32_t t_39 = ((tn_u8 *)d_36)[t_38];
t_37 = (t_39 >= 48);
}
uint8_t t_40 = t_37;
if (t_40) {
int64_t t_41 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_36, 0)) tn_panic(1, 124000403611, t_41, l_36);
int32_t t_42 = ((tn_u8 *)d_36)[t_41];
t_40 = (t_42 <= 57);
}
if (!t_40) break;
int32_t t_43; if (__builtin_expect(__builtin_sub_overflow(v6, v12, &t_43), 0)) tn_panic(217, 124000403612, 0, 0);
if ((t_43 < v3)) {
int64_t t_44 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_36, 0)) tn_panic(1, 124000403613, t_44, l_36);
int32_t t_45 = ((tn_u8 *)d_36)[t_44];
v10 = ((v10 * INT64_C(10)) + (((int64_t)t_45) - INT64_C(48)));
v11 = (v11 * INT64_C(10));
}
v6 = (v6 + 1);
}


int32_t t_46; if (__builtin_expect(__builtin_sub_overflow(v6, v12, &t_46), 0)) tn_panic(217, 124000403618, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v9, t_46, &t_47), 0)) tn_panic(217, 124000403618, 0, 0);
v9 = t_47;
}
E_6f35766f t_48;
uint8_t t_49 = (v6 < v2);
if (!t_49) {
t_49 = (v9 == 0);
}
uint8_t t_50 = t_49;
switch (t_50) {
case INT64_C(1):
{
t_48 = ((E_6f35766f){ .tag = 1 });
break;
}
default: {
t_48 = ((E_6f35766f){ .tag = 0, .v0_0 = ((S_real__Digits){ .f0 = v4, .f1 = v7, .f2 = v10, .f3 = v11, .f4 = v8 }) });
break;
}
}
return t_48;
}
static inline float f_sinf(float v0) { return x_sinf(v0); }
static inline float f_cosf(float v0) { return x_cosf(v0); }
static inline float f_atan2f_math(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_expf(float v0) { return x_expf(v0); }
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824209, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f0;
t_1 = t_7;
break;
}
}
return t_1;
}
static inline uint8_t f_says(S_game_rows_Doc * v0, int32_t v1, tn_str * v2) {
S_game_data_TextSpot v3;
tn_arr * v4;
int32_t v5;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824212, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f2;
int32_t t_5 = v3.f1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 81570824213, 0, 0);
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
int64_t l_15 = v4->len; void *d_15 = v4->p;
{
for (v5 = 0; v5 < t_14; v5++) { 
int32_t t_16 = v3.f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v5, &t_17), 0)) tn_panic(217, 81570824215, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824215, t_18, l_15);
int32_t t_19 = ((tn_u8 *)d_15)[t_18];
int64_t t_20 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824215, t_20, v2->len);
int32_t t_21 = (uint8_t)v2->d[t_20];
if ((t_19 != t_21)) {
return 0;
}
}

}

return 1;
}
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1) {
S_game_data_TextSpot v2;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824220, t_2, t_1->len);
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
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 81570824221);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824227, t_2, v2->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)v2->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f0;
if ((t_4 < 4)) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 81570824228, 0, 0);
return t_5;
}
int32_t t_6 = v3.f2;
if ((t_6 > v1)) {
int32_t t_7 = v3.f2;
return t_7;
}
v4 = v1;
v5 = 1;
int64_t l_8 = v2->len; void *d_8 = v2->p;
for (;;) { 
if (!(v5 > 0)) break;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824233, t_9, l_8);
S_game_data_TextSpot t_10 = ((S_game_data_TextSpot *)d_8)[t_9];
v6 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 81570824234, 0, 0);
v4 = t_11;
int32_t t_12 = v6.f0;
if ((t_12 == 6)) {
continue;
}
v5 = (v5 - 1);
int32_t t_13 = v6.f0;
if ((t_13 >= 4)) {
int32_t t_14 = v6.f3;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, t_14, &t_15), 0)) tn_panic(217, 81570824237, 0, 0);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824242, t_6, t_4->len);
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
tn_arr * t_2 = tn_arr_fill(t_1, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824245);
v2 = t_2;
int32_t t_3 = v1.f0;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 81570824246, 0, 0);
v3 = t_4;
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_8 = (int64_t)v4;
((S_game_rows_At *)d_7)[t_8] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_9 = f_after_game_rows(v0, v3);
v3 = t_9;
}
} else {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824248, t_10, l_7);
((S_game_rows_At *)d_7)[t_10] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_11 = f_after_game_rows(v0, v3);
v3 = t_11;
}

}

return v2;
}
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 >= 4);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824338, t_6, t_4->len);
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
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2) {
uint8_t t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 1);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f0;
tn_arr * t_5 = v0->f2;
int32_t t_6 = v1.f0;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 81570824343, t_7, t_5->len);
int32_t t_8 = ((S_game_data_TextSpot *)t_5->p)[t_7].f1;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824343, t_9, t_4->len);
int32_t t_10 = ((tn_u8 *)t_4->p)[t_9];
t_1 = (t_10 == 116);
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
int32_t t_1 = f_kind_of_game_rows(v0, v1);
if ((t_1 != 2)) {
double t_2 = (0.0);
tn_release(mark); return t_2;
}
tn_arr * t_3 = v0->f2;
int32_t t_4 = v1.f0;
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 81570824351, t_5, t_3->len);
S_game_data_TextSpot t_6 = ((S_game_data_TextSpot *)t_3->p)[t_5];
v2 = t_6;
tn_arr * t_7 = v0->f0;
v3 = t_7;
int32_t t_8 = v2.f2;
int32_t t_9 = v2.f1;
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(t_8, t_9, &t_10), 0)) tn_panic(217, 81570824354, 0, 0);
if ((t_10 <= 16)) {
v4 = INT64_C(0);
v5 = (0.0);
v6 = 1;
int32_t t_11 = v2.f1;
int32_t t_12 = v2.f2;
int32_t t_13 = t_12;
int64_t l_14 = v3->len; void *d_14 = v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_11, t_13, l_14), 1), 1, 1.0)) {
for (v7 = t_11; v7 < t_13; v7++) { 
int32_t t_15 = ((tn_u8 *)d_14)[(int64_t)v7];
v8 = t_15;
uint8_t t_16 = (v8 >= 48);
if (t_16) {
t_16 = (v8 <= 57);
}
if (t_16) {
v4 = ((v4 * INT64_C(10)) + (((int64_t)v8) - INT64_C(48)));
v5 = (v5 * (10.0));
} else {
uint8_t t_17 = (v8 == 46);
if (t_17) {
t_17 = (v5 == (0.0));
}
if (t_17) {
v5 = (1.0);
} else {
if ((v8 != 45)) {
v6 = 0;
}
}
}
}
} else {
for (v7 = t_11; v7 < t_13; v7++) { 
int64_t t_18 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_14, 0)) tn_panic(1, 81570824359, t_18, l_14);
int32_t t_19 = ((tn_u8 *)d_14)[t_18];
v8 = t_19;
uint8_t t_20 = (v8 >= 48);
if (t_20) {
t_20 = (v8 <= 57);
}
if (t_20) {
v4 = ((v4 * INT64_C(10)) + (((int64_t)v8) - INT64_C(48)));
v5 = (v5 * (10.0));
} else {
uint8_t t_21 = (v8 == 46);
if (t_21) {
t_21 = (v5 == (0.0));
}
if (t_21) {
v5 = (1.0);
} else {
if ((v8 != 45)) {
v6 = 0;
}
}
}
}

}

uint8_t t_22 = v6;
if (t_22) {
t_22 = (v5 <= (1000000000000000.0));
}
if (t_22) {
double t_23;
uint8_t t_24 = (v5 > (1.0));
switch (t_24) {
case INT64_C(1):
{
t_23 = (((double)v4) / v5);
break;
}
default: {
t_23 = ((double)v4);
break;
}
}
v9 = t_23;
double t_25;
int32_t t_26 = v2.f1;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824371, t_27, v3->len);
int32_t t_28 = ((tn_u8 *)v3->p)[t_27];
uint8_t t_29 = (t_28 == 45);
switch (t_29) {
case INT64_C(1):
{
t_25 = (- v9);
break;
}
default: {
t_25 = v9;
break;
}
}
double t_30 = t_25;
tn_release(mark); return t_30;
}
}
int32_t t_31 = v1.f0;
tn_str * t_32 = f_text_of_game_rows(v0, t_31);
double t_33 = tn_parse_float(t_32, 81570824374);
double t_34 = t_33;
tn_release(mark); return t_34;
}
static inline float f_fmodf_scene_lights(float v0, float v1) { return x_fmodf(v0, v1); }
static inline float f__within_scene_lights(float v0, float v1, float v2) {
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
static inline S_vec3 f__mix_scene_lights(S_vec3 v0, S_vec3 v1, float v2) {
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
S_vec3 t_2 = f_shader_mul_vec3_float(t_1, v2);
S_vec3 t_3 = f_shader_add_vec3_vec3(v0, t_2);
return t_3;
}
static inline S_vec3 f__times_scene_lights(S_vec3 v0, float v1) {
S_vec3 t_1 = f_shader_mul_vec3_float(v0, v1);
return t_1;
}
static inline float f__smooth_scene_lights(float v0, float v1, float v2) {
float v3;
float t_1 = f__within_scene_lights(((v2 - v0) / (v1 - v0)), (0.0f), (1.0f));
v3 = t_1;
return ((v3 * v3) * ((3.0f) - ((2.0f) * v3)));
}
static inline S_vec3 f__unit_scene_lights(S_vec3 v0) {
float v1;
float t_1 = v0.f0;
float t_2 = v0.f0;
float t_3 = v0.f1;
float t_4 = v0.f1;
float t_5 = v0.f2;
float t_6 = v0.f2;
float t_7 = sqrtf((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)));
v1 = t_7;
S_vec3 t_8;
uint8_t t_9 = ((uint8_t)tn_lt_f32((0.0f), v1));
switch (t_9) {
case INT64_C(1):
{
S_vec3 t_10 = f_shader_mul_vec3_float(v0, ((1.0f) / v1));
t_8 = t_10;
break;
}
default: {
t_8 = v0;
break;
}
}
return t_8;
}
static inline float f__part_scene_lights(float v0) {
float t_1 = floorf(v0);
return (v0 - t_1);
}
static inline float f__number_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, tn_str * v2, float v3) {
S_game_rows_Doc * t_1 = v1->f0;
S_game_rows_At t_2 = f_part_view_fields(v1, v2);
uint8_t t_3 = v0.f0;
float t_4 = f_exact_view_fields(t_1, t_2, t_3, v3);
return t_4;
}
static inline S_vec3 f__three_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, tn_str * v2, S_vec3 v3) {
tn_arr * v4;
S_game_rows_Doc * t_1 = v1->f0;
S_game_rows_At t_2 = f_part_view_fields(v1, v2);
tn_enum * t_3 = f_list_view_fields(t_1, t_2, 3);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_caa9cd69_55 *)t_4)->f0;
#else
v4 = ((V_9cbc26ad_55 *)t_4)->f0;
#endif
S_game_rows_Doc * t_5 = v1->f0;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 95445581974, t_6, v4->len);
S_game_rows_At t_7 = ((S_game_rows_At *)v4->p)[t_6];
uint8_t t_8 = v0.f0;
float t_9 = f_exact_view_fields(t_5, t_7, t_8, (0.0f));
S_game_rows_Doc * t_10 = v1->f0;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 95445581974, t_11, v4->len);
S_game_rows_At t_12 = ((S_game_rows_At *)v4->p)[t_11];
uint8_t t_13 = v0.f0;
float t_14 = f_exact_view_fields(t_10, t_12, t_13, (0.0f));
S_game_rows_Doc * t_15 = v1->f0;
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 95445581974, t_16, v4->len);
S_game_rows_At t_17 = ((S_game_rows_At *)v4->p)[t_16];
uint8_t t_18 = v0.f0;
float t_19 = f_exact_view_fields(t_15, t_17, t_18, (0.0f));
S_vec3 t_20 = f_shader_new_vec3_float_float_float(t_9, t_14, t_19);
return t_20;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return v3;
}
static inline float f__halo(S_scene_lights2__Read v0, S_view_fields_Block * v1, float v2) {
float t_1;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 104,97,108,111,0 } };
uint8_t t_3 = f_flag_view_fields(v1, ((tn_str *)&s_2), 1);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 104,97,108,111,0 } };
float t_6 = f__number_scene_lights(v0, v1, ((tn_str *)&s_5), v2);
t_1 = t_6;
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return t_1;
}
static inline S_scene_lights2_Flash f__flash(S_scene_lights2__Read v0, S_game_rows_Doc * v1, S_game_rows_At v2, S_scene_lights2_Flash v3) {
S_scene_lights2_Flash v4;
S_view_fields_Block * v5;
char *mark = tn_mark();
v4 = v3;
uint8_t t_1 = f_is_object_view_fields(v1, v2);
if ((!t_1)) {
uint8_t t_2 = f_flag_game_rows(v1, v2, 1);
if ((!t_2)) {
v4.f0 = 0;
}
S_scene_lights2_Flash t_3 = v4;
tn_release(mark); return t_3;
}
S_view_fields_Block * t_4 = f_open_view_fields(v1, v2);
v5 = t_4;
int32_t t_5;
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 101,110,97,98,108,101,100,0 } };
uint8_t t_7 = f_flag_view_fields(v5, ((tn_str *)&s_6), 1);
uint8_t t_8 = t_7;
switch (t_8) {
case INT64_C(1):
{
t_5 = 1;
break;
}
default: {
t_5 = 0;
break;
}
}
v4.f0 = t_5;
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 99,111,108,111,114,0 } };
S_vec3 t_10 = v4.f1;
S_vec3 t_11 = f__three_scene_lights(v0, v5, ((tn_str *)&s_9), t_10);
v4.f1 = t_11;
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 114,97,100,105,117,115,0 } };
float t_13 = v4.f2;
float t_14 = f__number_scene_lights(v0, v5, ((tn_str *)&s_12), t_13);
v4.f2 = t_14;
static const struct { int32_t len; char d[10]; } s_15 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
float t_16 = v4.f3;
float t_17 = f__number_scene_lights(v0, v5, ((tn_str *)&s_15), t_16);
v4.f3 = t_17;
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 116,105,109,101,0 } };
float t_19 = v4.f4;
float t_20 = f__number_scene_lights(v0, v5, ((tn_str *)&s_18), t_19);
v4.f4 = t_20;
float t_21 = v4.f5;
float t_22 = f__halo(v0, v5, t_21);
v4.f5 = t_22;
S_scene_lights2_Flash t_23 = v4;
tn_release(mark); return t_23;
}
static inline S_scene_lights2_Glow f__glow_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1) {
uint8_t v2;
S_vec3 v3;
float v4;
float v5;
int32_t v6;
float v7;
float v8;
tn_arr * v9;
char *mark = tn_mark();
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_word_view_fields(v1, ((tn_str *)&s_1), ((tn_str *)&s_2));
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 115,112,111,116,0 } };
uint8_t t_5 = ((uint8_t)tn_streq(t_3, ((tn_str *)&s_4)));
if (!t_5) {
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 97,110,103,108,101,0 } };
uint8_t t_7 = f_has_view_fields(v1, ((tn_str *)&s_6));
t_5 = t_7;
}
v2 = t_5;
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 99,111,108,111,114,0 } };
S_vec3 t_9;
uint8_t t_10 = v2;
switch (t_10) {
case INT64_C(1):
{
S_vec3 t_11 = f_shader_new_vec3_float_float_float((0.95f), (0.97f), (1.0f));
t_9 = t_11;
break;
}
default: {
S_vec3 t_12 = f_shader_new_vec3_float_float_float((1.0f), (0.62f), (0.32f));
t_9 = t_12;
break;
}
}
S_vec3 t_13 = f__three_scene_lights(v0, v1, ((tn_str *)&s_8), t_9);
v3 = t_13;
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 114,97,100,105,117,115,0 } };
float t_15;
uint8_t t_16 = v2;
switch (t_16) {
case INT64_C(1):
{
t_15 = (9.0f);
break;
}
default: {
t_15 = (4.0f);
break;
}
}
float t_17 = f__number_scene_lights(v0, v1, ((tn_str *)&s_14), t_15);
v4 = t_17;
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 104,101,105,103,104,116,0 } };
float t_19;
uint8_t t_20 = v2;
switch (t_20) {
case INT64_C(1):
{
t_19 = (1.5f);
break;
}
default: {
t_19 = (1.0f);
break;
}
}
float t_21 = f__number_scene_lights(v0, v1, ((tn_str *)&s_18), t_19);
v5 = t_21;
int32_t t_22;
static const struct { int32_t len; char d[8]; } s_23 = { 7, { 112,97,116,116,101,114,110,0 } };
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 115,116,101,97,100,121,0 } };
tn_str * t_25 = f_word_view_fields(v1, ((tn_str *)&s_23), ((tn_str *)&s_24));
tn_str * t_26 = t_25;
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 112,117,108,115,101,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 115,116,114,111,98,101,0 } };
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 98,101,97,99,111,110,0 } };
if (tn_streq(t_26, ((tn_str *)&s_27))) {
t_22 = 1;
} else
if (tn_streq(t_26, ((tn_str *)&s_28))) {
t_22 = 2;
} else
if (tn_streq(t_26, ((tn_str *)&s_29))) {
t_22 = 3;
} else
if (1) {
t_22 = 0;
} else
__builtin_unreachable();
v6 = t_22;
v7 = (0.0f);
v8 = (0.0f);
S_game_rows_Doc * t_30 = v1->f0;
static const struct { int32_t len; char d[7]; } s_31 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_32 = f_part_view_fields(v1, ((tn_str *)&s_31));
tn_enum * t_33 = f_list_view_fields(t_30, t_32, 2);
tn_enum * t_34 = t_33;
switch (t_34->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_caa9cd69_55 *)t_34)->f0;
#else
v9 = ((V_9cbc26ad_55 *)t_34)->f0;
#endif
S_game_rows_Doc * t_35 = v1->f0;
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v9->len, 0)) tn_panic(1, 95445582013, t_36, v9->len);
S_game_rows_At t_37 = ((S_game_rows_At *)v9->p)[t_36];
uint8_t t_38 = v0.f0;
float t_39 = f_exact_view_fields(t_35, t_37, t_38, (0.0f));
v7 = t_39;
S_game_rows_Doc * t_40 = v1->f0;
int64_t t_41 = (int64_t)1;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v9->len, 0)) tn_panic(1, 95445582014, t_41, v9->len);
S_game_rows_At t_42 = ((S_game_rows_At *)v9->p)[t_41];
uint8_t t_43 = v0.f0;
float t_44 = f_exact_view_fields(t_40, t_42, t_43, (0.0f));
v8 = t_44;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[10]; } s_45 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
float t_46;
uint8_t t_47 = v2;
switch (t_47) {
case INT64_C(1):
{
t_46 = (2.2f);
break;
}
default: {
t_46 = (1.5f);
break;
}
}
float t_48 = f__number_scene_lights(v0, v1, ((tn_str *)&s_45), t_46);
static const struct { int32_t len; char d[8]; } s_49 = { 7, { 102,108,105,99,107,101,114,0 } };
float t_50 = f__number_scene_lights(v0, v1, ((tn_str *)&s_49), (0.0f));
float t_51;
uint8_t t_52 = v2;
switch (t_52) {
case INT64_C(1):
{
t_51 = (0.05f);
break;
}
default: {
t_51 = (0.2f);
break;
}
}
float t_53 = f__halo(v0, v1, (v4 * t_51));
int32_t t_54;
static const struct { int32_t len; char d[14]; } s_55 = { 13, { 119,104,105,108,101,66,117,105,108,100,105,110,103,0 } };
uint8_t t_56 = f_flag_view_fields(v1, ((tn_str *)&s_55), 0);
uint8_t t_57 = t_56;
switch (t_57) {
case INT64_C(1):
{
t_54 = 1;
break;
}
default: {
t_54 = 0;
break;
}
}
int32_t t_58;
uint8_t t_59 = v2;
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
static const struct { int32_t len; char d[6]; } s_60 = { 5, { 97,110,103,108,101,0 } };
float t_61 = f__number_scene_lights(v0, v1, ((tn_str *)&s_60), (40.0f));
float t_62 = f__within_scene_lights(t_61, (2.0f), (170.0f));
static const struct { int32_t len; char d[9]; } s_63 = { 8, { 115,111,102,116,110,101,115,115,0 } };
float t_64 = f__number_scene_lights(v0, v1, ((tn_str *)&s_63), (0.6f));
float t_65 = f__within_scene_lights(t_64, (0.02f), (1.0f));
static const struct { int32_t len; char d[6]; } s_66 = { 5, { 112,105,116,99,104,0 } };
float t_67 = f__number_scene_lights(v0, v1, ((tn_str *)&s_66), (35.0f));
float t_68 = f__within_scene_lights(t_67, (-10.0f), (90.0f));
static const struct { int32_t len; char d[4]; } s_69 = { 3, { 121,97,119,0 } };
float t_70 = f__number_scene_lights(v0, v1, ((tn_str *)&s_69), (0.0f));
static const struct { int32_t len; char d[6]; } s_71 = { 5, { 115,119,101,101,112,0 } };
float t_72 = f__number_scene_lights(v0, v1, ((tn_str *)&s_71), (0.0f));
float t_73 = tn_max_f32(t_72, (0.0f));
static const struct { int32_t len; char d[11]; } s_74 = { 10, { 115,119,101,101,112,83,112,101,101,100,0 } };
float t_75 = f__number_scene_lights(v0, v1, ((tn_str *)&s_74), (25.0f));
static const struct { int32_t len; char d[5]; } s_76 = { 4, { 98,101,97,109,0 } };
float t_77;
uint8_t t_78 = (v5 >= (1.5f));
switch (t_78) {
case INT64_C(1):
{
t_77 = (0.45f);
break;
}
default: {
t_77 = (0.0f);
break;
}
}
float t_79 = f__number_scene_lights(v0, v1, ((tn_str *)&s_76), t_77);
float t_80 = f__within_scene_lights(t_79, (0.0f), (1.0f));
static const struct { int32_t len; char d[5]; } s_81 = { 4, { 114,97,116,101,0 } };
float t_82;
uint8_t t_83 = (v6 == 2);
switch (t_83) {
case INT64_C(1):
{
t_82 = (1.5f);
break;
}
default: {
float t_84;
uint8_t t_85 = (v6 == 3);
switch (t_85) {
case INT64_C(1):
{
t_84 = (0.5f);
break;
}
default: {
t_84 = (0.6f);
break;
}
}
t_82 = t_84;
break;
}
}
float t_86 = f__number_scene_lights(v0, v1, ((tn_str *)&s_81), t_82);
float t_87 = f__within_scene_lights(t_86, (0.01f), (30.0f));
int32_t t_88;
static const struct { int32_t len; char d[9]; } s_89 = { 8, { 101,108,101,99,116,114,105,99,0 } };
uint8_t t_90 = f_flag_view_fields(v1, ((tn_str *)&s_89), v2);
uint8_t t_91 = t_90;
switch (t_91) {
case INT64_C(1):
{
t_88 = 1;
break;
}
default: {
t_88 = 0;
break;
}
}
int32_t t_92;
static const struct { int32_t len; char d[10]; } s_93 = { 9, { 110,105,103,104,116,79,110,108,121,0 } };
uint8_t t_94 = f_flag_view_fields(v1, ((tn_str *)&s_93), 0);
uint8_t t_95 = t_94;
switch (t_95) {
case INT64_C(1):
{
t_92 = 1;
break;
}
default: {
t_92 = 0;
break;
}
}
S_scene_lights2_Glow t_96 = (S_scene_lights2_Glow){ .f0 = v3, .f1 = v4, .f2 = t_48, .f3 = v5, .f4 = t_50, .f5 = t_53, .f6 = t_54, .f7 = t_58, .f8 = t_62, .f9 = t_65, .f10 = t_68, .f11 = t_70, .f12 = t_73, .f13 = t_75, .f14 = t_80, .f15 = v7, .f16 = v8, .f17 = v6, .f18 = t_87, .f19 = t_88, .f20 = t_92 };
S_scene_lights2_Glow t_97 = t_96;
tn_release(mark); return t_97;
}
static inline S_scene_lights2_Glow f_glow_of(S_game_rows_Doc * v0, uint8_t v1) {
S_view_fields_Block * t_1 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
S_scene_lights2_Glow t_2 = f__glow_scene_lights(((S_scene_lights2__Read){ .f0 = v1 }), t_1);
return t_2;
}
static tn_arr * f_map_lamps(S_game_rows_Doc * v0, int32_t v1, uint8_t v2) {
S_scene_lights2__Read v3;
tn_arr * v4;
S_game_rows_At v5;
int32_t v6;
int32_t v7;
int32_t v8;
S_game_rows_At v9;
S_view_fields_Block * v10;
S_scene_lights2_Glow v11;
float v12;
float v13;
tn_arr * v14;
tn_str * v15;
int32_t v16;
v3 = ((S_scene_lights2__Read){ .f0 = v2 });
tn_arr * t_1 = tn_arr_new(0, sizeof(S_scene_lights2_MapLamp), 95445582034);
v4 = t_1;
v5 = ((S_game_rows_At){ .f0 = 0 });
int32_t t_2 = f_kind_of_game_rows(v0, v5);
if ((t_2 != 4)) {
return v4;
}
int32_t t_3 = f_size_of_game_rows(v0, v5);
int32_t t_4 = v1 < t_3 ? v1 : t_3;
v6 = t_4;
v7 = 1;
int32_t t_5 = v6;
{
for (v8 = 0; v8 < t_5; v8++) { 
v9 = ((S_game_rows_At){ .f0 = v7 });
int32_t t_6 = f_after_game_rows(v0, v7);
v7 = t_6;
uint8_t t_7 = f_is_object_view_fields(v0, v9);
if ((!t_7)) {
continue;
}
S_view_fields_Block * t_8 = f_open_view_fields(v0, v9);
v10 = t_8;
S_scene_lights2_Glow t_9 = f__glow_scene_lights(v3, v10);
v11 = t_9;
v12 = (0.0f);
v13 = (0.0f);
char *m_10 = tn_mark();
{
for (v16 = 0; v16 < 1; v16++) { tn_release(m_10);
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 112,111,115,0 } };
S_game_rows_At t_12 = f_part_view_fields(v10, ((tn_str *)&s_11));
tn_enum * t_13 = f_list_view_fields(v0, t_12, 2);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_caa9cd69_55 *)t_14)->f0;
#else
v14 = ((V_9cbc26ad_55 *)t_14)->f0;
#endif
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v14->len, 0)) tn_panic(1, 95445582048, t_15, v14->len);
S_game_rows_At t_16 = ((S_game_rows_At *)v14->p)[t_15];
float t_17 = f_exact_view_fields(v0, t_16, v2, (0.0f));
v12 = t_17;
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v14->len, 0)) tn_panic(1, 95445582049, t_18, v14->len);
S_game_rows_At t_19 = ((S_game_rows_At *)v14->p)[t_18];
float t_20 = f_exact_view_fields(v0, t_19, v2, (0.0f));
v13 = t_20;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 120,0 } };
float t_22 = f__number_scene_lights(v3, v10, ((tn_str *)&s_21), (0.0f));
v12 = t_22;
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 122,0 } };
float t_24 = f__number_scene_lights(v3, v10, ((tn_str *)&s_23), (0.0f));
v13 = t_24;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10);
}

static const struct { int32_t len; char d[5]; } s_25 = { 4, { 98,97,107,101,0 } };
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
tn_str * t_27 = f_word_view_fields(v10, ((tn_str *)&s_25), ((tn_str *)&s_26));
v15 = t_27;
int32_t t_28;
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 109,105,120,101,100,0 } };
uint8_t t_30 = ((uint8_t)tn_streq(v15, ((tn_str *)&s_29)));
switch (t_30) {
case INT64_C(1):
{
t_28 = 1;
break;
}
default: {
int32_t t_31;
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 98,97,107,101,100,0 } };
uint8_t t_33 = ((uint8_t)tn_streq(v15, ((tn_str *)&s_32)));
switch (t_33) {
case INT64_C(1):
{
t_31 = 2;
break;
}
default: {
t_31 = 0;
break;
}
}
t_28 = t_31;
break;
}
}
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_scene_lights2_MapLamp));
((S_scene_lights2_MapLamp *)v4->p)[v4->len++] = ((S_scene_lights2_MapLamp){ .f0 = v11, .f1 = v12, .f2 = v13, .f3 = t_28, .f4 = v8 });
}

}

return v4;
}
static inline S_scene_lights2_Flash f__ability(tn_arr * v0, int32_t v1, int32_t v2) {
S_scene_lights2_Flash v3;
float v4;
uint8_t v5;
int32_t v6;
S_scene_lights2_AbilityEffect v7;
S_vec3 t_1 = f_shader_new_vec3_float_float_float((0.55f), (0.75f), (1.0f));
v3 = ((S_scene_lights2_Flash){ .f0 = 1, .f1 = t_1, .f2 = (3.0f), .f3 = (2.2f), .f4 = (0.4f), .f5 = (0.8f) });
v4 = (0.0f);
v5 = 0;
int32_t t_2 = v2;
int64_t l_3 = v0->len; void *d_3 = v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_2, l_3), 1), 1, 1.0)) {
for (v6 = v1; v6 < t_2; v6++) { 
S_scene_lights2_AbilityEffect t_4 = ((S_scene_lights2_AbilityEffect *)d_3)[(int64_t)v6];
v7 = t_4;
float t_5 = v7.f1;
float t_6 = tn_max_f32(v4, t_5);
v4 = t_6;
uint8_t t_7 = v5;
if (!t_7) {
int32_t t_8 = v7.f0;
uint8_t t_9 = (t_8 >= 14);
if (t_9) {
int32_t t_10 = v7.f0;
t_9 = (t_10 <= 17);
}
t_7 = t_9;
}
if (t_7) {
continue;
}
v5 = 1;
int32_t t_11 = v7.f0;
int32_t t_12 = t_11;
switch (t_12) {
case INT64_C(0):
{
S_vec3 t_13 = f_shader_new_vec3_float_float_float((1.0f), (0.55f), (0.25f));
v3.f1 = t_13;
break;
}
case INT64_C(1):
{
S_vec3 t_14 = f_shader_new_vec3_float_float_float((0.45f), (1.0f), (0.5f));
v3.f1 = t_14;
break;
}
case INT64_C(2):
{
S_vec3 t_15 = f_shader_new_vec3_float_float_float((1.0f), (0.95f), (0.6f));
v3.f1 = t_15;
break;
}
case INT64_C(3):
case INT64_C(6):
{
S_vec3 t_16 = f_shader_new_vec3_float_float_float((1.0f), (0.85f), (0.4f));
v3.f1 = t_16;
break;
}
case INT64_C(4):
{
S_vec3 t_17 = f_shader_new_vec3_float_float_float((0.75f), (0.5f), (1.0f));
v3.f1 = t_17;
break;
}
case INT64_C(5):
case INT64_C(9):
{
S_vec3 t_18 = f_shader_new_vec3_float_float_float((0.4f), (0.8f), (1.0f));
v3.f1 = t_18;
break;
}
case INT64_C(13):
case INT64_C(11):
{
S_vec3 t_19 = f_shader_new_vec3_float_float_float((0.7f), (0.4f), (1.0f));
v3.f1 = t_19;
break;
}
default: {
break;
}
}
}
} else {
for (v6 = v1; v6 < t_2; v6++) { 
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 95445582080, t_20, l_3);
S_scene_lights2_AbilityEffect t_21 = ((S_scene_lights2_AbilityEffect *)d_3)[t_20];
v7 = t_21;
float t_22 = v7.f1;
float t_23 = tn_max_f32(v4, t_22);
v4 = t_23;
uint8_t t_24 = v5;
if (!t_24) {
int32_t t_25 = v7.f0;
uint8_t t_26 = (t_25 >= 14);
if (t_26) {
int32_t t_27 = v7.f0;
t_26 = (t_27 <= 17);
}
t_24 = t_26;
}
if (t_24) {
continue;
}
v5 = 1;
int32_t t_28 = v7.f0;
int32_t t_29 = t_28;
switch (t_29) {
case INT64_C(0):
{
S_vec3 t_30 = f_shader_new_vec3_float_float_float((1.0f), (0.55f), (0.25f));
v3.f1 = t_30;
break;
}
case INT64_C(1):
{
S_vec3 t_31 = f_shader_new_vec3_float_float_float((0.45f), (1.0f), (0.5f));
v3.f1 = t_31;
break;
}
case INT64_C(2):
{
S_vec3 t_32 = f_shader_new_vec3_float_float_float((1.0f), (0.95f), (0.6f));
v3.f1 = t_32;
break;
}
case INT64_C(3):
case INT64_C(6):
{
S_vec3 t_33 = f_shader_new_vec3_float_float_float((1.0f), (0.85f), (0.4f));
v3.f1 = t_33;
break;
}
case INT64_C(4):
{
S_vec3 t_34 = f_shader_new_vec3_float_float_float((0.75f), (0.5f), (1.0f));
v3.f1 = t_34;
break;
}
case INT64_C(5):
case INT64_C(9):
{
S_vec3 t_35 = f_shader_new_vec3_float_float_float((0.4f), (0.8f), (1.0f));
v3.f1 = t_35;
break;
}
case INT64_C(13):
case INT64_C(11):
{
S_vec3 t_36 = f_shader_new_vec3_float_float_float((0.7f), (0.4f), (1.0f));
v3.f1 = t_36;
break;
}
default: {
break;
}
}
}

}

if (((uint8_t)tn_lt_f32((0.0f), v4))) {
float t_37 = f__within_scene_lights((v4 * (1.4f)), (2.0f), (9.0f));
v3.f2 = t_37;
float t_38 = v3.f2;
v3.f5 = (t_38 * (0.3f));
v3.f3 = (2.6f);
v3.f4 = (0.55f);
}
return v3;
}
static tn_arr * f_types_scene_lights_n(S_game_rows_Doc * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, uint8_t v7) {
S_scene_lights2__Read v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_scene_lights2_LitType v14;
S_view_fields_Block * v15;
int32_t v16;
S_game_rows_At v17;
S_game_rows_At v18;
S_game_rows_At v19;
float v20;
uint8_t v21;
uint8_t v22;
uint8_t v23;
S_view_fields_Block * v24;
int32_t v25;
int32_t v26;
S_scene_lights2_Flash v27;
int32_t v28;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v8 = ((S_scene_lights2__Read){ .f0 = v7 });
tn_arr * t_1 = tn_arr_new(0, sizeof(S_scene_lights2_Glow), 95445582110);
v9 = t_1;
v10 = 1;
v11 = 0;
v12 = 0;
int32_t t_2 = v1->len;
int32_t t_3 = t_2;
{
for (v13 = 0; v13 < t_3; v13++) { 
int64_t t_4 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 95445582115, t_4, v1->len);
S_scene_lights2_LitType t_5 = ((S_scene_lights2_LitType *)v1->p)[t_4];
v14 = t_5;
S_view_fields_Block * t_6 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = v10 }));
v15 = t_6;
int32_t t_7 = f_after_game_rows(v0, v10);
v10 = t_7;
int32_t t_8 = v9->len;
v16 = t_8;
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 108,105,103,104,116,0 } };
S_game_rows_At t_10 = f_part_view_fields(v15, ((tn_str *)&s_9));
v17 = t_10;
uint8_t t_11 = f_is_object_view_fields(v0, v17);
if (t_11) {
f__lamp_on(v8, v0, v17, v9);
} else {
int32_t t_12 = f_kind_of_game_rows(v0, v17);
if ((t_12 == 4)) {
tn_arr * t_13 = f_list_of_game_rows(v0, v17);
tn_arr * t_14 = t_13;
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) { tn_release(m_15);
v18 = ((S_game_rows_At *)t_14->p)[it_14];
uint8_t t_16 = f_is_object_view_fields(v0, v18);
if (t_16) {
tn_ks = &sv0; tn_ksd = 0;
f__lamp_on(v8, v0, v18, v9);
}
}
tn_release(m_15);
tn_side_exit(&sv0);
}
}
static const struct { int32_t len; char d[14]; } s_17 = { 13, { 99,111,110,116,97,99,116,83,104,97,100,111,119,0 } };
S_game_rows_At t_18 = f_part_view_fields(v15, ((tn_str *)&s_17));
v19 = t_18;
float t_19;
uint8_t t_20 = f_is_number_view_fields(v0, v19);
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
float t_22 = f_exact_view_fields(v0, v19, v7, (0.0f));
float t_23 = f__within_scene_lights(t_22, (0.0f), (1.0f));
t_19 = t_23;
break;
}
default: {
float t_24;
uint8_t t_25 = f_flag_game_rows(v0, v19, 1);
uint8_t t_26 = t_25;
switch (t_26) {
case INT64_C(1):
{
t_24 = (-1.0f);
break;
}
default: {
t_24 = (0.0f);
break;
}
}
t_19 = t_24;
break;
}
}
v20 = t_19;
int64_t l_27 = v5->len; void *d_27 = v5->p;
int64_t l_28 = v3->len; void *d_28 = v3->p;
int64_t l_29 = v6->len; void *d_29 = v6->p;
int64_t l_30 = v2->len; void *d_30 = v2->p;
char *m_31 = tn_mark();
{
for (v28 = 0; v28 < 1; v28++) { tn_release(m_31);
uint8_t t_32;
static const struct { int32_t len; char d[13]; } s_33 = { 12, { 99,111,110,116,97,99,116,83,104,97,112,101,0 } };
uint8_t t_34 = f_has_view_fields(v15, ((tn_str *)&s_33));
uint8_t t_35 = t_34;
switch (t_35) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s_36 = { 12, { 99,111,110,116,97,99,116,83,104,97,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_37 = { 0, { 0 } };
tn_str * t_38 = f_word_view_fields(v15, ((tn_str *)&s_36), ((tn_str *)&s_37));
static const struct { int32_t len; char d[4]; } s_39 = { 3, { 98,111,120,0 } };
t_32 = ((uint8_t)tn_streq(t_38, ((tn_str *)&s_39)));
break;
}
default: {
int32_t t_40 = v14.f1;
t_32 = (t_40 != 0);
break;
}
}
v21 = t_32;
int32_t t_41 = v14.f0;
v22 = (t_41 != 0);
int32_t t_42 = v14.f3;
v23 = (t_42 != 0);
int64_t t_43 = (int64_t)v13;
int32_t t_44 = v9->len;
int32_t t_45;
uint8_t t_46 = v21;
switch (t_46) {
case INT64_C(1):
{
t_45 = 1;
break;
}
default: {
t_45 = 0;
break;
}
}
static const struct { int32_t len; char d[12]; } s_47 = { 11, { 97,116,116,97,99,107,76,105,103,104,116,0 } };
S_game_rows_At t_48 = f_part_view_fields(v15, ((tn_str *)&s_47));
int32_t t_49 = v14.f2;
S_vec3 t_50 = f_shader_new_vec3_float_float_float((1.0f), (0.78f), (0.42f));
S_scene_lights2_Flash t_51 = f__flash(v8, v0, t_48, ((S_scene_lights2_Flash){ .f0 = t_49, .f1 = t_50, .f2 = (2.2f), .f3 = (2.4f), .f4 = (0.09f), .f5 = (0.45f) }));
static const struct { int32_t len; char d[16]; } s_52 = { 15, { 112,114,111,106,101,99,116,105,108,101,76,105,103,104,116,0 } };
S_game_rows_At t_53 = f_part_view_fields(v15, ((tn_str *)&s_52));
int32_t t_54 = v14.f2;
S_vec3 t_55 = f_shader_new_vec3_float_float_float((1.0f), (0.72f), (0.38f));
S_scene_lights2_Flash t_56 = f__flash(v8, v0, t_53, ((S_scene_lights2_Flash){ .f0 = t_54, .f1 = t_55, .f2 = (1.7f), .f3 = (1.6f), .f4 = (0.0f), .f5 = (0.3f) }));
static const struct { int32_t len; char d[9]; } s_57 = { 8, { 104,105,116,76,105,103,104,116,0 } };
S_game_rows_At t_58 = f_part_view_fields(v15, ((tn_str *)&s_57));
int32_t t_59 = v14.f3;
S_vec3 t_60 = f_shader_new_vec3_float_float_float((1.0f), (0.55f), (0.22f));
float t_61;
uint8_t t_62 = v23;
switch (t_62) {
case INT64_C(1):
{
t_61 = (3.2f);
break;
}
default: {
t_61 = (1.4f);
break;
}
}
float t_63;
uint8_t t_64 = v23;
switch (t_64) {
case INT64_C(1):
{
t_63 = (1.0f);
break;
}
default: {
t_63 = (0.4f);
break;
}
}
S_scene_lights2_Flash t_65 = f__flash(v8, v0, t_58, ((S_scene_lights2_Flash){ .f0 = t_59, .f1 = t_60, .f2 = t_61, .f3 = (2.6f), .f4 = (0.3f), .f5 = t_63 }));
static const struct { int32_t len; char d[11]; } s_66 = { 10, { 100,101,97,116,104,76,105,103,104,116,0 } };
S_game_rows_At t_67 = f_part_view_fields(v15, ((tn_str *)&s_66));
S_vec3 t_68 = f_shader_new_vec3_float_float_float((1.0f), (0.5f), (0.2f));
float t_69;
uint8_t t_70 = v22;
switch (t_70) {
case INT64_C(1):
{
float t_71 = v14.f4;
t_69 = ((2.5f) + (t_71 * (1.3f)));
break;
}
default: {
t_69 = (2.2f);
break;
}
}
float t_72;
uint8_t t_73 = v22;
switch (t_73) {
case INT64_C(1):
{
t_72 = (3.0f);
break;
}
default: {
t_72 = (1.8f);
break;
}
}
float t_74;
uint8_t t_75 = v22;
switch (t_75) {
case INT64_C(1):
{
t_74 = (0.8f);
break;
}
default: {
t_74 = (0.35f);
break;
}
}
float t_76;
uint8_t t_77 = v22;
switch (t_77) {
case INT64_C(1):
{
float t_78 = v14.f4;
t_76 = ((1.2f) + (t_78 * (0.4f)));
break;
}
default: {
t_76 = (0.6f);
break;
}
}
S_scene_lights2_Flash t_79 = f__flash(v8, v0, t_67, ((S_scene_lights2_Flash){ .f0 = 1, .f1 = t_68, .f2 = t_69, .f3 = t_72, .f4 = t_74, .f5 = t_76 }));
S_scene_lights2_TypeLights t_80 = (S_scene_lights2_TypeLights){ .f0 = v16, .f1 = (t_44 - v16), .f2 = v20, .f3 = t_45, .f4 = t_51, .f5 = t_56, .f6 = t_65, .f7 = t_79 };
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_27, 0)) tn_panic(1, 95445582128, t_43, l_27);
((S_scene_lights2_TypeLights *)d_27)[t_43] = t_80;
static const struct { int32_t len; char d[14]; } s_81 = { 13, { 97,98,105,108,105,116,121,76,105,103,104,116,115,0 } };
S_view_fields_Block * t_82 = f_below_view_fields(v15, ((tn_str *)&s_81));
v24 = t_82;
int32_t t_83 = v14.f5;
int32_t t_84 = t_83;
if (__builtin_expect(tn_counts_in(v11, INT64_C(1), 0, t_84), 1)) {
for (v25 = 0; v25 < t_84; v25++) { 
int64_t t_85 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_28, 0)) tn_panic(1, 95445582146, t_85, l_28);
int32_t t_86 = ((int32_t *)d_28)[t_85];
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(v12, t_86, &t_87), 0)) tn_panic(217, 95445582146, 0, 0);
v26 = t_87;
S_scene_lights2_Flash t_88 = f__ability(v4, v12, v26);
v27 = t_88;
int64_t t_89 = (int64_t)v11;
S_scene_lights2_Flash t_90;
int32_t t_91 = v24->f2;
uint8_t t_92 = (t_91 > 0);
switch (t_92) {
case INT64_C(1):
{
int64_t t_93 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_30, 0)) tn_panic(1, 95445582148, t_93, l_30);
tn_str * t_94 = ((tn_str * *)d_30)[t_93];
S_game_rows_At t_95 = f_part_view_fields(v24, t_94);
S_scene_lights2_Flash t_96 = f__flash(v8, v0, t_95, v27);
t_90 = t_96;
break;
}
default: {
t_90 = v27;
break;
}
}
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_29, 0)) tn_panic(1, 95445582148, t_89, l_29);
((S_scene_lights2_Flash *)d_29)[t_89] = t_90;
v12 = v26;
v11 = (v11 + 1);
}
} else {
for (v25 = 0; v25 < t_84; v25++) { 
int64_t t_97 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_28, 0)) tn_panic(1, 95445582146, t_97, l_28);
int32_t t_98 = ((int32_t *)d_28)[t_97];
int32_t t_99; if (__builtin_expect(__builtin_add_overflow(v12, t_98, &t_99), 0)) tn_panic(217, 95445582146, 0, 0);
v26 = t_99;
S_scene_lights2_Flash t_100 = f__ability(v4, v12, v26);
v27 = t_100;
int64_t t_101 = (int64_t)v11;
S_scene_lights2_Flash t_102;
int32_t t_103 = v24->f2;
uint8_t t_104 = (t_103 > 0);
switch (t_104) {
case INT64_C(1):
{
int64_t t_105 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_30, 0)) tn_panic(1, 95445582148, t_105, l_30);
tn_str * t_106 = ((tn_str * *)d_30)[t_105];
S_game_rows_At t_107 = f_part_view_fields(v24, t_106);
S_scene_lights2_Flash t_108 = f__flash(v8, v0, t_107, v27);
t_102 = t_108;
break;
}
default: {
t_102 = v27;
break;
}
}
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_29, 0)) tn_panic(1, 95445582148, t_101, l_29);
((S_scene_lights2_Flash *)d_29)[t_101] = t_102;
v12 = v26;
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_109), 0)) tn_panic(217, 95445582150, 0, 0);
v11 = t_109;
}

}

}
tn_release(m_31);
}

}

}

return v9;
}
static void f__lamp_on(S_scene_lights2__Read v0, S_game_rows_Doc * v1, S_game_rows_At v2, tn_arr * v3) {
S_view_fields_Block * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_fields_Block * t_1 = f_open_view_fields(v1, v2);
v4 = t_1;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 101,110,97,98,108,101,100,0 } };
uint8_t t_3 = f_flag_view_fields(v4, ((tn_str *)&s_2), 1);
if (t_3) {
S_scene_lights2_Glow t_4 = f__glow_scene_lights(v0, v4);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, sizeof(S_scene_lights2_Glow), ks);
((S_scene_lights2_Glow *)v3->p)[v3->len++] = t_4;
}
}
static inline S_scene_lights2_SkyPalette f__no_day(void) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_vec3 t_2 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t_3 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t_4 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
return ((S_scene_lights2_SkyPalette){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = t_4, .f4 = (-1.0f) });
}
static tn_enum * f__preset(tn_str * v0) {
tn_enum * t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 100,101,115,101,114,116,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 115,110,111,119,0 } };
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 118,111,108,99,97,110,105,99,0 } };
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 111,118,101,114,99,97,115,116,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 99,97,118,101,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
S_vec3 t_8 = f_shader_new_vec3_float_float_float((1.0f), (0.9f), (0.72f));
S_vec3 t_9 = f_shader_new_vec3_float_float_float((0.62f), (0.6f), (0.55f));
S_vec3 t_10 = f_shader_new_vec3_float_float_float((0.45f), (0.36f), (0.24f));
S_vec3 t_11 = f_shader_new_vec3_float_float_float((0.85f), (0.76f), (0.6f));
S_vec3 t_12 = f_shader_new_vec3_float_float_float((0.7f), (0.75f), (1.0f));
S_vec3 t_13 = f_shader_new_vec3_float_float_float((0.16f), (0.16f), (0.26f));
S_vec3 t_14 = f_shader_new_vec3_float_float_float((0.08f), (0.07f), (0.07f));
S_vec3 t_15 = f_shader_new_vec3_float_float_float((0.1f), (0.1f), (0.16f));
S_scene_lights2__Preset t_16 = (S_scene_lights2__Preset){ .f0 = (-1.0f), .f1 = (-1.0f), .f2 = (0.85f), .f3 = (0.0f), .f4 = (0.0f), .f5 = ((S_scene_lights2_SkyPalette){ .f0 = t_8, .f1 = t_9, .f2 = t_10, .f3 = t_11, .f4 = (1.2f) }), .f6 = ((S_scene_lights2_SkyPalette){ .f0 = t_12, .f1 = t_13, .f2 = t_14, .f3 = t_15, .f4 = (0.32f) }) };
tn_enum * t_17 = tn_alloc(sizeof(V_33e86e17));
t_17->tag = 0;
((V_33e86e17 *)t_17)->f0 = t_16;
t_1 = t_17;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
S_vec3 t_18 = f_shader_new_vec3_float_float_float((1.0f), (0.97f), (0.94f));
S_vec3 t_19 = f_shader_new_vec3_float_float_float((0.62f), (0.7f), (0.82f));
S_vec3 t_20 = f_shader_new_vec3_float_float_float((0.55f), (0.58f), (0.62f));
S_vec3 t_21 = f_shader_new_vec3_float_float_float((0.8f), (0.85f), (0.92f));
S_vec3 t_22 = f_shader_new_vec3_float_float_float((0.62f), (0.72f), (1.0f));
S_vec3 t_23 = f_shader_new_vec3_float_float_float((0.15f), (0.19f), (0.32f));
S_vec3 t_24 = f_shader_new_vec3_float_float_float((0.12f), (0.13f), (0.17f));
S_vec3 t_25 = f_shader_new_vec3_float_float_float((0.12f), (0.15f), (0.22f));
S_scene_lights2__Preset t_26 = (S_scene_lights2__Preset){ .f0 = (-1.0f), .f1 = (-1.0f), .f2 = (0.8f), .f3 = (0.2f), .f4 = (0.0f), .f5 = ((S_scene_lights2_SkyPalette){ .f0 = t_18, .f1 = t_19, .f2 = t_20, .f3 = t_21, .f4 = (1.0f) }), .f6 = ((S_scene_lights2_SkyPalette){ .f0 = t_22, .f1 = t_23, .f2 = t_24, .f3 = t_25, .f4 = (0.34f) }) };
tn_enum * t_27 = tn_alloc(sizeof(V_33e86e17));
t_27->tag = 0;
((V_33e86e17 *)t_27)->f0 = t_26;
t_1 = t_27;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
S_vec3 t_28 = f_shader_new_vec3_float_float_float((1.0f), (0.62f), (0.4f));
S_vec3 t_29 = f_shader_new_vec3_float_float_float((0.45f), (0.3f), (0.28f));
S_vec3 t_30 = f_shader_new_vec3_float_float_float((0.3f), (0.14f), (0.08f));
S_vec3 t_31 = f_shader_new_vec3_float_float_float((0.5f), (0.28f), (0.2f));
S_vec3 t_32 = f_shader_new_vec3_float_float_float((0.9f), (0.5f), (0.35f));
S_vec3 t_33 = f_shader_new_vec3_float_float_float((0.12f), (0.06f), (0.06f));
S_vec3 t_34 = f_shader_new_vec3_float_float_float((0.14f), (0.05f), (0.02f));
S_vec3 t_35 = f_shader_new_vec3_float_float_float((0.14f), (0.06f), (0.05f));
S_scene_lights2__Preset t_36 = (S_scene_lights2__Preset){ .f0 = (-1.0f), .f1 = (-1.0f), .f2 = (1.0f), .f3 = (0.5f), .f4 = (0.0f), .f5 = ((S_scene_lights2_SkyPalette){ .f0 = t_28, .f1 = t_29, .f2 = t_30, .f3 = t_31, .f4 = (0.8f) }), .f6 = ((S_scene_lights2_SkyPalette){ .f0 = t_32, .f1 = t_33, .f2 = t_34, .f3 = t_35, .f4 = (0.22f) }) };
tn_enum * t_37 = tn_alloc(sizeof(V_33e86e17));
t_37->tag = 0;
((V_33e86e17 *)t_37)->f0 = t_36;
t_1 = t_37;
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
S_vec3 t_38 = f_shader_new_vec3_float_float_float((0.85f), (0.87f), (0.9f));
S_vec3 t_39 = f_shader_new_vec3_float_float_float((0.55f), (0.58f), (0.62f));
S_vec3 t_40 = f_shader_new_vec3_float_float_float((0.32f), (0.31f), (0.29f));
S_vec3 t_41 = f_shader_new_vec3_float_float_float((0.66f), (0.68f), (0.72f));
S_vec3 t_42 = f_shader_new_vec3_float_float_float((0.6f), (0.68f), (0.9f));
S_vec3 t_43 = f_shader_new_vec3_float_float_float((0.11f), (0.13f), (0.2f));
S_vec3 t_44 = f_shader_new_vec3_float_float_float((0.05f), (0.05f), (0.07f));
S_vec3 t_45 = f_shader_new_vec3_float_float_float((0.07f), (0.08f), (0.12f));
S_scene_lights2__Preset t_46 = (S_scene_lights2__Preset){ .f0 = (-1.0f), .f1 = (-1.0f), .f2 = (1.0f), .f3 = (0.85f), .f4 = (0.0f), .f5 = ((S_scene_lights2_SkyPalette){ .f0 = t_38, .f1 = t_39, .f2 = t_40, .f3 = t_41, .f4 = (0.75f) }), .f6 = ((S_scene_lights2_SkyPalette){ .f0 = t_42, .f1 = t_43, .f2 = t_44, .f3 = t_45, .f4 = (0.22f) }) };
tn_enum * t_47 = tn_alloc(sizeof(V_33e86e17));
t_47->tag = 0;
((V_33e86e17 *)t_47)->f0 = t_46;
t_1 = t_47;
} else
if (tn_streq(t_2, ((tn_str *)&s_7))) {
S_scene_lights2_SkyPalette t_48 = f__no_day();
S_vec3 t_49 = f_shader_new_vec3_float_float_float((0.5f), (0.55f), (0.7f));
S_vec3 t_50 = f_shader_new_vec3_float_float_float((0.05f), (0.05f), (0.07f));
S_vec3 t_51 = f_shader_new_vec3_float_float_float((0.03f), (0.03f), (0.03f));
S_vec3 t_52 = f_shader_new_vec3_float_float_float((0.02f), (0.02f), (0.03f));
S_scene_lights2__Preset t_53 = (S_scene_lights2__Preset){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (1.0f), .f3 = (0.0f), .f4 = (0.0f), .f5 = t_48, .f6 = ((S_scene_lights2_SkyPalette){ .f0 = t_49, .f1 = t_50, .f2 = t_51, .f3 = t_52, .f4 = (0.06f) }) };
tn_enum * t_54 = tn_alloc(sizeof(V_33e86e17));
t_54->tag = 0;
((V_33e86e17 *)t_54)->f0 = t_53;
t_1 = t_54;
} else
if (1) {
t_1 = ((tn_enum *)&tags[1]);
} else
__builtin_unreachable();
return t_1;
}
static inline float f__pick_scene_lights(S_scene_lights2__Pick * v0, tn_str * v1, float v2, float v3) {
S_game_rows_At v4;
S_view_fields_Block * t_1 = v0->f2;
S_game_rows_At t_2 = f_part_view_fields(t_1, v1);
v4 = t_2;
S_view_fields_Block * t_3 = v0->f2;
S_game_rows_Doc * t_4 = t_3->f0;
uint8_t t_5 = f_is_number_view_fields(t_4, v4);
if (t_5) {
S_view_fields_Block * t_6 = v0->f2;
S_game_rows_Doc * t_7 = t_6->f0;
uint8_t t_8 = v0->f0.f0;
float t_9 = f_exact_view_fields(t_7, v4, t_8, v3);
return t_9;
}
uint8_t t_10 = v0->f4;
uint8_t t_11 = t_10;
if (t_11) {
t_11 = (v2 >= (0.0f));
}
if (t_11) {
return v2;
}
S_scene_lights2__Read t_12 = v0->f0;
S_view_fields_Block * t_13 = v0->f1;
float t_14;
uint8_t t_15 = v0->f3;
uint8_t t_16 = t_15;
if (t_16) {
t_16 = (v2 >= (0.0f));
}
uint8_t t_17 = t_16;
switch (t_17) {
case INT64_C(1):
{
t_14 = v2;
break;
}
default: {
t_14 = v3;
break;
}
}
float t_18 = f__number_scene_lights(t_12, t_13, v1, t_14);
return t_18;
}
static inline int32_t f__pick_flag(S_scene_lights2__Pick * v0, tn_str * v1, uint8_t v2) {
int32_t t_1;
S_view_fields_Block * t_2 = v0->f2;
S_view_fields_Block * t_3 = v0->f1;
uint8_t t_4 = f_flag_view_fields(t_3, v1, v2);
uint8_t t_5 = f_flag_view_fields(t_2, v1, t_4);
uint8_t t_6 = t_5;
switch (t_6) {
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
return t_1;
}
static tn_enum * f__pick_list(S_scene_lights2__Pick * v0, tn_str * v1, int32_t v2) {
tn_arr * v3;
S_view_fields_Block * t_1 = v0->f2;
S_game_rows_Doc * t_2 = t_1->f0;
S_view_fields_Block * t_3 = v0->f2;
S_game_rows_At t_4 = f_part_view_fields(t_3, v1);
tn_enum * t_5 = f_list_view_fields(t_2, t_4, v2);
tn_enum * t_6 = t_5;
switch (t_6->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_caa9cd69_55 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_caa9cd69_55));
#else
v3 = ((V_9cbc26ad_55 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_9cbc26ad_55));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_55 *)t_7)->f0 = v3;
#else
((V_9cbc26ad_55 *)t_7)->f0 = v3;
#endif
return t_7;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_view_fields_Block * t_8 = v0->f1;
S_game_rows_Doc * t_9 = t_8->f0;
S_view_fields_Block * t_10 = v0->f1;
S_game_rows_At t_11 = f_part_view_fields(t_10, v1);
tn_enum * t_12 = f_list_view_fields(t_9, t_11, v2);
return t_12;
}
static inline S_scene_lights2_SkyPalette f__colours_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, S_scene_lights2_SkyPalette v2, float v3) {
char *mark = tn_mark();
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 115,117,110,0 } };
S_vec3 t_2 = v2.f0;
S_vec3 t_3 = f__three_scene_lights(v0, v1, ((tn_str *)&s_1), t_2);
static const struct { int32_t len; char d[4]; } s_4 = { 3, { 115,107,121,0 } };
S_vec3 t_5 = v2.f1;
S_vec3 t_6 = f__three_scene_lights(v0, v1, ((tn_str *)&s_4), t_5);
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 103,114,111,117,110,100,0 } };
S_vec3 t_8 = v2.f2;
S_vec3 t_9 = f__three_scene_lights(v0, v1, ((tn_str *)&s_7), t_8);
static const struct { int32_t len; char d[4]; } s_10 = { 3, { 102,111,103,0 } };
S_vec3 t_11 = v2.f3;
S_vec3 t_12 = f__three_scene_lights(v0, v1, ((tn_str *)&s_10), t_11);
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 115,117,110,75,0 } };
float t_14 = v2.f4;
float t_15 = f__number_scene_lights(v0, v1, ((tn_str *)&s_13), t_14);
float t_16 = f__within_scene_lights(t_15, (0.0f), v3);
S_scene_lights2_SkyPalette t_17 = ((S_scene_lights2_SkyPalette){ .f0 = t_3, .f1 = t_6, .f2 = t_9, .f3 = t_12, .f4 = t_16 });
tn_release(mark); return t_17;
}
static inline S_vec3 f__bright_scene_lights(S_vec3 v0) {
float t_1 = v0.f0;
float t_2 = f__within_scene_lights(t_1, (0.0f), (4.0f));
float t_3 = v0.f1;
float t_4 = f__within_scene_lights(t_3, (0.0f), (4.0f));
float t_5 = v0.f2;
float t_6 = f__within_scene_lights(t_5, (0.0f), (4.0f));
S_vec3 t_7 = f_shader_new_vec3_float_float_float(t_2, t_4, t_6);
return t_7;
}
static tn_str * f_rules_scene_lights_n(S_game_rows_Doc * v0, S_scene_lights2_SkyLight v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
S_scene_lights2__Read v5;
tn_arr * v6;
S_view_fields_Block * v7;
S_view_fields_Block * v8;
tn_str * v9;
tn_str * v10;
tn_enum * v11;
S_scene_lights2__Preset v12;
S_scene_lights2__Preset v13;
S_scene_lights2__Pick * v14;
float v15;
float v16;
tn_arr * v17;
S_vec3 v18;
int32_t v19;
tn_arr * v20;
S_vec3 v21;
int32_t v22;
tn_arr * v23;
S_scene_lights2_SkyPalette v24;
S_scene_lights2_SkyPalette v25;
int32_t v26;
S_vec3 v27;
S_vec3 v28;
float v29;
float v30;
int32_t v31;
S_view_fields_Block * v32;
S_game_rows_At v33;
S_game_rows_At v34;
S_game_rows_At v35;
S_view_fields_Block * v36;
float v37;
float v38;
S_game_rows_At v39;
tn_str * v40;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v5 = ((S_scene_lights2__Read){ .f0 = v3 });
tn_arr * t_1 = f_list_of_game_rows(v0, ((S_game_rows_At){ .f0 = 0 }));
v6 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v6->len, 0)) tn_panic(1, 95445582235, t_2, v6->len);
S_game_rows_At t_3 = ((S_game_rows_At *)v6->p)[t_2];
S_view_fields_Block * t_4 = f_open_view_fields(v0, t_3);
v7 = t_4;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v6->len, 0)) tn_panic(1, 95445582236, t_5, v6->len);
S_game_rows_At t_6 = ((S_game_rows_At *)v6->p)[t_5];
S_view_fields_Block * t_7 = f_open_view_fields(v0, t_6);
v8 = t_7;
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 112,114,101,115,101,116,0 } };
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
tn_str * t_10 = f_word_view_fields(v8, ((tn_str *)&s_8), ((tn_str *)&s_9));
v9 = t_10;
tn_str * t_11;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
uint8_t t_13 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_12)));
switch (t_13) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 112,114,101,115,101,116,0 } };
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
tn_str * t_16 = f_word_view_fields(v7, ((tn_str *)&s_14), ((tn_str *)&s_15));
t_11 = t_16;
break;
}
default: {
t_11 = v9;
break;
}
}
v10 = t_11;
tn_enum * t_17 = f__preset(v10);
v11 = t_17;
S_scene_lights2__Preset t_18;
tn_enum * t_19 = v11;
switch (t_19->tag) {
case INT64_C(0):
{
v12 = ((V_33e86e17 *)t_19)->f0;
t_18 = v12;
break;
}
case INT64_C(1):
{
S_scene_lights2_SkyPalette t_20 = f__no_day();
S_vec3 t_21 = f_shader_new_vec3_float_float_float((0.62f), (0.72f), (1.0f));
S_vec3 t_22 = f_shader_new_vec3_float_float_float((0.13f), (0.17f), (0.3f));
S_vec3 t_23 = f_shader_new_vec3_float_float_float((0.06f), (0.06f), (0.08f));
S_vec3 t_24 = f_shader_new_vec3_float_float_float((0.07f), (0.09f), (0.15f));
S_scene_lights2__Preset t_25 = (S_scene_lights2__Preset){ .f0 = (-1.0f), .f1 = (-1.0f), .f2 = (-1.0f), .f3 = (-1.0f), .f4 = (-1.0f), .f5 = t_20, .f6 = ((S_scene_lights2_SkyPalette){ .f0 = t_21, .f1 = t_22, .f2 = t_23, .f3 = t_24, .f4 = (0.28f) }) };
t_18 = t_25;
break;
}
default: __builtin_unreachable();
}
v13 = t_18;
uint8_t t_26;
tn_enum * t_27 = v11;
switch (t_27->tag) {
case INT64_C(0):
{
t_26 = 1;
break;
}
case INT64_C(1):
{
t_26 = 0;
break;
}
default: __builtin_unreachable();
}
uint8_t t_28;
tn_enum * t_29 = v11;
switch (t_29->tag) {
case INT64_C(0):
{
t_28 = 1;
break;
}
case INT64_C(1):
{
t_28 = 0;
break;
}
default: __builtin_unreachable();
}
uint8_t t_30 = t_28;
if (t_30) {
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
t_30 = ((uint8_t)!tn_streq(v9, ((tn_str *)&s_31)));
}
S_scene_lights2__Pick * t_32 = tn_alloc(sizeof(S_scene_lights2__Pick));
t_32->f0 = v5;
t_32->f1 = v7;
t_32->f2 = v8;
t_32->f3 = t_26;
t_32->f4 = t_30;
v14 = t_32;
v15 = (1.2f);
v16 = (0.5f);
static const struct { int32_t len; char d[5]; } s_33 = { 4, { 119,105,110,100,0 } };
tn_enum * t_34 = f__pick_list(v14, ((tn_str *)&s_33), 2);
tn_enum * t_35 = t_34;
switch (t_35->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v17 = ((V_caa9cd69_55 *)t_35)->f0;
#else
v17 = ((V_9cbc26ad_55 *)t_35)->f0;
#endif
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v17->len, 0)) tn_panic(1, 95445582249, t_36, v17->len);
S_game_rows_At t_37 = ((S_game_rows_At *)v17->p)[t_36];
float t_38 = f_exact_view_fields(v0, t_37, v3, (0.0f));
v15 = t_38;
int64_t t_39 = (int64_t)1;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v17->len, 0)) tn_panic(1, 95445582250, t_39, v17->len);
S_game_rows_At t_40 = ((S_game_rows_At *)v17->p)[t_39];
float t_41 = f_exact_view_fields(v0, t_40, v3, (0.0f));
v16 = t_41;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_vec3 t_42 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
v18 = t_42;
v19 = 0;
static const struct { int32_t len; char d[7]; } s_43 = { 6, { 115,117,110,68,105,114,0 } };
tn_enum * t_44 = f__pick_list(v14, ((tn_str *)&s_43), 3);
tn_enum * t_45 = t_44;
switch (t_45->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v20 = ((V_caa9cd69_55 *)t_45)->f0;
#else
v20 = ((V_9cbc26ad_55 *)t_45)->f0;
#endif
v19 = 1;
int64_t t_46 = (int64_t)0;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v20->len, 0)) tn_panic(1, 95445582257, t_46, v20->len);
S_game_rows_At t_47 = ((S_game_rows_At *)v20->p)[t_46];
float t_48 = f_exact_view_fields(v0, t_47, v3, (0.0f));
int64_t t_49 = (int64_t)1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v20->len, 0)) tn_panic(1, 95445582257, t_49, v20->len);
S_game_rows_At t_50 = ((S_game_rows_At *)v20->p)[t_49];
float t_51 = f_exact_view_fields(v0, t_50, v3, (0.0f));
float t_52 = tn_max_f32(t_51, (0.2f));
int64_t t_53 = (int64_t)2;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v20->len, 0)) tn_panic(1, 95445582257, t_53, v20->len);
S_game_rows_At t_54 = ((S_game_rows_At *)v20->p)[t_53];
float t_55 = f_exact_view_fields(v0, t_54, v3, (0.0f));
S_vec3 t_56 = f_shader_new_vec3_float_float_float(t_48, t_52, t_55);
S_vec3 t_57 = f__unit_scene_lights(t_56);
v18 = t_57;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_vec3 t_58 = f_shader_new_vec3_float_float_float((0.68f), (0.79f), (0.91f));
v21 = t_58;
v22 = 0;
static const struct { int32_t len; char d[8]; } s_59 = { 7, { 115,110,111,119,70,111,103,0 } };
tn_enum * t_60 = f__pick_list(v14, ((tn_str *)&s_59), 3);
tn_enum * t_61 = t_60;
switch (t_61->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v23 = ((V_caa9cd69_55 *)t_61)->f0;
#else
v23 = ((V_9cbc26ad_55 *)t_61)->f0;
#endif
v22 = 1;
int64_t t_62 = (int64_t)0;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v23->len, 0)) tn_panic(1, 95445582263, t_62, v23->len);
S_game_rows_At t_63 = ((S_game_rows_At *)v23->p)[t_62];
float t_64 = f_exact_view_fields(v0, t_63, v3, (0.0f));
int64_t t_65 = (int64_t)1;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v23->len, 0)) tn_panic(1, 95445582263, t_65, v23->len);
S_game_rows_At t_66 = ((S_game_rows_At *)v23->p)[t_65];
float t_67 = f_exact_view_fields(v0, t_66, v3, (0.0f));
int64_t t_68 = (int64_t)2;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v23->len, 0)) tn_panic(1, 95445582263, t_68, v23->len);
S_game_rows_At t_69 = ((S_game_rows_At *)v23->p)[t_68];
float t_70 = f_exact_view_fields(v0, t_69, v3, (0.0f));
S_vec3 t_71 = f_shader_new_vec3_float_float_float(t_64, t_67, t_70);
S_vec3 t_72 = f__bright_scene_lights(t_71);
v21 = t_72;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_scene_lights2_SkyPalette t_73 = v13.f5;
v24 = t_73;
S_scene_lights2_SkyPalette t_74 = v13.f6;
v25 = t_74;
v26 = 0;
S_vec3 t_75 = f_shader_new_vec3_float_float_float((0.39f), (0.568f), (0.67f));
v27 = t_75;
S_vec3 t_76 = f_shader_new_vec3_float_float_float((1.0f), (0.702f), (0.318f));
v28 = t_76;
v29 = (0.73f);
v30 = (1.0f);
v31 = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_77 = tn_arr_new(2, 8, 95445582276);
#else
tn_arr * t_77 = tn_arr_new(2, 4, 95445582276);
#endif
((S_view_fields_Block * *)t_77->p)[0] = v7;
((S_view_fields_Block * *)t_77->p)[1] = v8;
tn_arr * t_78 = t_77;
int32_t t_79 = t_78->len;
char *m_80 = tn_mark();
for (int64_t it_78 = 0; it_78 < t_79; it_78++) { tn_release(m_80);
v32 = ((S_view_fields_Block * *)t_78->p)[it_78];
static const struct { int32_t len; char d[4]; } s_81 = { 3, { 100,97,121,0 } };
S_game_rows_At t_82 = f_part_view_fields(v32, ((tn_str *)&s_81));
v33 = t_82;
uint8_t t_83 = f_is_object_view_fields(v0, v33);
if (t_83) {
float t_84 = v24.f4;
if (((uint8_t)tn_lt_f32(t_84, (0.0f)))) {
S_vec3 t_85 = v1.f2;
S_vec3 t_86 = v1.f3;
S_vec3 t_87 = v1.f4;
S_vec3 t_88 = v1.f5;
v24 = ((S_scene_lights2_SkyPalette){ .f0 = t_85, .f1 = t_86, .f2 = t_87, .f3 = t_88, .f4 = (1.0f) });
}
S_view_fields_Block * t_89 = f_open_view_fields(v0, v33);
S_scene_lights2_SkyPalette t_90 = f__colours_scene_lights(v5, t_89, v24, (1e30f));
v24 = t_90;
}
static const struct { int32_t len; char d[6]; } s_91 = { 5, { 110,105,103,104,116,0 } };
S_game_rows_At t_92 = f_part_view_fields(v32, ((tn_str *)&s_91));
v34 = t_92;
uint8_t t_93 = f_is_object_view_fields(v0, v34);
if (t_93) {
S_view_fields_Block * t_94 = f_open_view_fields(v0, v34);
S_scene_lights2_SkyPalette t_95 = f__colours_scene_lights(v5, t_94, v25, (1.0f));
v25 = t_95;
}
static const struct { int32_t len; char d[8]; } s_96 = { 7, { 115,107,121,68,111,109,101,0 } };
S_game_rows_At t_97 = f_part_view_fields(v32, ((tn_str *)&s_96));
v35 = t_97;
int32_t t_98;
uint8_t t_99 = f_flag_game_rows(v0, v35, (v26 != 0));
uint8_t t_100 = t_99;
switch (t_100) {
case INT64_C(1):
{
t_98 = 1;
break;
}
default: {
t_98 = 0;
break;
}
}
v26 = t_98;
uint8_t t_101 = f_is_object_view_fields(v0, v35);
if (t_101) {
S_view_fields_Block * t_102 = f_open_view_fields(v0, v35);
v36 = t_102;
int32_t t_103;
static const struct { int32_t len; char d[8]; } s_104 = { 7, { 101,110,97,98,108,101,100,0 } };
uint8_t t_105 = f_flag_view_fields(v36, ((tn_str *)&s_104), 1);
uint8_t t_106 = t_105;
switch (t_106) {
case INT64_C(1):
{
t_103 = 1;
break;
}
default: {
t_103 = 0;
break;
}
}
v26 = t_103;
static const struct { int32_t len; char d[7]; } s_107 = { 6, { 122,101,110,105,116,104,0 } };
S_vec3 t_108 = f__three_scene_lights(v5, v36, ((tn_str *)&s_107), v27);
S_vec3 t_109 = f__bright_scene_lights(t_108);
v27 = t_109;
static const struct { int32_t len; char d[5]; } s_110 = { 4, { 103,108,111,119,0 } };
S_vec3 t_111 = f__three_scene_lights(v5, v36, ((tn_str *)&s_110), v28);
S_vec3 t_112 = f__bright_scene_lights(t_111);
v28 = t_112;
static const struct { int32_t len; char d[7]; } s_113 = { 6, { 104,101,105,103,104,116,0 } };
float t_114 = f__number_scene_lights(v5, v36, ((tn_str *)&s_113), v29);
float t_115 = f__within_scene_lights(t_114, (0.02f), (1.0f));
v29 = t_115;
static const struct { int32_t len; char d[13]; } s_116 = { 12, { 103,108,111,119,83,116,114,101,110,103,116,104,0 } };
float t_117 = f__number_scene_lights(v5, v36, ((tn_str *)&s_116), v30);
float t_118 = f__within_scene_lights(t_117, (0.0f), (8.0f));
v30 = t_118;
int32_t t_119;
static const struct { int32_t len; char d[5]; } s_120 = { 4, { 100,105,115,99,0 } };
uint8_t t_121 = f_flag_view_fields(v36, ((tn_str *)&s_120), (v31 != 0));
uint8_t t_122 = t_121;
switch (t_122) {
case INT64_C(1):
{
t_119 = 1;
break;
}
default: {
t_119 = 0;
break;
}
}
v31 = t_119;
}
}
tn_release(m_80);

static const struct { int32_t len; char d[11]; } s_123 = { 10, { 102,111,103,68,101,110,115,105,116,121,0 } };
float t_124 = f__pick_scene_lights(v14, ((tn_str *)&s_123), (-1.0f), (-1.0f));
v37 = t_124;
static const struct { int32_t len; char d[15]; } s_125 = { 14, { 115,104,97,100,111,119,83,111,102,116,110,101,115,115,0 } };
float t_126 = f__pick_scene_lights(v14, ((tn_str *)&s_125), (-1.0f), (-1.0f));
v38 = t_126;
static const struct { int32_t len; char d[12]; } s_127 = { 11, { 109,111,100,101,108,79,117,116,112,117,116,0 } };
S_game_rows_At t_128 = f_part_view_fields(v8, ((tn_str *)&s_127));
v39 = t_128;
tn_str * t_129;
uint8_t t_130 = f_is_text_view_fields(v0, v39);
uint8_t t_131 = t_130;
switch (t_131) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_132 = { 0, { 0 } };
tn_str * t_133 = f_word_game_rows(v0, v39, ((tn_str *)&s_132));
t_129 = t_133;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_134 = { 11, { 109,111,100,101,108,79,117,116,112,117,116,0 } };
static const struct { int32_t len; char d[1]; } s_135 = { 0, { 0 } };
tn_str * t_136 = f_word_view_fields(v7, ((tn_str *)&s_134), ((tn_str *)&s_135));
t_129 = t_136;
break;
}
}
v40 = t_129;
int64_t t_137 = (int64_t)0;
int32_t t_138;
int64_t t_139 = (int64_t)0;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v6->len, 0)) tn_panic(1, 95445582302, t_139, v6->len);
S_game_rows_At t_140 = ((S_game_rows_At *)v6->p)[t_139];
uint8_t t_141 = f_is_object_view_fields(v0, t_140);
uint8_t t_142 = t_141;
if (!t_142) {
int64_t t_143 = (int64_t)1;
if (__builtin_expect((uint64_t)t_143 >= (uint64_t)v6->len, 0)) tn_panic(1, 95445582302, t_143, v6->len);
S_game_rows_At t_144 = ((S_game_rows_At *)v6->p)[t_143];
uint8_t t_145 = f_is_object_view_fields(v0, t_144);
t_142 = t_145;
}
uint8_t t_146 = t_142;
if (!t_146) {
uint8_t t_147 = f__any_scene_lights(v2);
t_146 = t_147;
}
uint8_t t_148 = t_146;
switch (t_148) {
case INT64_C(1):
{
t_138 = 1;
break;
}
default: {
t_138 = 0;
break;
}
}
static const struct { int32_t len; char d[17]; } s_149 = { 16, { 119,97,116,101,114,82,101,102,108,101,99,116,105,111,110,115,0 } };
int32_t t_150 = f__pick_flag(v14, ((tn_str *)&s_149), 1);
static const struct { int32_t len; char d[14]; } s_151 = { 13, { 99,111,109,98,97,116,70,108,97,115,104,101,115,0 } };
int32_t t_152 = f__pick_flag(v14, ((tn_str *)&s_151), 1);
static const struct { int32_t len; char d[8]; } s_153 = { 7, { 116,111,110,101,109,97,112,0 } };
int32_t t_154 = f__pick_flag(v14, ((tn_str *)&s_153), 1);
int32_t t_155;
static const struct { int32_t len; char d[5]; } s_156 = { 4, { 115,114,103,98,0 } };
uint8_t t_157 = ((uint8_t)tn_streq(v40, ((tn_str *)&s_156)));
switch (t_157) {
case INT64_C(1):
{
t_155 = 1;
break;
}
default: {
t_155 = 0;
break;
}
}
int64_t t_158 = (int64_t)2;
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582304, t_158, v2->len);
float t_159 = ((float *)v2->p)[t_158];
static const struct { int32_t len; char d[5]; } s_160 = { 4, { 116,105,109,101,0 } };
float t_161 = v13.f0;
float t_162 = f__pick_scene_lights(v14, ((tn_str *)&s_160), t_161, (0.5f));
float t_163 = f__said_scene_lights(t_159, t_162);
static const struct { int32_t len; char d[10]; } s_164 = { 9, { 100,97,121,76,101,110,103,116,104,0 } };
float t_165 = v13.f1;
float t_166 = f__pick_scene_lights(v14, ((tn_str *)&s_164), t_165, (0.0f));
float t_167 = tn_max_f32(t_166, (0.0f));
static const struct { int32_t len; char d[11]; } s_168 = { 10, { 110,105,103,104,116,76,101,118,101,108,0 } };
float t_169 = v13.f2;
float t_170 = f__pick_scene_lights(v14, ((tn_str *)&s_168), t_169, (1.0f));
float t_171 = f__within_scene_lights(t_170, (0.0f), (1.0f));
int64_t t_172 = (int64_t)3;
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582306, t_172, v2->len);
float t_173 = ((float *)v2->p)[t_172];
float t_174 = f__said_scene_lights(t_173, (-1.0f));
float t_175;
int64_t t_176 = (int64_t)3;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582306, t_176, v2->len);
float t_177 = ((float *)v2->p)[t_176];
int64_t t_178 = (int64_t)3;
if (__builtin_expect((uint64_t)t_178 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582306, t_178, v2->len);
float t_179 = ((float *)v2->p)[t_178];
uint8_t t_180 = (t_177 == t_179);
switch (t_180) {
case INT64_C(1):
{
t_175 = (0.0f);
break;
}
default: {
t_175 = (-1.0f);
break;
}
}
float t_181 = f__within_scene_lights(t_174, t_175, (1.0f));
int64_t t_182 = (int64_t)0;
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582307, t_182, v2->len);
float t_183 = ((float *)v2->p)[t_182];
static const struct { int32_t len; char d[7]; } s_184 = { 6, { 99,108,111,117,100,115,0 } };
float t_185 = v13.f3;
float t_186 = f__pick_scene_lights(v14, ((tn_str *)&s_184), t_185, (0.0f));
float t_187 = f__said_scene_lights(t_183, t_186);
float t_188 = f__within_scene_lights(t_187, (0.0f), (1.0f));
static const struct { int32_t len; char d[14]; } s_189 = { 13, { 99,108,111,117,100,83,116,114,101,110,103,116,104,0 } };
float t_190 = f__pick_scene_lights(v14, ((tn_str *)&s_189), (-1.0f), (0.45f));
float t_191 = f__within_scene_lights(t_190, (0.0f), (1.0f));
static const struct { int32_t len; char d[11]; } s_192 = { 10, { 99,108,111,117,100,83,99,97,108,101,0 } };
float t_193 = f__pick_scene_lights(v14, ((tn_str *)&s_192), (-1.0f), (1.0f));
float t_194 = tn_max_f32(t_193, (0.05f));
int64_t t_195 = (int64_t)1;
if (__builtin_expect((uint64_t)t_195 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582309, t_195, v2->len);
float t_196 = ((float *)v2->p)[t_195];
static const struct { int32_t len; char d[6]; } s_197 = { 5, { 115,116,111,114,109,0 } };
float t_198 = v13.f4;
float t_199 = f__pick_scene_lights(v14, ((tn_str *)&s_197), t_198, (0.0f));
float t_200 = f__said_scene_lights(t_196, t_199);
float t_201 = f__within_scene_lights(t_200, (0.0f), (1.0f));
float t_202;
uint8_t t_203 = (v38 >= (0.0f));
switch (t_203) {
case INT64_C(1):
{
float t_204 = f__within_scene_lights(v38, (0.02f), (1.0f));
t_202 = t_204;
break;
}
default: {
t_202 = v38;
break;
}
}
float t_205;
uint8_t t_206 = (v37 >= (0.0f));
switch (t_206) {
case INT64_C(1):
{
float t_207 = tn_min_f32(v37, (1.0f));
t_205 = t_207;
break;
}
default: {
t_205 = v37;
break;
}
}
static const struct { int32_t len; char d[14]; } s_208 = { 13, { 115,110,111,119,70,111,103,65,109,111,117,110,116,0 } };
float t_209 = f__pick_scene_lights(v14, ((tn_str *)&s_208), (-1.0f), (0.6f));
float t_210 = f__within_scene_lights(t_209, (0.0f), (1.0f));
S_scene_lights2_SkyRules t_211 = (S_scene_lights2_SkyRules){ .f0 = v24, .f1 = v25, .f2 = t_138, .f3 = t_150, .f4 = t_152, .f5 = t_154, .f6 = t_155, .f7 = t_163, .f8 = t_167, .f9 = t_171, .f10 = t_181, .f11 = t_188, .f12 = t_191, .f13 = t_194, .f14 = v15, .f15 = v16, .f16 = t_201, .f17 = v19, .f18 = v18, .f19 = t_202, .f20 = t_205, .f21 = v26, .f22 = v27, .f23 = v28, .f24 = v29, .f25 = v30, .f26 = v31, .f27 = v22, .f28 = v21, .f29 = t_210 };
if (__builtin_expect((uint64_t)t_137 >= (uint64_t)v4->len, 0)) tn_panic(1, 95445582301, t_137, v4->len);
((S_scene_lights2_SkyRules *)v4->p)[t_137] = t_211;
tn_str * t_212;
uint8_t t_213;
tn_enum * t_214 = v11;
switch (t_214->tag) {
case INT64_C(0):
{
t_213 = 0;
break;
}
case INT64_C(1):
{
t_213 = 1;
break;
}
default: __builtin_unreachable();
}
uint8_t t_215 = t_213;
switch (t_215) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_216 = { 0, { 0 } };
t_212 = ((tn_str *)&s_216);
break;
}
default: {
t_212 = v10;
break;
}
}
return t_212;
}
static inline float f__said_scene_lights(float v0, float v1) {
float t_1;
uint8_t t_2 = (v0 == v0);
switch (t_2) {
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
static inline uint8_t f__any_scene_lights(tn_arr * v0) {
float v1;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v1 = ((float *)t_1->p)[it_1];
if ((v1 == v1)) {
return 1;
}
}


return 0;
}
static inline S_vec3 f_sun_at(S_vec3 v0, float v1) {
float t_1 = f__height_scene_lights(v1);
S_vec3 t_2 = f__sun_at(v0, v1, t_1);
return t_2;
}
static inline float f__height_scene_lights(float v0) {
return (f_sinf(((6.2831855f) * (v0 - (0.25f)))));
}
static inline S_vec3 f__sun_at(S_vec3 v0, float v1, float v2) {
float v3;
float v4;
float v5;
float v6;
float v7;
float t_1 = v0.f0;
float t_2 = v0.f0;
float t_3 = v0.f2;
float t_4 = v0.f2;
float t_5 = sqrtf(((t_1 * t_2) + (t_3 * t_4)));
v3 = t_5;
float t_6 = v0.f2;
float t_7 = v0.f0;
v4 = (f_atan2f_math(t_6, t_7));
v5 = (f_sinf(((6.2831855f) * (v1 - (0.5f)))));
v6 = (v4 + ((0.75f) * v5));
float t_8 = tn_max_f32(v3, (0.3f));
v7 = t_8;
float t_9 = fabsf(v2);
float t_10 = v0.f1;
float t_11 = tn_max_f32(t_10, (0.5f));
S_vec3 t_12 = f_shader_new_vec3_float_float_float(((f_cos2f(v6)) * v7), (((0.45f) + ((0.55f) * t_9)) * t_11), ((f_sin2f(v6)) * v7));
S_vec3 t_13 = f__unit_scene_lights(t_12);
return t_13;
}
static inline float f_lightning_scene_lights_n(double v0, float v1) {
float v2;
double v3;
int32_t v4;
int64_t v5;
float v6;
float v7;
float v8;
float v9;
if ((!((uint8_t)tn_lt_f32((0.0f), v1)))) {
return (0.0f);
}
v2 = (0.0f);
double t_1 = floor(v0);
v3 = t_1;
{
for (v4 = 0; v4 < 2; v4++) { 
int64_t t_2 = tn_f2i(v3);
v5 = (((t_2 - ((int64_t)v4)) * INT64_C(2654435761)) & INT64_C(4294967295));
v5 = (v5 ^ (v5 >> (15 & 63)));
v5 = ((v5 * INT64_C(2246822519)) & INT64_C(4294967295));
v5 = (v5 ^ (v5 >> (13 & 63)));
if (((uint8_t)tn_lt_f32((v1 * (0.16f)), (((float)(v5 & INT64_C(65535))) / (65535.0f))))) {
continue;
}
v6 = (((float)(v3 - ((double)v4))) + (((float)((v5 >> (16 & 63)) & INT64_C(255))) / (255.0f)));
v7 = (((float)v0) - v6);
uint8_t t_3 = ((uint8_t)tn_lt_f32(v7, (0.0f)));
if (!t_3) {
t_3 = (v7 > (0.45f));
}
if (t_3) {
continue;
}
v8 = (f_expf(((- v7) * (30.0f))));
float t_4;
uint8_t t_5 = (v7 > (0.12f));
switch (t_5) {
case INT64_C(1):
{
t_4 = ((0.6f) * (f_expf(((- (v7 - (0.12f))) * (22.0f)))));
break;
}
default: {
t_4 = (0.0f);
break;
}
}
v9 = t_4;
float t_6 = tn_min_f32((v8 + v9), (1.0f));
float t_7 = tn_max_f32(v2, t_6);
v2 = t_7;
}

}

return v2;
}
static void f_sky_scene_lights_n(S_scene_lights2_SkyRules v0, tn_arr * v1, tn_arr * v2, S_scene_lights2_SkyPreview v3, double v4, float v5) {
S_scene_lights2_SkyNow v6;
S_scene_lights2_SkyLight v7;
S_scene_lights2_SkyLight v8;
float v9;
float v10;
uint8_t v11;
float v12;
float v13;
S_scene_lights2_SkyPalette v14;
S_vec3 v15;
float v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 95445582366, t_1, v1->len);
S_scene_lights2_SkyNow t_2 = ((S_scene_lights2_SkyNow *)v1->p)[t_1];
v6 = t_2;
int32_t t_3 = v6.f4;
if ((t_3 == 0)) {
int64_t t_4 = (int64_t)1;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582368, t_5, v2->len);
S_scene_lights2_SkyLight t_6 = ((S_scene_lights2_SkyLight *)v2->p)[t_5];
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582368, t_4, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_4] = t_6;
v6.f4 = 1;
}
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582371, t_7, v2->len);
S_scene_lights2_SkyLight t_8 = ((S_scene_lights2_SkyLight *)v2->p)[t_7];
v7 = t_8;
int32_t t_9 = v0.f17;
if ((t_9 != 0)) {
S_vec3 t_10 = v0.f18;
v7.f0 = t_10;
}
float t_11;
float t_12 = v0.f19;
uint8_t t_13 = (t_12 >= (0.0f));
switch (t_13) {
case INT64_C(1):
{
float t_14 = v0.f19;
t_11 = t_14;
break;
}
default: {
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582373, t_15, v2->len);
float t_16 = ((S_scene_lights2_SkyLight *)v2->p)[t_15].f7;
t_11 = t_16;
break;
}
}
v7.f7 = t_11;
float t_17;
float t_18 = v0.f20;
uint8_t t_19 = (t_18 >= (0.0f));
switch (t_19) {
case INT64_C(1):
{
float t_20 = v0.f20;
t_17 = t_20;
break;
}
default: {
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582374, t_21, v2->len);
float t_22 = ((S_scene_lights2_SkyLight *)v2->p)[t_21].f6;
t_17 = t_22;
break;
}
}
v7.f6 = t_17;
int32_t t_23 = v0.f5;
v7.f13 = t_23;
int32_t t_24 = v0.f6;
v7.f14 = t_24;
int32_t t_25 = v0.f21;
v7.f15 = t_25;
S_vec3 t_26 = v0.f22;
v7.f8 = t_26;
float t_27 = v0.f24;
v7.f9 = t_27;
S_vec3 t_28 = v0.f23;
v7.f10 = t_28;
float t_29 = v0.f25;
v7.f11 = t_29;
int32_t t_30 = v0.f26;
v7.f16 = t_30;
int64_t t_31 = (int64_t)1;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582383, t_31, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_31] = v7;
v8 = v7;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582386, t_32, v2->len);
float t_33 = ((S_scene_lights2_SkyLight *)v2->p)[t_32].f12;
v8.f12 = t_33;
int32_t t_34 = v0.f2;
uint8_t t_35 = (t_34 == 0);
if (t_35) {
int32_t t_36 = v3.f0;
t_35 = (t_36 == 0);
}
uint8_t t_37 = t_35;
if (t_37) {
t_37 = (!(v5 >= (0.0f)));
}
if (t_37) {
int32_t t_38 = v6.f5;
if ((t_38 == 0)) {
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582389, t_39, v2->len);
S_vec3 t_40 = ((S_scene_lights2_SkyLight *)v2->p)[t_39].f0;
v8.f0 = t_40;
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582390, t_41, v2->len);
float t_42 = ((S_scene_lights2_SkyLight *)v2->p)[t_41].f1;
v8.f1 = t_42;
int64_t t_43 = (int64_t)0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582391, t_43, v2->len);
S_vec3 t_44 = ((S_scene_lights2_SkyLight *)v2->p)[t_43].f2;
v8.f2 = t_44;
int64_t t_45 = (int64_t)0;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582392, t_45, v2->len);
S_vec3 t_46 = ((S_scene_lights2_SkyLight *)v2->p)[t_45].f3;
v8.f3 = t_46;
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582393, t_47, v2->len);
S_vec3 t_48 = ((S_scene_lights2_SkyLight *)v2->p)[t_47].f4;
v8.f4 = t_48;
int64_t t_49 = (int64_t)0;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582394, t_49, v2->len);
S_vec3 t_50 = ((S_scene_lights2_SkyLight *)v2->p)[t_49].f5;
v8.f5 = t_50;
}
v6.f0 = (0.0f);
v6.f1 = (0.0f);
v6.f5 = 0;
int64_t t_51 = (int64_t)0;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582399, t_51, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_51] = v8;
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 95445582400, t_52, v1->len);
((S_scene_lights2_SkyNow *)v1->p)[t_52] = v6;
return;
}
v6.f5 = 1;
float t_53;
int32_t t_54 = v3.f0;
uint8_t t_55 = (t_54 != 0);
switch (t_55) {
case INT64_C(1):
{
float t_56 = v3.f1;
t_53 = t_56;
break;
}
default: {
float t_57;
uint8_t t_58 = (v5 >= (0.0f));
switch (t_58) {
case INT64_C(1):
{
t_57 = v5;
break;
}
default: {
float t_59 = v0.f7;
float t_60;
float t_61 = v0.f8;
uint8_t t_62 = ((uint8_t)tn_lt_f32((0.0f), t_61));
switch (t_62) {
case INT64_C(1):
{
float t_63 = v0.f8;
t_60 = (((float)v4) / t_63);
break;
}
default: {
t_60 = (0.0f);
break;
}
}
t_57 = (t_59 + t_60);
break;
}
}
t_53 = t_57;
break;
}
}
float t_64 = f__part_scene_lights(t_53);
v9 = t_64;
v6.f2 = v9;
float t_65 = f__height_scene_lights(v9);
v10 = t_65;
float t_66 = v0.f10;
v11 = (t_66 >= (0.0f));
float t_67;
uint8_t t_68 = v11;
switch (t_68) {
case INT64_C(1):
{
float t_69 = v0.f10;
t_67 = t_69;
break;
}
default: {
float t_70 = f__smooth_scene_lights((0.0f), (-0.3f), v10);
float t_71 = v0.f9;
t_67 = (t_70 * t_71);
break;
}
}
v12 = t_67;
float t_72;
uint8_t t_73 = v11;
switch (t_73) {
case INT64_C(1):
{
t_72 = (0.0f);
break;
}
default: {
float t_74 = fabsf(v10);
float t_75 = f__smooth_scene_lights((0.05f), (0.4f), t_74);
t_72 = (((1.0f) - t_75) * ((1.0f) - (v12 * (0.7f))));
break;
}
}
v13 = t_72;
v6.f0 = v12;
v6.f1 = v13;
if ((!v11)) {
S_vec3 t_76 = v7.f0;
S_vec3 t_77 = f__sun_at(t_76, v9, v10);
v8.f0 = t_77;
}
S_scene_lights2_SkyPalette t_78;
float t_79 = v0.f0.f4;
uint8_t t_80 = (t_79 >= (0.0f));
switch (t_80) {
case INT64_C(1):
{
S_scene_lights2_SkyPalette t_81 = v0.f0;
t_78 = t_81;
break;
}
default: {
S_vec3 t_82 = v7.f2;
S_vec3 t_83 = v7.f3;
S_vec3 t_84 = v7.f4;
S_vec3 t_85 = v7.f5;
t_78 = ((S_scene_lights2_SkyPalette){ .f0 = t_82, .f1 = t_83, .f2 = t_84, .f3 = t_85, .f4 = (1.0f) });
break;
}
}
v14 = t_78;
S_vec3 t_86 = f_shader_new_vec3_float_float_float((1.0f), (0.5f), (0.24f));
v15 = t_86;
float t_87 = v7.f1;
float t_88 = v14.f4;
float t_89 = v0.f1.f4;
v8.f1 = (((t_87 * t_88) * ((1.0f) - ((0.2f) * v13))) * ((1.0f) - (((1.0f) - t_89) * v12)));
S_vec3 t_90 = v14.f0;
S_vec3 t_91 = f__mix_scene_lights(t_90, v15, v13);
S_vec3 t_92 = v0.f1.f0;
S_vec3 t_93 = f__mix_scene_lights(t_91, t_92, v12);
v8.f2 = t_93;
S_vec3 t_94 = v14.f1;
S_vec3 t_95 = f_shader_new_vec3_float_float_float((0.62f), (0.44f), (0.46f));
S_vec3 t_96 = f__mix_scene_lights(t_94, t_95, v13);
S_vec3 t_97 = v0.f1.f1;
S_vec3 t_98 = f__mix_scene_lights(t_96, t_97, v12);
v8.f3 = t_98;
S_vec3 t_99 = v14.f2;
S_vec3 t_100 = v14.f2;
S_vec3 t_101 = f__times_scene_lights(t_100, (0.8f));
S_vec3 t_102 = f__mix_scene_lights(t_99, t_101, v13);
S_vec3 t_103 = v0.f1.f2;
S_vec3 t_104 = f__mix_scene_lights(t_102, t_103, v12);
v8.f4 = t_104;
S_vec3 t_105 = v14.f3;
S_vec3 t_106 = f_shader_new_vec3_float_float_float((0.86f), (0.56f), (0.42f));
S_vec3 t_107 = f__mix_scene_lights(t_105, t_106, v13);
S_vec3 t_108 = v0.f1.f3;
S_vec3 t_109 = f__mix_scene_lights(t_107, t_108, v12);
v8.f5 = t_109;
S_vec3 t_110 = v0.f22;
S_vec3 t_111 = f_shader_new_vec3_float_float_float((0.42f), (0.4f), (0.52f));
S_vec3 t_112 = f__mix_scene_lights(t_110, t_111, (v13 * (0.6f)));
S_vec3 t_113 = v0.f1.f1;
S_vec3 t_114 = f__times_scene_lights(t_113, (0.45f));
S_vec3 t_115 = f__mix_scene_lights(t_112, t_114, v12);
v8.f8 = t_115;
S_vec3 t_116 = v0.f23;
S_vec3 t_117 = f__mix_scene_lights(t_116, v15, (v13 * (0.5f)));
v8.f10 = t_117;
float t_118 = v0.f25;
float t_119 = f__smooth_scene_lights((-0.08f), (0.06f), v10);
v8.f11 = ((t_118 * t_119) * ((1.0f) - v12));
int32_t t_120 = v0.f27;
uint8_t t_121 = (t_120 != 0);
if (t_121) {
float t_122 = v8.f12;
t_121 = ((uint8_t)tn_lt_f32((0.0f), t_122));
}
if (t_121) {
S_vec3 t_123 = v8.f5;
S_vec3 t_124 = v0.f28;
float t_125 = v0.f29;
float t_126 = v8.f12;
float t_127 = tn_min_f32(t_126, (1.0f));
S_vec3 t_128 = f__mix_scene_lights(t_123, t_124, (t_125 * t_127));
v8.f5 = t_128;
}
v6.f3 = (0.0f);
float t_129;
int32_t t_130 = v3.f0;
uint8_t t_131 = (t_130 != 0);
switch (t_131) {
case INT64_C(1):
{
float t_132 = v3.f3;
t_129 = t_132;
break;
}
default: {
float t_133 = v0.f16;
t_129 = t_133;
break;
}
}
v16 = t_129;
if (((uint8_t)tn_lt_f32((0.0f), v16))) {
float t_134 = v8.f1;
v8.f1 = (t_134 * ((1.0f) - ((0.45f) * v16)));
S_vec3 t_135 = v8.f2;
S_vec3 t_136 = f_shader_new_vec3_float_float_float((0.75f), (0.78f), (0.85f));
S_vec3 t_137 = f__mix_scene_lights(t_135, t_136, ((0.5f) * v16));
v8.f2 = t_137;
S_vec3 t_138 = v8.f5;
S_vec3 t_139 = v8.f5;
S_vec3 t_140 = f__times_scene_lights(t_139, (0.6f));
S_vec3 t_141 = f__mix_scene_lights(t_138, t_140, v16);
v8.f5 = t_141;
S_vec3 t_142 = v8.f8;
S_vec3 t_143 = v8.f5;
S_vec3 t_144 = f__mix_scene_lights(t_142, t_143, ((0.8f) * v16));
v8.f8 = t_144;
float t_145 = v8.f11;
v8.f11 = (t_145 * ((1.0f) - ((0.85f) * v16)));
float t_146 = f_lightning_scene_lights_n(v4, v16);
v17 = t_146;
v6.f3 = v17;
if (((uint8_t)tn_lt_f32((0.0f), v17))) {
float t_147 = v8.f1;
v8.f1 = (t_147 + ((1.6f) * v17));
S_vec3 t_148 = v8.f2;
S_vec3 t_149 = f_shader_new_vec3_float_float_float((0.85f), (0.9f), (1.0f));
S_vec3 t_150 = f__mix_scene_lights(t_148, t_149, v17);
v8.f2 = t_150;
S_vec3 t_151 = v8.f3;
S_vec3 t_152 = f_shader_new_vec3_float_float_float((0.7f), (0.76f), (0.95f));
S_vec3 t_153 = f__mix_scene_lights(t_151, t_152, ((0.8f) * v17));
v8.f3 = t_153;
S_vec3 t_154 = v8.f4;
S_vec3 t_155 = f_shader_new_vec3_float_float_float((0.45f), (0.45f), (0.5f));
S_vec3 t_156 = f__mix_scene_lights(t_154, t_155, ((0.5f) * v17));
v8.f4 = t_156;
}
}
int64_t t_157 = (int64_t)0;
if (__builtin_expect((uint64_t)t_157 >= (uint64_t)v2->len, 0)) tn_panic(1, 95445582446, t_157, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_157] = v8;
int64_t t_158 = (int64_t)0;
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)v1->len, 0)) tn_panic(1, 95445582447, t_158, v1->len);
((S_scene_lights2_SkyNow *)v1->p)[t_158] = v6;
}
static inline S_scene_lights2_SkyMood f_mood_scene_lights_n(S_scene_lights2_SkyRules v0, S_scene_lights2_SkyNow v1, S_scene_lights2_SkyPreview v2, double v3, double v4, float v5) {
uint8_t v6;
uint8_t v7;
float v8;
float v9;
float v10;
S_vec3 v11;
uint8_t v12;
int32_t t_1 = v2.f0;
v6 = (t_1 != 0);
int32_t t_2 = v0.f2;
uint8_t t_3 = (t_2 != 0);
if (!t_3) {
t_3 = v6;
}
v7 = t_3;
float t_4;
uint8_t t_5 = v6;
switch (t_5) {
case INT64_C(1):
{
float t_6 = v2.f2;
t_4 = t_6;
break;
}
default: {
float t_7 = v0.f11;
t_4 = t_7;
break;
}
}
v8 = t_4;
float t_8;
uint8_t t_9 = v6;
switch (t_9) {
case INT64_C(1):
{
float t_10 = v2.f3;
t_8 = t_10;
break;
}
default: {
float t_11 = v0.f16;
t_8 = t_11;
break;
}
}
v9 = t_8;
double t_12;
uint8_t t_13 = v6;
if (t_13) {
t_13 = (v3 == (0.0));
}
uint8_t t_14 = t_13;
switch (t_14) {
case INT64_C(1):
{
t_12 = v4;
break;
}
default: {
t_12 = v3;
break;
}
}
v10 = ((float)t_12);
S_vec3 t_15 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_vec3 t_16 = f_shader_new_vec3_float_float_float((1.0f), (0.84f), (0.7f));
float t_17 = v1.f1;
S_vec3 t_18 = f__mix_scene_lights(t_15, t_16, t_17);
S_vec3 t_19 = f_shader_new_vec3_float_float_float((0.3f), (0.34f), (0.52f));
float t_20 = v1.f0;
S_vec3 t_21 = f__mix_scene_lights(t_18, t_19, (t_20 * (0.9f)));
v11 = t_21;
uint8_t t_22 = v7;
if (!t_22) {
t_22 = (v5 >= (0.0f));
}
v12 = t_22;
S_vec3 t_23;
float t_24 = v1.f3;
uint8_t t_25 = ((uint8_t)tn_lt_f32((0.0f), t_24));
switch (t_25) {
case INT64_C(1):
{
S_vec3 t_26 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.05f));
float t_27 = v1.f3;
S_vec3 t_28 = f__mix_scene_lights(v11, t_26, t_27);
t_23 = t_28;
break;
}
default: {
t_23 = v11;
break;
}
}
float t_29 = v1.f0;
float t_30 = v1.f1;
float t_31;
uint8_t t_32 = v7;
switch (t_32) {
case INT64_C(1):
{
float t_33 = tn_max_f32(v8, (v9 * (0.85f)));
t_31 = t_33;
break;
}
default: {
t_31 = (0.0f);
break;
}
}
float t_34 = v0.f12;
float t_35 = tn_min_f32((t_34 + (v9 * (0.3f))), (0.9f));
float t_36 = v0.f13;
float t_37 = v0.f14;
float t_38 = v0.f15;
float t_39;
uint8_t t_40 = v12;
switch (t_40) {
case INT64_C(1):
{
float t_41 = v1.f0;
float t_42 = v1.f1;
float t_43 = tn_max_f32(t_41, t_42);
t_39 = ((0.55f) + ((0.45f) * t_43));
break;
}
default: {
t_39 = (1.0f);
break;
}
}
float t_44;
uint8_t t_45 = v12;
switch (t_45) {
case INT64_C(1):
{
float t_46 = v1.f0;
float t_47 = v1.f1;
float t_48 = tn_max_f32(t_46, (t_47 * (0.7f)));
t_44 = ((0.15f) + ((0.85f) * t_48));
break;
}
default: {
t_44 = (0.35f);
break;
}
}
S_scene_lights2_SkyMood t_49 = (S_scene_lights2_SkyMood){ .f0 = t_23, .f1 = ((t_29 * (1.5f)) + (t_30 * (0.4f))), .f2 = t_31, .f3 = t_35, .f4 = t_36, .f5 = ((- t_37) * v10), .f6 = ((- t_38) * v10), .f7 = t_39, .f8 = t_44 };
return t_49;
}
static inline float f__hash_scene_lights(float v0) {
float t_1 = f__part_scene_lights(((f_sinf((v0 * (12.9898f)))) * (43758.547f)));
return t_1;
}
static inline float f_level_scene_lights_n(S_scene_lights2_Glow v0, float v1, float v2, float v3, uint8_t v4, float v5) {
float v6;
float v7;
float v8;
float v9;
float v10;
v6 = (1.0f);
int32_t t_1 = v0.f17;
if ((t_1 != 0)) {
float t_2 = v0.f18;
v7 = ((v1 * t_2) + (v2 * (0.159f)));
int32_t t_3 = v0.f17;
if ((t_3 == 1)) {
v8 = (f_sinf((v7 * (6.2831855f))));
v6 = ((0.55f) + ((0.45f) * v8));
} else {
int32_t t_4 = v0.f17;
if ((t_4 == 2)) {
float t_5;
float t_6 = f__part_scene_lights(v7);
uint8_t t_7 = (t_6 < (0.12f));
switch (t_7) {
case INT64_C(1):
{
t_5 = (1.0f);
break;
}
default: {
t_5 = (0.0f);
break;
}
}
v6 = t_5;
} else {
int32_t t_8 = v0.f7;
if ((t_8 == 0)) {
v9 = (f_sinf((v7 * (6.2831855f))));
v10 = ((0.5f) + ((0.5f) * v9));
v6 = (((v10 * v10) * v10) * v10);
}
}
}
}
int32_t t_9 = v0.f20;
if ((t_9 != 0)) {
float t_10 = f__smooth_scene_lights((0.15f), (0.5f), v5);
v6 = (v6 * t_10);
}
int32_t t_11 = v0.f19;
if ((t_11 != 0)) {
if ((!v4)) {
float t_12;
float t_13 = floorf((v1 * (7.0f)));
float t_14 = f__hash_scene_lights((t_13 + v2));
uint8_t t_15 = (t_14 > (0.75f));
switch (t_15) {
case INT64_C(1):
{
t_12 = (0.7f);
break;
}
default: {
t_12 = (0.2f);
break;
}
}
v6 = (v6 * t_12);
}
uint8_t t_16 = (v3 < (0.4f));
if (t_16) {
float t_17 = floorf((v1 * (11.0f)));
float t_18 = f__hash_scene_lights((t_17 + (v2 * (3.1f))));
t_16 = ((uint8_t)tn_lt_f32(t_18, (((0.4f) - v3) * (1.8f))));
}
if (t_16) {
v6 = (v6 * (0.1f));
}
}
return v6;
}
static inline S_scene_lights2_Lamp f_lamp_scene_lights_n(S_scene_lights2_Glow v0, S_vec3 v1, float v2, float v3, float v4, float v5) {
float v6;
float v7;
float v8;
float v9;
float v10;
S_vec3 v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
float v18;
v6 = (f_cos2f(v2));
v7 = (f_sin2f(v2));
float t_1 = v0.f2;
v8 = t_1;
float t_2 = v0.f4;
if (((uint8_t)tn_lt_f32((0.0f), t_2))) {
v9 = (f_sinf(((v4 * (9.0f)) + v5)));
v10 = (f_sinf(((v4 * (23.0f)) + (v5 * (1.9f)))));
float t_3 = v0.f4;
v8 = (v8 * ((1.0f) + (t_3 * (((0.6f) * v9) + ((0.4f) * v10)))));
}
S_vec3 t_4 = f_shader_new_vec3_float_float_float((0.0f), (-1.0f), (0.0f));
v11 = t_4;
v12 = (-2.0f);
v13 = (-2.0f);
int32_t t_5 = v0.f7;
if ((t_5 != 0)) {
v14 = (0.0f);
int32_t t_6 = v0.f17;
if ((t_6 == 3)) {
float t_7 = v0.f18;
float t_8 = f_fmodf_scene_lights((((v4 * t_7) * (360.0f)) + (v5 * (57.3f))), (360.0f));
v14 = t_8;
} else {
float t_9 = v0.f12;
if (((uint8_t)tn_lt_f32((0.0f), t_9))) {
float t_10 = v0.f12;
float t_11 = v0.f13;
float t_12 = v0.f12;
v14 = (t_10 * (f_sinf((((v4 * t_11) / t_12) + v5))));
}
}
float t_13 = v0.f11;
v15 = (v2 + ((t_13 + v14) * (0.017453292f)));
float t_14 = v0.f10;
v16 = (t_14 * (0.017453292f));
v17 = (f_cos2f(v16));
S_vec3 t_15 = f_shader_new_vec3_float_float_float(((f_cos2f(v15)) * v17), (- (f_sin2f(v16))), ((f_sin2f(v15)) * v17));
S_vec3 t_16 = f__unit_scene_lights(t_15);
v11 = t_16;
float t_17 = v0.f8;
v18 = ((t_17 * (0.5f)) * (0.017453292f));
v12 = (f_cosf(v18));
float t_18 = v0.f9;
float t_19 = f__within_scene_lights(t_18, (0.02f), (1.0f));
v13 = (f_cosf((v18 * ((1.0f) - t_19))));
}
float t_20 = v1.f0;
float t_21 = v0.f15;
float t_22 = v0.f16;
float t_23 = v1.f1;
float t_24 = v0.f3;
float t_25 = v1.f2;
float t_26 = v0.f15;
float t_27 = v0.f16;
S_vec3 t_28 = f_shader_new_vec3_float_float_float((t_20 + (((v6 * t_21) - (v7 * t_22)) * v3)), (t_23 + (t_24 * v3)), (t_25 + (((v7 * t_26) + (v6 * t_27)) * v3)));
float t_29 = v0.f1;
S_vec3 t_30 = v0.f0;
float t_31 = v0.f5;
float t_32 = tn_max_f32(t_31, (0.0f));
float t_33 = v1.f1;
float t_34 = v0.f2;
S_scene_lights2_Lamp t_35 = (S_scene_lights2_Lamp){ .f0 = t_28, .f1 = (t_29 * v3), .f2 = t_30, .f3 = v8, .f4 = (0.0f), .f5 = (t_32 * v3), .f6 = (1.0f), .f7 = v11, .f8 = v12, .f9 = v13, .f10 = t_33, .f11 = (0.0f), .f12 = 0, .f13 = t_34 };
return t_35;
}
static void f_lamps_scene_lights_n(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, float v4, S_scene_lights2_SkyMood v5, uint8_t v6) {
int32_t v7;
S_scene_lights2_LampPlace v8;
S_scene_lights2_Glow v9;
float v10;
S_scene_lights2_Lamp v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = v1->p;
int64_t l_4 = v0->len; void *d_4 = v0->p;
int64_t l_5 = v2->len; void *d_5 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_5), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_2; v7++) { 
S_scene_lights2_LampPlace t_6 = ((S_scene_lights2_LampPlace *)d_3)[(int64_t)v7];
v8 = t_6;
int32_t t_7 = v8.f6;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 95445582533, t_8, l_4);
S_scene_lights2_Glow t_9 = ((S_scene_lights2_Glow *)d_4)[t_8];
v9 = t_9;
float t_10 = v8.f3;
float t_11 = v8.f4;
float t_12 = v8.f5;
int32_t t_13 = v8.f7;
float t_14 = f_level_scene_lights_n(v9, v3, (t_10 + t_11), t_12, (t_13 != 0), v4);
v10 = t_14;
if ((v10 <= (0.01f))) {
int64_t t_15 = (int64_t)v7;
S_vec3 t_16 = v8.f0;
S_vec3 t_17 = v9.f0;
S_vec3 t_18 = v8.f0;
S_scene_lights2_Lamp t_19 = (S_scene_lights2_Lamp){ .f0 = t_16, .f1 = (0.0f), .f2 = t_17, .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = (0.0f), .f7 = t_18, .f8 = (0.0f), .f9 = (0.0f), .f10 = (0.0f), .f11 = (0.0f), .f12 = 0, .f13 = (0.0f) };
((S_scene_lights2_Lamp *)d_5)[t_15] = t_19;
continue;
}
S_vec3 t_20 = v8.f0;
float t_21 = v8.f1;
float t_22 = v8.f2;
float t_23 = v8.f3;
S_scene_lights2_Lamp t_24 = f_lamp_scene_lights_n(v9, t_20, t_21, t_22, v3, t_23);
v11 = t_24;
float t_25 = v11.f3;
v11.f3 = (t_25 * v10);
float t_26 = v11.f5;
float t_27 = sqrtf(v10);
v11.f5 = (t_26 * t_27);
float t_28;
uint8_t t_29 = v6;
switch (t_29) {
case INT64_C(1):
{
float t_30 = v5.f8;
t_28 = t_30;
break;
}
default: {
float t_31 = v5.f8;
float t_32 = v11.f3;
float t_33 = v9.f2;
float t_34 = tn_max_f32(t_33, (0.01f));
float t_35 = tn_min_f32((t_32 / t_34), (1.3f));
t_28 = (t_31 * t_35);
break;
}
}
v11.f6 = t_28;
float t_36;
int32_t t_37 = v9.f7;
uint8_t t_38 = (t_37 != 0);
switch (t_38) {
case INT64_C(1):
{
float t_39 = v9.f14;
float t_40 = v5.f8;
t_36 = ((t_39 * t_40) * v10);
break;
}
default: {
t_36 = (0.0f);
break;
}
}
v11.f11 = t_36;
float t_41;
int32_t t_42 = v8.f9;
uint8_t t_43 = (t_42 != 0);
switch (t_43) {
case INT64_C(1):
{
t_41 = (0.0f);
break;
}
default: {
float t_44 = v11.f3;
float t_45 = v5.f7;
t_41 = (t_44 * t_45);
break;
}
}
v11.f3 = t_41;
if (v6) {
v11.f4 = (0.3f);
}
int32_t t_46 = v8.f8;
v11.f12 = t_46;
int64_t t_47 = (int64_t)v7;
((S_scene_lights2_Lamp *)d_5)[t_47] = v11;
}
} else {
for (v7 = 0; v7 < t_2; v7++) { 
int64_t t_48 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_3, 0)) tn_panic(1, 95445582532, t_48, l_3);
S_scene_lights2_LampPlace t_49 = ((S_scene_lights2_LampPlace *)d_3)[t_48];
v8 = t_49;
int32_t t_50 = v8.f6;
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_4, 0)) tn_panic(1, 95445582533, t_51, l_4);
S_scene_lights2_Glow t_52 = ((S_scene_lights2_Glow *)d_4)[t_51];
v9 = t_52;
float t_53 = v8.f3;
float t_54 = v8.f4;
float t_55 = v8.f5;
int32_t t_56 = v8.f7;
float t_57 = f_level_scene_lights_n(v9, v3, (t_53 + t_54), t_55, (t_56 != 0), v4);
v10 = t_57;
if ((v10 <= (0.01f))) {
int64_t t_58 = (int64_t)v7;
S_vec3 t_59 = v8.f0;
S_vec3 t_60 = v9.f0;
S_vec3 t_61 = v8.f0;
S_scene_lights2_Lamp t_62 = (S_scene_lights2_Lamp){ .f0 = t_59, .f1 = (0.0f), .f2 = t_60, .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.0f), .f6 = (0.0f), .f7 = t_61, .f8 = (0.0f), .f9 = (0.0f), .f10 = (0.0f), .f11 = (0.0f), .f12 = 0, .f13 = (0.0f) };
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_5, 0)) tn_panic(1, 95445582536, t_58, l_5);
((S_scene_lights2_Lamp *)d_5)[t_58] = t_62;
continue;
}
S_vec3 t_63 = v8.f0;
float t_64 = v8.f1;
float t_65 = v8.f2;
float t_66 = v8.f3;
S_scene_lights2_Lamp t_67 = f_lamp_scene_lights_n(v9, t_63, t_64, t_65, v3, t_66);
v11 = t_67;
float t_68 = v11.f3;
v11.f3 = (t_68 * v10);
float t_69 = v11.f5;
float t_70 = sqrtf(v10);
v11.f5 = (t_69 * t_70);
float t_71;
uint8_t t_72 = v6;
switch (t_72) {
case INT64_C(1):
{
float t_73 = v5.f8;
t_71 = t_73;
break;
}
default: {
float t_74 = v5.f8;
float t_75 = v11.f3;
float t_76 = v9.f2;
float t_77 = tn_max_f32(t_76, (0.01f));
float t_78 = tn_min_f32((t_75 / t_77), (1.3f));
t_71 = (t_74 * t_78);
break;
}
}
v11.f6 = t_71;
float t_79;
int32_t t_80 = v9.f7;
uint8_t t_81 = (t_80 != 0);
switch (t_81) {
case INT64_C(1):
{
float t_82 = v9.f14;
float t_83 = v5.f8;
t_79 = ((t_82 * t_83) * v10);
break;
}
default: {
t_79 = (0.0f);
break;
}
}
v11.f11 = t_79;
float t_84;
int32_t t_85 = v8.f9;
uint8_t t_86 = (t_85 != 0);
switch (t_86) {
case INT64_C(1):
{
t_84 = (0.0f);
break;
}
default: {
float t_87 = v11.f3;
float t_88 = v5.f7;
t_84 = (t_87 * t_88);
break;
}
}
v11.f3 = t_84;
if (v6) {
v11.f4 = (0.3f);
}
int32_t t_89 = v8.f8;
v11.f12 = t_89;
int64_t t_90 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_5, 0)) tn_panic(1, 95445582550, t_90, l_5);
((S_scene_lights2_Lamp *)d_5)[t_90] = v11;
}

}

}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline uint8_t f_is_object_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1 = f_kind_of_game_rows(v0, v1);
return (t_1 == 5);
}
static inline uint8_t f_is_text_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1 = f_kind_of_game_rows(v0, v1);
return (t_1 == 3);
}
static inline uint8_t f_is_number_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1 = f_kind_of_game_rows(v0, v1);
return (t_1 == 2);
}
static inline int64_t f__mark_view_fields(int32_t v0, int32_t v1) {
return ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << ((((int32_t)(((((int64_t)v0) * INT64_C(5)) + ((int64_t)v1)))) & 63) & 63)));
}
static S_view_fields_Block * f_open_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t v2;
int64_t v3;
int32_t v4;
int32_t v5;
S_game_data_TextSpot v6;
S_game_data_TextSpot v7;
int32_t t_1;
uint8_t t_2 = f_is_object_view_fields(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12566134812, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f3;
t_1 = t_7;
break;
}
default: {
t_1 = 0;
break;
}
}
v2 = t_1;
v3 = INT64_C(0);
int32_t t_8 = v1.f0;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 12566134814, 0, 0);
v4 = t_9;
int32_t t_10 = v2;
{
for (v5 = 0; v5 < t_10; v5++) { 
tn_arr * t_11 = v0->f2;
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 12566134816, t_12, t_11->len);
S_game_data_TextSpot t_13 = ((S_game_data_TextSpot *)t_11->p)[t_12];
v6 = t_13;
int64_t t_14;
int32_t t_15 = v6.f3;
uint8_t t_16 = (t_15 > 0);
if (!t_16) {
int32_t t_17 = v6.f2;
int32_t t_18 = v6.f1;
t_16 = (t_17 == t_18);
}
uint8_t t_19 = t_16;
switch (t_19) {
case INT64_C(1):
{
t_14 = INT64_C(-1);
break;
}
default: {
tn_arr * t_20 = v0->f0;
int32_t t_21 = v6.f1;
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_20->len, 0)) tn_panic(1, 12566134817, t_22, t_20->len);
int32_t t_23 = ((tn_u8 *)t_20->p)[t_22];
int32_t t_24 = v6.f2;
int32_t t_25 = v6.f1;
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(t_24, t_25, &t_26), 0)) tn_panic(217, 12566134817, 0, 0);
int64_t t_27 = f__mark_view_fields(t_23, t_26);
t_14 = t_27;
break;
}
}
v3 = (v3 | t_14);
tn_arr * t_28 = v0->f2;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_29), 0)) tn_panic(217, 12566134818, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 12566134818, t_30, t_28->len);
S_game_data_TextSpot t_31 = ((S_game_data_TextSpot *)t_28->p)[t_30];
v7 = t_31;
int32_t t_32;
int32_t t_33 = v7.f0;
uint8_t t_34 = (t_33 < 4);
switch (t_34) {
case INT64_C(1):
{
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_35), 0)) tn_panic(217, 12566134819, 0, 0);
t_32 = t_35;
break;
}
default: {
int32_t t_36;
int32_t t_37 = v7.f2;
uint8_t t_38 = (t_37 > v4);
switch (t_38) {
case INT64_C(1):
{
int32_t t_39 = v7.f2;
t_36 = t_39;
break;
}
default: {
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_40), 0)) tn_panic(217, 12566134819, 0, 0);
int32_t t_41 = f_after_game_rows(v0, t_40);
t_36 = t_41;
break;
}
}
t_32 = t_36;
break;
}
}
v4 = t_32;
}

}

int32_t t_42 = v1.f0;
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 1, &t_43), 0)) tn_panic(217, 12566134821, 0, 0);
S_view_fields_Block * t_44 = tn_alloc(sizeof(S_view_fields_Block));
t_44->f0 = v0;
t_44->f1 = v1;
t_44->f2 = v2;
t_44->f5 = v3;
t_44->f3 = t_43;
t_44->f4 = 0;
t_44->f6 = (-1);
return t_44;
}
static inline uint8_t f__is_view_fields(S_game_rows_Doc * v0, int32_t v1, tn_str * v2) {
S_game_data_TextSpot v3;
int32_t v4;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12566134825, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v2->len;
v4 = t_4;
int32_t t_5 = v3.f2;
int32_t t_6 = v3.f1;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 12566134827, 0, 0);
uint8_t t_8 = (t_7 == v4);
if (t_8) {
uint8_t t_9 = (v4 == 0);
if (!t_9) {
int32_t t_10 = v3.f3;
t_9 = (t_10 > 0);
}
uint8_t t_11 = t_9;
if (!t_11) {
tn_arr * t_12 = v0->f0;
int32_t t_13 = v3.f1;
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 12566134827, t_14, t_12->len);
int32_t t_15 = ((tn_u8 *)t_12->p)[t_14];
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 12566134827, t_16, v2->len);
int32_t t_17 = (uint8_t)v2->d[t_16];
t_11 = (t_15 == t_17);
}
t_8 = t_11;
}
uint8_t t_18 = t_8;
if (t_18) {
uint8_t t_19 = f_says(v0, v1, v2);
t_18 = t_19;
}
return t_18;
}
static inline S_game_rows_At f_part_view_fields(S_view_fields_Block * v0, tn_str * v1) {
S_game_rows_Doc * v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_game_data_TextSpot v8;
int32_t t_1 = v1->len;
uint8_t t_2 = (t_1 > 0);
if (t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 12566134832, t_3, v1->len);
int32_t t_4 = (uint8_t)v1->d[t_3];
int32_t t_5 = v1->len;
int64_t t_6 = f__mark_view_fields(t_4, t_5);
int64_t t_7 = v0->f5;
t_2 = ((t_6 & t_7) == INT64_C(0));
}
if (t_2) {
return ((S_game_rows_At){ .f0 = (-1) });
}
int32_t t_8 = v0->f6;
uint8_t t_9 = (t_8 >= 0);
if (t_9) {
S_game_rows_Doc * t_10 = v0->f0;
int32_t t_11 = v0->f6;
uint8_t t_12 = f__is_view_fields(t_10, t_11, v1);
t_9 = t_12;
}
if (t_9) {
int32_t t_13 = v0->f6;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 12566134833, 0, 0);
return ((S_game_rows_At){ .f0 = t_14 });
}
S_game_rows_Doc * t_15 = v0->f0;
v2 = t_15;
tn_arr * t_16 = v2->f2;
v3 = t_16;
int32_t t_17 = v0->f3;
v4 = t_17;
int32_t t_18 = v0->f4;
v5 = t_18;
int32_t t_19 = v0->f2;
int32_t t_20 = t_19;
int64_t l_21 = v3->len; void *d_21 = v3->p;
{
for (v6 = 0; v6 < t_20; v6++) { 
int32_t t_22 = v0->f2;
if ((v5 >= t_22)) {
int32_t t_23 = v0->f1.f0;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 12566134840, 0, 0);
v4 = t_24;
v5 = 0;
}
v7 = v4;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_25), 0)) tn_panic(217, 12566134844, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_21, 0)) tn_panic(1, 12566134844, t_26, l_21);
S_game_data_TextSpot t_27 = ((S_game_data_TextSpot *)d_21)[t_26];
v8 = t_27;
int32_t t_28;
int32_t t_29 = v8.f0;
uint8_t t_30 = (t_29 < 4);
switch (t_30) {
case INT64_C(1):
{
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_31), 0)) tn_panic(217, 12566134845, 0, 0);
t_28 = t_31;
break;
}
default: {
int32_t t_32;
int32_t t_33 = v8.f2;
uint8_t t_34 = (t_33 > v4);
switch (t_34) {
case INT64_C(1):
{
int32_t t_35 = v8.f2;
t_32 = t_35;
break;
}
default: {
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_36), 0)) tn_panic(217, 12566134845, 0, 0);
int32_t t_37 = f_after_game_rows(v2, t_36);
t_32 = t_37;
break;
}
}
t_28 = t_32;
break;
}
}
v4 = t_28;
v5 = (v5 + 1);
uint8_t t_38 = f__is_view_fields(v2, v7, v1);
if (t_38) {
v0->f3 = v4;
v0->f4 = v5;
v0->f6 = v7;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_39), 0)) tn_panic(217, 12566134851, 0, 0);
return ((S_game_rows_At){ .f0 = t_39 });
}
}

}

return ((S_game_rows_At){ .f0 = (-1) });
}
static S_view_fields_Block * f_below_view_fields(S_view_fields_Block * v0, tn_str * v1) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_part_view_fields(v0, v1);
S_view_fields_Block * t_3 = f_open_view_fields(t_1, t_2);
return t_3;
}
static inline uint8_t f_has_view_fields(S_view_fields_Block * v0, tn_str * v1) {
S_game_rows_At t_1 = f_part_view_fields(v0, v1);
int32_t t_2 = t_1.f0;
return (t_2 >= 0);
}
static tn_str * f_word_view_fields(S_view_fields_Block * v0, tn_str * v1, tn_str * v2) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_part_view_fields(v0, v1);
tn_str * t_3 = f_word_game_rows(t_1, t_2, v2);
return t_3;
}
static inline uint8_t f_flag_view_fields(S_view_fields_Block * v0, tn_str * v1, uint8_t v2) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_part_view_fields(v0, v1);
uint8_t t_3 = f_flag_game_rows(t_1, t_2, v2);
return t_3;
}
static inline float f_exact_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, float v3) {
S_game_data_TextSpot v4;
S_real_Fix v5;
int32_t t_1 = f_kind_of_game_rows(v0, v1);
if ((t_1 != 2)) {
return v3;
}
if (v2) {
tn_arr * t_2 = v0->f2;
int32_t t_3 = v1.f0;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 12566134875, t_4, t_2->len);
S_game_data_TextSpot t_5 = ((S_game_data_TextSpot *)t_2->p)[t_4];
v4 = t_5;
tn_arr * t_6 = v0->f0;
int32_t t_7 = v4.f1;
int32_t t_8 = v4.f2;
E_51123c24 t_9 = f_read_real(((S_real_Fix){ .f0 = INT64_C(0) }), t_6, t_7, t_8);
E_51123c24 t_10 = t_9;
switch (t_10.tag) {
case INT64_C(0):
{
v5 = t_10.v0_0;
double t_11 = f_float_real(v5);
return ((float)t_11);
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
double t_12 = f_number_game_rows(v0, v1);
return ((float)t_12);
}
static tn_enum * f_list_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2) {
tn_enum * t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 4);
if (t_3) {
int32_t t_4 = f_size_of_game_rows(v0, v1);
t_3 = (t_4 >= v2);
}
uint8_t t_5 = t_3;
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = f_list_of_game_rows(v0, v1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_caa9cd69_55));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_9cbc26ad_55));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_55 *)t_7)->f0 = t_6;
#else
((V_9cbc26ad_55 *)t_7)->f0 = t_6;
#endif
t_1 = t_7;
break;
}
default: {
t_1 = ((tn_enum *)&tags[1]);
break;
}
}
return t_1;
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
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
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
static inline double f_float_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
return (((double)t_1) / (65536.0));
}
static E_51123c24 f_read_real(S_real_Fix v0, tn_arr * v1, int32_t v2, int32_t v3) {
S_real__Digits v4;
S_real__Digits v5;
int64_t v6;
S_real__Digits t_1;
E_6f35766f t_2 = f__digits_real(v1, v2, v3, 9);
E_6f35766f t_3 = t_2;
switch (t_3.tag) {
case INT64_C(0):
{
v4 = t_3.v0_0;
t_1 = v4;
break;
}
case INT64_C(1):
{
return ((E_51123c24){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
double t_4 = v5.f4;
if ((t_4 >= (140737488355327.0))) {
return ((E_51123c24){ .tag = 1 });
}
int64_t t_5 = v5.f1;
int64_t t_6 = v5.f2;
int64_t t_7 = v5.f3;
int64_t t_8 = INT64_C(2);
int64_t t_9 = v5.f3;
int64_t t_10 = ((t_6 * INT64_C(65536)) + (t_7 / t_8));
if (__builtin_expect(t_9 == 0, 0)) tn_panic(2, 124000403550, 0, 0);
if (__builtin_expect(t_9 == -1 && t_10 == INT64_MIN, 0)) tn_panic(3, 124000403550, 0, 0);
v6 = ((t_5 * INT64_C(65536)) + (t_10 / t_9));
int64_t t_11;
uint8_t t_12 = v5.f0;
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
t_11 = (- v6);
break;
}
default: {
t_11 = v6;
break;
}
}
return ((E_51123c24){ .tag = 0, .v0_0 = ((S_real_Fix){ .f0 = t_11 }) });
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
typedef struct Glow { vec3 colour; float radius; float intensity; float height; float flicker; float halo; int32_t while_building; int32_t spot; float angle; float softness; float pitch; float yaw; float sweep; float sweep_speed; float beam; float forward; float side; int32_t pattern; float rate; int32_t electric; int32_t night_only; } Glow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Glow) == 92);
FL_STATIC_ASSERT(FL_ALIGNOF(Glow) == 4);
FL_STATIC_ASSERT(offsetof(Glow, colour) == 0);
FL_STATIC_ASSERT(offsetof(Glow, radius) == 12);
FL_STATIC_ASSERT(offsetof(Glow, intensity) == 16);
FL_STATIC_ASSERT(offsetof(Glow, height) == 20);
FL_STATIC_ASSERT(offsetof(Glow, flicker) == 24);
FL_STATIC_ASSERT(offsetof(Glow, halo) == 28);
FL_STATIC_ASSERT(offsetof(Glow, while_building) == 32);
FL_STATIC_ASSERT(offsetof(Glow, spot) == 36);
FL_STATIC_ASSERT(offsetof(Glow, angle) == 40);
FL_STATIC_ASSERT(offsetof(Glow, softness) == 44);
FL_STATIC_ASSERT(offsetof(Glow, pitch) == 48);
FL_STATIC_ASSERT(offsetof(Glow, yaw) == 52);
FL_STATIC_ASSERT(offsetof(Glow, sweep) == 56);
FL_STATIC_ASSERT(offsetof(Glow, sweep_speed) == 60);
FL_STATIC_ASSERT(offsetof(Glow, beam) == 64);
FL_STATIC_ASSERT(offsetof(Glow, forward) == 68);
FL_STATIC_ASSERT(offsetof(Glow, side) == 72);
FL_STATIC_ASSERT(offsetof(Glow, pattern) == 76);
FL_STATIC_ASSERT(offsetof(Glow, rate) == 80);
FL_STATIC_ASSERT(offsetof(Glow, electric) == 84);
FL_STATIC_ASSERT(offsetof(Glow, night_only) == 88);
typedef struct LitType { int32_t structure; int32_t box; int32_t ranged; int32_t splash; float size; int32_t abilities; } LitType; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LitType) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(LitType) == 4);
FL_STATIC_ASSERT(offsetof(LitType, structure) == 0);
FL_STATIC_ASSERT(offsetof(LitType, box) == 4);
FL_STATIC_ASSERT(offsetof(LitType, ranged) == 8);
FL_STATIC_ASSERT(offsetof(LitType, splash) == 12);
FL_STATIC_ASSERT(offsetof(LitType, size) == 16);
FL_STATIC_ASSERT(offsetof(LitType, abilities) == 20);
typedef struct AbilityEffect { int32_t kind; float radius; } AbilityEffect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AbilityEffect) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(AbilityEffect) == 4);
FL_STATIC_ASSERT(offsetof(AbilityEffect, kind) == 0);
FL_STATIC_ASSERT(offsetof(AbilityEffect, radius) == 4);
typedef struct Flash { int32_t on; vec3 colour; float radius; float intensity; float time; float halo; } Flash; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flash) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Flash) == 4);
FL_STATIC_ASSERT(offsetof(Flash, on) == 0);
FL_STATIC_ASSERT(offsetof(Flash, colour) == 4);
FL_STATIC_ASSERT(offsetof(Flash, radius) == 16);
FL_STATIC_ASSERT(offsetof(Flash, intensity) == 20);
FL_STATIC_ASSERT(offsetof(Flash, time) == 24);
FL_STATIC_ASSERT(offsetof(Flash, halo) == 28);
typedef struct TypeLights { int32_t first; int32_t count; float contact; int32_t contact_box; Flash attack; Flash projectile; Flash hit; Flash death; } TypeLights; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TypeLights) == 144);
FL_STATIC_ASSERT(FL_ALIGNOF(TypeLights) == 4);
FL_STATIC_ASSERT(offsetof(TypeLights, first) == 0);
FL_STATIC_ASSERT(offsetof(TypeLights, count) == 4);
FL_STATIC_ASSERT(offsetof(TypeLights, contact) == 8);
FL_STATIC_ASSERT(offsetof(TypeLights, contact_box) == 12);
FL_STATIC_ASSERT(offsetof(TypeLights, attack) == 16);
FL_STATIC_ASSERT(offsetof(TypeLights, projectile) == 48);
FL_STATIC_ASSERT(offsetof(TypeLights, hit) == 80);
FL_STATIC_ASSERT(offsetof(TypeLights, death) == 112);
typedef struct MapLamp { Glow glow; float x; float z; int32_t bake; int32_t source; } MapLamp; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapLamp) == 108);
FL_STATIC_ASSERT(FL_ALIGNOF(MapLamp) == 4);
FL_STATIC_ASSERT(offsetof(MapLamp, glow) == 0);
FL_STATIC_ASSERT(offsetof(MapLamp, x) == 92);
FL_STATIC_ASSERT(offsetof(MapLamp, z) == 96);
FL_STATIC_ASSERT(offsetof(MapLamp, bake) == 100);
FL_STATIC_ASSERT(offsetof(MapLamp, source) == 104);
typedef struct SkyLight { vec3 sun_dir; float sun_intensity; vec3 sun; vec3 sky; vec3 ground; vec3 fog; float fog_density; float shadow_softness; vec3 zenith; float zenith_height; vec3 glow; float glow_strength; float snow_coat; int32_t tonemap; int32_t srgb_models; int32_t dome; int32_t disc; } SkyLight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SkyLight) == 124);
FL_STATIC_ASSERT(FL_ALIGNOF(SkyLight) == 4);
FL_STATIC_ASSERT(offsetof(SkyLight, sun_dir) == 0);
FL_STATIC_ASSERT(offsetof(SkyLight, sun_intensity) == 12);
FL_STATIC_ASSERT(offsetof(SkyLight, sun) == 16);
FL_STATIC_ASSERT(offsetof(SkyLight, sky) == 28);
FL_STATIC_ASSERT(offsetof(SkyLight, ground) == 40);
FL_STATIC_ASSERT(offsetof(SkyLight, fog) == 52);
FL_STATIC_ASSERT(offsetof(SkyLight, fog_density) == 64);
FL_STATIC_ASSERT(offsetof(SkyLight, shadow_softness) == 68);
FL_STATIC_ASSERT(offsetof(SkyLight, zenith) == 72);
FL_STATIC_ASSERT(offsetof(SkyLight, zenith_height) == 84);
FL_STATIC_ASSERT(offsetof(SkyLight, glow) == 88);
FL_STATIC_ASSERT(offsetof(SkyLight, glow_strength) == 100);
FL_STATIC_ASSERT(offsetof(SkyLight, snow_coat) == 104);
FL_STATIC_ASSERT(offsetof(SkyLight, tonemap) == 108);
FL_STATIC_ASSERT(offsetof(SkyLight, srgb_models) == 112);
FL_STATIC_ASSERT(offsetof(SkyLight, dome) == 116);
FL_STATIC_ASSERT(offsetof(SkyLight, disc) == 120);
typedef struct SkyPalette { vec3 sun; vec3 sky; vec3 ground; vec3 fog; float sun_k; } SkyPalette; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SkyPalette) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(SkyPalette) == 4);
FL_STATIC_ASSERT(offsetof(SkyPalette, sun) == 0);
FL_STATIC_ASSERT(offsetof(SkyPalette, sky) == 12);
FL_STATIC_ASSERT(offsetof(SkyPalette, ground) == 24);
FL_STATIC_ASSERT(offsetof(SkyPalette, fog) == 36);
FL_STATIC_ASSERT(offsetof(SkyPalette, sun_k) == 48);
typedef struct SkyRules { SkyPalette day; SkyPalette night; int32_t cycle; int32_t water_reflections; int32_t combat_flashes; int32_t tonemap; int32_t srgb_models; float time; float day_length; float night_level; float forced_night; float clouds; float cloud_strength; float cloud_scale; float wind_x; float wind_z; float storm; int32_t sun_dir_set; vec3 sun_dir; float shadow_softness; float fog_density; int32_t dome; vec3 zenith; vec3 glow; float zenith_height; float glow_strength; int32_t disc; int32_t snow_fog_set; vec3 snow_fog; float snow_fog_amount; } SkyRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SkyRules) == 248);
FL_STATIC_ASSERT(FL_ALIGNOF(SkyRules) == 4);
FL_STATIC_ASSERT(offsetof(SkyRules, day) == 0);
FL_STATIC_ASSERT(offsetof(SkyRules, night) == 52);
FL_STATIC_ASSERT(offsetof(SkyRules, cycle) == 104);
FL_STATIC_ASSERT(offsetof(SkyRules, water_reflections) == 108);
FL_STATIC_ASSERT(offsetof(SkyRules, combat_flashes) == 112);
FL_STATIC_ASSERT(offsetof(SkyRules, tonemap) == 116);
FL_STATIC_ASSERT(offsetof(SkyRules, srgb_models) == 120);
FL_STATIC_ASSERT(offsetof(SkyRules, time) == 124);
FL_STATIC_ASSERT(offsetof(SkyRules, day_length) == 128);
FL_STATIC_ASSERT(offsetof(SkyRules, night_level) == 132);
FL_STATIC_ASSERT(offsetof(SkyRules, forced_night) == 136);
FL_STATIC_ASSERT(offsetof(SkyRules, clouds) == 140);
FL_STATIC_ASSERT(offsetof(SkyRules, cloud_strength) == 144);
FL_STATIC_ASSERT(offsetof(SkyRules, cloud_scale) == 148);
FL_STATIC_ASSERT(offsetof(SkyRules, wind_x) == 152);
FL_STATIC_ASSERT(offsetof(SkyRules, wind_z) == 156);
FL_STATIC_ASSERT(offsetof(SkyRules, storm) == 160);
FL_STATIC_ASSERT(offsetof(SkyRules, sun_dir_set) == 164);
FL_STATIC_ASSERT(offsetof(SkyRules, sun_dir) == 168);
FL_STATIC_ASSERT(offsetof(SkyRules, shadow_softness) == 180);
FL_STATIC_ASSERT(offsetof(SkyRules, fog_density) == 184);
FL_STATIC_ASSERT(offsetof(SkyRules, dome) == 188);
FL_STATIC_ASSERT(offsetof(SkyRules, zenith) == 192);
FL_STATIC_ASSERT(offsetof(SkyRules, glow) == 204);
FL_STATIC_ASSERT(offsetof(SkyRules, zenith_height) == 216);
FL_STATIC_ASSERT(offsetof(SkyRules, glow_strength) == 220);
FL_STATIC_ASSERT(offsetof(SkyRules, disc) == 224);
FL_STATIC_ASSERT(offsetof(SkyRules, snow_fog_set) == 228);
FL_STATIC_ASSERT(offsetof(SkyRules, snow_fog) == 232);
FL_STATIC_ASSERT(offsetof(SkyRules, snow_fog_amount) == 244);
typedef struct SkyNow { float night; float dusk; float time; float lightning; int32_t have_base; int32_t touched; } SkyNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SkyNow) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SkyNow) == 4);
FL_STATIC_ASSERT(offsetof(SkyNow, night) == 0);
FL_STATIC_ASSERT(offsetof(SkyNow, dusk) == 4);
FL_STATIC_ASSERT(offsetof(SkyNow, time) == 8);
FL_STATIC_ASSERT(offsetof(SkyNow, lightning) == 12);
FL_STATIC_ASSERT(offsetof(SkyNow, have_base) == 16);
FL_STATIC_ASSERT(offsetof(SkyNow, touched) == 20);
typedef struct SkyPreview { int32_t on; float time; float clouds; float storm; } SkyPreview; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SkyPreview) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SkyPreview) == 4);
FL_STATIC_ASSERT(offsetof(SkyPreview, on) == 0);
FL_STATIC_ASSERT(offsetof(SkyPreview, time) == 4);
FL_STATIC_ASSERT(offsetof(SkyPreview, clouds) == 8);
FL_STATIC_ASSERT(offsetof(SkyPreview, storm) == 12);
typedef struct SkyMood { vec3 tint; float night_glow; float cover; float cloud_strength; float cloud_scale; float drift_x; float drift_z; float lamps; float halos; } SkyMood; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SkyMood) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(SkyMood) == 4);
FL_STATIC_ASSERT(offsetof(SkyMood, tint) == 0);
FL_STATIC_ASSERT(offsetof(SkyMood, night_glow) == 12);
FL_STATIC_ASSERT(offsetof(SkyMood, cover) == 16);
FL_STATIC_ASSERT(offsetof(SkyMood, cloud_strength) == 20);
FL_STATIC_ASSERT(offsetof(SkyMood, cloud_scale) == 24);
FL_STATIC_ASSERT(offsetof(SkyMood, drift_x) == 28);
FL_STATIC_ASSERT(offsetof(SkyMood, drift_z) == 32);
FL_STATIC_ASSERT(offsetof(SkyMood, lamps) == 36);
FL_STATIC_ASSERT(offsetof(SkyMood, halos) == 40);
typedef struct LampPlace { vec3 ground; float yaw; float scale; float phase; float step; float health; int32_t glow; int32_t powered; int32_t key; int32_t dark; } LampPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LampPlace) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(LampPlace) == 4);
FL_STATIC_ASSERT(offsetof(LampPlace, ground) == 0);
FL_STATIC_ASSERT(offsetof(LampPlace, yaw) == 12);
FL_STATIC_ASSERT(offsetof(LampPlace, scale) == 16);
FL_STATIC_ASSERT(offsetof(LampPlace, phase) == 20);
FL_STATIC_ASSERT(offsetof(LampPlace, step) == 24);
FL_STATIC_ASSERT(offsetof(LampPlace, health) == 28);
FL_STATIC_ASSERT(offsetof(LampPlace, glow) == 32);
FL_STATIC_ASSERT(offsetof(LampPlace, powered) == 36);
FL_STATIC_ASSERT(offsetof(LampPlace, key) == 40);
FL_STATIC_ASSERT(offsetof(LampPlace, dark) == 44);
typedef struct Lamp { vec3 at; float radius; vec3 colour; float intensity; float priority; float halo; float halo_alpha; vec3 dir; float cos_outer; float cos_inner; float ground_y; float beam; int32_t key; float rank; } Lamp; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Lamp) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(Lamp) == 4);
FL_STATIC_ASSERT(offsetof(Lamp, at) == 0);
FL_STATIC_ASSERT(offsetof(Lamp, radius) == 12);
FL_STATIC_ASSERT(offsetof(Lamp, colour) == 16);
FL_STATIC_ASSERT(offsetof(Lamp, intensity) == 28);
FL_STATIC_ASSERT(offsetof(Lamp, priority) == 32);
FL_STATIC_ASSERT(offsetof(Lamp, halo) == 36);
FL_STATIC_ASSERT(offsetof(Lamp, halo_alpha) == 40);
FL_STATIC_ASSERT(offsetof(Lamp, dir) == 44);
FL_STATIC_ASSERT(offsetof(Lamp, cos_outer) == 56);
FL_STATIC_ASSERT(offsetof(Lamp, cos_inner) == 60);
FL_STATIC_ASSERT(offsetof(Lamp, ground_y) == 64);
FL_STATIC_ASSERT(offsetof(Lamp, beam) == 68);
FL_STATIC_ASSERT(offsetof(Lamp, key) == 72);
FL_STATIC_ASSERT(offsetof(Lamp, rank) == 76);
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
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TextSpot
#define FL_TYPE_fl_arr_TextSpot
typedef struct { TextSpot *ptr; int64_t len; } fl_arr_TextSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TextSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Glow
#define FL_TYPE_fl_arr_Glow
typedef struct { Glow *ptr; int64_t len; } fl_arr_Glow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Glow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LitType
#define FL_TYPE_fl_arr_LitType
typedef struct { LitType *ptr; int64_t len; } fl_arr_LitType;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LitType) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AbilityEffect
#define FL_TYPE_fl_arr_AbilityEffect
typedef struct { AbilityEffect *ptr; int64_t len; } fl_arr_AbilityEffect;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AbilityEffect) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TypeLights
#define FL_TYPE_fl_arr_TypeLights
typedef struct { TypeLights *ptr; int64_t len; } fl_arr_TypeLights;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TypeLights) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flash
#define FL_TYPE_fl_arr_Flash
typedef struct { Flash *ptr; int64_t len; } fl_arr_Flash;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flash) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MapLamp
#define FL_TYPE_fl_arr_MapLamp
typedef struct { MapLamp *ptr; int64_t len; } fl_arr_MapLamp;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MapLamp) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SkyLight
#define FL_TYPE_fl_arr_SkyLight
typedef struct { SkyLight *ptr; int64_t len; } fl_arr_SkyLight;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SkyLight) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SkyRules
#define FL_TYPE_fl_arr_SkyRules
typedef struct { SkyRules *ptr; int64_t len; } fl_arr_SkyRules;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SkyRules) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SkyNow
#define FL_TYPE_fl_arr_SkyNow
typedef struct { SkyNow *ptr; int64_t len; } fl_arr_SkyNow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SkyNow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SkyPreview
#define FL_TYPE_fl_arr_SkyPreview
typedef struct { SkyPreview *ptr; int64_t len; } fl_arr_SkyPreview;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SkyPreview) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SkyMood
#define FL_TYPE_fl_arr_SkyMood
typedef struct { SkyMood *ptr; int64_t len; } fl_arr_SkyMood;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SkyMood) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LampPlace
#define FL_TYPE_fl_arr_LampPlace
typedef struct { LampPlace *ptr; int64_t len; } fl_arr_LampPlace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LampPlace) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Lamp
#define FL_TYPE_fl_arr_Lamp
typedef struct { Lamp *ptr; int64_t len; } fl_arr_Lamp;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Lamp) == FL_ALIGNOF(int64_t));
#endif
fl_arr_Glow nemi_fdg_lights_types(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_arr_LitType facts, fl_arr_str names, fl_arr_int counts, fl_arr_AbilityEffect effects, fl_arr_TypeLights to, fl_arr_Flash flashes, bool fixed);
void nemi_fdg_lights_glow(fl_arr_u8 texts, fl_arr_TextSpot spots, bool fixed, fl_arr_Glow to);
fl_arr_MapLamp nemi_fdg_lights_of_map(fl_arr_u8 texts, fl_arr_TextSpot spots, int32_t most, bool fixed);
fl_str nemi_fdg_lights_rules(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_arr_SkyLight base, fl_arr_f32 said, bool fixed, fl_arr_SkyRules to);
void nemi_fdg_lights_sky(fl_arr_SkyRules r, fl_arr_SkyNow now, fl_arr_SkyLight light, fl_arr_SkyPreview preview, double seconds, float cycle);
void nemi_fdg_lights_mood(fl_arr_SkyRules r, fl_arr_SkyNow now, fl_arr_SkyPreview preview, double seconds, double time, float cycle, fl_arr_SkyMood to);
void nemi_fdg_lights_lamps(fl_arr_Glow glows, fl_arr_LampPlace places, fl_arr_Lamp to, float time, float night, fl_arr_SkyMood m, bool of_map);
void nemi_fdg_lights_lamp(fl_arr_Glow g, vec3 ground, float yaw, float scale, float time, float phase, fl_arr_Lamp to);
float nemi_fdg_lights_level(fl_arr_Glow g, float time, float phase, float health, bool powered, float night);
vec3 nemi_fdg_lights_sun(vec3 noon, float time);
float nemi_fdg_lights_lightning(double seconds, float storm);
static inline vec3 fl_out_vec3(S_vec3 v) { vec3 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
__attribute__((visibility("default"))) fl_arr_Glow nemi_fdg_lights_types(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_LitType fl_a2, fl_arr_str fl_a3, fl_arr_int fl_a4, fl_arr_AbilityEffect fl_a5, fl_arr_TypeLights fl_a6, fl_arr_Flash fl_a7, bool fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int room = tn_lib_room(7);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_scene_lights2_LitType));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_scene_lights2_AbilityEffect));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_scene_lights2_TypeLights));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_scene_lights2_Flash));
		tn_arr * x = f_types_scene_lights(q0, q1, q2, q3, q4, q5, q6, q7, q8);
		tn_lib_ok();
		fl_arr_Glow r = (fl_arr_Glow){ (Glow *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_Glow r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_lights_glow(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, bool fl_a2, fl_arr_Glow fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_scene_lights2_Glow));
		f_glow(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_MapLamp nemi_fdg_lights_of_map(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, int32_t fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_of_map(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_MapLamp r = (fl_arr_MapLamp){ (MapLamp *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_MapLamp r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_lights_rules(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_SkyLight fl_a2, fl_arr_f32 fl_a3, bool fl_a4, fl_arr_SkyRules fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_scene_lights2_SkyLight));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_scene_lights2_SkyRules));
		tn_str * x = f_rules_scene_lights(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) void nemi_fdg_lights_sky(fl_arr_SkyRules fl_a0, fl_arr_SkyNow fl_a1, fl_arr_SkyLight fl_a2, fl_arr_SkyPreview fl_a3, double fl_a4, float fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q4 = (double)(fl_a4);
		float q5 = (float)(fl_a5);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_scene_lights2_SkyRules));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_scene_lights2_SkyNow));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_scene_lights2_SkyLight));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_scene_lights2_SkyPreview));
		f_sky_scene_lights(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_lights_mood(fl_arr_SkyRules fl_a0, fl_arr_SkyNow fl_a1, fl_arr_SkyPreview fl_a2, double fl_a3, double fl_a4, float fl_a5, fl_arr_SkyMood fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q3 = (double)(fl_a3);
		double q4 = (double)(fl_a4);
		float q5 = (float)(fl_a5);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_scene_lights2_SkyRules));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_scene_lights2_SkyNow));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_scene_lights2_SkyPreview));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_scene_lights2_SkyMood));
		f_mood_scene_lights(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_lights_lamps(fl_arr_Glow fl_a0, fl_arr_LampPlace fl_a1, fl_arr_Lamp fl_a2, float fl_a3, float fl_a4, fl_arr_SkyMood fl_a5, bool fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_scene_lights2_Glow));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_scene_lights2_LampPlace));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_scene_lights2_Lamp));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_scene_lights2_SkyMood));
		f_lamps_scene_lights(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_lights_lamp(fl_arr_Glow fl_a0, vec3 fl_a1, float fl_a2, float fl_a3, float fl_a4, float fl_a5, fl_arr_Lamp fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec3 q1 = fl_in_vec3(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_scene_lights2_Glow));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_scene_lights2_Lamp));
		f_lamp_scene_lights(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) float nemi_fdg_lights_level(fl_arr_Glow fl_a0, float fl_a1, float fl_a2, float fl_a3, bool fl_a4, float fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		float q5 = (float)(fl_a5);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_scene_lights2_Glow));
		float x = f_level_scene_lights(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) vec3 nemi_fdg_lights_sun(vec3 fl_a0, float fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec3 q0 = fl_in_vec3(fl_a0);
		float q1 = (float)(fl_a1);
		S_vec3 x = f_sun(q0, q1);
		tn_lib_ok();
		vec3 r = fl_out_vec3(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	vec3 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_lights_lightning(double fl_a0, float fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		float q1 = (float)(fl_a1);
		float x = f_lightning_scene_lights(q0, q1);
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
