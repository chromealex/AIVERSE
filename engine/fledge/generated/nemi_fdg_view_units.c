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
typedef struct S_pose_play_PlayTrack S_pose_play_PlayTrack;
typedef struct S_pose_play_PlayLayer S_pose_play_PlayLayer;
typedef struct S_pose_play_PlayExtra S_pose_play_PlayExtra;
typedef struct S_pose_play_Clips S_pose_play_Clips;
typedef struct S_pose_play_PlayWish S_pose_play_PlayWish;
typedef struct S_trees_Spot S_trees_Spot;
typedef struct S_unit_look_Talk S_unit_look_Talk;
typedef struct S_unit_look_UnitClips S_unit_look_UnitClips;
typedef struct S_unit_look__Step S_unit_look__Step;
typedef struct S_unit_look_UnitMove S_unit_look_UnitMove;
typedef struct S_unit_look_UnitFacts S_unit_look_UnitFacts;
typedef struct S_unit_look_UnitPart S_unit_look_UnitPart;
typedef struct S_unit_look_UnitShadow S_unit_look_UnitShadow;
typedef struct S_unit_look_UnitLook S_unit_look_UnitLook;
typedef struct S_unit_motion_UnitMotion S_unit_motion_UnitMotion;
typedef struct S_unit_motion_UnitNow S_unit_motion_UnitNow;
typedef struct S_unit_motion_UnitStep S_unit_motion_UnitStep;
typedef struct S_unit_motion_UnitExtra S_unit_motion_UnitExtra;
typedef struct S_unit_motion_Player S_unit_motion_Player;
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
struct S_pose_play_PlayTrack { int32_t f0; int32_t f1; float f2; float f3; float f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_play_PlayTrack) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayTrack, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayTrack, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayTrack, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayTrack, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayTrack, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayTrack, f5) == 20, "layout");
_Static_assert(sizeof(struct S_pose_play_PlayTrack) == 24, "layout");
#endif
struct S_pose_play_PlayLayer { S_pose_play_PlayTrack f0; S_pose_play_PlayTrack f1; float f2; float f3; float f4; float f5; float f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_play_PlayLayer) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayLayer, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayLayer, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayLayer, f2) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayLayer, f3) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayLayer, f4) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayLayer, f5) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayLayer, f6) == 64, "layout");
_Static_assert(sizeof(struct S_pose_play_PlayLayer) == 68, "layout");
#endif
struct S_pose_play_PlayExtra { int32_t f0; float f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_play_PlayExtra) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayExtra, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayExtra, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayExtra, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayExtra, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayExtra, f4) == 16, "layout");
_Static_assert(sizeof(struct S_pose_play_PlayExtra) == 20, "layout");
#endif
struct S_pose_play_PlayWish { int32_t f0; float f1; float f2; float f3; uint8_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_play_PlayWish) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayWish, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayWish, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayWish, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayWish, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayWish, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_PlayWish, f5) == 17, "layout");
_Static_assert(sizeof(struct S_pose_play_PlayWish) == 20, "layout");
#endif
struct S_trees_Spot { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_trees_Spot) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f2) == 16, "layout");
_Static_assert(sizeof(struct S_trees_Spot) == 24, "layout");
#endif
struct S_unit_look_UnitClips { float f0; float f1; float f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look_UnitClips) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitClips, f9) == 36, "layout");
_Static_assert(sizeof(struct S_unit_look_UnitClips) == 40, "layout");
#endif
struct S_unit_look__Step { int32_t f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look__Step) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look__Step, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look__Step, f1) == 4, "layout");
_Static_assert(sizeof(struct S_unit_look__Step) == 8, "layout");
#endif
struct S_unit_look_UnitMove { S_vec3 f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look_UnitMove) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f13) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f14) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f15) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f16) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f17) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f18) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitMove, f19) == 84, "layout");
_Static_assert(sizeof(struct S_unit_look_UnitMove) == 88, "layout");
#endif
struct S_unit_look_UnitFacts { float f0; float f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look_UnitFacts) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitFacts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitFacts, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitFacts, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitFacts, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitFacts, f4) == 16, "layout");
_Static_assert(sizeof(struct S_unit_look_UnitFacts) == 20, "layout");
#endif
struct S_unit_look_UnitPart { S_vec3 f0; S_vec3 f1; float f2; float f3; float f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look_UnitPart) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitPart, f11) == 60, "layout");
_Static_assert(sizeof(struct S_unit_look_UnitPart) == 64, "layout");
#endif
struct S_unit_look_UnitShadow { float f0; float f1; float f2; float f3; float f4; int32_t f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look_UnitShadow) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitShadow, f7) == 28, "layout");
_Static_assert(sizeof(struct S_unit_look_UnitShadow) == 32, "layout");
#endif
struct S_unit_look_UnitLook { float f0; S_vec3 f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; int32_t f10; int32_t f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; int32_t f17; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look_UnitLook) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f13) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f14) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f15) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f16) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_UnitLook, f17) == 76, "layout");
_Static_assert(sizeof(struct S_unit_look_UnitLook) == 80, "layout");
#endif
struct S_unit_motion_UnitMotion { S_vec3 f0; S_vec3 f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; float f13; float f14; float f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; uint8_t f20; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_motion_UnitMotion) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f13) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f14) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f15) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f16) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f17) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f18) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f19) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitMotion, f20) == 96, "layout");
_Static_assert(sizeof(struct S_unit_motion_UnitMotion) == 100, "layout");
#endif
struct S_unit_motion_UnitNow { S_vec3 f0; S_vec3 f1; float f2; float f3; float f4; float f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_motion_UnitNow) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitNow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitNow, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitNow, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitNow, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitNow, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitNow, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitNow, f6) == 40, "layout");
_Static_assert(sizeof(struct S_unit_motion_UnitNow) == 44, "layout");
#endif
struct S_unit_motion_UnitStep { int32_t f0; int32_t f1; int32_t f2; int32_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_motion_UnitStep) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitStep, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitStep, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitStep, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitStep, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitStep, f4) == 16, "layout");
_Static_assert(sizeof(struct S_unit_motion_UnitStep) == 20, "layout");
#endif
struct S_unit_motion_UnitExtra { int32_t f0; int32_t f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_motion_UnitExtra) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitExtra, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitExtra, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_UnitExtra, f2) == 8, "layout");
_Static_assert(sizeof(struct S_unit_motion_UnitExtra) == 12, "layout");
#endif
struct S_number_prefix_Parsed { double f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_number_prefix_Parsed) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f0) == 8, "layout");
_Static_assert(sizeof(struct S_number_prefix_Parsed) == 16, "layout");
#endif
typedef struct { int32_t tag; float v0_0; } E_5ad6f36e;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_5ad6f36e) == 8, "layout");
_Static_assert(__builtin_offsetof(E_5ad6f36e, v0_0) == 4, "layout");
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
struct S_pose_play_Clips { void * f1; int32_t f0; };
_Static_assert((sizeof(struct S_pose_play_Clips) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_Clips, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_play_Clips, f0) == 8, "layout");
#else
struct S_pose_play_Clips { int32_t f0; void * f1; };
#endif
struct S_unit_look_Talk { void * f0; void * f1; tn_str * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_look_Talk) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_Talk, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_Talk, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_look_Talk, f2) == 16, "layout");
#endif
struct S_unit_motion_Player { tn_arr * f0; tn_arr * f1; tn_arr * f2; S_pose_play_Clips * f3; tn_arr * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_unit_motion_Player) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_Player, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_Player, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_Player, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_Player, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_unit_motion_Player, f4) == 32, "layout");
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
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_72;
_Static_assert((sizeof(V_caa9cd69_72) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_72, f0) == 8, "layout");
#else
struct S_view_fields_Block { int64_t f5; S_game_rows_Doc * f0; S_game_rows_At f1; int32_t f2; int32_t f3; int32_t f4; int32_t f6; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_72;
#endif
typedef struct { int32_t tag; S_unit_look_UnitMove f0; } V_9b05dc8c;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_9b05dc8c) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(V_9b05dc8c, f0) == 4, "layout");
#endif
typedef struct { int32_t tag; S_unit_look_UnitPart f0; } V_8e8ce737;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_8e8ce737) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(V_8e8ce737, f0) == 4, "layout");
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define x_atan2f atan2f
static S_game_rows_Doc * f__rows_of_view_units(tn_arr * v0, tn_arr * v1);
static tn_str * f_look_view_units(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7, void * v8);
static tn_arr * f_clips_view_units(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, tn_arr * v4, tn_str * v5, void * v6, void * v7);
static tn_arr * f_moves_view_units(tn_arr * v0, tn_arr * v1, S_unit_look_UnitFacts v2, int32_t v3, void * v4, void * v5);
static tn_arr * f_parts_view_units(tn_arr * v0, tn_arr * v1, tn_str * v2, void * v3, void * v4);
static tn_str * f_shadow_view_units(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f_first_models_view_units(tn_arr * v0, tn_arr * v1, int32_t v2);
static tn_str * f_kind_name_view_units(int32_t v0);
static void f_unit_step(int32_t v0, tn_arr * v1, S_unit_motion_UnitNow v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int32_t v10, void * v11, int32_t v12, int32_t v13, uint8_t v14, void * v15);
static inline int32_t f_unit_state(S_unit_motion_UnitMotion v0, int32_t v1, uint8_t v2);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_pose_play_PlayTrack f_nothing_pose_play(void);
static inline uint8_t f__finite_pose_play(float v0);
static inline float f__between_pose_play(float v0, float v1, float v2);
static inline float f__rate_pose_play(float v0);
static inline float f_around_pose_play(float v0, float v1);
static inline float f_towards_pose_play(float v0, float v1, float v2);
static inline float f__start_pose_play(float v0, float v1, uint8_t v2);
static inline S_pose_play_PlayLayer f_play_pose_play(S_pose_play_PlayLayer v0, uint8_t v1, S_pose_play_PlayWish v2, S_pose_play_Clips * v3);
static inline S_pose_play_PlayLayer f_stop_pose_play(S_pose_play_PlayLayer v0, uint8_t v1, float v2);
static inline S_pose_play_PlayLayer f_mix_pose_play(S_pose_play_PlayLayer v0, int32_t v1, float v2, int32_t v3);
static inline uint8_t f_finished_pose_play(S_pose_play_PlayTrack v0, float v1);
static inline S_pose_play_PlayTrack f__on_pose_play(S_pose_play_PlayTrack v0, float v1, S_pose_play_Clips * v2);
static void f_go_on_pose_play(tn_arr * v0, tn_arr * v1, float v2, S_pose_play_Clips * v3);
static void f__warn_unit_look(S_unit_look_Talk * v0, tn_str * v1);
static void f__name_unit_look(S_unit_look_Talk * v0, tn_str * v1);
static inline int32_t f__find_unit_look(S_unit_look_Talk * v0, int32_t v1, tn_str * v2);
static inline S_vec3 f__numbers_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, S_vec3 v2);
static tn_arr * f__items_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f__text_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f_state_bit(tn_str * v0);
static inline int32_t f__event_unit_look(tn_str * v0);
static inline int32_t f__bit_unit_look(S_unit_look_Talk * v0, tn_str * v1, tn_str * v2);
static inline int32_t f__when(S_unit_look_Talk * v0, S_game_rows_Doc * v1, S_game_rows_At v2, tn_str * v3);
static tn_arr * f__kinds_unit_look(void);
static tn_str * f_kind_name_unit_look(int32_t v0);
static tn_arr * f__guesses_unit_look(int32_t v0);
static inline S_unit_look_UnitClips f__usual_unit_look(int32_t v0, float v1);
static void f__by_speed_unit_look(tn_arr * v0);
static E_5ad6f36e f__starting(tn_str * v0);
static tn_str * f__without_number(tn_str * v0);
static tn_arr * f__guessed(int32_t v0, tn_arr * v1);
static tn_arr * f_clips_unit_look(S_game_rows_Doc * v0, tn_arr * v1, float v2, tn_arr * v3, S_unit_look_Talk * v4);
static inline int32_t f__play_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, tn_arr * v3, S_unit_look_Talk * v4);
static void f__play_one(tn_str * v0, int32_t v1, tn_arr * v2, S_unit_look_Talk * v3);
static void f__events_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, tn_arr * v3, S_unit_look_Talk * v4);
static tn_arr * f__steps_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, S_unit_look_Talk * v3);
static inline S_unit_look_UnitClips f__clip_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, S_unit_look_UnitClips v3, tn_arr * v4, S_unit_look_Talk * v5);
static inline S_unit_look_UnitMove f__still_unit_look(void);
static inline S_unit_look_UnitMove f__moved_unit_look(S_vec3 v0, float v1);
static inline S_unit_look_UnitMove f__turned_unit_look(S_vec3 v0, float v1);
static inline S_unit_look_UnitMove f__burst_unit_look(int32_t v0, S_vec3 v1, float v2, int32_t v3, float v4, float v5);
static inline S_unit_look_UnitMove f__follower(S_vec3 v0, int32_t v1, float v2, float v3, float v4);
static tn_enum * f__ready_unit_look(tn_str * v0);
static tn_enum * f__move_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, float v2, S_unit_look_Talk * v3);
static tn_enum * f__described_unit_look(S_game_rows_Doc * v0, S_view_fields_Block * v1, S_unit_look_UnitMove v2, float v3, S_unit_look_Talk * v4);
static tn_arr * f_moves_unit_look(S_game_rows_Doc * v0, S_unit_look_UnitFacts v1, int32_t v2, S_unit_look_Talk * v3);
static void f__give_unit_look(tn_arr * v0, tn_str * v1);
static void f__sink_unit_look(tn_arr * v0, float v1, float v2);
static void f__usual_moves(S_unit_look_UnitFacts v0, tn_arr * v1);
static inline S_unit_look_UnitPart f__part_unit_look(int32_t v0);
static inline int32_t f__node_unit_look(S_unit_look_Talk * v0, S_game_rows_Doc * v1, S_game_rows_At v2, tn_str * v3);
static tn_arr * f_parts_unit_look(S_game_rows_Doc * v0, S_unit_look_Talk * v1);
static inline S_unit_look_UnitPart f__socket(S_game_rows_Doc * v0, S_game_rows_At v1, S_unit_look_Talk * v2);
static void f__poses_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2, S_unit_look_Talk * v3);
static tn_enum * f__effect_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, S_unit_look_Talk * v2);
static inline int32_t f__byte_unit_look(float v0);
static tn_str * f_shadow_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2);
static inline uint8_t f__finite_unit_look(float v0);
static inline float f__nth_unit_look(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, float v3);
static inline float f__squared_unit_look(float v0);
static tn_str * f_read_unit_look(S_game_rows_Doc * v0, uint8_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_unit_look_Talk * v6);
static void f__sizes_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2, float v3, tn_arr * v4, S_unit_look_Talk * v5);
static tn_arr * f_first_models_unit_look(S_game_rows_Doc * v0, int32_t v1);
static inline float f_atan2f_unit_motion(float v0, float v1);
static inline float f__wrap_unit_motion(float v0);
static inline float f__yaw_unit_motion(S_vec3 v0);
static inline uint8_t f__fresh_unit_motion(float v0, float v1);
static inline float f__between_unit_motion(float v0, float v1, float v2);
static inline S_unit_motion_UnitMotion f_go_unit_motion(S_unit_motion_UnitMotion v0, S_unit_motion_UnitNow v1);
static inline uint8_t f_moves_unit_motion(S_unit_motion_UnitMotion v0, S_unit_motion_UnitNow v1);
static inline int32_t f_state_of_unit_motion(S_unit_motion_UnitMotion v0, int32_t v1, uint8_t v2);
static inline int32_t f__pick_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2);
static void f__mask_unit_motion(S_unit_motion_Player * v0, int32_t v1, int32_t v2);
static void f__play_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2, uint8_t v3);
static void f__stop_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2);
static inline uint8_t f__over_unit_motion(S_unit_motion_Player * v0, int32_t v1);
static inline uint8_t f__has_unit_motion(S_unit_motion_Player * v0, int32_t v1);
static inline int32_t f_act_unit_motion(S_unit_motion_Player * v0, S_unit_motion_UnitMotion v1, S_unit_motion_UnitNow v2, int32_t v3, uint8_t v4);
static inline int32_t f__wanted_unit_motion(S_unit_motion_Player * v0, int32_t v1, uint8_t v2);
static void f__mix_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2);
static void f__pace_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2, S_unit_motion_UnitNow v3);
static void f_add_unit_motion(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f_hold_unit_motion(S_unit_motion_Player * v0, int32_t v1, int32_t v2, uint8_t v3, float v4, float v5);
static inline S_unit_motion_UnitMotion f_heard_unit_motion(S_unit_motion_Player * v0, S_unit_motion_UnitMotion v1, int32_t v2, void * v3);
static void f__heard_unit_motion(S_unit_motion_Player * v0, int32_t v1, int32_t v2, float v3, void * v4);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static inline uint8_t f_is_object_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_text_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_number_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_true_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int64_t f__mark_view_fields(int32_t v0, int32_t v1);
static S_view_fields_Block * f_open_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f__is_view_fields(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static inline S_game_rows_At f_part_view_fields(S_view_fields_Block * v0, tn_str * v1);
static inline uint8_t f_has_view_fields(S_view_fields_Block * v0, tn_str * v1);
static tn_str * f_word_view_fields(S_view_fields_Block * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_flag_view_fields(S_view_fields_Block * v0, tn_str * v1, uint8_t v2);
static inline float f_number_view_fields(S_view_fields_Block * v0, tn_str * v1, float v2);
static inline float f_number_at_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, float v2);
static inline float f_within_view_fields(float v0, float v1, float v2);
static tn_enum * f_list_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_game_rows_Doc * f__rows_of_view_units(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
return t_1;
}
static tn_str * f_look_view_units(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7, void * v8) {
S_game_rows_Doc * t_1 = f__rows_of_view_units(v0, v1);
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_unit_look_Talk * t_3 = tn_alloc(sizeof(S_unit_look_Talk));
t_3->f0 = v8;
t_3->f1 = v7;
t_3->f2 = ((tn_str *)&s_2);
tn_str * t_4 = f_read_unit_look(t_1, v2, v3, v4, v5, v6, t_3);
return t_4;
}
static tn_arr * f_clips_view_units(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, tn_arr * v4, tn_str * v5, void * v6, void * v7) {
S_game_rows_Doc * t_1 = f__rows_of_view_units(v0, v1);
S_unit_look_Talk * t_2 = tn_alloc(sizeof(S_unit_look_Talk));
t_2->f0 = v7;
t_2->f1 = v6;
t_2->f2 = v5;
tn_arr * t_3 = f_clips_unit_look(t_1, v2, v3, v4, t_2);
return t_3;
}
static tn_arr * f_moves_view_units(tn_arr * v0, tn_arr * v1, S_unit_look_UnitFacts v2, int32_t v3, void * v4, void * v5) {
S_game_rows_Doc * t_1 = f__rows_of_view_units(v0, v1);
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_unit_look_Talk * t_3 = tn_alloc(sizeof(S_unit_look_Talk));
t_3->f0 = v5;
t_3->f1 = v4;
t_3->f2 = ((tn_str *)&s_2);
tn_arr * t_4 = f_moves_unit_look(t_1, v2, v3, t_3);
return t_4;
}
static tn_arr * f_parts_view_units(tn_arr * v0, tn_arr * v1, tn_str * v2, void * v3, void * v4) {
S_game_rows_Doc * t_1 = f__rows_of_view_units(v0, v1);
S_unit_look_Talk * t_2 = tn_alloc(sizeof(S_unit_look_Talk));
t_2->f0 = v4;
t_2->f1 = v3;
t_2->f2 = v2;
tn_arr * t_3 = f_parts_unit_look(t_1, t_2);
return t_3;
}
static tn_str * f_shadow_view_units(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = f__rows_of_view_units(v0, v1);
tn_ks = ks; tn_ksd = 0;
tn_str * t_2 = f_shadow_unit_look(t_1, ((S_game_rows_At){ .f0 = 0 }), v2);
return t_2;
}
static tn_arr * f_first_models_view_units(tn_arr * v0, tn_arr * v1, int32_t v2) {
S_game_rows_Doc * t_1 = f__rows_of_view_units(v0, v1);
tn_arr * t_2 = f_first_models_unit_look(t_1, v2);
return t_2;
}
static tn_str * f_kind_name_view_units(int32_t v0) {
tn_str * t_1 = f_kind_name_unit_look(v0);
return t_1;
}
static void f_unit_step(int32_t v0, tn_arr * v1, S_unit_motion_UnitNow v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, int32_t v10, void * v11, int32_t v12, int32_t v13, uint8_t v14, void * v15) {
S_unit_motion_UnitMotion v16;
uint8_t v17;
S_pose_play_Clips * v18;
S_unit_motion_Player * v19;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 26407338031, t_1, v1->len);
S_unit_motion_UnitMotion t_2 = ((S_unit_motion_UnitMotion *)v1->p)[t_1];
v16 = t_2;
if ((v0 < 2)) {
S_unit_motion_UnitMotion t_3 = f_go_unit_motion(v16, v2);
v16 = t_3;
uint8_t t_4 = f_moves_unit_motion(v16, v2);
v17 = t_4;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 26407338035, t_5, v3->len);
((S_unit_motion_UnitStep *)v3->p)[t_5].f4 = v17;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 26407338036, t_6, v3->len);
int32_t t_7 = v2.f6;
int32_t t_8 = f_state_of_unit_motion(v16, t_7, v17);
((S_unit_motion_UnitStep *)v3->p)[t_6].f0 = t_8;
}
if ((v0 > 0)) {
S_pose_play_Clips * t_9 = tn_alloc(sizeof(S_pose_play_Clips));
t_9->f0 = v10;
t_9->f1 = v11;
v18 = t_9;
S_unit_motion_Player * t_10 = tn_alloc(sizeof(S_unit_motion_Player));
t_10->f0 = v4;
t_10->f1 = v5;
t_10->f2 = v7;
t_10->f3 = v18;
t_10->f4 = v3;
v19 = t_10;
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 26407338041, t_11, v3->len);
int32_t t_12 = ((S_unit_motion_UnitStep *)v3->p)[t_11].f0;
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 26407338041, t_13, v3->len);
uint8_t t_14 = ((S_unit_motion_UnitStep *)v3->p)[t_13].f4;
int32_t t_15 = f_act_unit_motion(v19, v16, v2, t_12, t_14);
v16.f19 = t_15;
int32_t t_16 = v9->len;
if ((t_16 > 0)) {
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v3->len, 0)) tn_panic(1, 26407338042, t_17, v3->len);
int32_t t_18 = ((S_unit_motion_UnitStep *)v3->p)[t_17].f0;
f_add_unit_motion(v8, v9, t_18, v10);
}
if ((v12 >= 0)) {
float t_19 = v16.f7;
float t_20 = v2.f2;
f_hold_unit_motion(v19, v12, v13, v14, t_19, t_20);
}
float t_21 = v2.f2;
f_go_on_pose_play(v7, v8, t_21, v18);
S_unit_motion_UnitMotion t_22 = f_heard_unit_motion(v19, v16, v6, v15);
v16 = t_22;
}
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 26407338047, t_23, v1->len);
((S_unit_motion_UnitMotion *)v1->p)[t_23] = v16;
}
static inline int32_t f_unit_state(S_unit_motion_UnitMotion v0, int32_t v1, uint8_t v2) {
int32_t t_1 = f_state_of_unit_motion(v0, v1, v2);
return t_1;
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
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 5176, 81570824229);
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
tn_arr * t_2 = tn_del_arr_fill(v2, &(int32_t){ 0 }, 4, 5181, 81570824267);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824293, t_6, v2->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 81570824295, 0, 0);
v7 = t_10;
int32_t t_11 = v1.f0;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824296, t_12, v3->len);
int32_t t_13 = ((S_game_data_TextSpot *)v3->p)[t_12].f3;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
int64_t l_16 = v6->len; void *d_16 = (void *)v6->p;
{
for (v8 = 0; v8 < t_14; v8++) {
int64_t t_17 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824297, t_17, l_15);
S_game_data_TextSpot t_18 = ((S_game_data_TextSpot *)d_15)[t_17];
v9 = t_18;
int32_t t_19 = v9.f2;
int32_t t_20 = v9.f1;
int32_t t_21; if (__builtin_expect(__builtin_sub_overflow(t_19, t_20, &t_21), 0)) tn_panic(217, 81570824298, 0, 0);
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
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824298, t_27, l_16);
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
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_31), 0)) tn_panic(217, 81570824298, 0, 0);
return ((S_game_rows_At){ .f0 = t_31 });
}
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_32), 0)) tn_panic(217, 81570824299, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824299, t_33, l_15);
S_game_data_TextSpot t_34 = ((S_game_data_TextSpot *)d_15)[t_33];
v10 = t_34;
int32_t t_35;
int32_t t_36 = v10.f0;
uint8_t t_37 = (t_36 < 4);
switch (t_37) {
case INT64_C(1):
{
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_38), 0)) tn_panic(217, 81570824300, 0, 0);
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
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_43), 0)) tn_panic(217, 81570824300, 0, 0);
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
static inline S_pose_play_PlayTrack f_nothing_pose_play(void) {
return ((S_pose_play_PlayTrack){ .f0 = (-1), .f1 = (-1), .f2 = (0.0f), .f3 = (1.0f), .f4 = (0.0f), .f5 = 1 });
}
static inline uint8_t f__finite_pose_play(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline float f__between_pose_play(float v0, float v1, float v2) {
float t_1 = tn_max_f32(v0, v1);
float t_2 = tn_min_f32(t_1, v2);
return t_2;
}
static inline float f__rate_pose_play(float v0) {
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32((0.0f), v0));
switch (t_2) {
case INT64_C(1):
{
t_1 = ((1.0f) / v0);
break;
}
default: {
t_1 = (1000.0f);
break;
}
}
return t_1;
}
static inline float f_around_pose_play(float v0, float v1) {
double v2;
double v3;
double v4;
uint8_t t_1 = (v0 >= (0.0f));
if (t_1) {
t_1 = ((uint8_t)tn_lt_f32(v0, v1));
}
if (t_1) {
return v0;
}
double t_2 = ((double)v0);
double t_3 = fabs(t_2);
v2 = t_3;
v3 = ((double)v1);
double t_4 = floor((v2 / v3));
v4 = (v2 - (t_4 * v3));
if (((uint8_t)tn_lt_f64(v4, (0.0)))) {
v4 = (v4 + v3);
}
double t_5;
uint8_t t_6 = ((uint8_t)tn_lt_f32(v0, (0.0f)));
switch (t_6) {
case INT64_C(1):
{
t_5 = (- v4);
break;
}
default: {
t_5 = v4;
break;
}
}
return ((float)t_5);
}
static inline float f_towards_pose_play(float v0, float v1, float v2) {
float v3;
v3 = (v1 - v0);
float t_1;
float t_2 = fabsf(v3);
uint8_t t_3 = (t_2 <= v2);
switch (t_3) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
float t_4;
uint8_t t_5 = ((uint8_t)tn_lt_f32((0.0f), v3));
switch (t_5) {
case INT64_C(1):
{
t_4 = v2;
break;
}
default: {
t_4 = (- v2);
break;
}
}
t_1 = (v0 + t_4);
break;
}
}
return t_1;
}
static inline float f__start_pose_play(float v0, float v1, uint8_t v2) {
uint8_t t_1 = (!((uint8_t)tn_lt_f32((0.0f), v1)));
if (!t_1) {
uint8_t t_2 = f__finite_pose_play(v0);
t_1 = (!t_2);
}
if (t_1) {
return (0.0f);
}
float t_3;
uint8_t t_4 = v2;
switch (t_4) {
case INT64_C(1):
{
float t_5 = tn_max_f32((0.0f), v0);
float t_6 = f_around_pose_play(t_5, v1);
t_3 = t_6;
break;
}
default: {
float t_7 = f__between_pose_play(v0, (0.0f), v1);
t_3 = t_7;
break;
}
}
return t_3;
}
static inline S_pose_play_PlayLayer f_play_pose_play(S_pose_play_PlayLayer v0, uint8_t v1, S_pose_play_PlayWish v2, S_pose_play_Clips * v3) {
S_pose_play_PlayLayer v4;
int32_t v5;
float v6;
v4 = v0;
int32_t t_1;
int32_t t_2 = v2.f0;
int32_t t_3 = v3->f0;
uint8_t t_4 = (t_2 >= t_3);
switch (t_4) {
case INT64_C(1):
{
t_1 = (-1);
break;
}
default: {
int32_t t_5 = v2.f0;
t_1 = t_5;
break;
}
}
v5 = t_1;
v4.f5 = (1.0f);
float t_6 = v2.f2;
float t_7 = f__rate_pose_play(t_6);
v4.f6 = t_7;
if (v1) {
v4.f4 = (1.0f);
}
int32_t t_8 = v0.f0.f0;
uint8_t t_9 = (v5 == t_8);
if (t_9) {
t_9 = (v5 >= 0);
}
uint8_t t_10 = t_9;
if (t_10) {
uint8_t t_11 = v2.f5;
t_10 = (!t_11);
}
if (t_10) {
uint8_t t_12 = v2.f4;
v4.f0.f5 = t_12;
float t_13 = v2.f1;
v4.f0.f3 = t_13;
return v4;
}
int32_t t_14 = v0.f0.f0;
uint8_t t_15 = (t_14 >= 0);
if (t_15) {
float t_16 = v4.f4;
t_15 = (t_16 > (0.01f));
}
if (t_15) {
S_pose_play_PlayTrack t_17 = v0.f0;
v4.f1 = t_17;
v4.f2 = (0.0f);
float t_18 = v2.f2;
v4.f3 = t_18;
} else {
S_pose_play_PlayTrack t_19 = f_nothing_pose_play();
v4.f1 = t_19;
v4.f2 = (1.0f);
}
float t_20 = v2.f2;
if ((t_20 <= (0.0f))) {
v4.f2 = (1.0f);
}
float t_21;
uint8_t t_22 = (v5 >= 0);
switch (t_22) {
case INT64_C(1):
{
float t_23 = v2.f3;
void * t_24 = v3->f1;
float t_25 = ((float (*)(void *, int32_t))*(void **)t_24)(t_24, v5);
uint8_t t_26 = v2.f4;
float t_27 = f__start_pose_play(t_23, t_25, t_26);
t_21 = t_27;
break;
}
default: {
t_21 = (0.0f);
break;
}
}
v6 = t_21;
float t_28 = v2.f1;
uint8_t t_29 = v2.f4;
v4.f0 = ((S_pose_play_PlayTrack){ .f0 = v5, .f1 = (-1), .f2 = v6, .f3 = t_28, .f4 = (0.0f), .f5 = t_29 });
return v4;
}
static inline S_pose_play_PlayLayer f_stop_pose_play(S_pose_play_PlayLayer v0, uint8_t v1, float v2) {
S_pose_play_PlayLayer v3;
v3 = v0;
if ((!v1)) {
v3.f5 = (0.0f);
float t_1 = f__rate_pose_play(v2);
v3.f6 = t_1;
return v3;
}
int32_t t_2 = v0.f0.f0;
if ((t_2 >= 0)) {
S_pose_play_PlayTrack t_3 = v0.f0;
v3.f1 = t_3;
float t_4;
uint8_t t_5 = (v2 <= (0.0f));
switch (t_5) {
case INT64_C(1):
{
t_4 = (1.0f);
break;
}
default: {
t_4 = (0.0f);
break;
}
}
v3.f2 = t_4;
v3.f3 = v2;
}
S_pose_play_PlayTrack t_6 = f_nothing_pose_play();
v3.f0 = t_6;
return v3;
}
static inline S_pose_play_PlayLayer f_mix_pose_play(S_pose_play_PlayLayer v0, int32_t v1, float v2, int32_t v3) {
S_pose_play_PlayLayer v4;
v4 = v0;
int32_t t_1;
uint8_t t_2 = (v1 >= 0);
if (t_2) {
t_2 = (v1 < v3);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
t_1 = (-1);
break;
}
}
v4.f0.f1 = t_1;
float t_4 = f__between_pose_play(v2, (0.0f), (1.0f));
v4.f0.f4 = t_4;
return v4;
}
static inline uint8_t f_finished_pose_play(S_pose_play_PlayTrack v0, float v1) {
int32_t t_1 = v0.f0;
uint8_t t_2 = (t_1 < 0);
if (!t_2) {
uint8_t t_3 = v0.f5;
uint8_t t_4 = (!t_3);
if (t_4) {
float t_5 = v0.f2;
t_4 = (t_5 >= (v1 - (0.0001f)));
}
t_2 = t_4;
}
return t_2;
}
static inline S_pose_play_PlayTrack f__on_pose_play(S_pose_play_PlayTrack v0, float v1, S_pose_play_Clips * v2) {
S_pose_play_PlayTrack v3;
float v4;
float v5;
float v6;
int32_t t_1 = v0.f0;
if ((t_1 < 0)) {
return v0;
}
v3 = v0;
void * t_2 = v2->f1;
int32_t t_3 = v0.f0;
float t_4 = ((float (*)(void *, int32_t))*(void **)t_2)(t_2, t_3);
v4 = t_4;
v5 = (1.0f);
int32_t t_5 = v0.f1;
uint8_t t_6 = (t_5 >= 0);
if (t_6) {
float t_7 = v0.f4;
t_6 = ((uint8_t)tn_lt_f32((0.0f), t_7));
}
uint8_t t_8 = t_6;
if (t_8) {
t_8 = ((uint8_t)tn_lt_f32((0.0f), v4));
}
if (t_8) {
void * t_9 = v2->f1;
int32_t t_10 = v0.f1;
float t_11 = ((float (*)(void *, int32_t))*(void **)t_9)(t_9, t_10);
float t_12 = v0.f4;
v6 = (v4 + ((t_11 - v4) * t_12));
if (((uint8_t)tn_lt_f32((0.0f), v6))) {
v5 = (v4 / v6);
}
}
float t_13 = v0.f2;
float t_14 = v0.f3;
v3.f2 = (t_13 + ((v1 * t_14) * v5));
if ((!((uint8_t)tn_lt_f32((0.0f), v4)))) {
v3.f2 = (0.0f);
} else {
uint8_t t_15 = v0.f5;
if (t_15) {
float t_16 = v3.f2;
float t_17 = f_around_pose_play(t_16, v4);
v3.f2 = t_17;
float t_18 = v3.f2;
if (((uint8_t)tn_lt_f32(t_18, (0.0f)))) {
float t_19 = v3.f2;
v3.f2 = (t_19 + v4);
}
} else {
float t_20 = v3.f2;
float t_21 = f__between_pose_play(t_20, (0.0f), v4);
v3.f2 = t_21;
}
}
return v3;
}
static void f_go_on_pose_play(tn_arr * v0, tn_arr * v1, float v2, S_pose_play_Clips * v3) {
int32_t v4;
S_pose_play_PlayExtra v5;
float v6;
int32_t v7;
S_pose_play_PlayLayer v8;
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
{
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 95730794672, t_3, v1->len);
S_pose_play_PlayExtra t_4 = ((S_pose_play_PlayExtra *)v1->p)[t_3];
v5 = t_4;
int32_t t_5 = v5.f0;
if ((t_5 >= 0)) {
void * t_6 = v3->f1;
int32_t t_7 = v5.f0;
float t_8 = ((float (*)(void *, int32_t))*(void **)t_6)(t_6, t_7);
v6 = t_8;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 95730794675, t_9, v1->len);
float t_10;
uint8_t t_11 = ((uint8_t)tn_lt_f32((0.0f), v6));
switch (t_11) {
case INT64_C(1):
{
float t_12 = v5.f1;
float t_13 = f_around_pose_play((t_12 + v2), v6);
t_10 = t_13;
break;
}
default: {
t_10 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 95730794675, t_9, v1->len);
((S_pose_play_PlayExtra *)v1->p)[t_9].f1 = t_10;
}
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 95730794677, t_14, v1->len);
float t_15 = v5.f2;
float t_16 = v5.f3;
float t_17 = v5.f4;
float t_18 = f_towards_pose_play(t_15, t_16, (v2 * t_17));
((S_pose_play_PlayExtra *)v1->p)[t_14].f2 = t_18;
}

}

