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
typedef struct S_real_Float S_real_Float;
typedef struct S_real__Digits S_real__Digits;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_city_CityTold S_city_CityTold;
typedef struct S_replica_host_ReplicaPeerCounts S_replica_host_ReplicaPeerCounts;
typedef struct S_replica_host_ReplicaMore S_replica_host_ReplicaMore;
typedef struct S_replica_layout_ReplicaValue S_replica_layout_ReplicaValue;
typedef struct S_replica_server_ReplicaThing S_replica_server_ReplicaThing;
typedef struct S_replica_server_ReplicaTrack S_replica_server_ReplicaTrack;
typedef struct S_replica_server_ReplicaSpot S_replica_server_ReplicaSpot;
typedef struct S_replica_server_ReplicaPick S_replica_server_ReplicaPick;
typedef struct S_replica_server_ReplicaRank S_replica_server_ReplicaRank;
typedef struct S_replica_server_ReplicaEvent S_replica_server_ReplicaEvent;
typedef struct S_sound_mixer_MixField S_sound_mixer_MixField;
typedef struct S_sound_space_SoundGrid S_sound_space_SoundGrid;
typedef struct S_trees_Spot S_trees_Spot;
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
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
typedef struct S_view_fields_Block S_view_fields_Block;
typedef struct S_vec3 S_vec3;
typedef struct S_0globals S_0globals;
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
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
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
struct S_city_CityTold { uint64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_city_CityTold) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f4) == 20, "layout");
_Static_assert(sizeof(struct S_city_CityTold) == 24, "layout");
#endif
struct S_replica_host_ReplicaPeerCounts { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; uint64_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_host_ReplicaPeerCounts) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f6) == 44, "layout");
_Static_assert(sizeof(struct S_replica_host_ReplicaPeerCounts) == 48, "layout");
#endif
struct S_replica_host_ReplicaMore { uint64_t f0; uint64_t f1; uint64_t f2; int32_t f3; int32_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_host_ReplicaMore) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f5) == 32, "layout");
_Static_assert(sizeof(struct S_replica_host_ReplicaMore) == 40, "layout");
#endif
struct S_replica_layout_ReplicaValue { int64_t f0; float f1; float f2; float f3; float f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_layout_ReplicaValue) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f6) == 28, "layout");
_Static_assert(sizeof(struct S_replica_layout_ReplicaValue) == 32, "layout");
#endif
struct S_replica_server_ReplicaThing { uint64_t f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f10; uint8_t f11; uint8_t f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaThing) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f10) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f11) == 45, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f12) == 46, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaThing) == 48, "layout");
#endif
struct S_replica_server_ReplicaTrack { uint64_t f0; uint64_t f1; float f2; float f3; int32_t f4; int32_t f5; uint32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; uint8_t f14; uint8_t f15; uint8_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaTrack) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f11) == 49, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f12) == 50, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f13) == 51, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f14) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f15) == 53, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f16) == 54, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaTrack) == 56, "layout");
#endif
struct S_replica_server_ReplicaSpot { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaSpot) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f7) == 28, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaSpot) == 32, "layout");
#endif
struct S_replica_server_ReplicaPick { uint64_t f0; uint64_t f1; uint64_t f2; float f3; int32_t f4; int32_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaPick) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f6) == 36, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaPick) == 40, "layout");
#endif
struct S_replica_server_ReplicaRank { float f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaRank) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaRank, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaRank, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaRank, f2) == 8, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaRank) == 12, "layout");
#endif
struct S_replica_server_ReplicaEvent { uint64_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaEvent) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaEvent, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaEvent, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaEvent, f2) == 12, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaEvent) == 16, "layout");
#endif
struct S_sound_space_SoundGrid { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sound_space_SoundGrid) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f6) == 24, "layout");
_Static_assert(sizeof(struct S_sound_space_SoundGrid) == 28, "layout");
#endif
struct S_sound_mixer_MixField { int64_t f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; float f5; float f6; int32_t f7; S_sound_space_SoundGrid f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sound_mixer_MixField) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f8) == 52, "layout");
_Static_assert(sizeof(struct S_sound_mixer_MixField) == 80, "layout");
#endif
struct S_trees_Spot { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_trees_Spot) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f2) == 16, "layout");
_Static_assert(sizeof(struct S_trees_Spot) == 24, "layout");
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
struct S_number_prefix_Parsed { double f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_number_prefix_Parsed) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f0) == 8, "layout");
_Static_assert(sizeof(struct S_number_prefix_Parsed) == 16, "layout");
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
struct S_0globals { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; S_city_CityTold f52; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_mixer_MixField f102; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; double f156; double f157; double f158; double f159; double f160; tn_str * f162; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; double f171; tn_arr * f172; tn_arr * f173; tn_arr * f174; int64_t f175; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; tn_arr * f187; S_trees_Spot f188; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; S_real_Float f201; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; S_sound_space_SoundGrid f101; int32_t f140; int32_t f153; int32_t f154; int32_t f155; int32_t f161; int32_t f163; int32_t f185; int32_t f186; int32_t f254; float f279; };
_Static_assert((sizeof(struct S_0globals) + 7) / 8 == 327, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f20) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f21) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f22) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f23) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f24) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f25) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f26) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f27) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f28) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f29) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f30) == 240, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f31) == 248, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f32) == 256, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f33) == 264, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f34) == 272, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f35) == 280, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f36) == 288, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f37) == 296, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f38) == 304, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f39) == 312, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f40) == 320, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f41) == 328, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f42) == 336, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f43) == 344, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f44) == 352, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f45) == 360, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f46) == 368, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f47) == 376, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f48) == 384, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f49) == 392, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f50) == 400, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f51) == 408, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f52) == 416, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f53) == 440, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f54) == 448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f55) == 456, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f56) == 464, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f57) == 472, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f58) == 480, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f59) == 488, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f60) == 496, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f61) == 504, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f62) == 512, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f63) == 520, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f64) == 528, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f65) == 536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f66) == 544, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f67) == 552, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f68) == 560, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f69) == 568, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f70) == 576, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f71) == 584, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f72) == 592, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f73) == 600, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f74) == 608, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f75) == 616, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f76) == 624, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f77) == 632, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f78) == 640, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f79) == 648, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f80) == 656, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f81) == 664, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f82) == 672, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f83) == 680, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f84) == 688, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f85) == 696, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f86) == 704, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f87) == 712, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f88) == 720, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f89) == 752, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f90) == 800, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f91) == 840, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f92) == 896, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f94) == 944, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f96) == 984, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f97) == 1000, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f98) == 1032, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f99) == 1040, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f100) == 1048, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f102) == 1056, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f103) == 1136, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f104) == 1144, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f105) == 1152, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f106) == 1160, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f107) == 1168, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f108) == 1176, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f109) == 1184, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f110) == 1192, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f111) == 1200, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f112) == 1208, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f113) == 1216, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f114) == 1224, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f115) == 1232, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f116) == 1240, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f117) == 1248, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f118) == 1256, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f119) == 1264, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f120) == 1272, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f121) == 1280, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f122) == 1288, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f123) == 1296, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f124) == 1304, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f125) == 1312, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f126) == 1320, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f127) == 1328, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f128) == 1336, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f129) == 1344, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f130) == 1352, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f131) == 1360, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f132) == 1368, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f133) == 1376, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f134) == 1384, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f135) == 1392, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f136) == 1400, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f137) == 1408, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f138) == 1416, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f139) == 1424, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f141) == 1432, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f142) == 1440, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f143) == 1448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f144) == 1456, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f145) == 1464, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f146) == 1472, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f147) == 1480, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f148) == 1488, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f149) == 1496, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f150) == 1504, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f151) == 1512, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f152) == 1520, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f156) == 1528, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f157) == 1536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f158) == 1544, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f159) == 1552, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f160) == 1560, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f162) == 1568, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f164) == 1576, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f165) == 1584, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f166) == 1592, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f167) == 1600, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f168) == 1608, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f169) == 1616, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f170) == 1624, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f171) == 1632, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f172) == 1640, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f173) == 1648, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f174) == 1656, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f175) == 1664, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f176) == 1672, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f177) == 1680, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f178) == 1688, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f179) == 1696, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f180) == 1704, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f181) == 1712, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f182) == 1720, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f183) == 1728, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f184) == 1736, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f187) == 1744, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f188) == 1752, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f189) == 1776, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f190) == 1784, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f191) == 1792, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f192) == 1800, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f193) == 1808, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f194) == 1816, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f195) == 1824, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f196) == 1832, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f197) == 1840, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f198) == 1848, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f199) == 1856, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f200) == 1864, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f201) == 1872, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f202) == 1880, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f203) == 1888, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f204) == 1896, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f205) == 1904, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f206) == 1912, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f207) == 1920, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f208) == 1928, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f209) == 1936, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f210) == 1944, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f211) == 1952, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f212) == 1960, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f213) == 1968, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f214) == 1976, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f215) == 1984, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f216) == 1992, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f217) == 2000, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f218) == 2008, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f219) == 2016, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f220) == 2024, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f221) == 2032, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f222) == 2040, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f223) == 2048, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f224) == 2056, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f225) == 2064, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f226) == 2072, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f227) == 2080, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f228) == 2088, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f229) == 2096, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f230) == 2104, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f231) == 2112, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f232) == 2120, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f233) == 2128, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f234) == 2136, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f235) == 2144, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f236) == 2152, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f237) == 2160, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f238) == 2168, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f239) == 2176, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f240) == 2184, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f241) == 2192, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f242) == 2200, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f243) == 2208, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f244) == 2216, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f245) == 2224, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f246) == 2232, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f247) == 2240, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f248) == 2248, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f249) == 2256, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f250) == 2264, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f251) == 2272, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f252) == 2280, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f253) == 2288, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f255) == 2296, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f256) == 2312, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f257) == 2328, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f258) == 2336, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f259) == 2344, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f260) == 2352, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f261) == 2360, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f262) == 2368, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f263) == 2376, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f264) == 2384, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f265) == 2392, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f266) == 2400, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f267) == 2408, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f268) == 2416, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f269) == 2424, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f270) == 2432, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f271) == 2440, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f272) == 2448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f273) == 2456, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f274) == 2464, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f275) == 2472, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f276) == 2480, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f277) == 2488, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f278) == 2496, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f93) == 2504, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f95) == 2536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f101) == 2548, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f140) == 2576, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f153) == 2580, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f154) == 2584, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f155) == 2588, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f161) == 2592, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f163) == 2596, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f185) == 2600, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f186) == 2604, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f254) == 2608, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f279) == 2612, "layout");
#else
struct S_view_fields_Block { int64_t f5; S_game_rows_Doc * f0; S_game_rows_At f1; int32_t f2; int32_t f3; int32_t f4; int32_t f6; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
#endif
typedef struct { int32_t tag; S_scene_lights2__Preset f0; } V_33e86e17;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_33e86e17) + 7) / 8 == 16, "layout");
_Static_assert(__builtin_offsetof(V_33e86e17, f0) == 4, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_72;
_Static_assert((sizeof(V_caa9cd69_72) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_72, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_72;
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
static void f_glow_scene_lights(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3);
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
static inline float f_sinf_math(float v0);
static inline float f_cosf_math(float v0);
static inline float f_atan2f_math(float v0, float v1);
static inline float f_expf_math(float v0);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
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
static inline float f__halo_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, float v2);
static inline S_scene_lights2_Flash f__flash(S_scene_lights2__Read v0, S_game_rows_Doc * v1, S_game_rows_At v2, S_scene_lights2_Flash v3);
static inline S_scene_lights2_Glow f__glow_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1);
static inline S_scene_lights2_Glow f_glow_of(S_game_rows_Doc * v0, uint8_t v1);
static tn_arr * f_map_lamps(S_game_rows_Doc * v0, int32_t v1, uint8_t v2);
static inline S_scene_lights2_Flash f__ability(tn_arr * v0, int32_t v1, int32_t v2);
static tn_arr * f_types_scene_lights_n(S_game_rows_Doc * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, uint8_t v7);
static void f__lamp_on(S_scene_lights2__Read v0, S_game_rows_Doc * v1, S_game_rows_At v2, tn_arr * v3);
static inline S_scene_lights2_SkyPalette f__no_day(void);
static tn_enum * f__preset_scene_lights(tn_str * v0);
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
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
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
static inline S_game_rows_Doc * f__rows_of_scene_lights(tn_arr * v0, tn_arr * v1) {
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
static void f_glow_scene_lights(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3) {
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
int32_t v7;
int64_t v8;
double v9;
int32_t v10;
int64_t v11;
int64_t v12;
int32_t v13;
uint8_t t_1 = (v1 < v2);
if (t_1) {
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 124000403596, t_2, v0->len);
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 124000403597, t_7, v0->len);
int32_t t_8 = ((tn_u8 *)v0->p)[t_7];
t_6 = (t_8 == 43);
}
t_5 = t_6;
}
uint8_t t_9 = t_5;
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_10), 0)) tn_panic(217, 124000403597, 0, 0);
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
for (;;) {
uint8_t t_11 = (v6 < v2);
if (t_11) {
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 124000403599, t_12, v0->len);
int32_t t_13 = ((tn_u8 *)v0->p)[t_12];
t_11 = (t_13 == 48);
}
if (!t_11) break;
v6 = (v6 + 1);
}


