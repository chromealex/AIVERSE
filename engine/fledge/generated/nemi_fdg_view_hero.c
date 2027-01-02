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
typedef struct S_real_Float S_real_Float;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_game_rows_Object S_game_rows_Object;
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
typedef struct S_hero_controls_StickLook S_hero_controls_StickLook;
typedef struct S_hero_controls_StickHold S_hero_controls_StickHold;
typedef struct S_hero_controls_HeroRules S_hero_controls_HeroRules;
typedef struct S_hero_controls_HeroFrame S_hero_controls_HeroFrame;
typedef struct S_hero_controls_HeroTarget S_hero_controls_HeroTarget;
typedef struct S_hero_controls_HeroAim S_hero_controls_HeroAim;
typedef struct S_hero_controls_HeroOrder S_hero_controls_HeroOrder;
typedef struct S_hero_controls_HeroCast S_hero_controls_HeroCast;
typedef struct S_hero_controls_HeroGhost S_hero_controls_HeroGhost;
typedef struct S_hero_controls_HeroPoint S_hero_controls_HeroPoint;
typedef struct S_hero_controls_HeroButton S_hero_controls_HeroButton;
typedef struct S_hero_controls_ButtonHold S_hero_controls_ButtonHold;
typedef struct S_hero_controls_HeroSettings S_hero_controls_HeroSettings;
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
typedef struct S_vec2 S_vec2;
typedef struct S_vec3 S_vec3;
typedef struct S_0globals S_0globals;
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
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
#endif
struct S_game_rows_At { int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_At) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_At, f0) == 0, "layout");
_Static_assert(sizeof(struct S_game_rows_At) == 4, "layout");
#endif
struct S_vec2 { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f1) == 4, "layout");
_Static_assert(sizeof(struct S_vec2) == 8, "layout");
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
struct S_hero_controls_StickLook { int32_t f0; int32_t f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_StickLook) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickLook, f9) == 36, "layout");
_Static_assert(sizeof(struct S_hero_controls_StickLook) == 40, "layout");
#endif
struct S_hero_controls_StickHold { int32_t f0; float f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_StickHold) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickHold, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickHold, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickHold, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickHold, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_StickHold, f4) == 16, "layout");
_Static_assert(sizeof(struct S_hero_controls_StickHold) == 20, "layout");
#endif
struct S_hero_controls_HeroRules { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroRules) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroRules, f8) == 32, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroRules) == 36, "layout");
#endif
struct S_hero_controls_HeroFrame { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; float f13; int32_t f14; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroFrame) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroFrame, f14) == 56, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroFrame) == 60, "layout");
#endif
struct S_hero_controls_HeroTarget { int64_t f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroTarget) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroTarget, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroTarget, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroTarget, f2) == 12, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroTarget) == 16, "layout");
#endif
struct S_hero_controls_HeroAim { int64_t f0; int64_t f1; float f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroAim) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroAim, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroAim, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroAim, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroAim, f3) == 20, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroAim) == 24, "layout");
#endif
struct S_hero_controls_HeroOrder { S_hero_controls_HeroAim f0; float f1; float f2; float f3; float f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroOrder) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f8) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroOrder, f9) == 56, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroOrder) == 64, "layout");
#endif
struct S_hero_controls_HeroCast { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroCast) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroCast, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroCast, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroCast, f2) == 8, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroCast) == 12, "layout");
#endif
struct S_hero_controls_HeroGhost { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroGhost) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroGhost, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroGhost, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroGhost, f2) == 8, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroGhost) == 12, "layout");
#endif
struct S_hero_controls_HeroPoint { float f0; float f1; float f2; float f3; uint32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroPoint) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroPoint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroPoint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroPoint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroPoint, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroPoint, f4) == 16, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroPoint) == 20, "layout");
#endif
struct S_hero_controls_HeroButton { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; float f13; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroButton) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroButton, f13) == 52, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroButton) == 56, "layout");
#endif
struct S_hero_controls_ButtonHold { int32_t f0; int32_t f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_ButtonHold) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_ButtonHold, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_ButtonHold, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_ButtonHold, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_ButtonHold, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_ButtonHold, f4) == 16, "layout");
_Static_assert(sizeof(struct S_hero_controls_ButtonHold) == 20, "layout");
#endif
struct S_hero_controls_HeroSettings { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; float f9; float f10; float f11; float f12; float f13; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_controls_HeroSettings) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_controls_HeroSettings, f13) == 52, "layout");
_Static_assert(sizeof(struct S_hero_controls_HeroSettings) == 56, "layout");
#endif
struct S_number_prefix_Parsed { double f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_number_prefix_Parsed) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f0) == 8, "layout");
_Static_assert(sizeof(struct S_number_prefix_Parsed) == 16, "layout");
#endif
struct S_game_rows_Doc { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Doc) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f2) == 16, "layout");
#endif
struct S_game_rows_Object { S_game_rows_Doc * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Object) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f2) == 16, "layout");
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
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
#define x_acosf acosf
#define x_atan2f atan2f
#define x_ceilf ceilf
#define x_hypotf hypotf
extern int64_t x_llroundf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "llroundf");
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static inline S_hero_controls_StickHold f_stick_begin_view_hero(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2, S_vec2 v3);
static inline S_hero_controls_StickHold f_stick_move_view_hero(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2);
static inline S_vec2 f_stick_value_view_hero(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1);
static inline S_vec2 f_on_ground_view_hero(float v0, float v1, float v2);
static inline S_hero_controls_HeroOrder f_frame_view_hero(S_hero_controls_HeroRules v0, S_hero_controls_HeroFrame v1, tn_arr * v2, S_hero_controls_HeroAim v3);
static inline S_hero_controls_HeroCast f_cast_view_hero(float v0, float v1, float v2);
static inline S_hero_controls_HeroGhost f_flee_view_hero(S_hero_controls_HeroGhost v0, float v1, float v2, float v3, void * v4);
static tn_arr * f_picture_view_hero(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_vec2 v4, int32_t v5, float v6);
static tn_arr * f_lock_view_hero(float v0, float v1, float v2, float v3);
static void f_read_view_hero(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5, void * v6, void * v7);
static inline float f_sinf_math(float v0);
static inline float f_ceilf(float v0);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_get_game_rows(S_game_rows_Object * v0, tn_str * v1);
static S_game_rows_Object * f_below_game_rows(S_game_rows_Object * v0, tn_str * v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline float f_hypotf_hero_controls(float v0, float v1);
static inline float f_atan2f_hero_controls(float v0, float v1);
static inline float f_acosf_hero_controls(float v0);
static inline int64_t f_llroundf_hero_controls(float v0);
static inline float f__within_hero_controls(float v0, float v1, float v2);
static inline S_hero_controls_StickHold f_stick_begin_hero_controls(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2, S_vec2 v3);
static inline S_hero_controls_StickHold f_stick_move_hero_controls(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2);
static inline float f__moved_hero_controls(float v0, float v1);
static inline S_vec2 f_stick_value_hero_controls(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1);
static inline S_vec2 f_on_ground_hero_controls(float v0, float v1, float v2);
static inline int32_t f__turn_hero_controls(float v0, float v1);
static inline S_hero_controls_HeroOrder f_frame_hero_controls(S_hero_controls_HeroRules v0, S_hero_controls_HeroFrame v1, tn_arr * v2, S_hero_controls_HeroAim v3);
static inline int32_t f__picked(S_hero_controls_HeroRules v0, tn_arr * v1, float v2, float v3, int64_t v4);
static inline S_hero_controls_HeroCast f_cast_hero_controls(float v0, float v1, float v2);
static inline S_hero_controls_HeroGhost f_flee_hero_controls(S_hero_controls_HeroGhost v0, float v1, float v2, float v3, void * v4);
static inline int64_t f__color_hero_controls(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static void f__corner_hero_controls(tn_arr * v0, float v1, float v2, int64_t v3);
static void f__disc_hero_controls(tn_arr * v0, float v1, float v2, float v3, int64_t v4, float v5);
static void f__ring_hero_controls(tn_arr * v0, float v1, float v2, float v3, float v4, int64_t v5);
static void f__stick_hero_controls(tn_arr * v0, S_hero_controls_StickLook v1, S_hero_controls_StickHold v2, S_vec2 v3);
static inline int32_t f__byte_hero_controls(float v0);
static tn_arr * f_picture_hero_controls(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_vec2 v4, int32_t v5, float v6);
static tn_arr * f_lock_hero_controls(float v0, float v1, float v2, float v3);
static inline float f__number_hero_controls(S_game_rows_Doc * v0, S_game_rows_At v1, float v2);
static inline S_hero_controls_StickLook f__stick_of(S_game_rows_Doc * v0, S_game_rows_At v1, S_hero_controls_StickLook v2);
static inline S_vec2 f__pair_hero_controls(S_game_rows_Doc * v0, S_game_rows_At v1, S_vec2 v2);
static void f_read_hero_controls(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4, void * v5, void * v6);
static inline int64_t f__whole_hero_controls(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec2 f_shader_new_vec2_float_float(float v0, float v1);
static inline S_hero_controls_StickHold f_stick_begin_view_hero(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2, S_vec2 v3) {
S_hero_controls_StickHold t_1 = f_stick_begin_hero_controls(v0, v1, v2, v3);
return t_1;
}
static inline S_hero_controls_StickHold f_stick_move_view_hero(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2) {
S_hero_controls_StickHold t_1 = f_stick_move_hero_controls(v0, v1, v2);
return t_1;
}
static inline S_vec2 f_stick_value_view_hero(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1) {
S_vec2 t_1 = f_stick_value_hero_controls(v0, v1);
return t_1;
}
static inline S_vec2 f_on_ground_view_hero(float v0, float v1, float v2) {
S_vec2 t_1 = f_on_ground_hero_controls(v0, v1, v2);
return t_1;
}
static inline S_hero_controls_HeroOrder f_frame_view_hero(S_hero_controls_HeroRules v0, S_hero_controls_HeroFrame v1, tn_arr * v2, S_hero_controls_HeroAim v3) {
S_hero_controls_HeroOrder t_1 = f_frame_hero_controls(v0, v1, v2, v3);
return t_1;
}
static inline S_hero_controls_HeroCast f_cast_view_hero(float v0, float v1, float v2) {
S_hero_controls_HeroCast t_1 = f_cast_hero_controls(v0, v1, v2);
return t_1;
}
static inline S_hero_controls_HeroGhost f_flee_view_hero(S_hero_controls_HeroGhost v0, float v1, float v2, float v3, void * v4) {
S_hero_controls_HeroGhost t_1 = f_flee_hero_controls(v0, v1, v2, v3, v4);
return t_1;
}
static tn_arr * f_picture_view_hero(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_vec2 v4, int32_t v5, float v6) {
tn_arr * t_1 = f_picture_hero_controls(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_arr * f_lock_view_hero(float v0, float v1, float v2, float v3) {
tn_arr * t_1 = f_lock_hero_controls(v0, v1, v2, v3);
return t_1;
}
static void f_read_view_hero(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5, void * v6, void * v7) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
f_read_hero_controls(t_1, v2, v3, v4, v5, v6, v7);
}
static inline float f_sinf_math(float v0) { return x_sinf(v0); }
static inline float f_ceilf(float v0) { return x_ceilf(v0); }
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
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t v2;
tn_arr * v3;
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t t_1 = f__count_game_rows(v0, v1, 5);
v2 = t_1;
tn_arr * t_2 = tn_del_arr_fill(v2, &(int32_t){ 0 }, 4, 5179, 81570824267);
v3 = t_2;
tn_arr * t_3 = tn_arr_fill(v2, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824268);
v4 = t_3;
int32_t t_4 = v1.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 81570824269, 0, 0);
v5 = t_5;
int32_t t_6 = v2;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_6; v6++) {
int64_t t_9 = (int64_t)v6;
((int32_t *)d_7)[t_9] = v5;
int64_t t_10 = (int64_t)v6;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_11), 0)) tn_panic(217, 81570824272, 0, 0);
((S_game_rows_At *)d_8)[t_10] = ((S_game_rows_At){ .f0 = t_11 });
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_12), 0)) tn_panic(217, 81570824273, 0, 0);
int32_t t_13 = f_after_game_rows(v0, t_12);
v5 = t_13;
}
} else {
for (v6 = 0; v6 < t_6; v6++) {
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824271, t_14, l_7);
((int32_t *)d_7)[t_14] = v5;
int64_t t_15 = (int64_t)v6;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 81570824272, 0, 0);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824272, t_15, l_8);
((S_game_rows_At *)d_8)[t_15] = ((S_game_rows_At){ .f0 = t_16 });
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 81570824273, 0, 0);
int32_t t_18 = f_after_game_rows(v0, t_17);
v5 = t_18;
}

}

S_game_rows_Object * t_19 = tn_alloc(sizeof(S_game_rows_Object));
t_19->f0 = v0;
t_19->f1 = v3;
t_19->f2 = v4;
return t_19;
}
static inline S_game_rows_At f_get_game_rows(S_game_rows_Object * v0, tn_str * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
S_game_data_TextSpot v5;
S_game_rows_Doc * t_1 = v0->f0;
tn_arr * t_2 = t_1->f2;
v2 = t_2;
int32_t t_3 = v1->len;
v3 = t_3;
tn_arr * t_4 = v0->f1;
int32_t t_5 = t_4->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->d;
tn_arr *r_9 = v0->f1; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
tn_arr *r_10 = v0->f1; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_9) && tn_fits(INT64_C(0), 0, t_6, l_10) && tn_fits(INT64_C(0), 0, t_6, l_11), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) {
int32_t t_12 = ((int32_t *)d_9)[(int64_t)v4];
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824282, t_13, l_7);
S_game_data_TextSpot t_14 = ((S_game_data_TextSpot *)d_7)[t_13];
v5 = t_14;
int32_t t_15 = v5.f2;
int32_t t_16 = v5.f1;
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_15, t_16, &t_17), 0)) tn_panic(217, 81570824283, 0, 0);
uint8_t t_18 = (t_17 == v3);
if (t_18) {
uint8_t t_19 = (v3 == 0);
if (!t_19) {
tn_arr * t_20;
int32_t t_21 = v5.f3;
uint8_t t_22 = (t_21 > 0);
switch (t_22) {
case INT64_C(1):
{
S_game_rows_Doc * t_23 = v0->f0;
tn_arr * t_24 = t_23->f1;
t_20 = t_24;
break;
}
default: {
S_game_rows_Doc * t_25 = v0->f0;
tn_arr * t_26 = t_25->f0;
t_20 = t_26;
break;
}
}
int32_t t_27 = v5.f1;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_20->len, 0)) tn_panic(1, 81570824283, t_28, t_20->len);
int32_t t_29 = ((tn_u8 *)t_20->p)[t_28];
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824283, t_30, l_8);
int32_t t_31 = (uint8_t)((char *)d_8)[t_30];
t_19 = (t_29 == t_31);
}
t_18 = t_19;
}
uint8_t t_32 = t_18;
if (t_32) {
S_game_rows_Doc * t_33 = v0->f0;
int32_t t_34 = ((int32_t *)d_10)[(int64_t)v4];
uint8_t t_35 = f_says_game_rows(t_33, t_34, v1);
t_32 = t_35;
}
if (t_32) {
S_game_rows_At t_36 = ((S_game_rows_At *)d_11)[(int64_t)v4];
return t_36;
}
}
} else {
for (v4 = 0; v4 < t_6; v4++) {
tn_arr * t_37 = v0->f1;
int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 81570824282, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824282, t_40, l_7);
S_game_data_TextSpot t_41 = ((S_game_data_TextSpot *)d_7)[t_40];
v5 = t_41;
int32_t t_42 = v5.f2;
int32_t t_43 = v5.f1;
int32_t t_44; if (__builtin_expect(__builtin_sub_overflow(t_42, t_43, &t_44), 0)) tn_panic(217, 81570824283, 0, 0);
uint8_t t_45 = (t_44 == v3);
if (t_45) {
uint8_t t_46 = (v3 == 0);
if (!t_46) {
tn_arr * t_47;
int32_t t_48 = v5.f3;
uint8_t t_49 = (t_48 > 0);
switch (t_49) {
case INT64_C(1):
{
S_game_rows_Doc * t_50 = v0->f0;
tn_arr * t_51 = t_50->f1;
t_47 = t_51;
break;
}
default: {
S_game_rows_Doc * t_52 = v0->f0;
tn_arr * t_53 = t_52->f0;
t_47 = t_53;
break;
}
}
int32_t t_54 = v5.f1;
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_47->len, 0)) tn_panic(1, 81570824283, t_55, t_47->len);
int32_t t_56 = ((tn_u8 *)t_47->p)[t_55];
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824283, t_57, l_8);
int32_t t_58 = (uint8_t)((char *)d_8)[t_57];
t_46 = (t_56 == t_58);
}
t_45 = t_46;
}
uint8_t t_59 = t_45;
if (t_59) {
S_game_rows_Doc * t_60 = v0->f0;
tn_arr * t_61 = v0->f1;
int64_t t_62 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 81570824283, t_62, t_61->len);
int32_t t_63 = ((int32_t *)t_61->p)[t_62];
uint8_t t_64 = f_says_game_rows(t_60, t_63, v1);
t_59 = t_64;
}
if (t_59) {
tn_arr * t_65 = v0->f2;
int64_t t_66 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 81570824283, t_66, t_65->len);
S_game_rows_At t_67 = ((S_game_rows_At *)t_65->p)[t_66];
return t_67;
}
}

}