int32_t t_19 = v0->len;
int32_t t_20 = t_19;
{
for (v7 = 0; v7 < t_20; v7++) {
int64_t t_21 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 95730794680, t_21, v0->len);
S_pose_play_PlayLayer t_22 = ((S_pose_play_PlayLayer *)v0->p)[t_21];
v8 = t_22;
S_pose_play_PlayTrack t_23 = v8.f0;
S_pose_play_PlayTrack t_24 = f__on_pose_play(t_23, v2, v3);
v8.f0 = t_24;
S_pose_play_PlayTrack t_25 = v8.f1;
S_pose_play_PlayTrack t_26 = f__on_pose_play(t_25, v2, v3);
v8.f1 = t_26;
float t_27 = v8.f2;
if ((t_27 < (1.0f))) {
float t_28;
float t_29 = v8.f3;
uint8_t t_30 = ((uint8_t)tn_lt_f32((0.0f), t_29));
switch (t_30) {
case INT64_C(1):
{
float t_31 = v8.f2;
float t_32 = v8.f3;
float t_33 = tn_min_f32((1.0f), (t_31 + (v2 / t_32)));
t_28 = t_33;
break;
}
default: {
t_28 = (1.0f);
break;
}
}
v8.f2 = t_28;
float t_34 = v8.f2;
if ((t_34 >= (1.0f))) {
S_pose_play_PlayTrack t_35 = f_nothing_pose_play();
v8.f1 = t_35;
}
}
if ((v7 > 0)) {
float t_36 = v8.f4;
float t_37 = v8.f5;
float t_38 = v8.f6;
float t_39 = f_towards_pose_play(t_36, t_37, (v2 * t_38));
v8.f4 = t_39;
float t_40 = v8.f4;
uint8_t t_41 = (t_40 <= (0.0f));
if (t_41) {
float t_42 = v8.f5;
t_41 = (t_42 <= (0.0f));
}
if (t_41) {
S_pose_play_PlayTrack t_43 = f_nothing_pose_play();
v8.f0 = t_43;
S_pose_play_PlayTrack t_44 = f_nothing_pose_play();
v8.f1 = t_44;
}
}
int64_t t_45 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v0->len, 0)) tn_panic(1, 95730794694, t_45, v0->len);
((S_pose_play_PlayLayer *)v0->p)[t_45] = v8;
}

}

}
static inline void f__warn_unit_look(S_unit_look_Talk * v0, tn_str * v1) {
void * v2;
void * t_1 = v0->f0;
v2 = t_1;
((void (*)(void *, int32_t, tn_str *))*(void **)v2)(v2, 0, v1);
}
static inline void f__name_unit_look(S_unit_look_Talk * v0, tn_str * v1) {
void * v2;
void * t_1 = v0->f0;
v2 = t_1;
((void (*)(void *, int32_t, tn_str *))*(void **)v2)(v2, 1, v1);
}
static inline int32_t f__find_unit_look(S_unit_look_Talk * v0, int32_t v1, tn_str * v2) {
void * v3;
void * t_1 = v0->f1;
v3 = t_1;
int64_t t_2 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v3)(v3, v1, v2);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 17028874277, t_2, 4);
return ((int32_t)t_2);
}
static inline S_vec3 f__numbers_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, S_vec3 v2) {
tn_arr * v3;
tn_enum * t_1 = f_list_view_fields(v0, v1, 3);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_caa9cd69_72 *)t_2)->f0;
#else
v3 = ((V_9cbc26ad_72 *)t_2)->f0;
#endif
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 17028874282, t_3, v3->len);
S_game_rows_At t_4 = ((S_game_rows_At *)v3->p)[t_3];
float t_5 = v2.f0;
float t_6 = f_number_at_view_fields(v0, t_4, t_5);
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 17028874282, t_7, v3->len);
S_game_rows_At t_8 = ((S_game_rows_At *)v3->p)[t_7];
float t_9 = v2.f1;
float t_10 = f_number_at_view_fields(v0, t_8, t_9);
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 17028874282, t_11, v3->len);
S_game_rows_At t_12 = ((S_game_rows_At *)v3->p)[t_11];
float t_13 = v2.f2;
float t_14 = f_number_at_view_fields(v0, t_12, t_13);
S_vec3 t_15 = f_shader_new_vec3_float_float_float(t_6, t_10, t_14);
return t_15;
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
static tn_arr * f__items_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1) {
tn_arr * t_1 = f_list_of_game_rows(v0, v1);
return t_1;
}
static tn_str * f__text_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
tn_str * t_2 = f_word_game_rows(v0, v1, ((tn_str *)&s_1));
return t_2;
}
static inline int32_t f_state_bit(tn_str * v0) {
tn_arr * v1;
int32_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 105,100,108,101,0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 109,111,118,105,110,103,0 } };
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 109,111,118,101,0 } };
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 97,116,116,97,99,107,105,110,103,0 } };
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 97,116,116,97,99,107,0 } };
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 103,97,116,104,101,114,105,110,103,0 } };
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 103,97,116,104,101,114,0 } };
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 98,117,105,108,100,105,110,103,0 } };
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 98,117,105,108,100,0 } };
static const struct { int32_t len; char d[9]; } s_12 = { 8, { 99,97,114,114,121,105,110,103,0 } };
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 99,97,114,114,121,0 } };
static const struct { int32_t len; char d[13]; } s_14 = { 12, { 99,111,110,115,116,114,117,99,116,105,110,103,0 } };
static const struct { int32_t len; char d[10]; } s_15 = { 9, { 99,111,110,115,116,114,117,99,116,0 } };
static const struct { int32_t len; char d[10]; } s_16 = { 9, { 112,114,111,100,117,99,105,110,103,0 } };
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 112,114,111,100,117,99,101,0 } };
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 100,101,97,100,0 } };
static const struct { int32_t len; char d[4]; } s_19 = { 3, { 100,105,101,0 } };
static const struct { int32_t len; char d[4]; } s_20 = { 3, { 97,105,114,0 } };
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 102,108,121,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(20, 8, 17028874294);
#else
tn_arr * t_22 = tn_arr_new(20, 4, 17028874294);
#endif
((tn_str * *)t_22->p)[0] = ((tn_str *)&s_2);
((tn_str * *)t_22->p)[1] = ((tn_str *)&s_3);
((tn_str * *)t_22->p)[2] = ((tn_str *)&s_4);
((tn_str * *)t_22->p)[3] = ((tn_str *)&s_5);
((tn_str * *)t_22->p)[4] = ((tn_str *)&s_6);
((tn_str * *)t_22->p)[5] = ((tn_str *)&s_7);
((tn_str * *)t_22->p)[6] = ((tn_str *)&s_8);
((tn_str * *)t_22->p)[7] = ((tn_str *)&s_9);
((tn_str * *)t_22->p)[8] = ((tn_str *)&s_10);
((tn_str * *)t_22->p)[9] = ((tn_str *)&s_11);
((tn_str * *)t_22->p)[10] = ((tn_str *)&s_12);
((tn_str * *)t_22->p)[11] = ((tn_str *)&s_13);
((tn_str * *)t_22->p)[12] = ((tn_str *)&s_14);
((tn_str * *)t_22->p)[13] = ((tn_str *)&s_15);
((tn_str * *)t_22->p)[14] = ((tn_str *)&s_16);
((tn_str * *)t_22->p)[15] = ((tn_str *)&s_17);
((tn_str * *)t_22->p)[16] = ((tn_str *)&s_18);
((tn_str * *)t_22->p)[17] = ((tn_str *)&s_19);
((tn_str * *)t_22->p)[18] = ((tn_str *)&s_20);
((tn_str * *)t_22->p)[19] = ((tn_str *)&s_21);
v1 = t_22;
static const struct { int32_t len; char d[5]; } s_23 = { 4, { 119,111,114,107,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_23)))) {
int32_t t_24 = 128;
tn_release(mark); tn_del_out(dr_1); return t_24;
}
int32_t t_25;
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
uint8_t t_27 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_26)));
switch (t_27) {
case INT64_C(1):
{
t_25 = (-1);
break;
}
default: {
int32_t t_28 = (int32_t)tn_index_str(v1, (int64_t)v0);
t_25 = t_28;
break;
}
}
v2 = t_25;
int32_t t_29;
uint8_t t_30 = (v2 < 0);
switch (t_30) {
case INT64_C(1):
{
t_29 = 0;
break;
}
default: {
t_29 = ((int32_t)((uint32_t)1 << ((v2 / 2) & 31)));
break;
}
}
int32_t t_31 = t_29;
tn_release(mark); tn_del_out(dr_1); return t_31;
}
static inline int32_t f__event_unit_look(tn_str * v0) {
int32_t t_1;
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 97,116,116,97,99,107,0 } };
uint8_t t_3 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_2)));
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_4;
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 104,105,116,0 } };
uint8_t t_6 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
t_4 = 1;
break;
}
default: {
int32_t t_7;
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 115,112,97,119,110,0 } };
uint8_t t_9 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_8)));
switch (t_9) {
case INT64_C(1):
{
t_7 = 2;
break;
}
default: {
int32_t t_10;
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 100,101,97,116,104,0 } };
uint8_t t_12 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_11)));
if (!t_12) {
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 100,105,101,0 } };
t_12 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_13)));
}
uint8_t t_14 = t_12;
switch (t_14) {
case INT64_C(1):
{
t_10 = 3;
break;
}
default: {
t_10 = (-1);
break;
}
}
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
static inline int32_t f__bit_unit_look(S_unit_look_Talk * v0, tn_str * v1, tn_str * v2) {
int32_t v3;
int32_t t_1 = f_state_bit(v1);
v3 = t_1;
if ((v3 == 0)) {
static const struct { int32_t len; char d[18]; } s_2 = { 17, { 58,32,117,110,107,110,111,119,110,32,115,116,97,116,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 4);
f__warn_unit_look(v0, t_4);
}
return v3;
}
static inline int32_t f__when(S_unit_look_Talk * v0, S_game_rows_Doc * v1, S_game_rows_At v2, tn_str * v3) {
int32_t v4;
S_game_rows_At v5;
int32_t t_1 = v2.f0;
if ((t_1 < 0)) {
return 0;
}
uint8_t t_2 = f_is_text_view_fields(v1, v2);
if (t_2) {
tn_str * t_3 = f__text_unit_look(v1, v2);
int32_t t_4 = f__bit_unit_look(v0, t_3, v3);
return t_4;
}
v4 = 0;
tn_arr * t_5 = f__items_unit_look(v1, v2);
tn_arr * t_6 = t_5;
for (int64_t it_6 = 0; it_6 < t_6->len; it_6++) {
v5 = ((S_game_rows_At *)t_6->p)[it_6];
tn_str * t_7 = f__text_unit_look(v1, v5);
int32_t t_8 = f__bit_unit_look(v0, t_7, v3);
v4 = (v4 | t_8);
}


return v4;
}
static inline tn_arr * f__kinds_unit_look(void) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 105,100,108,101,0 } };
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 109,111,118,101,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 97,116,116,97,99,107,0 } };
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 103,97,116,104,101,114,0 } };
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 98,117,105,108,100,0 } };
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 99,97,114,114,121,0 } };
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 100,105,101,0 } };
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 115,112,97,119,110,0 } };
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 104,105,116,0 } };
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 119,111,114,107,0 } };
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 99,111,110,115,116,114,117,99,116,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 99,97,115,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(12, 8, 17028874337);
#else
tn_arr * t_13 = tn_arr_new(12, 4, 17028874337);
#endif
((tn_str * *)t_13->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_13->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_13->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_13->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_13->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_13->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_13->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_13->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_13->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_13->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_13->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_13->p)[11] = ((tn_str *)&s_12);
return t_13;
}
static tn_str * f_kind_name_unit_look(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 >= 0);
if (t_2) {
t_2 = (v0 < 12);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = f__kinds_unit_look();
int64_t t_5 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17028874339, t_5, t_4->len);
tn_str * t_6 = ((tn_str * *)t_4->p)[t_5];
t_1 = t_6;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 63,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
}
return t_1;
}
static tn_arr * f__guesses_unit_look(int32_t v0) {
tn_arr * v1;
static const struct { int32_t len; char d[18]; } s_1 = { 17, { 105,100,108,101,32,115,116,97,110,100,32,98,114,101,97,116,104,0 } };
static const struct { int32_t len; char d[25]; } s_2 = { 24, { 119,97,108,107,32,114,117,110,32,109,111,118,101,32,108,111,99,111,109,111,116,105,111,110,0 } };
static const struct { int32_t len; char d[30]; } s_3 = { 29, { 97,116,116,97,99,107,32,115,104,111,111,116,32,102,105,114,101,32,115,108,97,115,104,32,112,117,110,99,104,0 } };
static const struct { int32_t len; char d[30]; } s_4 = { 29, { 103,97,116,104,101,114,32,104,97,114,118,101,115,116,32,109,105,110,101,32,99,104,111,112,32,119,111,114,107,0 } };
static const struct { int32_t len; char d[25]; } s_5 = { 24, { 98,117,105,108,100,32,104,97,109,109,101,114,32,114,101,112,97,105,114,32,119,111,114,107,0 } };
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 99,97,114,114,121,0 } };
static const struct { int32_t len; char d[15]; } s_7 = { 14, { 100,101,97,116,104,32,100,105,101,32,100,101,97,100,0 } };
static const struct { int32_t len; char d[19]; } s_8 = { 18, { 115,112,97,119,110,32,97,112,112,101,97,114,32,98,105,114,116,104,0 } };
static const struct { int32_t len; char d[16]; } s_9 = { 15, { 104,105,116,32,104,117,114,116,32,100,97,109,97,103,101,0 } };
static const struct { int32_t len; char d[21]; } s_10 = { 20, { 119,111,114,107,105,110,103,32,112,114,111,100,117,99,101,32,119,111,114,107,0 } };
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 99,111,110,115,116,114,117,99,116,0 } };
static const struct { int32_t len; char d[11]; } s_12 = { 10, { 99,97,115,116,32,115,112,101,108,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(12, 8, 17028874343);
#else
tn_arr * t_13 = tn_arr_new(12, 4, 17028874343);
#endif
((tn_str * *)t_13->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_13->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_13->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_13->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_13->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_13->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_13->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_13->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_13->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_13->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_13->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_13->p)[11] = ((tn_str *)&s_12);
v1 = t_13;
int64_t t_14 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 17028874347, t_14, v1->len);
tn_str * t_15 = ((tn_str * *)v1->p)[t_14];
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 32,0 } };
tn_arr * t_17 = tn_split(t_15, ((tn_str *)&s_16), 17028874347);
return t_17;
}
static inline S_unit_look_UnitClips f__usual_unit_look(int32_t v0, float v1) {
float t_1;
uint8_t t_2 = (v0 == 1);
if (!t_2) {
t_2 = (v0 == 5);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
t_1 = (0.0f);
break;
}
}
int32_t t_4;
uint8_t t_5 = (v0 == 8);
switch (t_5) {
case INT64_C(1):
{
t_4 = 2;
break;
}
default: {
int32_t t_6;
uint8_t t_7 = (v0 == 11);
switch (t_7) {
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
t_4 = t_6;
break;
}
}
int32_t t_8;
uint8_t t_9 = (v0 == 2);
if (!t_9) {
t_9 = (v0 == 6);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v0 == 7);
}
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v0 == 8);
}
uint8_t t_12 = t_11;
if (!t_12) {
t_12 = (v0 == 11);
}
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
t_8 = 0;
break;
}
default: {
t_8 = 1;
break;
}
}
S_unit_look_UnitClips t_14 = (S_unit_look_UnitClips){ .f0 = (1.0f), .f1 = t_1, .f2 = (0.2f), .f3 = t_4, .f4 = (-1), .f5 = t_8, .f6 = 0, .f7 = 0, .f8 = 0, .f9 = 0 };
return t_14;
}
static void f__by_speed_unit_look(tn_arr * v0) {
int32_t v1;
S_unit_look__Step v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v1 = 1; v1 < t_2; v1++) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 17028874366, t_4, l_3);
S_unit_look__Step t_5 = ((S_unit_look__Step *)d_3)[t_4];
v2 = t_5;
v3 = v1;
for (;;) {
uint8_t t_6 = (v3 > 0);
if (t_6) {
float t_7 = v2.f1;
int64_t t_8 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 17028874368, t_8, l_3);
float t_9 = ((S_unit_look__Step *)d_3)[t_8].f1;
t_6 = ((uint8_t)tn_lt_f32(t_7, t_9));
}
if (!t_6) break;
int64_t t_10 = (int64_t)v3;
int64_t t_11 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 17028874369, t_11, l_3);
S_unit_look__Step t_12 = ((S_unit_look__Step *)d_3)[t_11];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 17028874369, t_10, l_3);
((S_unit_look__Step *)d_3)[t_10] = t_12;
v3 = (v3 - 1);
}


int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 17028874372, t_13, l_3);
((S_unit_look__Step *)d_3)[t_13] = v2;
}

}

}
static E_5ad6f36e f__starting(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
uint8_t v4;
int32_t v5;
int32_t v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v1 = 0;
for (;;) {
int32_t t_2 = v0->len;
uint8_t t_3 = (v1 < t_2);
if (t_3) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874379, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
uint8_t t_6 = (t_5 == 32);
if (!t_6) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874379, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
uint8_t t_9 = (t_8 >= 9);
if (t_9) {
int64_t t_10 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874379, t_10, v0->len);
int32_t t_11 = (uint8_t)v0->d[t_10];
t_9 = (t_11 <= 13);
}
t_6 = t_9;
}
t_3 = t_6;
}
if (!t_3) break;
v1 = (v1 + 1);
}


v2 = v1;
int32_t t_12 = v0->len;
uint8_t t_13 = (v2 < t_12);
if (t_13) {
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874381, t_14, v0->len);
int32_t t_15 = (uint8_t)v0->d[t_14];
uint8_t t_16 = (t_15 == 43);
if (!t_16) {
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874381, t_17, v0->len);
int32_t t_18 = (uint8_t)v0->d[t_17];
t_16 = (t_18 == 45);
}
t_13 = t_16;
}
if (t_13) {
v2 = (v2 + 1);
}
v3 = 0;
v4 = 0;
int64_t l_19 = v0->len; void *d_19 = (void *)v0->d;
for (;;) {
int32_t t_20 = v0->len;
uint8_t t_21 = (v2 < t_20);
if (t_21) {
int64_t t_22 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_19, 0)) tn_panic(1, 17028874384, t_22, l_19);
int32_t t_23 = (uint8_t)((char *)d_19)[t_22];
uint8_t t_24 = (t_23 >= 48);
if (t_24) {
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_19, 0)) tn_panic(1, 17028874384, t_25, l_19);
int32_t t_26 = (uint8_t)((char *)d_19)[t_25];
t_24 = (t_26 <= 57);
}
uint8_t t_27 = t_24;
if (!t_27) {
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_19, 0)) tn_panic(1, 17028874384, t_28, l_19);
int32_t t_29 = (uint8_t)((char *)d_19)[t_28];
uint8_t t_30 = (t_29 == 46);
if (t_30) {
t_30 = (!v4);
}
t_27 = t_30;
}
t_21 = t_27;
}
if (!t_21) break;
int64_t t_31 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_19, 0)) tn_panic(1, 17028874385, t_31, l_19);
int32_t t_32 = (uint8_t)((char *)d_19)[t_31];
if ((t_32 == 46)) {
v4 = 1;
} else {
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_33), 0)) tn_panic(217, 17028874385, 0, 0);
v3 = t_33;
}
v2 = (v2 + 1);
}