v7 = v6;
v8 = INT64_C(0);
int64_t l_14 = v0->len; void *d_14 = (void *)v0->p;
for (;;) {
uint8_t t_15 = (v6 < v2);
if (t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v7, 18, &t_16), 0)) tn_panic(217, 124000403602, 0, 0);
t_15 = (v6 < t_16);
}
uint8_t t_17 = t_15;
if (t_17) {
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_14, 0)) tn_panic(1, 124000403602, t_18, l_14);
int32_t t_19 = ((tn_u8 *)d_14)[t_18];
t_17 = (t_19 >= 48);
}
uint8_t t_20 = t_17;
if (t_20) {
int64_t t_21 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_14, 0)) tn_panic(1, 124000403602, t_21, l_14);
int32_t t_22 = ((tn_u8 *)d_14)[t_21];
t_20 = (t_22 <= 57);
}
if (!t_20) break;
int64_t t_23 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_14, 0)) tn_panic(1, 124000403603, t_23, l_14);
int32_t t_24 = ((tn_u8 *)d_14)[t_23];
v8 = ((v8 * INT64_C(10)) + (((int64_t)t_24) - INT64_C(48)));
v6 = (v6 + 1);
}


v9 = ((double)v8);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v7, 17, &t_25), 0)) tn_panic(217, 124000403607, 0, 0);
if ((v6 >= t_25)) {
v9 = (0.0);
v6 = v5;
int64_t l_26 = v0->len; void *d_26 = (void *)v0->p;
for (;;) {
uint8_t t_27 = (v6 < v2);
if (t_27) {
int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_26, 0)) tn_panic(1, 124000403610, t_28, l_26);
int32_t t_29 = ((tn_u8 *)d_26)[t_28];
t_27 = (t_29 >= 48);
}
uint8_t t_30 = t_27;
if (t_30) {
int64_t t_31 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_26, 0)) tn_panic(1, 124000403610, t_31, l_26);
int32_t t_32 = ((tn_u8 *)d_26)[t_31];
t_30 = (t_32 <= 57);
}
if (!t_30) break;
int64_t t_33 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_26, 0)) tn_panic(1, 124000403611, t_33, l_26);
int32_t t_34 = ((tn_u8 *)d_26)[t_33];
v9 = ((v9 * (10.0)) + ((double)(t_34 - 48)));
v6 = (v6 + 1);
}


}
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(v6, v5, &t_35), 0)) tn_panic(217, 124000403615, 0, 0);
v10 = t_35;
v11 = INT64_C(0);
v12 = INT64_C(1);
uint8_t t_36 = (v6 < v2);
if (t_36) {
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 124000403618, t_37, v0->len);
int32_t t_38 = ((tn_u8 *)v0->p)[t_37];
t_36 = (t_38 == 46);
}
if (t_36) {
v6 = (v6 + 1);
v13 = v6;
int64_t l_39 = v0->len; void *d_39 = (void *)v0->p;
for (;;) {
uint8_t t_40 = (v6 < v2);
if (t_40) {
int64_t t_41 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_39, 0)) tn_panic(1, 124000403621, t_41, l_39);
int32_t t_42 = ((tn_u8 *)d_39)[t_41];
t_40 = (t_42 >= 48);
}
uint8_t t_43 = t_40;
if (t_43) {
int64_t t_44 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_39, 0)) tn_panic(1, 124000403621, t_44, l_39);
int32_t t_45 = ((tn_u8 *)d_39)[t_44];
t_43 = (t_45 <= 57);
}
if (!t_43) break;
int32_t t_46; if (__builtin_expect(__builtin_sub_overflow(v6, v13, &t_46), 0)) tn_panic(217, 124000403622, 0, 0);
if ((t_46 < v3)) {
int64_t t_47 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_39, 0)) tn_panic(1, 124000403623, t_47, l_39);
int32_t t_48 = ((tn_u8 *)d_39)[t_47];
v11 = ((v11 * INT64_C(10)) + (((int64_t)t_48) - INT64_C(48)));
v12 = (v12 * INT64_C(10));
}
v6 = (v6 + 1);
}