return ((S_game_rows_At){ .f0 = (-1) });
}
static S_game_rows_Object * f_below_game_rows(S_game_rows_Object * v0, tn_str * v1) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_get_game_rows(v0, v1);
S_game_rows_Object * t_3 = f_object_of(t_1, t_2);
return t_3;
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
static inline float f_hypotf_hero_controls(float v0, float v1) { return x_hypotf(v0, v1); }
static inline float f_atan2f_hero_controls(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_acosf_hero_controls(float v0) { return x_acosf(v0); }
static inline int64_t f_llroundf_hero_controls(float v0) { return x_llroundf(v0); }
static inline float f__within_hero_controls(float v0, float v1, float v2) {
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
static inline S_hero_controls_StickHold f_stick_begin_hero_controls(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2, S_vec2 v3) {
float v4;
float v5;
int32_t t_1 = v0.f0;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int32_t t_3 = v1.f0;
t_2 = (t_3 != 0);
}
uint8_t t_4 = t_2;
if (!t_4) {
float t_5 = v3.f0;
t_4 = (t_5 <= (0.0f));
}
uint8_t t_6 = t_4;
if (!t_6) {
float t_7 = v3.f1;
t_6 = (t_7 <= (0.0f));
}
if (t_6) {
return v1;
}
int32_t t_8 = v0.f1;
if ((t_8 != 0)) {
float t_9 = v2.f0;
float t_10 = v0.f4;
float t_11 = v3.f0;
uint8_t t_12 = ((uint8_t)tn_lt_f32(t_9, (t_10 * t_11)));
if (!t_12) {
float t_13 = v2.f0;
float t_14 = v0.f6;
float t_15 = v3.f0;
t_12 = ((uint8_t)tn_lt_f32((t_14 * t_15), t_13));
}
uint8_t t_16 = t_12;
if (!t_16) {
float t_17 = v2.f1;
float t_18 = v0.f5;
float t_19 = v3.f1;
t_16 = ((uint8_t)tn_lt_f32(t_17, (t_18 * t_19)));
}
uint8_t t_20 = t_16;
if (!t_20) {
float t_21 = v2.f1;
float t_22 = v0.f7;
float t_23 = v3.f1;
t_20 = ((uint8_t)tn_lt_f32((t_22 * t_23), t_21));
}
if (t_20) {
return v1;
}
float t_24 = v2.f0;
float t_25 = v2.f1;
return ((S_hero_controls_StickHold){ .f0 = 1, .f1 = t_24, .f2 = t_25, .f3 = (0.0f), .f4 = (0.0f) });
}
float t_26 = v0.f8;
float t_27 = v3.f0;
v4 = (t_26 * t_27);
float t_28 = v0.f9;
float t_29 = v3.f1;
v5 = (t_28 * t_29);
float t_30 = v2.f0;
float t_31 = v2.f1;
float t_32 = f_hypotf_hero_controls((t_30 - v4), (t_31 - v5));
float t_33 = v0.f2;
if (((uint8_t)tn_lt_f32((t_33 * (1.6f)), t_32))) {
return v1;
}
float t_34 = v2.f0;
float t_35 = v2.f1;
return ((S_hero_controls_StickHold){ .f0 = 1, .f1 = v4, .f2 = v5, .f3 = (t_34 - v4), .f4 = (t_35 - v5) });
}
static inline S_hero_controls_StickHold f_stick_move_hero_controls(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1, S_vec2 v2) {
S_hero_controls_StickHold v3;
float v4;
float v5;
v3 = v1;
float t_1 = v2.f0;
float t_2 = v3.f1;
v3.f3 = (t_1 - t_2);
float t_3 = v2.f1;
float t_4 = v3.f2;
v3.f4 = (t_3 - t_4);
float t_5 = v3.f3;
float t_6 = v3.f4;
float t_7 = f_hypotf_hero_controls(t_5, t_6);
v4 = t_7;
int32_t t_8 = v0.f1;
uint8_t t_9 = (t_8 != 0);
if (t_9) {
float t_10 = v0.f2;
t_9 = ((uint8_t)tn_lt_f32((t_10 * (1.5f)), v4));
}
if (t_9) {
float t_11 = v0.f2;
v5 = ((v4 - t_11) / v4);
float t_12 = v3.f1;
float t_13 = v3.f3;
v3.f1 = (t_12 + (t_13 * v5));
float t_14 = v3.f2;
float t_15 = v3.f4;
v3.f2 = (t_14 + (t_15 * v5));
float t_16 = v2.f0;
float t_17 = v3.f1;
v3.f3 = (t_16 - t_17);
float t_18 = v2.f1;
float t_19 = v3.f2;
v3.f4 = (t_18 - t_19);
}
return v3;
}
static inline float f__moved_hero_controls(float v0, float v1) {
int64_t v2;
int64_t v3;
int64_t t_1 = tn_f2i((v0 * (1000.0f)));
int64_t t_2 = INT64_C(1000);
int64_t t_3 = t_2 < t_1 ? t_2 : t_1;
v2 = t_3;
int64_t t_4 = tn_f2i((v1 * (1000.0f)));
int64_t t_5 = INT64_C(0);
int64_t t_6 = t_5 > t_4 ? t_5 : t_4;
int64_t t_7 = INT64_C(999);
int64_t t_8 = t_7 < t_6 ? t_7 : t_6;
v3 = t_8;
float t_9;
uint8_t t_10 = (v2 <= v3);
switch (t_10) {
case INT64_C(1):
{
t_9 = (0.0f);
break;
}
default: {
int64_t t_11 = ((v2 - v3) * INT64_C(1000));
int64_t t_12 = (INT64_C(1000) - v3);
t_9 = (((float)(t_11 / t_12)) / (1000.0f));
break;
}
}
return t_9;
}
static inline S_vec2 f_stick_value_hero_controls(S_hero_controls_StickLook v0, S_hero_controls_StickHold v1) {
float v2;
float v3;
int32_t t_1 = v1.f0;
if ((t_1 == 0)) {
S_vec2 t_2 = f_shader_new_vec2_float_float((0.0f), (0.0f));
return t_2;
}
float t_3 = v1.f3;
float t_4 = v1.f4;
float t_5 = f_hypotf_hero_controls(t_3, t_4);
v2 = t_5;
if ((v2 <= (0.0f))) {
S_vec2 t_6 = f_shader_new_vec2_float_float((0.0f), (0.0f));
return t_6;
}
float t_7 = v0.f2;
float t_8 = tn_min_f32((1.0f), (v2 / t_7));
float t_9 = v0.f3;
float t_10 = f__moved_hero_controls(t_8, t_9);
v3 = (t_10 / v2);
float t_11 = v1.f3;
float t_12 = v1.f4;
S_vec2 t_13 = f_shader_new_vec2_float_float((t_11 * v3), (t_12 * v3));
return t_13;
}
static inline S_vec2 f_on_ground_hero_controls(float v0, float v1, float v2) {
float v3;
float v4;
v3 = (f_sin2f(v2));
v4 = (f_cos2f(v2));
S_vec2 t_1 = f_shader_new_vec2_float_float(((v4 * v0) - ((- v3) * v1)), (((- v3) * v0) - ((- v4) * v1)));
return t_1;
}
static inline int32_t f__turn_hero_controls(float v0, float v1) {
float v2;
float t_1 = f_atan2f_hero_controls(v0, v1);
v2 = (t_1 / ((2.0f) * (3.1415927f)));
if (((uint8_t)tn_lt_f32(v2, (0.0f)))) {
v2 = (v2 + (1.0f));
}
int64_t t_2 = f_llroundf_hero_controls((v2 * (65536.0f)));
return ((int32_t)(t_2 & INT64_C(65535)));
}
static inline S_hero_controls_HeroOrder f_frame_hero_controls(S_hero_controls_HeroRules v0, S_hero_controls_HeroFrame v1, tn_arr * v2, S_hero_controls_HeroAim v3) {
S_hero_controls_HeroAim v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
S_vec2 v11;
float v12;
float v13;
float v14;
uint8_t v15;
float v16;
float v17;
uint8_t v18;
S_vec2 v19;
int64_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
uint8_t v24;
int32_t v25;
int32_t v26;
float v27;
v4 = v3;
float t_1 = v1.f2;
v5 = t_1;
float t_2 = v1.f3;
v6 = t_2;
uint8_t t_3 = (v5 == (0.0f));
if (t_3) {
t_3 = (v6 == (0.0f));
}
if (t_3) {
float t_4 = v1.f6;
float t_5 = v1.f7;
float t_6 = f_hypotf_hero_controls(t_4, t_5);
v7 = t_6;
if (((uint8_t)tn_lt_f32((0.0f), v7))) {
float t_7 = tn_min_f32((1.0f), v7);
float t_8 = v0.f0;
float t_9 = f__moved_hero_controls(t_7, t_8);
v8 = t_9;
float t_10 = v1.f6;
v5 = ((t_10 / v7) * v8);
float t_11 = v1.f7;
v6 = ((t_11 / v7) * v8);
}
}
uint8_t t_12 = (v5 == (0.0f));
if (t_12) {
t_12 = (v6 == (0.0f));
}
if (t_12) {
float t_13 = v1.f10;
v5 = t_13;
float t_14 = v1.f11;
v6 = t_14;
float t_15 = f_hypotf_hero_controls(v5, v6);
v9 = t_15;
if (((uint8_t)tn_lt_f32((0.0f), v9))) {
v5 = (v5 / v9);
v6 = (v6 / v9);
}
}
float t_16 = f_hypotf_hero_controls(v5, v6);
float t_17 = tn_min_f32((1.0f), t_16);
v10 = t_17;
float t_18;
int32_t t_19 = v0.f7;
uint8_t t_20 = (t_19 != 0);
switch (t_20) {
case INT64_C(1):
{
t_18 = (0.0f);
break;
}
default: {
float t_21 = v1.f1;
t_18 = t_21;
break;
}
}
S_vec2 t_22 = f_on_ground_hero_controls(v5, v6, t_18);
v11 = t_22;
float t_23 = v11.f0;
float t_24 = v11.f1;
float t_25 = f_hypotf_hero_controls(t_23, t_24);
v12 = t_25;
float t_26 = v1.f4;
v13 = t_26;
float t_27 = v1.f5;
v14 = t_27;
int32_t t_28 = v0.f4;
v15 = (t_28 != 0);
uint8_t t_29 = (v13 == (0.0f));
if (t_29) {
t_29 = (v14 == (0.0f));
}
if (t_29) {
v15 = 0;
float t_30 = v1.f8;
float t_31 = v1.f9;
float t_32 = f_hypotf_hero_controls(t_30, t_31);
float t_33 = v0.f0;
if (((uint8_t)tn_lt_f32(t_33, t_32))) {
float t_34 = v1.f8;
v13 = t_34;
float t_35 = v1.f9;
v14 = t_35;
int32_t t_36 = v0.f5;
v15 = (t_36 != 0);
}
}
v16 = (0.0f);
v17 = (0.0f);
v18 = 0;
uint8_t t_37 = (v13 != (0.0f));
if (!t_37) {
t_37 = (v14 != (0.0f));
}
if (t_37) {
float t_38 = v1.f1;
S_vec2 t_39 = f_on_ground_hero_controls(v13, v14, t_38);
v19 = t_39;
float t_40 = v19.f0;
v16 = t_40;
float t_41 = v19.f1;
v17 = t_41;
v18 = 1;
} else {
int32_t t_42 = v0.f8;
uint8_t t_43 = (t_42 != 0);
if (t_43) {
float t_44 = v1.f12;
uint8_t t_45 = (t_44 != (0.0f));
if (!t_45) {
float t_46 = v1.f13;
t_45 = (t_46 != (0.0f));
}
t_43 = t_45;
}
if (t_43) {
float t_47 = v1.f12;
v16 = t_47;
float t_48 = v1.f13;
v17 = t_48;
v18 = 1;
int32_t t_49 = v0.f6;
v15 = (t_49 != 0);
}
}
int64_t t_50 = v4.f0;
v20 = t_50;
v4.f0 = INT64_C(0);
uint8_t t_51 = v18;
if (t_51) {
t_51 = v15;
}
uint8_t t_52 = t_51;
if (t_52) {
int32_t t_53 = v2->len;
t_52 = (t_53 > 0);
}
if (t_52) {
int32_t t_54 = f__picked(v0, v2, v16, v17, v20);
v21 = t_54;
if ((v21 >= 0)) {
int64_t t_55 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904760, t_55, v2->len);
float t_56 = ((S_hero_controls_HeroTarget *)v2->p)[t_55].f1;
v16 = t_56;
int64_t t_57 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904761, t_57, v2->len);
float t_58 = ((S_hero_controls_HeroTarget *)v2->p)[t_57].f2;
v17 = t_58;
int64_t t_59 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904762, t_59, v2->len);
int64_t t_60 = ((S_hero_controls_HeroTarget *)v2->p)[t_59].f0;
v4.f0 = t_60;
}
v4.f2 = (0.0f);
}
int32_t t_61 = v4.f3;
if ((t_61 != 0)) {
v4.f3 = 0;
v22 = (-1);
int32_t t_62 = v2->len;
int32_t t_63 = t_62;
int64_t l_64 = v2->len; void *d_64 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_63, l_64), 1), 1, 1.0)) {
for (v23 = 0; v23 < t_63; v23++) {
uint8_t t_65 = (v22 < 0);
if (!t_65) {
int64_t t_66 = (int64_t)v23;
float t_67 = ((S_hero_controls_HeroTarget *)d_64)[t_66].f1;
int64_t t_68 = (int64_t)v23;
float t_69 = ((S_hero_controls_HeroTarget *)d_64)[t_68].f2;
float t_70 = f_hypotf_hero_controls(t_67, t_69);
int64_t t_71 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_64, 0)) tn_panic(1, 16122904770, t_71, l_64);
float t_72 = ((S_hero_controls_HeroTarget *)d_64)[t_71].f1;
int64_t t_73 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_64, 0)) tn_panic(1, 16122904770, t_73, l_64);
float t_74 = ((S_hero_controls_HeroTarget *)d_64)[t_73].f2;
float t_75 = f_hypotf_hero_controls(t_72, t_74);
t_65 = ((uint8_t)tn_lt_f32(t_70, t_75));
}
if (t_65) {
v22 = v23;
}
}
} else {
for (v23 = 0; v23 < t_63; v23++) {
uint8_t t_76 = (v22 < 0);
if (!t_76) {
int64_t t_77 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_64, 0)) tn_panic(1, 16122904770, t_77, l_64);
float t_78 = ((S_hero_controls_HeroTarget *)d_64)[t_77].f1;
int64_t t_79 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_64, 0)) tn_panic(1, 16122904770, t_79, l_64);
float t_80 = ((S_hero_controls_HeroTarget *)d_64)[t_79].f2;
float t_81 = f_hypotf_hero_controls(t_78, t_80);
int64_t t_82 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_64, 0)) tn_panic(1, 16122904770, t_82, l_64);
float t_83 = ((S_hero_controls_HeroTarget *)d_64)[t_82].f1;
int64_t t_84 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_64, 0)) tn_panic(1, 16122904770, t_84, l_64);
float t_85 = ((S_hero_controls_HeroTarget *)d_64)[t_84].f2;
float t_86 = f_hypotf_hero_controls(t_83, t_85);
t_76 = ((uint8_t)tn_lt_f32(t_81, t_86));
}
if (t_76) {
v22 = v23;
}
}

}