if ((v3 == 0)) {
E_5ad6f36e t_34 = ((E_5ad6f36e){ .tag = 1 });
tn_release(mark); tn_del_out(dr_1); return t_34;
}
int32_t t_35 = v0->len;
uint8_t t_36 = (v2 < t_35);
if (t_36) {
int64_t t_37 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874389, t_37, v0->len);
int32_t t_38 = (uint8_t)v0->d[t_37];
uint8_t t_39 = (t_38 == 101);
if (!t_39) {
int64_t t_40 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874389, t_40, v0->len);
int32_t t_41 = (uint8_t)v0->d[t_40];
t_39 = (t_41 == 69);
}
t_36 = t_39;
}
if (t_36) {
v5 = (v2 + 1);
int32_t t_42 = v0->len;
uint8_t t_43 = (v5 < t_42);
if (t_43) {
int64_t t_44 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874391, t_44, v0->len);
int32_t t_45 = (uint8_t)v0->d[t_44];
uint8_t t_46 = (t_45 == 43);
if (!t_46) {
int64_t t_47 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874391, t_47, v0->len);
int32_t t_48 = (uint8_t)v0->d[t_47];
t_46 = (t_48 == 45);
}
t_43 = t_46;
}
if (t_43) {
v5 = (v5 + 1);
}
v6 = v5;
for (;;) {
int32_t t_49 = v0->len;
uint8_t t_50 = (v5 < t_49);
if (t_50) {
int64_t t_51 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874393, t_51, v0->len);
int32_t t_52 = (uint8_t)v0->d[t_51];
t_50 = (t_52 >= 48);
}
uint8_t t_53 = t_50;
if (t_53) {
int64_t t_54 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874393, t_54, v0->len);
int32_t t_55 = (uint8_t)v0->d[t_54];
t_53 = (t_55 <= 57);
}
if (!t_53) break;
v5 = (v5 + 1);
}


if ((v5 > v6)) {
v2 = v5;
}
}
int64_t t_56 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874396, t_56, v0->len);
int32_t t_57 = (uint8_t)v0->d[t_56];
if ((t_57 == 43)) {
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_58), 0)) tn_panic(217, 17028874396, 0, 0);
v1 = t_58;
}
tn_str * t_59 = tn_slice(v0, v1, (int64_t)v2, 17028874397);
double t_60 = tn_parse_float(t_59, 17028874397);
E_5ad6f36e t_61 = ((E_5ad6f36e){ .tag = 0, .v0_0 = ((float)t_60) });
tn_release(mark); tn_del_out(dr_1); return t_61;
}
static tn_str * f__without_number(tn_str * v0) {
int32_t v1;
int32_t t_1 = v0->len;
v1 = t_1;
for (;;) {
uint8_t t_2 = (v1 > 0);
if (t_2) {
int64_t t_3 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874402, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = (t_4 >= 48);
if (t_5) {
int64_t t_6 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874402, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
t_5 = (t_7 <= 57);
}
uint8_t t_8 = t_5;
if (!t_8) {
int64_t t_9 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874402, t_9, v0->len);
int32_t t_10 = (uint8_t)v0->d[t_9];
t_8 = (t_10 == 32);
}
uint8_t t_11 = t_8;
if (!t_11) {
int64_t t_12 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874402, t_12, v0->len);
int32_t t_13 = (uint8_t)v0->d[t_12];
t_11 = (t_13 == 45);
}
uint8_t t_14 = t_11;
if (!t_14) {
int64_t t_15 = ((int64_t)v1 - (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 17028874402, t_15, v0->len);
int32_t t_16 = (uint8_t)v0->d[t_15];
t_14 = (t_16 == 95);
}
t_2 = t_14;
}
if (!t_2) break;
v1 = (v1 - 1);
}


tn_str * t_17 = tn_slice(v0, 0, (int64_t)v1, 17028874403);
return t_17;
}
static tn_arr * f__guessed(int32_t v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_str * v5;
tn_arr * v6;
tn_str * v7;
int32_t v8;
tn_arr * t_1 = f__guesses_unit_look(v0);
v2 = t_1;
v3 = (-1);
int32_t t_2 = v1->len;
int32_t t_3 = t_2;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
{
for (v4 = 0; v4 < t_3; v4++) {
tn_arr * t_5 = v2;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v5 = ((tn_str * *)t_5->p)[it_5];
uint8_t t_7 = (v3 < 0);
if (t_7) {
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 17028874410, t_8, l_4);
tn_str * t_9 = ((tn_str * *)d_4)[t_8];
uint8_t t_10 = tn_find(t_9, v5) >= 0;
t_7 = t_10;
}
if (t_7) {
v3 = v4;
}
}


}

}

if ((v3 < 0)) {
tn_arr * t_11 = tn_del_arr_new(0, 0, 4, 5181, 17028874412);
return t_11;
}
tn_arr * t_12 = tn_del_arr_new(0, 1, 4, 5181, 17028874414);
((int32_t *)t_12->p)[0] = v3;
v6 = t_12;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 17028874415, t_13, v1->len);
tn_str * t_14 = ((tn_str * *)v1->p)[t_13];
tn_str * t_15 = f__without_number(t_14);
v7 = t_15;
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
if (((uint8_t)tn_streq(v7, ((tn_str *)&s_16)))) {
return v6;
}
int32_t t_17 = v1->len;
int32_t t_18 = t_17;
tn_side sv0; tn_side_enter(&sv0);
char *m_19 = tn_mark();
int64_t dr_20 = tn_del_in();
{
for (v8 = 0; v8 < t_18; v8++) { tn_release(m_19); tn_del_round(dr_20);
uint8_t t_21 = (v8 != v3);
if (t_21) {
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 17028874417, t_22, v1->len);
tn_str * t_23 = ((tn_str * *)v1->p)[t_22];
tn_str * t_24 = f__without_number(t_23);
t_21 = ((uint8_t)tn_streq(t_24, v7));
}
if (t_21) {
tn_del_alive(v6, 0, 17028874417);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv0);
((int32_t *)v6->p)[v6->len++] = v8;
}
}
tn_release(m_19); tn_del_round(dr_20);
}
tn_side_exit(&sv0); tn_del_out(dr_20);
return v6;
}
static tn_arr * f_clips_unit_look(S_game_rows_Doc * v0, tn_arr * v1, float v2, tn_arr * v3, S_unit_look_Talk * v4) {
S_view_fields_Block * v5;
uint8_t v6;
tn_arr * v7;
tn_arr * v8;
tn_str * v9;
tn_arr * v10;
int32_t v11;
S_game_rows_At v12;
S_unit_look_UnitClips v13;
int32_t v14;
int32_t v15;
S_view_fields_Block * t_1 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
v5 = t_1;
uint8_t t_2 = f_is_object_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
v6 = t_2;
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 5184, 17028874426);
v7 = t_3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(0, 8, 17028874427);
#else
tn_arr * t_4 = tn_arr_new(0, 4, 17028874427);
#endif
v8 = t_4;
if ((!v6)) {
tn_arr * t_5 = v1;
for (int64_t it_5 = 0; it_5 < t_5->len; it_5++) {
v9 = ((tn_str * *)t_5->p)[it_5];
tn_str * t_6 = tn_case(v9, 0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_6;
}


}
tn_arr * t_7 = f__kinds_unit_look();
v10 = t_7;
{
for (v11 = 0; v11 < 12; v11++) {
int64_t t_8 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v10->len, 0)) tn_panic(1, 17028874431, t_8, v10->len);
tn_str * t_9 = ((tn_str * *)v10->p)[t_8];
S_game_rows_At t_10 = f_part_view_fields(v5, t_9);
v12 = t_10;
int32_t t_11 = v12.f0;
uint8_t t_12 = (t_11 < 0);
if (t_12) {
t_12 = v6;
}
if (t_12) {
int64_t t_13 = (int64_t)v11;
S_unit_look_UnitClips t_14 = f__usual_unit_look(v11, v2);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 17028874432, t_13, v3->len);
((S_unit_look_UnitClips *)v3->p)[t_13] = t_14;
} else {
uint8_t t_15 = f_is_object_view_fields(v0, v12);
if (t_15) {
int64_t t_16 = (int64_t)v11;
S_unit_look_UnitClips t_17 = f__usual_unit_look(v11, v2);
S_unit_look_UnitClips t_18 = f__clip_unit_look(v0, v12, v11, t_17, v7, v4);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 17028874432, t_16, v3->len);
((S_unit_look_UnitClips *)v3->p)[t_16] = t_18;
} else {
S_unit_look_UnitClips t_19 = f__usual_unit_look(v11, v2);
v13 = t_19;
int32_t t_20 = v7->len;
v14 = t_20;
int32_t t_21 = f__play_unit_look(v0, v12, v11, v7, v4);
if ((!v6)) {
tn_arr * t_22 = f__guessed(v11, v8);
tn_arr * t_23 = t_22;
for (int64_t it_23 = 0; it_23 < t_23->len; it_23++) {
v15 = ((int32_t *)t_23->p)[it_23];
tn_del_alive(v7, 0, 17028874436);
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
((float *)v7->p)[v7->len++] = ((float)v15);
}


}
int32_t t_24 = v7->len;
v13.f6 = (t_24 - v14);
v13.f9 = v14;
int64_t t_25 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 17028874439, t_25, v3->len);
((S_unit_look_UnitClips *)v3->p)[t_25] = v13;
}
}
}

}

return v7;
}
static inline int32_t f__play_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, tn_arr * v3, S_unit_look_Talk * v4) {
tn_arr * v5;
S_game_rows_At v6;
uint8_t t_1 = f_is_text_view_fields(v0, v1);
if (t_1) {
tn_str * t_2 = f__text_unit_look(v0, v1);
f__play_one(t_2, v2, v3, v4);
return 1;
}
int32_t t_3 = f_kind_of_game_rows(v0, v1);
if ((t_3 != 4)) {
return 0;
}
tn_arr * t_4 = f__items_unit_look(v0, v1);
v5 = t_4;
tn_arr * t_5 = v5;
for (int64_t it_5 = 0; it_5 < t_5->len; it_5++) {
v6 = ((S_game_rows_At *)t_5->p)[it_5];
tn_str * t_6 = f__text_unit_look(v0, v6);
f__play_one(t_6, v2, v3, v4);
}


int32_t t_7 = v5->len;
return t_7;
}
static void f__play_one(tn_str * v0, int32_t v1, tn_arr * v2, S_unit_look_Talk * v3) {
int32_t v4;
void * v5;
int32_t t_1 = f__find_unit_look(v3, 1, v0);
v4 = t_1;
if ((v4 >= 0)) {
tn_del_alive(v2, 0, 17028874459);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
((float *)v2->p)[v2->len++] = ((float)v4);
} else {
void * t_2 = v3->f0;
v5 = t_2;
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 97,110,105,109,97,116,105,111,110,115,46,0 } };
tn_str * t_4 = f_kind_name_unit_look(v1);
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 58,32,99,108,105,112,32,39,0 } };
static const struct { int32_t len; char d[16]; } s_6 = { 15, { 39,32,110,111,116,32,102,111,117,110,100,32,105,110,32,0 } };
tn_str * t_7 = v3->f2;
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), t_4, ((tn_str *)&s_5), v0, ((tn_str *)&s_6), t_7 }, 6);
((void (*)(void *, int32_t, tn_str *))*(void **)v5)(v5, 2, t_8);
}
}
static void f__events_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, tn_arr * v3, S_unit_look_Talk * v4) {
S_game_rows_Object * v5;
int32_t v6;
tn_str * v7;
float v8;
S_game_rows_Object * t_1 = f_object_of(v0, v1);
v5 = t_1;
tn_arr * t_2 = v5->f1;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v6 = 0; v6 < t_4; v6++) {
tn_arr * t_5 = v5->f1;
int64_t t_6 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17028874468, t_6, t_5->len);
int32_t t_7 = ((int32_t *)t_5->p)[t_6];
tn_str * t_8 = f_text_of_game_rows(v0, t_7);
v7 = t_8;
E_5ad6f36e t_9 = f__starting(v7);
E_5ad6f36e t_10 = t_9;
switch (t_10.tag) {
case INT64_C(0):
{
v8 = t_10.v0_0;
tn_del_alive(v3, 0, 17028874470);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = v8;
tn_arr * t_11 = v5->f2;
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 17028874471, t_12, t_11->len);
S_game_rows_At t_13 = ((S_game_rows_At *)t_11->p)[t_12];
tn_str * t_14 = f__text_unit_look(v0, t_13);
f__name_unit_look(v4, t_14);
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_15 = { 11, { 97,110,105,109,97,116,105,111,110,115,46,0 } };
tn_str * t_16 = f_kind_name_unit_look(v2);
static const struct { int32_t len; char d[15]; } s_17 = { 14, { 58,32,101,118,101,110,116,32,116,105,109,101,32,39,0 } };
static const struct { int32_t len; char d[18]; } s_18 = { 17, { 39,32,105,115,32,110,111,116,32,97,32,110,117,109,98,101,114,0 } };
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_15), t_16, ((tn_str *)&s_17), v7, ((tn_str *)&s_18) }, 5);
f__warn_unit_look(v4, t_19);
break;
}
default: __builtin_unreachable();
}
}

}

}
static tn_arr * f__steps_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, S_unit_look_Talk * v3) {
tn_arr * v4;
S_game_rows_At v5;
S_view_fields_Block * v6;
tn_str * v7;
int32_t v8;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_unit_look__Step), 17028874478);
v4 = t_1;
tn_arr * t_2 = f__items_unit_look(v0, v1);
tn_arr * t_3 = t_2;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v5 = ((S_game_rows_At *)t_3->p)[it_3];
S_view_fields_Block * t_4 = f_open_view_fields(v0, v5);
v6 = t_4;
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 99,108,105,112,0 } };
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
tn_str * t_7 = f_word_view_fields(v6, ((tn_str *)&s_5), ((tn_str *)&s_6));
v7 = t_7;
int32_t t_8 = f__find_unit_look(v3, 1, v7);
v8 = t_8;
if ((v8 >= 0)) {
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 115,112,101,101,100,0 } };
float t_10 = f_number_view_fields(v6, ((tn_str *)&s_9), (1.0f));
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_unit_look__Step));
((S_unit_look__Step *)v4->p)[v4->len++] = ((S_unit_look__Step){ .f0 = v8, .f1 = t_10 });
} else {
static const struct { int32_t len; char d[12]; } s_11 = { 11, { 97,110,105,109,97,116,105,111,110,115,46,0 } };
tn_str * t_12 = f_kind_name_unit_look(v2);
static const struct { int32_t len; char d[15]; } s_13 = { 14, { 58,32,98,108,101,110,100,32,99,108,105,112,32,39,0 } };
static const struct { int32_t len; char d[16]; } s_14 = { 15, { 39,32,110,111,116,32,102,111,117,110,100,32,105,110,32,0 } };
tn_str * t_15 = v3->f2;
tn_str * t_16 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), t_12, ((tn_str *)&s_13), v7, ((tn_str *)&s_14), t_15 }, 6);
f__warn_unit_look(v3, t_16);
}
}


f__by_speed_unit_look(v4);
return v4;
}
static inline S_unit_look_UnitClips f__clip_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2, S_unit_look_UnitClips v3, tn_arr * v4, S_unit_look_Talk * v5) {
S_view_fields_Block * v6;
S_unit_look_UnitClips v7;
int32_t v8;
int32_t v9;
S_game_rows_At v10;
tn_str * v11;
S_game_rows_At v12;
tn_str * v13;
S_game_rows_At v14;
S_game_rows_At v15;
tn_arr * v16;
S_unit_look__Step v17;
int32_t v18;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
v6 = t_1;
v7 = v3;
int32_t t_2 = v4->len;
v8 = t_2;
v7.f9 = v8;
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 99,108,105,112,0 } };
S_game_rows_At t_4 = f_part_view_fields(v6, ((tn_str *)&s_3));
int32_t t_5 = f__play_unit_look(v0, t_4, v2, v4, v5);
v9 = t_5;
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 115,112,101,101,100,0 } };
float t_7 = v7.f0;
float t_8 = f_number_view_fields(v6, ((tn_str *)&s_6), t_7);
v7.f0 = t_8;
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 115,112,101,101,100,82,101,102,0 } };
float t_10 = v7.f1;
float t_11 = f_number_view_fields(v6, ((tn_str *)&s_9), t_10);
v7.f1 = t_11;
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 102,97,100,101,0 } };
float t_13 = v7.f2;
float t_14 = f_number_view_fields(v6, ((tn_str *)&s_12), t_13);
v7.f2 = t_14;
int32_t t_15;
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 108,111,111,112,0 } };
int32_t t_17 = v7.f5;
uint8_t t_18 = f_flag_view_fields(v6, ((tn_str *)&s_16), (t_17 != 0));
uint8_t t_19 = t_18;
switch (t_19) {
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
v7.f5 = t_15;
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 109,97,115,107,0 } };
S_game_rows_At t_21 = f_part_view_fields(v6, ((tn_str *)&s_20));
v10 = t_21;
int32_t t_22 = v10.f0;
if ((t_22 >= 0)) {
tn_str * t_23 = f__text_unit_look(v0, v10);
v11 = t_23;
int32_t t_24 = f__find_unit_look(v5, 0, v11);
v7.f4 = t_24;
int32_t t_25 = v7.f4;
if ((t_25 < 0)) {
static const struct { int32_t len; char d[12]; } s_26 = { 11, { 97,110,105,109,97,116,105,111,110,115,46,0 } };
tn_str * t_27 = f_kind_name_unit_look(v2);
static const struct { int32_t len; char d[14]; } s_28 = { 13, { 58,32,109,97,115,107,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[12]; } s_29 = { 11, { 39,32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_26), t_27, ((tn_str *)&s_28), v11, ((tn_str *)&s_29) }, 5);
f__warn_unit_look(v5, t_30);
}
if ((v2 == 2)) {
v7.f3 = 1;
}
}
static const struct { int32_t len; char d[6]; } s_31 = { 5, { 108,97,121,101,114,0 } };
S_game_rows_At t_32 = f_part_view_fields(v6, ((tn_str *)&s_31));
v12 = t_32;
char *m_33 = tn_mark();
int64_t dr_34 = tn_del_in();
{
for (v18 = 0; v18 < 1; v18++) { tn_release(m_33); tn_del_round(dr_34);
uint8_t t_35 = f_is_text_view_fields(v0, v12);
if (t_35) {
tn_str * t_36 = f__text_unit_look(v0, v12);
v13 = t_36;
int32_t t_37;
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 98,97,115,101,0 } };
uint8_t t_39 = ((uint8_t)tn_streq(v13, ((tn_str *)&s_38)));
switch (t_39) {
case INT64_C(1):
{
t_37 = 0;
break;
}
default: {
int32_t t_40;
static const struct { int32_t len; char d[4]; } s_41 = { 3, { 104,105,116,0 } };
uint8_t t_42 = ((uint8_t)tn_streq(v13, ((tn_str *)&s_41)));
switch (t_42) {
case INT64_C(1):
{
t_40 = 2;
break;
}
default: {
t_40 = 1;
break;
}
}
t_37 = t_40;
break;
}
}
v7.f3 = t_37;
} else {
uint8_t t_43 = f_is_number_view_fields(v0, v12);
if (t_43) {
float t_44 = f_number_at_view_fields(v0, v12, (0.0f));
float t_45 = f_within_view_fields(t_44, (0.0f), (2.0f));
int32_t t_46 = tn_f2i32(t_45);
v7.f3 = t_46;
}
}
}
tn_release(m_33); tn_del_round(dr_34);
}
 tn_del_out(dr_34);
static const struct { int32_t len; char d[6]; } s_47 = { 5, { 98,108,101,110,100,0 } };
S_game_rows_At t_48 = f_part_view_fields(v6, ((tn_str *)&s_47));
v14 = t_48;
static const struct { int32_t len; char d[7]; } s_49 = { 6, { 101,118,101,110,116,115,0 } };
S_game_rows_At t_50 = f_part_view_fields(v6, ((tn_str *)&s_49));
v15 = t_50;
int32_t t_51 = v14.f0;
if ((t_51 < 0)) {
int32_t t_52 = v4->len;
v7.f6 = (t_52 - v8);
int32_t t_53 = v15.f0;
if ((t_53 >= 0)) {
f__events_unit_look(v0, v15, v2, v4, v5);
}
int32_t t_54 = v4->len;
int32_t t_55 = v7.f6;
int32_t t_56; if (__builtin_expect(__builtin_sub_overflow((t_54 - v8), t_55, &t_56), 0)) tn_panic(217, 17028874518, 0, 0);
v7.f7 = t_56;
return v7;
}
tn_arr * t_57 = f__steps_unit_look(v0, v14, v2, v5);
v16 = t_57;
int32_t t_58 = v16->len;
uint8_t t_59 = (t_58 > 0);
if (t_59) {
t_59 = (v9 == 0);
}
if (t_59) {
int64_t t_60 = (int64_t)0;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v16->len, 0)) tn_panic(1, 17028874522, t_60, v16->len);
int32_t t_61 = ((S_unit_look__Step *)v16->p)[t_60].f0;
tn_del_alive(v4, 0, 17028874522);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
((float *)v4->p)[v4->len++] = ((float)t_61);
}
int32_t t_62 = v4->len;
v7.f6 = (t_62 - v8);
int32_t t_63 = v15.f0;
if ((t_63 >= 0)) {
f__events_unit_look(v0, v15, v2, v4, v5);
}
int32_t t_64 = v4->len;
int32_t t_65 = v7.f6;
int32_t t_66; if (__builtin_expect(__builtin_sub_overflow((t_64 - v8), t_65, &t_66), 0)) tn_panic(217, 17028874525, 0, 0);
v7.f7 = t_66;
int32_t t_67 = v16->len;
v7.f8 = t_67;
tn_arr * t_68 = v16;
for (int64_t it_68 = 0; it_68 < t_68->len; it_68++) {
v17 = ((S_unit_look__Step *)t_68->p)[it_68];
int32_t t_69 = v17.f0;
tn_del_alive(v4, 0, 17028874528);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
((float *)v4->p)[v4->len++] = ((float)t_69);
float t_70 = v17.f1;
tn_del_alive(v4, 0, 17028874529);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
((float *)v4->p)[v4->len++] = t_70;
}