int32_t t_49; if (__builtin_expect(__builtin_sub_overflow(v6, v13, &t_49), 0)) tn_panic(217, 124000403628, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v10, t_49, &t_50), 0)) tn_panic(217, 124000403628, 0, 0);
v10 = t_50;
}
E_6f35766f t_51;
uint8_t t_52 = (v6 < v2);
if (!t_52) {
t_52 = (v10 == 0);
}
uint8_t t_53 = t_52;
switch (t_53) {
case INT64_C(1):
{
t_51 = ((E_6f35766f){ .tag = 1 });
break;
}
default: {
t_51 = ((E_6f35766f){ .tag = 0, .v0_0 = ((S_real__Digits){ .f0 = v4, .f1 = v8, .f2 = v11, .f3 = v12, .f4 = v9 }) });
break;
}
}
return t_51;
}
static inline float f_sinf_math(float v0) { return x_sinf(v0); }
static inline float f_cosf_math(float v0) { return x_cosf(v0); }
static inline float f_atan2f_math(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_expf_math(float v0) { return x_expf(v0); }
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824217, t_6, t_4->len);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824220, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f2;
int32_t t_5 = v3.f1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 81570824221, 0, 0);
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
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v5, &t_18), 0)) tn_panic(217, 81570824223, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824223, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824223, t_21, l_16);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824228, t_2, t_1->len);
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
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 5174, 81570824229);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824235, t_2, v2->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)v2->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f0;
if ((t_4 < 4)) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 81570824236, 0, 0);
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
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824241, t_9, l_8);
S_game_data_TextSpot t_10 = ((S_game_data_TextSpot *)d_8)[t_9];
v6 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 81570824242, 0, 0);
v4 = t_11;
int32_t t_12 = v6.f0;
if ((t_12 == 6)) {
continue;
}
v5 = (v5 - 1);
int32_t t_13 = v6.f0;
if ((t_13 >= 4)) {
int32_t t_14 = v6.f3;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, t_14, &t_15), 0)) tn_panic(217, 81570824245, 0, 0);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824250, t_6, t_4->len);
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
tn_arr * t_2 = tn_arr_fill(t_1, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824253);
v2 = t_2;
int32_t t_3 = v1.f0;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 81570824254, 0, 0);
v3 = t_4;
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824256, t_10, l_7);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824346, t_6, t_4->len);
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 81570824351, t_7, t_5->len);
int32_t t_8 = ((S_game_data_TextSpot *)t_5->p)[t_7].f1;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824351, t_9, t_4->len);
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
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_kind_of_game_rows(v0, v1);
if ((t_2 != 2)) {
double t_3 = (0.0);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824359, t_6, t_4->len);
S_game_data_TextSpot t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6];
v2 = t_7;
tn_arr * t_8 = v0->f0;
v3 = t_8;
int32_t t_9 = v2.f2;
int32_t t_10 = v2.f1;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 81570824362, 0, 0);
if ((t_11 <= 16)) {
v4 = INT64_C(0);
v5 = (0.0);
v6 = 1;
int32_t t_12 = v2.f1;
int32_t t_13 = v2.f2;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_12, t_14, l_15), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824367, t_19, l_15);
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
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824379, t_28, v3->len);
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
S_number_prefix_Parsed t_34 = f_decimal_number_prefix(t_33, 0);
double t_35 = t_34.f1;
double t_36 = t_35;
tn_release(mark); tn_del_out(dr_1); return t_36;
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
v4 = ((V_caa9cd69_72 *)t_4)->f0;
#else
v4 = ((V_9cbc26ad_72 *)t_4)->f0;
#endif
S_game_rows_Doc * t_5 = v1->f0;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16324231318, t_6, v4->len);
S_game_rows_At t_7 = ((S_game_rows_At *)v4->p)[t_6];
uint8_t t_8 = v0.f0;
float t_9 = f_exact_view_fields(t_5, t_7, t_8, (0.0f));
S_game_rows_Doc * t_10 = v1->f0;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 16324231318, t_11, v4->len);
S_game_rows_At t_12 = ((S_game_rows_At *)v4->p)[t_11];
uint8_t t_13 = v0.f0;
float t_14 = f_exact_view_fields(t_10, t_12, t_13, (0.0f));
S_game_rows_Doc * t_15 = v1->f0;
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 16324231318, t_16, v4->len);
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
static inline float f__halo_scene_lights(S_scene_lights2__Read v0, S_view_fields_Block * v1, float v2) {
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
int64_t dr_1 = tn_del_in();
v4 = v3;
uint8_t t_2 = f_is_object_view_fields(v1, v2);
if ((!t_2)) {
uint8_t t_3 = f_flag_game_rows(v1, v2, 1);
if ((!t_3)) {
v4.f0 = 0;
}
S_scene_lights2_Flash t_4 = v4;
tn_release(mark); tn_del_out(dr_1); return t_4;
}
S_view_fields_Block * t_5 = f_open_view_fields(v1, v2);
v5 = t_5;
int32_t t_6;
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 101,110,97,98,108,101,100,0 } };
uint8_t t_8 = f_flag_view_fields(v5, ((tn_str *)&s_7), 1);
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
t_6 = 1;
break;
}
default: {
t_6 = 0;
break;
}
}
v4.f0 = t_6;
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 99,111,108,111,114,0 } };
S_vec3 t_11 = v4.f1;
S_vec3 t_12 = f__three_scene_lights(v0, v5, ((tn_str *)&s_10), t_11);
v4.f1 = t_12;
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 114,97,100,105,117,115,0 } };
float t_14 = v4.f2;
float t_15 = f__number_scene_lights(v0, v5, ((tn_str *)&s_13), t_14);
v4.f2 = t_15;
static const struct { int32_t len; char d[10]; } s_16 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
float t_17 = v4.f3;
float t_18 = f__number_scene_lights(v0, v5, ((tn_str *)&s_16), t_17);
v4.f3 = t_18;
static const struct { int32_t len; char d[5]; } s_19 = { 4, { 116,105,109,101,0 } };
float t_20 = v4.f4;
float t_21 = f__number_scene_lights(v0, v5, ((tn_str *)&s_19), t_20);
v4.f4 = t_21;
float t_22 = v4.f5;
float t_23 = f__halo_scene_lights(v0, v5, t_22);
v4.f5 = t_23;
S_scene_lights2_Flash t_24 = v4;
tn_release(mark); tn_del_out(dr_1); return t_24;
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
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
tn_str * t_4 = f_word_view_fields(v1, ((tn_str *)&s_2), ((tn_str *)&s_3));
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 115,112,111,116,0 } };
uint8_t t_6 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
if (!t_6) {
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 97,110,103,108,101,0 } };
uint8_t t_8 = f_has_view_fields(v1, ((tn_str *)&s_7));
t_6 = t_8;
}
v2 = t_6;
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 99,111,108,111,114,0 } };
S_vec3 t_10;
uint8_t t_11 = v2;
switch (t_11) {
case INT64_C(1):
{
S_vec3 t_12 = f_shader_new_vec3_float_float_float((0.95f), (0.97f), (1.0f));
t_10 = t_12;
break;
}
default: {
S_vec3 t_13 = f_shader_new_vec3_float_float_float((1.0f), (0.62f), (0.32f));
t_10 = t_13;
break;
}
}
S_vec3 t_14 = f__three_scene_lights(v0, v1, ((tn_str *)&s_9), t_10);
v3 = t_14;
static const struct { int32_t len; char d[7]; } s_15 = { 6, { 114,97,100,105,117,115,0 } };
float t_16;
uint8_t t_17 = v2;
switch (t_17) {
case INT64_C(1):
{
t_16 = (9.0f);
break;
}
default: {
t_16 = (4.0f);
break;
}
}
float t_18 = f__number_scene_lights(v0, v1, ((tn_str *)&s_15), t_16);
v4 = t_18;
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 104,101,105,103,104,116,0 } };
float t_20;
uint8_t t_21 = v2;
switch (t_21) {
case INT64_C(1):
{
t_20 = (1.5f);
break;
}
default: {
t_20 = (1.0f);
break;
}
}
float t_22 = f__number_scene_lights(v0, v1, ((tn_str *)&s_19), t_20);
v5 = t_22;
int32_t t_23;
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 112,97,116,116,101,114,110,0 } };
static const struct { int32_t len; char d[7]; } s_25 = { 6, { 115,116,101,97,100,121,0 } };
tn_str * t_26 = f_word_view_fields(v1, ((tn_str *)&s_24), ((tn_str *)&s_25));
tn_str * t_27 = t_26;
static const struct { int32_t len; char d[6]; } s_28 = { 5, { 112,117,108,115,101,0 } };
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 115,116,114,111,98,101,0 } };
static const struct { int32_t len; char d[7]; } s_30 = { 6, { 98,101,97,99,111,110,0 } };
if (tn_streq(t_27, ((tn_str *)&s_28))) {
t_23 = 1;
} else
if (tn_streq(t_27, ((tn_str *)&s_29))) {
t_23 = 2;
} else
if (tn_streq(t_27, ((tn_str *)&s_30))) {
t_23 = 3;
} else
if (1) {
t_23 = 0;
} else
__builtin_unreachable();
v6 = t_23;
v7 = (0.0f);
v8 = (0.0f);
S_game_rows_Doc * t_31 = v1->f0;
static const struct { int32_t len; char d[7]; } s_32 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_33 = f_part_view_fields(v1, ((tn_str *)&s_32));
tn_enum * t_34 = f_list_view_fields(t_31, t_33, 2);
tn_enum * t_35 = t_34;
switch (t_35->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_caa9cd69_72 *)t_35)->f0;
#else
v9 = ((V_9cbc26ad_72 *)t_35)->f0;
#endif
S_game_rows_Doc * t_36 = v1->f0;
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v9->len, 0)) tn_panic(1, 16324231357, t_37, v9->len);
S_game_rows_At t_38 = ((S_game_rows_At *)v9->p)[t_37];
uint8_t t_39 = v0.f0;
float t_40 = f_exact_view_fields(t_36, t_38, t_39, (0.0f));
v7 = t_40;
S_game_rows_Doc * t_41 = v1->f0;
int64_t t_42 = (int64_t)1;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v9->len, 0)) tn_panic(1, 16324231358, t_42, v9->len);
S_game_rows_At t_43 = ((S_game_rows_At *)v9->p)[t_42];
uint8_t t_44 = v0.f0;
float t_45 = f_exact_view_fields(t_41, t_43, t_44, (0.0f));
v8 = t_45;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[10]; } s_46 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
float t_47;
uint8_t t_48 = v2;
switch (t_48) {
case INT64_C(1):
{
t_47 = (2.2f);
break;
}
default: {
t_47 = (1.5f);
break;
}
}
float t_49 = f__number_scene_lights(v0, v1, ((tn_str *)&s_46), t_47);
static const struct { int32_t len; char d[8]; } s_50 = { 7, { 102,108,105,99,107,101,114,0 } };
float t_51 = f__number_scene_lights(v0, v1, ((tn_str *)&s_50), (0.0f));
float t_52;
uint8_t t_53 = v2;
switch (t_53) {
case INT64_C(1):
{
t_52 = (0.05f);
break;
}
default: {
t_52 = (0.2f);
break;
}
}
float t_54 = f__halo_scene_lights(v0, v1, (v4 * t_52));
int32_t t_55;
static const struct { int32_t len; char d[14]; } s_56 = { 13, { 119,104,105,108,101,66,117,105,108,100,105,110,103,0 } };
uint8_t t_57 = f_flag_view_fields(v1, ((tn_str *)&s_56), 0);
uint8_t t_58 = t_57;
switch (t_58) {
case INT64_C(1):
{
t_55 = 1;
break;
}
default: {
t_55 = 0;
break;
}
}
int32_t t_59;
uint8_t t_60 = v2;
switch (t_60) {
case INT64_C(1):
{
t_59 = 1;
break;
}
default: {
t_59 = 0;
break;
}
}
static const struct { int32_t len; char d[6]; } s_61 = { 5, { 97,110,103,108,101,0 } };
float t_62 = f__number_scene_lights(v0, v1, ((tn_str *)&s_61), (40.0f));
float t_63 = f__within_scene_lights(t_62, (2.0f), (170.0f));
static const struct { int32_t len; char d[9]; } s_64 = { 8, { 115,111,102,116,110,101,115,115,0 } };
float t_65 = f__number_scene_lights(v0, v1, ((tn_str *)&s_64), (0.6f));
float t_66 = f__within_scene_lights(t_65, (0.02f), (1.0f));
static const struct { int32_t len; char d[6]; } s_67 = { 5, { 112,105,116,99,104,0 } };
float t_68 = f__number_scene_lights(v0, v1, ((tn_str *)&s_67), (35.0f));
float t_69 = f__within_scene_lights(t_68, (-10.0f), (90.0f));
static const struct { int32_t len; char d[4]; } s_70 = { 3, { 121,97,119,0 } };
float t_71 = f__number_scene_lights(v0, v1, ((tn_str *)&s_70), (0.0f));
static const struct { int32_t len; char d[6]; } s_72 = { 5, { 115,119,101,101,112,0 } };
float t_73 = f__number_scene_lights(v0, v1, ((tn_str *)&s_72), (0.0f));
float t_74 = tn_max_f32(t_73, (0.0f));
static const struct { int32_t len; char d[11]; } s_75 = { 10, { 115,119,101,101,112,83,112,101,101,100,0 } };
float t_76 = f__number_scene_lights(v0, v1, ((tn_str *)&s_75), (25.0f));
static const struct { int32_t len; char d[5]; } s_77 = { 4, { 98,101,97,109,0 } };
float t_78;
uint8_t t_79 = (v5 >= (1.5f));
switch (t_79) {
case INT64_C(1):
{
t_78 = (0.45f);
break;
}
default: {
t_78 = (0.0f);
break;
}
}
float t_80 = f__number_scene_lights(v0, v1, ((tn_str *)&s_77), t_78);
float t_81 = f__within_scene_lights(t_80, (0.0f), (1.0f));
static const struct { int32_t len; char d[5]; } s_82 = { 4, { 114,97,116,101,0 } };
float t_83;
uint8_t t_84 = (v6 == 2);
switch (t_84) {
case INT64_C(1):
{
t_83 = (1.5f);
break;
}
default: {
float t_85;
uint8_t t_86 = (v6 == 3);
switch (t_86) {
case INT64_C(1):
{
t_85 = (0.5f);
break;
}
default: {
t_85 = (0.6f);
break;
}
}
t_83 = t_85;
break;
}
}
float t_87 = f__number_scene_lights(v0, v1, ((tn_str *)&s_82), t_83);
float t_88 = f__within_scene_lights(t_87, (0.01f), (30.0f));
int32_t t_89;
static const struct { int32_t len; char d[9]; } s_90 = { 8, { 101,108,101,99,116,114,105,99,0 } };
uint8_t t_91 = f_flag_view_fields(v1, ((tn_str *)&s_90), v2);
uint8_t t_92 = t_91;
switch (t_92) {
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
int32_t t_93;
static const struct { int32_t len; char d[10]; } s_94 = { 9, { 110,105,103,104,116,79,110,108,121,0 } };
uint8_t t_95 = f_flag_view_fields(v1, ((tn_str *)&s_94), 0);
uint8_t t_96 = t_95;
switch (t_96) {
case INT64_C(1):
{
t_93 = 1;
break;
}
default: {
t_93 = 0;
break;
}
}
S_scene_lights2_Glow t_97 = (S_scene_lights2_Glow){ .f0 = v3, .f1 = v4, .f2 = t_49, .f3 = v5, .f4 = t_51, .f5 = t_54, .f6 = t_55, .f7 = t_59, .f8 = t_63, .f9 = t_66, .f10 = t_69, .f11 = t_71, .f12 = t_74, .f13 = t_76, .f14 = t_81, .f15 = v7, .f16 = v8, .f17 = v6, .f18 = t_88, .f19 = t_89, .f20 = t_93 };
S_scene_lights2_Glow t_98 = t_97;
tn_release(mark); tn_del_out(dr_1); return t_98;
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
v3 = ((S_scene_lights2__Read){ .f0 = v2 });
tn_arr * t_1 = tn_arr_new(0, sizeof(S_scene_lights2_MapLamp), 16324231378);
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
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v8 = 0; v8 < t_5; v8++) { tn_release(m_6); tn_del_round(dr_7);
v9 = ((S_game_rows_At){ .f0 = v7 });
int32_t t_8 = f_after_game_rows(v0, v7);
v7 = t_8;
uint8_t t_9 = f_is_object_view_fields(v0, v9);
if ((!t_9)) {
continue;
}
S_view_fields_Block * t_10 = f_open_view_fields(v0, v9);
v10 = t_10;
S_scene_lights2_Glow t_11 = f__glow_scene_lights(v3, v10);
v11 = t_11;
v12 = (0.0f);
v13 = (0.0f);
static const struct { int32_t len; char d[4]; } s_12 = { 3, { 112,111,115,0 } };
S_game_rows_At t_13 = f_part_view_fields(v10, ((tn_str *)&s_12));
tn_enum * t_14 = f_list_view_fields(v0, t_13, 2);
tn_enum * t_15 = t_14;
switch (t_15->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_caa9cd69_72 *)t_15)->f0;
#else
v14 = ((V_9cbc26ad_72 *)t_15)->f0;
#endif
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v14->len, 0)) tn_panic(1, 16324231392, t_16, v14->len);
S_game_rows_At t_17 = ((S_game_rows_At *)v14->p)[t_16];
float t_18 = f_exact_view_fields(v0, t_17, v2, (0.0f));
v12 = t_18;
int64_t t_19 = (int64_t)1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v14->len, 0)) tn_panic(1, 16324231393, t_19, v14->len);
S_game_rows_At t_20 = ((S_game_rows_At *)v14->p)[t_19];
float t_21 = f_exact_view_fields(v0, t_20, v2, (0.0f));
v13 = t_21;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 120,0 } };
float t_23 = f__number_scene_lights(v3, v10, ((tn_str *)&s_22), (0.0f));
v12 = t_23;
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 122,0 } };
float t_25 = f__number_scene_lights(v3, v10, ((tn_str *)&s_24), (0.0f));
v13 = t_25;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 98,97,107,101,0 } };
static const struct { int32_t len; char d[1]; } s_27 = { 0, { 0 } };
tn_str * t_28 = f_word_view_fields(v10, ((tn_str *)&s_26), ((tn_str *)&s_27));
v15 = t_28;
int32_t t_29;
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 109,105,120,101,100,0 } };
uint8_t t_31 = ((uint8_t)tn_streq(v15, ((tn_str *)&s_30)));
switch (t_31) {
case INT64_C(1):
{
t_29 = 1;
break;
}
default: {
int32_t t_32;
static const struct { int32_t len; char d[6]; } s_33 = { 5, { 98,97,107,101,100,0 } };
uint8_t t_34 = ((uint8_t)tn_streq(v15, ((tn_str *)&s_33)));
switch (t_34) {
case INT64_C(1):
{
t_32 = 2;
break;
}
default: {
t_32 = 0;
break;
}
}
t_29 = t_32;
break;
}
}
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_scene_lights2_MapLamp), &sv0);
((S_scene_lights2_MapLamp *)v4->p)[v4->len++] = ((S_scene_lights2_MapLamp){ .f0 = v11, .f1 = v12, .f2 = v13, .f3 = t_29, .f4 = v8 });
}
tn_release(m_6); tn_del_round(dr_7);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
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
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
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
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 16324231424, t_20, l_3);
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
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v8 = ((S_scene_lights2__Read){ .f0 = v7 });
tn_arr * t_1 = tn_arr_new(0, sizeof(S_scene_lights2_Glow), 16324231454);
v9 = t_1;
v10 = 1;
v11 = 0;
v12 = 0;
int32_t t_2 = v1->len;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v13 = 0; v13 < t_3; v13++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16324231459, t_6, v1->len);
S_scene_lights2_LitType t_7 = ((S_scene_lights2_LitType *)v1->p)[t_6];
v14 = t_7;
S_view_fields_Block * t_8 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = v10 }));
v15 = t_8;
int32_t t_9 = f_after_game_rows(v0, v10);
v10 = t_9;
int32_t t_10 = v9->len;
v16 = t_10;
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 108,105,103,104,116,0 } };
S_game_rows_At t_12 = f_part_view_fields(v15, ((tn_str *)&s_11));
v17 = t_12;
uint8_t t_13 = f_is_object_view_fields(v0, v17);
if (t_13) {
tn_ks = &sv0; tn_ksd = 0;
f__lamp_on(v8, v0, v17, v9);
} else {
int32_t t_14 = f_kind_of_game_rows(v0, v17);
if ((t_14 == 4)) {
tn_arr * t_15 = f_list_of_game_rows(v0, v17);
tn_arr * t_16 = t_15;
tn_side sv1; tn_side_enter(&sv1);
char *m_17 = tn_mark();
int64_t dr_18 = tn_del_in();
for (int64_t it_16 = 0; it_16 < t_16->len; it_16++) { tn_release(m_17); tn_del_round(dr_18);
v18 = ((S_game_rows_At *)t_16->p)[it_16];
uint8_t t_19 = f_is_object_view_fields(v0, v18);
if (t_19) {
tn_ks = &sv0; tn_ksd = 0;
f__lamp_on(v8, v0, v18, v9);
}
}
tn_release(m_17); tn_del_round(dr_18);
tn_side_exit(&sv1); tn_del_out(dr_18);
}
}
static const struct { int32_t len; char d[14]; } s_20 = { 13, { 99,111,110,116,97,99,116,83,104,97,100,111,119,0 } };
S_game_rows_At t_21 = f_part_view_fields(v15, ((tn_str *)&s_20));
v19 = t_21;
float t_22;
uint8_t t_23 = f_is_number_view_fields(v0, v19);
uint8_t t_24 = t_23;
switch (t_24) {
case INT64_C(1):
{
float t_25 = f_exact_view_fields(v0, v19, v7, (0.0f));
float t_26 = f__within_scene_lights(t_25, (0.0f), (1.0f));
t_22 = t_26;
break;
}
default: {
float t_27;
uint8_t t_28 = f_flag_game_rows(v0, v19, 1);
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
t_27 = (-1.0f);
break;
}
default: {
t_27 = (0.0f);
break;
}
}
t_22 = t_27;
break;
}
}
v20 = t_22;
uint8_t t_30;
static const struct { int32_t len; char d[13]; } s_31 = { 12, { 99,111,110,116,97,99,116,83,104,97,112,101,0 } };
uint8_t t_32 = f_has_view_fields(v15, ((tn_str *)&s_31));
uint8_t t_33 = t_32;
switch (t_33) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s_34 = { 12, { 99,111,110,116,97,99,116,83,104,97,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_35 = { 0, { 0 } };
tn_str * t_36 = f_word_view_fields(v15, ((tn_str *)&s_34), ((tn_str *)&s_35));
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 98,111,120,0 } };
t_30 = ((uint8_t)tn_streq(t_36, ((tn_str *)&s_37)));
break;
}
default: {
int32_t t_38 = v14.f1;
t_30 = (t_38 != 0);
break;
}
}
v21 = t_30;
int32_t t_39 = v14.f0;
v22 = (t_39 != 0);
int32_t t_40 = v14.f3;
v23 = (t_40 != 0);
int64_t t_41 = (int64_t)v13;
int32_t t_42 = v9->len;
int32_t t_43;
uint8_t t_44 = v21;
switch (t_44) {
case INT64_C(1):
{
t_43 = 1;
break;
}
default: {
t_43 = 0;
break;
}
}
static const struct { int32_t len; char d[12]; } s_45 = { 11, { 97,116,116,97,99,107,76,105,103,104,116,0 } };
S_game_rows_At t_46 = f_part_view_fields(v15, ((tn_str *)&s_45));
int32_t t_47 = v14.f2;
S_vec3 t_48 = f_shader_new_vec3_float_float_float((1.0f), (0.78f), (0.42f));
S_scene_lights2_Flash t_49 = f__flash(v8, v0, t_46, ((S_scene_lights2_Flash){ .f0 = t_47, .f1 = t_48, .f2 = (2.2f), .f3 = (2.4f), .f4 = (0.09f), .f5 = (0.45f) }));
static const struct { int32_t len; char d[16]; } s_50 = { 15, { 112,114,111,106,101,99,116,105,108,101,76,105,103,104,116,0 } };
S_game_rows_At t_51 = f_part_view_fields(v15, ((tn_str *)&s_50));
int32_t t_52 = v14.f2;
S_vec3 t_53 = f_shader_new_vec3_float_float_float((1.0f), (0.72f), (0.38f));
S_scene_lights2_Flash t_54 = f__flash(v8, v0, t_51, ((S_scene_lights2_Flash){ .f0 = t_52, .f1 = t_53, .f2 = (1.7f), .f3 = (1.6f), .f4 = (0.0f), .f5 = (0.3f) }));
static const struct { int32_t len; char d[9]; } s_55 = { 8, { 104,105,116,76,105,103,104,116,0 } };
S_game_rows_At t_56 = f_part_view_fields(v15, ((tn_str *)&s_55));
int32_t t_57 = v14.f3;
S_vec3 t_58 = f_shader_new_vec3_float_float_float((1.0f), (0.55f), (0.22f));
float t_59;
uint8_t t_60 = v23;
switch (t_60) {
case INT64_C(1):
{
t_59 = (3.2f);
break;
}
default: {
t_59 = (1.4f);
break;
}
}
float t_61;
uint8_t t_62 = v23;
switch (t_62) {
case INT64_C(1):
{
t_61 = (1.0f);
break;
}
default: {
t_61 = (0.4f);
break;
}
}
S_scene_lights2_Flash t_63 = f__flash(v8, v0, t_56, ((S_scene_lights2_Flash){ .f0 = t_57, .f1 = t_58, .f2 = t_59, .f3 = (2.6f), .f4 = (0.3f), .f5 = t_61 }));
static const struct { int32_t len; char d[11]; } s_64 = { 10, { 100,101,97,116,104,76,105,103,104,116,0 } };
S_game_rows_At t_65 = f_part_view_fields(v15, ((tn_str *)&s_64));
S_vec3 t_66 = f_shader_new_vec3_float_float_float((1.0f), (0.5f), (0.2f));
float t_67;
uint8_t t_68 = v22;
switch (t_68) {
case INT64_C(1):
{
float t_69 = v14.f4;
t_67 = ((2.5f) + (t_69 * (1.3f)));
break;
}
default: {
t_67 = (2.2f);
break;
}
}
float t_70;
uint8_t t_71 = v22;
switch (t_71) {
case INT64_C(1):
{
t_70 = (3.0f);
break;
}
default: {
t_70 = (1.8f);
break;
}
}
float t_72;
uint8_t t_73 = v22;
switch (t_73) {
case INT64_C(1):
{
t_72 = (0.8f);
break;
}
default: {
t_72 = (0.35f);
break;
}
}
float t_74;
uint8_t t_75 = v22;
switch (t_75) {
case INT64_C(1):
{
float t_76 = v14.f4;
t_74 = ((1.2f) + (t_76 * (0.4f)));
break;
}
default: {
t_74 = (0.6f);
break;
}
}
S_scene_lights2_Flash t_77 = f__flash(v8, v0, t_65, ((S_scene_lights2_Flash){ .f0 = 1, .f1 = t_66, .f2 = t_67, .f3 = t_70, .f4 = t_72, .f5 = t_74 }));
S_scene_lights2_TypeLights t_78 = (S_scene_lights2_TypeLights){ .f0 = v16, .f1 = (t_42 - v16), .f2 = v20, .f3 = t_43, .f4 = t_49, .f5 = t_54, .f6 = t_63, .f7 = t_77 };
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v5->len, 0)) tn_panic(1, 16324231472, t_41, v5->len);
((S_scene_lights2_TypeLights *)v5->p)[t_41] = t_78;
static const struct { int32_t len; char d[14]; } s_79 = { 13, { 97,98,105,108,105,116,121,76,105,103,104,116,115,0 } };
S_view_fields_Block * t_80 = f_below_view_fields(v15, ((tn_str *)&s_79));
v24 = t_80;
int32_t t_81 = v14.f5;
int32_t t_82 = t_81;
int64_t l_83 = v3->len; void *d_83 = (void *)v3->p;
int64_t l_84 = v6->len; void *d_84 = (void *)v6->p;
int64_t l_85 = v2->len; void *d_85 = (void *)v2->p;
if (__builtin_expect(tn_counts_in(v11, INT64_C(1), 0, t_82), 1)) {
for (v25 = 0; v25 < t_82; v25++) {
int64_t t_86 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_83, 0)) tn_panic(1, 16324231490, t_86, l_83);
int32_t t_87 = ((int32_t *)d_83)[t_86];
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v12, t_87, &t_88), 0)) tn_panic(217, 16324231490, 0, 0);
v26 = t_88;
S_scene_lights2_Flash t_89 = f__ability(v4, v12, v26);
v27 = t_89;
int64_t t_90 = (int64_t)v11;
S_scene_lights2_Flash t_91;
int32_t t_92 = v24->f2;
uint8_t t_93 = (t_92 > 0);
switch (t_93) {
case INT64_C(1):
{
int64_t t_94 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)l_85, 0)) tn_panic(1, 16324231492, t_94, l_85);
tn_str * t_95 = ((tn_str * *)d_85)[t_94];
S_game_rows_At t_96 = f_part_view_fields(v24, t_95);
S_scene_lights2_Flash t_97 = f__flash(v8, v0, t_96, v27);
t_91 = t_97;
break;
}
default: {
t_91 = v27;
break;
}
}
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_84, 0)) tn_panic(1, 16324231492, t_90, l_84);
((S_scene_lights2_Flash *)d_84)[t_90] = t_91;
v12 = v26;
v11 = (v11 + 1);
}
} else {
for (v25 = 0; v25 < t_82; v25++) {
int64_t t_98 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)l_83, 0)) tn_panic(1, 16324231490, t_98, l_83);
int32_t t_99 = ((int32_t *)d_83)[t_98];
int32_t t_100; if (__builtin_expect(__builtin_add_overflow(v12, t_99, &t_100), 0)) tn_panic(217, 16324231490, 0, 0);
v26 = t_100;
S_scene_lights2_Flash t_101 = f__ability(v4, v12, v26);
v27 = t_101;
int64_t t_102 = (int64_t)v11;
S_scene_lights2_Flash t_103;
int32_t t_104 = v24->f2;
uint8_t t_105 = (t_104 > 0);
switch (t_105) {
case INT64_C(1):
{
int64_t t_106 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_85, 0)) tn_panic(1, 16324231492, t_106, l_85);
tn_str * t_107 = ((tn_str * *)d_85)[t_106];
S_game_rows_At t_108 = f_part_view_fields(v24, t_107);
S_scene_lights2_Flash t_109 = f__flash(v8, v0, t_108, v27);
t_103 = t_109;
break;
}
default: {
t_103 = v27;
break;
}
}
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_84, 0)) tn_panic(1, 16324231492, t_102, l_84);
((S_scene_lights2_Flash *)d_84)[t_102] = t_103;
v12 = v26;
int32_t t_110; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_110), 0)) tn_panic(217, 16324231494, 0, 0);
v11 = t_110;
}

}

}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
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
static tn_enum * f__preset_scene_lights(tn_str * v0) {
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
v3 = ((V_caa9cd69_72 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_caa9cd69_72));
#else
v3 = ((V_9cbc26ad_72 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_9cbc26ad_72));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_72 *)t_7)->f0 = v3;
#else
((V_9cbc26ad_72 *)t_7)->f0 = v3;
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
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[4]; } s_2 = { 3, { 115,117,110,0 } };
S_vec3 t_3 = v2.f0;
S_vec3 t_4 = f__three_scene_lights(v0, v1, ((tn_str *)&s_2), t_3);
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 115,107,121,0 } };
S_vec3 t_6 = v2.f1;
S_vec3 t_7 = f__three_scene_lights(v0, v1, ((tn_str *)&s_5), t_6);
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 103,114,111,117,110,100,0 } };
S_vec3 t_9 = v2.f2;
S_vec3 t_10 = f__three_scene_lights(v0, v1, ((tn_str *)&s_8), t_9);
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 102,111,103,0 } };
S_vec3 t_12 = v2.f3;
S_vec3 t_13 = f__three_scene_lights(v0, v1, ((tn_str *)&s_11), t_12);
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 115,117,110,75,0 } };
float t_15 = v2.f4;
float t_16 = f__number_scene_lights(v0, v1, ((tn_str *)&s_14), t_15);
float t_17 = f__within_scene_lights(t_16, (0.0f), v3);
S_scene_lights2_SkyPalette t_18 = ((S_scene_lights2_SkyPalette){ .f0 = t_4, .f1 = t_7, .f2 = t_10, .f3 = t_13, .f4 = t_17 });
tn_release(mark); tn_del_out(dr_1); return t_18;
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v6->len, 0)) tn_panic(1, 16324231579, t_2, v6->len);
S_game_rows_At t_3 = ((S_game_rows_At *)v6->p)[t_2];
S_view_fields_Block * t_4 = f_open_view_fields(v0, t_3);
v7 = t_4;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v6->len, 0)) tn_panic(1, 16324231580, t_5, v6->len);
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
tn_enum * t_17 = f__preset_scene_lights(v10);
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
v17 = ((V_caa9cd69_72 *)t_35)->f0;
#else
v17 = ((V_9cbc26ad_72 *)t_35)->f0;
#endif
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v17->len, 0)) tn_panic(1, 16324231593, t_36, v17->len);
S_game_rows_At t_37 = ((S_game_rows_At *)v17->p)[t_36];
float t_38 = f_exact_view_fields(v0, t_37, v3, (0.0f));
v15 = t_38;
int64_t t_39 = (int64_t)1;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v17->len, 0)) tn_panic(1, 16324231594, t_39, v17->len);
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
v20 = ((V_caa9cd69_72 *)t_45)->f0;
#else
v20 = ((V_9cbc26ad_72 *)t_45)->f0;
#endif
v19 = 1;
int64_t t_46 = (int64_t)0;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v20->len, 0)) tn_panic(1, 16324231601, t_46, v20->len);
S_game_rows_At t_47 = ((S_game_rows_At *)v20->p)[t_46];
float t_48 = f_exact_view_fields(v0, t_47, v3, (0.0f));
int64_t t_49 = (int64_t)1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v20->len, 0)) tn_panic(1, 16324231601, t_49, v20->len);
S_game_rows_At t_50 = ((S_game_rows_At *)v20->p)[t_49];
float t_51 = f_exact_view_fields(v0, t_50, v3, (0.0f));
float t_52 = tn_max_f32(t_51, (0.2f));
int64_t t_53 = (int64_t)2;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v20->len, 0)) tn_panic(1, 16324231601, t_53, v20->len);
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
v23 = ((V_caa9cd69_72 *)t_61)->f0;
#else
v23 = ((V_9cbc26ad_72 *)t_61)->f0;
#endif
v22 = 1;
int64_t t_62 = (int64_t)0;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v23->len, 0)) tn_panic(1, 16324231607, t_62, v23->len);
S_game_rows_At t_63 = ((S_game_rows_At *)v23->p)[t_62];
float t_64 = f_exact_view_fields(v0, t_63, v3, (0.0f));
int64_t t_65 = (int64_t)1;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v23->len, 0)) tn_panic(1, 16324231607, t_65, v23->len);
S_game_rows_At t_66 = ((S_game_rows_At *)v23->p)[t_65];
float t_67 = f_exact_view_fields(v0, t_66, v3, (0.0f));
int64_t t_68 = (int64_t)2;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v23->len, 0)) tn_panic(1, 16324231607, t_68, v23->len);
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
tn_arr * t_77 = tn_arr_new(2, 8, 16324231620);
#else
tn_arr * t_77 = tn_arr_new(2, 4, 16324231620);
#endif
((S_view_fields_Block * *)t_77->p)[0] = v7;
((S_view_fields_Block * *)t_77->p)[1] = v8;
tn_arr * t_78 = t_77;
int32_t t_79 = t_78->len;
char *m_80 = tn_mark();
int64_t dr_81 = tn_del_in();
for (int64_t it_78 = 0; it_78 < t_79; it_78++) { tn_release(m_80); tn_del_round(dr_81);
v32 = ((S_view_fields_Block * *)t_78->p)[it_78];
static const struct { int32_t len; char d[4]; } s_82 = { 3, { 100,97,121,0 } };
S_game_rows_At t_83 = f_part_view_fields(v32, ((tn_str *)&s_82));
v33 = t_83;
uint8_t t_84 = f_is_object_view_fields(v0, v33);
if (t_84) {
float t_85 = v24.f4;
if (((uint8_t)tn_lt_f32(t_85, (0.0f)))) {
S_vec3 t_86 = v1.f2;
S_vec3 t_87 = v1.f3;
S_vec3 t_88 = v1.f4;
S_vec3 t_89 = v1.f5;
v24 = ((S_scene_lights2_SkyPalette){ .f0 = t_86, .f1 = t_87, .f2 = t_88, .f3 = t_89, .f4 = (1.0f) });
}
S_view_fields_Block * t_90 = f_open_view_fields(v0, v33);
S_scene_lights2_SkyPalette t_91 = f__colours_scene_lights(v5, t_90, v24, (1e30f));
v24 = t_91;
}
static const struct { int32_t len; char d[6]; } s_92 = { 5, { 110,105,103,104,116,0 } };
S_game_rows_At t_93 = f_part_view_fields(v32, ((tn_str *)&s_92));
v34 = t_93;
uint8_t t_94 = f_is_object_view_fields(v0, v34);
if (t_94) {
S_view_fields_Block * t_95 = f_open_view_fields(v0, v34);
S_scene_lights2_SkyPalette t_96 = f__colours_scene_lights(v5, t_95, v25, (1.0f));
v25 = t_96;
}
static const struct { int32_t len; char d[8]; } s_97 = { 7, { 115,107,121,68,111,109,101,0 } };
S_game_rows_At t_98 = f_part_view_fields(v32, ((tn_str *)&s_97));
v35 = t_98;
int32_t t_99;
uint8_t t_100 = f_flag_game_rows(v0, v35, (v26 != 0));
uint8_t t_101 = t_100;
switch (t_101) {
case INT64_C(1):
{
t_99 = 1;
break;
}
default: {
t_99 = 0;
break;
}
}
v26 = t_99;
uint8_t t_102 = f_is_object_view_fields(v0, v35);
if (t_102) {
S_view_fields_Block * t_103 = f_open_view_fields(v0, v35);
v36 = t_103;
int32_t t_104;
static const struct { int32_t len; char d[8]; } s_105 = { 7, { 101,110,97,98,108,101,100,0 } };
uint8_t t_106 = f_flag_view_fields(v36, ((tn_str *)&s_105), 1);
uint8_t t_107 = t_106;
switch (t_107) {
case INT64_C(1):
{
t_104 = 1;
break;
}
default: {
t_104 = 0;
break;
}
}
v26 = t_104;
static const struct { int32_t len; char d[7]; } s_108 = { 6, { 122,101,110,105,116,104,0 } };
S_vec3 t_109 = f__three_scene_lights(v5, v36, ((tn_str *)&s_108), v27);
S_vec3 t_110 = f__bright_scene_lights(t_109);
v27 = t_110;
static const struct { int32_t len; char d[5]; } s_111 = { 4, { 103,108,111,119,0 } };
S_vec3 t_112 = f__three_scene_lights(v5, v36, ((tn_str *)&s_111), v28);
S_vec3 t_113 = f__bright_scene_lights(t_112);
v28 = t_113;
static const struct { int32_t len; char d[7]; } s_114 = { 6, { 104,101,105,103,104,116,0 } };
float t_115 = f__number_scene_lights(v5, v36, ((tn_str *)&s_114), v29);
float t_116 = f__within_scene_lights(t_115, (0.02f), (1.0f));
v29 = t_116;
static const struct { int32_t len; char d[13]; } s_117 = { 12, { 103,108,111,119,83,116,114,101,110,103,116,104,0 } };
float t_118 = f__number_scene_lights(v5, v36, ((tn_str *)&s_117), v30);
float t_119 = f__within_scene_lights(t_118, (0.0f), (8.0f));
v30 = t_119;
int32_t t_120;
static const struct { int32_t len; char d[5]; } s_121 = { 4, { 100,105,115,99,0 } };
uint8_t t_122 = f_flag_view_fields(v36, ((tn_str *)&s_121), (v31 != 0));
uint8_t t_123 = t_122;
switch (t_123) {
case INT64_C(1):
{
t_120 = 1;
break;
}
default: {
t_120 = 0;
break;
}
}
v31 = t_120;
}
}
tn_release(m_80); tn_del_round(dr_81);
 tn_del_out(dr_81);