if ((v22 >= 0)) {
int64_t t_87 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904773, t_87, v2->len);
int64_t t_88 = ((S_hero_controls_HeroTarget *)v2->p)[t_87].f0;
v4.f1 = t_88;
float t_89 = v1.f0;
float t_90 = v0.f3;
v4.f2 = (t_89 + t_90);
}
}
int32_t t_91 = v1.f14;
v24 = (t_91 != 0);
uint8_t t_92 = (!v18);
if (t_92) {
float t_93 = v4.f2;
float t_94 = v1.f0;
t_92 = ((uint8_t)tn_lt_f32(t_94, t_93));
}
if (t_92) {
v25 = (-1);
int32_t t_95 = v2->len;
int32_t t_96 = t_95;
int64_t l_97 = v2->len; void *d_97 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_96, l_97), 1), 1, 1.0)) {
for (v26 = 0; v26 < t_96; v26++) {
int64_t t_98 = (int64_t)v26;
int64_t t_99 = ((S_hero_controls_HeroTarget *)d_97)[t_98].f0;
int64_t t_100 = v4.f1;
if ((t_99 == t_100)) {
v25 = v26;
}
}
} else {
for (v26 = 0; v26 < t_96; v26++) {
int64_t t_101 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_97, 0)) tn_panic(1, 16122904780, t_101, l_97);
int64_t t_102 = ((S_hero_controls_HeroTarget *)d_97)[t_101].f0;
int64_t t_103 = v4.f1;
if ((t_102 == t_103)) {
v25 = v26;
}
}

}

if ((v25 >= 0)) {
int64_t t_104 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904782, t_104, v2->len);
float t_105 = ((S_hero_controls_HeroTarget *)v2->p)[t_104].f1;
v16 = t_105;
int64_t t_106 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904783, t_106, v2->len);
float t_107 = ((S_hero_controls_HeroTarget *)v2->p)[t_106].f2;
v17 = t_107;
v18 = 1;
v24 = 1;
int64_t t_108 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904786, t_108, v2->len);
int64_t t_109 = ((S_hero_controls_HeroTarget *)v2->p)[t_108].f0;
v4.f0 = t_109;
} else {
v4.f2 = (0.0f);
}
}
float t_110 = f_hypotf_hero_controls(v16, v17);
v27 = t_110;
float t_111;
uint8_t t_112 = ((uint8_t)tn_lt_f32((0.0f), v12));
switch (t_112) {
case INT64_C(1):
{
float t_113 = v11.f0;
t_111 = ((t_113 / v12) * v10);
break;
}
default: {
t_111 = (0.0f);
break;
}
}
float t_114;
uint8_t t_115 = ((uint8_t)tn_lt_f32((0.0f), v12));
switch (t_115) {
case INT64_C(1):
{
float t_116 = v11.f1;
t_114 = ((t_116 / v12) * v10);
break;
}
default: {
t_114 = (0.0f);
break;
}
}
float t_117;
uint8_t t_118 = ((uint8_t)tn_lt_f32((0.0f), v27));
switch (t_118) {
case INT64_C(1):
{
t_117 = (v16 / v27);
break;
}
default: {
t_117 = (0.0f);
break;
}
}
float t_119;
uint8_t t_120 = ((uint8_t)tn_lt_f32((0.0f), v27));
switch (t_120) {
case INT64_C(1):
{
t_119 = (v17 / v27);
break;
}
default: {
t_119 = (0.0f);
break;
}
}
float t_121 = v11.f0;
float t_122 = v11.f1;
int32_t t_123 = f__turn_hero_controls(t_121, t_122);
int64_t t_124 = f_llroundf_hero_controls((v10 * (1000.0f)));
if (__builtin_expect((int32_t)t_124 != t_124, 0)) tn_panic(17, 16122904792, t_124, 4);
int32_t t_125;
uint8_t t_126 = v18;
switch (t_126) {
case INT64_C(1):
{
int32_t t_127 = f__turn_hero_controls(v16, v17);
t_125 = t_127;
break;
}
default: {
t_125 = 0;
break;
}
}
int32_t t_128;
uint8_t t_129 = v18;
switch (t_129) {
case INT64_C(1):
{
t_128 = 1;
break;
}
default: {
t_128 = 0;
break;
}
}
int32_t t_130;
uint8_t t_131 = v24;
switch (t_131) {
case INT64_C(1):
{
t_130 = 1;
break;
}
default: {
t_130 = 0;
break;
}
}
S_hero_controls_HeroOrder t_132 = (S_hero_controls_HeroOrder){ .f0 = v4, .f1 = t_111, .f2 = t_114, .f3 = t_117, .f4 = t_119, .f5 = t_123, .f6 = ((int32_t)t_124), .f7 = t_125, .f8 = t_128, .f9 = t_130 };
return t_132;
}
static inline int32_t f__picked(S_hero_controls_HeroRules v0, tn_arr * v1, float v2, float v3, int64_t v4) {
float v5;
float v6;
float v7;
S_hero_controls_HeroTarget v8;
int32_t v9;
int32_t v10;
S_hero_controls_HeroTarget v11;
float v12;
float v13;
float v14;
float t_1 = f_hypotf_hero_controls(v2, v3);
v5 = t_1;
v6 = (1000000000.0f);
v7 = (0.001f);
tn_arr * t_2 = v1;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) {
v8 = ((S_hero_controls_HeroTarget *)t_2->p)[it_2];
float t_4 = v8.f1;
float t_5 = v8.f2;
float t_6 = f_hypotf_hero_controls(t_4, t_5);
float t_7 = tn_max_f32(v7, t_6);
v7 = t_7;
}


v9 = (-1);
int32_t t_8 = v1->len;
int32_t t_9 = t_8;
int64_t l_10 = v1->len; void *d_10 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_9, l_10), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_9; v10++) {
S_hero_controls_HeroTarget t_11 = ((S_hero_controls_HeroTarget *)d_10)[(int64_t)v10];
v11 = t_11;
float t_12 = v11.f1;
float t_13 = v11.f2;
float t_14 = f_hypotf_hero_controls(t_12, t_13);
v12 = t_14;
uint8_t t_15 = (v12 <= (0.0001f));
if (!t_15) {
t_15 = (v5 <= (0.0f));
}
if (t_15) {
continue;
}
float t_16 = v11.f1;
float t_17 = v11.f2;
float t_18 = f__within_hero_controls((((t_16 * v2) + (t_17 * v3)) / (v12 * v5)), (-1.0f), (1.0f));
float t_19 = f_acosf_hero_controls(t_18);
v13 = ((t_19 * (180.0f)) / (3.1415927f));
float t_20 = v0.f1;
float t_21;
int64_t t_22 = v11.f0;
uint8_t t_23 = (t_22 == v4);
switch (t_23) {
case INT64_C(1):
{
float t_24 = v0.f2;
t_21 = t_24;
break;
}
default: {
t_21 = (1.0f);
break;
}
}
if (((uint8_t)tn_lt_f32((t_20 * t_21), v13))) {
continue;
}
float t_25 = v0.f1;
float t_26;
int64_t t_27 = v11.f0;
uint8_t t_28 = (t_27 == v4);
switch (t_28) {
case INT64_C(1):
{
t_26 = (0.25f);
break;
}
default: {
t_26 = (0.0f);
break;
}
}
v14 = (((v13 / t_25) + (((0.5f) * v12) / v7)) - t_26);
if (((uint8_t)tn_lt_f32(v14, v6))) {
v6 = v14;
v9 = v10;
}
}
} else {
for (v10 = 0; v10 < t_9; v10++) {
int64_t t_29 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_10, 0)) tn_panic(1, 16122904804, t_29, l_10);
S_hero_controls_HeroTarget t_30 = ((S_hero_controls_HeroTarget *)d_10)[t_29];
v11 = t_30;
float t_31 = v11.f1;
float t_32 = v11.f2;
float t_33 = f_hypotf_hero_controls(t_31, t_32);
v12 = t_33;
uint8_t t_34 = (v12 <= (0.0001f));
if (!t_34) {
t_34 = (v5 <= (0.0f));
}
if (t_34) {
continue;
}
float t_35 = v11.f1;
float t_36 = v11.f2;
float t_37 = f__within_hero_controls((((t_35 * v2) + (t_36 * v3)) / (v12 * v5)), (-1.0f), (1.0f));
float t_38 = f_acosf_hero_controls(t_37);
v13 = ((t_38 * (180.0f)) / (3.1415927f));
float t_39 = v0.f1;
float t_40;
int64_t t_41 = v11.f0;
uint8_t t_42 = (t_41 == v4);
switch (t_42) {
case INT64_C(1):
{
float t_43 = v0.f2;
t_40 = t_43;
break;
}
default: {
t_40 = (1.0f);
break;
}
}
if (((uint8_t)tn_lt_f32((t_39 * t_40), v13))) {
continue;
}
float t_44 = v0.f1;
float t_45;
int64_t t_46 = v11.f0;
uint8_t t_47 = (t_46 == v4);
switch (t_47) {
case INT64_C(1):
{
t_45 = (0.25f);
break;
}
default: {
t_45 = (0.0f);
break;
}
}
v14 = (((v13 / t_44) + (((0.5f) * v12) / v7)) - t_45);
if (((uint8_t)tn_lt_f32(v14, v6))) {
v6 = v14;
v9 = v10;
}
}

}