return v7;
}
static inline S_unit_look_UnitMove f__still_unit_look(void) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_unit_look_UnitMove t_2 = (S_unit_look_UnitMove){ .f0 = t_1, .f1 = (0.0f), .f2 = (1.0f), .f3 = (0.0f), .f4 = (0.0f), .f5 = (0.04f), .f6 = (8.0f), .f7 = (0.25f), .f8 = (3.15f), .f9 = (4.0f), .f10 = (1.0f), .f11 = 0, .f12 = 0, .f13 = 0, .f14 = 1, .f15 = (-1), .f16 = 0, .f17 = 0, .f18 = 0, .f19 = (-1) };
return t_2;
}
static inline S_unit_look_UnitMove f__moved_unit_look(S_vec3 v0, float v1) {
S_unit_look_UnitMove v2;
S_unit_look_UnitMove t_1 = f__still_unit_look();
v2 = t_1;
v2.f0 = v0;
v2.f1 = v1;
return v2;
}
static inline S_unit_look_UnitMove f__turned_unit_look(S_vec3 v0, float v1) {
S_unit_look_UnitMove v2;
S_unit_look_UnitMove t_1 = f__moved_unit_look(v0, (v1 * (0.017453292f)));
v2 = t_1;
v2.f11 = 1;
return v2;
}
static inline S_unit_look_UnitMove f__burst_unit_look(int32_t v0, S_vec3 v1, float v2, int32_t v3, float v4, float v5) {
S_unit_look_UnitMove v6;
S_unit_look_UnitMove t_1 = f__moved_unit_look(v1, v2);
v6 = t_1;
v6.f11 = v0;
v6.f12 = 5;
v6.f15 = v3;
v6.f5 = v4;
v6.f6 = v5;
return v6;
}
static inline S_unit_look_UnitMove f__follower(S_vec3 v0, int32_t v1, float v2, float v3, float v4) {
S_unit_look_UnitMove v5;
S_unit_look_UnitMove t_1 = f__moved_unit_look(v0, v2);
v5 = t_1;
v5.f11 = 1;
v5.f17 = v1;
v5.f8 = (v3 * (0.017453292f));
v5.f9 = (v4 * (0.017453292f));
return v5;
}
static tn_enum * f__ready_unit_look(tn_str * v0) {
S_vec3 v1;
S_vec3 v2;
S_vec3 v3;
S_vec3 v4;
S_unit_look_UnitMove v5;
S_vec3 t_1 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
v1 = t_1;
S_vec3 t_2 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
v2 = t_2;
S_vec3 t_3 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
v3 = t_3;
S_vec3 t_4 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
v4 = t_4;
S_unit_look_UnitMove t_5 = f__still_unit_look();
v5 = t_5;
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 98,111,98,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_6)))) {
S_unit_look_UnitMove t_7 = f__moved_unit_look(v2, (0.05f));
v5 = t_7;
v5.f12 = 1;
v5.f13 = 1;
v5.f2 = (1.2f);
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 109,111,118,101,0 } };
int32_t t_9 = f_state_bit(((tn_str *)&s_8));
v5.f16 = t_9;
} else {
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 104,111,118,101,114,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_10)))) {
S_unit_look_UnitMove t_11 = f__moved_unit_look(v2, (0.12f));
v5 = t_11;
v5.f2 = (0.48f);
} else {
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 115,119,97,121,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_12)))) {
S_unit_look_UnitMove t_13 = f__turned_unit_look(v1, (4.0f));
v5 = t_13;
v5.f2 = (0.5f);
} else {
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 115,112,105,110,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_14)))) {
S_unit_look_UnitMove t_15 = f__turned_unit_look(v2, (0.0f));
v5 = t_15;
v5.f4 = ((180.0f) * (0.017453292f));
} else {
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 119,104,101,101,108,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_16)))) {
S_unit_look_UnitMove t_17 = f__turned_unit_look(v3, (0.0f));
v5 = t_17;
v5.f13 = 1;
v5.f4 = (-5.0f);
} else {
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 115,116,101,101,114,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_18)))) {
S_unit_look_UnitMove t_19 = f__follower(v2, 6, (1.0f), (45.0f), (0.0f));
v5 = t_19;
} else {
static const struct { int32_t len; char d[11]; } s_20 = { 10, { 115,117,115,112,101,110,115,105,111,110,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_20)))) {
S_unit_look_UnitMove t_21 = f__moved_unit_look(v2, (1.0f));
v5 = t_21;
v5.f17 = 7;
v5.f14 = 0;
} else {
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 112,117,108,115,101,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_22)))) {
S_unit_look_UnitMove t_23 = f__moved_unit_look(v4, (0.05f));
v5 = t_23;
v5.f11 = 2;
} else {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 114,101,99,111,105,108,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_24)))) {
S_vec3 t_25 = f_shader_new_vec3_float_float_float((-1.0f), (0.0f), (0.0f));
S_unit_look_UnitMove t_26 = f__burst_unit_look(0, t_25, (0.15f), 0, (0.02f), (12.0f));
v5 = t_26;
} else {
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 108,117,110,103,101,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_27)))) {
S_unit_look_UnitMove t_28 = f__burst_unit_look(0, v1, (0.12f), 0, (0.08f), (8.0f));
v5 = t_28;
} else {
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 115,104,97,107,101,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_29)))) {
S_unit_look_UnitMove t_30 = f__burst_unit_look(0, v3, (0.05f), 1, (0.0f), (10.0f));
v5 = t_30;
v5.f12 = 0;
v5.f2 = (18.0f);
} else {
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 102,108,97,112,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_31)))) {
S_unit_look_UnitMove t_32 = f__turned_unit_look(v1, (25.0f));
v5 = t_32;
v5.f2 = (3.0f);
} else {
static const struct { int32_t len; char d[4]; } s_33 = { 3, { 112,111,112,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_33)))) {
S_unit_look_UnitMove t_34 = f__burst_unit_look(2, v4, (-0.35f), 2, (0.0f), (6.0f));
v5 = t_34;
v5.f14 = 0;
} else {
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 115,113,117,97,115,104,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_35)))) {
S_vec3 t_36 = f_shader_new_vec3_float_float_float((0.5f), (-1.0f), (0.5f));
S_unit_look_UnitMove t_37 = f__burst_unit_look(2, t_36, (0.15f), 0, (0.03f), (10.0f));
v5 = t_37;
} else {
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 108,101,97,110,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_38)))) {
S_unit_look_UnitMove t_39 = f__follower(v1, 1, (0.12f), (15.0f), (0.0f));
v5 = t_39;
static const struct { int32_t len; char d[5]; } s_40 = { 4, { 109,111,118,101,0 } };
int32_t t_41 = f_state_bit(((tn_str *)&s_40));
v5.f16 = t_41;
} else {
static const struct { int32_t len; char d[4]; } s_42 = { 3, { 97,105,109,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_42)))) {
S_unit_look_UnitMove t_43 = f__follower(v2, 2, (0.0f), (180.0f), (180.0f));
v5 = t_43;
} else {
static const struct { int32_t len; char d[9]; } s_44 = { 8, { 97,105,109,80,105,116,99,104,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_44)))) {
S_unit_look_UnitMove t_45 = f__follower(v3, 3, (0.0f), (30.0f), (90.0f));
v5 = t_45;
} else {
static const struct { int32_t len; char d[5]; } s_46 = { 4, { 108,111,111,107,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_46)))) {
S_unit_look_UnitMove t_47 = f__follower(v2, 2, (0.0f), (70.0f), (240.0f));
v5 = t_47;
} else {
static const struct { int32_t len; char d[6]; } s_48 = { 5, { 97,108,105,103,110,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_48)))) {
S_unit_look_UnitMove t_49 = f__follower(v2, 5, (1.0f), (0.0f), (0.0f));
v5 = t_49;
v5.f8 = (3.15f);
v5.f9 = (8.0f);
} else {
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 102,97,108,108,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_50)))) {
S_unit_look_UnitMove t_51 = f__turned_unit_look(v1, (90.0f));
v5 = t_51;
v5.f17 = 4;
v5.f15 = 3;
v5.f6 = (0.6f);
} else {
static const struct { int32_t len; char d[5]; } s_52 = { 4, { 115,105,110,107,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_52)))) {
S_vec3 t_53 = f_shader_new_vec3_float_float_float((0.0f), (-1.0f), (0.0f));
S_unit_look_UnitMove t_54 = f__moved_unit_look(t_53, (0.8f));
v5 = t_54;
v5.f17 = 4;
v5.f15 = 3;
v5.f6 = (2.5f);
} else {
static const struct { int32_t len; char d[7]; } s_55 = { 6, { 99,117,115,116,111,109,0 } };
uint8_t t_56 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_55)));
if (t_56) {
static const struct { int32_t len; char d[1]; } s_57 = { 0, { 0 } };
t_56 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_57)));
}
if (t_56) {
return ((tn_enum *)&tags[1]);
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
}
}
int32_t t_58 = v5.f17;
uint8_t t_59 = (t_58 == 6);
if (!t_59) {
int32_t t_60 = v5.f17;
t_59 = (t_60 == 1);
}
if (t_59) {
v5.f9 = (4.0f);
}
tn_enum * t_61 = tn_alloc(sizeof(V_9b05dc8c));
t_61->tag = 0;
((V_9b05dc8c *)t_61)->f0 = v5;
return t_61;
}
static tn_enum * f__move_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, float v2, S_unit_look_Talk * v3) {
S_view_fields_Block * v4;
tn_str * v5;
S_unit_look_UnitMove v6;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
v4 = t_1;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 99,117,115,116,111,109,0 } };
tn_str * t_4 = f_word_view_fields(v4, ((tn_str *)&s_2), ((tn_str *)&s_3));
v5 = t_4;
tn_enum * t_5 = f__ready_unit_look(v5);
tn_enum * t_6 = t_5;
switch (t_6->tag) {
case INT64_C(0):
{
v6 = ((V_9b05dc8c *)t_6)->f0;
tn_enum * t_7 = f__described_unit_look(v0, v4, v6, v2, v3);
return t_7;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[26]; } s_8 = { 25, { 117,110,107,110,111,119,110,32,112,114,111,99,101,100,117,114,97,108,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 39,32,40,0 } };
static const struct { int32_t len; char d[151]; } s_10 = { 150, { 98,111,98,44,32,104,111,118,101,114,44,32,115,119,97,121,44,32,115,112,105,110,44,32,119,104,101,101,108,44,32,115,116,101,101,114,44,32,115,117,115,112,101,110,115,105,111,110,44,32,112,117,108,115,101,44,32,114,101,99,111,105,108,44,32,108,117,110,103,101,44,32,115,104,97,107,101,44,32,102,108,97,112,44,32,112,111,112,44,32,115,113,117,97,115,104,44,32,108,101,97,110,44,32,97,105,109,44,32,97,105,109,80,105,116,99,104,44,32,108,111,111,107,44,32,97,108,105,103,110,44,32,102,97,108,108,44,32,115,105,110,107,44,32,99,117,115,116,111,109,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 41,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_8), v5, ((tn_str *)&s_9), ((tn_str *)&s_10), ((tn_str *)&s_11) }, 5);
f__warn_unit_look(v3, t_12);
return ((tn_enum *)&tags[1]);
}
static tn_enum * f__described_unit_look(S_game_rows_Doc * v0, S_view_fields_Block * v1, S_unit_look_UnitMove v2, float v3, S_unit_look_Talk * v4) {
S_unit_look_UnitMove v5;
tn_str * v6;
tn_str * v7;
float v8;
tn_str * v9;
S_game_rows_At v10;
int32_t v11;
int32_t v12;
v5 = v2;
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 110,111,100,101,0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_word_view_fields(v1, ((tn_str *)&s_1), ((tn_str *)&s_2));
v6 = t_3;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v11 = 0; v11 < 1; v11++) { tn_release(m_4); tn_del_round(dr_5);
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 99,104,97,110,110,101,108,0 } };
uint8_t t_7 = f_has_view_fields(v1, ((tn_str *)&s_6));
if (t_7) {
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 99,104,97,110,110,101,108,0 } };
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
tn_str * t_10 = f_word_view_fields(v1, ((tn_str *)&s_8), ((tn_str *)&s_9));
v7 = t_10;
int32_t t_11;
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 114,111,116,97,116,101,0 } };
uint8_t t_13 = ((uint8_t)tn_streq(v7, ((tn_str *)&s_12)));
switch (t_13) {
case INT64_C(1):
{
t_11 = 1;
break;
}
default: {
int32_t t_14;
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 115,99,97,108,101,0 } };
uint8_t t_16 = ((uint8_t)tn_streq(v7, ((tn_str *)&s_15)));
switch (t_16) {
case INT64_C(1):
{
t_14 = 2;
break;
}
default: {
t_14 = 0;
break;
}
}
t_11 = t_14;
break;
}
}
v5.f11 = t_11;
}
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 97,120,105,115,0 } };
S_game_rows_At t_18 = f_part_view_fields(v1, ((tn_str *)&s_17));
S_vec3 t_19 = v5.f0;
S_vec3 t_20 = f__numbers_unit_look(v0, t_18, t_19);
v5.f0 = t_20;
static const struct { int32_t len; char d[4]; } s_21 = { 3, { 97,109,112,0 } };
uint8_t t_22 = f_has_view_fields(v1, ((tn_str *)&s_21));
if (t_22) {
static const struct { int32_t len; char d[4]; } s_23 = { 3, { 97,109,112,0 } };
float t_24 = f_number_view_fields(v1, ((tn_str *)&s_23), (0.0f));
float t_25;
int32_t t_26 = v5.f11;
uint8_t t_27 = (t_26 == 1);
switch (t_27) {
case INT64_C(1):
{
t_25 = (0.017453292f);
break;
}
default: {
t_25 = (1.0f);
break;
}
}
v5.f1 = (t_24 * t_25);
}
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 114,97,100,105,117,115,0 } };
float t_29 = f_number_view_fields(v1, ((tn_str *)&s_28), (0.0f));
v8 = t_29;
if (((uint8_t)tn_lt_f32((0.0f), v8))) {
v5.f4 = ((-1.0f) / v8);
}
static const struct { int32_t len; char d[5]; } s_30 = { 4, { 115,112,105,110,0 } };
uint8_t t_31 = f_has_view_fields(v1, ((tn_str *)&s_30));
if (t_31) {
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 115,112,105,110,0 } };
float t_33 = f_number_view_fields(v1, ((tn_str *)&s_32), (0.0f));
v5.f4 = (t_33 * (0.017453292f));
}
static const struct { int32_t len; char d[5]; } s_34 = { 4, { 119,97,118,101,0 } };
static const struct { int32_t len; char d[1]; } s_35 = { 0, { 0 } };
tn_str * t_36 = f_word_view_fields(v1, ((tn_str *)&s_34), ((tn_str *)&s_35));
v9 = t_36;
static const struct { int32_t len; char d[1]; } s_37 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v9, ((tn_str *)&s_37)))) {
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 115,105,110,101,0 } };
static const struct { int32_t len; char d[4]; } s_39 = { 3, { 97,98,115,0 } };
static const struct { int32_t len; char d[4]; } s_40 = { 3, { 115,97,119,0 } };
static const struct { int32_t len; char d[9]; } s_41 = { 8, { 116,114,105,97,110,103,108,101,0 } };
static const struct { int32_t len; char d[7]; } s_42 = { 6, { 115,113,117,97,114,101,0 } };
static const struct { int32_t len; char d[6]; } s_43 = { 5, { 99,111,110,115,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_44 = tn_arr_new(6, 8, 17028874684);
#else
tn_arr * t_44 = tn_arr_new(6, 4, 17028874684);
#endif
((tn_str * *)t_44->p)[0] = ((tn_str *)&s_38);
((tn_str * *)t_44->p)[1] = ((tn_str *)&s_39);
((tn_str * *)t_44->p)[2] = ((tn_str *)&s_40);
((tn_str * *)t_44->p)[3] = ((tn_str *)&s_41);
((tn_str * *)t_44->p)[4] = ((tn_str *)&s_42);
((tn_str * *)t_44->p)[5] = ((tn_str *)&s_43);
int32_t t_45 = (int32_t)tn_index_str(t_44, (int64_t)v9);
int32_t t_46 = t_45 > 0 ? t_45 : 0;
v5.f12 = t_46;
}
static const struct { int32_t len; char d[5]; } s_47 = { 4, { 102,114,101,113,0 } };
float t_48 = v5.f2;
float t_49 = f_number_view_fields(v1, ((tn_str *)&s_47), t_48);
v5.f2 = t_49;
static const struct { int32_t len; char d[3]; } s_50 = { 2, { 98,121,0 } };
uint8_t t_51 = f_has_view_fields(v1, ((tn_str *)&s_50));
if (t_51) {
int32_t t_52;
static const struct { int32_t len; char d[3]; } s_53 = { 2, { 98,121,0 } };
static const struct { int32_t len; char d[1]; } s_54 = { 0, { 0 } };
tn_str * t_55 = f_word_view_fields(v1, ((tn_str *)&s_53), ((tn_str *)&s_54));
static const struct { int32_t len; char d[9]; } s_56 = { 8, { 100,105,115,116,97,110,99,101,0 } };
uint8_t t_57 = ((uint8_t)tn_streq(t_55, ((tn_str *)&s_56)));
switch (t_57) {
case INT64_C(1):
{
t_52 = 1;
break;
}
default: {
t_52 = 0;
break;
}
}
v5.f13 = t_52;
}
static const struct { int32_t len; char d[6]; } s_58 = { 5, { 112,104,97,115,101,0 } };
float t_59 = v5.f3;
float t_60 = f_number_view_fields(v1, ((tn_str *)&s_58), t_59);
v5.f3 = t_60;
int32_t t_61;
static const struct { int32_t len; char d[12]; } s_62 = { 11, { 114,97,110,100,111,109,80,104,97,115,101,0 } };
int32_t t_63 = v5.f14;
uint8_t t_64 = f_flag_view_fields(v1, ((tn_str *)&s_62), (t_63 != 0));
uint8_t t_65 = t_64;
switch (t_65) {
case INT64_C(1):
{
t_61 = 1;
break;
}
default: {
t_61 = 0;
break;
}
}
v5.f14 = t_61;
}
tn_release(m_4); tn_del_round(dr_5);
}
 tn_del_out(dr_5);
static const struct { int32_t len; char d[3]; } s_66 = { 2, { 111,110,0 } };
uint8_t t_67 = f_has_view_fields(v1, ((tn_str *)&s_66));
if (t_67) {
char *m_68 = tn_mark();
int64_t dr_69 = tn_del_in();
{
for (v12 = 0; v12 < 1; v12++) { tn_release(m_68); tn_del_round(dr_69);
static const struct { int32_t len; char d[3]; } s_70 = { 2, { 111,110,0 } };
static const struct { int32_t len; char d[1]; } s_71 = { 0, { 0 } };
tn_str * t_72 = f_word_view_fields(v1, ((tn_str *)&s_70), ((tn_str *)&s_71));
int32_t t_73 = f__event_unit_look(t_72);
v5.f15 = t_73;
}
tn_release(m_68); tn_del_round(dr_69);
}
 tn_del_out(dr_69);
int32_t t_74 = v5.f15;
if ((t_74 < 0)) {
static const struct { int32_t len; char d[53]; } s_75 = { 52, { 112,114,111,99,101,100,117,114,97,108,58,32,39,111,110,39,32,109,117,115,116,32,98,101,32,97,116,116,97,99,107,44,32,104,105,116,44,32,115,112,97,119,110,32,111,114,32,100,101,97,116,104,0 } };
f__warn_unit_look(v4, ((tn_str *)&s_75));
}
}
static const struct { int32_t len; char d[7]; } s_76 = { 6, { 97,116,116,97,99,107,0 } };
float t_77 = v5.f5;
float t_78 = f_number_view_fields(v1, ((tn_str *)&s_76), t_77);
v5.f5 = t_78;
static const struct { int32_t len; char d[6]; } s_79 = { 5, { 100,101,99,97,121,0 } };
float t_80 = v5.f6;
float t_81 = f_number_view_fields(v1, ((tn_str *)&s_79), t_80);
v5.f6 = t_81;
static const struct { int32_t len; char d[9]; } s_82 = { 8, { 100,117,114,97,116,105,111,110,0 } };
float t_83 = v5.f6;
float t_84 = f_number_view_fields(v1, ((tn_str *)&s_82), t_83);
v5.f6 = t_84;
static const struct { int32_t len; char d[5]; } s_85 = { 4, { 119,104,101,110,0 } };
S_game_rows_At t_86 = f_part_view_fields(v1, ((tn_str *)&s_85));
v10 = t_86;
uint8_t t_87 = f_is_text_view_fields(v0, v10);
uint8_t t_88 = t_87;
if (!t_88) {
int32_t t_89 = f_kind_of_game_rows(v0, v10);
uint8_t t_90 = (t_89 == 4);
if (t_90) {
int32_t t_91 = f_size_of_game_rows(v0, v10);
t_90 = (t_91 > 0);
}
t_88 = t_90;
}
if (t_88) {
static const struct { int32_t len; char d[11]; } s_92 = { 10, { 112,114,111,99,101,100,117,114,97,108,0 } };
int32_t t_93 = f__when(v4, v0, v10, ((tn_str *)&s_92));
v5.f16 = t_93;
}
static const struct { int32_t len; char d[5]; } s_94 = { 4, { 102,97,100,101,0 } };
float t_95 = v5.f7;
float t_96 = f_number_view_fields(v1, ((tn_str *)&s_94), t_95);
v5.f7 = t_96;
static const struct { int32_t len; char d[6]; } s_97 = { 5, { 108,105,109,105,116,0 } };
uint8_t t_98 = f_has_view_fields(v1, ((tn_str *)&s_97));
if (t_98) {
static const struct { int32_t len; char d[6]; } s_99 = { 5, { 108,105,109,105,116,0 } };
float t_100 = f_number_view_fields(v1, ((tn_str *)&s_99), (180.0f));
v5.f8 = (t_100 * (0.017453292f));
}
static const struct { int32_t len; char d[10]; } s_101 = { 9, { 116,117,114,110,83,112,101,101,100,0 } };
uint8_t t_102 = f_has_view_fields(v1, ((tn_str *)&s_101));
if (t_102) {
static const struct { int32_t len; char d[10]; } s_103 = { 9, { 116,117,114,110,83,112,101,101,100,0 } };
float t_104 = f_number_view_fields(v1, ((tn_str *)&s_103), (180.0f));
v5.f9 = (t_104 * (0.017453292f));
}
int32_t t_105;
static const struct { int32_t len; char d[13]; } s_106 = { 12, { 115,99,97,108,101,66,121,83,112,101,101,100,0 } };
int32_t t_107 = v5.f18;
uint8_t t_108 = f_flag_view_fields(v1, ((tn_str *)&s_106), (t_107 != 0));
uint8_t t_109 = t_108;
switch (t_109) {
case INT64_C(1):
{
t_105 = 1;
break;
}
default: {
t_105 = 0;
break;
}
}
v5.f18 = t_105;
static const struct { int32_t len; char d[9]; } s_110 = { 8, { 115,112,101,101,100,82,101,102,0 } };
float t_111;
uint8_t t_112 = ((uint8_t)tn_lt_f32((0.0f), v3));
switch (t_112) {
case INT64_C(1):
{
t_111 = v3;
break;
}
default: {
t_111 = (1.0f);
break;
}
}
float t_113 = f_number_view_fields(v1, ((tn_str *)&s_110), t_111);
v5.f10 = t_113;
static const struct { int32_t len; char d[6]; } s_114 = { 5, { 119,104,101,101,108,0 } };
uint8_t t_115 = f_has_view_fields(v1, ((tn_str *)&s_114));
if (t_115) {
static const struct { int32_t len; char d[6]; } s_116 = { 5, { 119,104,101,101,108,0 } };
float t_117 = f_number_view_fields(v1, ((tn_str *)&s_116), (-1.0f));
float t_118 = f_within_view_fields(t_117, (-1000000.0f), (1000000.0f));
int32_t t_119 = tn_f2i32(t_118);
v5.f19 = t_119;
}
int32_t t_120 = v5.f17;
uint8_t t_121 = (t_120 == 7);
if (t_121) {
int32_t t_122 = v5.f19;
uint8_t t_123 = (t_122 < 0);
if (!t_123) {
static const struct { int32_t len; char d[1]; } s_124 = { 0, { 0 } };
t_123 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_124)));
}
t_121 = t_123;
}
if (t_121) {
static const struct { int32_t len; char d[87]; } s_125 = { 86, { 112,114,111,99,101,100,117,114,97,108,32,115,117,115,112,101,110,115,105,111,110,58,32,110,101,101,100,115,32,34,110,111,100,101,34,32,97,110,100,32,34,119,104,101,101,108,34,32,40,116,104,101,32,118,101,104,105,99,108,101,32,100,101,102,105,110,105,116,105,111,110,39,115,32,119,104,101,101,108,32,105,110,100,101,120,41,0 } };
f__warn_unit_look(v4, ((tn_str *)&s_125));
return ((tn_enum *)&tags[1]);
}
f__name_unit_look(v4, v6);
tn_enum * t_126 = tn_alloc(sizeof(V_9b05dc8c));
t_126->tag = 0;
((V_9b05dc8c *)t_126)->f0 = v5;
return t_126;
}
static tn_arr * f_moves_unit_look(S_game_rows_Doc * v0, S_unit_look_UnitFacts v1, int32_t v2, S_unit_look_Talk * v3) {
tn_arr * v4;
S_game_rows_At v5;
S_game_rows_At v6;
S_unit_look_UnitMove v7;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_unit_look_UnitMove), 17028874721);
v4 = t_1;
v5 = ((S_game_rows_At){ .f0 = 0 });
if ((v2 < 2)) {
int32_t t_2 = f_kind_of_game_rows(v0, v5);
if ((t_2 != 4)) {
static const struct { int32_t len; char d[28]; } s_3 = { 27, { 112,114,111,99,101,100,117,114,97,108,32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,0 } };
f__warn_unit_look(v3, ((tn_str *)&s_3));
}
tn_arr * t_4 = f__items_unit_look(v0, v5);
tn_arr * t_5 = t_4;
for (int64_t it_5 = 0; it_5 < t_5->len; it_5++) {
v6 = ((S_game_rows_At *)t_5->p)[it_5];
float t_6 = v1.f0;
tn_enum * t_7 = f__move_unit_look(v0, v6, t_6, v3);
tn_enum * t_8 = t_7;
switch (t_8->tag) {
case INT64_C(0):
{
v7 = ((V_9b05dc8c *)t_8)->f0;
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_unit_look_UnitMove));
((S_unit_look_UnitMove *)v4->p)[v4->len++] = v7;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}


}
if ((v2 > 0)) {
f__usual_moves(v1, v4);
}
return v4;
}
static void f__give_unit_look(tn_arr * v0, tn_str * v1) {
S_unit_look_UnitMove v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_enum * t_1 = f__ready_unit_look(v1);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
v2 = ((V_9b05dc8c *)t_2)->f0;
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_unit_look_UnitMove), ks);
((S_unit_look_UnitMove *)v0->p)[v0->len++] = v2;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
static void f__sink_unit_look(tn_arr * v0, float v1, float v2) {
S_unit_look_UnitMove v3;
S_unit_look_UnitMove v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 115,105,110,107,0 } };
tn_enum * t_2 = f__ready_unit_look(((tn_str *)&s_1));
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
v3 = ((V_9b05dc8c *)t_3)->f0;
v4 = v3;
v4.f1 = v1;
v4.f6 = v2;
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_unit_look_UnitMove), ks);
((S_unit_look_UnitMove *)v0->p)[v0->len++] = v4;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
static void f__usual_moves(S_unit_look_UnitFacts v0, tn_arr * v1) {
uint8_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0.f4;
v2 = (((t_1 >> (6 & 31)) & 1) != 0);
int32_t t_2 = v0.f2;
if ((t_2 != 0)) {
if ((!v2)) {
float t_3 = v0.f1;
tn_ks = ks; tn_ksd = 0;
f__sink_unit_look(v1, (1.2f), t_3);
}
return;
}
int32_t t_4 = v0.f3;
if ((t_4 != 0)) {
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 104,111,118,101,114,0 } };
tn_ks = ks; tn_ksd = 0;
f__give_unit_look(v1, ((tn_str *)&s_5));
} else {
int32_t t_6 = v0.f4;
if ((((t_6 >> (1 & 31)) & 1) == 0)) {
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 98,111,98,0 } };
tn_ks = ks; tn_ksd = 0;
f__give_unit_look(v1, ((tn_str *)&s_7));
}
if ((!v2)) {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 102,97,108,108,0 } };
tn_ks = ks; tn_ksd = 0;
f__give_unit_look(v1, ((tn_str *)&s_8));
float t_9 = v0.f1;
tn_ks = ks; tn_ksd = 0;
f__sink_unit_look(v1, (0.6f), t_9);
}
}
int32_t t_10 = v0.f4;
if ((((t_10 >> (2 & 31)) & 1) == 0)) {
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 108,117,110,103,101,0 } };
tn_ks = ks; tn_ksd = 0;
f__give_unit_look(v1, ((tn_str *)&s_11));
}
int32_t t_12 = v0.f4;
if ((((t_12 >> (7 & 31)) & 1) == 0)) {
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 112,111,112,0 } };
tn_ks = ks; tn_ksd = 0;
f__give_unit_look(v1, ((tn_str *)&s_13));
}
}
static inline S_unit_look_UnitPart f__part_unit_look(int32_t v0) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t_2 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_unit_look_UnitPart t_3 = (S_unit_look_UnitPart){ .f0 = t_1, .f1 = t_2, .f2 = (1.0f), .f3 = (2.0f), .f4 = (1.0f), .f5 = v0, .f6 = (-1), .f7 = (-1), .f8 = (-1), .f9 = 0, .f10 = (-2), .f11 = 1 };
return t_3;
}
static inline int32_t f__node_unit_look(S_unit_look_Talk * v0, S_game_rows_Doc * v1, S_game_rows_At v2, tn_str * v3) {
tn_str * v4;
int32_t v5;
uint8_t t_1 = f_is_text_view_fields(v1, v2);
if ((!t_1)) {
return (-1);
}
tn_str * t_2 = f__text_unit_look(v1, v2);
v4 = t_2;
int32_t t_3 = f__find_unit_look(v0, 0, v4);
v5 = t_3;
if ((v5 < 0)) {
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 58,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[16]; } s_5 = { 15, { 39,32,110,111,116,32,102,111,117,110,100,32,105,110,32,0 } };
tn_str * t_6 = v0->f2;
tn_str * t_7 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_4), v4, ((tn_str *)&s_5), t_6 }, 5);
f__warn_unit_look(v0, t_7);
}
return v5;
}
static tn_arr * f_parts_unit_look(S_game_rows_Doc * v0, S_unit_look_Talk * v1) {
S_view_fields_Block * v2;
tn_arr * v3;
tn_arr * v4;
int32_t v5;
S_game_rows_At v6;
S_game_rows_At v7;
S_game_rows_At v8;
S_game_rows_At v9;
S_game_rows_At v10;
S_unit_look_UnitPart v11;
S_game_rows_At v12;
S_unit_look_UnitPart v13;
S_game_rows_At v14;
S_view_fields_Block * v15;
tn_str * v16;
S_unit_look_UnitPart v17;
S_game_rows_At v18;
S_unit_look_UnitPart v19;
S_view_fields_Block * t_1 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
v2 = t_1;
S_unit_look_UnitPart t_2 = f__part_unit_look(0);
tn_arr * t_3 = tn_arr_new(1, sizeof(S_unit_look_UnitPart), 17028874793);
((S_unit_look_UnitPart *)t_3->p)[0] = t_2;
v3 = t_3;
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 97,116,116,97,99,104,0 } };
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 119,101,97,112,111,110,65,110,105,109,97,116,105,111,110,115,0 } };
static const struct { int32_t len; char d[15]; } s_6 = { 14, { 119,101,97,112,111,110,67,108,105,112,83,101,116,115,0 } };
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 109,117,122,122,108,101,0 } };
static const struct { int32_t len; char d[3]; } s_8 = { 2, { 102,120,0 } };
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 97,100,100,105,116,105,118,101,0 } };
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 102,111,111,116,73,75,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(7, 8, 17028874794);
#else
tn_arr * t_11 = tn_arr_new(7, 4, 17028874794);
#endif
((tn_str * *)t_11->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_11->p)[1] = ((tn_str *)&s_5);
((tn_str * *)t_11->p)[2] = ((tn_str *)&s_6);
((tn_str * *)t_11->p)[3] = ((tn_str *)&s_7);
((tn_str * *)t_11->p)[4] = ((tn_str *)&s_8);
((tn_str * *)t_11->p)[5] = ((tn_str *)&s_9);
((tn_str * *)t_11->p)[6] = ((tn_str *)&s_10);
v4 = t_11;
int32_t t_12 = v4->len;
int32_t t_13 = t_12;
int64_t l_14 = v4->len; void *d_14 = (void *)v4->p;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_13, l_14), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_13; v5++) {
tn_str * t_16 = ((tn_str * *)d_14)[(int64_t)v5];
uint8_t t_17 = f_has_view_fields(v2, t_16);
if (t_17) {
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_15, 0)) tn_panic(1, 17028874795, t_18, l_15);
int32_t t_19 = ((S_unit_look_UnitPart *)d_15)[t_18].f9;
((S_unit_look_UnitPart *)d_15)[t_18].f9 = (t_19 | ((int32_t)((uint32_t)1 << ((v5 + 1) & 31))));
}
}
} else {
for (v5 = 0; v5 < t_13; v5++) {
int64_t t_20 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_14, 0)) tn_panic(1, 17028874795, t_20, l_14);
tn_str * t_21 = ((tn_str * *)d_14)[t_20];
uint8_t t_22 = f_has_view_fields(v2, t_21);
if (t_22) {
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_15, 0)) tn_panic(1, 17028874795, t_23, l_15);
int32_t t_24 = ((S_unit_look_UnitPart *)d_15)[t_23].f9;
((S_unit_look_UnitPart *)d_15)[t_23].f9 = (t_24 | ((int32_t)((uint32_t)1 << ((v5 + 1) & 31))));
}
}

}