static const struct { int32_t len; char d[11]; } s_124 = { 10, { 102,111,103,68,101,110,115,105,116,121,0 } };
float t_125 = f__pick_scene_lights(v14, ((tn_str *)&s_124), (-1.0f), (-1.0f));
v37 = t_125;
static const struct { int32_t len; char d[15]; } s_126 = { 14, { 115,104,97,100,111,119,83,111,102,116,110,101,115,115,0 } };
float t_127 = f__pick_scene_lights(v14, ((tn_str *)&s_126), (-1.0f), (-1.0f));
v38 = t_127;
static const struct { int32_t len; char d[12]; } s_128 = { 11, { 109,111,100,101,108,79,117,116,112,117,116,0 } };
S_game_rows_At t_129 = f_part_view_fields(v8, ((tn_str *)&s_128));
v39 = t_129;
tn_str * t_130;
uint8_t t_131 = f_is_text_view_fields(v0, v39);
uint8_t t_132 = t_131;
switch (t_132) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_133 = { 0, { 0 } };
tn_str * t_134 = f_word_game_rows(v0, v39, ((tn_str *)&s_133));
t_130 = t_134;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_135 = { 11, { 109,111,100,101,108,79,117,116,112,117,116,0 } };
static const struct { int32_t len; char d[1]; } s_136 = { 0, { 0 } };
tn_str * t_137 = f_word_view_fields(v7, ((tn_str *)&s_135), ((tn_str *)&s_136));
t_130 = t_137;
break;
}
}
v40 = t_130;
int64_t t_138 = (int64_t)0;
int32_t t_139;
int64_t t_140 = (int64_t)0;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)v6->len, 0)) tn_panic(1, 16324231646, t_140, v6->len);
S_game_rows_At t_141 = ((S_game_rows_At *)v6->p)[t_140];
uint8_t t_142 = f_is_object_view_fields(v0, t_141);
uint8_t t_143 = t_142;
if (!t_143) {
int64_t t_144 = (int64_t)1;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)v6->len, 0)) tn_panic(1, 16324231646, t_144, v6->len);
S_game_rows_At t_145 = ((S_game_rows_At *)v6->p)[t_144];
uint8_t t_146 = f_is_object_view_fields(v0, t_145);
t_143 = t_146;
}
uint8_t t_147 = t_143;
if (!t_147) {
uint8_t t_148 = f__any_scene_lights(v2);
t_147 = t_148;
}
uint8_t t_149 = t_147;
switch (t_149) {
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
static const struct { int32_t len; char d[17]; } s_150 = { 16, { 119,97,116,101,114,82,101,102,108,101,99,116,105,111,110,115,0 } };
int32_t t_151 = f__pick_flag(v14, ((tn_str *)&s_150), 1);
static const struct { int32_t len; char d[14]; } s_152 = { 13, { 99,111,109,98,97,116,70,108,97,115,104,101,115,0 } };
int32_t t_153 = f__pick_flag(v14, ((tn_str *)&s_152), 1);
static const struct { int32_t len; char d[8]; } s_154 = { 7, { 116,111,110,101,109,97,112,0 } };
int32_t t_155 = f__pick_flag(v14, ((tn_str *)&s_154), 1);
int32_t t_156;
static const struct { int32_t len; char d[5]; } s_157 = { 4, { 115,114,103,98,0 } };
uint8_t t_158 = ((uint8_t)tn_streq(v40, ((tn_str *)&s_157)));
switch (t_158) {
case INT64_C(1):
{
t_156 = 1;
break;
}
default: {
t_156 = 0;
break;
}
}
int64_t t_159 = (int64_t)2;
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231648, t_159, v2->len);
float t_160 = ((float *)v2->p)[t_159];
static const struct { int32_t len; char d[5]; } s_161 = { 4, { 116,105,109,101,0 } };
float t_162 = v13.f0;
float t_163 = f__pick_scene_lights(v14, ((tn_str *)&s_161), t_162, (0.5f));
float t_164 = f__said_scene_lights(t_160, t_163);
static const struct { int32_t len; char d[10]; } s_165 = { 9, { 100,97,121,76,101,110,103,116,104,0 } };
float t_166 = v13.f1;
float t_167 = f__pick_scene_lights(v14, ((tn_str *)&s_165), t_166, (0.0f));
float t_168 = tn_max_f32(t_167, (0.0f));
static const struct { int32_t len; char d[11]; } s_169 = { 10, { 110,105,103,104,116,76,101,118,101,108,0 } };
float t_170 = v13.f2;
float t_171 = f__pick_scene_lights(v14, ((tn_str *)&s_169), t_170, (1.0f));
float t_172 = f__within_scene_lights(t_171, (0.0f), (1.0f));
int64_t t_173 = (int64_t)3;
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231650, t_173, v2->len);
float t_174 = ((float *)v2->p)[t_173];
float t_175 = f__said_scene_lights(t_174, (-1.0f));
float t_176;
int64_t t_177 = (int64_t)3;
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231650, t_177, v2->len);
float t_178 = ((float *)v2->p)[t_177];
int64_t t_179 = (int64_t)3;
if (__builtin_expect((uint64_t)t_179 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231650, t_179, v2->len);
float t_180 = ((float *)v2->p)[t_179];
uint8_t t_181 = (t_178 == t_180);
switch (t_181) {
case INT64_C(1):
{
t_176 = (0.0f);
break;
}
default: {
t_176 = (-1.0f);
break;
}
}
float t_182 = f__within_scene_lights(t_175, t_176, (1.0f));
int64_t t_183 = (int64_t)0;
if (__builtin_expect((uint64_t)t_183 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231651, t_183, v2->len);
float t_184 = ((float *)v2->p)[t_183];
static const struct { int32_t len; char d[7]; } s_185 = { 6, { 99,108,111,117,100,115,0 } };
float t_186 = v13.f3;
float t_187 = f__pick_scene_lights(v14, ((tn_str *)&s_185), t_186, (0.0f));
float t_188 = f__said_scene_lights(t_184, t_187);
float t_189 = f__within_scene_lights(t_188, (0.0f), (1.0f));
static const struct { int32_t len; char d[14]; } s_190 = { 13, { 99,108,111,117,100,83,116,114,101,110,103,116,104,0 } };
float t_191 = f__pick_scene_lights(v14, ((tn_str *)&s_190), (-1.0f), (0.45f));
float t_192 = f__within_scene_lights(t_191, (0.0f), (1.0f));
static const struct { int32_t len; char d[11]; } s_193 = { 10, { 99,108,111,117,100,83,99,97,108,101,0 } };
float t_194 = f__pick_scene_lights(v14, ((tn_str *)&s_193), (-1.0f), (1.0f));
float t_195 = tn_max_f32(t_194, (0.05f));
int64_t t_196 = (int64_t)1;
if (__builtin_expect((uint64_t)t_196 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231653, t_196, v2->len);
float t_197 = ((float *)v2->p)[t_196];
static const struct { int32_t len; char d[6]; } s_198 = { 5, { 115,116,111,114,109,0 } };
float t_199 = v13.f4;
float t_200 = f__pick_scene_lights(v14, ((tn_str *)&s_198), t_199, (0.0f));
float t_201 = f__said_scene_lights(t_197, t_200);
float t_202 = f__within_scene_lights(t_201, (0.0f), (1.0f));
float t_203;
uint8_t t_204 = (v38 >= (0.0f));
switch (t_204) {
case INT64_C(1):
{
float t_205 = f__within_scene_lights(v38, (0.02f), (1.0f));
t_203 = t_205;
break;
}
default: {
t_203 = v38;
break;
}
}
float t_206;
uint8_t t_207 = (v37 >= (0.0f));
switch (t_207) {
case INT64_C(1):
{
float t_208 = tn_min_f32(v37, (1.0f));
t_206 = t_208;
break;
}
default: {
t_206 = v37;
break;
}
}
static const struct { int32_t len; char d[14]; } s_209 = { 13, { 115,110,111,119,70,111,103,65,109,111,117,110,116,0 } };
float t_210 = f__pick_scene_lights(v14, ((tn_str *)&s_209), (-1.0f), (0.6f));
float t_211 = f__within_scene_lights(t_210, (0.0f), (1.0f));
S_scene_lights2_SkyRules t_212 = (S_scene_lights2_SkyRules){ .f0 = v24, .f1 = v25, .f2 = t_139, .f3 = t_151, .f4 = t_153, .f5 = t_155, .f6 = t_156, .f7 = t_164, .f8 = t_168, .f9 = t_172, .f10 = t_182, .f11 = t_189, .f12 = t_192, .f13 = t_195, .f14 = v15, .f15 = v16, .f16 = t_202, .f17 = v19, .f18 = v18, .f19 = t_203, .f20 = t_206, .f21 = v26, .f22 = v27, .f23 = v28, .f24 = v29, .f25 = v30, .f26 = v31, .f27 = v22, .f28 = v21, .f29 = t_211 };
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v4->len, 0)) tn_panic(1, 16324231645, t_138, v4->len);
((S_scene_lights2_SkyRules *)v4->p)[t_138] = t_212;
tn_str * t_213;
uint8_t t_214;
tn_enum * t_215 = v11;
switch (t_215->tag) {
case INT64_C(0):
{
t_214 = 0;
break;
}
case INT64_C(1):
{
t_214 = 1;
break;
}
default: __builtin_unreachable();
}
uint8_t t_216 = t_214;
switch (t_216) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_217 = { 0, { 0 } };
t_213 = ((tn_str *)&s_217);
break;
}
default: {
t_213 = v10;
break;
}
}
return t_213;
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
return (f_sinf_math(((6.2831855f) * (v0 - (0.25f)))));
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
v5 = (f_sinf_math(((6.2831855f) * (v1 - (0.5f)))));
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
v8 = (f_expf_math(((- v7) * (30.0f))));
float t_4;
uint8_t t_5 = (v7 > (0.12f));
switch (t_5) {
case INT64_C(1):
{
t_4 = ((0.6f) * (f_expf_math(((- (v7 - (0.12f))) * (22.0f)))));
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
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16324231710, t_1, v1->len);
S_scene_lights2_SkyNow t_2 = ((S_scene_lights2_SkyNow *)v1->p)[t_1];
v6 = t_2;
int32_t t_3 = v6.f4;
if ((t_3 == 0)) {
int64_t t_4 = (int64_t)1;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231712, t_5, v2->len);
S_scene_lights2_SkyLight t_6 = ((S_scene_lights2_SkyLight *)v2->p)[t_5];
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231712, t_4, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_4] = t_6;
v6.f4 = 1;
}
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231715, t_7, v2->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231717, t_15, v2->len);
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
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231718, t_21, v2->len);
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
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231727, t_31, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_31] = v7;
v8 = v7;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231730, t_32, v2->len);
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
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231733, t_39, v2->len);
S_vec3 t_40 = ((S_scene_lights2_SkyLight *)v2->p)[t_39].f0;
v8.f0 = t_40;
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231734, t_41, v2->len);
float t_42 = ((S_scene_lights2_SkyLight *)v2->p)[t_41].f1;
v8.f1 = t_42;
int64_t t_43 = (int64_t)0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231735, t_43, v2->len);
S_vec3 t_44 = ((S_scene_lights2_SkyLight *)v2->p)[t_43].f2;
v8.f2 = t_44;
int64_t t_45 = (int64_t)0;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231736, t_45, v2->len);
S_vec3 t_46 = ((S_scene_lights2_SkyLight *)v2->p)[t_45].f3;
v8.f3 = t_46;
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231737, t_47, v2->len);
S_vec3 t_48 = ((S_scene_lights2_SkyLight *)v2->p)[t_47].f4;
v8.f4 = t_48;
int64_t t_49 = (int64_t)0;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231738, t_49, v2->len);
S_vec3 t_50 = ((S_scene_lights2_SkyLight *)v2->p)[t_49].f5;
v8.f5 = t_50;
}
v6.f0 = (0.0f);
v6.f1 = (0.0f);
v6.f5 = 0;
int64_t t_51 = (int64_t)0;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231743, t_51, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_51] = v8;
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 16324231744, t_52, v1->len);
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
if (__builtin_expect((uint64_t)t_157 >= (uint64_t)v2->len, 0)) tn_panic(1, 16324231790, t_157, v2->len);
((S_scene_lights2_SkyLight *)v2->p)[t_157] = v8;
int64_t t_158 = (int64_t)0;
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)v1->len, 0)) tn_panic(1, 16324231791, t_158, v1->len);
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
float t_1 = f__part_scene_lights(((f_sinf_math((v0 * (12.9898f)))) * (43758.547f)));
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
v8 = (f_sinf_math((v7 * (6.2831855f))));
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
v9 = (f_sinf_math((v7 * (6.2831855f))));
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
v9 = (f_sinf_math(((v4 * (9.0f)) + v5)));
v10 = (f_sinf_math(((v4 * (23.0f)) + (v5 * (1.9f)))));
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
v14 = (t_10 * (f_sinf_math((((v4 * t_11) / t_12) + v5))));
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
v12 = (f_cosf_math(v18));
float t_18 = v0.f9;
float t_19 = f__within_scene_lights(t_18, (0.02f), (1.0f));
v13 = (f_cosf_math((v18 * ((1.0f) - t_19))));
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
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v2->len; void *d_5 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_5), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_2; v7++) {
S_scene_lights2_LampPlace t_6 = ((S_scene_lights2_LampPlace *)d_3)[(int64_t)v7];
v8 = t_6;
int32_t t_7 = v8.f6;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 16324231877, t_8, l_4);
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
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_3, 0)) tn_panic(1, 16324231876, t_48, l_3);
S_scene_lights2_LampPlace t_49 = ((S_scene_lights2_LampPlace *)d_3)[t_48];
v8 = t_49;
int32_t t_50 = v8.f6;
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_4, 0)) tn_panic(1, 16324231877, t_51, l_4);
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
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_5, 0)) tn_panic(1, 16324231880, t_58, l_5);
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
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_5, 0)) tn_panic(1, 16324231894, t_90, l_5);
((S_scene_lights2_Lamp *)d_5)[t_90] = v11;
}

}

}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1) {
int32_t v2;
int32_t v3;
uint8_t v4;
int32_t v5;
uint8_t v6;
int64_t v7;
int64_t v8;
uint8_t v9;
int32_t v10;
int32_t v11;
uint8_t v12;
int64_t v13;
double v14;
tn_str * v15;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
v2 = t_2;
v3 = v1;
uint8_t t_3 = (v3 < v2);
if (t_3) {
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684508, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
t_3 = (t_5 == 45);
}
v4 = t_3;
uint8_t t_6 = (v3 < v2);
if (t_6) {
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684509, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
uint8_t t_9 = (t_8 == 45);
if (!t_9) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684509, t_10, v0->len);
int32_t t_11 = (uint8_t)v0->d[t_10];
t_9 = (t_11 == 43);
}
t_6 = t_9;
}
if (t_6) {
v3 = (v3 + 1);
}
v5 = 0;
v6 = 0;
v7 = ((int64_t)INT64_C(0));
v8 = ((int64_t)INT64_C(0));
v9 = 0;
int64_t l_12 = v0->len; void *d_12 = (void *)v0->d;
for (;;) {
if (!(v3 < v2)) break;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_12, 0)) tn_panic(1, 19377684516, t_13, l_12);
int32_t t_14 = (uint8_t)((char *)d_12)[t_13];
v10 = t_14;
uint8_t t_15 = (v10 >= 48);
if (t_15) {
t_15 = (v10 <= 57);
}
if (t_15) {
v6 = 1;
uint8_t t_16 = (v5 > 0);
if (!t_16) {
t_16 = (v10 != 48);
}
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 19377684519, 0, 0);
v5 = t_17;
}
if ((v5 <= 18)) {
v7 = ((v7 * INT64_C(10)) + (((int64_t)v10) - INT64_C(48)));
if (v9) {
v8 = (v8 - INT64_C(1));
}
} else {
if ((!v9)) {
v8 = (v8 + INT64_C(1));
}
}
} else {
uint8_t t_18 = (v10 == 46);
if (t_18) {
t_18 = (!v9);
}
if (t_18) {
v9 = 1;
} else {
break;
}
}
v3 = (v3 + 1);
}