return v9;
}
static inline S_hero_controls_HeroCast f_cast_hero_controls(float v0, float v1, float v2) {
S_vec2 v3;
float v4;
S_vec2 t_1 = f_on_ground_hero_controls(v0, v1, v2);
v3 = t_1;
float t_2 = v3.f0;
float t_3 = v3.f1;
float t_4 = f_hypotf_hero_controls(t_2, t_3);
v4 = t_4;
if ((v4 <= (0.0001f))) {
return ((S_hero_controls_HeroCast){ .f0 = 0, .f1 = 0, .f2 = 0 });
}
float t_5 = v3.f0;
float t_6 = v3.f1;
int32_t t_7 = f__turn_hero_controls(t_5, t_6);
float t_8 = f__within_hero_controls(v4, (0.0f), (1.0f));
int64_t t_9 = f_llroundf_hero_controls((t_8 * (1000.0f)));
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16122904825, t_9, 4);
return ((S_hero_controls_HeroCast){ .f0 = 1, .f1 = t_7, .f2 = ((int32_t)t_9) });
}
static inline S_hero_controls_HeroGhost f_flee_hero_controls(S_hero_controls_HeroGhost v0, float v1, float v2, float v3, void * v4) {
S_hero_controls_HeroGhost v5;
float v6;
float v7;
float v8;
int32_t v9;
float v10;
int32_t v11;
v5 = v0;
float t_1 = f_hypotf_hero_controls(v1, v2);
v6 = t_1;
uint8_t t_2 = (v3 <= (0.0f));
if (!t_2) {
t_2 = (v6 <= (0.0f));
}
if (t_2) {
return v5;
}
v7 = (v1 / v6);
v8 = (v2 / v6);
int32_t t_3 = tn_f2i32((f_ceilf((v3 / (0.2f)))));
int32_t t_4 = t_3 > 1 ? t_3 : 1;
v9 = t_4;
v10 = (v3 / ((float)v9));
int32_t t_5 = v9;
{
for (v11 = 0; v11 < t_5; v11++) {
float t_6 = v5.f0;
float t_7 = v5.f1;
uint8_t t_8 = ((uint8_t (*)(void *, float, float))*(void **)v4)(v4, (t_6 + (v7 * v10)), (t_7 + (v8 * v10)));
if (t_8) {
float t_9 = v5.f0;
v5.f0 = (t_9 + (v7 * v10));
float t_10 = v5.f1;
v5.f1 = (t_10 + (v8 * v10));
float t_11 = v5.f2;
v5.f2 = (t_11 + v10);
} else {
float t_12 = v5.f0;
float t_13 = v5.f1;
uint8_t t_14 = ((uint8_t (*)(void *, float, float))*(void **)v4)(v4, (t_12 + (v7 * v10)), t_13);
if (t_14) {
float t_15 = v5.f0;
v5.f0 = (t_15 + (v7 * v10));
float t_16 = v5.f2;
float t_17 = (v7 * v10);
float t_18 = fabsf(t_17);
v5.f2 = (t_16 + t_18);
} else {
float t_19 = v5.f0;
float t_20 = v5.f1;
uint8_t t_21 = ((uint8_t (*)(void *, float, float))*(void **)v4)(v4, t_19, (t_20 + (v8 * v10)));
if (t_21) {
float t_22 = v5.f1;
v5.f1 = (t_22 + (v8 * v10));
float t_23 = v5.f2;
float t_24 = (v8 * v10);
float t_25 = fabsf(t_24);
v5.f2 = (t_23 + t_25);
} else {
break;
}
}
}
}

}

return v5;
}
static inline int64_t f__color_hero_controls(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
int64_t t_1 = ((int64_t)((uint64_t)((int64_t)((int64_t)v0)) << (24 & 63))) | ((int64_t)((uint64_t)((int64_t)((int64_t)v1)) << (16 & 63)));
return ((t_1 | ((int64_t)((uint64_t)((int64_t)((int64_t)v2)) << (8 & 63)))) | ((int64_t)((int64_t)v3)));
}
static inline void f__corner_hero_controls(tn_arr * v0, float v1, float v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 16122904877, v3, 5);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_hero_controls_HeroPoint), ks);
((S_hero_controls_HeroPoint *)v0->p)[v0->len++] = ((S_hero_controls_HeroPoint){ .f0 = v1, .f1 = v2, .f2 = (0.0f), .f3 = (0.0f), .f4 = v3 });
}
static void f__disc_hero_controls(tn_arr * v0, float v1, float v2, float v3, int64_t v4, float v5) {
int32_t v6;
float v7;
float v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = tn_f2i32((f_ceilf((v5 * (40.0f)))));
int32_t t_2 = t_1;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
{
for (v6 = 0; v6 < t_2; v6++) { tn_release(m_3); tn_del_round(dr_4);
float t_5 = tn_max_f32((0.0f), (((float)v6) / (40.0f)));
v7 = (((t_5 * (2.0f)) * (3.1415927f)) - ((3.1415927f) / (2.0f)));
float t_6 = tn_min_f32(v5, (((float)(v6 + 1)) / (40.0f)));
v8 = (((t_6 * (2.0f)) * (3.1415927f)) - ((3.1415927f) / (2.0f)));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, v1, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + ((f_cos2f(v7)) * v3)), (v2 + ((f_sin2f(v7)) * v3)), v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + ((f_cos2f(v8)) * v3)), (v2 + ((f_sin2f(v8)) * v3)), v4);
}
tn_release(m_3); tn_del_round(dr_4);
}
tn_side_exit(&sv0); tn_del_out(dr_4);
}
static void f__ring_hero_controls(tn_arr * v0, float v1, float v2, float v3, float v4, int64_t v5) {
float v6;
int32_t v7;
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v6 = (v3 - v4);
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v7 = 0; v7 < 48; v7++) { tn_release(m_1); tn_del_round(dr_2);
v8 = (((((float)v7) / (48.0f)) * (2.0f)) * (3.1415927f));
v9 = (((((float)(v7 + 1)) / (48.0f)) * (2.0f)) * (3.1415927f));
v10 = (f_cos2f(v8));
v11 = (f_sin2f(v8));
v12 = (f_cos2f(v9));
v13 = (f_sin2f(v9));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + (v10 * v6)), (v2 + (v11 * v6)), v5);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + (v10 * v3)), (v2 + (v11 * v3)), v5);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + (v12 * v3)), (v2 + (v13 * v3)), v5);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + (v10 * v6)), (v2 + (v11 * v6)), v5);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + (v12 * v3)), (v2 + (v13 * v3)), v5);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__corner_hero_controls(v0, (v1 + (v12 * v6)), (v2 + (v13 * v6)), v5);
}
tn_release(m_1); tn_del_round(dr_2);
}
tn_side_exit(&sv0); tn_del_out(dr_2);
}
static void f__stick_hero_controls(tn_arr * v0, S_hero_controls_StickLook v1, S_hero_controls_StickHold v2, S_vec2 v3) {
uint8_t v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1.f0;
if ((t_1 == 0)) {
return;
}
int32_t t_2 = v2.f0;
v4 = (t_2 != 0);
float t_3;
uint8_t t_4 = v4;
switch (t_4) {
case INT64_C(1):
{
float t_5 = v2.f1;
t_3 = t_5;
break;
}
default: {
float t_6 = v1.f8;
float t_7 = v3.f0;
t_3 = (t_6 * t_7);
break;
}
}
v5 = t_3;
float t_8;
uint8_t t_9 = v4;
switch (t_9) {
case INT64_C(1):
{
float t_10 = v2.f2;
t_8 = t_10;
break;
}
default: {
float t_11 = v1.f9;
float t_12 = v3.f1;
t_8 = (t_11 * t_12);
break;
}
}
v6 = t_8;
float t_13;
uint8_t t_14 = v4;
switch (t_14) {
case INT64_C(1):
{
float t_15 = v2.f3;
t_13 = t_15;
break;
}
default: {
t_13 = (0.0f);
break;
}
}
v7 = t_13;
float t_16;
uint8_t t_17 = v4;
switch (t_17) {
case INT64_C(1):
{
float t_18 = v2.f4;
t_16 = t_18;
break;
}
default: {
t_16 = (0.0f);
break;
}
}
v8 = t_16;
float t_19 = v1.f2;
v9 = t_19;
float t_20 = f_hypotf_hero_controls(v7, v8);
v10 = t_20;
if (((uint8_t)tn_lt_f32(v9, v10))) {
v7 = (v7 * (v9 / v10));
v8 = (v8 * (v9 / v10));
}
int32_t t_21;
uint8_t t_22 = v4;
switch (t_22) {
case INT64_C(1):
{
t_21 = 110;
break;
}
default: {
t_21 = 60;
break;
}
}
int64_t t_23 = f__color_hero_controls(16, 20, 28, t_21);
tn_ks = ks; tn_ksd = 0;
f__disc_hero_controls(v0, v5, v6, v9, t_23, (1.0f));
int32_t t_24;
uint8_t t_25 = v4;
switch (t_25) {
case INT64_C(1):
{
t_24 = 200;
break;
}
default: {
t_24 = 110;
break;
}
}
int64_t t_26 = f__color_hero_controls(235, 240, 255, t_24);
tn_ks = ks; tn_ksd = 0;
f__ring_hero_controls(v0, v5, v6, v9, (3.0f), t_26);
int32_t t_27;
uint8_t t_28 = v4;
switch (t_28) {
case INT64_C(1):
{
t_27 = 230;
break;
}
default: {
t_27 = 140;
break;
}
}
int64_t t_29 = f__color_hero_controls(235, 240, 255, t_27);
tn_ks = ks; tn_ksd = 0;
f__disc_hero_controls(v0, (v5 + v7), (v6 + v8), (v9 * (0.42f)), t_29, (1.0f));
}
static inline int32_t f__byte_hero_controls(float v0) {
int32_t t_1 = tn_f2i32(((v0 * (255.0f)) + (0.5f)));
return t_1;
}
static tn_arr * f_picture_hero_controls(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_vec2 v4, int32_t v5, float v6) {
tn_arr * v7;
int32_t v8;
int32_t v9;
S_hero_controls_HeroButton v10;
S_hero_controls_ButtonHold v11;
float v12;
float v13;
float v14;
int32_t v15;
float v16;
int64_t v17;
float v18;
float v19;
S_hero_controls_HeroButton v20;
int32_t v21;
S_hero_controls_HeroButton v22;
float v23;
float v24;
float v25;
int64_t v26;
int32_t v27;
float v28;
float v29;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_hero_controls_HeroPoint), 16122904929);
v7 = t_1;
tn_side sv0; tn_side_enter(&sv0);
char *m_2 = tn_mark();
int64_t dr_3 = tn_del_in();
{
for (v8 = 0; v8 < 2; v8++) { tn_release(m_2); tn_del_round(dr_3);
int64_t t_4 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16122904930, t_4, v0->len);
S_hero_controls_StickLook t_5 = ((S_hero_controls_StickLook *)v0->p)[t_4];
int64_t t_6 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16122904930, t_6, v1->len);
S_hero_controls_StickHold t_7 = ((S_hero_controls_StickHold *)v1->p)[t_6];
tn_ks = &sv0; tn_ksd = 0;
f__stick_hero_controls(v7, t_5, t_7, v4);
}
tn_release(m_2); tn_del_round(dr_3);
}
tn_side_exit(&sv0); tn_del_out(dr_3);
int32_t t_8 = v2->len;
int32_t t_9 = t_8;
tn_side sv1; tn_side_enter(&sv1);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v9 = 0; v9 < t_9; v9++) { tn_release(m_10); tn_del_round(dr_11);
int64_t t_12 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904932, t_12, v2->len);
S_hero_controls_HeroButton t_13 = ((S_hero_controls_HeroButton *)v2->p)[t_12];
v10 = t_13;
int32_t t_14 = v10.f4;
if ((t_14 == 0)) {
continue;
}
int64_t t_15 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122904934, t_15, v3->len);
S_hero_controls_ButtonHold t_16 = ((S_hero_controls_ButtonHold *)v3->p)[t_15];
v11 = t_16;
float t_17 = v10.f7;
float t_18 = v4.f0;
float t_19 = v10.f9;
v12 = ((t_17 * t_18) + t_19);
float t_20 = v10.f8;
float t_21 = v4.f1;
float t_22 = v10.f10;
v13 = ((t_20 * t_21) + t_22);
float t_23 = v10.f6;
v14 = t_23;
int64_t t_24 = f__color_hero_controls(16, 20, 28, 150);
tn_ks = &sv1; tn_ksd = 0;
f__disc_hero_controls(v7, v12, v13, v14, t_24, (1.0f));
float t_25 = v10.f12;
int32_t t_26 = f__byte_hero_controls(t_25);
v15 = t_26;
float t_27 = v11.f4;
if ((t_27 < (1.0f))) {
float t_28 = v10.f11;
int32_t t_29 = f__byte_hero_controls(t_28);
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v15, 10, &t_30), 0)) tn_panic(217, 16122904940, 0, 0);
int32_t t_31 = t_30 > 0 ? t_30 : 0;
float t_32 = v10.f13;
int32_t t_33 = f__byte_hero_controls(t_32);
int64_t t_34 = f__color_hero_controls(t_29, t_31, t_33, 120);
float t_35 = v11.f4;
tn_ks = &sv1; tn_ksd = 0;
f__disc_hero_controls(v7, v12, v13, (v14 * (0.86f)), t_34, t_35);
} else {
float t_36 = v10.f11;
int32_t t_37 = f__byte_hero_controls(t_36);
float t_38 = v10.f13;
int32_t t_39 = f__byte_hero_controls(t_38);
int32_t t_40;
int32_t t_41 = v11.f0;
uint8_t t_42 = (t_41 != 0);
switch (t_42) {
case INT64_C(1):
{
t_40 = 250;
break;
}
default: {
t_40 = 200;
break;
}
}
int64_t t_43 = f__color_hero_controls(t_37, v15, t_39, t_40);
tn_ks = &sv1; tn_ksd = 0;
f__disc_hero_controls(v7, v12, v13, (v14 * (0.86f)), t_43, (1.0f));
}
int64_t t_44 = f__color_hero_controls(235, 240, 255, 200);
tn_ks = &sv1; tn_ksd = 0;
f__ring_hero_controls(v7, v12, v13, v14, (3.0f), t_44);
int32_t t_45 = v10.f1;
if ((t_45 != 0)) {
int32_t t_46 = v10.f1;
v16 = ((v14 * (0.45f)) * ((float)t_46));
int64_t t_47 = f__color_hero_controls(16, 20, 28, 230);
v17 = t_47;
tn_ks = &sv1; tn_ksd = 0;
f__corner_hero_controls(v7, (v12 + v16), v13, v17);
float t_48 = fabsf(v16);
tn_ks = &sv1; tn_ksd = 0;
f__corner_hero_controls(v7, (v12 - (v16 * (0.7f))), (v13 - t_48), v17);
float t_49 = fabsf(v16);
tn_ks = &sv1; tn_ksd = 0;
f__corner_hero_controls(v7, (v12 - (v16 * (0.7f))), (v13 + t_49), v17);
}
int32_t t_50 = v11.f0;
uint8_t t_51 = (t_50 != 0);
if (t_51) {
int32_t t_52 = v10.f3;
t_51 = (t_52 == 1);
}
if (t_51) {
float t_53 = v11.f2;
float t_54 = v11.f3;
float t_55 = f_hypotf_hero_controls(t_53, t_54);
v18 = t_55;
float t_56;
float t_57 = v10.f5;
uint8_t t_58 = ((uint8_t)tn_lt_f32(t_57, v18));
switch (t_58) {
case INT64_C(1):
{
float t_59 = v10.f5;
t_56 = (t_59 / v18);
break;
}
default: {
t_56 = (1.0f);
break;
}
}
v19 = t_56;
if (((uint8_t)tn_lt_f32((v14 * (0.35f)), v18))) {
float t_60 = v10.f5;
int64_t t_61 = f__color_hero_controls(235, 240, 255, 90);
tn_ks = &sv1; tn_ksd = 0;
f__ring_hero_controls(v7, v12, v13, (t_60 + (v14 * (0.3f))), (2.0f), t_61);
float t_62;
float t_63 = v10.f5;
uint8_t t_64 = ((uint8_t)tn_lt_f32(t_63, v18));
switch (t_64) {
case INT64_C(1):
{
float t_65 = v11.f2;
t_62 = (t_65 * v19);
break;
}
default: {
float t_66 = v11.f2;
t_62 = t_66;
break;
}
}
float t_67;
float t_68 = v10.f5;
uint8_t t_69 = ((uint8_t)tn_lt_f32(t_68, v18));
switch (t_69) {
case INT64_C(1):
{
float t_70 = v11.f3;
t_67 = (t_70 * v19);
break;
}
default: {
float t_71 = v11.f3;
t_67 = t_71;
break;
}
}
int64_t t_72 = f__color_hero_controls(255, 220, 120, 230);
tn_ks = &sv1; tn_ksd = 0;
f__disc_hero_controls(v7, (v12 + t_62), (v13 + t_67), (v14 * (0.45f)), t_72, (1.0f));
}
}
}
tn_release(m_10); tn_del_round(dr_11);
}
tn_side_exit(&sv1); tn_del_out(dr_11);
if ((v6 >= (0.0f))) {
tn_arr * t_73 = v2;
tn_side sv2; tn_side_enter(&sv2);
char *m_74 = tn_mark();
int64_t dr_75 = tn_del_in();
for (int64_t it_73 = 0; it_73 < t_73->len; it_73++) { tn_release(m_74); tn_del_round(dr_75);
v20 = ((S_hero_controls_HeroButton *)t_73->p)[it_73];
int32_t t_76 = v20.f0;
if ((t_76 == v5)) {
float t_77 = v20.f7;
float t_78 = v4.f0;
float t_79 = v20.f9;
float t_80 = v20.f8;
float t_81 = v4.f1;
float t_82 = v20.f10;
float t_83 = v20.f6;
int64_t t_84 = f__color_hero_controls(255, 200, 90, 220);
float t_85 = tn_min_f32(v6, (1.0f));
tn_ks = &sv2; tn_ksd = 0;
f__disc_hero_controls(v7, ((t_77 * t_78) + t_79), ((t_80 * t_81) + t_82), (t_83 * (0.86f)), t_84, t_85);
}
}
tn_release(m_74); tn_del_round(dr_75);
tn_side_exit(&sv2); tn_del_out(dr_75);
}
int32_t t_86 = v2->len;
int32_t t_87 = t_86;
tn_side sv3; tn_side_enter(&sv3);
char *m_88 = tn_mark();
int64_t dr_89 = tn_del_in();
{
for (v21 = 0; v21 < t_87; v21++) { tn_release(m_88); tn_del_round(dr_89);
int64_t t_90 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v2->len, 0)) tn_panic(1, 16122904966, t_90, v2->len);
S_hero_controls_HeroButton t_91 = ((S_hero_controls_HeroButton *)v2->p)[t_90];
v22 = t_91;
int32_t t_92 = v22.f4;
uint8_t t_93 = (t_92 == 0);
if (!t_93) {
int64_t t_94 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122904967, t_94, v3->len);
int32_t t_95 = ((S_hero_controls_ButtonHold *)v3->p)[t_94].f1;
t_93 = (t_95 == 0);
}
if (t_93) {
continue;
}
float t_96 = v22.f7;
float t_97 = v4.f0;
float t_98 = v22.f9;
v23 = ((t_96 * t_97) + t_98);
float t_99 = v22.f8;
float t_100 = v4.f1;
float t_101 = v22.f10;
v24 = ((t_99 * t_100) + t_101);
float t_102 = v22.f6;
v25 = (t_102 * (0.62f));
int32_t t_103;
int64_t t_104 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122904971, t_104, v3->len);
int32_t t_105 = ((S_hero_controls_ButtonHold *)v3->p)[t_104].f0;
uint8_t t_106 = (t_105 != 0);
switch (t_106) {
case INT64_C(1):
{
t_103 = 255;
break;
}
default: {
t_103 = 235;
break;
}
}
int64_t t_107 = f__color_hero_controls(255, 255, 255, t_103);
v26 = t_107;
tn_arr * t_108 = tn_del_arr_new(0, 6, 4, 5179, 16122904972);
((int32_t *)t_108->p)[0] = 0;
((int32_t *)t_108->p)[1] = 1;
((int32_t *)t_108->p)[2] = 3;
((int32_t *)t_108->p)[3] = 0;
((int32_t *)t_108->p)[4] = 3;
((int32_t *)t_108->p)[5] = 2;
tn_arr * t_109 = t_108;
for (int64_t it_109 = 0; it_109 < t_109->len; it_109++) {
v27 = ((int32_t *)t_109->p)[it_109];
v28 = ((float)(v27 % 2));
v29 = ((float)(v27 / 2));
float t_110;
uint8_t t_111 = ((v27 % 2) == 0);
switch (t_111) {
case INT64_C(1):
{
t_110 = (v23 - v25);
break;
}
default: {
t_110 = (v23 + v25);
break;
}
}
float t_112;
uint8_t t_113 = ((v27 / 2) == 0);
switch (t_113) {
case INT64_C(1):
{
t_112 = (v24 - v25);
break;
}
default: {
t_112 = (v24 + v25);
break;
}
}
if (__builtin_expect((uint32_t)v26 != v26, 0)) tn_panic(17, 16122904975, v26, 5);
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, sizeof(S_hero_controls_HeroPoint), &sv3);
((S_hero_controls_HeroPoint *)v7->p)[v7->len++] = ((S_hero_controls_HeroPoint){ .f0 = t_110, .f1 = t_112, .f2 = v28, .f3 = v29, .f4 = v26 });
}


}
tn_release(m_88); tn_del_round(dr_89);
}
tn_side_exit(&sv3); tn_del_out(dr_89);
return v7;
}
static tn_arr * f_lock_hero_controls(float v0, float v1, float v2, float v3) {
tn_arr * v4;
float v5;
int64_t v6;
int32_t v7;
float v8;
float v9;
float v10;
float v11;
float v12;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_hero_controls_HeroPoint), 16122904983);
v4 = t_1;
v5 = (v2 * ((1.0f) + ((0.08f) * (f_sinf_math((v3 * (8.0f)))))));
int64_t t_2 = f__color_hero_controls(255, 70, 60, 220);
f__ring_hero_controls(v4, v0, v1, v5, (2.5f), t_2);
int64_t t_3 = f__color_hero_controls(255, 70, 60, 230);
v6 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v7 = 0; v7 < 4; v7++) { tn_release(m_4); tn_del_round(dr_5);
v8 = (((((float)v7) * (3.1415927f)) / (2.0f)) + (v3 * (1.5f)));
v9 = (f_cos2f(v8));
v10 = (f_sin2f(v8));
v11 = (v5 + (9.0f));
v12 = (v5 + (1.0f));
tn_ks = &sv0; tn_ksd = 0;
f__corner_hero_controls(v4, ((v0 + (v9 * v11)) - (v10 * (4.0f))), ((v1 + (v10 * v11)) + (v9 * (4.0f))), v6);
tn_ks = &sv0; tn_ksd = 0;
f__corner_hero_controls(v4, ((v0 + (v9 * v11)) + (v10 * (4.0f))), ((v1 + (v10 * v11)) - (v9 * (4.0f))), v6);
tn_ks = &sv0; tn_ksd = 0;
f__corner_hero_controls(v4, (v0 + (v9 * v12)), (v1 + (v10 * v12)), v6);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v4;
}
static inline float f__number_hero_controls(S_game_rows_Doc * v0, S_game_rows_At v1, float v2) {
float t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 2);
switch (t_3) {
case INT64_C(1):
{
double t_4 = f_number_game_rows(v0, v1);
t_1 = ((float)t_4);
break;
}
default: {
t_1 = v2;
break;
}
}
return t_1;
}
static inline S_hero_controls_StickLook f__stick_of(S_game_rows_Doc * v0, S_game_rows_At v1, S_hero_controls_StickLook v2) {
S_hero_controls_StickLook v3;
S_game_rows_Object * v4;
tn_arr * v5;
S_vec2 v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v3 = v2;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
if ((t_2 != 5)) {
int32_t t_3;
int32_t t_4 = v3.f0;
uint8_t t_5 = f_flag_game_rows(v0, v1, (t_4 != 0));
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_3 = 1;
break;
}
default: {
t_3 = 0;
break;
}
}
v3.f0 = t_3;
S_hero_controls_StickLook t_7 = v3;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
S_game_rows_Object * t_8 = f_object_of(v0, v1);
v4 = t_8;
int32_t t_9;
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 101,110,97,98,108,101,100,0 } };
S_game_rows_At t_11 = f_get_game_rows(v4, ((tn_str *)&s_10));
int32_t t_12 = v3.f0;
uint8_t t_13 = f_flag_game_rows(v0, t_11, (t_12 != 0));
uint8_t t_14 = t_13;
switch (t_14) {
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
v3.f0 = t_9;
int32_t t_15;
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 109,111,100,101,0 } };
S_game_rows_At t_17 = f_get_game_rows(v4, ((tn_str *)&s_16));
tn_str * t_18;
int32_t t_19 = v3.f1;
uint8_t t_20 = (t_19 != 0);
switch (t_20) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s_21 = { 8, { 102,108,111,97,116,105,110,103,0 } };
t_18 = ((tn_str *)&s_21);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 102,105,120,101,100,0 } };
t_18 = ((tn_str *)&s_22);
break;
}
}
tn_str * t_23 = f_word_game_rows(v0, t_17, t_18);
static const struct { int32_t len; char d[6]; } s_24 = { 5, { 102,105,120,101,100,0 } };
uint8_t t_25 = ((uint8_t)!tn_streq(t_23, ((tn_str *)&s_24)));
switch (t_25) {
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
v3.f1 = t_15;
static const struct { int32_t len; char d[7]; } s_26 = { 6, { 114,97,100,105,117,115,0 } };
S_game_rows_At t_27 = f_get_game_rows(v4, ((tn_str *)&s_26));
float t_28 = v3.f2;
float t_29 = f__number_hero_controls(v0, t_27, t_28);
float t_30 = tn_max_f32((8.0f), t_29);
v3.f2 = t_30;
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 100,101,97,100,122,111,110,101,0 } };
S_game_rows_At t_32 = f_get_game_rows(v4, ((tn_str *)&s_31));
float t_33 = v3.f3;
float t_34 = f__number_hero_controls(v0, t_32, t_33);
float t_35 = f__within_hero_controls(t_34, (0.0f), (0.9f));
v3.f3 = t_35;
static const struct { int32_t len; char d[5]; } s_36 = { 4, { 97,114,101,97,0 } };
S_game_rows_At t_37 = f_get_game_rows(v4, ((tn_str *)&s_36));
tn_arr * t_38 = f_list_of_game_rows(v0, t_37);
v5 = t_38;
int32_t t_39 = v5->len;
if ((t_39 == 4)) {
int64_t t_40 = (int64_t)0;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v5->len, 0)) tn_panic(1, 16122905024, t_40, v5->len);
S_game_rows_At t_41 = ((S_game_rows_At *)v5->p)[t_40];
float t_42 = v3.f4;
float t_43 = f__number_hero_controls(v0, t_41, t_42);
float t_44 = f__within_hero_controls(t_43, (0.0f), (1.0f));
v3.f4 = t_44;
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v5->len, 0)) tn_panic(1, 16122905025, t_45, v5->len);
S_game_rows_At t_46 = ((S_game_rows_At *)v5->p)[t_45];
float t_47 = v3.f5;
float t_48 = f__number_hero_controls(v0, t_46, t_47);
float t_49 = f__within_hero_controls(t_48, (0.0f), (1.0f));
v3.f5 = t_49;
int64_t t_50 = (int64_t)2;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v5->len, 0)) tn_panic(1, 16122905026, t_50, v5->len);
S_game_rows_At t_51 = ((S_game_rows_At *)v5->p)[t_50];
float t_52 = v3.f6;
float t_53 = f__number_hero_controls(v0, t_51, t_52);
float t_54 = f__within_hero_controls(t_53, (0.0f), (1.0f));
v3.f6 = t_54;
int64_t t_55 = (int64_t)3;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v5->len, 0)) tn_panic(1, 16122905027, t_55, v5->len);
S_game_rows_At t_56 = ((S_game_rows_At *)v5->p)[t_55];
float t_57 = v3.f7;
float t_58 = f__number_hero_controls(v0, t_56, t_57);
float t_59 = f__within_hero_controls(t_58, (0.0f), (1.0f));
v3.f7 = t_59;
}
static const struct { int32_t len; char d[7]; } s_60 = { 6, { 99,101,110,116,101,114,0 } };
S_game_rows_At t_61 = f_get_game_rows(v4, ((tn_str *)&s_60));
float t_62 = v3.f8;
float t_63 = v3.f9;
S_vec2 t_64 = f_shader_new_vec2_float_float(t_62, t_63);
S_vec2 t_65 = f__pair_hero_controls(v0, t_61, t_64);
v6 = t_65;
float t_66 = v6.f0;
v3.f8 = t_66;
float t_67 = v6.f1;
v3.f9 = t_67;
S_hero_controls_StickLook t_68 = v3;
tn_release(mark); tn_del_out(dr_1); return t_68;
}
static inline S_vec2 f__pair_hero_controls(S_game_rows_Doc * v0, S_game_rows_At v1, S_vec2 v2) {
tn_arr * v3;
tn_arr * t_1 = f_list_of_game_rows(v0, v1);
v3 = t_1;
S_vec2 t_2;
int32_t t_3 = v3->len;
uint8_t t_4 = (t_3 < 2);
switch (t_4) {
case INT64_C(1):
{
t_2 = v2;
break;
}
default: {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122905037, t_5, v3->len);
S_game_rows_At t_6 = ((S_game_rows_At *)v3->p)[t_5];
float t_7 = v2.f0;
float t_8 = f__number_hero_controls(v0, t_6, t_7);
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122905037, t_9, v3->len);
S_game_rows_At t_10 = ((S_game_rows_At *)v3->p)[t_9];
float t_11 = v2.f1;
float t_12 = f__number_hero_controls(v0, t_10, t_11);
S_vec2 t_13 = f_shader_new_vec2_float_float(t_8, t_12);
t_2 = t_13;
break;
}
}
return t_2;
}
static void f_read_hero_controls(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4, void * v5, void * v6) {
S_game_rows_Object * v7;
tn_str * v8;
tn_str * v9;
S_hero_controls_HeroSettings v10;
S_game_rows_At v11;
S_game_rows_Object * v12;
tn_str * v13;
int64_t v14;
S_hero_controls_StickLook v15;
S_game_rows_At v16;
S_game_rows_Object * v17;
S_game_rows_At v18;
S_game_rows_Doc * v19;
S_game_rows_Object * v20;
tn_arr * v21;
int32_t v22;
void * v23;
tn_str * v24;
tn_str * v25;
int32_t v26;
int32_t v27;
tn_str * v28;
tn_str * v29;
S_vec2 v30;
S_vec2 v31;
S_vec3 v32;
tn_arr * v33;
S_hero_controls_HeroButton v34;
int32_t v35;
S_game_rows_Object * t_1 = f_object_of(v0, ((S_game_rows_At){ .f0 = 0 }));
v7 = t_1;
static const struct { int32_t len; char d[14]; } s_2 = { 13, { 116,111,117,99,104,67,111,110,116,114,111,108,115,0 } };
S_game_rows_At t_3 = f_get_game_rows(v7, ((tn_str *)&s_2));
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 97,117,116,111,0 } };
tn_str * t_5 = f_word_game_rows(v0, t_3, ((tn_str *)&s_4));
v8 = t_5;
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 109,111,117,115,101,65,105,109,0 } };
S_game_rows_At t_7 = f_get_game_rows(v7, ((tn_str *)&s_6));
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 104,111,108,100,0 } };
tn_str * t_9 = f_word_game_rows(v0, t_7, ((tn_str *)&s_8));
v9 = t_9;
int32_t t_10;
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 101,110,97,98,108,101,100,0 } };
S_game_rows_At t_12 = f_get_game_rows(v7, ((tn_str *)&s_11));
uint8_t t_13 = f_flag_game_rows(v0, t_12, 1);
uint8_t t_14 = t_13;
switch (t_14) {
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
int32_t t_15;
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 97,108,119,97,121,115,0 } };
uint8_t t_17 = ((uint8_t)tn_streq(v8, ((tn_str *)&s_16)));
switch (t_17) {
case INT64_C(1):
{
t_15 = 1;
break;
}
default: {
int32_t t_18;
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 110,101,118,101,114,0 } };
uint8_t t_20 = ((uint8_t)tn_streq(v8, ((tn_str *)&s_19)));
switch (t_20) {
case INT64_C(1):
{
t_18 = 2;
break;
}
default: {
t_18 = 0;
break;
}
}
t_15 = t_18;
break;
}
}
int32_t t_21;
static const struct { int32_t len; char d[7]; } s_22 = { 6, { 97,108,119,97,121,115,0 } };
uint8_t t_23 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_22)));
switch (t_23) {
case INT64_C(1):
{
t_21 = 1;
break;
}
default: {
int32_t t_24;
static const struct { int32_t len; char d[4]; } s_25 = { 3, { 111,102,102,0 } };
uint8_t t_26 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_25)));
switch (t_26) {
case INT64_C(1):
{
t_24 = 2;
break;
}
default: {
t_24 = 0;
break;
}
}
t_21 = t_24;
break;
}
}
int32_t t_27;
static const struct { int32_t len; char d[6]; } s_28 = { 5, { 115,116,105,99,107,0 } };
S_game_rows_At t_29 = f_get_game_rows(v7, ((tn_str *)&s_28));
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 119,111,114,108,100,0 } };
tn_str * t_31 = f_word_game_rows(v0, t_29, ((tn_str *)&s_30));
static const struct { int32_t len; char d[7]; } s_32 = { 6, { 115,99,114,101,101,110,0 } };
uint8_t t_33 = ((uint8_t)tn_streq(t_31, ((tn_str *)&s_32)));
switch (t_33) {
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
static const struct { int32_t len; char d[8]; } s_34 = { 7, { 103,97,109,101,112,97,100,0 } };
S_game_rows_Object * t_35 = f_below_game_rows(v7, ((tn_str *)&s_34));
static const struct { int32_t len; char d[9]; } s_36 = { 8, { 100,101,97,100,122,111,110,101,0 } };
S_game_rows_At t_37 = f_get_game_rows(t_35, ((tn_str *)&s_36));
float t_38 = f__number_hero_controls(v0, t_37, (0.15f));
float t_39 = f__within_hero_controls(t_38, (0.0f), (0.9f));
S_hero_controls_HeroSettings t_40 = (S_hero_controls_HeroSettings){ .f0 = t_10, .f1 = t_15, .f2 = t_21, .f3 = t_27, .f4 = t_39, .f5 = 0, .f6 = 0, .f7 = 0, .f8 = 1, .f9 = (30.0f), .f10 = (0.0f), .f11 = (1.4f), .f12 = (0.25f), .f13 = (0.4f) };
v10 = t_40;
static const struct { int32_t len; char d[14]; } s_41 = { 13, { 109,111,100,117,108,101,65,99,116,105,111,110,115,0 } };
S_game_rows_At t_42 = f_get_game_rows(v7, ((tn_str *)&s_41));
tn_arr * t_43 = f_list_of_game_rows(v0, t_42);
tn_arr * t_44 = t_43;
for (int64_t it_44 = 0; it_44 < t_44->len; it_44++) {
v11 = ((S_game_rows_At *)t_44->p)[it_44];
int32_t t_45 = f_kind_of_game_rows(v0, v11);
if ((t_45 != 5)) {
continue;
}
S_game_rows_Object * t_46 = f_object_of(v0, v11);
v12 = t_46;
static const struct { int32_t len; char d[7]; } s_47 = { 6, { 97,99,116,105,111,110,0 } };
S_game_rows_At t_48 = f_get_game_rows(v12, ((tn_str *)&s_47));
static const struct { int32_t len; char d[1]; } s_49 = { 0, { 0 } };
tn_str * t_50 = f_word_game_rows(v0, t_48, ((tn_str *)&s_49));
v13 = t_50;
static const struct { int32_t len; char d[8]; } s_51 = { 7, { 99,111,109,109,97,110,100,0 } };
S_game_rows_At t_52 = f_get_game_rows(v12, ((tn_str *)&s_51));
int64_t t_53 = f__whole_hero_controls(v0, t_52, INT64_C(0));
v14 = t_53;
static const struct { int32_t len; char d[1]; } s_54 = { 0, { 0 } };
uint8_t t_55 = ((uint8_t)!tn_streq(v13, ((tn_str *)&s_54)));
if (t_55) {
t_55 = (v14 >= INT64_C(32768));
}
uint8_t t_56 = t_55;
if (t_56) {
t_56 = (v14 <= INT64_C(65535));
}
if (t_56) {
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 112,97,114,97,109,0 } };
S_game_rows_At t_58 = f_get_game_rows(v12, ((tn_str *)&s_57));
int64_t t_59 = f__whole_hero_controls(v0, t_58, INT64_C(0));
((void (*)(void *, tn_str *, int32_t, int64_t))*(void **)v6)(v6, v13, ((int32_t)v14), t_59);
}
}