static const struct { int32_t len; char d[7]; } s_25 = { 6, { 97,116,116,97,99,104,0 } };
S_game_rows_At t_26 = f_part_view_fields(v2, ((tn_str *)&s_25));
tn_arr * t_27 = f__items_unit_look(v0, t_26);
tn_arr * t_28 = t_27;
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) {
v6 = ((S_game_rows_At *)t_28->p)[it_28];
S_unit_look_UnitPart t_29 = f__socket(v0, v6, v1);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_unit_look_UnitPart));
((S_unit_look_UnitPart *)v3->p)[v3->len++] = t_29;
}


static const struct { int32_t len; char d[17]; } s_30 = { 16, { 119,101,97,112,111,110,65,110,105,109,97,116,105,111,110,115,0 } };
S_game_rows_At t_31 = f_part_view_fields(v2, ((tn_str *)&s_30));
v7 = t_31;
int32_t t_32 = v7.f0;
if ((t_32 >= 0)) {
f__poses_unit_look(v0, v7, v3, v1);
}
static const struct { int32_t len; char d[15]; } s_33 = { 14, { 119,101,97,112,111,110,67,108,105,112,83,101,116,115,0 } };
S_game_rows_At t_34 = f_part_view_fields(v2, ((tn_str *)&s_33));
v8 = t_34;
int32_t t_35 = v8.f0;
uint8_t t_36 = (t_35 >= 0);
if (t_36) {
int32_t t_37 = f_kind_of_game_rows(v0, v8);
t_36 = (t_37 != 4);
}
if (t_36) {
static const struct { int32_t len; char d[51]; } s_38 = { 50, { 119,101,97,112,111,110,67,108,105,112,83,101,116,115,58,32,101,120,112,101,99,116,101,100,32,97,110,32,97,114,114,97,121,32,111,102,32,99,108,105,112,32,115,117,102,102,105,120,101,115,0 } };
f__warn_unit_look(v1, ((tn_str *)&s_38));
}
tn_arr * t_39 = f__items_unit_look(v0, v8);
tn_arr * t_40 = t_39;
for (int64_t it_40 = 0; it_40 < t_40->len; it_40++) {
v9 = ((S_game_rows_At *)t_40->p)[it_40];
S_unit_look_UnitPart t_41 = f__part_unit_look(3);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_unit_look_UnitPart));
((S_unit_look_UnitPart *)v3->p)[v3->len++] = t_41;
tn_str * t_42 = f__text_unit_look(v0, v9);
f__name_unit_look(v1, t_42);
}


static const struct { int32_t len; char d[7]; } s_43 = { 6, { 109,117,122,122,108,101,0 } };
S_game_rows_At t_44 = f_part_view_fields(v2, ((tn_str *)&s_43));
v10 = t_44;
int32_t t_45 = v10.f0;
if ((t_45 >= 0)) {
S_unit_look_UnitPart t_46 = f__part_unit_look(4);
v11 = t_46;
S_game_rows_At t_47;
uint8_t t_48 = f_is_object_view_fields(v0, v10);
uint8_t t_49 = t_48;
switch (t_49) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 110,111,100,101,0 } };
S_game_rows_At t_51 = f_value_of_game_rows(v0, v10, ((tn_str *)&s_50));
t_47 = t_51;
break;
}
default: {
t_47 = v10;
break;
}
}
static const struct { int32_t len; char d[7]; } s_52 = { 6, { 109,117,122,122,108,101,0 } };
int32_t t_53 = f__node_unit_look(v1, v0, t_47, ((tn_str *)&s_52));
v11.f6 = t_53;
static const struct { int32_t len; char d[7]; } s_54 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_55 = f_value_of_game_rows(v0, v10, ((tn_str *)&s_54));
S_vec3 t_56 = v11.f0;
S_vec3 t_57 = f__numbers_unit_look(v0, t_55, t_56);
v11.f0 = t_57;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_unit_look_UnitPart));
((S_unit_look_UnitPart *)v3->p)[v3->len++] = v11;
}
static const struct { int32_t len; char d[3]; } s_58 = { 2, { 102,120,0 } };
S_game_rows_At t_59 = f_part_view_fields(v2, ((tn_str *)&s_58));
tn_arr * t_60 = f__items_unit_look(v0, t_59);
tn_arr * t_61 = t_60;
for (int64_t it_61 = 0; it_61 < t_61->len; it_61++) {
v12 = ((S_game_rows_At *)t_61->p)[it_61];
tn_enum * t_62 = f__effect_unit_look(v0, v12, v1);
tn_enum * t_63 = t_62;
switch (t_63->tag) {
case INT64_C(0):
{
v13 = ((V_8e8ce737 *)t_63)->f0;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_unit_look_UnitPart));
((S_unit_look_UnitPart *)v3->p)[v3->len++] = v13;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}


static const struct { int32_t len; char d[9]; } s_64 = { 8, { 97,100,100,105,116,105,118,101,0 } };
S_game_rows_At t_65 = f_part_view_fields(v2, ((tn_str *)&s_64));
tn_arr * t_66 = f__items_unit_look(v0, t_65);
tn_arr * t_67 = t_66;
for (int64_t it_67 = 0; it_67 < t_67->len; it_67++) {
v14 = ((S_game_rows_At *)t_67->p)[it_67];
S_view_fields_Block * t_68 = f_open_view_fields(v0, v14);
v15 = t_68;
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 99,108,105,112,0 } };
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
tn_str * t_71 = f_word_view_fields(v15, ((tn_str *)&s_69), ((tn_str *)&s_70));
v16 = t_71;
S_unit_look_UnitPart t_72 = f__part_unit_look(6);
v17 = t_72;
int32_t t_73 = f__find_unit_look(v1, 1, v16);
v17.f6 = t_73;
int32_t t_74 = v17.f6;
if ((t_74 < 0)) {
static const struct { int32_t len; char d[17]; } s_75 = { 16, { 97,100,100,105,116,105,118,101,58,32,99,108,105,112,32,39,0 } };
static const struct { int32_t len; char d[16]; } s_76 = { 15, { 39,32,110,111,116,32,102,111,117,110,100,32,105,110,32,0 } };
tn_str * t_77 = v1->f2;
tn_str * t_78 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_75), v16, ((tn_str *)&s_76), t_77 }, 4);
f__warn_unit_look(v1, t_78);
continue;
}
static const struct { int32_t len; char d[5]; } s_79 = { 4, { 119,104,101,110,0 } };
S_game_rows_At t_80 = f_part_view_fields(v15, ((tn_str *)&s_79));
static const struct { int32_t len; char d[9]; } s_81 = { 8, { 97,100,100,105,116,105,118,101,0 } };
int32_t t_82 = f__when(v1, v0, t_80, ((tn_str *)&s_81));
v17.f9 = t_82;
static const struct { int32_t len; char d[7]; } s_83 = { 6, { 119,101,105,103,104,116,0 } };
float t_84 = f_number_view_fields(v15, ((tn_str *)&s_83), (1.0f));
v17.f4 = t_84;
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_unit_look_UnitPart));
((S_unit_look_UnitPart *)v3->p)[v3->len++] = v17;
}


static const struct { int32_t len; char d[7]; } s_85 = { 6, { 102,111,111,116,73,75,0 } };
S_game_rows_At t_86 = f_part_view_fields(v2, ((tn_str *)&s_85));
tn_arr * t_87 = f__items_unit_look(v0, t_86);
tn_arr * t_88 = t_87;
for (int64_t it_88 = 0; it_88 < t_88->len; it_88++) {
v18 = ((S_game_rows_At *)t_88->p)[it_88];
S_unit_look_UnitPart t_89 = f__part_unit_look(7);
v19 = t_89;
static const struct { int32_t len; char d[4]; } s_90 = { 3, { 104,105,112,0 } };
S_game_rows_At t_91 = f_value_of_game_rows(v0, v18, ((tn_str *)&s_90));
static const struct { int32_t len; char d[7]; } s_92 = { 6, { 102,111,111,116,73,75,0 } };
int32_t t_93 = f__node_unit_look(v1, v0, t_91, ((tn_str *)&s_92));
v19.f6 = t_93;
static const struct { int32_t len; char d[5]; } s_94 = { 4, { 107,110,101,101,0 } };
S_game_rows_At t_95 = f_value_of_game_rows(v0, v18, ((tn_str *)&s_94));
static const struct { int32_t len; char d[7]; } s_96 = { 6, { 102,111,111,116,73,75,0 } };
int32_t t_97 = f__node_unit_look(v1, v0, t_95, ((tn_str *)&s_96));
v19.f7 = t_97;
static const struct { int32_t len; char d[5]; } s_98 = { 4, { 102,111,111,116,0 } };
S_game_rows_At t_99 = f_value_of_game_rows(v0, v18, ((tn_str *)&s_98));
static const struct { int32_t len; char d[7]; } s_100 = { 6, { 102,111,111,116,73,75,0 } };
int32_t t_101 = f__node_unit_look(v1, v0, t_99, ((tn_str *)&s_100));
v19.f8 = t_101;
int32_t t_102 = v19.f6;
uint8_t t_103 = (t_102 >= 0);
if (t_103) {
int32_t t_104 = v19.f7;
t_103 = (t_104 >= 0);
}
uint8_t t_105 = t_103;
if (t_105) {
int32_t t_106 = v19.f8;
t_105 = (t_106 >= 0);
}
if (t_105) {
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_unit_look_UnitPart));
((S_unit_look_UnitPart *)v3->p)[v3->len++] = v19;
}
}


return v3;
}
static inline S_unit_look_UnitPart f__socket(S_game_rows_Doc * v0, S_game_rows_At v1, S_unit_look_Talk * v2) {
S_view_fields_Block * v3;
S_unit_look_UnitPart v4;
S_game_rows_At v5;
S_vec3 v6;
tn_str * v7;
int32_t v8;
int32_t v9;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
v3 = t_1;
S_unit_look_UnitPart t_2 = f__part_unit_look(1);
v4 = t_2;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 109,111,100,101,108,0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_str * t_5 = f_word_view_fields(v3, ((tn_str *)&s_3), ((tn_str *)&s_4));
f__name_unit_look(v2, t_5);
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 110,111,100,101,0 } };
S_game_rows_At t_7 = f_part_view_fields(v3, ((tn_str *)&s_6));
v5 = t_7;
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 97,116,116,97,99,104,0 } };
int32_t t_9 = f__node_unit_look(v2, v0, v5, ((tn_str *)&s_8));
v4.f6 = t_9;
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v8 = 0; v8 < 1; v8++) { tn_release(m_10); tn_del_round(dr_11);
int32_t t_12;
uint8_t t_13 = f_is_text_view_fields(v0, v5);
uint8_t t_14 = (!t_13);
if (!t_14) {
tn_str * t_15 = f__text_unit_look(v0, v5);
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
t_14 = ((uint8_t)tn_streq(t_15, ((tn_str *)&s_16)));
}
uint8_t t_17 = t_14;
if (!t_17) {
int32_t t_18 = v4.f6;
t_17 = (t_18 >= 0);
}
uint8_t t_19 = t_17;
switch (t_19) {
case INT64_C(1):
{
t_12 = 1;
break;
}
default: {
t_12 = 0;
break;
}
}
v4.f11 = t_12;
}
tn_release(m_10); tn_del_round(dr_11);
}
 tn_del_out(dr_11);
static const struct { int32_t len; char d[7]; } s_20 = { 6, { 119,101,97,112,111,110,0 } };
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
tn_str * t_22 = f_word_view_fields(v3, ((tn_str *)&s_20), ((tn_str *)&s_21));
f__name_unit_look(v2, t_22);
char *m_23 = tn_mark();
int64_t dr_24 = tn_del_in();
{
for (v9 = 0; v9 < 1; v9++) { tn_release(m_23); tn_del_round(dr_24);
static const struct { int32_t len; char d[7]; } s_25 = { 6, { 114,111,116,97,116,101,0 } };
S_game_rows_At t_26 = f_part_view_fields(v3, ((tn_str *)&s_25));
S_vec3 t_27 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
S_vec3 t_28 = f__numbers_unit_look(v0, t_26, t_27);
v6 = t_28;
float t_29 = v6.f0;
float t_30 = v6.f1;
float t_31 = v6.f2;
S_vec3 t_32 = f_shader_new_vec3_float_float_float((t_29 * (0.017453292f)), (t_30 * (0.017453292f)), (t_31 * (0.017453292f)));
v4.f1 = t_32;
static const struct { int32_t len; char d[6]; } s_33 = { 5, { 115,99,97,108,101,0 } };
float t_34 = f_number_view_fields(v3, ((tn_str *)&s_33), (1.0f));
v4.f2 = t_34;
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_36 = f_part_view_fields(v3, ((tn_str *)&s_35));
S_vec3 t_37 = v4.f0;
S_vec3 t_38 = f__numbers_unit_look(v0, t_36, t_37);
v4.f0 = t_38;
}
tn_release(m_23); tn_del_round(dr_24);
}
 tn_del_out(dr_24);