if ((!v6)) {
S_number_prefix_Parsed t_19 = ((S_number_prefix_Parsed){ .f0 = v1, .f1 = (0.0) });
tn_release(mark); tn_del_out(dr_1); return t_19;
}
uint8_t t_20 = (v3 < v2);
if (t_20) {
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684534, t_21, v0->len);
int32_t t_22 = (uint8_t)v0->d[t_21];
uint8_t t_23 = (t_22 == 101);
if (!t_23) {
int64_t t_24 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684534, t_24, v0->len);
int32_t t_25 = (uint8_t)v0->d[t_24];
t_23 = (t_25 == 69);
}
t_20 = t_23;
}
if (t_20) {
v11 = (v3 + 1);
uint8_t t_26 = (v11 < v2);
if (t_26) {
int64_t t_27 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684536, t_27, v0->len);
int32_t t_28 = (uint8_t)v0->d[t_27];
t_26 = (t_28 == 45);
}
v12 = t_26;
uint8_t t_29 = (v11 < v2);
if (t_29) {
int64_t t_30 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684537, t_30, v0->len);
int32_t t_31 = (uint8_t)v0->d[t_30];
uint8_t t_32 = (t_31 == 45);
if (!t_32) {
int64_t t_33 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684537, t_33, v0->len);
int32_t t_34 = (uint8_t)v0->d[t_33];
t_32 = (t_34 == 43);
}
t_29 = t_32;
}
if (t_29) {
v11 = (v11 + 1);
}
uint8_t t_35 = (v11 < v2);
if (t_35) {
int64_t t_36 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684538, t_36, v0->len);
int32_t t_37 = (uint8_t)v0->d[t_36];
t_35 = (t_37 >= 48);
}
uint8_t t_38 = t_35;
if (t_38) {
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v0->len, 0)) tn_panic(1, 19377684538, t_39, v0->len);
int32_t t_40 = (uint8_t)v0->d[t_39];
t_38 = (t_40 <= 57);
}
if (t_38) {
v13 = ((int64_t)INT64_C(0));
int64_t l_41 = v0->len; void *d_41 = (void *)v0->d;
for (;;) {
uint8_t t_42 = (v11 < v2);
if (t_42) {
int64_t t_43 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_41, 0)) tn_panic(1, 19377684540, t_43, l_41);
int32_t t_44 = (uint8_t)((char *)d_41)[t_43];
t_42 = (t_44 >= 48);
}
uint8_t t_45 = t_42;
if (t_45) {
int64_t t_46 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_41, 0)) tn_panic(1, 19377684540, t_46, l_41);
int32_t t_47 = (uint8_t)((char *)d_41)[t_46];
t_45 = (t_47 <= 57);
}
if (!t_45) break;
if ((v13 < INT64_C(10000000000))) {
int64_t t_48 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_41, 0)) tn_panic(1, 19377684541, t_48, l_41);
int32_t t_49 = (uint8_t)((char *)d_41)[t_48];
v13 = ((v13 * INT64_C(10)) + (((int64_t)t_49) - INT64_C(48)));
}
v11 = (v11 + 1);
}