S_hero_controls_StickLook t_60 = (S_hero_controls_StickLook){ .f0 = 1, .f1 = 1, .f2 = (64.0f), .f3 = (0.12f), .f4 = (0.0f), .f5 = (0.3f), .f6 = (0.5f), .f7 = (1.0f), .f8 = (0.14f), .f9 = (0.78f) };
v15 = t_60;
int64_t t_61 = (int64_t)0;
static const struct { int32_t len; char d[9]; } s_62 = { 8, { 106,111,121,115,116,105,99,107,0 } };
S_game_rows_At t_63 = f_get_game_rows(v7, ((tn_str *)&s_62));
S_hero_controls_StickLook t_64 = f__stick_of(v0, t_63, v15);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905063, t_61, v4->len);
((S_hero_controls_StickLook *)v4->p)[t_61] = t_64;
int64_t t_65 = (int64_t)1;
static const struct { int32_t len; char d[9]; } s_66 = { 8, { 97,105,109,83,116,105,99,107,0 } };
S_game_rows_At t_67 = f_get_game_rows(v7, ((tn_str *)&s_66));
S_hero_controls_StickLook t_68 = (S_hero_controls_StickLook){ .f0 = 0, .f1 = 1, .f2 = (64.0f), .f3 = (0.12f), .f4 = (0.5f), .f5 = (0.3f), .f6 = (1.0f), .f7 = (1.0f), .f8 = (0.86f), .f9 = (0.78f) };
S_hero_controls_StickLook t_69 = f__stick_of(v0, t_67, t_68);
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v4->len, 0)) tn_panic(1, 16122905064, t_65, v4->len);
((S_hero_controls_StickLook *)v4->p)[t_65] = t_69;
static const struct { int32_t len; char d[10]; } s_70 = { 9, { 97,105,109,65,115,115,105,115,116,0 } };
S_game_rows_At t_71 = f_get_game_rows(v7, ((tn_str *)&s_70));
v16 = t_71;
int32_t t_72 = f_kind_of_game_rows(v0, v16);
if ((t_72 == 5)) {
S_game_rows_Object * t_73 = f_object_of(v0, v16);
v17 = t_73;
int32_t t_74;
static const struct { int32_t len; char d[6]; } s_75 = { 5, { 116,111,117,99,104,0 } };
S_game_rows_At t_76 = f_get_game_rows(v17, ((tn_str *)&s_75));
uint8_t t_77 = f_flag_game_rows(v0, t_76, 1);
uint8_t t_78 = t_77;
switch (t_78) {
case INT64_C(1):
{
t_74 = 1;
break;
}
default: {
t_74 = 0;
break;
}
}
v10.f5 = t_74;
int32_t t_79;
static const struct { int32_t len; char d[4]; } s_80 = { 3, { 112,97,100,0 } };
S_game_rows_At t_81 = f_get_game_rows(v17, ((tn_str *)&s_80));
uint8_t t_82 = f_flag_game_rows(v0, t_81, 0);
uint8_t t_83 = t_82;
switch (t_83) {
case INT64_C(1):
{
t_79 = 1;
break;
}
default: {
t_79 = 0;
break;
}
}
v10.f6 = t_79;
int32_t t_84;
static const struct { int32_t len; char d[6]; } s_85 = { 5, { 109,111,117,115,101,0 } };
S_game_rows_At t_86 = f_get_game_rows(v17, ((tn_str *)&s_85));
uint8_t t_87 = f_flag_game_rows(v0, t_86, 0);
uint8_t t_88 = t_87;
switch (t_88) {
case INT64_C(1):
{
t_84 = 1;
break;
}
default: {
t_84 = 0;
break;
}
}
v10.f7 = t_84;
int32_t t_89;
static const struct { int32_t len; char d[8]; } s_90 = { 7, { 116,97,112,70,105,114,101,0 } };
S_game_rows_At t_91 = f_get_game_rows(v17, ((tn_str *)&s_90));
uint8_t t_92 = f_flag_game_rows(v0, t_91, 1);
uint8_t t_93 = t_92;
switch (t_93) {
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
v10.f8 = t_89;
static const struct { int32_t len; char d[5]; } s_94 = { 4, { 99,111,110,101,0 } };
S_game_rows_At t_95 = f_get_game_rows(v17, ((tn_str *)&s_94));
float t_96 = v10.f9;
float t_97 = f__number_hero_controls(v0, t_95, t_96);
float t_98 = f__within_hero_controls(t_97, (1.0f), (90.0f));
v10.f9 = t_98;
static const struct { int32_t len; char d[6]; } s_99 = { 5, { 114,97,110,103,101,0 } };
S_game_rows_At t_100 = f_get_game_rows(v17, ((tn_str *)&s_99));
float t_101 = v10.f10;
float t_102 = f__number_hero_controls(v0, t_100, t_101);
float t_103 = tn_max_f32((0.0f), t_102);
v10.f10 = t_103;
static const struct { int32_t len; char d[11]; } s_104 = { 10, { 115,116,105,99,107,105,110,101,115,115,0 } };
S_game_rows_At t_105 = f_get_game_rows(v17, ((tn_str *)&s_104));
float t_106 = v10.f11;
float t_107 = f__number_hero_controls(v0, t_105, t_106);
float t_108 = f__within_hero_controls(t_107, (1.0f), (3.0f));
v10.f11 = t_108;
static const struct { int32_t len; char d[8]; } s_109 = { 7, { 116,97,112,84,105,109,101,0 } };
S_game_rows_At t_110 = f_get_game_rows(v17, ((tn_str *)&s_109));
float t_111 = v10.f12;
float t_112 = f__number_hero_controls(v0, t_110, t_111);
float t_113 = f__within_hero_controls(t_112, (0.05f), (1.0f));
v10.f12 = t_113;
static const struct { int32_t len; char d[12]; } s_114 = { 11, { 116,97,112,70,105,114,101,84,105,109,101,0 } };
S_game_rows_At t_115 = f_get_game_rows(v17, ((tn_str *)&s_114));
float t_116 = v10.f13;
float t_117 = f__number_hero_controls(v0, t_115, t_116);
float t_118 = f__within_hero_controls(t_117, (0.05f), (3.0f));
v10.f13 = t_118;
} else {
uint8_t t_119 = f_flag_game_rows(v0, v16, 0);
if (t_119) {
v10.f5 = 1;
v10.f6 = 1;
}
}
int64_t t_120 = (int64_t)0;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122905083, t_120, v3->len);
((S_hero_controls_HeroSettings *)v3->p)[t_120] = v10;
static const struct { int32_t len; char d[8]; } s_121 = { 7, { 98,117,116,116,111,110,115,0 } };
S_game_rows_At t_122 = f_get_game_rows(v7, ((tn_str *)&s_121));
tn_arr * t_123 = f_list_of_game_rows(v0, t_122);
tn_arr * t_124 = t_123;
for (int64_t it_124 = 0; it_124 < t_124->len; it_124++) {
v18 = ((S_game_rows_At *)t_124->p)[it_124];
S_game_rows_Object * t_125 = f_object_of(v0, v18);
v20 = t_125;
static const struct { int32_t len; char d[8]; } s_126 = { 7, { 97,98,105,108,105,116,121,0 } };
S_game_rows_At t_127 = f_get_game_rows(v20, ((tn_str *)&s_126));
static const struct { int32_t len; char d[1]; } s_128 = { 0, { 0 } };
tn_str * t_129 = f_word_game_rows(v0, t_127, ((tn_str *)&s_128));
v24 = t_129;
static const struct { int32_t len; char d[7]; } s_130 = { 6, { 97,99,116,105,111,110,0 } };
S_game_rows_At t_131 = f_get_game_rows(v20, ((tn_str *)&s_130));
static const struct { int32_t len; char d[1]; } s_132 = { 0, { 0 } };
tn_str * t_133 = f_word_game_rows(v0, t_131, ((tn_str *)&s_132));
v25 = t_133;
v26 = (-1);
int32_t t_134 = v1->len;
int32_t t_135 = t_134;
int64_t l_136 = v1->len; void *d_136 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_135, l_136), 1), 1, 1.0)) {
for (v27 = 0; v27 < t_135; v27++) {
tn_str * t_137 = ((tn_str * *)d_136)[(int64_t)v27];
if (((uint8_t)tn_streq(t_137, v24))) {
v26 = v27;
}
}
} else {
for (v27 = 0; v27 < t_135; v27++) {
int64_t t_138 = (int64_t)v27;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_136, 0)) tn_panic(1, 16122905105, t_138, l_136);
tn_str * t_139 = ((tn_str * *)d_136)[t_138];
if (((uint8_t)tn_streq(t_139, v24))) {
v26 = v27;
}
}

}