static const struct { int32_t len; char d[5]; } s_39 = { 4, { 119,104,101,110,0 } };
S_game_rows_At t_40 = f_part_view_fields(v3, ((tn_str *)&s_39));
static const struct { int32_t len; char d[7]; } s_41 = { 6, { 97,116,116,97,99,104,0 } };
int32_t t_42 = f__when(v2, v0, t_40, ((tn_str *)&s_41));
v4.f9 = t_42;
static const struct { int32_t len; char d[6]; } s_43 = { 5, { 99,97,114,114,121,0 } };
uint8_t t_44 = f_has_view_fields(v3, ((tn_str *)&s_43));
if (t_44) {
static const struct { int32_t len; char d[6]; } s_45 = { 5, { 99,97,114,114,121,0 } };
static const struct { int32_t len; char d[1]; } s_46 = { 0, { 0 } };
tn_str * t_47 = f_word_view_fields(v3, ((tn_str *)&s_45), ((tn_str *)&s_46));
v7 = t_47;
v4.f10 = (-1);
static const struct { int32_t len; char d[4]; } s_48 = { 3, { 97,110,121,0 } };
uint8_t t_49 = ((uint8_t)!tn_streq(v7, ((tn_str *)&s_48)));
if (t_49) {
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
t_49 = ((uint8_t)!tn_streq(v7, ((tn_str *)&s_50)));
}
if (t_49) {
int32_t t_51 = f__find_unit_look(v2, 2, v7);
v4.f10 = t_51;
int32_t t_52 = v4.f10;
if ((t_52 < 0)) {
static const struct { int32_t len; char d[27]; } s_53 = { 26, { 97,116,116,97,99,104,58,32,117,110,107,110,111,119,110,32,114,101,115,111,117,114,99,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 39,0 } };
tn_str * t_55 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_53), v7, ((tn_str *)&s_54) }, 3);
f__warn_unit_look(v2, t_55);
}
}
}
return v4;
}
static void f__poses_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2, S_unit_look_Talk * v3) {
S_view_fields_Block * v4;
S_game_rows_Object * v5;
int32_t v6;
S_view_fields_Block * v7;
S_unit_look_UnitPart v8;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
v4 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 17028874863, t_2, v2->len);
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 109,97,115,107,0 } };
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 83,112,105,110,101,0 } };
tn_str * t_5 = f_word_view_fields(v4, ((tn_str *)&s_3), ((tn_str *)&s_4));
int32_t t_6 = f__find_unit_look(v3, 0, t_5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 17028874863, t_2, v2->len);
((S_unit_look_UnitPart *)v2->p)[t_2].f6 = t_6;
S_game_rows_Object * t_7 = f_object_of(v0, v1);
v5 = t_7;
tn_arr * t_8 = v5->f1;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
{
for (v6 = 0; v6 < t_10; v6++) {
tn_arr * t_11 = v5->f2;
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 17028874866, t_12, t_11->len);
S_game_rows_At t_13 = ((S_game_rows_At *)t_11->p)[t_12];
uint8_t t_14 = f_is_object_view_fields(v0, t_13);
if ((!t_14)) {
continue;
}
tn_arr * t_15 = v5->f2;
int64_t t_16 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 17028874867, t_16, t_15->len);
S_game_rows_At t_17 = ((S_game_rows_At *)t_15->p)[t_16];
S_view_fields_Block * t_18 = f_open_view_fields(v0, t_17);
v7 = t_18;
S_unit_look_UnitPart t_19 = f__part_unit_look(2);
v8 = t_19;
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 104,111,108,100,0 } };
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
tn_str * t_22 = f_word_view_fields(v7, ((tn_str *)&s_20), ((tn_str *)&s_21));
int32_t t_23 = f__find_unit_look(v3, 1, t_22);
v8.f6 = t_23;
static const struct { int32_t len; char d[4]; } s_24 = { 3, { 97,105,109,0 } };
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
tn_str * t_26 = f_word_view_fields(v7, ((tn_str *)&s_24), ((tn_str *)&s_25));
int32_t t_27 = f__find_unit_look(v3, 1, t_26);
v8.f7 = t_27;
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 97,116,116,97,99,107,0 } };
static const struct { int32_t len; char d[1]; } s_29 = { 0, { 0 } };
tn_str * t_30 = f_word_view_fields(v7, ((tn_str *)&s_28), ((tn_str *)&s_29));
int32_t t_31 = f__find_unit_look(v3, 1, t_30);
v8.f8 = t_31;
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, sizeof(S_unit_look_UnitPart));
((S_unit_look_UnitPart *)v2->p)[v2->len++] = v8;
tn_arr * t_32 = v5->f1;
int64_t t_33 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 17028874873, t_33, t_32->len);
int32_t t_34 = ((int32_t *)t_32->p)[t_33];
tn_str * t_35 = f_text_of_game_rows(v0, t_34);
f__name_unit_look(v3, t_35);
}

}

}
static tn_enum * f__effect_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, S_unit_look_Talk * v2) {
S_view_fields_Block * v3;
tn_str * v4;
S_unit_look_UnitPart v5;
int32_t v6;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
v3 = t_1;
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 101,102,102,101,99,116,0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
tn_str * t_4 = f_word_view_fields(v3, ((tn_str *)&s_2), ((tn_str *)&s_3));
v4 = t_4;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_5)))) {
static const struct { int32_t len; char d[21]; } s_6 = { 20, { 102,120,58,32,109,105,115,115,105,110,103,32,34,101,102,102,101,99,116,34,0 } };
f__warn_unit_look(v2, ((tn_str *)&s_6));
return ((tn_enum *)&tags[1]);
}
S_unit_look_UnitPart t_7 = f__part_unit_look(5);
v5 = t_7;
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 110,111,100,101,0 } };
S_game_rows_At t_9 = f_part_view_fields(v3, ((tn_str *)&s_8));
static const struct { int32_t len; char d[3]; } s_10 = { 2, { 102,120,0 } };
int32_t t_11 = f__node_unit_look(v2, v0, t_9, ((tn_str *)&s_10));
v5.f6 = t_11;
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
{
for (v6 = 0; v6 < 1; v6++) { tn_release(m_12); tn_del_round(dr_13);
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_15 = f_part_view_fields(v3, ((tn_str *)&s_14));
S_vec3 t_16 = v5.f0;
S_vec3 t_17 = f__numbers_unit_look(v0, t_15, t_16);
v5.f0 = t_17;
}
tn_release(m_12); tn_del_round(dr_13);
}
 tn_del_out(dr_13);
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 119,104,101,110,0 } };
S_game_rows_At t_19 = f_part_view_fields(v3, ((tn_str *)&s_18));
static const struct { int32_t len; char d[3]; } s_20 = { 2, { 102,120,0 } };
int32_t t_21 = f__when(v2, v0, t_19, ((tn_str *)&s_20));
v5.f9 = t_21;
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 104,112,66,101,108,111,119,0 } };
float t_23 = f_number_view_fields(v3, ((tn_str *)&s_22), (2.0f));
v5.f3 = t_23;
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
float t_25 = f_number_view_fields(v3, ((tn_str *)&s_24), (1.0f));
v5.f4 = t_25;
f__name_unit_look(v2, v4);
tn_enum * t_26 = tn_alloc(sizeof(V_8e8ce737));
t_26->tag = 0;
((V_8e8ce737 *)t_26)->f0 = v5;
return t_26;
}
static inline int32_t f__byte_unit_look(float v0) {
float t_1 = f_within_view_fields(v0, (0.0f), (1.0f));
int32_t t_2 = tn_f2i32(((t_1 * (255.0f)) + (0.5f)));
return t_2;
}
static tn_str * f_shadow_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2) {
S_view_fields_Block * v3;
tn_str * v4;
tn_arr * v5;
tn_arr * v6;
tn_arr * v7;
float v8;
float v9;
S_game_rows_At v10;
int32_t v11;
tn_arr * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
v3 = t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 105,109,97,103,101,0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
tn_str * t_4 = f_word_view_fields(v3, ((tn_str *)&s_2), ((tn_str *)&s_3));
v4 = t_4;
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 115,105,122,101,0 } };
S_game_rows_At t_6 = f_part_view_fields(v3, ((tn_str *)&s_5));
tn_arr * t_7 = f__items_unit_look(v0, t_6);
v5 = t_7;
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_9 = f_part_view_fields(v3, ((tn_str *)&s_8));
tn_arr * t_10 = f__items_unit_look(v0, t_9);
v6 = t_10;
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 102,108,105,112,0 } };
S_game_rows_At t_12 = f_part_view_fields(v3, ((tn_str *)&s_11));
tn_arr * t_13 = f__items_unit_look(v0, t_12);
v7 = t_13;
float t_14 = f__nth_unit_look(v0, v5, 0, (1.0f));
v8 = t_14;
float t_15 = f__nth_unit_look(v0, v5, 1, v8);
v9 = t_15;
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_17 = f_part_view_fields(v3, ((tn_str *)&s_16));
v10 = t_17;
v11 = 140;
int32_t t_18 = f_size_of_game_rows(v0, v10);
if ((t_18 >= 3)) {
tn_arr * t_19 = f__items_unit_look(v0, v10);
v12 = t_19;
float t_20 = f__nth_unit_look(v0, v12, 0, (0.0f));
int32_t t_21 = f__byte_unit_look(t_20);
float t_22 = f__nth_unit_look(v0, v12, 1, (0.0f));
int32_t t_23 = f__byte_unit_look(t_22);
float t_24 = f__nth_unit_look(v0, v12, 2, (0.0f));
int32_t t_25 = f__byte_unit_look(t_24);
int32_t t_26 = (((int32_t)((uint32_t)t_21 << (24 & 31))) | ((int32_t)((uint32_t)t_23 << (16 & 31)))) | ((int32_t)((uint32_t)t_25 << (8 & 31)));
float t_27 = f__nth_unit_look(v0, v12, 3, (1.0f));
int32_t t_28 = f__byte_unit_look(t_27);
v11 = (t_26 | t_28);
}
int64_t t_29 = (int64_t)0;
float t_30 = f__nth_unit_look(v0, v6, 0, (0.0f));
float t_31 = f__nth_unit_look(v0, v6, 1, (0.0f));
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 108,105,102,116,0 } };
float t_33 = f_number_view_fields(v3, ((tn_str *)&s_32), (0.05f));
int32_t t_34;
int32_t t_35 = v7->len;
uint8_t t_36 = (t_35 > 0);
if (t_36) {
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v7->len, 0)) tn_panic(1, 17028874921, t_37, v7->len);
S_game_rows_At t_38 = ((S_game_rows_At *)v7->p)[t_37];
uint8_t t_39 = f_is_true_view_fields(v0, t_38);
t_36 = t_39;
}
uint8_t t_40 = t_36;
switch (t_40) {
case INT64_C(1):
{
t_34 = 1;
break;
}
default: {
t_34 = 0;
break;
}
}
int32_t t_41;
int32_t t_42 = v7->len;
uint8_t t_43 = (t_42 > 1);
if (t_43) {
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v7->len, 0)) tn_panic(1, 17028874921, t_44, v7->len);
S_game_rows_At t_45 = ((S_game_rows_At *)v7->p)[t_44];
uint8_t t_46 = f_is_true_view_fields(v0, t_45);
t_43 = t_46;
}
uint8_t t_47 = t_43;
switch (t_47) {
case INT64_C(1):
{
t_41 = 1;
break;
}
default: {
t_41 = 0;
break;
}
}
S_unit_look_UnitShadow t_48 = (S_unit_look_UnitShadow){ .f0 = v8, .f1 = v9, .f2 = t_30, .f3 = t_31, .f4 = t_33, .f5 = v11, .f6 = t_34, .f7 = t_41 };
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 17028874919, t_29, v2->len);
((S_unit_look_UnitShadow *)v2->p)[t_29] = t_48;
tn_str * t_49;
uint8_t t_50 = ((uint8_t)tn_lt_f32((0.0f), v8));
if (t_50) {
t_50 = ((uint8_t)tn_lt_f32((0.0f), v9));
}
uint8_t t_51 = t_50;
if (t_51) {
uint8_t t_52 = f__finite_unit_look(v8);
t_51 = t_52;
}
uint8_t t_53 = t_51;
if (t_53) {
uint8_t t_54 = f__finite_unit_look(v9);
t_53 = t_54;
}
uint8_t t_55 = t_53;
switch (t_55) {
case INT64_C(1):
{
t_49 = v4;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_56 = { 0, { 0 } };
t_49 = ((tn_str *)&s_56);
break;
}
}
return t_49;
}
static inline uint8_t f__finite_unit_look(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline float f__nth_unit_look(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, float v3) {
float t_1;
int32_t t_2 = v1->len;
uint8_t t_3 = (v2 < t_2);
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 17028874928, t_4, v1->len);
S_game_rows_At t_5 = ((S_game_rows_At *)v1->p)[t_4];
float t_6 = f_number_at_view_fields(v0, t_5, v3);
t_1 = t_6;
break;
}
default: {
t_1 = v3;
break;
}
}
return t_1;
}
static inline float f__squared_unit_look(float v0) {
return (v0 * v0);
}
static tn_str * f_read_unit_look(S_game_rows_Doc * v0, uint8_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_unit_look_Talk * v6) {
S_view_fields_Block * v7;
S_vec3 v8;
uint8_t v9;
S_unit_look_UnitLook v10;
float v11;
S_game_rows_At v12;
S_game_rows_At v13;
tn_str * v14;
S_game_rows_At v15;
S_view_fields_Block * v16;
tn_arr * v17;
S_game_rows_At v18;
S_view_fields_Block * t_1 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
v7 = t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_3 = f_part_view_fields(v7, ((tn_str *)&s_2));
S_vec3 t_4 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_vec3 t_5 = f__numbers_unit_look(v0, t_3, t_4);
v8 = t_5;
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 100,105,115,115,111,108,118,101,0 } };
uint8_t t_7 = f_flag_view_fields(v7, ((tn_str *)&s_6), 0);
v9 = t_7;
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 115,99,97,108,101,0 } };
float t_9 = f_number_view_fields(v7, ((tn_str *)&s_8), (1.0f));
float t_10 = v8.f0;
float t_11 = f__squared_unit_look(t_10);
float t_12 = v8.f1;
float t_13 = f__squared_unit_look(t_12);
float t_14 = v8.f2;
float t_15 = f__squared_unit_look(t_14);
S_vec3 t_16 = f_shader_new_vec3_float_float_float(t_11, t_13, t_15);
static const struct { int32_t len; char d[7]; } s_17 = { 6, { 99,111,114,112,115,101,0 } };
float t_18;
uint8_t t_19 = v1;
switch (t_19) {
case INT64_C(1):
{
t_18 = (3.0f);
break;
}
default: {
t_18 = (2.5f);
break;
}
}
float t_20 = f_number_view_fields(v7, ((tn_str *)&s_17), t_18);
static const struct { int32_t len; char d[11]; } s_21 = { 10, { 99,111,114,112,115,101,70,97,100,101,0 } };
float t_22 = f_number_view_fields(v7, ((tn_str *)&s_21), (0.6f));
float t_23 = tn_max_f32((0.0f), t_22);
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 116,117,114,110,83,112,101,101,100,0 } };
float t_25;
uint8_t t_26 = v1;
switch (t_26) {
case INT64_C(1):
{
t_25 = (0.0f);
break;
}
default: {
t_25 = (10.0f);
break;
}
}
float t_27 = f_number_view_fields(v7, ((tn_str *)&s_24), t_25);
static const struct { int32_t len; char d[10]; } s_28 = { 9, { 102,108,121,72,101,105,103,104,116,0 } };
float t_29 = f_number_view_fields(v7, ((tn_str *)&s_28), (2.4f));
int32_t t_30;
static const struct { int32_t len; char d[7]; } s_31 = { 6, { 116,114,97,99,101,114,0 } };
uint8_t t_32 = f_flag_view_fields(v7, ((tn_str *)&s_31), 0);
uint8_t t_33 = t_32;
switch (t_33) {
case INT64_C(1):
{
t_30 = 1;
break;
}
default: {
t_30 = 0;
break;
}
}
int32_t t_34;
static const struct { int32_t len; char d[14]; } s_35 = { 13, { 100,105,115,115,111,108,118,101,83,112,97,119,110,0 } };
uint8_t t_36 = f_flag_view_fields(v7, ((tn_str *)&s_35), v9);
uint8_t t_37 = t_36;
switch (t_37) {
case INT64_C(1):
{
t_34 = 1;
break;
}
default: {
t_34 = 0;
break;
}
}
int32_t t_38;
static const struct { int32_t len; char d[14]; } s_39 = { 13, { 100,105,115,115,111,108,118,101,68,101,97,116,104,0 } };
uint8_t t_40 = f_flag_view_fields(v7, ((tn_str *)&s_39), v9);
uint8_t t_41 = t_40;
switch (t_41) {
case INT64_C(1):
{
t_38 = 1;
break;
}
default: {
t_38 = 0;
break;
}
}
int32_t t_42;
static const struct { int32_t len; char d[12]; } s_43 = { 11, { 116,114,97,110,115,112,97,114,101,110,116,0 } };
uint8_t t_44 = f_flag_view_fields(v7, ((tn_str *)&s_43), 0);
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
t_42 = 1;
break;
}
default: {
t_42 = 0;
break;
}
}
S_unit_look_UnitLook t_46 = (S_unit_look_UnitLook){ .f0 = t_9, .f1 = t_16, .f2 = t_20, .f3 = t_23, .f4 = t_27, .f5 = (-1.0f), .f6 = (1.0f), .f7 = t_29, .f8 = (0.3f), .f9 = (0.3f), .f10 = 0, .f11 = (-1), .f12 = t_30, .f13 = 0, .f14 = t_34, .f15 = t_38, .f16 = t_42, .f17 = 0 };
v10 = t_46;
static const struct { int32_t len; char d[13]; } s_47 = { 12, { 105,109,112,97,99,116,72,101,105,103,104,116,0 } };
uint8_t t_48 = f_has_view_fields(v7, ((tn_str *)&s_47));
if (t_48) {
static const struct { int32_t len; char d[13]; } s_49 = { 12, { 105,109,112,97,99,116,72,101,105,103,104,116,0 } };
float t_50 = f_number_view_fields(v7, ((tn_str *)&s_49), (-1.0f));
v11 = t_50;
uint8_t t_51 = (v11 >= (0.0f));
if (t_51) {
uint8_t t_52 = f__finite_unit_look(v11);
t_51 = t_52;
}
if (t_51) {
v10.f5 = v11;
} else {
v10.f17 = 1;
static const struct { int32_t len; char d[51]; } s_53 = { 50, { 105,109,112,97,99,116,72,101,105,103,104,116,32,109,117,115,116,32,98,101,32,97,32,102,105,110,105,116,101,32,110,111,110,110,101,103,97,116,105,118,101,32,100,105,115,116,97,110,99,101,0 } };
f__warn_unit_look(v6, ((tn_str *)&s_53));
}
}
static const struct { int32_t len; char d[16]; } s_54 = { 15, { 112,114,111,106,101,99,116,105,108,101,83,99,97,108,101,0 } };
S_game_rows_At t_55 = f_part_view_fields(v7, ((tn_str *)&s_54));
v12 = t_55;
uint8_t t_56 = f_is_number_view_fields(v0, v12);
if (t_56) {
float t_57 = f_number_at_view_fields(v0, v12, (1.0f));
float t_58 = tn_max_f32((0.0f), t_57);
v10.f6 = t_58;
} else {
uint8_t t_59 = f_is_object_view_fields(v0, v12);
if (t_59) {
static const struct { int32_t len; char d[8]; } s_60 = { 7, { 100,101,102,97,117,108,116,0 } };
S_game_rows_At t_61 = f_value_of_game_rows(v0, v12, ((tn_str *)&s_60));
float t_62 = f_number_at_view_fields(v0, t_61, (1.0f));
float t_63 = tn_max_f32((0.0f), t_62);
v10.f6 = t_63;
v10.f13 = 1;
float t_64 = v10.f6;
f__sizes_unit_look(v0, v12, v2, t_64, v5, v6);
}
}
static const struct { int32_t len; char d[13]; } s_65 = { 12, { 99,111,110,115,116,114,117,99,116,105,111,110,0 } };
S_game_rows_At t_66 = f_part_view_fields(v7, ((tn_str *)&s_65));
v13 = t_66;
uint8_t t_67 = f_is_text_view_fields(v0, v13);
if (t_67) {
tn_str * t_68 = f__text_unit_look(v0, v13);
v14 = t_68;
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 103,114,111,119,0 } };
static const struct { int32_t len; char d[9]; } s_70 = { 8, { 100,105,115,115,111,108,118,101,0 } };
static const struct { int32_t len; char d[7]; } s_71 = { 6, { 115,116,97,103,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_72 = tn_arr_new(3, 8, 17028874974);
#else
tn_arr * t_72 = tn_arr_new(3, 4, 17028874974);
#endif
((tn_str * *)t_72->p)[0] = ((tn_str *)&s_69);
((tn_str * *)t_72->p)[1] = ((tn_str *)&s_70);
((tn_str * *)t_72->p)[2] = ((tn_str *)&s_71);
int32_t t_73 = (int32_t)tn_index_str(t_72, (int64_t)v14);
int32_t t_74 = t_73 > 0 ? t_73 : 0;
v10.f11 = t_74;
static const struct { int32_t len; char d[5]; } s_75 = { 4, { 103,114,111,119,0 } };
uint8_t t_76 = ((uint8_t)!tn_streq(v14, ((tn_str *)&s_75)));
if (t_76) {
int32_t t_77 = v10.f11;
t_76 = (t_77 == 0);
}
if (t_76) {
static const struct { int32_t len; char d[46]; } s_78 = { 45, { 99,111,110,115,116,114,117,99,116,105,111,110,32,109,117,115,116,32,98,101,32,103,114,111,119,44,32,100,105,115,115,111,108,118,101,32,111,114,32,115,116,97,103,101,115,0 } };
f__warn_unit_look(v6, ((tn_str *)&s_78));
}
}
static const struct { int32_t len; char d[9]; } s_79 = { 8, { 104,105,116,70,108,97,115,104,0 } };
S_game_rows_At t_80 = f_part_view_fields(v7, ((tn_str *)&s_79));
v15 = t_80;
int32_t t_81 = f_kind_of_game_rows(v0, v15);
if ((t_81 == 1)) {
uint8_t t_82 = f_is_true_view_fields(v0, v15);
if ((!t_82)) {
v10.f8 = (0.0f);
}
} else {
uint8_t t_83 = f_is_object_view_fields(v0, v15);
if (t_83) {
S_view_fields_Block * t_84 = f_open_view_fields(v0, v15);
v16 = t_84;
static const struct { int32_t len; char d[9]; } s_85 = { 8, { 115,116,114,101,110,103,116,104,0 } };
float t_86 = f_number_view_fields(v16, ((tn_str *)&s_85), (0.3f));
float t_87 = tn_max_f32((0.0f), t_86);
v10.f8 = t_87;
static const struct { int32_t len; char d[9]; } s_88 = { 8, { 100,117,114,97,116,105,111,110,0 } };
float t_89 = f_number_view_fields(v16, ((tn_str *)&s_88), (0.3f));
float t_90 = tn_max_f32((0.0f), t_89);
v10.f9 = t_90;
static const struct { int32_t len; char d[6]; } s_91 = { 5, { 99,111,108,111,114,0 } };
uint8_t t_92 = f_has_view_fields(v16, ((tn_str *)&s_91));
if (t_92) {
static const struct { int32_t len; char d[6]; } s_93 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_94 = f_part_view_fields(v16, ((tn_str *)&s_93));
tn_arr * t_95 = f__items_unit_look(v0, t_94);
v17 = t_95;
int32_t t_96 = v17->len;
uint8_t t_97 = (t_96 == 3);
if (t_97) {
int64_t t_98 = (int64_t)0;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v17->len, 0)) tn_panic(1, 17028874986, t_98, v17->len);
S_game_rows_At t_99 = ((S_game_rows_At *)v17->p)[t_98];
uint8_t t_100 = f_is_number_view_fields(v0, t_99);
t_97 = t_100;
}
uint8_t t_101 = t_97;
if (t_101) {
int64_t t_102 = (int64_t)1;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v17->len, 0)) tn_panic(1, 17028874986, t_102, v17->len);
S_game_rows_At t_103 = ((S_game_rows_At *)v17->p)[t_102];
uint8_t t_104 = f_is_number_view_fields(v0, t_103);
t_101 = t_104;
}
uint8_t t_105 = t_101;
if (t_105) {
int64_t t_106 = (int64_t)2;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v17->len, 0)) tn_panic(1, 17028874986, t_106, v17->len);
S_game_rows_At t_107 = ((S_game_rows_At *)v17->p)[t_106];
uint8_t t_108 = f_is_number_view_fields(v0, t_107);
t_105 = t_108;
}
if (t_105) {
float t_109 = f__nth_unit_look(v0, v17, 0, (1.0f));
int32_t t_110 = f__byte_unit_look(t_109);
float t_111 = f__nth_unit_look(v0, v17, 1, (1.0f));
int32_t t_112 = f__byte_unit_look(t_111);
float t_113 = f__nth_unit_look(v0, v17, 2, (1.0f));
int32_t t_114 = f__byte_unit_look(t_113);
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(((((int32_t)((uint32_t)t_110 << (16 & 31))) | ((int32_t)((uint32_t)t_112 << (8 & 31)))) | t_114), 1, &t_115), 0)) tn_panic(217, 17028874987, 0, 0);
v10.f10 = t_115;
} else {
static const struct { int32_t len; char d[40]; } s_116 = { 39, { 104,105,116,70,108,97,115,104,46,99,111,108,111,114,32,101,120,112,101,99,116,115,32,116,104,114,101,101,32,82,71,66,32,118,97,108,117,101,115,0 } };
f__warn_unit_look(v6, ((tn_str *)&s_116));
}
}
} else {
int32_t t_117 = f_kind_of_game_rows(v0, v15);
if ((t_117 != 0)) {
static const struct { int32_t len; char d[40]; } s_118 = { 39, { 104,105,116,70,108,97,115,104,32,101,120,112,101,99,116,115,32,97,32,98,111,111,108,101,97,110,32,111,114,32,97,110,32,111,98,106,101,99,116,0 } };
f__warn_unit_look(v6, ((tn_str *)&s_118));
}
}
}
int64_t t_119 = (int64_t)0;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v3->len, 0)) tn_panic(1, 17028874991, t_119, v3->len);
((S_unit_look_UnitLook *)v3->p)[t_119] = v10;
static const struct { int32_t len; char d[13]; } s_120 = { 12, { 103,114,111,117,110,100,83,104,97,100,111,119,0 } };
S_game_rows_At t_121 = f_part_view_fields(v7, ((tn_str *)&s_120));
v18 = t_121;
tn_str * t_122;
int32_t t_123 = v18.f0;
uint8_t t_124 = (t_123 < 0);
switch (t_124) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_125 = { 0, { 0 } };
t_122 = ((tn_str *)&s_125);
break;
}
default: {
tn_str * t_126 = f_shadow_unit_look(v0, v18, v4);
t_122 = t_126;
break;
}
}
return t_122;
}
static void f__sizes_unit_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2, float v3, tn_arr * v4, S_unit_look_Talk * v5) {
int32_t v6;
S_game_rows_Object * v7;
int32_t v8;
tn_str * v9;
uint8_t v10;
int32_t v11;
int32_t t_1 = v2->len;
int32_t t_2 = t_1;
int64_t l_3 = v4->len; void *d_3 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) {
int64_t t_4 = (int64_t)v6;
((float *)d_3)[t_4] = v3;
}
} else {
for (v6 = 0; v6 < t_2; v6++) {
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 17028874997, t_5, l_3);
((float *)d_3)[t_5] = v3;
}

}

S_game_rows_Object * t_6 = f_object_of(v0, v1);
v7 = t_6;
tn_arr * t_7 = v7->f1;
int32_t t_8 = t_7->len;
int32_t t_9 = t_8;
{
for (v8 = 0; v8 < t_9; v8++) {
tn_arr * t_10 = v7->f1;
int64_t t_11 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 17028875000, t_11, t_10->len);
int32_t t_12 = ((int32_t *)t_10->p)[t_11];
tn_str * t_13 = f_text_of_game_rows(v0, t_12);
v9 = t_13;
static const struct { int32_t len; char d[8]; } s_14 = { 7, { 100,101,102,97,117,108,116,0 } };
if (((uint8_t)tn_streq(v9, ((tn_str *)&s_14)))) {
continue;
}
v10 = 0;
int32_t t_15 = v2->len;
int32_t t_16 = t_15;
int64_t l_17 = v2->len; void *d_17 = (void *)v2->p;
int64_t l_18 = v4->len; void *d_18 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_16, l_17) && tn_fits(INT64_C(0), 0, t_16, l_18), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_16; v11++) {
tn_str * t_19 = ((tn_str * *)d_17)[(int64_t)v11];
if (((uint8_t)!tn_streq(t_19, v9))) {
continue;
}
int64_t t_20 = (int64_t)v11;
tn_arr * t_21 = v7->f2;
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 17028875005, t_22, t_21->len);
S_game_rows_At t_23 = ((S_game_rows_At *)t_21->p)[t_22];
float t_24 = f_number_at_view_fields(v0, t_23, (1.0f));
float t_25 = tn_max_f32((0.0f), t_24);
((float *)d_18)[t_20] = t_25;
v10 = 1;
}
} else {
for (v11 = 0; v11 < t_16; v11++) {
int64_t t_26 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_17, 0)) tn_panic(1, 17028875004, t_26, l_17);
tn_str * t_27 = ((tn_str * *)d_17)[t_26];
if (((uint8_t)!tn_streq(t_27, v9))) {
continue;
}
int64_t t_28 = (int64_t)v11;
tn_arr * t_29 = v7->f2;
int64_t t_30 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 17028875005, t_30, t_29->len);
S_game_rows_At t_31 = ((S_game_rows_At *)t_29->p)[t_30];
float t_32 = f_number_at_view_fields(v0, t_31, (1.0f));
float t_33 = tn_max_f32((0.0f), t_32);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_18, 0)) tn_panic(1, 17028875005, t_28, l_18);
((float *)d_18)[t_28] = t_33;
v10 = 1;
}

}

if ((!v10)) {
static const struct { int32_t len; char d[42]; } s_34 = { 41, { 112,114,111,106,101,99,116,105,108,101,83,99,97,108,101,58,32,116,104,101,32,116,121,112,101,32,104,97,115,32,110,111,32,119,101,97,112,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 39,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v9, ((tn_str *)&s_35) }, 3);
f__warn_unit_look(v5, t_36);
}
}

}

}
static tn_arr * f_first_models_unit_look(S_game_rows_Doc * v0, int32_t v1) {
tn_arr * v2;
tn_arr * v3;
tn_arr * v4;
int32_t v5;
tn_str * v6;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5181, 17028875014);
v2 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 17028875015);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 17028875015);
#endif
v3 = t_2;
tn_arr * t_3 = f__items_unit_look(v0, ((S_game_rows_At){ .f0 = 0 }));
v4 = t_3;
int32_t t_4 = v4->len;
int32_t t_5 = t_4;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v5 = 0; v5 < t_5; v5++) { tn_release(m_6); tn_del_round(dr_7);
if ((v1 > 0)) {
tn_str * t_8;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v4->len, 0)) tn_panic(1, 17028875019, t_9, v4->len);
S_game_rows_At t_10 = ((S_game_rows_At *)v4->p)[t_9];
uint8_t t_11 = f_is_text_view_fields(v0, t_10);
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 17028875019, t_13, v4->len);
S_game_rows_At t_14 = ((S_game_rows_At *)v4->p)[t_13];
tn_str * t_15 = f__text_unit_look(v0, t_14);
t_8 = t_15;
break;
}
default: {
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 17028875019, t_16, v4->len);
S_game_rows_At t_17 = ((S_game_rows_At *)v4->p)[t_16];
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 102,105,108,101,0 } };
S_game_rows_At t_19 = f_value_of_game_rows(v0, t_17, ((tn_str *)&s_18));
tn_str * t_20 = f__text_unit_look(v0, t_19);
t_8 = t_20;
break;
}
}
v6 = t_8;
int32_t t_21 = v3->len;
uint8_t t_22 = (t_21 >= v1);
if (!t_22) {
uint8_t t_23 = tn_index_str(v3, (int64_t)v6) >= 0;
t_22 = t_23;
}
if (t_22) {
continue;
}
tn_str * t_24 = tn_keep_str(v6, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_24;
}
tn_del_alive(v2, 0, 17028875023);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((int32_t *)v2->p)[v2->len++] = v5;
}
tn_release(m_6); tn_del_round(dr_7);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
return v2;
}
static inline float f_atan2f_unit_motion(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f__wrap_unit_motion(float v0) {
float v1;
v1 = v0;
for (;;) {
if (!(v1 > (3.1415927f))) break;
v1 = (v1 - ((2.0f) * (3.1415927f)));
}


for (;;) {
if (!((uint8_t)tn_lt_f32(v1, (- (3.1415927f))))) break;
v1 = (v1 + ((2.0f) * (3.1415927f)));
}


return v1;
}
static inline float f__yaw_unit_motion(S_vec3 v0) {
float t_1 = v0.f2;
float t_2 = v0.f0;
float t_3 = f_atan2f_unit_motion((- t_1), t_2);
return t_3;
}
static inline uint8_t f__fresh_unit_motion(float v0, float v1) {
return (v0 <= (v1 + (0.0001f)));
}
static inline float f__between_unit_motion(float v0, float v1, float v2) {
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
static inline S_unit_motion_UnitMotion f_go_unit_motion(S_unit_motion_UnitMotion v0, S_unit_motion_UnitNow v1) {
S_unit_motion_UnitMotion v2;
float v3;
float v4;
float v5;
float v6;
float v7;
float v8;
uint8_t v9;
float v10;
float v11;
float v12;
v2 = v0;
float t_1 = v1.f2;
v3 = t_1;
float t_2 = v1.f0.f0;
float t_3 = v2.f0.f0;
v4 = (t_2 - t_3);
float t_4 = v1.f0.f2;
float t_5 = v2.f0.f2;
v5 = (t_4 - t_5);
float t_6 = sqrtf((((v4 * v4) + (0.0f)) + (v5 * v5)));
v6 = t_6;
if ((v6 > (4.0f))) {
v6 = (0.0f);
}
S_vec3 t_7 = v1.f0;
v2.f0 = t_7;
float t_8 = v2.f4;
v2.f4 = (t_8 + v6);
float t_9 = tn_min_f32((1.0f), (v3 * (8.0f)));
v7 = t_9;
if (((uint8_t)tn_lt_f32((0.0f), v3))) {
v8 = (v6 / v3);
float t_10 = v2.f3;
v2.f6 = ((v8 - t_10) / v3);
float t_11 = v2.f3;
float t_12 = v2.f3;
float t_13 = tn_min_f32((1.0f), (v3 * (12.0f)));
v2.f3 = (t_11 + ((v8 - t_12) * t_13));
}
uint8_t t_14 = v2.f20;
if ((!t_14)) {
int32_t t_15 = v1.f6;
uint8_t t_16 = ((t_15 & 1024) == 0);
if (t_16) {
float t_17 = v2.f7;
t_16 = (t_17 < (1.5f));
}
uint8_t t_18 = t_16;
if (t_18) {
float t_19 = v2.f1.f0;
float t_20 = v2.f1.f0;
float t_21 = v2.f1.f2;
float t_22 = v2.f1.f2;
t_18 = (((t_19 * t_20) + (t_21 * t_22)) > (1e-6f));
}
v9 = t_18;
S_vec3 t_23;
uint8_t t_24 = v9;
switch (t_24) {
case INT64_C(1):
{
S_vec3 t_25 = v2.f1;
t_23 = t_25;
break;
}
default: {
S_vec3 t_26 = v1.f1;
t_23 = t_26;
break;
}
}
float t_27 = f__yaw_unit_motion(t_23);
float t_28 = v2.f2;
float t_29 = f__wrap_unit_motion((t_27 - t_28));
v10 = t_29;
float t_30;
uint8_t t_31 = v9;
if (t_31) {
float t_32 = v2.f7;
uint8_t t_33 = f__fresh_unit_motion(t_32, v3);
t_31 = t_33;
}
uint8_t t_34 = t_31;
if (!t_34) {
float t_35 = v1.f3;
t_34 = (!((uint8_t)tn_lt_f32((0.0f), t_35)));
}
uint8_t t_36 = t_34;
switch (t_36) {
case INT64_C(1):
{
t_30 = (1000000000.0f);
break;
}
default: {
float t_37 = v1.f3;
t_30 = (t_37 * v3);
break;
}
}
v11 = t_30;
float t_38 = f__between_unit_motion(v10, (- v11), v11);
v12 = t_38;
float t_39 = v2.f2;
float t_40 = f__wrap_unit_motion((t_39 + v12));
v2.f2 = t_40;
float t_41 = v2.f5;
float t_42;
uint8_t t_43 = ((uint8_t)tn_lt_f32((0.0f), v3));
switch (t_43) {
case INT64_C(1):
{
t_42 = (v12 / v3);
break;
}
default: {
t_42 = (0.0f);
break;
}
}
float t_44 = v2.f5;
v2.f5 = (t_41 + ((t_42 - t_44) * v7));
}
float t_45 = v2.f7;
v2.f7 = (t_45 + v3);
float t_46 = v2.f8;
v2.f8 = (t_46 + v3);
float t_47 = v2.f9;
v2.f9 = (t_47 + v3);
float t_48;
uint8_t t_49 = v2.f20;
uint8_t t_50 = t_49;
switch (t_50) {
case INT64_C(1):
{
float t_51 = v2.f12;
t_48 = t_51;
break;
}
default: {
float t_52 = v2.f10;
t_48 = (t_52 + v3);
break;
}
}
v2.f10 = t_48;
float t_53 = v2.f11;
v2.f11 = (t_53 + v3);
float t_54 = v1.f4;
if ((t_54 >= (0.0f))) {
float t_55 = v1.f4;
v2.f3 = t_55;
}
return v2;
}
static inline uint8_t f_moves_unit_motion(S_unit_motion_UnitMotion v0, S_unit_motion_UnitNow v1) {
uint8_t t_1 = v0.f20;
uint8_t t_2 = (!t_1);
if (t_2) {
uint8_t t_3;
float t_4 = v1.f4;
uint8_t t_5 = (t_4 >= (0.0f));
switch (t_5) {
case INT64_C(1):
{
float t_6 = v0.f3;
t_3 = (t_6 > (0.015f));
break;
}
default: {
int32_t t_7 = v1.f6;
uint8_t t_8 = ((t_7 & 2) != 0);
if (!t_8) {
float t_9 = v0.f3;
t_8 = (t_9 > (0.15f));
}
t_3 = t_8;
break;
}
}
t_2 = t_3;
}
return t_2;
}
static inline int32_t f_state_of_unit_motion(S_unit_motion_UnitMotion v0, int32_t v1, uint8_t v2) {
int32_t v3;
v3 = (v1 & ((((4 | 32) | 64) | 128) | 512));
uint8_t t_1 = v0.f20;
if (t_1) {
v3 = (v3 | 256);
}
if (v2) {
v3 = (v3 | 2);
} else {
v3 = (v3 | (v1 & (8 | 16)));
}
float t_2 = v0.f7;
if ((t_2 < (1.5f))) {
v3 = (v3 | 4);
}
int32_t t_3;
uint8_t t_4 = ((v3 & ((((((256 | 2) | 4) | 8) | 16) | 64) | 128)) == 0);
switch (t_4) {
case INT64_C(1):
{
t_3 = (v3 | 1);
break;
}
default: {
t_3 = v3;
break;
}
}
return t_3;
}
static inline int32_t f__pick_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2) {
S_unit_look_UnitClips v3;
uint64_t v4;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651580, t_2, t_1->len);
S_unit_look_UnitClips t_3 = ((S_unit_look_UnitClips *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f6;
if ((t_4 == 1)) {
tn_arr * t_5 = v0->f1;
int32_t t_6 = v3.f9;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17045651581, t_7, t_5->len);
float t_8 = ((float *)t_5->p)[t_7];
int32_t t_9 = tn_f2i32(t_8);
return t_9;
}
int64_t t_10 = tn_f2i((v2 * (7.0f)));
v4 = ((((uint64_t)t_10) + ((uint64_t)((int64_t)v1))) + UINT64_C(11400714819323198485));
v4 = ((v4 ^ (v4 >> (30 & 63))) * UINT64_C(13787848793156543929));
v4 = ((v4 ^ (v4 >> (27 & 63))) * UINT64_C(10723151780598845931));
tn_arr * t_11 = v0->f1;
int32_t t_12 = v3.f9;
int32_t t_13 = v3.f6;
uint64_t t_14 = (v4 ^ (v4 >> (31 & 63)));
uint64_t t_15 = ((uint64_t)((int64_t)t_13));
if (__builtin_expect(t_15 == 0, 0)) tn_panic(2, 17045651585, 0, 0);
uint64_t t_16 = (t_14 % t_15);
if (__builtin_expect(t_16 > INT32_MAX, 0)) tn_panic(117, 17045651585, t_16, 4);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_12, ((int32_t)t_16), &t_17), 0)) tn_panic(217, 17045651585, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_11->len, 0)) tn_panic(1, 17045651585, t_18, t_11->len);
float t_19 = ((float *)t_11->p)[t_18];
int32_t t_20 = tn_f2i32(t_19);
return t_20;
}
static inline void f__mask_unit_motion(S_unit_motion_Player * v0, int32_t v1, int32_t v2) {
if ((v1 == 0)) {
tn_arr * t_1 = v0->f4;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651589, t_2, t_1->len);
((S_unit_motion_UnitStep *)t_1->p)[t_2].f1 = v2;
} else {
if ((v1 == 1)) {
tn_arr * t_3 = v0->f4;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 17045651589, t_4, t_3->len);
((S_unit_motion_UnitStep *)t_3->p)[t_4].f2 = v2;
} else {
tn_arr * t_5 = v0->f4;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17045651589, t_6, t_5->len);
((S_unit_motion_UnitStep *)t_5->p)[t_6].f3 = v2;
}
}
}
static void f__play_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2, uint8_t v3) {
S_unit_look_UnitClips v4;
S_pose_play_PlayWish v5;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651593, t_2, t_1->len);
S_unit_look_UnitClips t_3 = ((S_unit_look_UnitClips *)t_1->p)[t_2];
v4 = t_3;
int32_t t_4 = f__pick_unit_motion(v0, v1, v2);
float t_5 = v4.f0;
float t_6 = v4.f2;
int32_t t_7 = v4.f5;
v5 = ((S_pose_play_PlayWish){ .f0 = t_4, .f1 = t_5, .f2 = t_6, .f3 = (0.0f), .f4 = (t_7 != 0), .f5 = v3 });
tn_arr * t_8 = v0->f2;
int32_t t_9 = v4.f3;
int64_t t_10 = (int64_t)t_9;
tn_arr * t_11 = v0->f2;
int32_t t_12 = v4.f3;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 17045651595, t_13, t_11->len);
S_pose_play_PlayLayer t_14 = ((S_pose_play_PlayLayer *)t_11->p)[t_13];
int32_t t_15 = v4.f3;
S_pose_play_Clips * t_16 = v0->f3;
S_pose_play_PlayLayer t_17 = f_play_pose_play(t_14, (t_15 == 0), v5, t_16);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 17045651595, t_10, t_8->len);
((S_pose_play_PlayLayer *)t_8->p)[t_10] = t_17;
int32_t t_18 = v4.f3;
int32_t t_19;
int32_t t_20 = v4.f3;
uint8_t t_21 = (t_20 > 0);
switch (t_21) {
case INT64_C(1):
{
int32_t t_22 = v4.f4;
t_19 = t_22;
break;
}
default: {
t_19 = (-1);
break;
}
}
f__mask_unit_motion(v0, t_18, t_19);
}
static void f__stop_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 17045651599, t_4, t_3->len);
S_pose_play_PlayLayer t_5 = ((S_pose_play_PlayLayer *)t_3->p)[t_4];
S_pose_play_PlayLayer t_6 = f_stop_pose_play(t_5, (v1 == 0), v2);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651599, t_2, t_1->len);
((S_pose_play_PlayLayer *)t_1->p)[t_2] = t_6;
}
static inline uint8_t f__over_unit_motion(S_unit_motion_Player * v0, int32_t v1) {
S_pose_play_PlayTrack v2;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651602, t_2, t_1->len);
S_pose_play_PlayTrack t_3 = ((S_pose_play_PlayLayer *)t_1->p)[t_2].f0;
v2 = t_3;
int32_t t_4 = v2.f0;
uint8_t t_5 = (t_4 < 0);
if (!t_5) {
uint8_t t_6 = v2.f5;
uint8_t t_7 = (!t_6);
if (t_7) {
S_pose_play_Clips * t_8 = v0->f3;
void * t_9 = t_8->f1;
int32_t t_10 = v2.f0;
float t_11 = ((float (*)(void *, int32_t))*(void **)t_9)(t_9, t_10);
uint8_t t_12 = f_finished_pose_play(v2, t_11);
t_7 = t_12;
}
t_5 = t_7;
}
return t_5;
}
static inline uint8_t f__has_unit_motion(S_unit_motion_Player * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651606, t_2, t_1->len);
int32_t t_3 = ((S_unit_look_UnitClips *)t_1->p)[t_2].f6;
return (t_3 > 0);
}
static inline int32_t f_act_unit_motion(S_unit_motion_Player * v0, S_unit_motion_UnitMotion v1, S_unit_motion_UnitNow v2, int32_t v3, uint8_t v4) {
int32_t v5;
float v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t t_1 = v1.f19;
v5 = t_1;
float t_2 = v2.f2;
v6 = t_2;
uint8_t t_3 = v1.f20;
if ((!t_3)) {
float t_4 = v1.f7;
uint8_t t_5 = f__fresh_unit_motion(t_4, v6);
uint8_t t_6 = t_5;
if (t_6) {
uint8_t t_7 = f__has_unit_motion(v0, 2);
t_6 = t_7;
}
if (t_6) {
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 17045651614, t_9, t_8->len);
int32_t t_10 = ((S_unit_look_UnitClips *)t_8->p)[t_9].f3;
if ((t_10 > 0)) {
float t_11 = v1.f4;
f__play_unit_motion(v0, 2, t_11, 1);
} else {
if ((!v4)) {
float t_12 = v1.f4;
f__play_unit_motion(v0, 2, t_12, 1);
v5 = 2;
}
}
}
float t_13 = v1.f11;
uint8_t t_14 = f__fresh_unit_motion(t_13, v6);
uint8_t t_15 = t_14;
if (t_15) {
uint8_t t_16 = f__has_unit_motion(v0, 11);
t_15 = t_16;
}
if (t_15) {
float t_17 = v1.f4;
f__play_unit_motion(v0, 11, t_17, 1);
tn_arr * t_18 = v0->f0;
int64_t t_19 = (int64_t)11;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 17045651621, t_19, t_18->len);
int32_t t_20 = ((S_unit_look_UnitClips *)t_18->p)[t_19].f3;
if ((t_20 == 0)) {
v5 = 11;
}
}
float t_21 = v1.f8;
uint8_t t_22 = f__fresh_unit_motion(t_21, v6);
uint8_t t_23 = t_22;
if (t_23) {
uint8_t t_24 = f__has_unit_motion(v0, 8);
t_23 = t_24;
}
uint8_t t_25 = t_23;
if (t_25) {
tn_arr * t_26 = v0->f0;
int64_t t_27 = (int64_t)8;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 17045651623, t_27, t_26->len);
int32_t t_28 = ((S_unit_look_UnitClips *)t_26->p)[t_27].f3;
t_25 = (t_28 > 0);
}
if (t_25) {
float t_29 = v1.f4;
f__play_unit_motion(v0, 8, t_29, 1);
}
}
float t_30 = v1.f9;
uint8_t t_31 = f__fresh_unit_motion(t_30, v6);
uint8_t t_32 = t_31;
if (t_32) {
uint8_t t_33 = f__has_unit_motion(v0, 7);
t_32 = t_33;
}
if (t_32) {
float t_34 = v1.f4;
f__play_unit_motion(v0, 7, t_34, 1);
tn_arr * t_35 = v0->f0;
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 17045651627, t_36, t_35->len);
int32_t t_37 = ((S_unit_look_UnitClips *)t_35->p)[t_36].f3;
if ((t_37 == 0)) {
v5 = 7;
}
}
tn_arr * t_38 = v0->f2;
int32_t t_39 = t_38->len;
int32_t t_40 = t_39;
{
for (v7 = 1; v7 < t_40; v7++) {
tn_arr * t_41 = v0->f2;
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 17045651629, t_42, t_41->len);
int32_t t_43 = ((S_pose_play_PlayLayer *)t_41->p)[t_42].f0.f0;
uint8_t t_44 = (t_43 >= 0);
if (t_44) {
uint8_t t_45 = f__over_unit_motion(v0, v7);
t_44 = t_45;
}
if (t_44) {
f__stop_unit_motion(v0, v7, (0.15f));
}
}

}