int64_t t_50;
uint8_t t_51 = v12;
switch (t_51) {
case INT64_C(1):
{
t_50 = (- v13);
break;
}
default: {
t_50 = v13;
break;
}
}
v8 = (v8 + t_50);
v3 = v11;
}
}
v14 = (0.0);
if ((v7 == INT64_C(0))) {
} else {
uint8_t t_52 = (v5 <= 15);
if (t_52) {
t_52 = (v8 >= INT64_C(-22));
}
uint8_t t_53 = t_52;
if (t_53) {
t_53 = (v8 <= INT64_C(22));
}
if (t_53) {
double t_54;
uint8_t t_55 = (v8 < INT64_C(0));
switch (t_55) {
case INT64_C(1):
{
S_0globals * t_56 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_57 = t_56->f262;
int64_t t_58 = (- v8);
if (__builtin_expect((int32_t)t_58 != t_58, 0)) tn_panic(17, 19377684551, t_58, 4);
int64_t t_59 = (int64_t)((int32_t)t_58);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_57->len, 0)) tn_panic(1, 19377684551, t_59, t_57->len);
double t_60 = ((double *)t_57->p)[t_59];
t_54 = (((double)v7) / t_60);
break;
}
default: {
S_0globals * t_61 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_62 = t_61->f262;
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 19377684551, v8, 4);
int64_t t_63 = (int64_t)((int32_t)v8);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 19377684551, t_63, t_62->len);
double t_64 = ((double *)t_62->p)[t_63];
t_54 = (((double)v7) * t_64);
break;
}
}
v14 = t_54;
} else {
tn_str * t_65 = tn_slice(v0, v1, (int64_t)v3, 19377684553);
v15 = t_65;
uint8_t t_66 = tn_is_float(v15, 19377684554);
if (t_66) {
double t_67 = tn_parse_float(v15, 19377684554);
v14 = t_67;
} else {
double t_68;
uint8_t t_69 = (v8 > INT64_C(0));
switch (t_69) {
case INT64_C(1):
{
t_68 = ((double)INFINITY);
break;
}
default: {
t_68 = (0.0);
break;
}
}
v14 = t_68;
}
double t_70 = fabs(v14);
v14 = t_70;
}
}
double t_71;
uint8_t t_72 = v4;
switch (t_72) {
case INT64_C(1):
{
t_71 = (- v14);
break;
}
default: {
t_71 = v14;
break;
}
}
S_number_prefix_Parsed t_73 = ((S_number_prefix_Parsed){ .f0 = v3, .f1 = t_71 });
tn_release(mark); tn_del_out(dr_1); return t_73;
}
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 21323841564, t_6, t_4->len);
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
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 21323841566, 0, 0);
v4 = t_9;
int32_t t_10 = v2;
{
for (v5 = 0; v5 < t_10; v5++) {
tn_arr * t_11 = v0->f2;
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 21323841568, t_12, t_11->len);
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
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_20->len, 0)) tn_panic(1, 21323841569, t_22, t_20->len);
int32_t t_23 = ((tn_u8 *)t_20->p)[t_22];
int32_t t_24 = v6.f2;
int32_t t_25 = v6.f1;
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(t_24, t_25, &t_26), 0)) tn_panic(217, 21323841569, 0, 0);
int64_t t_27 = f__mark_view_fields(t_23, t_26);
t_14 = t_27;
break;
}
}
v3 = (v3 | t_14);
tn_arr * t_28 = v0->f2;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_29), 0)) tn_panic(217, 21323841570, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 21323841570, t_30, t_28->len);
S_game_data_TextSpot t_31 = ((S_game_data_TextSpot *)t_28->p)[t_30];
v7 = t_31;
int32_t t_32;
int32_t t_33 = v7.f0;
uint8_t t_34 = (t_33 < 4);
switch (t_34) {
case INT64_C(1):
{
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_35), 0)) tn_panic(217, 21323841571, 0, 0);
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
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_40), 0)) tn_panic(217, 21323841571, 0, 0);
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
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 1, &t_43), 0)) tn_panic(217, 21323841573, 0, 0);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 21323841577, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v2->len;
v4 = t_4;
int32_t t_5 = v3.f2;
int32_t t_6 = v3.f1;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 21323841579, 0, 0);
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
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 21323841579, t_14, t_12->len);
int32_t t_15 = ((tn_u8 *)t_12->p)[t_14];
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 21323841579, t_16, v2->len);
int32_t t_17 = (uint8_t)v2->d[t_16];
t_11 = (t_15 == t_17);
}
t_8 = t_11;
}
uint8_t t_18 = t_8;
if (t_18) {
uint8_t t_19 = f_says_game_rows(v0, v1, v2);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 21323841584, t_3, v1->len);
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
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 21323841585, 0, 0);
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
int64_t l_21 = v3->len; void *d_21 = (void *)v3->p;
{
for (v6 = 0; v6 < t_20; v6++) {
int32_t t_22 = v0->f2;
if ((v5 >= t_22)) {
int32_t t_23 = v0->f1.f0;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 21323841592, 0, 0);
v4 = t_24;
v5 = 0;
}
v7 = v4;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_25), 0)) tn_panic(217, 21323841596, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_21, 0)) tn_panic(1, 21323841596, t_26, l_21);
S_game_data_TextSpot t_27 = ((S_game_data_TextSpot *)d_21)[t_26];
v8 = t_27;
int32_t t_28;
int32_t t_29 = v8.f0;
uint8_t t_30 = (t_29 < 4);
switch (t_30) {
case INT64_C(1):
{
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_31), 0)) tn_panic(217, 21323841597, 0, 0);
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
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_36), 0)) tn_panic(217, 21323841597, 0, 0);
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
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_39), 0)) tn_panic(217, 21323841603, 0, 0);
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 21323841627, t_4, t_2->len);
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
tn_enum * t_7 = tn_alloc(sizeof(V_caa9cd69_72));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_9cbc26ad_72));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_72 *)t_7)->f0 = t_6;
#else
((V_9cbc26ad_72 *)t_7)->f0 = t_6;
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
int64_t v7;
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
if ((t_4 > (140737488355327.0))) {
return ((E_51123c24){ .tag = 1 });
}
int64_t t_5 = v5.f2;
int64_t t_6 = v5.f3;
int64_t t_7 = INT64_C(2);
int64_t t_8 = v5.f3;
int64_t t_9 = ((t_5 * INT64_C(65536)) + (t_6 / t_7));
if (__builtin_expect(t_8 == 0, 0)) tn_panic(2, 124000403556, 0, 0);
if (__builtin_expect(t_8 == -1 && t_9 == INT64_MIN, 0)) tn_panic(3, 124000403556, 0, 0);
v6 = (t_9 / t_8);
int64_t t_10 = v5.f1;
uint8_t t_11 = (t_10 == INT64_C(140737488355327));
if (t_11) {
t_11 = (v6 == INT64_C(65536));
}
if (t_11) {
return ((E_51123c24){ .tag = 1 });
}
int64_t t_12 = v5.f1;
v7 = ((t_12 * INT64_C(65536)) + v6);
int64_t t_13;
uint8_t t_14 = v5.f0;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = (- v7);
break;
}
default: {
t_13 = v7;
break;
}
}
return ((E_51123c24){ .tag = 0, .v0_0 = ((S_real_Fix){ .f0 = t_13 }) });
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
		f_glow_scene_lights(q0, q1, q2, q3);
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
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			float x = f_level_scene_lights(&s0, (float)(fl_a1), (float)(fl_a2), (float)(fl_a3), (uint8_t)((fl_a4) != 0), (float)(fl_a5));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (float)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		float none;
		memset(&none, 0, sizeof none);
		return none;
	}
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
	{
		tn_lib_ok(); // a short call
		S_vec3 x = f_sun(fl_in_vec3(fl_a0), (float)(fl_a1));
		return fl_out_vec3(x);
	}
}
__attribute__((visibility("default"))) float nemi_fdg_lights_lightning(double fl_a0, float fl_a1) {
	{
		tn_lib_ok(); // a short call
		float x = f_lightning_scene_lights((double)(fl_a0), (float)(fl_a1));
		return (float)(x);
	}
}