static const struct { int32_t len; char d[7]; } s_140 = { 6, { 101,115,99,97,112,101,0 } };
uint8_t t_141 = ((uint8_t)tn_streq(v24, ((tn_str *)&s_140)));
if (t_141) {
t_141 = (v26 < 0);
}
if (t_141) {
v26 = v2;
}
static const struct { int32_t len; char d[7]; } s_142 = { 6, { 119,101,97,112,111,110,0 } };
S_game_rows_At t_143 = f_get_game_rows(v20, ((tn_str *)&s_142));
static const struct { int32_t len; char d[1]; } s_144 = { 0, { 0 } };
tn_str * t_145 = f_word_game_rows(v0, t_143, ((tn_str *)&s_144));
v28 = t_145;
static const struct { int32_t len; char d[5]; } s_146 = { 4, { 109,111,100,101,0 } };
S_game_rows_At t_147 = f_get_game_rows(v20, ((tn_str *)&s_146));
static const struct { int32_t len; char d[4]; } s_148 = { 3, { 116,97,112,0 } };
tn_str * t_149 = f_word_game_rows(v0, t_147, ((tn_str *)&s_148));
v29 = t_149;
static const struct { int32_t len; char d[7]; } s_150 = { 6, { 97,110,99,104,111,114,0 } };
S_game_rows_At t_151 = f_get_game_rows(v20, ((tn_str *)&s_150));
S_vec2 t_152 = f_shader_new_vec2_float_float((1.0f), (1.0f));
S_vec2 t_153 = f__pair_hero_controls(v0, t_151, t_152);
v30 = t_153;
static const struct { int32_t len; char d[7]; } s_154 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_155 = f_get_game_rows(v20, ((tn_str *)&s_154));
S_vec2 t_156 = f_shader_new_vec2_float_float((-110.0f), (-110.0f));
S_vec2 t_157 = f__pair_hero_controls(v0, t_155, t_156);
v31 = t_157;
S_vec3 t_158 = f_shader_new_vec3_float_float_float((0.47058824f), (0.78431374f), (1.0f));
v32 = t_158;
char *m_159 = tn_mark();
int64_t dr_160 = tn_del_in();
{
for (v35 = 0; v35 < 1; v35++) { tn_release(m_159); tn_del_round(dr_160);
static const struct { int32_t len; char d[6]; } s_161 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_162 = f_get_game_rows(v20, ((tn_str *)&s_161));
tn_arr * t_163 = f_list_of_game_rows(v0, t_162);
v33 = t_163;
int32_t t_164 = v33->len;
if ((t_164 >= 3)) {
int64_t t_165 = (int64_t)0;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)v33->len, 0)) tn_panic(1, 16122905115, t_165, v33->len);
S_game_rows_At t_166 = ((S_game_rows_At *)v33->p)[t_165];
float t_167 = v32.f0;
float t_168 = f__number_hero_controls(v0, t_166, t_167);
float t_169 = f__within_hero_controls(t_168, (0.0f), (1.0f));
int64_t t_170 = (int64_t)1;
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)v33->len, 0)) tn_panic(1, 16122905115, t_170, v33->len);
S_game_rows_At t_171 = ((S_game_rows_At *)v33->p)[t_170];
float t_172 = v32.f1;
float t_173 = f__number_hero_controls(v0, t_171, t_172);
float t_174 = f__within_hero_controls(t_173, (0.0f), (1.0f));
int64_t t_175 = (int64_t)2;
if (__builtin_expect((uint64_t)t_175 >= (uint64_t)v33->len, 0)) tn_panic(1, 16122905115, t_175, v33->len);
S_game_rows_At t_176 = ((S_game_rows_At *)v33->p)[t_175];
float t_177 = v32.f2;
float t_178 = f__number_hero_controls(v0, t_176, t_177);
float t_179 = f__within_hero_controls(t_178, (0.0f), (1.0f));
S_vec3 t_180 = f_shader_new_vec3_float_float_float(t_169, t_174, t_179);
v32 = t_180;
}
}
tn_release(m_159); tn_del_round(dr_160);
}
 tn_del_out(dr_160);