uint8_t t_46 = v1.f20;
if (t_46) {
tn_arr * t_47 = v0->f2;
int32_t t_48 = t_47->len;
int32_t t_49 = t_48;
{
for (v8 = 1; v8 < t_49; v8++) {
f__stop_unit_motion(v0, v8, (0.0f));
}

}

uint8_t t_50 = f__has_unit_motion(v0, 6);
if (t_50) {
if ((v5 != 6)) {
float t_51 = v1.f4;
f__play_unit_motion(v0, 6, t_51, 1);
}
return 6;
}
if ((v5 != (-1))) {
f__stop_unit_motion(v0, 0, (0.08f));
}
return (-1);
}
uint8_t t_52 = (!v4);
if (t_52) {
uint8_t t_53 = (v5 == 2);
if (!t_53) {
t_53 = (v5 == 7);
}
uint8_t t_54 = t_53;
if (!t_54) {
t_54 = (v5 == 11);
}
t_52 = t_54;
}
uint8_t t_55 = t_52;
if (t_55) {
uint8_t t_56 = f__over_unit_motion(v0, 0);
t_55 = (!t_56);
}
if (t_55) {
return v5;
}
int32_t t_57 = f__wanted_unit_motion(v0, v3, v4);
v9 = t_57;
uint8_t t_58 = f__has_unit_motion(v0, v9);
if ((!t_58)) {
if ((v5 != (-1))) {
f__stop_unit_motion(v0, 0, (0.25f));
}
f__mix_unit_motion(v0, (-1), (0.0f));
return (-1);
}
if ((v9 != v5)) {
float t_59 = v1.f4;
f__play_unit_motion(v0, v9, t_59, 0);
}
uint8_t t_60 = (v9 == 1);
if (!t_60) {
t_60 = (v9 == 5);
}
if (t_60) {
float t_61 = v1.f3;
f__pace_unit_motion(v0, v9, t_61, v2);
} else {
f__mix_unit_motion(v0, (-1), (0.0f));
}
return v9;
}
static inline int32_t f__wanted_unit_motion(S_unit_motion_Player * v0, int32_t v1, uint8_t v2) {
int32_t v3;
v3 = 0;
uint8_t t_1 = ((v1 & 64) != 0);
if (t_1) {
uint8_t t_2 = f__has_unit_motion(v0, 10);
t_1 = t_2;
}
if (t_1) {
v3 = 10;
} else {
if (v2) {
int32_t t_3;
uint8_t t_4 = ((v1 & 32) != 0);
if (t_4) {
uint8_t t_5 = f__has_unit_motion(v0, 5);
t_4 = t_5;
}
uint8_t t_6 = t_4;
switch (t_6) {
case INT64_C(1):
{
t_3 = 5;
break;
}
default: {
t_3 = 1;
break;
}
}
v3 = t_3;
} else {
if (((v1 & 8) != 0)) {
v3 = 3;
} else {
if (((v1 & 16) != 0)) {
int32_t t_7;
uint8_t t_8 = f__has_unit_motion(v0, 4);
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
t_7 = 4;
break;
}
default: {
t_7 = 3;
break;
}
}
v3 = t_7;
} else {
if (((v1 & 128) != 0)) {
v3 = 9;
}
}
}
}
}
int32_t t_10;
uint8_t t_11 = f__has_unit_motion(v0, v3);
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = v3;
break;
}
default: {
t_10 = 0;
break;
}
}
return t_10;
}
static void f__mix_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)0;
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 17045651662, t_4, t_3->len);
S_pose_play_PlayLayer t_5 = ((S_pose_play_PlayLayer *)t_3->p)[t_4];
S_pose_play_Clips * t_6 = v0->f3;
int32_t t_7 = t_6->f0;
S_pose_play_PlayLayer t_8 = f_mix_pose_play(t_5, v1, v2, t_7);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651662, t_2, t_1->len);
((S_pose_play_PlayLayer *)t_1->p)[t_2] = t_8;
}
static void f__pace_unit_motion(S_unit_motion_Player * v0, int32_t v1, float v2, S_unit_motion_UnitNow v3) {
S_unit_look_UnitClips v4;
float v5;
int32_t v6;
int32_t v7;
float v8;
float v9;
float v10;
int32_t v11;
float v12;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651666, t_2, t_1->len);
S_unit_look_UnitClips t_3 = ((S_unit_look_UnitClips *)t_1->p)[t_2];
v4 = t_3;
float t_4 = v4.f1;
v5 = t_4;
int32_t t_5 = v4.f8;
if ((t_5 >= 2)) {
int32_t t_6 = v4.f9;
int32_t t_7 = v4.f6;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_6, t_7, &t_8), 0)) tn_panic(217, 17045651669, 0, 0);
int32_t t_9 = v4.f7;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_8, t_9, &t_10), 0)) tn_panic(217, 17045651669, 0, 0);
v6 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_11), 0)) tn_panic(217, 17045651670, 0, 0);
v7 = t_11;
for (;;) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_12), 0)) tn_panic(217, 17045651671, 0, 0);
int32_t t_13 = v4.f8;
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(t_13, 2, &t_14), 0)) tn_panic(217, 17045651671, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v6, t_14, &t_15), 0)) tn_panic(217, 17045651671, 0, 0);
uint8_t t_16 = (t_12 < t_15);
if (t_16) {
tn_arr * t_17 = v0->f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_18), 0)) tn_panic(217, 17045651671, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 17045651671, t_19, t_17->len);
float t_20 = ((float *)t_17->p)[t_19];
t_16 = ((uint8_t)tn_lt_f32(t_20, v2));
}
if (!t_16) break;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_21), 0)) tn_panic(217, 17045651671, 0, 0);
v7 = t_21;
}


tn_arr * t_22 = v0->f1;
int64_t t_23 = ((int64_t)v7 - (int64_t)1);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 17045651672, t_23, t_22->len);
float t_24 = ((float *)t_22->p)[t_23];
v8 = t_24;
tn_arr * t_25 = v0->f1;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_26), 0)) tn_panic(217, 17045651673, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 17045651673, t_27, t_25->len);
float t_28 = ((float *)t_25->p)[t_27];
v9 = t_28;
float t_29 = tn_max_f32((v9 - v8), (0.001f));
float t_30 = f__between_unit_motion(((v2 - v8) / t_29), (0.0f), (1.0f));
v10 = t_30;
tn_arr * t_31 = v0->f1;
int64_t t_32 = ((int64_t)v7 - (int64_t)2);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 17045651675, t_32, t_31->len);
float t_33 = ((float *)t_31->p)[t_32];
int32_t t_34 = tn_f2i32(t_33);
v11 = t_34;
tn_arr * t_35 = v0->f2;
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 17045651676, t_36, t_35->len);
int32_t t_37 = ((S_pose_play_PlayLayer *)t_35->p)[t_36].f0.f0;
if ((t_37 != v11)) {
tn_arr * t_38 = v0->f2;
int64_t t_39 = (int64_t)0;
tn_arr * t_40 = v0->f2;
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 17045651677, t_41, t_40->len);
S_pose_play_PlayLayer t_42 = ((S_pose_play_PlayLayer *)t_40->p)[t_41];
float t_43 = v4.f2;
S_pose_play_Clips * t_44 = v0->f3;
S_pose_play_PlayLayer t_45 = f_play_pose_play(t_42, 1, ((S_pose_play_PlayWish){ .f0 = v11, .f1 = (1.0f), .f2 = t_43, .f3 = (0.0f), .f4 = 1, .f5 = 0 }), t_44);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 17045651677, t_39, t_38->len);
((S_pose_play_PlayLayer *)t_38->p)[t_39] = t_45;
}
tn_arr * t_46 = v0->f1;
int64_t t_47 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 17045651679, t_47, t_46->len);
float t_48 = ((float *)t_46->p)[t_47];
int32_t t_49 = tn_f2i32(t_48);
f__mix_unit_motion(v0, t_49, v10);
float t_50 = tn_max_f32((v8 + ((v9 - v8) * v10)), (0.001f));
v5 = t_50;
} else {
if ((!((uint8_t)tn_lt_f32((0.0f), v5)))) {
return;
}
}
v12 = (v2 / v5);
tn_arr * t_51 = v0->f2;
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 17045651683, t_52, t_51->len);
float t_53 = v4.f0;
float t_54 = v3.f5;
float t_55;
float t_56 = v3.f4;
uint8_t t_57 = (t_56 >= (0.0f));
switch (t_57) {
case INT64_C(1):
{
float t_58 = tn_max_f32((0.0f), v12);
t_55 = t_58;
break;
}
default: {
float t_59 = f__between_unit_motion(v12, (0.3f), (2.5f));
t_55 = t_59;
break;
}
}
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 17045651683, t_52, t_51->len);
((S_pose_play_PlayLayer *)t_51->p)[t_52].f0.f3 = ((t_53 / t_54) * t_55);
}
static void f_add_unit_motion(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
S_unit_motion_UnitExtra v5;
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) {
S_unit_motion_UnitExtra t_5 = ((S_unit_motion_UnitExtra *)d_3)[(int64_t)v4];
v5 = t_5;
int64_t t_6 = (int64_t)v4;
int32_t t_7 = ((S_pose_play_PlayExtra *)d_4)[t_6].f0;
int32_t t_8 = v5.f0;
if ((t_7 != t_8)) {
int64_t t_9 = (int64_t)v4;
int32_t t_10;
int32_t t_11 = v5.f0;
uint8_t t_12 = (t_11 < v3);
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = v5.f0;
t_10 = t_13;
break;
}
default: {
t_10 = (-1);
break;
}
}
((S_pose_play_PlayExtra *)d_4)[t_9].f0 = t_10;
int64_t t_14 = (int64_t)v4;
((S_pose_play_PlayExtra *)d_4)[t_14].f1 = (0.0f);
}
int64_t t_15 = (int64_t)v4;
float t_16;
int32_t t_17 = v5.f1;
uint8_t t_18 = (t_17 == 0);
if (!t_18) {
int32_t t_19 = v5.f1;
t_18 = ((v2 & t_19) != 0);
}
uint8_t t_20 = t_18;
switch (t_20) {
case INT64_C(1):
{
float t_21 = v5.f2;
t_16 = t_21;
break;
}
default: {
t_16 = (0.0f);
break;
}
}
((S_pose_play_PlayExtra *)d_4)[t_15].f3 = t_16;
int64_t t_22 = (int64_t)v4;
((S_pose_play_PlayExtra *)d_4)[t_22].f4 = ((1.0f) / (0.3f));
}
} else {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 17045651688, t_23, l_3);
S_unit_motion_UnitExtra t_24 = ((S_unit_motion_UnitExtra *)d_3)[t_23];
v5 = t_24;
int64_t t_25 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_4, 0)) tn_panic(1, 17045651689, t_25, l_4);
int32_t t_26 = ((S_pose_play_PlayExtra *)d_4)[t_25].f0;
int32_t t_27 = v5.f0;
if ((t_26 != t_27)) {
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_4, 0)) tn_panic(1, 17045651690, t_28, l_4);
int32_t t_29;
int32_t t_30 = v5.f0;
uint8_t t_31 = (t_30 < v3);
switch (t_31) {
case INT64_C(1):
{
int32_t t_32 = v5.f0;
t_29 = t_32;
break;
}
default: {
t_29 = (-1);
break;
}
}
((S_pose_play_PlayExtra *)d_4)[t_28].f0 = t_29;
int64_t t_33 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_4, 0)) tn_panic(1, 17045651691, t_33, l_4);
((S_pose_play_PlayExtra *)d_4)[t_33].f1 = (0.0f);
}
int64_t t_34 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_4, 0)) tn_panic(1, 17045651693, t_34, l_4);
float t_35;
int32_t t_36 = v5.f1;
uint8_t t_37 = (t_36 == 0);
if (!t_37) {
int32_t t_38 = v5.f1;
t_37 = ((v2 & t_38) != 0);
}
uint8_t t_39 = t_37;
switch (t_39) {
case INT64_C(1):
{
float t_40 = v5.f2;
t_35 = t_40;
break;
}
default: {
t_35 = (0.0f);
break;
}
}
((S_pose_play_PlayExtra *)d_4)[t_34].f3 = t_35;
int64_t t_41 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_4, 0)) tn_panic(1, 17045651694, t_41, l_4);
((S_pose_play_PlayExtra *)d_4)[t_41].f4 = ((1.0f) / (0.3f));
}

}

}
static void f_hold_unit_motion(S_unit_motion_Player * v0, int32_t v1, int32_t v2, uint8_t v3, float v4, float v5) {
S_pose_play_PlayWish v6;
uint8_t t_1 = v3;
if (t_1) {
uint8_t t_2 = f__fresh_unit_motion(v4, v5);
t_1 = t_2;
}
v6 = ((S_pose_play_PlayWish){ .f0 = v1, .f1 = (1.0f), .f2 = (0.12f), .f3 = (0.0f), .f4 = (!v3), .f5 = t_1 });
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)1;
tn_arr * t_5 = v0->f2;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 17045651701, t_6, t_5->len);
S_pose_play_PlayLayer t_7 = ((S_pose_play_PlayLayer *)t_5->p)[t_6];
S_pose_play_Clips * t_8 = v0->f3;
S_pose_play_PlayLayer t_9 = f_play_pose_play(t_7, 0, v6, t_8);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 17045651701, t_4, t_3->len);
((S_pose_play_PlayLayer *)t_3->p)[t_4] = t_9;
f__mask_unit_motion(v0, 1, v2);
}
static inline S_unit_motion_UnitMotion f_heard_unit_motion(S_unit_motion_Player * v0, S_unit_motion_UnitMotion v1, int32_t v2, void * v3) {
S_unit_motion_UnitMotion v4;
S_pose_play_PlayTrack v5;
S_pose_play_PlayTrack v6;
S_pose_play_PlayTrack v7;
v4 = v1;
if ((v2 > 0)) {
int32_t t_1 = v4.f16;
float t_2 = v4.f13;
f__heard_unit_motion(v0, 0, t_1, t_2, v3);
int32_t t_3 = v4.f17;
float t_4 = v4.f14;
f__heard_unit_motion(v0, 1, t_3, t_4, v3);
int32_t t_5 = v4.f18;
float t_6 = v4.f15;
f__heard_unit_motion(v0, 2, t_5, t_6, v3);
}
tn_arr * t_7 = v0->f2;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 17045651713, t_8, t_7->len);
S_pose_play_PlayTrack t_9 = ((S_pose_play_PlayLayer *)t_7->p)[t_8].f0;
v5 = t_9;
tn_arr * t_10 = v0->f2;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 17045651714, t_11, t_10->len);
S_pose_play_PlayTrack t_12 = ((S_pose_play_PlayLayer *)t_10->p)[t_11].f0;
v6 = t_12;
tn_arr * t_13 = v0->f2;
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 17045651715, t_14, t_13->len);
S_pose_play_PlayTrack t_15 = ((S_pose_play_PlayLayer *)t_13->p)[t_14].f0;
v7 = t_15;
int32_t t_16 = v5.f0;
v4.f16 = t_16;
int32_t t_17 = v6.f0;
v4.f17 = t_17;
int32_t t_18 = v7.f0;
v4.f18 = t_18;
float t_19 = v5.f2;
v4.f13 = t_19;
float t_20 = v6.f2;
v4.f14 = t_20;
float t_21 = v7.f2;
v4.f15 = t_21;
return v4;
}
static void f__heard_unit_motion(S_unit_motion_Player * v0, int32_t v1, int32_t v2, float v3, void * v4) {
S_pose_play_PlayTrack v5;
float v6;
int32_t v7;
S_unit_look_UnitClips v8;
uint8_t v9;
int32_t v10;
int32_t v11;
float v12;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17045651726, t_2, t_1->len);
S_pose_play_PlayTrack t_3 = ((S_pose_play_PlayLayer *)t_1->p)[t_2].f0;
v5 = t_3;
int32_t t_4 = v5.f0;
uint8_t t_5 = (t_4 < 0);
if (!t_5) {
int32_t t_6 = v5.f0;
t_5 = (t_6 != v2);
}
if (t_5) {
return;
}
float t_7 = v5.f2;
v6 = t_7;
v7 = 0;
tn_arr * t_8 = v0->f0;
tn_arr * t_9 = t_8;
for (int64_t it_9 = 0; it_9 < t_9->len; it_9++) {
v8 = ((S_unit_look_UnitClips *)t_9->p)[it_9];
int32_t t_10 = v8.f7;
if ((t_10 > 0)) {
v9 = 0;
int32_t t_11 = v8.f9;
int32_t t_12 = v8.f9;
int32_t t_13 = v8.f6;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_12, t_13, &t_14), 0)) tn_panic(217, 17045651733, 0, 0);
int32_t t_15 = t_14;
tn_arr *r_16 = v0->f1; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_11, t_15, l_16), 1), 1, 1.0)) {
for (v10 = t_11; v10 < t_15; v10++) {
float t_17 = ((float *)d_16)[(int64_t)v10];
int32_t t_18 = tn_f2i32(t_17);
int32_t t_19 = v5.f0;
if ((t_18 == t_19)) {
v9 = 1;
}
}
} else {
for (v10 = t_11; v10 < t_15; v10++) {
tn_arr * t_20 = v0->f1;
int64_t t_21 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 17045651733, t_21, t_20->len);
float t_22 = ((float *)t_20->p)[t_21];
int32_t t_23 = tn_f2i32(t_22);
int32_t t_24 = v5.f0;
if ((t_23 == t_24)) {
v9 = 1;
}
}

}

if (v9) {
int32_t t_25 = v8.f7;
int32_t t_26 = t_25;
{
for (v11 = 0; v11 < t_26; v11++) {
tn_arr * t_27 = v0->f1;
int32_t t_28 = v8.f9;
int32_t t_29 = v8.f6;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_28, t_29, &t_30), 0)) tn_panic(217, 17045651736, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, v11, &t_31), 0)) tn_panic(217, 17045651736, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_27->len, 0)) tn_panic(1, 17045651736, t_32, t_27->len);
float t_33 = ((float *)t_27->p)[t_32];
v12 = t_33;
uint8_t t_34;
uint8_t t_35 = (v6 >= v3);
switch (t_35) {
case INT64_C(1):
{
uint8_t t_36 = ((uint8_t)tn_lt_f32(v3, v12));
if (t_36) {
t_36 = (v12 <= v6);
}
t_34 = t_36;
break;
}
default: {
uint8_t t_37 = ((uint8_t)tn_lt_f32(v3, v12));
if (!t_37) {
t_37 = (v12 <= v6);
}
t_34 = t_37;
break;
}
}
if (t_34) {
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v7, v11, &t_38), 0)) tn_panic(217, 17045651737, 0, 0);
((void (*)(void *, int32_t))*(void **)v4)(v4, t_38);
}
}

}

}
}
int32_t t_39 = v8.f7;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v7, t_39, &t_40), 0)) tn_panic(217, 17045651741, 0, 0);
v7 = t_40;
}


}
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907292, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
t_3 = (t_5 == 45);
}
v4 = t_3;
uint8_t t_6 = (v3 < v2);
if (t_6) {
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907293, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
uint8_t t_9 = (t_8 == 45);
if (!t_9) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907293, t_10, v0->len);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_12, 0)) tn_panic(1, 19360907300, t_13, l_12);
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
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 19360907303, 0, 0);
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
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907318, t_21, v0->len);
int32_t t_22 = (uint8_t)v0->d[t_21];
uint8_t t_23 = (t_22 == 101);
if (!t_23) {
int64_t t_24 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907318, t_24, v0->len);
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
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907320, t_27, v0->len);
int32_t t_28 = (uint8_t)v0->d[t_27];
t_26 = (t_28 == 45);
}
v12 = t_26;
uint8_t t_29 = (v11 < v2);
if (t_29) {
int64_t t_30 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907321, t_30, v0->len);
int32_t t_31 = (uint8_t)v0->d[t_30];
uint8_t t_32 = (t_31 == 45);
if (!t_32) {
int64_t t_33 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907321, t_33, v0->len);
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
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907322, t_36, v0->len);
int32_t t_37 = (uint8_t)v0->d[t_36];
t_35 = (t_37 >= 48);
}
uint8_t t_38 = t_35;
if (t_38) {
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v0->len, 0)) tn_panic(1, 19360907322, t_39, v0->len);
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
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_41, 0)) tn_panic(1, 19360907324, t_43, l_41);
int32_t t_44 = (uint8_t)((char *)d_41)[t_43];
t_42 = (t_44 >= 48);
}
uint8_t t_45 = t_42;
if (t_45) {
int64_t t_46 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_41, 0)) tn_panic(1, 19360907324, t_46, l_41);
int32_t t_47 = (uint8_t)((char *)d_41)[t_46];
t_45 = (t_47 <= 57);
}
if (!t_45) break;
if ((v13 < INT64_C(10000000000))) {
int64_t t_48 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_41, 0)) tn_panic(1, 19360907325, t_48, l_41);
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
if (__builtin_expect((int32_t)t_58 != t_58, 0)) tn_panic(17, 19360907335, t_58, 4);
int64_t t_59 = (int64_t)((int32_t)t_58);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_57->len, 0)) tn_panic(1, 19360907335, t_59, t_57->len);
double t_60 = ((double *)t_57->p)[t_59];
t_54 = (((double)v7) / t_60);
break;
}
default: {
S_0globals * t_61 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_62 = t_61->f262;
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 19360907335, v8, 4);
int64_t t_63 = (int64_t)((int32_t)v8);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 19360907335, t_63, t_62->len);
double t_64 = ((double *)t_62->p)[t_63];
t_54 = (((double)v7) * t_64);
break;
}
}
v14 = t_54;
} else {
tn_str * t_65 = tn_slice(v0, v1, (int64_t)v3, 19360907337);
v15 = t_65;
uint8_t t_66 = tn_is_float(v15, 19360907338);
if (t_66) {
double t_67 = tn_parse_float(v15, 19360907338);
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
static inline uint8_t f_is_true_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1 = f_kind_of_game_rows(v0, v1);
uint8_t t_2 = (t_1 == 1);
if (t_2) {
int32_t t_3 = v1.f0;
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 116,114,117,101,0 } };
uint8_t t_5 = f_says_game_rows(v0, t_3, ((tn_str *)&s_4));
t_2 = t_5;
}
return t_2;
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 21307064348, t_6, t_4->len);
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
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 21307064350, 0, 0);
v4 = t_9;
int32_t t_10 = v2;
{
for (v5 = 0; v5 < t_10; v5++) {
tn_arr * t_11 = v0->f2;
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 21307064352, t_12, t_11->len);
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
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_20->len, 0)) tn_panic(1, 21307064353, t_22, t_20->len);
int32_t t_23 = ((tn_u8 *)t_20->p)[t_22];
int32_t t_24 = v6.f2;
int32_t t_25 = v6.f1;
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(t_24, t_25, &t_26), 0)) tn_panic(217, 21307064353, 0, 0);
int64_t t_27 = f__mark_view_fields(t_23, t_26);
t_14 = t_27;
break;
}
}
v3 = (v3 | t_14);
tn_arr * t_28 = v0->f2;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_29), 0)) tn_panic(217, 21307064354, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 21307064354, t_30, t_28->len);
S_game_data_TextSpot t_31 = ((S_game_data_TextSpot *)t_28->p)[t_30];
v7 = t_31;
int32_t t_32;
int32_t t_33 = v7.f0;
uint8_t t_34 = (t_33 < 4);
switch (t_34) {
case INT64_C(1):
{
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_35), 0)) tn_panic(217, 21307064355, 0, 0);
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
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_40), 0)) tn_panic(217, 21307064355, 0, 0);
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
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 1, &t_43), 0)) tn_panic(217, 21307064357, 0, 0);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 21307064361, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v2->len;
v4 = t_4;
int32_t t_5 = v3.f2;
int32_t t_6 = v3.f1;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 21307064363, 0, 0);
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
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 21307064363, t_14, t_12->len);
int32_t t_15 = ((tn_u8 *)t_12->p)[t_14];
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 21307064363, t_16, v2->len);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 21307064368, t_3, v1->len);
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
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 21307064369, 0, 0);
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
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 21307064376, 0, 0);
v4 = t_24;
v5 = 0;
}
v7 = v4;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_25), 0)) tn_panic(217, 21307064380, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_21, 0)) tn_panic(1, 21307064380, t_26, l_21);
S_game_data_TextSpot t_27 = ((S_game_data_TextSpot *)d_21)[t_26];
v8 = t_27;
int32_t t_28;
int32_t t_29 = v8.f0;
uint8_t t_30 = (t_29 < 4);
switch (t_30) {
case INT64_C(1):
{
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_31), 0)) tn_panic(217, 21307064381, 0, 0);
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
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_36), 0)) tn_panic(217, 21307064381, 0, 0);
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
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_39), 0)) tn_panic(217, 21307064387, 0, 0);
return ((S_game_rows_At){ .f0 = t_39 });
}
}

}

return ((S_game_rows_At){ .f0 = (-1) });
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
static inline float f_number_view_fields(S_view_fields_Block * v0, tn_str * v1, float v2) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_part_view_fields(v0, v1);
float t_3 = f_number_at_view_fields(t_1, t_2, v2);
return t_3;
}
static inline float f_number_at_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, float v2) {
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
static inline float f_within_view_fields(float v0, float v1, float v2) {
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
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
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
typedef struct PlayTrack { int32_t clip; int32_t clip2; float time; float speed; float part; bool loop; } PlayTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayTrack) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayTrack) == 4);
FL_STATIC_ASSERT(offsetof(PlayTrack, clip) == 0);
FL_STATIC_ASSERT(offsetof(PlayTrack, clip2) == 4);
FL_STATIC_ASSERT(offsetof(PlayTrack, time) == 8);
FL_STATIC_ASSERT(offsetof(PlayTrack, speed) == 12);
FL_STATIC_ASSERT(offsetof(PlayTrack, part) == 16);
FL_STATIC_ASSERT(offsetof(PlayTrack, loop) == 20);
typedef struct PlayLayer { PlayTrack now; PlayTrack before; float fade; float fade_time; float weight; float target; float rate; } PlayLayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayLayer) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayLayer) == 4);
FL_STATIC_ASSERT(offsetof(PlayLayer, now) == 0);
FL_STATIC_ASSERT(offsetof(PlayLayer, before) == 24);
FL_STATIC_ASSERT(offsetof(PlayLayer, fade) == 48);
FL_STATIC_ASSERT(offsetof(PlayLayer, fade_time) == 52);
FL_STATIC_ASSERT(offsetof(PlayLayer, weight) == 56);
FL_STATIC_ASSERT(offsetof(PlayLayer, target) == 60);
FL_STATIC_ASSERT(offsetof(PlayLayer, rate) == 64);
typedef struct PlayExtra { int32_t clip; float time; float weight; float target; float rate; } PlayExtra; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayExtra) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayExtra) == 4);
FL_STATIC_ASSERT(offsetof(PlayExtra, clip) == 0);
FL_STATIC_ASSERT(offsetof(PlayExtra, time) == 4);
FL_STATIC_ASSERT(offsetof(PlayExtra, weight) == 8);
FL_STATIC_ASSERT(offsetof(PlayExtra, target) == 12);
FL_STATIC_ASSERT(offsetof(PlayExtra, rate) == 16);
typedef struct UnitLook { float scale; vec3 tint; float corpse; float corpse_fade; float turn_speed; float impact_height; float shot_size; float fly_height; float flash_strong; float flash_time; int32_t flash_colour; int32_t construction; int32_t tracer; int32_t sizes; int32_t appears; int32_t vanishes; int32_t clear; int32_t faults; } UnitLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitLook) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitLook) == 4);
FL_STATIC_ASSERT(offsetof(UnitLook, scale) == 0);
FL_STATIC_ASSERT(offsetof(UnitLook, tint) == 4);
FL_STATIC_ASSERT(offsetof(UnitLook, corpse) == 16);
FL_STATIC_ASSERT(offsetof(UnitLook, corpse_fade) == 20);
FL_STATIC_ASSERT(offsetof(UnitLook, turn_speed) == 24);
FL_STATIC_ASSERT(offsetof(UnitLook, impact_height) == 28);
FL_STATIC_ASSERT(offsetof(UnitLook, shot_size) == 32);
FL_STATIC_ASSERT(offsetof(UnitLook, fly_height) == 36);
FL_STATIC_ASSERT(offsetof(UnitLook, flash_strong) == 40);
FL_STATIC_ASSERT(offsetof(UnitLook, flash_time) == 44);
FL_STATIC_ASSERT(offsetof(UnitLook, flash_colour) == 48);
FL_STATIC_ASSERT(offsetof(UnitLook, construction) == 52);
FL_STATIC_ASSERT(offsetof(UnitLook, tracer) == 56);
FL_STATIC_ASSERT(offsetof(UnitLook, sizes) == 60);
FL_STATIC_ASSERT(offsetof(UnitLook, appears) == 64);
FL_STATIC_ASSERT(offsetof(UnitLook, vanishes) == 68);
FL_STATIC_ASSERT(offsetof(UnitLook, clear) == 72);
FL_STATIC_ASSERT(offsetof(UnitLook, faults) == 76);
typedef struct UnitShadow { float w; float d; float x; float z; float lift; int32_t colour; int32_t flip_u; int32_t flip_v; } UnitShadow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitShadow) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitShadow) == 4);
FL_STATIC_ASSERT(offsetof(UnitShadow, w) == 0);
FL_STATIC_ASSERT(offsetof(UnitShadow, d) == 4);
FL_STATIC_ASSERT(offsetof(UnitShadow, x) == 8);
FL_STATIC_ASSERT(offsetof(UnitShadow, z) == 12);
FL_STATIC_ASSERT(offsetof(UnitShadow, lift) == 16);
FL_STATIC_ASSERT(offsetof(UnitShadow, colour) == 20);
FL_STATIC_ASSERT(offsetof(UnitShadow, flip_u) == 24);
FL_STATIC_ASSERT(offsetof(UnitShadow, flip_v) == 28);
typedef struct UnitClips { float speed; float speed_ref; float fade; int32_t layer; int32_t mask; int32_t loops; int32_t clips; int32_t events; int32_t blends; int32_t first; } UnitClips; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitClips) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitClips) == 4);
FL_STATIC_ASSERT(offsetof(UnitClips, speed) == 0);
FL_STATIC_ASSERT(offsetof(UnitClips, speed_ref) == 4);
FL_STATIC_ASSERT(offsetof(UnitClips, fade) == 8);
FL_STATIC_ASSERT(offsetof(UnitClips, layer) == 12);
FL_STATIC_ASSERT(offsetof(UnitClips, mask) == 16);
FL_STATIC_ASSERT(offsetof(UnitClips, loops) == 20);
FL_STATIC_ASSERT(offsetof(UnitClips, clips) == 24);
FL_STATIC_ASSERT(offsetof(UnitClips, events) == 28);
FL_STATIC_ASSERT(offsetof(UnitClips, blends) == 32);
FL_STATIC_ASSERT(offsetof(UnitClips, first) == 36);
typedef struct UnitMove { vec3 axis; float amp; float freq; float phase; float spin; float attack; float decay; float fade; float limit; float turn; float speed_ref; int32_t channel; int32_t wave; int32_t by_way; int32_t own_phase; int32_t on; int32_t when; int32_t special; int32_t by_speed; int32_t wheel; } UnitMove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitMove) == 88);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitMove) == 4);
FL_STATIC_ASSERT(offsetof(UnitMove, axis) == 0);
FL_STATIC_ASSERT(offsetof(UnitMove, amp) == 12);
FL_STATIC_ASSERT(offsetof(UnitMove, freq) == 16);
FL_STATIC_ASSERT(offsetof(UnitMove, phase) == 20);
FL_STATIC_ASSERT(offsetof(UnitMove, spin) == 24);
FL_STATIC_ASSERT(offsetof(UnitMove, attack) == 28);
FL_STATIC_ASSERT(offsetof(UnitMove, decay) == 32);
FL_STATIC_ASSERT(offsetof(UnitMove, fade) == 36);
FL_STATIC_ASSERT(offsetof(UnitMove, limit) == 40);
FL_STATIC_ASSERT(offsetof(UnitMove, turn) == 44);
FL_STATIC_ASSERT(offsetof(UnitMove, speed_ref) == 48);
FL_STATIC_ASSERT(offsetof(UnitMove, channel) == 52);
FL_STATIC_ASSERT(offsetof(UnitMove, wave) == 56);
FL_STATIC_ASSERT(offsetof(UnitMove, by_way) == 60);
FL_STATIC_ASSERT(offsetof(UnitMove, own_phase) == 64);
FL_STATIC_ASSERT(offsetof(UnitMove, on) == 68);
FL_STATIC_ASSERT(offsetof(UnitMove, when) == 72);
FL_STATIC_ASSERT(offsetof(UnitMove, special) == 76);
FL_STATIC_ASSERT(offsetof(UnitMove, by_speed) == 80);
FL_STATIC_ASSERT(offsetof(UnitMove, wheel) == 84);
typedef struct UnitFacts { float speed; float corpse; int32_t structure; int32_t air; int32_t clips; } UnitFacts; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitFacts) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitFacts) == 4);
FL_STATIC_ASSERT(offsetof(UnitFacts, speed) == 0);
FL_STATIC_ASSERT(offsetof(UnitFacts, corpse) == 4);
FL_STATIC_ASSERT(offsetof(UnitFacts, structure) == 8);
FL_STATIC_ASSERT(offsetof(UnitFacts, air) == 12);
FL_STATIC_ASSERT(offsetof(UnitFacts, clips) == 16);
typedef struct UnitPart { vec3 offset; vec3 turn; float size; float below; float strong; int32_t kind; int32_t node; int32_t second; int32_t third; int32_t when; int32_t cargo; int32_t fits; } UnitPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitPart) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitPart) == 4);
FL_STATIC_ASSERT(offsetof(UnitPart, offset) == 0);
FL_STATIC_ASSERT(offsetof(UnitPart, turn) == 12);
FL_STATIC_ASSERT(offsetof(UnitPart, size) == 24);
FL_STATIC_ASSERT(offsetof(UnitPart, below) == 28);
FL_STATIC_ASSERT(offsetof(UnitPart, strong) == 32);
FL_STATIC_ASSERT(offsetof(UnitPart, kind) == 36);
FL_STATIC_ASSERT(offsetof(UnitPart, node) == 40);
FL_STATIC_ASSERT(offsetof(UnitPart, second) == 44);
FL_STATIC_ASSERT(offsetof(UnitPart, third) == 48);
FL_STATIC_ASSERT(offsetof(UnitPart, when) == 52);
FL_STATIC_ASSERT(offsetof(UnitPart, cargo) == 56);
FL_STATIC_ASSERT(offsetof(UnitPart, fits) == 60);
typedef struct UnitMotion { vec3 last; vec3 aim; float yaw; float speed; float distance; float turn_rate; float accel; float attack; float hit; float spawn; float death; float cast; float lying; float time0; float time1; float time2; int32_t clip0; int32_t clip1; int32_t clip2; int32_t kind; bool dead; } UnitMotion; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitMotion) == 100);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitMotion) == 4);
FL_STATIC_ASSERT(offsetof(UnitMotion, last) == 0);
FL_STATIC_ASSERT(offsetof(UnitMotion, aim) == 12);
FL_STATIC_ASSERT(offsetof(UnitMotion, yaw) == 24);
FL_STATIC_ASSERT(offsetof(UnitMotion, speed) == 28);
FL_STATIC_ASSERT(offsetof(UnitMotion, distance) == 32);
FL_STATIC_ASSERT(offsetof(UnitMotion, turn_rate) == 36);
FL_STATIC_ASSERT(offsetof(UnitMotion, accel) == 40);
FL_STATIC_ASSERT(offsetof(UnitMotion, attack) == 44);
FL_STATIC_ASSERT(offsetof(UnitMotion, hit) == 48);
FL_STATIC_ASSERT(offsetof(UnitMotion, spawn) == 52);
FL_STATIC_ASSERT(offsetof(UnitMotion, death) == 56);
FL_STATIC_ASSERT(offsetof(UnitMotion, cast) == 60);
FL_STATIC_ASSERT(offsetof(UnitMotion, lying) == 64);
FL_STATIC_ASSERT(offsetof(UnitMotion, time0) == 68);
FL_STATIC_ASSERT(offsetof(UnitMotion, time1) == 72);
FL_STATIC_ASSERT(offsetof(UnitMotion, time2) == 76);
FL_STATIC_ASSERT(offsetof(UnitMotion, clip0) == 80);
FL_STATIC_ASSERT(offsetof(UnitMotion, clip1) == 84);
FL_STATIC_ASSERT(offsetof(UnitMotion, clip2) == 88);
FL_STATIC_ASSERT(offsetof(UnitMotion, kind) == 92);
FL_STATIC_ASSERT(offsetof(UnitMotion, dead) == 96);
typedef struct UnitNow { vec3 place; vec3 facing; float seconds; float turn_speed; float wanted; float stride; int32_t state; } UnitNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitNow) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitNow) == 4);
FL_STATIC_ASSERT(offsetof(UnitNow, place) == 0);
FL_STATIC_ASSERT(offsetof(UnitNow, facing) == 12);
FL_STATIC_ASSERT(offsetof(UnitNow, seconds) == 24);
FL_STATIC_ASSERT(offsetof(UnitNow, turn_speed) == 28);
FL_STATIC_ASSERT(offsetof(UnitNow, wanted) == 32);
FL_STATIC_ASSERT(offsetof(UnitNow, stride) == 36);
FL_STATIC_ASSERT(offsetof(UnitNow, state) == 40);
typedef struct UnitStep { int32_t state; int32_t masks0; int32_t masks1; int32_t masks2; bool moving; } UnitStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitStep) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitStep) == 4);
FL_STATIC_ASSERT(offsetof(UnitStep, state) == 0);
FL_STATIC_ASSERT(offsetof(UnitStep, masks0) == 4);
FL_STATIC_ASSERT(offsetof(UnitStep, masks1) == 8);
FL_STATIC_ASSERT(offsetof(UnitStep, masks2) == 12);
FL_STATIC_ASSERT(offsetof(UnitStep, moving) == 16);
typedef struct UnitExtra { int32_t clip; int32_t when; float weight; } UnitExtra; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnitExtra) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(UnitExtra) == 4);
FL_STATIC_ASSERT(offsetof(UnitExtra, clip) == 0);
FL_STATIC_ASSERT(offsetof(UnitExtra, when) == 4);
FL_STATIC_ASSERT(offsetof(UnitExtra, weight) == 8);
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
#ifndef FL_TYPE_fl_fn_int__f32
#define FL_TYPE_fl_fn_int__f32
typedef struct { float (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__void
#define FL_TYPE_fl_fn_int__void
typedef struct { void (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__void
#define FL_TYPE_fl_fn_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_PlayLayer
#define FL_TYPE_fl_arr_PlayLayer
typedef struct { PlayLayer *ptr; int64_t len; } fl_arr_PlayLayer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlayLayer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlayExtra
#define FL_TYPE_fl_arr_PlayExtra
typedef struct { PlayExtra *ptr; int64_t len; } fl_arr_PlayExtra;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlayExtra) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_str__long
#define FL_TYPE_fl_fn_int_str__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_UnitLook
#define FL_TYPE_fl_arr_UnitLook
typedef struct { UnitLook *ptr; int64_t len; } fl_arr_UnitLook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitLook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnitShadow
#define FL_TYPE_fl_arr_UnitShadow
typedef struct { UnitShadow *ptr; int64_t len; } fl_arr_UnitShadow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitShadow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnitClips
#define FL_TYPE_fl_arr_UnitClips
typedef struct { UnitClips *ptr; int64_t len; } fl_arr_UnitClips;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitClips) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnitMove
#define FL_TYPE_fl_arr_UnitMove
typedef struct { UnitMove *ptr; int64_t len; } fl_arr_UnitMove;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitMove) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnitPart
#define FL_TYPE_fl_arr_UnitPart
typedef struct { UnitPart *ptr; int64_t len; } fl_arr_UnitPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnitMotion
#define FL_TYPE_fl_arr_UnitMotion
typedef struct { UnitMotion *ptr; int64_t len; } fl_arr_UnitMotion;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitMotion) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnitStep
#define FL_TYPE_fl_arr_UnitStep
typedef struct { UnitStep *ptr; int64_t len; } fl_arr_UnitStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnitExtra
#define FL_TYPE_fl_arr_UnitExtra
typedef struct { UnitExtra *ptr; int64_t len; } fl_arr_UnitExtra;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnitExtra) == FL_ALIGNOF(int64_t));
#endif
fl_str nemi_fdg_unit_look(fl_arr_u8 texts, fl_arr_TextSpot spots, bool structure, fl_arr_str weapons, fl_arr_UnitLook to, fl_arr_UnitShadow shade, fl_arr_f32 sizes, fl_fn_int_str__long ask, fl_fn_int_str__void tell);
fl_arr_f32 nemi_fdg_unit_clips(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_arr_str all, float speed, fl_arr_UnitClips to, fl_str model, fl_fn_int_str__long ask, fl_fn_int_str__void tell);
fl_arr_UnitMove nemi_fdg_unit_moves(fl_arr_u8 texts, fl_arr_TextSpot spots, UnitFacts facts, int32_t usual, fl_fn_int_str__long ask, fl_fn_int_str__void tell);
fl_arr_UnitPart nemi_fdg_unit_parts(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str model, fl_fn_int_str__long ask, fl_fn_int_str__void tell);
fl_str nemi_fdg_unit_shadow(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_arr_UnitShadow to);
fl_arr_int nemi_fdg_unit_first_models(fl_arr_u8 texts, fl_arr_TextSpot spots, int32_t most);
fl_str nemi_fdg_unit_kind_name(int32_t kind);
void nemi_fdg_unit_step(int32_t what, fl_arr_UnitMotion motion, UnitNow now, fl_arr_UnitStep step, fl_arr_UnitClips kinds, fl_arr_f32 numbers, int32_t events, fl_arr_PlayLayer layers, fl_arr_PlayExtra extras, fl_arr_UnitExtra wishes, int32_t count, fl_fn_int__f32 length, int32_t weapon, int32_t node, bool shoots, fl_fn_int__void tell);
int32_t nemi_fdg_unit_state(UnitMotion motion, int32_t told, bool moving);
static inline S_unit_look_UnitFacts fl_in_UnitFacts(UnitFacts v) { S_unit_look_UnitFacts r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(UnitFacts) == sizeof(S_unit_look_UnitFacts));
static inline S_unit_motion_UnitMotion fl_in_UnitMotion(UnitMotion v) { S_unit_motion_UnitMotion r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(UnitMotion) == sizeof(S_unit_motion_UnitMotion));
static inline S_unit_motion_UnitNow fl_in_UnitNow(UnitNow v) { S_unit_motion_UnitNow r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(UnitNow) == sizeof(S_unit_motion_UnitNow));
static float fl_tramp_437d3cc5(void *self, int32_t b0) {
	float r = ((float (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (float)(r);
}
static void fl_tramp_c4c2651e(void *self, int32_t b0) {
	((void (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
}
static void fl_tramp_cc37c39f(void *self, int32_t b0, tn_str * b1) {
	((void (*)(void *, int32_t, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len });
}
static int64_t fl_tramp_b54abea7(void *self, int32_t b0, tn_str * b1) {
	int64_t r = ((int64_t (*)(void *, int32_t, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len });
	return (int64_t)(r);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_unit_look(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, bool fl_a2, fl_arr_str fl_a3, fl_arr_UnitLook fl_a4, fl_arr_UnitShadow fl_a5, fl_arr_f32 fl_a6, fl_fn_int_str__long fl_a7, fl_fn_int_str__void fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		void * q7 = tn_lib_closure((void *)fl_tramp_b54abea7, (void *)(fl_a7).fn, (fl_a7).ctx);
		void * q8 = tn_lib_closure((void *)fl_tramp_cc37c39f, (void *)(fl_a8).fn, (fl_a8).ctx);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_unit_look_UnitLook));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_unit_look_UnitShadow));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_str * x = f_look_view_units(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) fl_arr_f32 nemi_fdg_unit_clips(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_str fl_a2, float fl_a3, fl_arr_UnitClips fl_a4, fl_str fl_a5, fl_fn_int_str__long fl_a6, fl_fn_int_str__void fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		float q3 = (float)(fl_a3);
		tn_str * q5 = tn_lib_str((fl_a5).ptr, (fl_a5).len);
		void * q6 = tn_lib_closure((void *)fl_tramp_b54abea7, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp_cc37c39f, (void *)(fl_a7).fn, (fl_a7).ctx);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_unit_look_UnitClips));
		tn_arr * x = f_clips_view_units(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) fl_arr_UnitMove nemi_fdg_unit_moves(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, UnitFacts fl_a2, int32_t fl_a3, fl_fn_int_str__long fl_a4, fl_fn_int_str__void fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_unit_look_UnitFacts q2 = fl_in_UnitFacts(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		void * q4 = tn_lib_closure((void *)fl_tramp_b54abea7, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_cc37c39f, (void *)(fl_a5).fn, (fl_a5).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_moves_view_units(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		fl_arr_UnitMove r = (fl_arr_UnitMove){ (UnitMove *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_UnitMove r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_UnitPart nemi_fdg_unit_parts(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_str fl_a2, fl_fn_int_str__long fl_a3, fl_fn_int_str__void fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		void * q3 = tn_lib_closure((void *)fl_tramp_b54abea7, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp_cc37c39f, (void *)(fl_a4).fn, (fl_a4).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_parts_view_units(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_UnitPart r = (fl_arr_UnitPart){ (UnitPart *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_UnitPart r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_unit_shadow(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_UnitShadow fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_unit_look_UnitShadow));
		tn_str * x = f_shadow_view_units(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_unit_first_models(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_first_models_view_units(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_unit_kind_name(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_kind_name_view_units(q0);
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
__attribute__((visibility("default"))) void nemi_fdg_unit_step(int32_t fl_a0, fl_arr_UnitMotion fl_a1, UnitNow fl_a2, fl_arr_UnitStep fl_a3, fl_arr_UnitClips fl_a4, fl_arr_f32 fl_a5, int32_t fl_a6, fl_arr_PlayLayer fl_a7, fl_arr_PlayExtra fl_a8, fl_arr_UnitExtra fl_a9, int32_t fl_a10, fl_fn_int__f32 fl_a11, int32_t fl_a12, int32_t fl_a13, bool fl_a14, fl_fn_int__void fl_a15) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		S_unit_motion_UnitNow q2 = fl_in_UnitNow(fl_a2);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q10 = (int32_t)(fl_a10);
		void * q11 = tn_lib_closure((void *)fl_tramp_437d3cc5, (void *)(fl_a11).fn, (fl_a11).ctx);
		int32_t q12 = (int32_t)(fl_a12);
		int32_t q13 = (int32_t)(fl_a13);
		uint8_t q14 = (uint8_t)((fl_a14) != 0);
		void * q15 = tn_lib_closure((void *)fl_tramp_c4c2651e, (void *)(fl_a15).fn, (fl_a15).ctx);
		int room = tn_lib_room(7);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_unit_motion_UnitMotion));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_unit_motion_UnitStep));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_unit_look_UnitClips));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_pose_play_PlayLayer));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_pose_play_PlayExtra));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_unit_motion_UnitExtra));
		f_unit_step(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_unit_state(UnitMotion fl_a0, int32_t fl_a1, bool fl_a2) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_unit_state(fl_in_UnitMotion(fl_a0), (int32_t)(fl_a1), (uint8_t)((fl_a2) != 0));
		return (int32_t)(x);
	}
}