int32_t t_181;
static const struct { int32_t len; char d[1]; } s_182 = { 0, { 0 } };
uint8_t t_183 = ((uint8_t)tn_streq(v25, ((tn_str *)&s_182)));
switch (t_183) {
case INT64_C(1):
{
t_181 = v26;
break;
}
default: {
t_181 = (-1);
break;
}
}
int32_t t_184;
static const struct { int32_t len; char d[5]; } s_185 = { 4, { 110,101,120,116,0 } };
uint8_t t_186 = ((uint8_t)tn_streq(v28, ((tn_str *)&s_185)));
switch (t_186) {
case INT64_C(1):
{
t_184 = 1;
break;
}
default: {
int32_t t_187;
static const struct { int32_t len; char d[5]; } s_188 = { 4, { 112,114,101,118,0 } };
uint8_t t_189 = ((uint8_t)tn_streq(v28, ((tn_str *)&s_188)));
switch (t_189) {
case INT64_C(1):
{
t_187 = (-1);
break;
}
default: {
t_187 = 0;
break;
}
}
t_184 = t_187;
break;
}
}
static const struct { int32_t len; char d[8]; } s_190 = { 7, { 103,97,109,101,112,97,100,0 } };
S_game_rows_At t_191 = f_get_game_rows(v20, ((tn_str *)&s_190));
int64_t t_192 = f__whole_hero_controls(v0, t_191, INT64_C(-1));
if (__builtin_expect((int32_t)t_192 != t_192, 0)) tn_panic(17, 16122905119, t_192, 4);
int32_t t_193;
static const struct { int32_t len; char d[4]; } s_194 = { 3, { 97,105,109,0 } };
uint8_t t_195 = ((uint8_t)tn_streq(v29, ((tn_str *)&s_194)));
switch (t_195) {
case INT64_C(1):
{
t_193 = 1;
break;
}
default: {
int32_t t_196;
static const struct { int32_t len; char d[5]; } s_197 = { 4, { 104,111,108,100,0 } };
uint8_t t_198 = ((uint8_t)tn_streq(v29, ((tn_str *)&s_197)));
switch (t_198) {
case INT64_C(1):
{
t_196 = 2;
break;
}
default: {
t_196 = 0;
break;
}
}
t_193 = t_196;
break;
}
}
int32_t t_199;
static const struct { int32_t len; char d[6]; } s_200 = { 5, { 115,104,111,119,110,0 } };
S_game_rows_At t_201 = f_get_game_rows(v20, ((tn_str *)&s_200));
uint8_t t_202 = f_flag_game_rows(v0, t_201, 1);
uint8_t t_203 = t_202;
switch (t_203) {
case INT64_C(1):
{
t_199 = 1;
break;
}
default: {
t_199 = 0;
break;
}
}
static const struct { int32_t len; char d[11]; } s_204 = { 10, { 100,114,97,103,82,97,100,105,117,115,0 } };
S_game_rows_At t_205 = f_get_game_rows(v20, ((tn_str *)&s_204));
float t_206 = f__number_hero_controls(v0, t_205, (90.0f));
float t_207 = tn_max_f32((16.0f), t_206);
static const struct { int32_t len; char d[7]; } s_208 = { 6, { 114,97,100,105,117,115,0 } };
S_game_rows_At t_209 = f_get_game_rows(v20, ((tn_str *)&s_208));
float t_210 = f__number_hero_controls(v0, t_209, (34.0f));
float t_211 = tn_max_f32((12.0f), t_210);
float t_212 = v30.f0;
float t_213 = v30.f1;
float t_214 = v31.f0;
float t_215 = v31.f1;
float t_216 = v32.f0;
float t_217 = v32.f1;
float t_218 = v32.f2;
S_hero_controls_HeroButton t_219 = (S_hero_controls_HeroButton){ .f0 = t_181, .f1 = t_184, .f2 = ((int32_t)t_192), .f3 = t_193, .f4 = t_199, .f5 = t_207, .f6 = t_211, .f7 = t_212, .f8 = t_213, .f9 = t_214, .f10 = t_215, .f11 = t_216, .f12 = t_217, .f13 = t_218 };
v34 = t_219;
static const struct { int32_t len; char d[4]; } s_220 = { 3, { 107,101,121,0 } };
S_game_rows_At t_221 = f_get_game_rows(v20, ((tn_str *)&s_220));
static const struct { int32_t len; char d[1]; } s_222 = { 0, { 0 } };
tn_str * t_223 = f_word_game_rows(v0, t_221, ((tn_str *)&s_222));
static const struct { int32_t len; char d[3]; } s_224 = { 2, { 105,100,0 } };
S_game_rows_At t_225 = f_get_game_rows(v20, ((tn_str *)&s_224));
tn_str * t_226 = f_word_game_rows(v0, t_225, v25);
static const struct { int32_t len; char d[5]; } s_227 = { 4, { 105,99,111,110,0 } };
S_game_rows_At t_228 = f_get_game_rows(v20, ((tn_str *)&s_227));
static const struct { int32_t len; char d[1]; } s_229 = { 0, { 0 } };
tn_str * t_230 = f_word_game_rows(v0, t_228, ((tn_str *)&s_229));
((void (*)(void *, S_hero_controls_HeroButton, tn_str *, tn_str *, tn_str *, tn_str *, tn_str *))*(void **)v5)(v5, v34, v24, t_223, v25, t_226, t_230);
}


}
static inline int64_t f__whole_hero_controls(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2) {
tn_str * v3;
int64_t v4;
int32_t v5;
int32_t v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_kind_of_game_rows(v0, v1);
if ((t_2 != 2)) {
int64_t t_3 = v2;
tn_release(mark); tn_del_out(dr_1); return t_3;
}
int32_t t_4 = v1.f0;
tn_str * t_5 = f_text_of_game_rows(v0, t_4);
v3 = t_5;
v4 = INT64_C(0);
int32_t t_6 = v3->len;
int32_t t_7 = t_6;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->d;
{
for (v5 = 0; v5 < t_7; v5++) {
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 16122905093, t_9, l_8);
int32_t t_10 = (uint8_t)((char *)d_8)[t_9];
v6 = t_10;
uint8_t t_11 = (v6 == 45);
if (t_11) {
t_11 = (v5 == 0);
}
if (t_11) {
continue;
}
uint8_t t_12 = (v6 < 48);
if (!t_12) {
t_12 = (v6 > 57);
}
uint8_t t_13 = t_12;
if (!t_13) {
t_13 = (v5 > 18);
}
if (t_13) {
double t_14 = f_number_game_rows(v0, v1);
int64_t t_15 = tn_f2i(t_14);
int64_t t_16 = t_15;
tn_release(mark); tn_del_out(dr_1); return t_16;
}
v4 = ((v4 * INT64_C(10)) + (((int64_t)v6) - INT64_C(48)));
}

}

int64_t t_17;
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 16122905098, t_18, v3->len);
int32_t t_19 = (uint8_t)v3->d[t_18];
uint8_t t_20 = (t_19 == 45);
switch (t_20) {
case INT64_C(1):
{
t_17 = (- v4);
break;
}
default: {
t_17 = v4;
break;
}
}
int64_t t_21 = t_17;
tn_release(mark); tn_del_out(dr_1); return t_21;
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130076, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
t_3 = (t_5 == 45);
}
v4 = t_3;
uint8_t t_6 = (v3 < v2);
if (t_6) {
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130077, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
uint8_t t_9 = (t_8 == 45);
if (!t_9) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130077, t_10, v0->len);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_12, 0)) tn_panic(1, 19344130084, t_13, l_12);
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
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 19344130087, 0, 0);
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
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130102, t_21, v0->len);
int32_t t_22 = (uint8_t)v0->d[t_21];
uint8_t t_23 = (t_22 == 101);
if (!t_23) {
int64_t t_24 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130102, t_24, v0->len);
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
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130104, t_27, v0->len);
int32_t t_28 = (uint8_t)v0->d[t_27];
t_26 = (t_28 == 45);
}
v12 = t_26;
uint8_t t_29 = (v11 < v2);
if (t_29) {
int64_t t_30 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130105, t_30, v0->len);
int32_t t_31 = (uint8_t)v0->d[t_30];
uint8_t t_32 = (t_31 == 45);
if (!t_32) {
int64_t t_33 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130105, t_33, v0->len);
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
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130106, t_36, v0->len);
int32_t t_37 = (uint8_t)v0->d[t_36];
t_35 = (t_37 >= 48);
}
uint8_t t_38 = t_35;
if (t_38) {
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v0->len, 0)) tn_panic(1, 19344130106, t_39, v0->len);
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
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_41, 0)) tn_panic(1, 19344130108, t_43, l_41);
int32_t t_44 = (uint8_t)((char *)d_41)[t_43];
t_42 = (t_44 >= 48);
}
uint8_t t_45 = t_42;
if (t_45) {
int64_t t_46 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_41, 0)) tn_panic(1, 19344130108, t_46, l_41);
int32_t t_47 = (uint8_t)((char *)d_41)[t_46];
t_45 = (t_47 <= 57);
}
if (!t_45) break;
if ((v13 < INT64_C(10000000000))) {
int64_t t_48 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_41, 0)) tn_panic(1, 19344130109, t_48, l_41);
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
if (__builtin_expect((int32_t)t_58 != t_58, 0)) tn_panic(17, 19344130119, t_58, 4);
int64_t t_59 = (int64_t)((int32_t)t_58);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_57->len, 0)) tn_panic(1, 19344130119, t_59, t_57->len);
double t_60 = ((double *)t_57->p)[t_59];
t_54 = (((double)v7) / t_60);
break;
}
default: {
S_0globals * t_61 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_62 = t_61->f262;
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 19344130119, v8, 4);
int64_t t_63 = (int64_t)((int32_t)v8);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 19344130119, t_63, t_62->len);
double t_64 = ((double *)t_62->p)[t_63];
t_54 = (((double)v7) * t_64);
break;
}
}
v14 = t_54;
} else {
tn_str * t_65 = tn_slice(v0, v1, (int64_t)v3, 19344130121);
v15 = t_65;
uint8_t t_66 = tn_is_float(v15, 19344130122);
if (t_66) {
double t_67 = tn_parse_float(v15, 19344130122);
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
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec2 f_shader_new_vec2_float_float(float v0, float v1) {
return ((S_vec2){ .f0 = v0, .f1 = v1 });
}
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
typedef struct vec2 { float x; float y; } vec2; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec2) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(vec2) == 4);
FL_STATIC_ASSERT(offsetof(vec2, x) == 0);
FL_STATIC_ASSERT(offsetof(vec2, y) == 4);
typedef struct StickHold { int32_t held; float x; float y; float dx; float dy; } StickHold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StickHold) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(StickHold) == 4);
FL_STATIC_ASSERT(offsetof(StickHold, held) == 0);
FL_STATIC_ASSERT(offsetof(StickHold, x) == 4);
FL_STATIC_ASSERT(offsetof(StickHold, y) == 8);
FL_STATIC_ASSERT(offsetof(StickHold, dx) == 12);
FL_STATIC_ASSERT(offsetof(StickHold, dy) == 16);
typedef struct StickLook { int32_t enabled; int32_t floating; float radius; float still; float left; float top; float right; float bottom; float x; float y; } StickLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StickLook) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(StickLook) == 4);
FL_STATIC_ASSERT(offsetof(StickLook, enabled) == 0);
FL_STATIC_ASSERT(offsetof(StickLook, floating) == 4);
FL_STATIC_ASSERT(offsetof(StickLook, radius) == 8);
FL_STATIC_ASSERT(offsetof(StickLook, still) == 12);
FL_STATIC_ASSERT(offsetof(StickLook, left) == 16);
FL_STATIC_ASSERT(offsetof(StickLook, top) == 20);
FL_STATIC_ASSERT(offsetof(StickLook, right) == 24);
FL_STATIC_ASSERT(offsetof(StickLook, bottom) == 28);
FL_STATIC_ASSERT(offsetof(StickLook, x) == 32);
FL_STATIC_ASSERT(offsetof(StickLook, y) == 36);
typedef struct HeroAim { int64_t locked; int64_t tapped; float until; int32_t tap; } HeroAim; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroAim) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroAim) == 8);
FL_STATIC_ASSERT(offsetof(HeroAim, locked) == 0);
FL_STATIC_ASSERT(offsetof(HeroAim, tapped) == 8);
FL_STATIC_ASSERT(offsetof(HeroAim, until) == 16);
FL_STATIC_ASSERT(offsetof(HeroAim, tap) == 20);
typedef struct HeroOrder { HeroAim aim; float move_x; float move_z; float aim_x; float aim_z; int32_t move_turn; int32_t move_part; int32_t aim_turn; int32_t aims; int32_t fires; } HeroOrder; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroOrder) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroOrder) == 8);
FL_STATIC_ASSERT(offsetof(HeroOrder, aim) == 0);
FL_STATIC_ASSERT(offsetof(HeroOrder, move_x) == 24);
FL_STATIC_ASSERT(offsetof(HeroOrder, move_z) == 28);
FL_STATIC_ASSERT(offsetof(HeroOrder, aim_x) == 32);
FL_STATIC_ASSERT(offsetof(HeroOrder, aim_z) == 36);
FL_STATIC_ASSERT(offsetof(HeroOrder, move_turn) == 40);
FL_STATIC_ASSERT(offsetof(HeroOrder, move_part) == 44);
FL_STATIC_ASSERT(offsetof(HeroOrder, aim_turn) == 48);
FL_STATIC_ASSERT(offsetof(HeroOrder, aims) == 52);
FL_STATIC_ASSERT(offsetof(HeroOrder, fires) == 56);
typedef struct HeroRules { float still; float cone; float sticky; float tap_fires; int32_t touch; int32_t pad; int32_t mouse; int32_t screen; int32_t mouse_aims; } HeroRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroRules) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroRules) == 4);
FL_STATIC_ASSERT(offsetof(HeroRules, still) == 0);
FL_STATIC_ASSERT(offsetof(HeroRules, cone) == 4);
FL_STATIC_ASSERT(offsetof(HeroRules, sticky) == 8);
FL_STATIC_ASSERT(offsetof(HeroRules, tap_fires) == 12);
FL_STATIC_ASSERT(offsetof(HeroRules, touch) == 16);
FL_STATIC_ASSERT(offsetof(HeroRules, pad) == 20);
FL_STATIC_ASSERT(offsetof(HeroRules, mouse) == 24);
FL_STATIC_ASSERT(offsetof(HeroRules, screen) == 28);
FL_STATIC_ASSERT(offsetof(HeroRules, mouse_aims) == 32);
typedef struct HeroFrame { float time; float turn; float move_x; float move_y; float aim_x; float aim_y; float pad_x; float pad_y; float pad_aim_x; float pad_aim_y; float keys_x; float keys_y; float mouse_x; float mouse_z; int32_t fire; } HeroFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroFrame) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroFrame) == 4);
FL_STATIC_ASSERT(offsetof(HeroFrame, time) == 0);
FL_STATIC_ASSERT(offsetof(HeroFrame, turn) == 4);
FL_STATIC_ASSERT(offsetof(HeroFrame, move_x) == 8);
FL_STATIC_ASSERT(offsetof(HeroFrame, move_y) == 12);
FL_STATIC_ASSERT(offsetof(HeroFrame, aim_x) == 16);
FL_STATIC_ASSERT(offsetof(HeroFrame, aim_y) == 20);
FL_STATIC_ASSERT(offsetof(HeroFrame, pad_x) == 24);
FL_STATIC_ASSERT(offsetof(HeroFrame, pad_y) == 28);
FL_STATIC_ASSERT(offsetof(HeroFrame, pad_aim_x) == 32);
FL_STATIC_ASSERT(offsetof(HeroFrame, pad_aim_y) == 36);
FL_STATIC_ASSERT(offsetof(HeroFrame, keys_x) == 40);
FL_STATIC_ASSERT(offsetof(HeroFrame, keys_y) == 44);
FL_STATIC_ASSERT(offsetof(HeroFrame, mouse_x) == 48);
FL_STATIC_ASSERT(offsetof(HeroFrame, mouse_z) == 52);
FL_STATIC_ASSERT(offsetof(HeroFrame, fire) == 56);
typedef struct HeroTarget { int64_t id; float dx; float dz; } HeroTarget; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroTarget) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroTarget) == 8);
FL_STATIC_ASSERT(offsetof(HeroTarget, id) == 0);
FL_STATIC_ASSERT(offsetof(HeroTarget, dx) == 8);
FL_STATIC_ASSERT(offsetof(HeroTarget, dz) == 12);
typedef struct HeroCast { int32_t aims; int32_t turn; int32_t far; } HeroCast; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroCast) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroCast) == 4);
FL_STATIC_ASSERT(offsetof(HeroCast, aims) == 0);
FL_STATIC_ASSERT(offsetof(HeroCast, turn) == 4);
FL_STATIC_ASSERT(offsetof(HeroCast, far) == 8);
typedef struct HeroGhost { float x; float z; float gone; } HeroGhost; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroGhost) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroGhost) == 4);
FL_STATIC_ASSERT(offsetof(HeroGhost, x) == 0);
FL_STATIC_ASSERT(offsetof(HeroGhost, z) == 4);
FL_STATIC_ASSERT(offsetof(HeroGhost, gone) == 8);
typedef struct HeroPoint { float x; float y; float u; float v; uint32_t color; } HeroPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroPoint) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroPoint) == 4);
FL_STATIC_ASSERT(offsetof(HeroPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(HeroPoint, y) == 4);
FL_STATIC_ASSERT(offsetof(HeroPoint, u) == 8);
FL_STATIC_ASSERT(offsetof(HeroPoint, v) == 12);
FL_STATIC_ASSERT(offsetof(HeroPoint, color) == 16);
typedef struct HeroButton { int32_t ability; int32_t step; int32_t pad; int32_t mode; int32_t shown; float drag; float radius; float left; float top; float x; float y; float r; float g; float b; } HeroButton; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroButton) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroButton) == 4);
FL_STATIC_ASSERT(offsetof(HeroButton, ability) == 0);
FL_STATIC_ASSERT(offsetof(HeroButton, step) == 4);
FL_STATIC_ASSERT(offsetof(HeroButton, pad) == 8);
FL_STATIC_ASSERT(offsetof(HeroButton, mode) == 12);
FL_STATIC_ASSERT(offsetof(HeroButton, shown) == 16);
FL_STATIC_ASSERT(offsetof(HeroButton, drag) == 20);
FL_STATIC_ASSERT(offsetof(HeroButton, radius) == 24);
FL_STATIC_ASSERT(offsetof(HeroButton, left) == 28);
FL_STATIC_ASSERT(offsetof(HeroButton, top) == 32);
FL_STATIC_ASSERT(offsetof(HeroButton, x) == 36);
FL_STATIC_ASSERT(offsetof(HeroButton, y) == 40);
FL_STATIC_ASSERT(offsetof(HeroButton, r) == 44);
FL_STATIC_ASSERT(offsetof(HeroButton, g) == 48);
FL_STATIC_ASSERT(offsetof(HeroButton, b) == 52);
typedef struct ButtonHold { int32_t held; int32_t icon; float dx; float dy; float ready; } ButtonHold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ButtonHold) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(ButtonHold) == 4);
FL_STATIC_ASSERT(offsetof(ButtonHold, held) == 0);
FL_STATIC_ASSERT(offsetof(ButtonHold, icon) == 4);
FL_STATIC_ASSERT(offsetof(ButtonHold, dx) == 8);
FL_STATIC_ASSERT(offsetof(ButtonHold, dy) == 12);
FL_STATIC_ASSERT(offsetof(ButtonHold, ready) == 16);
typedef struct HeroSettings { int32_t enabled; int32_t touch; int32_t mouse_aim; int32_t screen; float still; int32_t help_touch; int32_t help_pad; int32_t help_mouse; int32_t tap; float cone; float range; float sticky; float tap_time; float tap_fires; } HeroSettings; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeroSettings) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(HeroSettings) == 4);
FL_STATIC_ASSERT(offsetof(HeroSettings, enabled) == 0);
FL_STATIC_ASSERT(offsetof(HeroSettings, touch) == 4);
FL_STATIC_ASSERT(offsetof(HeroSettings, mouse_aim) == 8);
FL_STATIC_ASSERT(offsetof(HeroSettings, screen) == 12);
FL_STATIC_ASSERT(offsetof(HeroSettings, still) == 16);
FL_STATIC_ASSERT(offsetof(HeroSettings, help_touch) == 20);
FL_STATIC_ASSERT(offsetof(HeroSettings, help_pad) == 24);
FL_STATIC_ASSERT(offsetof(HeroSettings, help_mouse) == 28);
FL_STATIC_ASSERT(offsetof(HeroSettings, tap) == 32);
FL_STATIC_ASSERT(offsetof(HeroSettings, cone) == 36);
FL_STATIC_ASSERT(offsetof(HeroSettings, range) == 40);
FL_STATIC_ASSERT(offsetof(HeroSettings, sticky) == 44);
FL_STATIC_ASSERT(offsetof(HeroSettings, tap_time) == 48);
FL_STATIC_ASSERT(offsetof(HeroSettings, tap_fires) == 52);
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
#ifndef FL_TYPE_fl_arr_HeroTarget
#define FL_TYPE_fl_arr_HeroTarget
typedef struct { HeroTarget *ptr; int64_t len; } fl_arr_HeroTarget;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeroTarget) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__bool
#define FL_TYPE_fl_fn_f32_f32__bool
typedef struct { bool (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_HeroPoint
#define FL_TYPE_fl_arr_HeroPoint
typedef struct { HeroPoint *ptr; int64_t len; } fl_arr_HeroPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeroPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StickLook
#define FL_TYPE_fl_arr_StickLook
typedef struct { StickLook *ptr; int64_t len; } fl_arr_StickLook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StickLook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StickHold
#define FL_TYPE_fl_arr_StickHold
typedef struct { StickHold *ptr; int64_t len; } fl_arr_StickHold;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StickHold) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HeroButton
#define FL_TYPE_fl_arr_HeroButton
typedef struct { HeroButton *ptr; int64_t len; } fl_arr_HeroButton;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeroButton) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ButtonHold
#define FL_TYPE_fl_arr_ButtonHold
typedef struct { ButtonHold *ptr; int64_t len; } fl_arr_ButtonHold;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ButtonHold) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HeroSettings
#define FL_TYPE_fl_arr_HeroSettings
typedef struct { HeroSettings *ptr; int64_t len; } fl_arr_HeroSettings;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeroSettings) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_HeroButton_str_str_str_str_str__void
#define FL_TYPE_fl_fn_HeroButton_str_str_str_str_str__void
typedef struct { void (*fn)(void *ctx, HeroButton, fl_str, fl_str, fl_str, fl_str, fl_str); void *ctx; } fl_fn_HeroButton_str_str_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_HeroButton_str_str_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_int_long__void
#define FL_TYPE_fl_fn_str_int_long__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t, int64_t); void *ctx; } fl_fn_str_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int_long__void) == FL_ALIGNOF(void *));
#endif
StickHold nemi_fdg_stick_begin(StickLook look, StickHold was, vec2 at, vec2 screen);
StickHold nemi_fdg_stick_move(StickLook look, StickHold was, vec2 at);
vec2 nemi_fdg_stick_value(StickLook look, StickHold s);
vec2 nemi_fdg_hero_ground(float x, float y, float turn);
HeroOrder nemi_fdg_hero_frame(HeroRules r, HeroFrame f, fl_arr_HeroTarget targets, HeroAim was);
HeroCast nemi_fdg_hero_cast(float x, float y, float turn);
HeroGhost nemi_fdg_hero_flee(HeroGhost was, float x, float z, float step, fl_fn_f32_f32__bool free);
fl_arr_HeroPoint nemi_fdg_hero_picture(fl_arr_StickLook looks, fl_arr_StickHold holds, fl_arr_HeroButton buttons, fl_arr_ButtonHold now, vec2 screen, int32_t flees, float fleeing);
fl_arr_HeroPoint nemi_fdg_hero_lock(float x, float y, float radius, float time);
void nemi_fdg_hero_read(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_arr_str abilities, int32_t flees, fl_arr_HeroSettings settings, fl_arr_StickLook sticks, fl_fn_HeroButton_str_str_str_str_str__void button, fl_fn_str_int_long__void order);
static inline vec2 fl_out_vec2(S_vec2 v) { vec2 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_vec2 fl_in_vec2(vec2 v) { S_vec2 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec2) == sizeof(S_vec2));
static inline StickHold fl_out_StickHold(S_hero_controls_StickHold v) { StickHold r; memcpy(&r, &v, sizeof r); return r; }
static inline S_hero_controls_StickHold fl_in_StickHold(StickHold v) { S_hero_controls_StickHold r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(StickHold) == sizeof(S_hero_controls_StickHold));
static inline S_hero_controls_StickLook fl_in_StickLook(StickLook v) { S_hero_controls_StickLook r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(StickLook) == sizeof(S_hero_controls_StickLook));
static inline S_hero_controls_HeroAim fl_in_HeroAim(HeroAim v) { S_hero_controls_HeroAim r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(HeroAim) == sizeof(S_hero_controls_HeroAim));
static inline HeroOrder fl_out_HeroOrder(S_hero_controls_HeroOrder v) { HeroOrder r; memcpy(&r, &v, sizeof r); return r; }
static inline S_hero_controls_HeroRules fl_in_HeroRules(HeroRules v) { S_hero_controls_HeroRules r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(HeroRules) == sizeof(S_hero_controls_HeroRules));
static inline S_hero_controls_HeroFrame fl_in_HeroFrame(HeroFrame v) { S_hero_controls_HeroFrame r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(HeroFrame) == sizeof(S_hero_controls_HeroFrame));
static inline HeroCast fl_out_HeroCast(S_hero_controls_HeroCast v) { HeroCast r; memcpy(&r, &v, sizeof r); return r; }
static inline HeroGhost fl_out_HeroGhost(S_hero_controls_HeroGhost v) { HeroGhost r; memcpy(&r, &v, sizeof r); return r; }
static inline S_hero_controls_HeroGhost fl_in_HeroGhost(HeroGhost v) { S_hero_controls_HeroGhost r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(HeroGhost) == sizeof(S_hero_controls_HeroGhost));
static inline HeroButton fl_out_HeroButton(S_hero_controls_HeroButton v) { HeroButton r; memcpy(&r, &v, sizeof r); return r; }
static uint8_t fl_tramp_1aa0aac2(void *self, float b0, float b1) {
	bool r = ((bool (*)(void *, float, float))((void **)self)[1])(((void **)self)[2], (float)(b0), (float)(b1));
	return (uint8_t)((r) != 0);
}
static void fl_tramp_2cc4e0a5(void *self, S_hero_controls_HeroButton b0, tn_str * b1, tn_str * b2, tn_str * b3, tn_str * b4, tn_str * b5) {
	((void (*)(void *, HeroButton, fl_str, fl_str, fl_str, fl_str, fl_str))((void **)self)[1])(((void **)self)[2], fl_out_HeroButton(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len }, (fl_str){ tn_lib_cstr(b2), (b2)->len }, (fl_str){ tn_lib_cstr(b3), (b3)->len }, (fl_str){ tn_lib_cstr(b4), (b4)->len }, (fl_str){ tn_lib_cstr(b5), (b5)->len });
}
static void fl_tramp_e7661bee(void *self, tn_str * b0, int32_t b1, int64_t b2) {
	((void (*)(void *, fl_str, int32_t, int64_t))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len }, (int32_t)(b1), (int64_t)(b2));
}
__attribute__((visibility("default"))) StickHold nemi_fdg_stick_begin(StickLook fl_a0, StickHold fl_a1, vec2 fl_a2, vec2 fl_a3) {
	{
		tn_lib_ok(); // a short call
		S_hero_controls_StickHold x = f_stick_begin_view_hero(fl_in_StickLook(fl_a0), fl_in_StickHold(fl_a1), fl_in_vec2(fl_a2), fl_in_vec2(fl_a3));
		return fl_out_StickHold(x);
	}
}
__attribute__((visibility("default"))) StickHold nemi_fdg_stick_move(StickLook fl_a0, StickHold fl_a1, vec2 fl_a2) {
	{
		tn_lib_ok(); // a short call
		S_hero_controls_StickHold x = f_stick_move_view_hero(fl_in_StickLook(fl_a0), fl_in_StickHold(fl_a1), fl_in_vec2(fl_a2));
		return fl_out_StickHold(x);
	}
}
__attribute__((visibility("default"))) vec2 nemi_fdg_stick_value(StickLook fl_a0, StickHold fl_a1) {
	{
		tn_lib_ok(); // a short call
		S_vec2 x = f_stick_value_view_hero(fl_in_StickLook(fl_a0), fl_in_StickHold(fl_a1));
		return fl_out_vec2(x);
	}
}
__attribute__((visibility("default"))) vec2 nemi_fdg_hero_ground(float fl_a0, float fl_a1, float fl_a2) {
	{
		tn_lib_ok(); // a short call
		S_vec2 x = f_on_ground_view_hero((float)(fl_a0), (float)(fl_a1), (float)(fl_a2));
		return fl_out_vec2(x);
	}
}
__attribute__((visibility("default"))) HeroOrder nemi_fdg_hero_frame(HeroRules fl_a0, HeroFrame fl_a1, fl_arr_HeroTarget fl_a2, HeroAim fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_hero_controls_HeroRules q0 = fl_in_HeroRules(fl_a0);
		S_hero_controls_HeroFrame q1 = fl_in_HeroFrame(fl_a1);
		S_hero_controls_HeroAim q3 = fl_in_HeroAim(fl_a3);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_hero_controls_HeroTarget));
		S_hero_controls_HeroOrder x = f_frame_view_hero(q0, q1, q2, q3);
		tn_lib_ok();
		HeroOrder r = fl_out_HeroOrder(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	HeroOrder r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) HeroCast nemi_fdg_hero_cast(float fl_a0, float fl_a1, float fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		S_hero_controls_HeroCast x = f_cast_view_hero(q0, q1, q2);
		tn_lib_ok();
		HeroCast r = fl_out_HeroCast(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	HeroCast r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) HeroGhost nemi_fdg_hero_flee(HeroGhost fl_a0, float fl_a1, float fl_a2, float fl_a3, fl_fn_f32_f32__bool fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_hero_controls_HeroGhost q0 = fl_in_HeroGhost(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		void * q4 = tn_lib_closure((void *)fl_tramp_1aa0aac2, (void *)(fl_a4).fn, (fl_a4).ctx);
		S_hero_controls_HeroGhost x = f_flee_view_hero(q0, q1, q2, q3, q4);
		tn_lib_ok();
		HeroGhost r = fl_out_HeroGhost(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	HeroGhost r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_HeroPoint nemi_fdg_hero_picture(fl_arr_StickLook fl_a0, fl_arr_StickHold fl_a1, fl_arr_HeroButton fl_a2, fl_arr_ButtonHold fl_a3, vec2 fl_a4, int32_t fl_a5, float fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec2 q4 = fl_in_vec2(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		float q6 = (float)(fl_a6);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_hero_controls_StickLook));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_hero_controls_StickHold));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_hero_controls_HeroButton));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_hero_controls_ButtonHold));
		tn_arr * x = f_picture_view_hero(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_HeroPoint r = (fl_arr_HeroPoint){ (HeroPoint *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_HeroPoint r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_HeroPoint nemi_fdg_hero_lock(float fl_a0, float fl_a1, float fl_a2, float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		tn_arr * x = f_lock_view_hero(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_HeroPoint r = (fl_arr_HeroPoint){ (HeroPoint *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_HeroPoint r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_hero_read(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_str fl_a2, int32_t fl_a3, fl_arr_HeroSettings fl_a4, fl_arr_StickLook fl_a5, fl_fn_HeroButton_str_str_str_str_str__void fl_a6, fl_fn_str_int_long__void fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		int32_t q3 = (int32_t)(fl_a3);
		void * q6 = tn_lib_closure((void *)fl_tramp_2cc4e0a5, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp_e7661bee, (void *)(fl_a7).fn, (fl_a7).ctx);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_hero_controls_HeroSettings));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_hero_controls_StickLook));
		f_read_view_hero(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
