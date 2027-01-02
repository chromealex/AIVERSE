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
typedef struct S_json_tree_Tree S_json_tree_Tree;
typedef struct S_trees_Spot S_trees_Spot;
typedef struct S_mark_look_TerritoryRow S_mark_look_TerritoryRow;
typedef struct S_mark_look_DigRow S_mark_look_DigRow;
typedef struct S_mark_look_LaneRow S_mark_look_LaneRow;
typedef struct S_mark_look_RoadRow S_mark_look_RoadRow;
typedef struct S_mark_look_ConcreteRow S_mark_look_ConcreteRow;
typedef struct S_mark_look_MarkRow S_mark_look_MarkRow;
typedef struct S_mark_look_DigKind S_mark_look_DigKind;
typedef struct S_mark_look_Reader S_mark_look_Reader;
typedef struct S_planet_file_PlanetRow S_planet_file_PlanetRow;
typedef struct S_shore_types_Prop S_shore_types_Prop;
typedef struct S_shore_types_ShoreType S_shore_types_ShoreType;
typedef struct S_shore_types__Range S_shore_types__Range;
typedef struct S_shore_types_Library S_shore_types_Library;
typedef struct S_terrain_look_TerrainRow S_terrain_look_TerrainRow;
typedef struct S_terrain_look_CoverRow S_terrain_look_CoverRow;
typedef struct S_terrain_look_GroundKind S_terrain_look_GroundKind;
typedef struct S_terrain_look_GroundLayer S_terrain_look_GroundLayer;
typedef struct S_terrain_look__Band S_terrain_look__Band;
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
typedef struct S_view_fields_Block S_view_fields_Block;
typedef struct S_view_fields_Rgb S_view_fields_Rgb;
typedef struct S_0globals S_0globals;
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
struct S_mark_look_TerritoryRow { int32_t f0; float f1; float f2; float f3; int32_t f4; int32_t f5; float f6; float f7; float f8; float f9; float f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_TerritoryRow) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_TerritoryRow, f10) == 40, "layout");
_Static_assert(sizeof(struct S_mark_look_TerritoryRow) == 44, "layout");
#endif
struct S_view_fields_Rgb { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_fields_Rgb) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Rgb, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Rgb, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Rgb, f2) == 8, "layout");
_Static_assert(sizeof(struct S_view_fields_Rgb) == 12, "layout");
#endif
struct S_mark_look_DigRow { int32_t f0; float f1; S_view_fields_Rgb f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_DigRow) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigRow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigRow, f3) == 20, "layout");
_Static_assert(sizeof(struct S_mark_look_DigRow) == 24, "layout");
#endif
struct S_mark_look_LaneRow { int32_t f0; S_view_fields_Rgb f1; S_view_fields_Rgb f2; float f3; float f4; int32_t f5; int32_t f6; float f7; float f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_LaneRow) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_LaneRow, f8) == 48, "layout");
_Static_assert(sizeof(struct S_mark_look_LaneRow) == 52, "layout");
#endif
struct S_mark_look_RoadRow { int32_t f0; S_view_fields_Rgb f1; S_view_fields_Rgb f2; float f3; float f4; int32_t f5; float f6; float f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_RoadRow) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_RoadRow, f7) == 44, "layout");
_Static_assert(sizeof(struct S_mark_look_RoadRow) == 48, "layout");
#endif
struct S_mark_look_ConcreteRow { int32_t f0; S_view_fields_Rgb f1; S_view_fields_Rgb f2; float f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_ConcreteRow) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_ConcreteRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_ConcreteRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_ConcreteRow, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_ConcreteRow, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_ConcreteRow, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_ConcreteRow, f5) == 36, "layout");
_Static_assert(sizeof(struct S_mark_look_ConcreteRow) == 40, "layout");
#endif
struct S_mark_look_MarkRow { S_mark_look_TerritoryRow f0; S_mark_look_DigRow f1; S_mark_look_LaneRow f2; S_mark_look_RoadRow f3; S_mark_look_ConcreteRow f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_MarkRow) + 7) / 8 == 26, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_MarkRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_MarkRow, f1) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_MarkRow, f2) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_MarkRow, f3) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_MarkRow, f4) == 168, "layout");
_Static_assert(sizeof(struct S_mark_look_MarkRow) == 208, "layout");
#endif
struct S_mark_look_DigKind { S_view_fields_Rgb f0; S_view_fields_Rgb f1; int32_t f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_DigKind) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigKind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigKind, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigKind, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_DigKind, f3) == 28, "layout");
_Static_assert(sizeof(struct S_mark_look_DigKind) == 32, "layout");
#endif
struct S_planet_file_PlanetRow { int32_t f0; int32_t f1; int32_t f2; float f3; float f4; float f5; float f6; float f7; float f8; S_view_fields_Rgb f9; S_view_fields_Rgb f10; int32_t f11; S_view_fields_Rgb f12; float f13; float f14; float f15; int32_t f16; int32_t f17; float f18; float f19; int32_t f20; int32_t f21; int32_t f22; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_planet_file_PlanetRow) + 7) / 8 == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f13) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f14) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f15) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f16) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f17) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f18) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f19) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f20) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f21) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_file_PlanetRow, f22) == 112, "layout");
_Static_assert(sizeof(struct S_planet_file_PlanetRow) == 116, "layout");
#endif
struct S_shore_types__Range { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_shore_types__Range) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types__Range, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types__Range, f1) == 4, "layout");
_Static_assert(sizeof(struct S_shore_types__Range) == 8, "layout");
#endif
struct S_terrain_look_CoverRow { S_view_fields_Rgb f0; S_view_fields_Rgb f1; float f2; float f3; float f4; float f5; float f6; int32_t f7; int32_t f8; int32_t f9; float f10; float f11; float f12; float f13; float f14; float f15; float f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_terrain_look_CoverRow) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f13) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f14) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f15) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_CoverRow, f16) == 80, "layout");
_Static_assert(sizeof(struct S_terrain_look_CoverRow) == 84, "layout");
#endif
struct S_terrain_look_TerrainRow { int32_t f0; int32_t f1; int32_t f2; float f3; float f4; float f5; float f6; float f7; S_view_fields_Rgb f8; int32_t f9; S_view_fields_Rgb f10; float f11; float f12; float f13; int32_t f14; int32_t f15; float f16; int32_t f17; int32_t f18; float f19; float f20; float f21; float f22; float f23; float f24; S_view_fields_Rgb f25; int32_t f26; S_terrain_look_CoverRow f27; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_terrain_look_TerrainRow) + 7) / 8 == 27, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f13) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f14) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f15) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f16) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f17) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f18) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f19) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f20) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f21) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f22) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f23) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f24) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f25) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f26) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_TerrainRow, f27) == 132, "layout");
_Static_assert(sizeof(struct S_terrain_look_TerrainRow) == 216, "layout");
#endif
struct S_terrain_look_GroundKind { int32_t f0; int32_t f1; S_view_fields_Rgb f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_terrain_look_GroundKind) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_GroundKind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_GroundKind, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_GroundKind, f2) == 8, "layout");
_Static_assert(sizeof(struct S_terrain_look_GroundKind) == 20, "layout");
#endif
struct S_terrain_look_GroundLayer { float f0; S_view_fields_Rgb f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_terrain_look_GroundLayer) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_GroundLayer, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_GroundLayer, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look_GroundLayer, f2) == 16, "layout");
_Static_assert(sizeof(struct S_terrain_look_GroundLayer) == 20, "layout");
#endif
struct S_terrain_look__Band { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_terrain_look__Band) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look__Band, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_terrain_look__Band, f1) == 4, "layout");
_Static_assert(sizeof(struct S_terrain_look__Band) == 8, "layout");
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
typedef struct { int32_t tag; S_view_fields_Rgb v0_0; } E_46a2fb23;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_46a2fb23) == 16, "layout");
_Static_assert(__builtin_offsetof(E_46a2fb23, v0_0) == 4, "layout");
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
struct S_json_tree_Tree { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_json_tree_Tree) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f0) == 24, "layout");
#else
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
#endif
struct S_mark_look_Reader { S_game_rows_Doc * f0; tn_arr * f2; void * f3; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mark_look_Reader) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_Reader, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_Reader, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mark_look_Reader, f1) == 24, "layout");
#endif
struct S_shore_types_Prop { tn_str * f0; tn_str * f1; float f2; float f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_shore_types_Prop) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Prop, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Prop, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Prop, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Prop, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Prop, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Prop, f5) == 28, "layout");
struct S_shore_types_ShoreType { tn_str * f1; tn_str * f2; tn_str * f3; tn_str * f4; tn_str * f5; tn_str * f6; tn_str * f7; tn_str * f8; tn_arr * f25; tn_map * f26; int32_t f0; float f9; float f10; float f11; float f12; float f13; float f14; float f15; float f16; float f17; float f18; float f19; float f20; uint8_t f21; uint8_t f22; uint8_t f23; uint8_t f24; };
_Static_assert((sizeof(struct S_shore_types_ShoreType) + 7) / 8 == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f25) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f26) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f0) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f9) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f10) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f11) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f13) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f14) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f15) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f16) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f17) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f18) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f19) == 124, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f20) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f21) == 132, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f22) == 133, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f23) == 134, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_ShoreType, f24) == 135, "layout");
struct S_shore_types_Library { tn_arr * f1; float f0; };
_Static_assert((sizeof(struct S_shore_types_Library) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Library, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shore_types_Library, f0) == 8, "layout");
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
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_10;
_Static_assert((sizeof(V_caa9cd69_10) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_10, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_10;
_Static_assert((sizeof(V_93a359bc_10) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_10, f0) == 8, "layout");
#else
struct S_shore_types_ShoreType { int32_t f0; tn_str * f1; tn_str * f2; tn_str * f3; tn_str * f4; tn_str * f5; tn_str * f6; tn_str * f7; tn_str * f8; float f9; float f10; float f11; float f12; float f13; float f14; float f15; float f16; float f17; float f18; float f19; float f20; tn_arr * f25; tn_map * f26; uint8_t f21; uint8_t f22; uint8_t f23; uint8_t f24; };
struct S_shore_types_Library { float f0; tn_arr * f1; };
struct S_view_fields_Block { int64_t f5; S_game_rows_Doc * f0; S_game_rows_At f1; int32_t f2; int32_t f3; int32_t f4; int32_t f6; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_10;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_10;
#endif
typedef struct { int32_t tag; int32_t f0; } V_c7488975;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_c7488975) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_c7488975, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_11;
_Static_assert((sizeof(V_93a359bc_11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_11, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_11;
#endif
typedef struct { int32_t tag; int64_t f0; } V_ccf3b86e;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_ccf3b86e) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_ccf3b86e, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_20;
_Static_assert((sizeof(V_93a359bc_20) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_20, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_15;
_Static_assert((sizeof(V_caa9cd69_15) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_15, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_24;
_Static_assert((sizeof(V_93a359bc_24) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_24, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_20;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_15;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_24;
#endif
typedef struct { int32_t tag; uint8_t f0; } V_a7381ed0_2;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_a7381ed0_2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_a7381ed0_2, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_25;
_Static_assert((sizeof(V_93a359bc_25) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_25, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_37;
_Static_assert((sizeof(V_caa9cd69_37) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_37, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_69;
_Static_assert((sizeof(V_93a359bc_69) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_69, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_72;
_Static_assert((sizeof(V_caa9cd69_72) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_72, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_25;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_37;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_69;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_72;
#endif
typedef struct { int32_t tag; S_planet_file_PlanetRow f0; } V_07c84485;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_07c84485) + 7) / 8 == 15, "layout");
_Static_assert(__builtin_offsetof(V_07c84485, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_281;
_Static_assert((sizeof(V_93a359bc_281) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_281, f0) == 8, "layout");
typedef struct { int32_t tag; S_shore_types_ShoreType * f0; } V_cb304823;
_Static_assert((sizeof(V_cb304823) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_cb304823, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_282;
_Static_assert((sizeof(V_93a359bc_282) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_282, f0) == 8, "layout");
typedef struct { int32_t tag; S_shore_types_Library * f0; } V_60afe2ab;
_Static_assert((sizeof(V_60afe2ab) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_60afe2ab, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_283;
_Static_assert((sizeof(V_93a359bc_283) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_283, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_281;
typedef struct { int32_t tag; S_shore_types_ShoreType * f0; } V_4c52b648;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_282;
typedef struct { int32_t tag; S_shore_types_Library * f0; } V_9fa128ed;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_283;
#endif
typedef struct { int32_t tag; S_real_Fix f0; } V_26353413;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_26353413) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_26353413, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_387;
_Static_assert((sizeof(V_93a359bc_387) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_387, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_387;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define x_fdg_json_out fdg_json_out
#define x_fdg_json_text fdg_json_text
#define x_fdg_json_take fdg_json_take
static S_game_rows_Doc * f__rows_of_view_data(tn_arr * v0, tn_arr * v1);
static tn_str * f_kind_name_view_data(int32_t v0);
static inline int32_t f_cell_kind(int32_t v0, uint8_t v1);
static tn_arr * f_terrain(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, void * v6);
static void f_materials_view_data(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4);
static tn_arr * f_marks_view_data(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, uint8_t v6, void * v7);
static tn_enum * f_types_view_data(tn_arr * v0, tn_arr * v1, void * v2);
static tn_str * f_type_said(tn_arr * v0, tn_arr * v1);
static tn_enum * f_network_view_data(tn_arr * v0, tn_arr * v1, tn_arr * v2, void * v3);
static tn_str * f_network_said_view_data(tn_arr * v0, tn_arr * v1);
static tn_enum * f_planet_bodies(tn_arr * v0, tn_arr * v1, tn_arr * v2, void * v3, void * v4);
static tn_enum * f_planet_ground(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static tn_str * f_detail_fault_view_data(int64_t v0, int32_t v1, int32_t v2);
static void f_heights_view_data(tn_arr * v0, tn_arr * v1);
static E_6f35766f f__digits_real(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_quote_json(tn_str * v0);
static void * f_writer(void);
static tn_str * f_written_json(void * v0);
static void f_put_str_json(void * v0, tn_str * v1);
static S_json_tree_Tree * f_flag_json_tree(uint8_t v0);
static S_json_tree_Tree * f_text_json_tree(tn_str * v0);
static S_json_tree_Tree * f_literal_json_tree(tn_str * v0);
static S_json_tree_Tree * f_list_json_tree(tn_arr * v0);
static S_json_tree_Tree * f_object_json_tree(tn_arr * v0, tn_arr * v1);
static void f__put_json_tree(tn_arr * v0, S_json_tree_Tree * v1);
static tn_str * f_write_json_tree(S_json_tree_Tree * v0);
static S_json_tree_Tree * f_decimals_json_tree(double v0, int32_t v1);
static tn_str * f_places_json_tree(double v0, int32_t v1);
static tn_str * f__large_json_tree(double v0, int32_t v1);
static inline int32_t f_kind_view_ground(int32_t v0, uint8_t v1);
static inline int32_t f__bit_mark_look(uint8_t v0);
static inline int32_t f__flag_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, tn_str * v2, int32_t v3);
static inline float f__number_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, tn_str * v2, float v3);
static E_46a2fb23 f__colour_of(S_mark_look_Reader * v0, S_game_rows_At v1);
static inline S_view_fields_Rgb f__colour_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, tn_str * v2, S_view_fields_Rgb v3);
static inline int32_t f__is_on_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, int32_t v2);
static inline S_mark_look_TerritoryRow f__territory(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_TerritoryRow v2);
static inline S_mark_look_DigRow f__dig(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_DigRow v2, tn_str * v3, tn_arr * v4);
static inline float f__scale_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, float v2);
static inline S_mark_look_LaneRow f__lanes_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_LaneRow v2);
static inline S_mark_look_RoadRow f__roads(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_RoadRow v2);
static inline S_mark_look_ConcreteRow f__concrete(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_ConcreteRow v2);
static tn_arr * f_read_mark_look(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_arr * v3, S_game_rows_Doc * v4, uint8_t v5, void * v6);
static inline S_view_fields_Rgb f__colour_planet_file(S_game_rows_Doc * v0, S_game_rows_At v1, S_view_fields_Rgb v2);
static tn_enum * f__whole_planet_file(S_view_fields_Block * v0, tn_str * v1, int64_t v2, int64_t v3, int64_t v4);
static inline int64_t f_detail_count(int32_t v0, int32_t v1);
static tn_str * f_detail_fault_planet_file(int64_t v0, int32_t v1, int32_t v2);
static tn_enum * f__body_planet_file(S_view_fields_Block * v0, tn_str * v1, void * v2);
static tn_enum * f_bodies_planet_file(S_game_rows_Doc * v0, void * v1, void * v2);
static inline int32_t f_start_planet_file(S_game_rows_Doc * v0, tn_arr * v1, tn_arr * v2);
static tn_enum * f_ground_planet_file(S_game_rows_Doc * v0, int32_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static inline int32_t f__plain_heights(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline int32_t f__short_planet_file(int64_t v0);
static void f_copy_heights(tn_arr * v0, tn_arr * v1);
static tn_arr * f__kinds_shore_types(void);
static S_shore_types_ShoreType * f__new_shore_types(void);
static S_shore_types_ShoreType * f__named_shore_types(tn_str * v0, tn_str * v1, int32_t v2, tn_arr * v3);
static S_shore_types_Prop * f__thing_shore_types(tn_str * v0, float v1, float v2);
static tn_arr * f__library_shore_types(void);
static inline S_shore_types__Range f__range_shore_types(S_view_fields_Block * v0, tn_str * v1, S_shore_types__Range v2);
static tn_enum * f__kind_shore_types(tn_str * v0, tn_str * v1);
static inline uint8_t f__flag_shore_types(S_view_fields_Block * v0, tn_str * v1, uint8_t v2);
static tn_enum * f__read_shore_types(S_shore_types_ShoreType * v0, S_view_fields_Block * v1);
static inline int32_t f__place_shore_types(tn_arr * v0, tn_str * v1);
static S_shore_types_ShoreType * f__like_shore_types(S_shore_types_ShoreType * v0);
static tn_enum * f_library_shore_types(S_game_rows_Doc * v0);
static inline float f__bit_shore_types(uint8_t v0);
static void f_put_shore_types(S_shore_types_ShoreType * v0, tn_arr * v1, void * v2);
static S_json_tree_Tree * f__number_shore_types(float v0, int32_t v1);
static S_json_tree_Tree * f__pair_shore_types(float v0, float v1);
static void f__add_shore_types(S_json_tree_Tree * v0, tn_str * v1, S_json_tree_Tree * v2);
static tn_str * f_said_of(tn_arr * v0, tn_arr * v1);
static tn_enum * f_network_shore_types(S_game_rows_Doc * v0, tn_arr * v1, void * v2);
static tn_enum * f__body_shore_types(S_view_fields_Block * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4);
static tn_str * f_network_said_shore_types(tn_arr * v0, tn_arr * v1);
static tn_str * f_kind_name_terrain_look(int32_t v0);
static inline int32_t f__bit_terrain_look(uint8_t v0);
static inline int32_t f__water(tn_str * v0);
static inline float f__share_terrain_look(S_view_fields_Block * v0, tn_str * v1, float v2);
static void f__layers_terrain_look(S_game_rows_Doc * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline int32_t f__layer_of_terrain_look(tn_arr * v0, tn_str * v1);
static inline int32_t f__kind_of_name(S_game_rows_Doc * v0, int32_t v1);
static void f__cells_terrain_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3);
static inline S_terrain_look_TerrainRow f__water_of(S_view_fields_Block * v0, S_terrain_look_TerrainRow v1, void * v2);
static inline int32_t f__level_terrain_look(S_view_fields_Block * v0, int32_t v1, void * v2);
static inline S_terrain_look__Band f__band_terrain_look(S_view_fields_Block * v0, S_terrain_look__Band v1);
static inline S_terrain_look_CoverRow f__cover_terrain_look(S_view_fields_Block * v0, S_terrain_look_CoverRow v1, tn_arr * v2, void * v3);
static tn_arr * f_read_terrain_look(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_game_rows_Doc * v4, void * v5);
static inline S_terrain_look_TerrainRow f__detail_terrain_look(S_view_fields_Block * v0, S_terrain_look_TerrainRow v1);
static void f_materials_terrain_look(S_game_rows_Doc * v0, int32_t v1, int32_t v2, tn_arr * v3);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static tn_enum * f__fraction(tn_arr * v0, int32_t v1, int32_t v2);
static tn_enum * f__whole_data_fields(tn_arr * v0, int32_t v1, int32_t v2);
static tn_enum * f_whole_at_data_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2);
static inline int32_t f_narrow_data_fields(int64_t v0);
static void * f_out_core(void);
static void f_text_core(void * v0, tn_str * v1, int64_t v2);
static tn_str * f_take_core(void * v0);
static inline uint8_t f_is_object_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_text_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_number_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_true_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int64_t f__mark_view_fields(int32_t v0, int32_t v1);
static S_view_fields_Block * f_open_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f__is_view_fields(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static inline S_game_rows_At f_part_view_fields(S_view_fields_Block * v0, tn_str * v1);
static S_view_fields_Block * f_below_view_fields(S_view_fields_Block * v0, tn_str * v1);
static inline uint8_t f_has_view_fields(S_view_fields_Block * v0, tn_str * v1);
static tn_str * f_word_view_fields(S_view_fields_Block * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_flag_view_fields(S_view_fields_Block * v0, tn_str * v1, uint8_t v2);
static inline float f_number_view_fields(S_view_fields_Block * v0, tn_str * v1, float v2);
static inline float f_number_at_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, float v2);
static inline float f_within_view_fields(float v0, float v1, float v2);
static inline float f_exact_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, float v3);
static tn_enum * f_list_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static inline S_view_fields_Rgb f_colour_view_fields(S_view_fields_Block * v0, tn_str * v1, S_view_fields_Rgb v2);
static inline S_view_fields_Rgb f_colour_at_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, S_view_fields_Rgb v2);
static inline int32_t f__digit_view_fields(int32_t v0);
static E_46a2fb23 f_hex_colour(tn_str * v0);
static inline int64_t f_cut_real(S_real_Fix v0);
static inline double f_float_real(S_real_Fix v0);
static E_51123c24 f_read_real(S_real_Fix v0, tn_arr * v1, int32_t v2, int32_t v3);
static tn_enum * f__number_real_Fix__data_fields(tn_arr * v0, int32_t v1, int32_t v2, S_real_Fix v3);
static void f_marks_lambda(void * v0, int32_t v1, tn_str * v2, S_view_fields_Rgb v3);
static void f_planet_bodies_lambda(void * v0, tn_str * v1);
static inline S_game_rows_Doc * f__rows_of_view_data(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
return t_1;
}
static tn_str * f_kind_name_view_data(int32_t v0) {
tn_str * t_1 = f_kind_name_terrain_look(v0);
return t_1;
}
static inline int32_t f_cell_kind(int32_t v0, uint8_t v1) {
int32_t t_1 = f_kind_view_ground(v0, v1);
return t_1;
}
static tn_arr * f_terrain(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, void * v6) {
S_game_rows_Doc * t_1 = f__rows_of_view_data(v4, v5);
tn_arr * t_2 = f_read_terrain_look(v0, v1, v2, v3, t_1, v6);
return t_2;
}
static void f_materials_view_data(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_game_rows_Doc * t_2 = f__rows_of_view_data(v0, v1);
f_materials_terrain_look(t_2, v2, v3, v4);
tn_release(mark); tn_del_out(dr_1);
}
static tn_arr * f_marks_view_data(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, uint8_t v6, void * v7) {
int32_t v8;
tn_str * v9;
S_view_fields_Rgb v10;
S_game_rows_Doc * t_1 = f__rows_of_view_data(v4, v5);
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_marks_lambda;
*(void * *)((char *)t_2 + 8) = v7;
tn_arr * t_3 = f_read_mark_look(v0, v1, v2, v3, t_1, v6, t_2);
return t_3;
}
static tn_enum * f_types_view_data(tn_arr * v0, tn_arr * v1, void * v2) {
tn_str * v3;
S_shore_types_Library * v4;
S_shore_types_Library * v5;
tn_arr * v6;
S_shore_types_ShoreType * v7;
S_shore_types_Library * t_1;
S_game_rows_Doc * t_2 = f__rows_of_view_data(v0, v1);
tn_enum * t_3 = f_library_shore_types(t_2);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_60afe2ab *)t_4)->f0;
#else
v4 = ((V_9fa128ed *)t_4)->f0;
#endif
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_283 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_10));
#else
v3 = ((V_ea9277c9_283 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_5)->f0 = v3;
#else
((V_ea9277c9_10 *)t_5)->f0 = v3;
#endif
return t_5;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
float t_6 = v5->f0;
tn_arr * t_7 = v5->f1;
int32_t t_8 = t_7->len;
tn_arr * t_9 = tn_del_arr_new(0, 2, 4, 5183, 116014448674);
((float *)t_9->p)[0] = t_6;
((float *)t_9->p)[1] = ((float)t_8);
v6 = t_9;
tn_arr * t_10 = v5->f1;
tn_arr * t_11 = t_10;
for (int64_t it_11 = 0; it_11 < t_11->len; it_11++) {
v7 = ((S_shore_types_ShoreType * *)t_11->p)[it_11];
f_put_shore_types(v7, v6, v2);
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_caa9cd69_10));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_9cbc26ad_10));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_10 *)t_12)->f0 = v6;
#else
((V_9cbc26ad_10 *)t_12)->f0 = v6;
#endif
return t_12;
}
static tn_str * f_type_said(tn_arr * v0, tn_arr * v1) {
tn_str * t_1 = f_said_of(v0, v1);
return t_1;
}
static tn_enum * f_network_view_data(tn_arr * v0, tn_arr * v1, tn_arr * v2, void * v3) {
S_game_rows_Doc * t_1 = f__rows_of_view_data(v0, v1);
tn_enum * t_2 = f_network_shore_types(t_1, v2, v3);
return t_2;
}
static tn_str * f_network_said_view_data(tn_arr * v0, tn_arr * v1) {
tn_str * t_1 = f_network_said_shore_types(v0, v1);
return t_1;
}
static tn_enum * f_planet_bodies(tn_arr * v0, tn_arr * v1, tn_arr * v2, void * v3, void * v4) {
S_game_rows_Doc * v5;
tn_arr * v6;
tn_str * v7;
tn_str * v8;
tn_arr * v9;
tn_arr * v10;
tn_str * v11;
S_game_rows_Doc * t_1 = f__rows_of_view_data(v0, v1);
v5 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 116014448690);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 116014448690);
#endif
v6 = t_2;
tn_arr * t_3;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f_planet_bodies_lambda;
*(tn_arr * *)((char *)t_4 + 8) = v6;
tn_enum * t_5 = f_bodies_planet_file(v5, t_4, v4);
tn_enum * t_6 = t_5;
switch (t_6->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_caa9cd69_37 *)t_6)->f0;
#else
v9 = ((V_9cbc26ad_37 *)t_6)->f0;
#endif
t_3 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_69 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_69));
#else
v8 = ((V_ea9277c9_69 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_69));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_69 *)t_7)->f0 = v8;
#else
((V_ea9277c9_69 *)t_7)->f0 = v8;
#endif
return t_7;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t_3;
tn_arr * t_8 = v6;
for (int64_t it_8 = 0; it_8 < t_8->len; it_8++) {
v11 = ((tn_str * *)t_8->p)[it_8];
((void (*)(void *, tn_str *))*(void **)v3)(v3, v11);
}


int64_t t_9 = (int64_t)0;
int32_t t_10 = f_start_planet_file(v5, v10, v6);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 116014448693, t_9, v2->len);
((int32_t *)v2->p)[t_9] = t_10;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_caa9cd69_37));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_9cbc26ad_37));
#endif
t_11->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_37 *)t_11)->f0 = v10;
#else
((V_9cbc26ad_37 *)t_11)->f0 = v10;
#endif
return t_11;
}
static tn_enum * f_planet_ground(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
S_game_rows_Doc * t_1 = f__rows_of_view_data(v0, v1);
tn_enum * t_2 = f_ground_planet_file(t_1, v2, v3, v4, v5, v6);
return t_2;
}
static tn_str * f_detail_fault_view_data(int64_t v0, int32_t v1, int32_t v2) {
tn_str * t_1 = f_detail_fault_planet_file(v0, v1, v2);
return t_1;
}
static void f_heights_view_data(tn_arr * v0, tn_arr * v1) {
f_copy_heights(v0, v1);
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
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 5175, 81570824229);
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
tn_arr * t_2 = tn_del_arr_fill(v2, &(int32_t){ 0 }, 4, 5180, 81570824267);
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
static inline S_json_tree_Tree * f_flag_json_tree(uint8_t v0) {
tn_str * t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 122641448983);
tn_arr * t_6 = tn_arr_new(0, 8, 122641448983);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 122641448983);
tn_arr * t_6 = tn_arr_new(0, 4, 122641448983);
#endif
S_json_tree_Tree * t_7 = tn_alloc(sizeof(S_json_tree_Tree));
t_7->f0 = 1;
t_7->f1 = t_1;
t_7->f2 = t_5;
t_7->f3 = t_6;
return t_7;
}
static inline S_json_tree_Tree * f_text_json_tree(tn_str * v0) {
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
static inline S_json_tree_Tree * f_literal_json_tree(tn_str * v0) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 122641448987);
tn_arr * t_2 = tn_arr_new(0, 8, 122641448987);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 122641448987);
tn_arr * t_2 = tn_arr_new(0, 4, 122641448987);
#endif
S_json_tree_Tree * t_3 = tn_alloc(sizeof(S_json_tree_Tree));
t_3->f0 = 2;
t_3->f1 = v0;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static inline S_json_tree_Tree * f_list_json_tree(tn_arr * v0) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 122641448989);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 122641448989);
#endif
S_json_tree_Tree * t_3 = tn_alloc(sizeof(S_json_tree_Tree));
t_3->f0 = 4;
t_3->f1 = ((tn_str *)&s_1);
t_3->f2 = t_2;
t_3->f3 = v0;
return t_3;
}
static S_json_tree_Tree * f_object_json_tree(tn_arr * v0, tn_arr * v1) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_json_tree_Tree * t_2 = tn_alloc(sizeof(S_json_tree_Tree));
t_2->f0 = 5;
t_2->f1 = ((tn_str *)&s_1);
t_2->f2 = v0;
t_2->f3 = v1;
return t_2;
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
int64_t dr_21 = tn_del_in();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20); tn_del_round(dr_21);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_keep_str(((tn_str *)&s_22), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_23;
}
tn_arr * t_24 = v1->f3;
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 122641449035, t_25, t_24->len);
S_json_tree_Tree * t_26 = ((S_json_tree_Tree * *)t_24->p)[t_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree(v0, t_26);
}
tn_release(m_20); tn_del_round(dr_21);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 93,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_28;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 123,0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_30;
tn_arr * t_31 = v1->f3;
int32_t t_32 = t_31->len;
int32_t t_33 = t_32;
tn_side sv1; tn_side_enter(&sv1);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v3 = 0; v3 < t_33; v3++) { tn_release(m_34); tn_del_round(dr_35);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 44,0 } };
tn_str * t_37 = tn_keep_str(((tn_str *)&s_36), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_37;
}
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 122641449043, t_39, t_38->len);
tn_str * t_40 = ((tn_str * *)t_38->p)[t_39];
tn_str * t_41 = f_quote_json(t_40);
tn_str * t_42 = tn_keep_ks(t_41, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 58,0 } };
tn_str * t_44 = tn_keep_str(((tn_str *)&s_43), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_44;
tn_arr * t_45 = v1->f3;
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 122641449045, t_46, t_45->len);
S_json_tree_Tree * t_47 = ((S_json_tree_Tree * *)t_45->p)[t_46];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree(v0, t_47);
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv1); tn_del_out(dr_35);
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 125,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 110,117,108,108,0 } };
tn_str * t_51 = tn_keep_str(((tn_str *)&s_50), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_51;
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
int64_t dr_21 = tn_del_in();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20); tn_del_round(dr_21);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_keep_str(((tn_str *)&s_22), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_23;
}
tn_arr * t_24 = v1->f3;
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 122641449035, t_25, t_24->len);
S_json_tree_Tree * t_26 = ((S_json_tree_Tree * *)t_24->p)[t_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree__2(v0, t_26);
}
tn_release(m_20); tn_del_round(dr_21);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 93,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_28;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 123,0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_30;
tn_arr * t_31 = v1->f3;
int32_t t_32 = t_31->len;
int32_t t_33 = t_32;
tn_side sv1; tn_side_enter(&sv1);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v3 = 0; v3 < t_33; v3++) { tn_release(m_34); tn_del_round(dr_35);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 44,0 } };
tn_str * t_37 = tn_keep_str(((tn_str *)&s_36), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_37;
}
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 122641449043, t_39, t_38->len);
tn_str * t_40 = ((tn_str * *)t_38->p)[t_39];
tn_str * t_41 = f_quote_json(t_40);
tn_str * t_42 = tn_keep_ks(t_41, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 58,0 } };
tn_str * t_44 = tn_keep_str(((tn_str *)&s_43), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_44;
tn_arr * t_45 = v1->f3;
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 122641449045, t_46, t_45->len);
S_json_tree_Tree * t_47 = ((S_json_tree_Tree * *)t_45->p)[t_46];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree__2(v0, t_47);
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv1); tn_del_out(dr_35);
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 125,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 110,117,108,108,0 } };
tn_str * t_51 = tn_keep_str(((tn_str *)&s_50), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_51;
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
int64_t dr_21 = tn_del_in();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20); tn_del_round(dr_21);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_keep_str(((tn_str *)&s_22), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_23;
}
tn_arr * t_24 = v1->f3;
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 122641449035, t_25, t_24->len);
S_json_tree_Tree * t_26 = ((S_json_tree_Tree * *)t_24->p)[t_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree__1(v0, t_26);
}
tn_release(m_20); tn_del_round(dr_21);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 93,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_28;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 123,0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_30;
tn_arr * t_31 = v1->f3;
int32_t t_32 = t_31->len;
int32_t t_33 = t_32;
tn_side sv1; tn_side_enter(&sv1);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v3 = 0; v3 < t_33; v3++) { tn_release(m_34); tn_del_round(dr_35);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 44,0 } };
tn_str * t_37 = tn_keep_str(((tn_str *)&s_36), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_37;
}
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 122641449043, t_39, t_38->len);
tn_str * t_40 = ((tn_str * *)t_38->p)[t_39];
tn_str * t_41 = f_quote_json(t_40);
tn_str * t_42 = tn_keep_ks(t_41, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 58,0 } };
tn_str * t_44 = tn_keep_str(((tn_str *)&s_43), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_44;
tn_arr * t_45 = v1->f3;
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 122641449045, t_46, t_45->len);
S_json_tree_Tree * t_47 = ((S_json_tree_Tree * *)t_45->p)[t_46];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree__1(v0, t_47);
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv1); tn_del_out(dr_35);
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 125,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 110,117,108,108,0 } };
tn_str * t_51 = tn_keep_str(((tn_str *)&s_50), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_51;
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
static S_json_tree_Tree * f_decimals_json_tree(double v0, int32_t v1) {
tn_str * t_1 = f_places_json_tree(v0, v1);
S_json_tree_Tree * t_2 = f_literal_json_tree(t_1);
return t_2;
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
tn_arr * t_21 = tn_del_arr_new(0, 2, 8, 5184, 122641449197);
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
static inline int32_t f_kind_view_ground(int32_t v0, uint8_t v1) {
uint8_t t_1 = ((v0 & 1) == 0);
if (t_1) {
t_1 = ((v0 & 2) != 0);
}
if (t_1) {
return 5;
}
if (v1) {
return 7;
}
if (((v0 & 1) == 0)) {
return 4;
}
if (((v0 & 16) != 0)) {
return 3;
}
if (((v0 & 8) != 0)) {
return 2;
}
if (((v0 & 2) != 0)) {
return 6;
}
int32_t t_2;
uint8_t t_3 = ((v0 & 4) != 0);
switch (t_3) {
case INT64_C(1):
{
t_2 = 1;
break;
}
default: {
t_2 = 0;
break;
}
}
return t_2;
}
static inline int32_t f__bit_mark_look(uint8_t v0) {
int32_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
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
static inline int32_t f__flag_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, tn_str * v2, int32_t v3) {
uint8_t t_1 = f_flag_view_fields(v1, v2, (v3 != 0));
int32_t t_2 = f__bit_mark_look(t_1);
return t_2;
}
static inline float f__number_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, tn_str * v2, float v3) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_part_view_fields(v1, v2);
uint8_t t_3 = v0->f1;
float t_4 = f_exact_view_fields(t_1, t_2, t_3, v3);
return t_4;
}
static E_46a2fb23 f__colour_of(S_mark_look_Reader * v0, S_game_rows_At v1) {
tn_arr * v2;
S_game_rows_Doc * t_1 = v0->f0;
tn_enum * t_2 = f_list_view_fields(t_1, v1, 3);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_caa9cd69_72 *)t_3)->f0;
#else
v2 = ((V_9cbc26ad_72 *)t_3)->f0;
#endif
S_game_rows_Doc * t_4 = v0->f0;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16341008461, t_5, v2->len);
S_game_rows_At t_6 = ((S_game_rows_At *)v2->p)[t_5];
uint8_t t_7 = v0->f1;
float t_8 = f_exact_view_fields(t_4, t_6, t_7, (0.0f));
S_game_rows_Doc * t_9 = v0->f0;
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16341008461, t_10, v2->len);
S_game_rows_At t_11 = ((S_game_rows_At *)v2->p)[t_10];
uint8_t t_12 = v0->f1;
float t_13 = f_exact_view_fields(t_9, t_11, t_12, (0.0f));
S_game_rows_Doc * t_14 = v0->f0;
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16341008461, t_15, v2->len);
S_game_rows_At t_16 = ((S_game_rows_At *)v2->p)[t_15];
uint8_t t_17 = v0->f1;
float t_18 = f_exact_view_fields(t_14, t_16, t_17, (0.0f));
return ((E_46a2fb23){ .tag = 0, .v0_0 = ((S_view_fields_Rgb){ .f0 = t_8, .f1 = t_13, .f2 = t_18 }) });
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
E_46a2fb23 t_19;
S_game_rows_Doc * t_20 = v0->f0;
uint8_t t_21 = f_is_text_view_fields(t_20, v1);
uint8_t t_22 = t_21;
switch (t_22) {
case INT64_C(1):
{
S_game_rows_Doc * t_23 = v0->f0;
int32_t t_24 = v1.f0;
tn_str * t_25 = f_text_of_game_rows(t_23, t_24);
E_46a2fb23 t_26 = f_hex_colour(t_25);
t_19 = t_26;
break;
}
default: {
t_19 = ((E_46a2fb23){ .tag = 1 });
break;
}
}
return t_19;
}
static inline S_view_fields_Rgb f__colour_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, tn_str * v2, S_view_fields_Rgb v3) {
S_view_fields_Rgb v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_view_fields_Rgb t_2;
S_game_rows_At t_3 = f_part_view_fields(v1, v2);
E_46a2fb23 t_4 = f__colour_of(v0, t_3);
E_46a2fb23 t_5 = t_4;
switch (t_5.tag) {
case INT64_C(0):
{
v4 = t_5.v0_0;
t_2 = v4;
break;
}
case INT64_C(1):
{
t_2 = v3;
break;
}
default: __builtin_unreachable();
}
S_view_fields_Rgb t_6 = t_2;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f__is_on_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, int32_t v2) {
int32_t v3;
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = v1->f1;
int32_t t_3 = f_kind_of_game_rows(t_1, t_2);
v3 = t_3;
if ((v3 == 0)) {
return v2;
}
int32_t t_4;
uint8_t t_5 = (v3 == 5);
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 101,110,97,98,108,101,100,0 } };
int32_t t_7 = f__flag_mark_look(v0, v1, ((tn_str *)&s_6), 1);
t_4 = t_7;
break;
}
default: {
uint8_t t_8 = (v3 != 1);
if (!t_8) {
S_game_rows_Doc * t_9 = v0->f0;
S_game_rows_At t_10 = v1->f1;
uint8_t t_11 = f_is_true_view_fields(t_9, t_10);
t_8 = t_11;
}
int32_t t_12 = f__bit_mark_look(t_8);
t_4 = t_12;
break;
}
}
return t_4;
}
static inline S_mark_look_TerritoryRow f__territory(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_TerritoryRow v2) {
S_mark_look_TerritoryRow v3;
void * v4;
S_view_fields_Rgb v5;
tn_arr * v6;
S_game_rows_At v7;
S_view_fields_Rgb v8;
S_game_rows_Object * v9;
int32_t v10;
S_view_fields_Rgb v11;
v3 = v2;
int32_t t_1 = v2.f0;
int32_t t_2 = f__is_on_mark_look(v0, v1, t_1);
v3.f0 = t_2;
S_game_rows_Doc * t_3 = v0->f0;
S_game_rows_At t_4 = v1->f1;
uint8_t t_5 = f_is_object_view_fields(t_3, t_4);
if ((!t_5)) {
return v3;
}
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 102,105,108,108,0 } };
float t_7 = v3.f1;
float t_8 = f__number_mark_look(v0, v1, ((tn_str *)&s_6), t_7);
v3.f1 = t_8;
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 98,111,114,100,101,114,0 } };
float t_10 = v3.f2;
float t_11 = f__number_mark_look(v0, v1, ((tn_str *)&s_9), t_10);
v3.f2 = t_11;
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 103,108,111,119,0 } };
float t_13 = v3.f3;
float t_14 = f__number_mark_look(v0, v1, ((tn_str *)&s_12), t_13);
v3.f3 = t_14;
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 112,117,108,115,101,0 } };
int32_t t_16 = v3.f4;
int32_t t_17 = f__flag_mark_look(v0, v1, ((tn_str *)&s_15), t_16);
v3.f4 = t_17;
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 115,109,111,111,116,104,0 } };
int32_t t_19 = v3.f5;
int32_t t_20 = f__flag_mark_look(v0, v1, ((tn_str *)&s_18), t_19);
v3.f5 = t_20;
static const struct { int32_t len; char d[11]; } s_21 = { 10, { 116,114,97,110,115,105,116,105,111,110,0 } };
float t_22 = v3.f6;
float t_23 = f__number_mark_look(v0, v1, ((tn_str *)&s_21), t_22);
float t_24 = f_within_view_fields(t_23, (0.0f), (2.0f));
v3.f6 = t_24;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 108,105,102,116,0 } };
float t_26 = v3.f7;
float t_27 = f__number_mark_look(v0, v1, ((tn_str *)&s_25), t_26);
float t_28 = f_within_view_fields(t_27, (0.0f), (2.0f));
v3.f7 = t_28;
static const struct { int32_t len; char d[9]; } s_29 = { 8, { 114,111,111,109,70,105,108,108,0 } };
float t_30 = v3.f8;
float t_31 = f__number_mark_look(v0, v1, ((tn_str *)&s_29), t_30);
v3.f8 = t_31;
void * t_32 = v0->f3;
v4 = t_32;
v5 = ((S_view_fields_Rgb){ .f0 = (-1.0f), .f1 = (-1.0f), .f2 = (-1.0f) });
S_game_rows_Doc * t_33 = v0->f0;
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 99,111,108,111,114,115,0 } };
S_game_rows_At t_35 = f_part_view_fields(v1, ((tn_str *)&s_34));
tn_enum * t_36 = f_list_view_fields(t_33, t_35, 0);
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_caa9cd69_72 *)t_37)->f0;
#else
v6 = ((V_9cbc26ad_72 *)t_37)->f0;
#endif
static const struct { int32_t len; char d[1]; } s_38 = { 0, { 0 } };
((void (*)(void *, int32_t, tn_str *, S_view_fields_Rgb))*(void **)v4)(v4, 0, ((tn_str *)&s_38), v5);
tn_arr * t_39 = v6;
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) {
v7 = ((S_game_rows_At *)t_39->p)[it_39];
static const struct { int32_t len; char d[1]; } s_40 = { 0, { 0 } };
S_view_fields_Rgb t_41;
E_46a2fb23 t_42 = f__colour_of(v0, v7);
E_46a2fb23 t_43 = t_42;
switch (t_43.tag) {
case INT64_C(0):
{
v8 = t_43.v0_0;
t_41 = v8;
break;
}
case INT64_C(1):
{
t_41 = v5;
break;
}
default: __builtin_unreachable();
}
((void (*)(void *, int32_t, tn_str *, S_view_fields_Rgb))*(void **)v4)(v4, 1, ((tn_str *)&s_40), t_41);
}


break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_game_rows_Doc * t_44 = v0->f0;
static const struct { int32_t len; char d[6]; } s_45 = { 5, { 114,111,111,109,115,0 } };
S_game_rows_At t_46 = f_part_view_fields(v1, ((tn_str *)&s_45));
S_game_rows_Object * t_47 = f_object_of(t_44, t_46);
v9 = t_47;
tn_arr * t_48 = v9->f1;
int32_t t_49 = t_48->len;
int32_t t_50 = t_49;
{
for (v10 = 0; v10 < t_50; v10++) {
tn_arr * t_51 = v9->f2;
int64_t t_52 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16341008493, t_52, t_51->len);
S_game_rows_At t_53 = ((S_game_rows_At *)t_51->p)[t_52];
E_46a2fb23 t_54 = f__colour_of(v0, t_53);
E_46a2fb23 t_55 = t_54;
switch (t_55.tag) {
case INT64_C(0):
{
v11 = t_55.v0_0;
S_game_rows_Doc * t_56 = v0->f0;
tn_arr * t_57 = v9->f1;
int64_t t_58 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16341008493, t_58, t_57->len);
int32_t t_59 = ((int32_t *)t_57->p)[t_58];
tn_str * t_60 = f_text_of_game_rows(t_56, t_59);
((void (*)(void *, int32_t, tn_str *, S_view_fields_Rgb))*(void **)v4)(v4, 2, t_60, v11);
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

tn_arr * t_61 = v0->f2;
int64_t t_62 = (int64_t)0;
static const struct { int32_t len; char d[8]; } s_63 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_arr * t_64 = v0->f2;
int64_t t_65 = (int64_t)0;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16341008494, t_65, t_64->len);
tn_str * t_66 = ((tn_str * *)t_64->p)[t_65];
tn_str * t_67 = f_word_view_fields(v1, ((tn_str *)&s_63), t_66);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16341008494, t_62, t_61->len);
((tn_str * *)t_61->p)[t_62] = t_67;
static const struct { int32_t len; char d[13]; } s_68 = { 12, { 116,101,120,116,117,114,101,83,99,97,108,101,0 } };
float t_69 = v3.f9;
float t_70 = f__number_mark_look(v0, v1, ((tn_str *)&s_68), t_69);
v3.f9 = t_70;
static const struct { int32_t len; char d[16]; } s_71 = { 15, { 116,101,120,116,117,114,101,83,116,114,101,110,103,116,104,0 } };
float t_72 = v3.f10;
float t_73 = f__number_mark_look(v0, v1, ((tn_str *)&s_71), t_72);
v3.f10 = t_73;
return v3;
}
static inline S_mark_look_DigRow f__dig(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_DigRow v2, tn_str * v3, tn_arr * v4) {
S_mark_look_DigRow v5;
S_game_rows_Object * v6;
int32_t v7;
S_game_rows_At v8;
tn_str * v9;
int32_t v10;
S_view_fields_Block * v11;
S_mark_look_DigKind v12;
int32_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v5 = v2;
int32_t t_1 = v2.f0;
int32_t t_2 = f__is_on_mark_look(v0, v1, t_1);
v5.f0 = t_2;
S_game_rows_Doc * t_3 = v0->f0;
S_game_rows_At t_4 = v1->f1;
uint8_t t_5 = f_is_object_view_fields(t_3, t_4);
if ((!t_5)) {
return v5;
}
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 104,101,105,103,104,116,0 } };
float t_7 = v5.f1;
float t_8 = f__number_mark_look(v0, v1, ((tn_str *)&s_6), t_7);
float t_9 = f_within_view_fields(t_8, (0.2f), (1.25f));
v5.f1 = t_9;
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 112,114,111,103,114,101,115,115,0 } };
int32_t t_11 = v5.f3;
int32_t t_12 = f__flag_mark_look(v0, v1, ((tn_str *)&s_10), t_11);
v5.f3 = t_12;
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 109,97,114,107,0 } };
S_view_fields_Rgb t_14 = v5.f2;
S_view_fields_Rgb t_15 = f__colour_mark_look(v0, v1, ((tn_str *)&s_13), t_14);
v5.f2 = t_15;
S_game_rows_Doc * t_16 = v0->f0;
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 107,105,110,100,115,0 } };
S_game_rows_At t_18 = f_part_view_fields(v1, ((tn_str *)&s_17));
S_game_rows_Object * t_19 = f_object_of(t_16, t_18);
v6 = t_19;
tn_arr * t_20 = v6->f1;
int32_t t_21 = t_20->len;
int32_t t_22 = t_21;
int64_t l_23 = v4->len; void *d_23 = (void *)v4->p;
int64_t l_24 = v3->len; void *d_24 = (void *)v3->d;
char *m_25 = tn_mark();
int64_t dr_26 = tn_del_in();
{
for (v7 = 0; v7 < t_22; v7++) { tn_release(m_25); tn_del_round(dr_26);
tn_arr * t_27 = v6->f2;
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16341008509, t_28, t_27->len);
S_game_rows_At t_29 = ((S_game_rows_At *)t_27->p)[t_28];
v8 = t_29;
S_game_rows_Doc * t_30 = v0->f0;
tn_arr * t_31 = v6->f1;
int64_t t_32 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16341008510, t_32, t_31->len);
int32_t t_33 = ((int32_t *)t_31->p)[t_32];
tn_str * t_34 = f_text_of_game_rows(t_30, t_33);
v9 = t_34;
int32_t t_35 = v9->len;
uint8_t t_36 = (t_35 != 1);
if (!t_36) {
S_game_rows_Doc * t_37 = v0->f0;
uint8_t t_38 = f_is_object_view_fields(t_37, v8);
t_36 = (!t_38);
}
if (t_36) {
continue;
}
v10 = 0;
for (;;) {
int32_t t_39 = v3->len;
uint8_t t_40 = (v10 < t_39);
if (t_40) {
int64_t t_41 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_24, 0)) tn_panic(1, 16341008513, t_41, l_24);
int32_t t_42 = (uint8_t)((char *)d_24)[t_41];
int64_t t_43 = (int64_t)0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v9->len, 0)) tn_panic(1, 16341008513, t_43, v9->len);
int32_t t_44 = (uint8_t)v9->d[t_43];
t_40 = (t_42 != t_44);
}
if (!t_40) break;
v10 = (v10 + 1);
}


int32_t t_45 = v4->len;
if ((v10 >= t_45)) {
continue;
}
S_game_rows_Doc * t_46 = v0->f0;
S_view_fields_Block * t_47 = f_open_view_fields(t_46, v8);
v11 = t_47;
int64_t t_48 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_23, 0)) tn_panic(1, 16341008516, t_48, l_23);
S_mark_look_DigKind t_49 = ((S_mark_look_DigKind *)d_23)[t_48];
v12 = t_49;
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 114,111,99,107,0 } };
S_view_fields_Rgb t_51 = v12.f0;
S_view_fields_Rgb t_52 = f__colour_mark_look(v0, v11, ((tn_str *)&s_50), t_51);
v12.f0 = t_52;
static const struct { int32_t len; char d[5]; } s_53 = { 4, { 118,101,105,110,0 } };
S_view_fields_Rgb t_54 = v12.f1;
S_view_fields_Rgb t_55 = f__colour_mark_look(v0, v11, ((tn_str *)&s_53), t_54);
v12.f1 = t_55;
static const struct { int32_t len; char d[6]; } s_56 = { 5, { 112,108,97,105,110,0 } };
static const struct { int32_t len; char d[5]; } s_57 = { 4, { 118,101,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_58 = { 3, { 103,101,109,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_59 = tn_arr_new(3, 8, 16341008519);
#else
tn_arr * t_59 = tn_arr_new(3, 4, 16341008519);
#endif
((tn_str * *)t_59->p)[0] = ((tn_str *)&s_56);
((tn_str * *)t_59->p)[1] = ((tn_str *)&s_57);
((tn_str * *)t_59->p)[2] = ((tn_str *)&s_58);
static const struct { int32_t len; char d[6]; } s_60 = { 5, { 115,116,121,108,101,0 } };
static const struct { int32_t len; char d[1]; } s_61 = { 0, { 0 } };
tn_str * t_62 = f_word_view_fields(v11, ((tn_str *)&s_60), ((tn_str *)&s_61));
int32_t t_63 = (int32_t)tn_index_str(t_59, (int64_t)t_62);
v13 = t_63;
if ((v13 >= 0)) {
v12.f2 = v13;
}
static const struct { int32_t len; char d[5]; } s_64 = { 4, { 103,108,111,119,0 } };
float t_65 = v12.f3;
float t_66 = f__number_mark_look(v0, v11, ((tn_str *)&s_64), t_65);
v12.f3 = t_66;
int64_t t_67 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_23, 0)) tn_panic(1, 16341008522, t_67, l_23);
((S_mark_look_DigKind *)d_23)[t_67] = v12;
}
tn_release(m_25); tn_del_round(dr_26);
}
 tn_del_out(dr_26);
return v5;
}
static inline float f__scale_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, float v2) {
static const struct { int32_t len; char d[13]; } s_1 = { 12, { 116,101,120,116,117,114,101,83,99,97,108,101,0 } };
float t_2 = f__number_mark_look(v0, v1, ((tn_str *)&s_1), v2);
float t_3 = tn_max_f32((0.05f), t_2);
return t_3;
}
static inline S_mark_look_LaneRow f__lanes_mark_look(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_LaneRow v2) {
S_mark_look_LaneRow v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = v2;
int32_t t_1 = v2.f0;
int32_t t_2 = f__is_on_mark_look(v0, v1, t_1);
v3.f0 = t_2;
S_game_rows_Doc * t_3 = v0->f0;
S_game_rows_At t_4 = v1->f1;
uint8_t t_5 = f_is_object_view_fields(t_3, t_4);
if ((!t_5)) {
return v3;
}
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 99,111,108,111,114,0 } };
S_view_fields_Rgb t_7 = v3.f1;
S_view_fields_Rgb t_8 = f__colour_mark_look(v0, v1, ((tn_str *)&s_6), t_7);
v3.f1 = t_8;
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 101,100,103,101,0 } };
S_view_fields_Rgb t_10 = v3.f2;
S_view_fields_Rgb t_11 = f__colour_mark_look(v0, v1, ((tn_str *)&s_9), t_10);
v3.f2 = t_11;
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 97,108,112,104,97,0 } };
float t_13 = v3.f3;
float t_14 = f__number_mark_look(v0, v1, ((tn_str *)&s_12), t_13);
v3.f3 = t_14;
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 119,105,100,116,104,0 } };
float t_16 = v3.f4;
float t_17 = f__number_mark_look(v0, v1, ((tn_str *)&s_15), t_16);
v3.f4 = t_17;
static const struct { int32_t len; char d[10]; } s_18 = { 9, { 115,105,100,101,76,97,110,101,115,0 } };
int32_t t_19 = v3.f5;
int32_t t_20 = f__flag_mark_look(v0, v1, ((tn_str *)&s_18), t_19);
v3.f5 = t_20;
static const struct { int32_t len; char d[4]; } s_21 = { 3, { 97,108,108,0 } };
int32_t t_22 = v3.f6;
int32_t t_23 = f__flag_mark_look(v0, v1, ((tn_str *)&s_21), t_22);
v3.f6 = t_23;
tn_arr * t_24 = v0->f2;
int64_t t_25 = (int64_t)1;
static const struct { int32_t len; char d[8]; } s_26 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16341008539, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
tn_str * t_30 = f_word_view_fields(v1, ((tn_str *)&s_26), t_29);
tn_str * t_31 = tn_keep_ks(t_30, ks);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16341008539, t_25, t_24->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(((tn_str * *)t_24->p)[t_25]), D); }
((tn_str * *)t_24->p)[t_25] = t_31;
float t_32 = v3.f7;
float t_33 = f__scale_mark_look(v0, v1, t_32);
v3.f7 = t_33;
static const struct { int32_t len; char d[16]; } s_34 = { 15, { 116,101,120,116,117,114,101,83,116,114,101,110,103,116,104,0 } };
float t_35 = v3.f8;
float t_36 = f__number_mark_look(v0, v1, ((tn_str *)&s_34), t_35);
v3.f8 = t_36;
return v3;
}
static inline S_mark_look_RoadRow f__roads(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_RoadRow v2) {
S_mark_look_RoadRow v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = v2;
int32_t t_1 = v2.f0;
int32_t t_2 = f__is_on_mark_look(v0, v1, t_1);
v3.f0 = t_2;
S_game_rows_Doc * t_3 = v0->f0;
S_game_rows_At t_4 = v1->f1;
uint8_t t_5 = f_is_object_view_fields(t_3, t_4);
if ((!t_5)) {
return v3;
}
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 99,111,108,111,114,0 } };
S_view_fields_Rgb t_7 = v3.f1;
S_view_fields_Rgb t_8 = f__colour_mark_look(v0, v1, ((tn_str *)&s_6), t_7);
v3.f1 = t_8;
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 101,100,103,101,0 } };
S_view_fields_Rgb t_10 = v3.f2;
S_view_fields_Rgb t_11 = f__colour_mark_look(v0, v1, ((tn_str *)&s_9), t_10);
v3.f2 = t_11;
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 119,105,100,116,104,0 } };
float t_13 = v3.f3;
float t_14 = f__number_mark_look(v0, v1, ((tn_str *)&s_12), t_13);
float t_15 = f_within_view_fields(t_14, (0.2f), (1.0f));
v3.f3 = t_15;
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 97,108,112,104,97,0 } };
float t_17 = v3.f4;
float t_18 = f__number_mark_look(v0, v1, ((tn_str *)&s_16), t_17);
v3.f4 = t_18;
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 99,111,98,98,108,101,115,0 } };
int32_t t_20 = v3.f5;
int32_t t_21 = f__flag_mark_look(v0, v1, ((tn_str *)&s_19), t_20);
v3.f5 = t_21;
tn_arr * t_22 = v0->f2;
int64_t t_23 = (int64_t)2;
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_arr * t_25 = v0->f2;
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16341008554, t_26, t_25->len);
tn_str * t_27 = ((tn_str * *)t_25->p)[t_26];
tn_str * t_28 = f_word_view_fields(v1, ((tn_str *)&s_24), t_27);
tn_str * t_29 = tn_keep_ks(t_28, ks);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16341008554, t_23, t_22->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(((tn_str * *)t_22->p)[t_23]), D); }
((tn_str * *)t_22->p)[t_23] = t_29;
float t_30 = v3.f6;
float t_31 = f__scale_mark_look(v0, v1, t_30);
v3.f6 = t_31;
static const struct { int32_t len; char d[16]; } s_32 = { 15, { 116,101,120,116,117,114,101,83,116,114,101,110,103,116,104,0 } };
float t_33 = v3.f7;
float t_34 = f__number_mark_look(v0, v1, ((tn_str *)&s_32), t_33);
v3.f7 = t_34;
return v3;
}
static inline S_mark_look_ConcreteRow f__concrete(S_mark_look_Reader * v0, S_view_fields_Block * v1, S_mark_look_ConcreteRow v2) {
S_mark_look_ConcreteRow v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = v2;
int32_t t_1 = v2.f0;
int32_t t_2 = f__is_on_mark_look(v0, v1, t_1);
v3.f0 = t_2;
S_game_rows_Doc * t_3 = v0->f0;
S_game_rows_At t_4 = v1->f1;
uint8_t t_5 = f_is_object_view_fields(t_3, t_4);
if ((!t_5)) {
return v3;
}
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 99,111,108,111,114,0 } };
S_view_fields_Rgb t_7 = v3.f1;
S_view_fields_Rgb t_8 = f__colour_mark_look(v0, v1, ((tn_str *)&s_6), t_7);
v3.f1 = t_8;
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 115,101,97,109,0 } };
S_view_fields_Rgb t_10 = v3.f2;
S_view_fields_Rgb t_11 = f__colour_mark_look(v0, v1, ((tn_str *)&s_9), t_10);
v3.f2 = t_11;
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 97,108,112,104,97,0 } };
float t_13 = v3.f3;
float t_14 = f__number_mark_look(v0, v1, ((tn_str *)&s_12), t_13);
v3.f3 = t_14;
tn_arr * t_15 = v0->f2;
int64_t t_16 = (int64_t)3;
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_arr * t_18 = v0->f2;
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16341008567, t_19, t_18->len);
tn_str * t_20 = ((tn_str * *)t_18->p)[t_19];
tn_str * t_21 = f_word_view_fields(v1, ((tn_str *)&s_17), t_20);
tn_str * t_22 = tn_keep_ks(t_21, ks);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16341008567, t_16, t_15->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(((tn_str * *)t_15->p)[t_16]), D); }
((tn_str * *)t_15->p)[t_16] = t_22;
float t_23 = v3.f4;
float t_24 = f__scale_mark_look(v0, v1, t_23);
v3.f4 = t_24;
static const struct { int32_t len; char d[16]; } s_25 = { 15, { 116,101,120,116,117,114,101,83,116,114,101,110,103,116,104,0 } };
float t_26 = v3.f5;
float t_27 = f__number_mark_look(v0, v1, ((tn_str *)&s_25), t_26);
v3.f5 = t_27;
return v3;
}
static tn_arr * f_read_mark_look(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_arr * v3, S_game_rows_Doc * v4, uint8_t v5, void * v6) {
tn_arr * v7;
tn_str * v8;
S_view_fields_Block * v9;
S_mark_look_Reader * v10;
S_mark_look_MarkRow v11;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 16341008575);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 16341008575);
#endif
v7 = t_1;
tn_arr * t_2 = v3;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v8 = ((tn_str * *)t_2->p)[it_2];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_str * *)v7->p)[v7->len++] = v8;
}


S_view_fields_Block * t_3 = f_open_view_fields(v4, ((S_game_rows_At){ .f0 = 0 }));
v9 = t_3;
S_game_rows_At t_4 = v9->f1;
uint8_t t_5 = f_is_object_view_fields(v4, t_4);
if ((!t_5)) {
return v7;
}
S_mark_look_Reader * t_6 = tn_alloc(sizeof(S_mark_look_Reader));
t_6->f0 = v4;
t_6->f1 = v5;
t_6->f2 = v7;
t_6->f3 = v6;
v10 = t_6;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16341008580, t_7, v0->len);
S_mark_look_MarkRow t_8 = ((S_mark_look_MarkRow *)v0->p)[t_7];
v11 = t_8;
static const struct { int32_t len; char d[10]; } s_9 = { 9, { 116,101,114,114,105,116,111,114,121,0 } };
S_view_fields_Block * t_10 = f_below_view_fields(v9, ((tn_str *)&s_9));
S_mark_look_TerritoryRow t_11 = v11.f0;
S_mark_look_TerritoryRow t_12 = f__territory(v10, t_10, t_11);
v11.f0 = t_12;
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 100,105,103,0 } };
S_view_fields_Block * t_14 = f_below_view_fields(v9, ((tn_str *)&s_13));
S_mark_look_DigRow t_15 = v11.f1;
S_mark_look_DigRow t_16 = f__dig(v10, t_14, t_15, v2, v1);
v11.f1 = t_16;
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 108,97,110,101,115,0 } };
S_view_fields_Block * t_18 = f_below_view_fields(v9, ((tn_str *)&s_17));
S_mark_look_LaneRow t_19 = v11.f2;
S_mark_look_LaneRow t_20 = f__lanes_mark_look(v10, t_18, t_19);
v11.f2 = t_20;
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 114,111,97,100,115,0 } };
S_view_fields_Block * t_22 = f_below_view_fields(v9, ((tn_str *)&s_21));
S_mark_look_RoadRow t_23 = v11.f3;
S_mark_look_RoadRow t_24 = f__roads(v10, t_22, t_23);
v11.f3 = t_24;
static const struct { int32_t len; char d[9]; } s_25 = { 8, { 99,111,110,99,114,101,116,101,0 } };
S_view_fields_Block * t_26 = f_below_view_fields(v9, ((tn_str *)&s_25));
S_mark_look_ConcreteRow t_27 = v11.f4;
S_mark_look_ConcreteRow t_28 = f__concrete(v10, t_26, t_27);
v11.f4 = t_28;
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 16341008586, t_29, v0->len);
((S_mark_look_MarkRow *)v0->p)[t_29] = v11;
return v7;
}
static inline S_view_fields_Rgb f__colour_planet_file(S_game_rows_Doc * v0, S_game_rows_At v1, S_view_fields_Rgb v2) {
S_view_fields_Rgb v3;
float v4;
S_view_fields_Rgb t_1 = f_colour_at_view_fields(v0, v1, v2);
v3 = t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 != 4);
if (!t_3) {
int32_t t_4 = f_size_of_game_rows(v0, v1);
t_3 = (t_4 < 3);
}
uint8_t t_5 = t_3;
if (!t_5) {
float t_6 = v3.f0;
uint8_t t_7 = (t_6 <= (1.0f));
if (t_7) {
float t_8 = v3.f1;
t_7 = (t_8 <= (1.0f));
}
uint8_t t_9 = t_7;
if (t_9) {
float t_10 = v3.f2;
t_9 = (t_10 <= (1.0f));
}
t_5 = t_9;
}
if (t_5) {
return v3;
}
v4 = ((1.0f) / (255.0f));
float t_11 = v3.f0;
float t_12 = v3.f1;
float t_13 = v3.f2;
return ((S_view_fields_Rgb){ .f0 = (t_11 * v4), .f1 = (t_12 * v4), .f2 = (t_13 * v4) });
}
static tn_enum * f__whole_planet_file(S_view_fields_Block * v0, tn_str * v1, int64_t v2, int64_t v3, int64_t v4) {
tn_str * v5;
int64_t v6;
int64_t t_1;
S_game_rows_Doc * t_2 = v0->f0;
S_game_rows_At t_3 = f_part_view_fields(v0, v1);
tn_enum * t_4 = f_whole_at_data_fields(t_2, t_3, v2);
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
v6 = ((V_ccf3b86e *)t_5)->f0;
t_1 = v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_20 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_11));
#else
v5 = ((V_ea9277c9_20 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_6)->f0 = v5;
#else
((V_ea9277c9_11 *)t_6)->f0 = v5;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int64_t t_7 = v3 > t_1 ? v3 : t_1;
int64_t t_8 = v4 < t_7 ? v4 : t_7;
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 16357785640, t_8, 4);
tn_enum * t_9 = tn_alloc(sizeof(V_c7488975));
t_9->tag = 0;
((V_c7488975 *)t_9)->f0 = ((int32_t)t_8);
return t_9;
}
static inline int64_t f_detail_count(int32_t v0, int32_t v1) {
int64_t t_1 = (INT64_C(6) * ((((int64_t)((int64_t)v0)) * ((int64_t)v1)) + INT64_C(1))) * ((((int64_t)((int64_t)v0)) * ((int64_t)v1)) + INT64_C(1));
return t_1;
}
static tn_str * f_detail_fault_planet_file(int64_t v0, int32_t v1, int32_t v2) {
int64_t v3;
int64_t t_1 = f_detail_count(v1, v2);
v3 = (t_1 * INT64_C(2));
tn_str * t_2;
uint8_t t_3 = (v0 == v3);
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
t_2 = ((tn_str *)&s_4);
break;
}
default: {
static const struct { int32_t len; char d[26]; } s_5 = { 25, { 116,101,114,114,97,105,110,46,100,101,116,97,105,108,58,32,101,120,112,101,99,116,101,100,32,0 } };
_Alignas(8) char b_6[72];
tn_str * t_7 = tn_str_int_at(b_6, v3);
static const struct { int32_t len; char d[46]; } s_8 = { 45, { 32,98,121,116,101,115,32,40,54,32,42,32,40,102,97,99,101,83,105,122,101,42,115,99,97,108,101,43,49,41,94,50,32,105,110,116,49,54,41,44,32,103,111,116,32,0 } };
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, v0);
tn_str * t_11 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), t_7, ((tn_str *)&s_8), t_10 }, 4);
t_2 = t_11;
break;
}
}
return t_2;
}
static tn_enum * f__body_planet_file(S_view_fields_Block * v0, tn_str * v1, void * v2) {
S_game_rows_Doc * v3;
tn_str * v4;
int32_t v5;
float v6;
float v7;
S_view_fields_Rgb v8;
S_planet_file_PlanetRow v9;
tn_str * v10;
int32_t v11;
S_view_fields_Block * v12;
S_view_fields_Block * v13;
S_view_fields_Block * v14;
S_view_fields_Block * v15;
S_view_fields_Block * v16;
S_game_rows_At v17;
int32_t v18;
int32_t v19;
tn_str * v20;
S_view_fields_Block * v21;
tn_str * v22;
int32_t v23;
S_view_fields_Block * v24;
tn_str * v25;
int32_t v26;
S_game_rows_At v27;
S_game_data_TextSpot v28;
tn_str * v29;
int32_t v30;
int32_t v31;
S_game_rows_Doc * t_1 = v0->f0;
v3 = t_1;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 107,105,110,100,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 112,108,97,110,101,116,0 } };
tn_str * t_4 = f_word_view_fields(v0, ((tn_str *)&s_2), ((tn_str *)&s_3));
v4 = t_4;
int32_t t_5;
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 115,116,97,114,0 } };
uint8_t t_7 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_6)));
switch (t_7) {
case INT64_C(1):
{
t_5 = 3;
break;
}
default: {
int32_t t_8;
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 109,111,111,110,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
t_8 = 2;
break;
}
default: {
int32_t t_11;
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 112,108,97,110,101,0 } };
uint8_t t_13 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_12)));
switch (t_13) {
case INT64_C(1):
{
t_11 = 0;
break;
}
default: {
t_11 = 1;
break;
}
}
t_8 = t_11;
break;
}
}
t_5 = t_8;
break;
}
}
v5 = t_5;
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 114,97,100,105,117,115,0 } };
float t_15 = f_number_view_fields(v0, ((tn_str *)&s_14), (32.0f));
float t_16 = tn_max_f32((1.0f), t_15);
v6 = t_16;
v7 = (0.7f);
v8 = ((S_view_fields_Rgb){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f) });
static const struct { int32_t len; char d[14]; } s_17 = { 13, { 111,114,98,105,116,65,108,116,105,116,117,100,101,0 } };
float t_18 = f_number_view_fields(v0, ((tn_str *)&s_17), (v6 * (0.15f)));
S_view_fields_Rgb t_19;
uint8_t t_20 = (v5 == 3);
switch (t_20) {
case INT64_C(1):
{
t_19 = ((S_view_fields_Rgb){ .f0 = (1.0f), .f1 = (0.86f), .f2 = (0.63f) });
break;
}
default: {
t_19 = ((S_view_fields_Rgb){ .f0 = v7, .f1 = v7, .f2 = v7 });
break;
}
}
float t_21;
uint8_t t_22 = (v5 == 1);
switch (t_22) {
case INT64_C(1):
{
t_21 = (0.22f);
break;
}
default: {
t_21 = (0.0f);
break;
}
}
S_planet_file_PlanetRow t_23 = (S_planet_file_PlanetRow){ .f0 = v5, .f1 = 0, .f2 = (-1), .f3 = v6, .f4 = (-1000000000.0f), .f5 = t_18, .f6 = (0.0f), .f7 = (0.0f), .f8 = (0.0f), .f9 = v8, .f10 = t_19, .f11 = 0, .f12 = ((S_view_fields_Rgb){ .f0 = (0.45f), .f1 = (0.65f), .f2 = (1.0f) }), .f13 = (0.06f), .f14 = t_21, .f15 = (0.06f), .f16 = (-1), .f17 = 0, .f18 = (-1.0f), .f19 = (-1.0f), .f20 = 0, .f21 = (-1), .f22 = (-1) };
v9 = t_23;
if ((v5 != 3)) {
int32_t t_24;
static const struct { int32_t len; char d[9]; } s_25 = { 8, { 102,97,99,101,83,105,122,101,0 } };
tn_enum * t_26 = f__whole_planet_file(v0, ((tn_str *)&s_25), INT64_C(0), INT64_C(0), INT64_C(1024));
tn_enum * t_27 = t_26;
switch (t_27->tag) {
case INT64_C(0):
{
v11 = ((V_c7488975 *)t_27)->f0;
t_24 = v11;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_11 *)t_27)->f0;
tn_enum * t_28 = tn_alloc(sizeof(V_93a359bc_281));
#else
v10 = ((V_ea9277c9_11 *)t_27)->f0;
tn_enum * t_28 = tn_alloc(sizeof(V_ea9277c9_281));
#endif
t_28->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_281 *)t_28)->f0 = v10;
#else
((V_ea9277c9_281 *)t_28)->f0 = v10;
#endif
return t_28;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v9.f1 = t_24;
}
static const struct { int32_t len; char d[9]; } s_29 = { 8, { 115,101,97,76,101,118,101,108,0 } };
uint8_t t_30 = f_has_view_fields(v0, ((tn_str *)&s_29));
if (t_30) {
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 115,101,97,76,101,118,101,108,0 } };
float t_32 = f_number_view_fields(v0, ((tn_str *)&s_31), (0.0f));
v9.f4 = t_32;
}
char *m_33 = tn_mark();
int64_t dr_34 = tn_del_in();
{
for (v30 = 0; v30 < 1; v30++) { tn_release(m_33); tn_del_round(dr_34);
static const struct { int32_t len; char d[6]; } s_35 = { 5, { 111,114,98,105,116,0 } };
S_view_fields_Block * t_36 = f_below_view_fields(v0, ((tn_str *)&s_35));
v12 = t_36;
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 114,97,100,105,117,115,0 } };
float t_38 = f_number_view_fields(v12, ((tn_str *)&s_37), (0.0f));
v9.f6 = t_38;
static const struct { int32_t len; char d[7]; } s_39 = { 6, { 112,101,114,105,111,100,0 } };
float t_40 = f_number_view_fields(v12, ((tn_str *)&s_39), (0.0f));
v9.f7 = t_40;
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 112,104,97,115,101,0 } };
float t_42 = f_number_view_fields(v12, ((tn_str *)&s_41), (0.0f));
v9.f8 = t_42;
static const struct { int32_t len; char d[4]; } s_43 = { 3, { 112,111,115,0 } };
S_view_fields_Rgb t_44 = v9.f9;
S_view_fields_Rgb t_45 = f_colour_view_fields(v0, ((tn_str *)&s_43), t_44);
v9.f9 = t_45;
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 118,105,115,117,97,108,0 } };
S_view_fields_Block * t_47 = f_below_view_fields(v0, ((tn_str *)&s_46));
v13 = t_47;
static const struct { int32_t len; char d[6]; } s_48 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_49 = f_part_view_fields(v13, ((tn_str *)&s_48));
S_view_fields_Rgb t_50 = v9.f10;
S_view_fields_Rgb t_51 = f__colour_planet_file(v3, t_49, t_50);
v9.f10 = t_51;
static const struct { int32_t len; char d[11]; } s_52 = { 10, { 97,116,109,111,115,112,104,101,114,101,0 } };
S_view_fields_Block * t_53 = f_below_view_fields(v13, ((tn_str *)&s_52));
v14 = t_53;
S_game_rows_At t_54 = v14->f1;
uint8_t t_55 = f_is_object_view_fields(v3, t_54);
uint8_t t_56 = t_55;
if (!t_56) {
S_game_rows_At t_57 = v14->f1;
uint8_t t_58 = f_is_true_view_fields(v3, t_57);
t_56 = t_58;
}
if (t_56) {
v9.f11 = 1;
static const struct { int32_t len; char d[6]; } s_59 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_60 = f_part_view_fields(v14, ((tn_str *)&s_59));
S_view_fields_Rgb t_61 = v9.f12;
S_view_fields_Rgb t_62 = f__colour_planet_file(v3, t_60, t_61);
v9.f12 = t_62;
static const struct { int32_t len; char d[7]; } s_63 = { 6, { 104,101,105,103,104,116,0 } };
float t_64 = v9.f13;
float t_65 = f_number_view_fields(v14, ((tn_str *)&s_63), t_64);
float t_66 = f_within_view_fields(t_65, (0.005f), (0.5f));
v9.f13 = t_66;
} else {
int32_t t_67 = v14->f1.f0;
uint8_t t_68 = (t_67 < 0);
if (t_68) {
t_68 = (v5 == 1);
}
if (t_68) {
v9.f11 = 1;
}
}
static const struct { int32_t len; char d[6]; } s_69 = { 5, { 102,108,111,114,97,0 } };
S_view_fields_Block * t_70 = f_below_view_fields(v13, ((tn_str *)&s_69));
v15 = t_70;
S_game_rows_At t_71 = v15->f1;
int32_t t_72 = f_kind_of_game_rows(v3, t_71);
if ((t_72 == 1)) {
float t_73;
S_game_rows_At t_74 = v15->f1;
uint8_t t_75 = f_is_true_view_fields(v3, t_74);
uint8_t t_76 = t_75;
switch (t_76) {
case INT64_C(1):
{
t_73 = (0.22f);
break;
}
default: {
t_73 = (0.0f);
break;
}
}
v9.f14 = t_73;
} else {
S_game_rows_At t_77 = v15->f1;
uint8_t t_78 = f_is_object_view_fields(v3, t_77);
if (t_78) {
static const struct { int32_t len; char d[8]; } s_79 = { 7, { 100,101,110,115,105,116,121,0 } };
float t_80 = f_number_view_fields(v15, ((tn_str *)&s_79), (0.22f));
float t_81 = f_within_view_fields(t_80, (0.0f), (1.0f));
v9.f14 = t_81;
static const struct { int32_t len; char d[6]; } s_82 = { 5, { 115,99,97,108,101,0 } };
float t_83 = v9.f15;
float t_84 = f_number_view_fields(v15, ((tn_str *)&s_82), t_83);
float t_85 = f_within_view_fields(t_84, (0.001f), (10.0f));
v9.f15 = t_85;
}
}
}
tn_release(m_33); tn_del_round(dr_34);
}
 tn_del_out(dr_34);
int32_t t_86 = v9.f1;
if ((t_86 == 0)) {
tn_enum * t_87 = tn_alloc(sizeof(V_07c84485));
t_87->tag = 0;
((V_07c84485 *)t_87)->f0 = v9;
return t_87;
}
static const struct { int32_t len; char d[8]; } s_88 = { 7, { 116,101,114,114,97,105,110,0 } };
S_view_fields_Block * t_89 = f_below_view_fields(v0, ((tn_str *)&s_88));
v16 = t_89;
int32_t t_90 = v16->f1.f0;
v9.f21 = t_90;
static const struct { int32_t len; char d[8]; } s_91 = { 7, { 99,111,114,110,101,114,115,0 } };
S_game_rows_At t_92 = f_part_view_fields(v16, ((tn_str *)&s_91));
v17 = t_92;
int32_t t_93;
int32_t t_94 = f_kind_of_game_rows(v3, v17);
uint8_t t_95 = (t_94 == 4);
switch (t_95) {
case INT64_C(1):
{
int32_t t_96 = f_size_of_game_rows(v3, v17);
t_93 = t_96;
break;
}
default: {
t_93 = 0;
break;
}
}
v18 = t_93;
int32_t t_97 = v9.f1;
int32_t t_98; if (__builtin_expect(__builtin_add_overflow(t_97, 1, &t_98), 0)) tn_panic(217, 16357785691, 0, 0);
int32_t t_99; if (__builtin_expect(__builtin_mul_overflow(6, t_98, &t_99), 0)) tn_panic(217, 16357785691, 0, 0);
int32_t t_100 = v9.f1;
int32_t t_101; if (__builtin_expect(__builtin_add_overflow(t_100, 1, &t_101), 0)) tn_panic(217, 16357785691, 0, 0);
int32_t t_102; if (__builtin_expect(__builtin_mul_overflow(t_99, t_101, &t_102), 0)) tn_panic(217, 16357785691, 0, 0);
v19 = t_102;
uint8_t t_103 = (v18 > 0);
if (t_103) {
t_103 = (v18 != v19);
}
if (t_103) {
static const struct { int32_t len; char d[14]; } s_104 = { 13, { 119,111,114,108,100,58,32,98,111,100,121,32,39,0 } };
static const struct { int32_t len; char d[24]; } s_105 = { 23, { 39,58,32,116,101,114,114,97,105,110,46,99,111,114,110,101,114,115,32,104,97,115,32,0 } };
_Alignas(8) char b_106[72];
tn_str * t_107 = tn_str_int_at(b_106, v18);
static const struct { int32_t len; char d[19]; } s_108 = { 18, { 32,118,97,108,117,101,115,44,32,101,120,112,101,99,116,101,100,32,0 } };
_Alignas(8) char b_109[72];
tn_str * t_110 = tn_str_int_at(b_109, v19);
tn_str * t_111 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_104), v1, ((tn_str *)&s_105), t_107, ((tn_str *)&s_108), t_110 }, 6);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_111);
}
char *m_112 = tn_mark();
int64_t dr_113 = tn_del_in();
{
for (v31 = 0; v31 < 1; v31++) { tn_release(m_112); tn_del_round(dr_113);
static const struct { int32_t len; char d[6]; } s_114 = { 5, { 115,116,121,108,101,0 } };
static const struct { int32_t len; char d[1]; } s_115 = { 0, { 0 } };
tn_str * t_116 = f_word_view_fields(v16, ((tn_str *)&s_114), ((tn_str *)&s_115));
v20 = t_116;
int32_t t_117;
static const struct { int32_t len; char d[7]; } s_118 = { 6, { 115,109,111,111,116,104,0 } };
uint8_t t_119 = ((uint8_t)tn_streq(v20, ((tn_str *)&s_118)));
switch (t_119) {
case INT64_C(1):
{
t_117 = 1;
break;
}
default: {
int32_t t_120;
static const struct { int32_t len; char d[8]; } s_121 = { 7, { 99,108,97,115,115,105,99,0 } };
uint8_t t_122 = ((uint8_t)tn_streq(v20, ((tn_str *)&s_121)));
switch (t_122) {
case INT64_C(1):
{
t_120 = 0;
break;
}
default: {
t_120 = (-1);
break;
}
}
t_117 = t_120;
break;
}
}
v9.f16 = t_117;
}
tn_release(m_112); tn_del_round(dr_113);
}
 tn_del_out(dr_113);
static const struct { int32_t len; char d[11]; } s_123 = { 10, { 100,101,116,97,105,108,76,111,111,107,0 } };
S_view_fields_Block * t_124 = f_below_view_fields(v16, ((tn_str *)&s_123));
v21 = t_124;
S_game_rows_At t_125 = v21->f1;
uint8_t t_126 = f_is_object_view_fields(v3, t_125);
if (t_126) {
int32_t t_127;
static const struct { int32_t len; char d[6]; } s_128 = { 5, { 115,99,97,108,101,0 } };
tn_enum * t_129 = f__whole_planet_file(v21, ((tn_str *)&s_128), INT64_C(0), INT64_C(0), INT64_C(16));
tn_enum * t_130 = t_129;
switch (t_130->tag) {
case INT64_C(0):
{
v23 = ((V_c7488975 *)t_130)->f0;
t_127 = v23;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v22 = ((V_93a359bc_11 *)t_130)->f0;
tn_enum * t_131 = tn_alloc(sizeof(V_93a359bc_281));
#else
v22 = ((V_ea9277c9_11 *)t_130)->f0;
tn_enum * t_131 = tn_alloc(sizeof(V_ea9277c9_281));
#endif
t_131->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_281 *)t_131)->f0 = v22;
#else
((V_ea9277c9_281 *)t_131)->f0 = v22;
#endif
return t_131;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v9.f17 = t_127;
static const struct { int32_t len; char d[10]; } s_132 = { 9, { 114,111,117,103,104,110,101,115,115,0 } };
float t_133 = f_number_view_fields(v21, ((tn_str *)&s_132), (-1.0f));
v9.f18 = t_133;
static const struct { int32_t len; char d[8]; } s_134 = { 7, { 99,114,97,116,101,114,115,0 } };
float t_135 = f_number_view_fields(v21, ((tn_str *)&s_134), (-1.0f));
v9.f19 = t_135;
}
static const struct { int32_t len; char d[7]; } s_136 = { 6, { 100,101,116,97,105,108,0 } };
S_view_fields_Block * t_137 = f_below_view_fields(v16, ((tn_str *)&s_136));
v24 = t_137;
S_game_rows_At t_138 = v24->f1;
uint8_t t_139 = f_is_object_view_fields(v3, t_138);
if (t_139) {
int32_t t_140;
static const struct { int32_t len; char d[6]; } s_141 = { 5, { 115,99,97,108,101,0 } };
tn_enum * t_142 = f__whole_planet_file(v24, ((tn_str *)&s_141), INT64_C(4), INT64_C(1), INT64_C(16));
tn_enum * t_143 = t_142;
switch (t_143->tag) {
case INT64_C(0):
{
v26 = ((V_c7488975 *)t_143)->f0;
t_140 = v26;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v25 = ((V_93a359bc_11 *)t_143)->f0;
tn_enum * t_144 = tn_alloc(sizeof(V_93a359bc_281));
#else
v25 = ((V_ea9277c9_11 *)t_143)->f0;
tn_enum * t_144 = tn_alloc(sizeof(V_ea9277c9_281));
#endif
t_144->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_281 *)t_144)->f0 = v25;
#else
((V_ea9277c9_281 *)t_144)->f0 = v25;
#endif
return t_144;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v9.f20 = t_140;
static const struct { int32_t len; char d[5]; } s_145 = { 4, { 98,108,111,98,0 } };
S_game_rows_At t_146 = f_part_view_fields(v24, ((tn_str *)&s_145));
v27 = t_146;
uint8_t t_147 = f_is_text_view_fields(v3, v27);
if (t_147) {
tn_arr * t_148 = v3->f2;
int32_t t_149 = v27.f0;
int64_t t_150 = (int64_t)t_149;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)t_148->len, 0)) tn_panic(1, 16357785706, t_150, t_148->len);
S_game_data_TextSpot t_151 = ((S_game_data_TextSpot *)t_148->p)[t_150];
v28 = t_151;
int32_t t_152 = v28.f2;
int32_t t_153 = v28.f1;
int32_t t_154 = v9.f1;
int32_t t_155 = v9.f20;
tn_str * t_156 = f_detail_fault_planet_file((((int64_t)t_152) - ((int64_t)t_153)), t_154, t_155);
v29 = t_156;
static const struct { int32_t len; char d[1]; } s_157 = { 0, { 0 } };
if (((uint8_t)tn_streq(v29, ((tn_str *)&s_157)))) {
int32_t t_158 = v27.f0;
v9.f22 = t_158;
} else {
static const struct { int32_t len; char d[14]; } s_159 = { 13, { 119,111,114,108,100,58,32,98,111,100,121,32,39,0 } };
static const struct { int32_t len; char d[4]; } s_160 = { 3, { 39,58,32,0 } };
tn_str * t_161 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_159), v1, ((tn_str *)&s_160), v29 }, 4);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_161);
}
}
}
tn_enum * t_162 = tn_alloc(sizeof(V_07c84485));
t_162->tag = 0;
((V_07c84485 *)t_162)->f0 = v9;
return t_162;
}
static tn_enum * f_bodies_planet_file(S_game_rows_Doc * v0, void * v1, void * v2) {
tn_arr * v3;
tn_arr * v4;
tn_arr * v5;
S_view_fields_Block * v6;
S_game_rows_At v7;
S_view_fields_Block * v8;
tn_str * v9;
tn_str * v10;
S_planet_file_PlanetRow v11;
int32_t v12;
int32_t v13;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_planet_file_PlanetRow), 16357785716);
v3 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 16357785717);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 16357785717);
#endif
v4 = t_2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(0, 8, 16357785718);
#else
tn_arr * t_3 = tn_arr_new(0, 4, 16357785718);
#endif
v5 = t_3;
S_view_fields_Block * t_4 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
v6 = t_4;
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 98,111,100,105,101,115,0 } };
S_game_rows_At t_6 = f_part_view_fields(v6, ((tn_str *)&s_5));
tn_arr * t_7 = f_list_of_game_rows(v0, t_6);
tn_arr * t_8 = t_7;
for (int64_t it_8 = 0; it_8 < t_8->len; it_8++) {
v7 = ((S_game_rows_At *)t_8->p)[it_8];
S_view_fields_Block * t_9 = f_open_view_fields(v0, v7);
v8 = t_9;
static const struct { int32_t len; char d[3]; } s_10 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 98,111,100,121,0 } };
int32_t t_12 = v3->len;
_Alignas(8) char b_13[72];
tn_str * t_14 = tn_str_int_at(b_13, t_12);
tn_str * t_15 = tn_concat(((tn_str *)&s_11), t_14);
tn_str * t_16 = f_word_view_fields(v8, ((tn_str *)&s_10), t_15);
v9 = t_16;
S_planet_file_PlanetRow t_17;
tn_enum * t_18 = f__body_planet_file(v8, v9, v2);
tn_enum * t_19 = t_18;
switch (t_19->tag) {
case INT64_C(0):
{
v11 = ((V_07c84485 *)t_19)->f0;
t_17 = v11;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_281 *)t_19)->f0;
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_69));
#else
v10 = ((V_ea9277c9_281 *)t_19)->f0;
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_69));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_69 *)t_20)->f0 = v10;
#else
((V_ea9277c9_69 *)t_20)->f0 = v10;
#endif
return t_20;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_planet_file_PlanetRow));
((S_planet_file_PlanetRow *)v3->p)[v3->len++] = t_17;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = v9;
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 111,114,98,105,116,0 } };
S_view_fields_Block * t_22 = f_below_view_fields(v8, ((tn_str *)&s_21));
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 97,114,111,117,110,100,0 } };
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
tn_str * t_25 = f_word_view_fields(t_22, ((tn_str *)&s_23), ((tn_str *)&s_24));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((tn_str * *)v5->p)[v5->len++] = t_25;
((void (*)(void *, tn_str *))*(void **)v1)(v1, v9);
}


int32_t t_26 = v3->len;
int32_t t_27 = t_26;
{
for (v12 = 0; v12 < t_27; v12++) {
int64_t t_28 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v5->len, 0)) tn_panic(1, 16357785729, t_28, v5->len);
tn_str * t_29 = ((tn_str * *)v5->p)[t_28];
static const struct { int32_t len; char d[1]; } s_30 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_29, ((tn_str *)&s_30)))) {
continue;
}
int64_t t_31 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v5->len, 0)) tn_panic(1, 16357785730, t_31, v5->len);
tn_str * t_32 = ((tn_str * *)v5->p)[t_31];
int32_t t_33 = (int32_t)tn_index_str(v4, (int64_t)t_32);
v13 = t_33;
uint8_t t_34 = (v13 < 0);
if (!t_34) {
t_34 = (v13 == v12);
}
if (t_34) {
static const struct { int32_t len; char d[14]; } s_35 = { 13, { 119,111,114,108,100,58,32,98,111,100,121,32,39,0 } };
int64_t t_36 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v4->len, 0)) tn_panic(1, 16357785732, t_36, v4->len);
tn_str * t_37 = ((tn_str * *)v4->p)[t_36];
static const struct { int32_t len; char d[26]; } s_38 = { 25, { 39,58,32,117,110,107,110,111,119,110,32,111,114,98,105,116,46,97,114,111,117,110,100,32,39,0 } };
int64_t t_39 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v5->len, 0)) tn_panic(1, 16357785732, t_39, v5->len);
tn_str * t_40 = ((tn_str * *)v5->p)[t_39];
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 39,0 } };
tn_str * t_42 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_35), t_37, ((tn_str *)&s_38), t_40, ((tn_str *)&s_41) }, 5);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_42);
} else {
int64_t t_43 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v3->len, 0)) tn_panic(1, 16357785734, t_43, v3->len);
((S_planet_file_PlanetRow *)v3->p)[t_43].f2 = v13;
}
}

}

#if __SIZEOF_POINTER__ == 8
tn_enum * t_44 = tn_alloc(sizeof(V_caa9cd69_37));
#else
tn_enum * t_44 = tn_alloc(sizeof(V_9cbc26ad_37));
#endif
t_44->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_37 *)t_44)->f0 = v3;
#else
((V_9cbc26ad_37 *)t_44)->f0 = v3;
#endif
return t_44;
}
static inline int32_t f_start_planet_file(S_game_rows_Doc * v0, tn_arr * v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_view_fields_Block * t_2 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 115,116,97,114,116,0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_str * t_5 = f_word_view_fields(t_2, ((tn_str *)&s_3), ((tn_str *)&s_4));
v3 = t_5;
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_6)))) {
int32_t t_7 = (int32_t)tn_index_str(v2, (int64_t)v3);
int32_t t_8 = t_7 > 0 ? t_7 : 0;
int32_t t_9 = t_8;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
int32_t t_10 = v1->len;
int32_t t_11 = t_10;
int64_t l_12 = v1->len; void *d_12 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_11, l_12), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_11; v4++) {
int64_t t_13 = (int64_t)v4;
int32_t t_14 = ((S_planet_file_PlanetRow *)d_12)[t_13].f1;
if ((t_14 > 0)) {
int32_t t_15 = v4;
tn_release(mark); tn_del_out(dr_1); return t_15;
}
}
} else {
for (v4 = 0; v4 < t_11; v4++) {
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_12, 0)) tn_panic(1, 16357785744, t_16, l_12);
int32_t t_17 = ((S_planet_file_PlanetRow *)d_12)[t_16].f1;
if ((t_17 > 0)) {
int32_t t_18 = v4;
tn_release(mark); tn_del_out(dr_1); return t_18;
}
}

}

int32_t t_19 = 0;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
static tn_enum * f_ground_planet_file(S_game_rows_Doc * v0, int32_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
S_view_fields_Block * v6;
S_game_rows_At v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
tn_str * v12;
int64_t v13;
tn_arr * v14;
int32_t v15;
tn_arr * v16;
int32_t v17;
S_game_data_TextSpot v18;
tn_arr * v19;
int32_t v20;
int32_t v21;
int32_t v22;
S_view_fields_Block * t_1 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = v1 }));
v6 = t_1;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 99,111,114,110,101,114,115,0 } };
S_game_rows_At t_3 = f_part_view_fields(v6, ((tn_str *)&s_2));
v7 = t_3;
int32_t t_4 = f_kind_of_game_rows(v0, v7);
if ((t_4 == 4)) {
int32_t t_5 = f_size_of_game_rows(v0, v7);
int32_t t_6 = v4->len;
int32_t t_7 = t_6 < t_5 ? t_6 : t_5;
v8 = t_7;
int32_t t_8 = v7.f0;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16357785754, 0, 0);
v9 = t_9;
v10 = 0;
int64_t l_10 = v4->len; void *d_10 = (void *)v4->p;
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
for (;;) { tn_release(m_11); tn_del_round(dr_12);
if (!(v10 < v8)) break;
tn_arr * t_13 = v0->f0;
tn_arr * t_14 = v0->f2;
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(v8, v10, &t_15), 0)) tn_panic(217, 16357785757, 0, 0);
int32_t t_16 = f__plain_heights(t_13, t_14, v9, t_15, v10, v4);
v11 = t_16;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v10, v11, &t_17), 0)) tn_panic(217, 16357785758, 0, 0);
v10 = t_17;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v9, v11, &t_18), 0)) tn_panic(217, 16357785759, 0, 0);
v9 = t_18;
if ((v10 < v8)) {
int64_t t_19 = (int64_t)v10;
int64_t t_20;
tn_enum * t_21 = f_whole_at_data_fields(v0, ((S_game_rows_At){ .f0 = v9 }), INT64_C(0));
tn_enum * t_22 = t_21;
switch (t_22->tag) {
case INT64_C(0):
{
v13 = ((V_ccf3b86e *)t_22)->f0;
t_20 = v13;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_20 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_93a359bc_25));
#else
v12 = ((V_ea9277c9_20 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_23->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_23)->f0 = v12;
#else
((V_ea9277c9_25 *)t_23)->f0 = v12;
#endif
tn_enum * t_24 = t_23;
tn_del_out(dr_12);
return t_24;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int32_t t_25 = f__short_planet_file(t_20);
if (__builtin_expect((int16_t)t_25 != t_25, 0)) tn_panic(17, 16357785761, t_25, 2);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_10, 0)) tn_panic(1, 16357785761, t_19, l_10);
((int16_t *)d_10)[t_19] = t_25;
int32_t t_26 = f_after_game_rows(v0, v9);
v9 = t_26;
v10 = (v10 + 1);
}
}
tn_release(m_11); tn_del_round(dr_12);
 tn_del_out(dr_12);
}
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 102,97,99,101,115,0 } };
S_game_rows_At t_28 = f_part_view_fields(v6, ((tn_str *)&s_27));
tn_arr * t_29 = f_list_of_game_rows(v0, t_28);
v14 = t_29;
int32_t t_30 = v14->len;
int32_t t_31 = 6 < t_30 ? 6 : t_30;
int32_t t_32 = t_31;
int64_t l_33 = v14->len; void *d_33 = (void *)v14->p;
int64_t l_34 = v5->len; void *d_34 = (void *)v5->p;
int64_t l_35 = v3->len; void *d_35 = (void *)v3->p;
char *m_36 = tn_mark();
int64_t dr_37 = tn_del_in();
{
for (v15 = 0; v15 < t_32; v15++) { tn_release(m_36); tn_del_round(dr_37);
int64_t t_38 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_33, 0)) tn_panic(1, 16357785769, t_38, l_33);
S_game_rows_At t_39 = ((S_game_rows_At *)d_33)[t_38];
S_view_fields_Block * t_40 = f_open_view_fields(v0, t_39);
static const struct { int32_t len; char d[5]; } s_41 = { 4, { 114,111,119,115,0 } };
S_game_rows_At t_42 = f_part_view_fields(t_40, ((tn_str *)&s_41));
tn_arr * t_43 = f_list_of_game_rows(v0, t_42);
v16 = t_43;
int32_t t_44 = v16->len;
int32_t t_45 = v2 < t_44 ? v2 : t_44;
int32_t t_46 = t_45;
int64_t l_47 = v16->len; void *d_47 = (void *)v16->p;
{
for (v17 = 0; v17 < t_46; v17++) {
int64_t t_48 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_47, 0)) tn_panic(1, 16357785771, t_48, l_47);
S_game_rows_At t_49 = ((S_game_rows_At *)d_47)[t_48];
uint8_t t_50 = f_is_text_view_fields(v0, t_49);
if ((!t_50)) {
continue;
}
tn_arr * t_51 = v0->f2;
int64_t t_52 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_47, 0)) tn_panic(1, 16357785772, t_52, l_47);
int32_t t_53 = ((S_game_rows_At *)d_47)[t_52].f0;
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16357785772, t_54, t_51->len);
S_game_data_TextSpot t_55 = ((S_game_data_TextSpot *)t_51->p)[t_54];
v18 = t_55;
tn_arr * t_56;
int32_t t_57 = v18.f3;
uint8_t t_58 = (t_57 > 0);
switch (t_58) {
case INT64_C(1):
{
tn_arr * t_59 = v0->f1;
t_56 = t_59;
break;
}
default: {
tn_arr * t_60 = v0->f0;
t_56 = t_60;
break;
}
}
v19 = t_56;
int32_t t_61; if (__builtin_expect(__builtin_mul_overflow(v15, v2, &t_61), 0)) tn_panic(217, 16357785774, 0, 0);
int32_t t_62; if (__builtin_expect(__builtin_add_overflow(t_61, v17, &t_62), 0)) tn_panic(217, 16357785774, 0, 0);
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow(t_62, v2, &t_63), 0)) tn_panic(217, 16357785774, 0, 0);
v20 = t_63;
int32_t t_64 = v18.f1;
int32_t t_65; if (__builtin_expect(__builtin_sub_overflow(t_64, v20, &t_65), 0)) tn_panic(217, 16357785775, 0, 0);
v21 = t_65;
int32_t t_66 = v18.f2;
int32_t t_67 = v18.f1;
int32_t t_68; if (__builtin_expect(__builtin_sub_overflow(t_66, t_67, &t_68), 0)) tn_panic(217, 16357785776, 0, 0);
int32_t t_69 = v2 < t_68 ? v2 : t_68;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v20, t_69, &t_70), 0)) tn_panic(217, 16357785776, 0, 0);
int32_t t_71 = t_70;
int64_t l_72 = v19->len; void *d_72 = (void *)v19->p;
int64_t t_73 = v21;
int64_t t_74 = INT64_C(0) + t_73;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v20, t_71, l_34) && tn_fits_int(t_74, v20, t_71) && tn_fits(t_74, v20, t_71, l_72), 1), 1, 1.0)) {
for (v22 = v20; v22 < t_71; v22++) {
int64_t t_75 = (int64_t)v22;
int32_t t_76 = ((tn_u8 *)d_72)[((int64_t)v22 + (int64_t)v21)];
int64_t t_77 = (int64_t)t_76;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_35, 0)) tn_panic(1, 16357785776, t_77, l_35);
int32_t t_78 = ((int16_t *)d_35)[t_77];
if (__builtin_expect((uint8_t)t_78 != t_78, 0)) tn_panic(17, 16357785776, t_78, 1);
((tn_u8 *)d_34)[t_75] = t_78;
}
} else {
for (v22 = v20; v22 < t_71; v22++) {
int64_t t_79 = (int64_t)v22;
int32_t t_80; if (__builtin_expect(__builtin_add_overflow(v22, v21, &t_80), 0)) tn_panic(217, 16357785776, 0, 0);
int64_t t_81 = (int64_t)t_80;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_72, 0)) tn_panic(1, 16357785776, t_81, l_72);
int32_t t_82 = ((tn_u8 *)d_72)[t_81];
int64_t t_83 = (int64_t)t_82;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_35, 0)) tn_panic(1, 16357785776, t_83, l_35);
int32_t t_84 = ((int16_t *)d_35)[t_83];
if (__builtin_expect((uint8_t)t_84 != t_84, 0)) tn_panic(17, 16357785776, t_84, 1);
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_34, 0)) tn_panic(1, 16357785776, t_79, l_34);
((tn_u8 *)d_34)[t_79] = t_84;
}

}

}

}

}
tn_release(m_36); tn_del_round(dr_37);
}
 tn_del_out(dr_37);
tn_enum * t_85 = tn_alloc(sizeof(V_a7381ed0_2));
t_85->tag = 0;
((V_a7381ed0_2 *)t_85)->f0 = 1;
return t_85;
}
static inline int32_t f__plain_heights(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5) {
int32_t v6;
S_game_data_TextSpot v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t t_1 = v3;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v5->len; void *d_4 = (void *)v5->p;
{
for (v6 = 0; v6 < t_1; v6++) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v2, v6, &t_5), 0)) tn_panic(217, 16357785785, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 16357785785, t_6, l_2);
S_game_data_TextSpot t_7 = ((S_game_data_TextSpot *)d_2)[t_6];
v7 = t_7;
int32_t t_8 = v7.f0;
uint8_t t_9 = (t_8 != 2);
if (!t_9) {
int32_t t_10 = v7.f2;
int32_t t_11 = v7.f1;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_10, t_11, &t_12), 0)) tn_panic(217, 16357785786, 0, 0);
t_9 = (t_12 > 6);
}
if (t_9) {
return v6;
}
int32_t t_13;
int32_t t_14 = v7.f1;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 16357785787, t_15, l_3);
int32_t t_16 = ((tn_u8 *)d_3)[t_15];
uint8_t t_17 = (t_16 == 45);
switch (t_17) {
case INT64_C(1):
{
t_13 = 1;
break;
}
default: {
t_13 = 0;
break;
}
}
v8 = t_13;
v9 = 0;
v10 = 0;
int32_t t_18 = v7.f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, v8, &t_19), 0)) tn_panic(217, 16357785790, 0, 0);
int32_t t_20 = v7.f2;
int32_t t_21 = t_20;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_19, t_21, l_3), 1), 1, 1.0)) {
for (v11 = t_19; v11 < t_21; v11++) {
int32_t t_22 = ((tn_u8 *)d_3)[(int64_t)v11];
v12 = (t_22 - 48);
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(v9, 10, &t_23), 0)) tn_panic(217, 16357785792, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, v12, &t_24), 0)) tn_panic(217, 16357785792, 0, 0);
v9 = t_24;
v10 = (v10 | (v12 | (9 - v12)));
}
} else {
for (v11 = t_19; v11 < t_21; v11++) {
int64_t t_25 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_3, 0)) tn_panic(1, 16357785791, t_25, l_3);
int32_t t_26 = ((tn_u8 *)d_3)[t_25];
v12 = (t_26 - 48);
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v9, 10, &t_27), 0)) tn_panic(217, 16357785792, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v12, &t_28), 0)) tn_panic(217, 16357785792, 0, 0);
v9 = t_28;
v10 = (v10 | (v12 | (9 - v12)));
}

}

uint8_t t_29 = (v10 < 0);
if (!t_29) {
int32_t t_30 = v7.f2;
int32_t t_31 = v7.f1;
int32_t t_32; if (__builtin_expect(__builtin_sub_overflow(t_30, t_31, &t_32), 0)) tn_panic(217, 16357785795, 0, 0);
t_29 = (t_32 <= v8);
}
if (t_29) {
return v6;
}
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_33), 0)) tn_panic(217, 16357785796, 0, 0);
int64_t t_34 = (int64_t)t_33;
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(0, v8, &t_35), 0)) tn_panic(217, 16357785796, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow((v9 ^ t_35), v8, &t_36), 0)) tn_panic(217, 16357785796, 0, 0);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_4, 0)) tn_panic(1, 16357785796, t_34, l_4);
((int16_t *)d_4)[t_34] = (((t_36 & 65535) ^ 32768) - 32768);
}

}

return v3;
}
static inline int32_t f__short_planet_file(int64_t v0) {
int32_t v1;
v1 = ((int32_t)(v0 & INT64_C(65535)));
int32_t t_1;
uint8_t t_2 = (v1 >= 32768);
switch (t_2) {
case INT64_C(1):
{
t_1 = (v1 - 65536);
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static void f_copy_heights(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = v1->len;
int32_t t_3 = t_2 < t_1 ? t_2 : t_1;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) {
int64_t t_7 = (int64_t)v2;
int32_t t_8 = ((tn_u8 *)d_6)[(int64_t)v2];
((tn_u8 *)d_5)[t_7] = t_8;
}
} else {
for (v2 = 0; v2 < t_4; v2++) {
int64_t t_9 = (int64_t)v2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 16357785808, t_10, l_6);
int32_t t_11 = ((tn_u8 *)d_6)[t_10];
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 16357785808, t_9, l_5);
((tn_u8 *)d_5)[t_9] = t_11;
}

}

}
static inline tn_arr * f__kinds_shore_types(void) {
static const struct { int32_t len; char d[11]; } s_1 = { 10, { 101,109,98,97,110,107,109,101,110,116,0 } };
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 99,108,105,102,102,0 } };
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 98,101,97,99,104,0 } };
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 110,97,116,117,114,97,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(4, 8, 16374562831);
#else
tn_arr * t_5 = tn_arr_new(4, 4, 16374562831);
#endif
((tn_str * *)t_5->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_5->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_5->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_5->p)[3] = ((tn_str *)&s_4);
return t_5;
}
static inline S_shore_types_ShoreType * f__new_shore_types(void) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 115,116,111,110,101,0 } };
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 114,97,105,108,105,110,103,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 112,97,118,105,110,103,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 114,111,99,107,0 } };
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 103,114,97,115,115,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 115,97,110,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(0, 8, 16374562856);
#else
tn_arr * t_9 = tn_arr_new(0, 4, 16374562856);
#endif
tn_map * t_10 = tn_map_new(0);
S_shore_types_ShoreType * t_11 = tn_alloc(sizeof(S_shore_types_ShoreType));
t_11->f0 = 0;
t_11->f1 = ((tn_str *)&s_1);
t_11->f2 = ((tn_str *)&s_2);
t_11->f3 = ((tn_str *)&s_3);
t_11->f4 = ((tn_str *)&s_4);
t_11->f5 = ((tn_str *)&s_5);
t_11->f6 = ((tn_str *)&s_6);
t_11->f7 = ((tn_str *)&s_7);
t_11->f8 = ((tn_str *)&s_8);
t_11->f9 = (1.2f);
t_11->f10 = (0.9f);
t_11->f11 = (3.0f);
t_11->f12 = (5.0f);
t_11->f13 = (120.0f);
t_11->f14 = (6.0f);
t_11->f15 = (15.0f);
t_11->f16 = (70.0f);
t_11->f17 = (85.0f);
t_11->f18 = (6.0f);
t_11->f19 = (15.0f);
t_11->f20 = (30.0f);
t_11->f21 = 1;
t_11->f22 = 1;
t_11->f23 = 1;
t_11->f24 = 0;
t_11->f25 = t_9;
t_11->f26 = t_10;
return t_11;
}
static S_shore_types_ShoreType * f__named_shore_types(tn_str * v0, tn_str * v1, int32_t v2, tn_arr * v3) {
S_shore_types_ShoreType * v4;
S_shore_types_ShoreType * t_1 = f__new_shore_types();
v4 = t_1;
v4->f1 = v0;
v4->f2 = v1;
v4->f0 = v2;
v4->f25 = v3;
v4->f24 = 1;
return v4;
}
static inline S_shore_types_Prop * f__thing_shore_types(tn_str * v0, float v1, float v2) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_shore_types_Prop * t_2 = tn_alloc(sizeof(S_shore_types_Prop));
t_2->f0 = v0;
t_2->f1 = ((tn_str *)&s_1);
t_2->f2 = v1;
t_2->f3 = v2;
t_2->f4 = (-1.0f);
t_2->f5 = (1.0f);
return t_2;
}
static tn_arr * f__library_shore_types(void) {
S_shore_types_ShoreType * v0;
S_shore_types_ShoreType * v1;
static const struct { int32_t len; char d[17]; } s_1 = { 16, { 101,109,98,97,110,107,109,101,110,116,95,115,116,111,110,101,0 } };
static const struct { int32_t len; char d[60]; } s_2 = { 59, { -48,-99,-48,-80,-48,-79,-48,-75,-47,-128,-48,-75,-48,-74,-48,-67,-48,-80,-47,-113,32,-47,-127,32,-48,-70,-48,-80,-48,-68,-48,-75,-48,-67,-48,-67,-47,-117,-48,-68,32,-48,-65,-48,-80,-47,-128,-48,-80,-48,-65,-48,-75,-47,-126,-48,-66,-48,-68,0 } };
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 108,97,109,112,0 } };
S_shore_types_Prop * t_4 = f__thing_shore_types(((tn_str *)&s_3), (25.0f), (4.0f));
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 98,101,110,99,104,0 } };
S_shore_types_Prop * t_6 = f__thing_shore_types(((tn_str *)&s_5), (40.0f), (12.0f));
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 98,111,108,108,97,114,100,0 } };
S_shore_types_Prop * t_8 = f__thing_shore_types(((tn_str *)&s_7), (30.0f), (20.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(3, 8, 16374562873);
#else
tn_arr * t_9 = tn_arr_new(3, 4, 16374562873);
#endif
((S_shore_types_Prop * *)t_9->p)[0] = t_4;
((S_shore_types_Prop * *)t_9->p)[1] = t_6;
((S_shore_types_Prop * *)t_9->p)[2] = t_8;
S_shore_types_ShoreType * t_10 = f__named_shore_types(((tn_str *)&s_1), ((tn_str *)&s_2), 0, t_9);
v0 = t_10;
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 115,116,111,110,101,0 } };
v0->f4 = ((tn_str *)&s_11);
v0->f10 = (0.8f);
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 98,97,110,107,0 } };
static const struct { int32_t len; char d[28]; } s_13 = { 27, { -48,-94,-47,-128,-48,-80,-48,-78,-47,-113,-48,-67,-48,-66,-48,-71,32,-48,-79,-48,-75,-47,-128,-48,-75,-48,-77,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_14 = tn_arr_new(0, 8, 16374562876);
#else
tn_arr * t_14 = tn_arr_new(0, 4, 16374562876);
#endif
S_shore_types_ShoreType * t_15 = f__named_shore_types(((tn_str *)&s_12), ((tn_str *)&s_13), 3, t_14);
v1 = t_15;
v1->f19 = (6.0f);
v1->f20 = (10.0f);
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 115,111,105,108,0 } };
v1->f8 = ((tn_str *)&s_16);
v1->f23 = 0;
static const struct { int32_t len; char d[11]; } s_17 = { 10, { 101,109,98,97,110,107,109,101,110,116,0 } };
static const struct { int32_t len; char d[21]; } s_18 = { 20, { -48,-99,-48,-80,-48,-79,-48,-75,-47,-128,-48,-75,-48,-74,-48,-67,-48,-80,-47,-113,0 } };
tn_arr * t_19 = v0->f25;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_copy(t_19, 8, 16374562882);
#else
tn_arr * t_20 = tn_arr_copy(t_19, 4, 16374562882);
#endif
S_shore_types_ShoreType * t_21 = f__named_shore_types(((tn_str *)&s_17), ((tn_str *)&s_18), 0, t_20);
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 99,108,105,102,102,0 } };
static const struct { int32_t len; char d[28]; } s_23 = { 27, { -48,-98,-47,-126,-48,-78,-48,-75,-47,-127,-48,-67,-47,-117,-48,-75,32,-47,-127,-48,-70,-48,-80,-48,-69,-47,-117,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_24 = tn_arr_new(0, 8, 16374562884);
#else
tn_arr * t_24 = tn_arr_new(0, 4, 16374562884);
#endif
S_shore_types_ShoreType * t_25 = f__named_shore_types(((tn_str *)&s_22), ((tn_str *)&s_23), 1, t_24);
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 98,101,97,99,104,0 } };
static const struct { int32_t len; char d[9]; } s_27 = { 8, { -48,-97,-48,-69,-47,-113,-48,-74,0 } };
static const struct { int32_t len; char d[9]; } s_28 = { 8, { 117,109,98,114,101,108,108,97,0 } };
S_shore_types_Prop * t_29 = f__thing_shore_types(((tn_str *)&s_28), (16.0f), (6.0f));
static const struct { int32_t len; char d[8]; } s_30 = { 7, { 108,111,117,110,103,101,114,0 } };
S_shore_types_Prop * t_31 = f__thing_shore_types(((tn_str *)&s_30), (16.0f), (7.5f));
static const struct { int32_t len; char d[10]; } s_32 = { 9, { 108,105,102,101,103,117,97,114,100,0 } };
S_shore_types_Prop * t_33 = f__thing_shore_types(((tn_str *)&s_32), (200.0f), (60.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_34 = tn_arr_new(3, 8, 16374562885);
#else
tn_arr * t_34 = tn_arr_new(3, 4, 16374562885);
#endif
((S_shore_types_Prop * *)t_34->p)[0] = t_29;
((S_shore_types_Prop * *)t_34->p)[1] = t_31;
((S_shore_types_Prop * *)t_34->p)[2] = t_33;
S_shore_types_ShoreType * t_35 = f__named_shore_types(((tn_str *)&s_26), ((tn_str *)&s_27), 2, t_34);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_36 = tn_arr_new(5, 8, 16374562881);
#else
tn_arr * t_36 = tn_arr_new(5, 4, 16374562881);
#endif
((S_shore_types_ShoreType * *)t_36->p)[0] = t_21;
((S_shore_types_ShoreType * *)t_36->p)[1] = v0;
((S_shore_types_ShoreType * *)t_36->p)[2] = t_25;
((S_shore_types_ShoreType * *)t_36->p)[3] = t_35;
((S_shore_types_ShoreType * *)t_36->p)[4] = v1;
return t_36;
}
static inline S_shore_types__Range f__range_shore_types(S_view_fields_Block * v0, tn_str * v1, S_shore_types__Range v2) {
S_game_rows_Doc * v3;
S_game_rows_At v4;
S_shore_types__Range v5;
tn_arr * v6;
float v7;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_game_rows_Doc * t_2 = v0->f0;
v3 = t_2;
S_game_rows_At t_3 = f_part_view_fields(v0, v1);
v4 = t_3;
int32_t t_4 = v4.f0;
if ((t_4 < 0)) {
S_shore_types__Range t_5 = v2;
tn_release(mark); tn_del_out(dr_1); return t_5;
}
v5 = v2;
tn_enum * t_6 = f_list_view_fields(v3, v4, 2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_caa9cd69_72 *)t_7)->f0;
#else
v6 = ((V_9cbc26ad_72 *)t_7)->f0;
#endif
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v6->len, 0)) tn_panic(1, 16374562899, t_8, v6->len);
S_game_rows_At t_9 = ((S_game_rows_At *)v6->p)[t_8];
float t_10 = v2.f0;
float t_11 = f_number_at_view_fields(v3, t_9, t_10);
int64_t t_12 = (int64_t)1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v6->len, 0)) tn_panic(1, 16374562899, t_12, v6->len);
S_game_rows_At t_13 = ((S_game_rows_At *)v6->p)[t_12];
float t_14 = v2.f1;
float t_15 = f_number_at_view_fields(v3, t_13, t_14);
v5 = ((S_shore_types__Range){ .f0 = t_11, .f1 = t_15 });
break;
}
case INT64_C(1):
{
uint8_t t_16 = f_is_number_view_fields(v3, v4);
if (t_16) {
float t_17 = f_number_at_view_fields(v3, v4, (0.0f));
v7 = t_17;
v5 = ((S_shore_types__Range){ .f0 = v7, .f1 = v7 });
}
break;
}
default: __builtin_unreachable();
}
S_shore_types__Range t_18;
float t_19 = v5.f1;
float t_20 = v5.f0;
uint8_t t_21 = ((uint8_t)tn_lt_f32(t_19, t_20));
switch (t_21) {
case INT64_C(1):
{
float t_22 = v5.f1;
float t_23 = v5.f0;
t_18 = ((S_shore_types__Range){ .f0 = t_22, .f1 = t_23 });
break;
}
default: {
t_18 = v5;
break;
}
}
S_shore_types__Range t_24 = t_18;
tn_release(mark); tn_del_out(dr_1); return t_24;
}
static tn_enum * f__kind_shore_types(tn_str * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = f__kinds_shore_types();
int32_t t_2 = (int32_t)tn_index_str(t_1, (int64_t)v0);
v2 = t_2;
if ((v2 < 0)) {
static const struct { int32_t len; char d[13]; } s_3 = { 12, { 115,104,111,114,101,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[18]; } s_4 = { 17, { 39,58,32,117,110,107,110,111,119,110,32,107,105,110,100,32,39,0 } };
static const struct { int32_t len; char d[41]; } s_5 = { 40, { 39,32,40,101,109,98,97,110,107,109,101,110,116,32,124,32,99,108,105,102,102,32,124,32,98,101,97,99,104,32,124,32,110,97,116,117,114,97,108,41,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v1, ((tn_str *)&s_4), v0, ((tn_str *)&s_5) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_7)->f0 = t_6;
#else
((V_ea9277c9_11 *)t_7)->f0 = t_6;
#endif
return t_7;
}
tn_enum * t_8 = tn_alloc(sizeof(V_c7488975));
t_8->tag = 0;
((V_c7488975 *)t_8)->f0 = v2;
return t_8;
}
static inline uint8_t f__flag_shore_types(S_view_fields_Block * v0, tn_str * v1, uint8_t v2) {
uint8_t t_1;
uint8_t t_2 = f_has_view_fields(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
uint8_t t_4 = f_flag_view_fields(v0, v1, 0);
t_1 = t_4;
break;
}
default: {
t_1 = v2;
break;
}
}
return t_1;
}
static tn_enum * f__read_shore_types(S_shore_types_ShoreType * v0, S_view_fields_Block * v1) {
S_game_rows_Doc * v2;
tn_str * v3;
int32_t v4;
S_view_fields_Block * v5;
S_view_fields_Block * v6;
S_view_fields_Block * v7;
S_shore_types__Range v8;
S_shore_types__Range v9;
S_shore_types__Range v10;
S_game_rows_At v11;
S_game_rows_At v12;
S_view_fields_Block * v13;
tn_str * v14;
tn_str * v15;
S_game_rows_Object * v16;
int32_t v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v1->f0;
v2 = t_1;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 110,97,109,101,0 } };
uint8_t t_3 = f_has_view_fields(v1, ((tn_str *)&s_2));
if (t_3) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
tn_str * t_6 = f_word_view_fields(v1, ((tn_str *)&s_4), ((tn_str *)&s_5));
tn_str * t_7 = tn_keep_ks(t_6, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f2), D); }
v0->f2 = t_7;
}
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 107,105,110,100,0 } };
uint8_t t_9 = f_has_view_fields(v1, ((tn_str *)&s_8));
if (t_9) {
int32_t t_10;
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 107,105,110,100,0 } };
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
tn_str * t_13 = f_word_view_fields(v1, ((tn_str *)&s_11), ((tn_str *)&s_12));
tn_str * t_14 = v0->f1;
tn_enum * t_15 = f__kind_shore_types(t_13, t_14);
tn_enum * t_16 = t_15;
switch (t_16->tag) {
case INT64_C(0):
{
v4 = ((V_c7488975 *)t_16)->f0;
t_10 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_11 *)t_16)->f0;
tn_enum * t_17 = tn_alloc(sizeof(V_93a359bc_282));
#else
v3 = ((V_ea9277c9_11 *)t_16)->f0;
tn_enum * t_17 = tn_alloc(sizeof(V_ea9277c9_282));
#endif
t_17->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_282 *)t_17)->f0 = v3;
#else
((V_ea9277c9_282 *)t_17)->f0 = v3;
#endif
return t_17;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v0->f0 = t_10;
}
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 119,97,108,108,0 } };
S_view_fields_Block * t_19 = f_below_view_fields(v1, ((tn_str *)&s_18));
v5 = t_19;
static const struct { int32_t len; char d[7]; } s_20 = { 6, { 104,101,105,103,104,116,0 } };
float t_21 = v0->f9;
float t_22 = f_number_view_fields(v5, ((tn_str *)&s_20), t_21);
v0->f9 = t_22;
static const struct { int32_t len; char d[8]; } s_23 = { 7, { 115,117,114,102,97,99,101,0 } };
tn_str * t_24 = v0->f3;
tn_str * t_25 = f_word_view_fields(v5, ((tn_str *)&s_23), t_24);
tn_str * t_26 = tn_keep_ks(t_25, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_26;
static const struct { int32_t len; char d[5]; } s_27 = { 4, { 101,100,103,101,0 } };
S_view_fields_Block * t_28 = f_below_view_fields(v1, ((tn_str *)&s_27));
v6 = t_28;
static const struct { int32_t len; char d[8]; } s_29 = { 7, { 112,97,114,97,112,101,116,0 } };
tn_str * t_30 = v0->f4;
tn_str * t_31 = f_word_view_fields(v6, ((tn_str *)&s_29), t_30);
tn_str * t_32 = tn_keep_ks(t_31, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f4), D); }
v0->f4 = t_32;
tn_str * t_33 = v0->f4;
static const struct { int32_t len; char d[5]; } s_34 = { 4, { 110,111,110,101,0 } };
uint8_t t_35 = ((uint8_t)!tn_streq(t_33, ((tn_str *)&s_34)));
if (t_35) {
tn_str * t_36 = v0->f4;
static const struct { int32_t len; char d[8]; } s_37 = { 7, { 114,97,105,108,105,110,103,0 } };
t_35 = ((uint8_t)!tn_streq(t_36, ((tn_str *)&s_37)));
}
uint8_t t_38 = t_35;
if (t_38) {
tn_str * t_39 = v0->f4;
static const struct { int32_t len; char d[6]; } s_40 = { 5, { 115,116,111,110,101,0 } };
t_38 = ((uint8_t)!tn_streq(t_39, ((tn_str *)&s_40)));
}
if (t_38) {
static const struct { int32_t len; char d[13]; } s_41 = { 12, { 115,104,111,114,101,32,116,121,112,101,32,39,0 } };
tn_str * t_42 = v0->f1;
static const struct { int32_t len; char d[18]; } s_43 = { 17, { 39,58,32,101,100,103,101,46,112,97,114,97,112,101,116,32,39,0 } };
tn_str * t_44 = v0->f4;
static const struct { int32_t len; char d[27]; } s_45 = { 26, { 39,32,40,110,111,110,101,32,124,32,114,97,105,108,105,110,103,32,124,32,115,116,111,110,101,41,0 } };
tn_str * t_46 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), t_42, ((tn_str *)&s_43), t_44, ((tn_str *)&s_45) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_47 = tn_alloc(sizeof(V_93a359bc_282));
#else
tn_enum * t_47 = tn_alloc(sizeof(V_ea9277c9_282));
#endif
t_47->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_282 *)t_47)->f0 = t_46;
#else
((V_ea9277c9_282 *)t_47)->f0 = t_46;
#endif
return t_47;
}
static const struct { int32_t len; char d[7]; } s_48 = { 6, { 104,101,105,103,104,116,0 } };
float t_49 = v0->f10;
float t_50 = f_number_view_fields(v6, ((tn_str *)&s_48), t_49);
v0->f10 = t_50;
static const struct { int32_t len; char d[5]; } s_51 = { 4, { 112,111,115,116,0 } };
float t_52 = v0->f11;
float t_53 = f_number_view_fields(v6, ((tn_str *)&s_51), t_52);
float t_54 = tn_max_f32((0.5f), t_53);
v0->f11 = t_54;
static const struct { int32_t len; char d[10]; } s_55 = { 9, { 112,114,111,109,101,110,97,100,101,0 } };
S_view_fields_Block * t_56 = f_below_view_fields(v1, ((tn_str *)&s_55));
v7 = t_56;
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 119,105,100,116,104,0 } };
float t_58 = v0->f12;
float t_59 = f_number_view_fields(v7, ((tn_str *)&s_57), t_58);
float t_60 = tn_max_f32((0.0f), t_59);
v0->f12 = t_60;
static const struct { int32_t len; char d[8]; } s_61 = { 7, { 115,117,114,102,97,99,101,0 } };
tn_str * t_62 = v0->f5;
tn_str * t_63 = f_word_view_fields(v7, ((tn_str *)&s_61), t_62);
tn_str * t_64 = tn_keep_ks(t_63, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f5), D); }
v0->f5 = t_64;
static const struct { int32_t len; char d[7]; } s_65 = { 6, { 115,116,97,105,114,115,0 } };
float t_66 = v0->f13;
float t_67 = f_number_view_fields(v1, ((tn_str *)&s_65), t_66);
v0->f13 = t_67;
static const struct { int32_t len; char d[7]; } s_68 = { 6, { 104,101,105,103,104,116,0 } };
float t_69 = v0->f14;
float t_70 = v0->f15;
S_shore_types__Range t_71 = f__range_shore_types(v1, ((tn_str *)&s_68), ((S_shore_types__Range){ .f0 = t_69, .f1 = t_70 }));
v8 = t_71;
float t_72 = v8.f0;
v0->f14 = t_72;
float t_73 = v8.f1;
v0->f15 = t_73;
static const struct { int32_t len; char d[6]; } s_74 = { 5, { 115,108,111,112,101,0 } };
float t_75 = v0->f16;
float t_76 = v0->f17;
S_shore_types__Range t_77 = f__range_shore_types(v1, ((tn_str *)&s_74), ((S_shore_types__Range){ .f0 = t_75, .f1 = t_76 }));
v9 = t_77;
float t_78 = v9.f0;
float t_79 = f_within_view_fields(t_78, (20.0f), (89.0f));
v0->f16 = t_79;
float t_80 = v9.f1;
float t_81 = v0->f16;
float t_82 = f_within_view_fields(t_80, t_81, (89.0f));
v0->f17 = t_82;
static const struct { int32_t len; char d[9]; } s_83 = { 8, { 116,111,112,87,105,100,116,104,0 } };
float t_84 = v0->f18;
float t_85 = f_number_view_fields(v1, ((tn_str *)&s_83), t_84);
float t_86 = tn_max_f32((0.0f), t_85);
v0->f18 = t_86;
int32_t t_87 = v0->f0;
if ((t_87 == 1)) {
static const struct { int32_t len; char d[8]; } s_88 = { 7, { 115,117,114,102,97,99,101,0 } };
tn_str * t_89 = v0->f6;
tn_str * t_90 = f_word_view_fields(v1, ((tn_str *)&s_88), t_89);
tn_str * t_91 = tn_keep_ks(t_90, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f6), D); }
v0->f6 = t_91;
static const struct { int32_t len; char d[4]; } s_92 = { 3, { 116,111,112,0 } };
tn_str * t_93 = v0->f7;
tn_str * t_94 = f_word_view_fields(v1, ((tn_str *)&s_92), t_93);
tn_str * t_95 = tn_keep_ks(t_94, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f7), D); }
v0->f7 = t_95;
}
static const struct { int32_t len; char d[7]; } s_96 = { 6, { 114,117,98,98,108,101,0 } };
uint8_t t_97 = v0->f21;
uint8_t t_98 = f__flag_shore_types(v1, ((tn_str *)&s_96), t_97);
v0->f21 = t_98;
static const struct { int32_t len; char d[5]; } s_99 = { 4, { 102,111,97,109,0 } };
uint8_t t_100 = v0->f22;
uint8_t t_101 = f__flag_shore_types(v1, ((tn_str *)&s_99), t_100);
v0->f22 = t_101;
static const struct { int32_t len; char d[6]; } s_102 = { 5, { 119,105,100,116,104,0 } };
float t_103 = v0->f19;
float t_104 = v0->f20;
S_shore_types__Range t_105 = f__range_shore_types(v1, ((tn_str *)&s_102), ((S_shore_types__Range){ .f0 = t_103, .f1 = t_104 }));
v10 = t_105;
float t_106 = v10.f0;
v0->f19 = t_106;
float t_107 = v10.f1;
v0->f20 = t_107;
int32_t t_108 = v0->f0;
uint8_t t_109 = (t_108 == 2);
if (!t_109) {
int32_t t_110 = v0->f0;
t_109 = (t_110 == 3);
}
if (t_109) {
static const struct { int32_t len; char d[8]; } s_111 = { 7, { 115,117,114,102,97,99,101,0 } };
tn_str * t_112 = v0->f8;
tn_str * t_113 = f_word_view_fields(v1, ((tn_str *)&s_111), t_112);
tn_str * t_114 = tn_keep_ks(t_113, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f8), D); }
v0->f8 = t_114;
}
static const struct { int32_t len; char d[5]; } s_115 = { 4, { 115,117,114,102,0 } };
uint8_t t_116 = v0->f23;
uint8_t t_117 = f__flag_shore_types(v1, ((tn_str *)&s_115), t_116);
v0->f23 = t_117;
static const struct { int32_t len; char d[6]; } s_118 = { 5, { 112,114,111,112,115,0 } };
S_game_rows_At t_119 = f_part_view_fields(v1, ((tn_str *)&s_118));
v11 = t_119;
int32_t t_120 = v11.f0;
if ((t_120 >= 0)) {
int32_t t_121 = f_kind_of_game_rows(v2, v11);
if ((t_121 != 4)) {
static const struct { int32_t len; char d[13]; } s_122 = { 12, { 115,104,111,114,101,32,116,121,112,101,32,39,0 } };
tn_str * t_123 = v0->f1;
static const struct { int32_t len; char d[26]; } s_124 = { 25, { 39,58,32,112,114,111,112,115,32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,0 } };
tn_str * t_125 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_122), t_123, ((tn_str *)&s_124) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_126 = tn_alloc(sizeof(V_93a359bc_282));
#else
tn_enum * t_126 = tn_alloc(sizeof(V_ea9277c9_282));
#endif
t_126->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_282 *)t_126)->f0 = t_125;
#else
((V_ea9277c9_282 *)t_126)->f0 = t_125;
#endif
return t_126;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_127 = tn_arr_new_in(ks, 0, 8, 16374562954);
{ static const int32_t D[] = { 0, 2, 8, 5, -1, 3, 32, 2, 0, 13, 8, 13, -1, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f25), D); }
#else
tn_arr * t_127 = tn_arr_new_in(ks, 0, 4, 16374562954);
{ static const int32_t D[] = { 0, 2, 4, 5, -1, 3, 24, 2, 0, 13, 4, 13, -1, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f25), D); }
#endif
v0->f25 = t_127;
tn_arr * t_128 = f_list_of_game_rows(v2, v11);
tn_arr * t_129 = t_128;
tn_side sv0; tn_side_enter(&sv0);
char *m_130 = tn_mark();
int64_t dr_131 = tn_del_in();
for (int64_t it_129 = 0; it_129 < t_129->len; it_129++) { tn_release(m_130); tn_del_round(dr_131);
v12 = ((S_game_rows_At *)t_129->p)[it_129];
S_view_fields_Block * t_132 = f_open_view_fields(v2, v12);
v13 = t_132;
static const struct { int32_t len; char d[6]; } s_133 = { 5, { 115,104,97,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_134 = { 0, { 0 } };
tn_str * t_135 = f_word_view_fields(v13, ((tn_str *)&s_133), ((tn_str *)&s_134));
v14 = t_135;
static const struct { int32_t len; char d[6]; } s_136 = { 5, { 109,111,100,101,108,0 } };
static const struct { int32_t len; char d[1]; } s_137 = { 0, { 0 } };
tn_str * t_138 = f_word_view_fields(v13, ((tn_str *)&s_136), ((tn_str *)&s_137));
v15 = t_138;
static const struct { int32_t len; char d[1]; } s_139 = { 0, { 0 } };
uint8_t t_140 = ((uint8_t)tn_streq(v14, ((tn_str *)&s_139)));
if (t_140) {
static const struct { int32_t len; char d[1]; } s_141 = { 0, { 0 } };
t_140 = ((uint8_t)tn_streq(v15, ((tn_str *)&s_141)));
}
if (t_140) {
static const struct { int32_t len; char d[13]; } s_142 = { 12, { 115,104,111,114,101,32,116,121,112,101,32,39,0 } };
tn_str * t_143 = v0->f1;
static const struct { int32_t len; char d[35]; } s_144 = { 34, { 39,58,32,97,32,112,114,111,112,32,110,101,101,100,115,32,34,115,104,97,112,101,34,32,111,114,32,34,109,111,100,101,108,34,0 } };
tn_str * t_145 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_142), t_143, ((tn_str *)&s_144) }, 3);
tn_str * t_146 = tn_keep_str(t_145, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_147 = tn_alloc_in(&sv0, sizeof(V_93a359bc_282));
#else
tn_enum * t_147 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_282));
#endif
t_147->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_282 *)t_147)->f0 = t_146;
#else
((V_ea9277c9_282 *)t_147)->f0 = t_146;
#endif
tn_enum * t_148 = t_147;
tn_side_exit(&sv0);
tn_enum * t_149 = t_148;
tn_del_out(dr_131);
return t_149;
}
tn_arr * t_150 = v0->f25;
tn_str * t_151 = tn_keep_ks(v14, (ks ? ks : &sv0));
tn_str * t_152 = tn_keep_ks(v15, (ks ? ks : &sv0));
static const struct { int32_t len; char d[8]; } s_153 = { 7, { 115,112,97,99,105,110,103,0 } };
float t_154 = f_number_view_fields(v13, ((tn_str *)&s_153), (20.0f));
float t_155 = tn_max_f32((1.0f), t_154);
static const struct { int32_t len; char d[6]; } s_156 = { 5, { 112,104,97,115,101,0 } };
float t_157 = f_number_view_fields(v13, ((tn_str *)&s_156), (0.0f));
static const struct { int32_t len; char d[7]; } s_158 = { 6, { 111,102,102,115,101,116,0 } };
float t_159 = f_number_view_fields(v13, ((tn_str *)&s_158), (-1.0f));
static const struct { int32_t len; char d[6]; } s_160 = { 5, { 115,99,97,108,101,0 } };
float t_161 = f_number_view_fields(v13, ((tn_str *)&s_160), (1.0f));
S_shore_types_Prop * t_162 = tn_alloc_in((ks ? ks : &sv0), sizeof(S_shore_types_Prop));
t_162->f0 = t_151;
t_162->f1 = t_152;
t_162->f2 = t_155;
t_162->f3 = t_157;
t_162->f4 = t_159;
t_162->f5 = t_161;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_150->len == t_150->cap, 0)) tn_grow_in(t_150, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(t_150->len == t_150->cap, 0)) tn_grow_in(t_150, 4, (ks ? ks : &sv0));
#endif
((S_shore_types_Prop * *)t_150->p)[t_150->len++] = t_162;
}
tn_release(m_130); tn_del_round(dr_131);
tn_side_exit(&sv0); tn_del_out(dr_131);
}
static const struct { int32_t len; char d[9]; } s_163 = { 8, { 116,101,120,116,117,114,101,115,0 } };
S_game_rows_At t_164 = f_part_view_fields(v1, ((tn_str *)&s_163));
S_game_rows_Object * t_165 = f_object_of(v2, t_164);
v16 = t_165;
tn_arr * t_166 = v16->f1;
int32_t t_167 = t_166->len;
int32_t t_168 = t_167;
tn_side sv1; tn_side_enter_ks(&sv1, ks, ksd);
char *m_169 = tn_mark();
int64_t dr_170 = tn_del_in();
tn_arr *r_171 = v16->f2; int64_t l_171 = r_171 ? r_171->len : 0; void *d_171 = r_171 ? r_171->p : 0;
tn_arr *r_172 = v16->f1; int64_t l_172 = r_172 ? r_172->len : 0; void *d_172 = r_172 ? r_172->p : 0;
tn_arr *r_173 = v16->f2; int64_t l_173 = r_173 ? r_173->len : 0; void *d_173 = r_173 ? r_173->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_168, l_171) && tn_fits(INT64_C(0), 0, t_168, l_172) && tn_fits(INT64_C(0), 0, t_168, l_173), 1), 1, 1.0)) {
for (v17 = 0; v17 < t_168; v17++) { tn_release(m_169); tn_del_round(dr_170); tn_side_round(&sv1);
S_game_rows_At t_174 = ((S_game_rows_At *)d_171)[(int64_t)v17];
uint8_t t_175 = f_is_text_view_fields(v2, t_174);
if (t_175) {
tn_map * t_176 = v0->f26;
int32_t t_177 = ((int32_t *)d_172)[(int64_t)v17];
tn_str * t_178 = f_text_of_game_rows(v2, t_177);
int64_t t_179 = (int64_t)v17;
int32_t t_180 = ((S_game_rows_At *)d_173)[t_179].f0;
tn_str * t_181 = f_text_of_game_rows(v2, t_180);
tn_str * t_182 = tn_keep_ks(t_181, (ks ? ks : &sv1));
static const int32_t D_183[] = { 0, 1 };
*(tn_str * *)tn_map_put_drop(t_176, (int64_t)t_178, 1, (ks ? ks : &sv1), D_183) = t_182;
}
}
} else {
for (v17 = 0; v17 < t_168; v17++) { tn_release(m_169); tn_del_round(dr_170); tn_side_round(&sv1);
tn_arr * t_184 = v16->f2;
int64_t t_185 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_185 >= (uint64_t)t_184->len, 0)) tn_panic(1, 16374562968, t_185, t_184->len);
S_game_rows_At t_186 = ((S_game_rows_At *)t_184->p)[t_185];
uint8_t t_187 = f_is_text_view_fields(v2, t_186);
if (t_187) {
tn_map * t_188 = v0->f26;
tn_arr * t_189 = v16->f1;
int64_t t_190 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_190 >= (uint64_t)t_189->len, 0)) tn_panic(1, 16374562968, t_190, t_189->len);
int32_t t_191 = ((int32_t *)t_189->p)[t_190];
tn_str * t_192 = f_text_of_game_rows(v2, t_191);
tn_arr * t_193 = v16->f2;
int64_t t_194 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_194 >= (uint64_t)t_193->len, 0)) tn_panic(1, 16374562968, t_194, t_193->len);
int32_t t_195 = ((S_game_rows_At *)t_193->p)[t_194].f0;
tn_str * t_196 = f_text_of_game_rows(v2, t_195);
tn_str * t_197 = tn_keep_ks(t_196, (ks ? ks : &sv1));
static const int32_t D_198[] = { 0, 1 };
*(tn_str * *)tn_map_put_drop(t_188, (int64_t)t_192, 1, (ks ? ks : &sv1), D_198) = t_197;
}
}
tn_release(m_169); tn_del_round(dr_170); tn_side_round(&sv1);
}
tn_side_exit(&sv1); tn_del_out(dr_170);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_199 = tn_alloc(sizeof(V_cb304823));
#else
tn_enum * t_199 = tn_alloc(sizeof(V_4c52b648));
#endif
t_199->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_cb304823 *)t_199)->f0 = v0;
#else
((V_4c52b648 *)t_199)->f0 = v0;
#endif
return t_199;
}
static inline int32_t f__place_shore_types(tn_arr * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
S_shore_types_ShoreType * t_4 = ((S_shore_types_ShoreType * *)d_3)[(int64_t)v2];
tn_str * t_5 = t_4->f1;
if (((uint8_t)tn_streq(t_5, v1))) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 16374562974, t_6, l_3);
S_shore_types_ShoreType * t_7 = ((S_shore_types_ShoreType * *)d_3)[t_6];
tn_str * t_8 = t_7->f1;
if (((uint8_t)tn_streq(t_8, v1))) {
return v2;
}
}

}

return (-1);
}
static inline S_shore_types_ShoreType * f__like_shore_types(S_shore_types_ShoreType * v0) {
int32_t t_1 = v0->f0;
tn_str * t_2 = v0->f1;
tn_str * t_3 = v0->f2;
tn_str * t_4 = v0->f3;
tn_str * t_5 = v0->f4;
tn_str * t_6 = v0->f5;
tn_str * t_7 = v0->f6;
tn_str * t_8 = v0->f7;
tn_str * t_9 = v0->f8;
float t_10 = v0->f9;
float t_11 = v0->f10;
float t_12 = v0->f11;
float t_13 = v0->f12;
float t_14 = v0->f13;
float t_15 = v0->f14;
float t_16 = v0->f15;
float t_17 = v0->f16;
float t_18 = v0->f17;
float t_19 = v0->f18;
float t_20 = v0->f19;
float t_21 = v0->f20;
uint8_t t_22 = v0->f21;
uint8_t t_23 = v0->f22;
uint8_t t_24 = v0->f23;
uint8_t t_25 = v0->f24;
tn_arr * t_26 = v0->f25;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_27 = tn_arr_copy(t_26, 8, 16374562983);
#else
tn_arr * t_27 = tn_arr_copy(t_26, 4, 16374562983);
#endif
tn_map * t_28 = v0->f26;
tn_map * t_29 = tn_map_copy(t_28, 1);
S_shore_types_ShoreType * t_30 = tn_alloc(sizeof(S_shore_types_ShoreType));
t_30->f0 = t_1;
t_30->f1 = t_2;
t_30->f2 = t_3;
t_30->f3 = t_4;
t_30->f4 = t_5;
t_30->f5 = t_6;
t_30->f6 = t_7;
t_30->f7 = t_8;
t_30->f8 = t_9;
t_30->f9 = t_10;
t_30->f10 = t_11;
t_30->f11 = t_12;
t_30->f12 = t_13;
t_30->f13 = t_14;
t_30->f14 = t_15;
t_30->f15 = t_16;
t_30->f16 = t_17;
t_30->f17 = t_18;
t_30->f18 = t_19;
t_30->f19 = t_20;
t_30->f20 = t_21;
t_30->f21 = t_22;
t_30->f22 = t_23;
t_30->f23 = t_24;
t_30->f24 = t_25;
t_30->f25 = t_27;
t_30->f26 = t_29;
return t_30;
}
static tn_enum * f_library_shore_types(S_game_rows_Doc * v0) {
S_view_fields_Block * v1;
uint8_t v2;
tn_arr * v3;
S_game_rows_Object * v4;
int32_t v5;
tn_str * v6;
S_view_fields_Block * v7;
int32_t v8;
S_shore_types_ShoreType * v9;
tn_str * v10;
int32_t v11;
tn_str * v12;
S_shore_types_ShoreType * v13;
S_shore_types_ShoreType * v14;
S_view_fields_Block * t_1 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
v1 = t_1;
S_game_rows_At t_2 = v1->f1;
int32_t t_3 = f_kind_of_game_rows(v0, t_2);
v2 = (t_3 == 0);
uint8_t t_4 = (!v2);
if (t_4) {
S_game_rows_At t_5 = v1->f1;
uint8_t t_6 = f_is_object_view_fields(v0, t_5);
t_4 = (!t_6);
}
if (t_4) {
static const struct { int32_t len; char d[53]; } s_7 = { 52, { 115,104,111,114,101,84,121,112,101,115,58,32,97,110,32,111,98,106,101,99,116,32,111,102,32,115,104,111,114,101,32,116,121,112,101,32,105,100,32,45,62,32,100,101,102,105,110,105,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_283));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_283));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_283 *)t_8)->f0 = ((tn_str *)&s_7);
#else
((V_ea9277c9_283 *)t_8)->f0 = ((tn_str *)&s_7);
#endif
return t_8;
}
tn_arr * t_9;
uint8_t t_10 = v2;
if (!t_10) {
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 98,117,105,108,116,105,110,0 } };
uint8_t t_12 = f_flag_view_fields(v1, ((tn_str *)&s_11), 1);
t_10 = t_12;
}
uint8_t t_13 = t_10;
switch (t_13) {
case INT64_C(1):
{
tn_arr * t_14 = f__library_shore_types();
t_9 = t_14;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 16374562996);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 16374562996);
#endif
t_9 = t_15;
break;
}
}
v3 = t_9;
S_game_rows_At t_16 = v1->f1;
S_game_rows_Object * t_17 = f_object_of(v0, t_16);
v4 = t_17;
tn_arr * t_18 = v4->f1;
int32_t t_19 = t_18->len;
int32_t t_20 = t_19;
{
for (v5 = 0; v5 < t_20; v5++) {
tn_arr * t_21 = v4->f1;
int64_t t_22 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16374562999, t_22, t_21->len);
int32_t t_23 = ((int32_t *)t_21->p)[t_22];
tn_str * t_24 = f_text_of_game_rows(v0, t_23);
v6 = t_24;
static const struct { int32_t len; char d[11]; } s_25 = { 10, { 99,101,108,108,77,101,116,101,114,115,0 } };
uint8_t t_26 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_25)));
if (!t_26) {
static const struct { int32_t len; char d[8]; } s_27 = { 7, { 98,117,105,108,116,105,110,0 } };
t_26 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_27)));
}
if (t_26) {
continue;
}
tn_arr * t_28 = v4->f2;
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16374563001, t_29, t_28->len);
S_game_rows_At t_30 = ((S_game_rows_At *)t_28->p)[t_29];
S_view_fields_Block * t_31 = f_open_view_fields(v0, t_30);
v7 = t_31;
S_game_rows_At t_32 = v7->f1;
uint8_t t_33 = f_is_object_view_fields(v0, t_32);
if ((!t_33)) {
static const struct { int32_t len; char d[13]; } s_34 = { 12, { 115,104,111,114,101,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[13]; } s_35 = { 12, { 39,58,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v6, ((tn_str *)&s_35) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_37 = tn_alloc(sizeof(V_93a359bc_283));
#else
tn_enum * t_37 = tn_alloc(sizeof(V_ea9277c9_283));
#endif
t_37->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_283 *)t_37)->f0 = t_36;
#else
((V_ea9277c9_283 *)t_37)->f0 = t_36;
#endif
return t_37;
}
int32_t t_38 = f__place_shore_types(v3, v6);
v8 = t_38;
S_shore_types_ShoreType * t_39;
uint8_t t_40 = (v8 >= 0);
switch (t_40) {
case INT64_C(1):
{
int64_t t_41 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v3->len, 0)) tn_panic(1, 16374563004, t_41, v3->len);
S_shore_types_ShoreType * t_42 = ((S_shore_types_ShoreType * *)v3->p)[t_41];
t_39 = t_42;
break;
}
default: {
S_shore_types_ShoreType * t_43 = f__new_shore_types();
t_39 = t_43;
break;
}
}
v9 = t_39;
uint8_t t_44 = (v8 < 0);
if (t_44) {
static const struct { int32_t len; char d[8]; } s_45 = { 7, { 101,120,116,101,110,100,115,0 } };
uint8_t t_46 = f_has_view_fields(v7, ((tn_str *)&s_45));
t_44 = t_46;
}
if (t_44) {
static const struct { int32_t len; char d[8]; } s_47 = { 7, { 101,120,116,101,110,100,115,0 } };
static const struct { int32_t len; char d[1]; } s_48 = { 0, { 0 } };
tn_str * t_49 = f_word_view_fields(v7, ((tn_str *)&s_47), ((tn_str *)&s_48));
v10 = t_49;
int32_t t_50 = f__place_shore_types(v3, v10);
v11 = t_50;
if ((v11 < 0)) {
static const struct { int32_t len; char d[13]; } s_51 = { 12, { 115,104,111,114,101,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[18]; } s_52 = { 17, { 39,58,32,117,110,107,110,111,119,110,32,98,97,115,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_53 = { 1, { 39,0 } };
tn_str * t_54 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_51), v6, ((tn_str *)&s_52), v10, ((tn_str *)&s_53) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_55 = tn_alloc(sizeof(V_93a359bc_283));
#else
tn_enum * t_55 = tn_alloc(sizeof(V_ea9277c9_283));
#endif
t_55->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_283 *)t_55)->f0 = t_54;
#else
((V_ea9277c9_283 *)t_55)->f0 = t_54;
#endif
return t_55;
}
int64_t t_56 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v3->len, 0)) tn_panic(1, 16374563009, t_56, v3->len);
S_shore_types_ShoreType * t_57 = ((S_shore_types_ShoreType * *)v3->p)[t_56];
S_shore_types_ShoreType * t_58 = f__like_shore_types(t_57);
v9 = t_58;
} else {
uint8_t t_59 = (v8 < 0);
if (t_59) {
static const struct { int32_t len; char d[5]; } s_60 = { 4, { 107,105,110,100,0 } };
uint8_t t_61 = f_has_view_fields(v7, ((tn_str *)&s_60));
t_59 = (!t_61);
}
if (t_59) {
static const struct { int32_t len; char d[13]; } s_62 = { 12, { 115,104,111,114,101,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[29]; } s_63 = { 28, { 39,58,32,110,101,101,100,115,32,34,107,105,110,100,34,32,111,114,32,34,101,120,116,101,110,100,115,34,0 } };
tn_str * t_64 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_62), v6, ((tn_str *)&s_63) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_65 = tn_alloc(sizeof(V_93a359bc_283));
#else
tn_enum * t_65 = tn_alloc(sizeof(V_ea9277c9_283));
#endif
t_65->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_283 *)t_65)->f0 = t_64;
#else
((V_ea9277c9_283 *)t_65)->f0 = t_64;
#endif
return t_65;
}
}
v9->f1 = v6;
v9->f24 = 0;
tn_str * t_66 = v9->f2;
static const struct { int32_t len; char d[1]; } s_67 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_66, ((tn_str *)&s_67)))) {
v9->f2 = v6;
}
S_shore_types_ShoreType * t_68;
tn_enum * t_69 = f__read_shore_types(v9, v7);
tn_enum * t_70 = t_69;
switch (t_70->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_cb304823 *)t_70)->f0;
#else
v13 = ((V_4c52b648 *)t_70)->f0;
#endif
t_68 = v13;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_282 *)t_70)->f0;
tn_enum * t_71 = tn_alloc(sizeof(V_93a359bc_283));
#else
v12 = ((V_ea9277c9_282 *)t_70)->f0;
tn_enum * t_71 = tn_alloc(sizeof(V_ea9277c9_283));
#endif
t_71->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_283 *)t_71)->f0 = v12;
#else
((V_ea9277c9_283 *)t_71)->f0 = v12;
#endif
return t_71;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v14 = t_68;
if ((v8 < 0)) {
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((S_shore_types_ShoreType * *)v3->p)[v3->len++] = v14;
}
}

}

float t_72;
uint8_t t_73 = v2;
switch (t_73) {
case INT64_C(1):
{
t_72 = (4.0f);
break;
}
default: {
static const struct { int32_t len; char d[11]; } s_74 = { 10, { 99,101,108,108,77,101,116,101,114,115,0 } };
float t_75 = f_number_view_fields(v1, ((tn_str *)&s_74), (4.0f));
float t_76 = tn_max_f32((0.1f), t_75);
t_72 = t_76;
break;
}
}
S_shore_types_Library * t_77 = tn_alloc(sizeof(S_shore_types_Library));
t_77->f0 = t_72;
t_77->f1 = v3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_78 = tn_alloc(sizeof(V_60afe2ab));
#else
tn_enum * t_78 = tn_alloc(sizeof(V_9fa128ed));
#endif
t_78->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_60afe2ab *)t_78)->f0 = t_77;
#else
((V_9fa128ed *)t_78)->f0 = t_77;
#endif
return t_78;
}
static inline float f__bit_shore_types(uint8_t v0) {
float t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = (1.0f);
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return t_1;
}
static void f_put_shore_types(S_shore_types_ShoreType * v0, tn_arr * v1, void * v2) {
float v3;
tn_str * v4;
S_shore_types_Prop * v5;
tn_str * v6;
int32_t t_1 = v0->f0;
float t_2 = v0->f9;
float t_3 = v0->f10;
float t_4 = v0->f11;
float t_5 = v0->f12;
float t_6 = v0->f13;
float t_7 = v0->f14;
float t_8 = v0->f15;
float t_9 = v0->f16;
float t_10 = v0->f17;
float t_11 = v0->f18;
uint8_t t_12 = v0->f21;
float t_13 = f__bit_shore_types(t_12);
uint8_t t_14 = v0->f22;
float t_15 = f__bit_shore_types(t_14);
float t_16 = v0->f19;
float t_17 = v0->f20;
uint8_t t_18 = v0->f23;
float t_19 = f__bit_shore_types(t_18);
uint8_t t_20 = v0->f24;
float t_21 = f__bit_shore_types(t_20);
tn_arr * t_22 = v0->f25;
int32_t t_23 = t_22->len;
tn_arr * t_24 = tn_del_arr_new(0, 18, 4, 5183, 16374563026);
((float *)t_24->p)[0] = ((float)t_1);
((float *)t_24->p)[1] = t_2;
((float *)t_24->p)[2] = t_3;
((float *)t_24->p)[3] = t_4;
((float *)t_24->p)[4] = t_5;
((float *)t_24->p)[5] = t_6;
((float *)t_24->p)[6] = t_7;
((float *)t_24->p)[7] = t_8;
((float *)t_24->p)[8] = t_9;
((float *)t_24->p)[9] = t_10;
((float *)t_24->p)[10] = t_11;
((float *)t_24->p)[11] = t_13;
((float *)t_24->p)[12] = t_15;
((float *)t_24->p)[13] = t_16;
((float *)t_24->p)[14] = t_17;
((float *)t_24->p)[15] = t_19;
((float *)t_24->p)[16] = t_21;
((float *)t_24->p)[17] = ((float)t_23);
tn_arr * t_25 = t_24;
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) {
v3 = ((float *)t_25->p)[it_25];
tn_del_alive(v1, 0, 16374563029);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = v3;
}


tn_str * t_26 = v0->f1;
tn_str * t_27 = v0->f2;
tn_str * t_28 = v0->f3;
tn_str * t_29 = v0->f4;
tn_str * t_30 = v0->f5;
tn_str * t_31 = v0->f6;
tn_str * t_32 = v0->f7;
tn_str * t_33 = v0->f8;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_34 = tn_arr_new(8, 8, 16374563030);
#else
tn_arr * t_34 = tn_arr_new(8, 4, 16374563030);
#endif
((tn_str * *)t_34->p)[0] = t_26;
((tn_str * *)t_34->p)[1] = t_27;
((tn_str * *)t_34->p)[2] = t_28;
((tn_str * *)t_34->p)[3] = t_29;
((tn_str * *)t_34->p)[4] = t_30;
((tn_str * *)t_34->p)[5] = t_31;
((tn_str * *)t_34->p)[6] = t_32;
((tn_str * *)t_34->p)[7] = t_33;
tn_arr * t_35 = t_34;
for (int64_t it_35 = 0; it_35 < t_35->len; it_35++) {
v4 = ((tn_str * *)t_35->p)[it_35];
((void (*)(void *, tn_str *))*(void **)v2)(v2, v4);
}


tn_arr * t_36 = v0->f25;
tn_arr * t_37 = t_36;
for (int64_t it_37 = 0; it_37 < t_37->len; it_37++) {
v5 = ((S_shore_types_Prop * *)t_37->p)[it_37];
float t_38 = v5->f2;
tn_del_alive(v1, 0, 16374563032);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_38;
float t_39 = v5->f3;
tn_del_alive(v1, 0, 16374563033);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_39;
float t_40 = v5->f4;
tn_del_alive(v1, 0, 16374563034);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_40;
float t_41 = v5->f5;
tn_del_alive(v1, 0, 16374563035);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_41;
tn_str * t_42 = v5->f0;
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_42);
tn_str * t_43 = v5->f1;
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_43);
}


tn_map * t_44 = v0->f26;
int32_t t_45 = t_44->len;
tn_del_alive(v1, 0, 16374563039);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = ((float)t_45);
tn_map * t_46 = v0->f26;
tn_arr * t_47 = tn_map_keys(t_46, 10, 16374563040);
tn_arr * t_48 = t_47;
for (int64_t it_48 = 0; it_48 < t_48->len; it_48++) {
v6 = ((tn_str * *)t_48->p)[it_48];
((void (*)(void *, tn_str *))*(void **)v2)(v2, v6);
tn_map * t_49 = v0->f26;
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
tn_str * *p_51 = tn_map_find(t_49, (int64_t)v6, 1);
tn_str * t_52 = p_51 ? *p_51 : ((tn_str *)&s_50);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_52);
}


}
static S_json_tree_Tree * f__number_shore_types(float v0, int32_t v1) {
S_json_tree_Tree * t_1 = f_decimals_json_tree(((double)v0), v1);
return t_1;
}
static S_json_tree_Tree * f__pair_shore_types(float v0, float v1) {
S_json_tree_Tree * t_1 = f__number_shore_types(v0, 2);
S_json_tree_Tree * t_2 = f__number_shore_types(v1, 2);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(2, 8, 16374563048);
#else
tn_arr * t_3 = tn_arr_new(2, 4, 16374563048);
#endif
((S_json_tree_Tree * *)t_3->p)[0] = t_1;
((S_json_tree_Tree * *)t_3->p)[1] = t_2;
S_json_tree_Tree * t_4 = f_list_json_tree(t_3);
return t_4;
}
static inline void f__add_shore_types(S_json_tree_Tree * v0, tn_str * v1, S_json_tree_Tree * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
tn_str * t_2 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_2;
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, 8, ks);
#else
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, 4, ks);
#endif
((S_json_tree_Tree * *)t_3->p)[t_3->len++] = v2;
}
static tn_str * f_said_of(tn_arr * v0, tn_arr * v1) {
int32_t v2;
S_json_tree_Tree * v3;
tn_arr * v4;
int32_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563057, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3 = tn_f2i32(t_2);
v2 = t_3;
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 107,105,110,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(3, 8, 16374563058);
#else
tn_arr * t_7 = tn_arr_new(3, 4, 16374563058);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[2] = ((tn_str *)&s_6);
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563058, t_8, v1->len);
tn_str * t_9 = ((tn_str * *)v1->p)[t_8];
S_json_tree_Tree * t_10 = f_text_json_tree(t_9);
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563058, t_11, v1->len);
tn_str * t_12 = ((tn_str * *)v1->p)[t_11];
S_json_tree_Tree * t_13 = f_text_json_tree(t_12);
tn_arr * t_14 = f__kinds_shore_types();
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16374563058, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
S_json_tree_Tree * t_17 = f_text_json_tree(t_16);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_18 = tn_arr_new(3, 8, 16374563058);
#else
tn_arr * t_18 = tn_arr_new(3, 4, 16374563058);
#endif
((S_json_tree_Tree * *)t_18->p)[0] = t_10;
((S_json_tree_Tree * *)t_18->p)[1] = t_13;
((S_json_tree_Tree * *)t_18->p)[2] = t_17;
S_json_tree_Tree * t_19 = f_object_json_tree(t_7, t_18);
v3 = t_19;
if ((v2 == 0)) {
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 119,97,108,108,0 } };
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 104,101,105,103,104,116,0 } };
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 115,117,114,102,97,99,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_23 = tn_arr_new(2, 8, 16374563060);
#else
tn_arr * t_23 = tn_arr_new(2, 4, 16374563060);
#endif
((tn_str * *)t_23->p)[0] = ((tn_str *)&s_21);
((tn_str * *)t_23->p)[1] = ((tn_str *)&s_22);
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563060, t_24, v0->len);
float t_25 = ((float *)v0->p)[t_24];
S_json_tree_Tree * t_26 = f__number_shore_types(t_25, 2);
int64_t t_27 = (int64_t)2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563060, t_27, v1->len);
tn_str * t_28 = ((tn_str * *)v1->p)[t_27];
S_json_tree_Tree * t_29 = f_text_json_tree(t_28);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_30 = tn_arr_new(2, 8, 16374563060);
#else
tn_arr * t_30 = tn_arr_new(2, 4, 16374563060);
#endif
((S_json_tree_Tree * *)t_30->p)[0] = t_26;
((S_json_tree_Tree * *)t_30->p)[1] = t_29;
S_json_tree_Tree * t_31 = f_object_json_tree(t_23, t_30);
f__add_shore_types(v3, ((tn_str *)&s_20), t_31);
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 101,100,103,101,0 } };
static const struct { int32_t len; char d[8]; } s_33 = { 7, { 112,97,114,97,112,101,116,0 } };
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 104,101,105,103,104,116,0 } };
static const struct { int32_t len; char d[5]; } s_35 = { 4, { 112,111,115,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_36 = tn_arr_new(3, 8, 16374563061);
#else
tn_arr * t_36 = tn_arr_new(3, 4, 16374563061);
#endif
((tn_str * *)t_36->p)[0] = ((tn_str *)&s_33);
((tn_str * *)t_36->p)[1] = ((tn_str *)&s_34);
((tn_str * *)t_36->p)[2] = ((tn_str *)&s_35);
int64_t t_37 = (int64_t)3;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563061, t_37, v1->len);
tn_str * t_38 = ((tn_str * *)v1->p)[t_37];
S_json_tree_Tree * t_39 = f_text_json_tree(t_38);
int64_t t_40 = (int64_t)2;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563061, t_40, v0->len);
float t_41 = ((float *)v0->p)[t_40];
S_json_tree_Tree * t_42 = f__number_shore_types(t_41, 2);
int64_t t_43 = (int64_t)3;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563061, t_43, v0->len);
float t_44 = ((float *)v0->p)[t_43];
S_json_tree_Tree * t_45 = f__number_shore_types(t_44, 2);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_46 = tn_arr_new(3, 8, 16374563061);
#else
tn_arr * t_46 = tn_arr_new(3, 4, 16374563061);
#endif
((S_json_tree_Tree * *)t_46->p)[0] = t_39;
((S_json_tree_Tree * *)t_46->p)[1] = t_42;
((S_json_tree_Tree * *)t_46->p)[2] = t_45;
S_json_tree_Tree * t_47 = f_object_json_tree(t_36, t_46);
f__add_shore_types(v3, ((tn_str *)&s_32), t_47);
static const struct { int32_t len; char d[10]; } s_48 = { 9, { 112,114,111,109,101,110,97,100,101,0 } };
static const struct { int32_t len; char d[6]; } s_49 = { 5, { 119,105,100,116,104,0 } };
static const struct { int32_t len; char d[8]; } s_50 = { 7, { 115,117,114,102,97,99,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_51 = tn_arr_new(2, 8, 16374563062);
#else
tn_arr * t_51 = tn_arr_new(2, 4, 16374563062);
#endif
((tn_str * *)t_51->p)[0] = ((tn_str *)&s_49);
((tn_str * *)t_51->p)[1] = ((tn_str *)&s_50);
int64_t t_52 = (int64_t)4;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563062, t_52, v0->len);
float t_53 = ((float *)v0->p)[t_52];
S_json_tree_Tree * t_54 = f__number_shore_types(t_53, 2);
int64_t t_55 = (int64_t)4;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563062, t_55, v1->len);
tn_str * t_56 = ((tn_str * *)v1->p)[t_55];
S_json_tree_Tree * t_57 = f_text_json_tree(t_56);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_58 = tn_arr_new(2, 8, 16374563062);
#else
tn_arr * t_58 = tn_arr_new(2, 4, 16374563062);
#endif
((S_json_tree_Tree * *)t_58->p)[0] = t_54;
((S_json_tree_Tree * *)t_58->p)[1] = t_57;
S_json_tree_Tree * t_59 = f_object_json_tree(t_51, t_58);
f__add_shore_types(v3, ((tn_str *)&s_48), t_59);
static const struct { int32_t len; char d[7]; } s_60 = { 6, { 115,116,97,105,114,115,0 } };
int64_t t_61 = (int64_t)5;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563063, t_61, v0->len);
float t_62 = ((float *)v0->p)[t_61];
S_json_tree_Tree * t_63 = f__number_shore_types(t_62, 1);
f__add_shore_types(v3, ((tn_str *)&s_60), t_63);
} else {
if ((v2 == 1)) {
static const struct { int32_t len; char d[7]; } s_64 = { 6, { 104,101,105,103,104,116,0 } };
int64_t t_65 = (int64_t)6;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563065, t_65, v0->len);
float t_66 = ((float *)v0->p)[t_65];
int64_t t_67 = (int64_t)7;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563065, t_67, v0->len);
float t_68 = ((float *)v0->p)[t_67];
S_json_tree_Tree * t_69 = f__pair_shore_types(t_66, t_68);
f__add_shore_types(v3, ((tn_str *)&s_64), t_69);
static const struct { int32_t len; char d[6]; } s_70 = { 5, { 115,108,111,112,101,0 } };
int64_t t_71 = (int64_t)8;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563066, t_71, v0->len);
float t_72 = ((float *)v0->p)[t_71];
int64_t t_73 = (int64_t)9;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563066, t_73, v0->len);
float t_74 = ((float *)v0->p)[t_73];
S_json_tree_Tree * t_75 = f__pair_shore_types(t_72, t_74);
f__add_shore_types(v3, ((tn_str *)&s_70), t_75);
static const struct { int32_t len; char d[9]; } s_76 = { 8, { 116,111,112,87,105,100,116,104,0 } };
int64_t t_77 = (int64_t)10;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563067, t_77, v0->len);
float t_78 = ((float *)v0->p)[t_77];
S_json_tree_Tree * t_79 = f__number_shore_types(t_78, 2);
f__add_shore_types(v3, ((tn_str *)&s_76), t_79);
static const struct { int32_t len; char d[8]; } s_80 = { 7, { 115,117,114,102,97,99,101,0 } };
int64_t t_81 = (int64_t)5;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563068, t_81, v1->len);
tn_str * t_82 = ((tn_str * *)v1->p)[t_81];
S_json_tree_Tree * t_83 = f_text_json_tree(t_82);
f__add_shore_types(v3, ((tn_str *)&s_80), t_83);
static const struct { int32_t len; char d[4]; } s_84 = { 3, { 116,111,112,0 } };
int64_t t_85 = (int64_t)6;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563069, t_85, v1->len);
tn_str * t_86 = ((tn_str * *)v1->p)[t_85];
S_json_tree_Tree * t_87 = f_text_json_tree(t_86);
f__add_shore_types(v3, ((tn_str *)&s_84), t_87);
static const struct { int32_t len; char d[7]; } s_88 = { 6, { 114,117,98,98,108,101,0 } };
int64_t t_89 = (int64_t)11;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563070, t_89, v0->len);
float t_90 = ((float *)v0->p)[t_89];
S_json_tree_Tree * t_91 = f_flag_json_tree((t_90 != (0.0f)));
f__add_shore_types(v3, ((tn_str *)&s_88), t_91);
static const struct { int32_t len; char d[5]; } s_92 = { 4, { 102,111,97,109,0 } };
int64_t t_93 = (int64_t)12;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563071, t_93, v0->len);
float t_94 = ((float *)v0->p)[t_93];
S_json_tree_Tree * t_95 = f_flag_json_tree((t_94 != (0.0f)));
f__add_shore_types(v3, ((tn_str *)&s_92), t_95);
} else {
static const struct { int32_t len; char d[6]; } s_96 = { 5, { 119,105,100,116,104,0 } };
int64_t t_97 = (int64_t)13;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563073, t_97, v0->len);
float t_98 = ((float *)v0->p)[t_97];
int64_t t_99 = (int64_t)14;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563073, t_99, v0->len);
float t_100 = ((float *)v0->p)[t_99];
S_json_tree_Tree * t_101 = f__pair_shore_types(t_98, t_100);
f__add_shore_types(v3, ((tn_str *)&s_96), t_101);
static const struct { int32_t len; char d[8]; } s_102 = { 7, { 115,117,114,102,97,99,101,0 } };
int64_t t_103 = (int64_t)7;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563074, t_103, v1->len);
tn_str * t_104 = ((tn_str * *)v1->p)[t_103];
S_json_tree_Tree * t_105 = f_text_json_tree(t_104);
f__add_shore_types(v3, ((tn_str *)&s_102), t_105);
static const struct { int32_t len; char d[5]; } s_106 = { 4, { 115,117,114,102,0 } };
int64_t t_107 = (int64_t)15;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563075, t_107, v0->len);
float t_108 = ((float *)v0->p)[t_107];
S_json_tree_Tree * t_109 = f_flag_json_tree((t_108 != (0.0f)));
f__add_shore_types(v3, ((tn_str *)&s_106), t_109);
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_110 = tn_arr_new(0, 8, 16374563077);
#else
tn_arr * t_110 = tn_arr_new(0, 4, 16374563077);
#endif
v4 = t_110;
int64_t t_111 = ((int64_t)18 - (int64_t)1);
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563078, t_111, v0->len);
float t_112 = ((float *)v0->p)[t_111];
int32_t t_113 = tn_f2i32(t_112);
int32_t t_114 = t_113;
{
for (v5 = 0; v5 < t_114; v5++) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_115 = tn_arr_new(0, 8, 16374563079);
#else
tn_arr * t_115 = tn_arr_new(0, 4, 16374563079);
#endif
v6 = t_115;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_116 = tn_arr_new(0, 8, 16374563080);
#else
tn_arr * t_116 = tn_arr_new(0, 4, 16374563080);
#endif
v7 = t_116;
tn_side sv0; tn_side_enter(&sv0);
char *m_117 = tn_mark();
int64_t dr_118 = tn_del_in();
{
for (v8 = 0; v8 < 2; v8++) { tn_release(m_117); tn_del_round(dr_118);
int32_t t_119; if (__builtin_expect(__builtin_mul_overflow(v5, 2, &t_119), 0)) tn_panic(217, 16374563082, 0, 0);
int32_t t_120; if (__builtin_expect(__builtin_add_overflow(8, t_119, &t_120), 0)) tn_panic(217, 16374563082, 0, 0);
int32_t t_121; if (__builtin_expect(__builtin_add_overflow(t_120, v8, &t_121), 0)) tn_panic(217, 16374563082, 0, 0);
int64_t t_122 = (int64_t)t_121;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563082, t_122, v1->len);
tn_str * t_123 = ((tn_str * *)v1->p)[t_122];
static const struct { int32_t len; char d[1]; } s_124 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_123, ((tn_str *)&s_124)))) {
tn_str * t_125;
uint8_t t_126 = (v8 == 0);
switch (t_126) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_127 = { 5, { 115,104,97,112,101,0 } };
t_125 = ((tn_str *)&s_127);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_128 = { 5, { 109,111,100,101,108,0 } };
t_125 = ((tn_str *)&s_128);
break;
}
}
tn_str * t_129 = tn_keep_str(t_125, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, &sv0);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv0);
#endif
((tn_str * *)v6->p)[v6->len++] = t_129;
int32_t t_130; if (__builtin_expect(__builtin_mul_overflow(v5, 2, &t_130), 0)) tn_panic(217, 16374563084, 0, 0);
int32_t t_131; if (__builtin_expect(__builtin_add_overflow(8, t_130, &t_131), 0)) tn_panic(217, 16374563084, 0, 0);
int32_t t_132; if (__builtin_expect(__builtin_add_overflow(t_131, v8, &t_132), 0)) tn_panic(217, 16374563084, 0, 0);
int64_t t_133 = (int64_t)t_132;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563084, t_133, v1->len);
tn_str * t_134 = ((tn_str * *)v1->p)[t_133];
S_json_tree_Tree * t_135 = f_text_json_tree(t_134);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_136[] = { 0, 3, 28, 3, 0, 11, 8, 12, 16, 16, -1, 1, 2, 8, 11, -1, 2, 8, 1, -1 };
#else
static const int32_t D_136[] = { 0, 3, 16, 3, 4, 11, 8, 12, 12, 16, -1, 1, 2, 4, 11, -1, 2, 4, 1, -1 };
#endif
S_json_tree_Tree * t_137 = tn_keep_made(t_135, &sv0, D_136);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((S_json_tree_Tree * *)v7->p)[v7->len++] = t_137;
}
}
tn_release(m_117); tn_del_round(dr_118);
}
tn_side_exit(&sv0); tn_del_out(dr_118);
static const struct { int32_t len; char d[8]; } s_138 = { 7, { 115,112,97,99,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = ((tn_str *)&s_138);
int32_t t_139; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_139), 0)) tn_panic(217, 16374563088, 0, 0);
int32_t t_140; if (__builtin_expect(__builtin_add_overflow(18, t_139, &t_140), 0)) tn_panic(217, 16374563088, 0, 0);
int64_t t_141 = (int64_t)t_140;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563088, t_141, v0->len);
float t_142 = ((float *)v0->p)[t_141];
S_json_tree_Tree * t_143 = f__number_shore_types(t_142, 2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((S_json_tree_Tree * *)v7->p)[v7->len++] = t_143;
S_json_tree_Tree * t_144 = f_object_json_tree(v6, v7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((S_json_tree_Tree * *)v4->p)[v4->len++] = t_144;
}

}

static const struct { int32_t len; char d[6]; } s_145 = { 5, { 112,114,111,112,115,0 } };
S_json_tree_Tree * t_146 = f_list_json_tree(v4);
f__add_shore_types(v3, ((tn_str *)&s_145), t_146);
static const struct { int32_t len; char d[8]; } s_147 = { 7, { 98,117,105,108,116,105,110,0 } };
int64_t t_148 = (int64_t)16;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563092, t_148, v0->len);
float t_149 = ((float *)v0->p)[t_148];
S_json_tree_Tree * t_150 = f_flag_json_tree((t_149 != (0.0f)));
f__add_shore_types(v3, ((tn_str *)&s_147), t_150);
tn_str * t_151 = f_write_json_tree(v3);
return t_151;
}
static tn_enum * f_network_shore_types(S_game_rows_Doc * v0, tn_arr * v1, void * v2) {
S_view_fields_Block * v3;
tn_arr * v4;
S_game_rows_At v5;
tn_arr * v6;
S_game_rows_At v7;
tn_str * v8;
int32_t v9;
S_game_rows_Object * v10;
int32_t v11;
tn_str * v12;
S_view_fields_Block * t_1 = f_open_view_fields(v0, ((S_game_rows_At){ .f0 = 0 }));
v3 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5185, 16374563106);
v4 = t_2;
S_game_rows_At t_3 = v3->f1;
int32_t t_4 = f_kind_of_game_rows(v0, t_3);
if ((t_4 == 0)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_5->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_5)->f0 = v4;
#else
((V_9cbc26ad_15 *)t_5)->f0 = v4;
#endif
return t_5;
}
S_game_rows_At t_6 = v3->f1;
uint8_t t_7 = f_is_object_view_fields(v0, t_6);
if ((!t_7)) {
static const struct { int32_t len; char d[38]; } s_8 = { 37, { 119,97,116,101,114,78,101,116,119,111,114,107,58,32,97,110,32,111,98,106,101,99,116,32,119,105,116,104,32,34,98,111,100,105,101,115,34,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_24 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 98,111,100,105,101,115,0 } };
S_game_rows_At t_11 = f_part_view_fields(v3, ((tn_str *)&s_10));
v5 = t_11;
int32_t t_12 = f_kind_of_game_rows(v0, v5);
uint8_t t_13 = (t_12 != 0);
if (t_13) {
int32_t t_14 = f_kind_of_game_rows(v0, v5);
t_13 = (t_14 != 4);
}
if (t_13) {
static const struct { int32_t len; char d[30]; } s_15 = { 29, { 119,97,116,101,114,78,101,116,119,111,114,107,46,98,111,100,105,101,115,58,32,97,110,32,97,114,114,97,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_16 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_16 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_16->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_16)->f0 = ((tn_str *)&s_15);
#else
((V_ea9277c9_24 *)t_16)->f0 = ((tn_str *)&s_15);
#endif
return t_16;
}
tn_arr * t_17 = tn_del_arr_new(0, 0, 4, 5180, 16374563111);
v6 = t_17;
tn_arr * t_18 = f_list_of_game_rows(v0, v5);
tn_arr * t_19 = t_18;
for (int64_t it_19 = 0; it_19 < t_19->len; it_19++) {
v7 = ((S_game_rows_At *)t_19->p)[it_19];
int32_t t_20;
S_view_fields_Block * t_21 = f_open_view_fields(v0, v7);
tn_enum * t_22 = f__body_shore_types(t_21, v6, v1, v4, v2);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
v9 = ((V_c7488975 *)t_23)->f0;
t_20 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_11 *)t_23)->f0;
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_24));
#else
v8 = ((V_ea9277c9_11 *)t_23)->f0;
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_24)->f0 = v8;
#else
((V_ea9277c9_24 *)t_24)->f0 = v8;
#endif
return t_24;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_del_alive(v6, 0, 16374563112);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = t_20;
}


static const struct { int32_t len; char d[6]; } s_25 = { 5, { 116,105,108,101,115,0 } };
S_game_rows_At t_26 = f_part_view_fields(v3, ((tn_str *)&s_25));
S_game_rows_Object * t_27 = f_object_of(v0, t_26);
v10 = t_27;
tn_arr * t_28 = v10->f1;
int32_t t_29 = t_28->len;
int32_t t_30 = t_29;
{
for (v11 = 0; v11 < t_30; v11++) {
tn_arr * t_31 = v10->f2;
int64_t t_32 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16374563115, t_32, t_31->len);
S_game_rows_At t_33 = ((S_game_rows_At *)t_31->p)[t_32];
static const struct { int32_t len; char d[1]; } s_34 = { 0, { 0 } };
tn_str * t_35 = f_word_game_rows(v0, t_33, ((tn_str *)&s_34));
v12 = t_35;
int32_t t_36 = v12->len;
if ((t_36 == 1)) {
tn_arr * t_37 = v10->f1;
int64_t t_38 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16374563117, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
tn_str * t_40 = f_text_of_game_rows(v0, t_39);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_40);
((void (*)(void *, tn_str *))*(void **)v2)(v2, v12);
}
}

}

#if __SIZEOF_POINTER__ == 8
tn_enum * t_41 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_41 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_41->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_41)->f0 = v4;
#else
((V_9cbc26ad_15 *)t_41)->f0 = v4;
#endif
return t_41;
}
static tn_enum * f__body_shore_types(S_view_fields_Block * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, void * v4) {
S_game_rows_Doc * v5;
tn_str * v6;
int64_t v7;
int32_t v8;
tn_str * v9;
tn_str * v10;
int32_t v11;
uint8_t v12;
S_game_rows_At v13;
tn_arr * v14;
int32_t v15;
S_game_rows_At v16;
tn_arr * v17;
float v18;
tn_str * v19;
float v20;
S_game_rows_At v21;
tn_arr * v22;
tn_arr * v23;
S_game_rows_At v24;
S_view_fields_Block * v25;
float v26;
float v27;
tn_str * v28;
tn_str * v29;
int64_t v30;
S_game_rows_Doc * t_1 = v0->f0;
v5 = t_1;
int64_t t_2;
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 105,100,0 } };
S_game_rows_At t_4 = f_part_view_fields(v0, ((tn_str *)&s_3));
int32_t t_5 = v1->len;
tn_enum * t_6 = f_whole_at_data_fields(v5, t_4, (((int64_t)((int64_t)t_5)) + INT64_C(1)));
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
v7 = ((V_ccf3b86e *)t_7)->f0;
t_2 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_20 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_11));
#else
v6 = ((V_ea9277c9_20 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_8)->f0 = v6;
#else
((V_ea9277c9_11 *)t_8)->f0 = v6;
#endif
return t_8;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int32_t t_9 = f_narrow_data_fields(t_2);
v8 = t_9;
static const struct { int32_t len; char d[12]; } s_10 = { 11, { 119,97,116,101,114,32,98,111,100,121,32,0 } };
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, v8);
tn_str * t_13 = tn_concat(((tn_str *)&s_10), t_12);
v9 = t_13;
int32_t t_14 = (int32_t)tn_index_i32(v1, (int64_t)((int64_t)v8));
if ((t_14 >= 0)) {
static const struct { int32_t len; char d[23]; } s_15 = { 22, { 58,32,116,104,101,32,105,100,32,105,115,32,117,115,101,100,32,116,119,105,99,101,0 } };
tn_str * t_16 = tn_concat(v9, ((tn_str *)&s_15));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_17 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_17 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_17->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_17)->f0 = t_16;
#else
((V_ea9277c9_11 *)t_17)->f0 = t_16;
#endif
return t_17;
}
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 107,105,110,100,0 } };
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 114,105,118,101,114,0 } };
tn_str * t_20 = f_word_view_fields(v0, ((tn_str *)&s_18), ((tn_str *)&s_19));
v10 = t_20;
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 115,116,114,97,105,116,0 } };
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 114,105,118,101,114,0 } };
static const struct { int32_t len; char d[4]; } s_23 = { 3, { 115,101,97,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_24 = tn_arr_new(3, 8, 16374563131);
#else
tn_arr * t_24 = tn_arr_new(3, 4, 16374563131);
#endif
((tn_str * *)t_24->p)[0] = ((tn_str *)&s_21);
((tn_str * *)t_24->p)[1] = ((tn_str *)&s_22);
((tn_str * *)t_24->p)[2] = ((tn_str *)&s_23);
int32_t t_25 = (int32_t)tn_index_str(t_24, (int64_t)v10);
v11 = t_25;
if ((v11 < 0)) {
static const struct { int32_t len; char d[17]; } s_26 = { 16, { 58,32,117,110,107,110,111,119,110,32,107,105,110,100,32,39,0 } };
static const struct { int32_t len; char d[25]; } s_27 = { 24, { 39,32,40,115,116,114,97,105,116,32,124,32,114,105,118,101,114,32,124,32,115,101,97,41,0 } };
tn_str * t_28 = tn_concat_n((tn_str *[]){ v9, ((tn_str *)&s_26), v10, ((tn_str *)&s_27) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_29 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_29 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_29->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_29)->f0 = t_28;
#else
((V_ea9277c9_11 *)t_29)->f0 = t_28;
#endif
return t_29;
}
v12 = (v11 == 2);
S_game_rows_At t_30;
uint8_t t_31 = v12;
if (t_31) {
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 115,104,111,114,101,0 } };
uint8_t t_33 = f_has_view_fields(v0, ((tn_str *)&s_32));
t_31 = t_33;
}
uint8_t t_34 = t_31;
switch (t_34) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_35 = { 5, { 115,104,111,114,101,0 } };
S_game_rows_At t_36 = f_part_view_fields(v0, ((tn_str *)&s_35));
t_30 = t_36;
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 112,111,105,110,116,115,0 } };
S_game_rows_At t_38 = f_part_view_fields(v0, ((tn_str *)&s_37));
t_30 = t_38;
break;
}
}
v13 = t_30;
int32_t t_39 = f_kind_of_game_rows(v5, v13);
uint8_t t_40 = (t_39 != 4);
if (!t_40) {
int32_t t_41 = f_size_of_game_rows(v5, v13);
t_40 = (t_41 < 2);
}
if (t_40) {
tn_str * t_42;
uint8_t t_43 = v12;
switch (t_43) {
case INT64_C(1):
{
static const struct { int32_t len; char d[43]; } s_44 = { 42, { 58,32,34,115,104,111,114,101,34,32,110,101,101,100,115,32,97,116,32,108,101,97,115,116,32,116,119,111,32,112,111,105,110,116,115,32,91,120,44,32,122,93,0 } };
t_42 = ((tn_str *)&s_44);
break;
}
default: {
static const struct { int32_t len; char d[51]; } s_45 = { 50, { 58,32,34,112,111,105,110,116,115,34,32,110,101,101,100,115,32,97,116,32,108,101,97,115,116,32,116,119,111,32,112,111,105,110,116,115,32,91,120,44,32,122,44,32,119,105,100,116,104,93,0 } };
t_42 = ((tn_str *)&s_45);
break;
}
}
tn_str * t_46 = tn_concat(v9, t_42);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_47 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_47 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_47->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_47)->f0 = t_46;
#else
((V_ea9277c9_11 *)t_47)->f0 = t_46;
#endif
return t_47;
}
tn_arr * t_48 = f_list_of_game_rows(v5, v13);
v14 = t_48;
tn_del_alive(v3, 0, 16374563137);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = ((double)v8);
tn_del_alive(v3, 0, 16374563138);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = ((double)v11);
int32_t t_49 = v3->len;
v15 = t_49;
tn_del_alive(v3, 0, 16374563140);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = (0.0);
tn_del_alive(v3, 0, 16374563141);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = (0.0);
int32_t t_50 = v14->len;
tn_del_alive(v3, 0, 16374563142);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = ((double)t_50);
tn_arr * t_51 = v14;
tn_side sv0; tn_side_enter(&sv0);
char *m_52 = tn_mark();
int64_t dr_53 = tn_del_in();
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) { tn_release(m_52); tn_del_round(dr_53);
v16 = ((S_game_rows_At *)t_51->p)[it_51];
int32_t t_54 = f_kind_of_game_rows(v5, v16);
uint8_t t_55 = (t_54 != 4);
if (!t_55) {
int32_t t_56 = f_size_of_game_rows(v5, v16);
t_55 = (t_56 < 2);
}
if (t_55) {
static const struct { int32_t len; char d[19]; } s_57 = { 18, { 58,32,97,32,112,111,105,110,116,32,105,115,32,91,120,44,32,122,0 } };
tn_str * t_58;
uint8_t t_59 = v12;
switch (t_59) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 93,0 } };
t_58 = ((tn_str *)&s_60);
break;
}
default: {
static const struct { int32_t len; char d[9]; } s_61 = { 8, { 44,32,119,105,100,116,104,93,0 } };
t_58 = ((tn_str *)&s_61);
break;
}
}
tn_str * t_62 = tn_concat_n((tn_str *[]){ v9, ((tn_str *)&s_57), t_58 }, 3);
tn_str * t_63 = tn_keep_str(t_62, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_64 = tn_alloc_in(&sv0, sizeof(V_93a359bc_11));
#else
tn_enum * t_64 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_11));
#endif
t_64->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_64)->f0 = t_63;
#else
((V_ea9277c9_11 *)t_64)->f0 = t_63;
#endif
tn_enum * t_65 = t_64;
tn_side_exit(&sv0);
tn_enum * t_66 = t_65;
tn_del_out(dr_53);
return t_66;
}
tn_arr * t_67 = f_list_of_game_rows(v5, v16);
v17 = t_67;
float t_68;
int32_t t_69 = v17->len;
uint8_t t_70 = (t_69 > 2);
switch (t_70) {
case INT64_C(1):
{
int64_t t_71 = (int64_t)2;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v17->len, 0)) tn_panic(1, 16374563146, t_71, v17->len);
S_game_rows_At t_72 = ((S_game_rows_At *)v17->p)[t_71];
float t_73 = f_number_at_view_fields(v5, t_72, (0.0f));
t_68 = t_73;
break;
}
default: {
t_68 = (30.0f);
break;
}
}
v18 = t_68;
uint8_t t_74 = (!v12);
if (t_74) {
t_74 = (v18 <= (0.0f));
}
if (t_74) {
static const struct { int32_t len; char d[30]; } s_75 = { 29, { 58,32,119,105,100,116,104,32,109,117,115,116,32,98,101,32,111,118,101,114,32,48,32,109,101,116,114,101,115,0 } };
tn_str * t_76 = tn_concat(v9, ((tn_str *)&s_75));
tn_str * t_77 = tn_keep_str(t_76, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_78 = tn_alloc_in(&sv0, sizeof(V_93a359bc_11));
#else
tn_enum * t_78 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_11));
#endif
t_78->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_78)->f0 = t_77;
#else
((V_ea9277c9_11 *)t_78)->f0 = t_77;
#endif
tn_enum * t_79 = t_78;
tn_side_exit(&sv0);
tn_enum * t_80 = t_79;
tn_del_out(dr_53);
return t_80;
}
int64_t t_81 = (int64_t)0;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v17->len, 0)) tn_panic(1, 16374563148, t_81, v17->len);
S_game_rows_At t_82 = ((S_game_rows_At *)v17->p)[t_81];
float t_83 = f_number_at_view_fields(v5, t_82, (0.0f));
tn_del_alive(v3, 0, 16374563148);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((double *)v3->p)[v3->len++] = ((double)t_83);
int64_t t_84 = (int64_t)1;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v17->len, 0)) tn_panic(1, 16374563149, t_84, v17->len);
S_game_rows_At t_85 = ((S_game_rows_At *)v17->p)[t_84];
float t_86 = f_number_at_view_fields(v5, t_85, (0.0f));
tn_del_alive(v3, 0, 16374563149);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((double *)v3->p)[v3->len++] = ((double)t_86);
tn_del_alive(v3, 0, 16374563150);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
((double *)v3->p)[v3->len++] = ((double)v18);
}
tn_release(m_52); tn_del_round(dr_53);
tn_side_exit(&sv0); tn_del_out(dr_53);
tn_str * t_87;
uint8_t t_88 = v12;
switch (t_88) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_89 = { 4, { 115,105,100,101,0 } };
static const struct { int32_t len; char d[6]; } s_90 = { 5, { 115,111,117,116,104,0 } };
tn_str * t_91 = f_word_view_fields(v0, ((tn_str *)&s_89), ((tn_str *)&s_90));
t_87 = t_91;
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_92 = { 5, { 115,111,117,116,104,0 } };
t_87 = ((tn_str *)&s_92);
break;
}
}
v19 = t_87;
static const struct { int32_t len; char d[6]; } s_93 = { 5, { 110,111,114,116,104,0 } };
uint8_t t_94 = ((uint8_t)!tn_streq(v19, ((tn_str *)&s_93)));
if (t_94) {
static const struct { int32_t len; char d[6]; } s_95 = { 5, { 115,111,117,116,104,0 } };
t_94 = ((uint8_t)!tn_streq(v19, ((tn_str *)&s_95)));
}
uint8_t t_96 = t_94;
if (t_96) {
static const struct { int32_t len; char d[5]; } s_97 = { 4, { 101,97,115,116,0 } };
t_96 = ((uint8_t)!tn_streq(v19, ((tn_str *)&s_97)));
}
uint8_t t_98 = t_96;
if (t_98) {
static const struct { int32_t len; char d[5]; } s_99 = { 4, { 119,101,115,116,0 } };
t_98 = ((uint8_t)!tn_streq(v19, ((tn_str *)&s_99)));
}
if (t_98) {
static const struct { int32_t len; char d[9]; } s_100 = { 8, { 58,32,115,105,100,101,32,39,0 } };
static const struct { int32_t len; char d[32]; } s_101 = { 31, { 39,32,40,110,111,114,116,104,32,124,32,115,111,117,116,104,32,124,32,101,97,115,116,32,124,32,119,101,115,116,41,0 } };
tn_str * t_102 = tn_concat_n((tn_str *[]){ v9, ((tn_str *)&s_100), v19, ((tn_str *)&s_101) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_103 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_103 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_103->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_103)->f0 = t_102;
#else
((V_ea9277c9_11 *)t_103)->f0 = t_102;
#endif
return t_103;
}
((void (*)(void *, tn_str *))*(void **)v4)(v4, v19);
static const struct { int32_t len; char d[6]; } s_104 = { 5, { 100,101,112,116,104,0 } };
float t_105;
uint8_t t_106 = v12;
switch (t_106) {
case INT64_C(1):
{
t_105 = (6.0f);
break;
}
default: {
t_105 = (3.0f);
break;
}
}
float t_107 = f_number_view_fields(v0, ((tn_str *)&s_104), t_105);
float t_108 = tn_max_f32((0.5f), t_107);
v20 = t_108;
int64_t t_109 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v3->len, 0)) tn_panic(1, 16374563156, t_109, v3->len);
((double *)v3->p)[t_109] = ((double)v20);
static const struct { int32_t len; char d[7]; } s_110 = { 6, { 115,104,111,114,101,115,0 } };
S_game_rows_At t_111 = f_part_view_fields(v0, ((tn_str *)&s_110));
v21 = t_111;
tn_arr * t_112;
tn_enum * t_113 = f_list_view_fields(v5, v21, 0);
tn_enum * t_114 = t_113;
switch (t_114->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v22 = ((V_caa9cd69_72 *)t_114)->f0;
#else
v22 = ((V_9cbc26ad_72 *)t_114)->f0;
#endif
t_112 = v22;
break;
}
case INT64_C(1):
{
tn_arr * t_115 = tn_arr_new(0, sizeof(S_game_rows_At), 16374563158);
t_112 = t_115;
break;
}
default: __builtin_unreachable();
}
v23 = t_112;
uint8_t t_116 = f_is_text_view_fields(v5, v21);
uint8_t t_117 = t_116;
if (t_117) {
int32_t t_118 = v21.f0;
static const struct { int32_t len; char d[5]; } s_119 = { 4, { 97,117,116,111,0 } };
uint8_t t_120 = f_says_game_rows(v5, t_118, ((tn_str *)&s_119));
t_117 = (!t_120);
}
if (t_117) {
static const struct { int32_t len; char d[41]; } s_121 = { 40, { 58,32,115,104,111,114,101,115,32,105,115,32,34,97,117,116,111,34,32,111,114,32,97,32,108,105,115,116,32,111,102,32,115,101,103,109,101,110,116,115,0 } };
tn_str * t_122 = tn_concat(v9, ((tn_str *)&s_121));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_123 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_123 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_123->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_123)->f0 = t_122;
#else
((V_ea9277c9_11 *)t_123)->f0 = t_122;
#endif
return t_123;
}
int32_t t_124; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_124), 0)) tn_panic(217, 16374563161, 0, 0);
int64_t t_125 = (int64_t)t_124;
double t_126;
int32_t t_127 = f_kind_of_game_rows(v5, v21);
uint8_t t_128 = (t_127 == 0);
if (!t_128) {
uint8_t t_129 = f_is_text_view_fields(v5, v21);
t_128 = t_129;
}
uint8_t t_130 = t_128;
if (!t_130) {
int32_t t_131 = f_kind_of_game_rows(v5, v21);
t_130 = (t_131 == 4);
}
uint8_t t_132 = t_130;
switch (t_132) {
case INT64_C(1):
{
t_126 = (1.0);
break;
}
default: {
t_126 = (0.0);
break;
}
}
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v3->len, 0)) tn_panic(1, 16374563161, t_125, v3->len);
((double *)v3->p)[t_125] = t_126;
int32_t t_133 = v23->len;
tn_del_alive(v3, 0, 16374563162);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = ((double)t_133);
tn_arr * t_134 = v23;
for (int64_t it_134 = 0; it_134 < t_134->len; it_134++) {
v24 = ((S_game_rows_At *)t_134->p)[it_134];
S_view_fields_Block * t_135 = f_open_view_fields(v5, v24);
v25 = t_135;
static const struct { int32_t len; char d[5]; } s_136 = { 4, { 102,114,111,109,0 } };
float t_137 = f_number_view_fields(v25, ((tn_str *)&s_136), (0.0f));
v26 = t_137;
static const struct { int32_t len; char d[3]; } s_138 = { 2, { 116,111,0 } };
float t_139 = f_number_view_fields(v25, ((tn_str *)&s_138), (0.0f));
v27 = t_139;
static const struct { int32_t len; char d[5]; } s_140 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_141 = { 0, { 0 } };
tn_str * t_142 = f_word_view_fields(v25, ((tn_str *)&s_140), ((tn_str *)&s_141));
v28 = t_142;
double t_143;
int64_t t_144;
static const struct { int32_t len; char d[5]; } s_145 = { 4, { 115,105,100,101,0 } };
S_game_rows_At t_146 = f_part_view_fields(v25, ((tn_str *)&s_145));
tn_enum * t_147 = f_whole_at_data_fields(v5, t_146, INT64_C(1));
tn_enum * t_148 = t_147;
switch (t_148->tag) {
case INT64_C(0):
{
v30 = ((V_ccf3b86e *)t_148)->f0;
t_144 = v30;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v29 = ((V_93a359bc_20 *)t_148)->f0;
tn_enum * t_149 = tn_alloc(sizeof(V_93a359bc_11));
#else
v29 = ((V_ea9277c9_20 *)t_148)->f0;
tn_enum * t_149 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_149->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_149)->f0 = v29;
#else
((V_ea9277c9_11 *)t_149)->f0 = v29;
#endif
return t_149;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int32_t t_150 = f_narrow_data_fields(t_144);
uint8_t t_151 = (t_150 < 0);
switch (t_151) {
case INT64_C(1):
{
t_143 = (-1.0);
break;
}
default: {
t_143 = (1.0);
break;
}
}
tn_del_alive(v3, 0, 16374563168);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = t_143;
tn_del_alive(v3, 0, 16374563169);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = ((double)v26);
tn_del_alive(v3, 0, 16374563170);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = ((double)v27);
double t_152;
static const struct { int32_t len; char d[5]; } s_153 = { 4, { 97,117,116,111,0 } };
uint8_t t_154 = f_flag_view_fields(v25, ((tn_str *)&s_153), 0);
uint8_t t_155 = t_154;
switch (t_155) {
case INT64_C(1):
{
t_152 = (1.0);
break;
}
default: {
t_152 = (0.0);
break;
}
}
tn_del_alive(v3, 0, 16374563171);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((double *)v3->p)[v3->len++] = t_152;
int32_t t_156 = (int32_t)tn_index_str(v2, (int64_t)v28);
if ((t_156 < 0)) {
static const struct { int32_t len; char d[23]; } s_157 = { 22, { 58,32,117,110,107,110,111,119,110,32,115,104,111,114,101,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[27]; } s_158 = { 26, { 39,32,40,119,97,116,101,114,95,116,121,112,101,115,32,108,105,115,116,115,32,116,104,101,109,41,0 } };
tn_str * t_159 = tn_concat_n((tn_str *[]){ v9, ((tn_str *)&s_157), v28, ((tn_str *)&s_158) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_160 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_160 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_160->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_160)->f0 = t_159;
#else
((V_ea9277c9_11 *)t_160)->f0 = t_159;
#endif
return t_160;
}
if ((v27 <= v26)) {
static const struct { int32_t len; char d[34]; } s_161 = { 33, { 58,32,97,32,115,104,111,114,101,32,115,101,103,109,101,110,116,32,110,101,101,100,115,32,116,111,32,62,32,102,114,111,109,0 } };
tn_str * t_162 = tn_concat(v9, ((tn_str *)&s_161));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_163 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_163 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_163->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_163)->f0 = t_162;
#else
((V_ea9277c9_11 *)t_163)->f0 = t_162;
#endif
return t_163;
}
((void (*)(void *, tn_str *))*(void **)v4)(v4, v28);
}


tn_enum * t_164 = tn_alloc(sizeof(V_c7488975));
t_164->tag = 0;
((V_c7488975 *)t_164)->f0 = v8;
return t_164;
}
static tn_str * f_network_said_shore_types(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
S_json_tree_Tree * v6;
S_json_tree_Tree * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
tn_arr * v15;
tn_arr * v16;
S_json_tree_Tree * v17;
S_json_tree_Tree * v18;
int32_t v19;
S_json_tree_Tree * v20;
tn_str * v21;
S_json_tree_Tree * v22;
S_json_tree_Tree * v23;
tn_str * v24;
S_json_tree_Tree * v25;
S_json_tree_Tree * v26;
tn_str * v27;
S_json_tree_Tree * v28;
S_json_tree_Tree * v29;
tn_str * v30;
S_json_tree_Tree * v31;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 16374563181);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 16374563181);
#endif
v2 = t_1;
v3 = 0;
v4 = 0;
for (;;) {
int32_t t_2 = v0->len;
if (!(v3 < t_2)) break;
int64_t t_3 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563185, t_3, v0->len);
double t_4 = ((double *)v0->p)[t_3];
v5 = (t_4 == ((double)2));
static const struct { int32_t len; char d[3]; } s_5 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 107,105,110,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(2, 8, 16374563186);
#else
tn_arr * t_7 = tn_arr_new(2, 4, 16374563186);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_6);
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563186, t_8, v0->len);
double t_9 = ((double *)v0->p)[t_8];
int32_t t_10 = tn_f2i32(t_9);
tn_str * t_11 = tn_str_int(t_10);
S_json_tree_Tree * t_12 = f_literal_json_tree(t_11);
tn_str * t_13;
uint8_t t_14 = v5;
switch (t_14) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 115,101,97,0 } };
t_13 = ((tn_str *)&s_15);
break;
}
default: {
tn_str * t_16;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 16374563186, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563186, t_18, v0->len);
double t_19 = ((double *)v0->p)[t_18];
uint8_t t_20 = (t_19 == ((double)0));
switch (t_20) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 115,116,114,97,105,116,0 } };
t_16 = ((tn_str *)&s_21);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 114,105,118,101,114,0 } };
t_16 = ((tn_str *)&s_22);
break;
}
}
t_13 = t_16;
break;
}
}
S_json_tree_Tree * t_23 = f_text_json_tree(t_13);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_24 = tn_arr_new(2, 8, 16374563186);
#else
tn_arr * t_24 = tn_arr_new(2, 4, 16374563186);
#endif
((S_json_tree_Tree * *)t_24->p)[0] = t_12;
((S_json_tree_Tree * *)t_24->p)[1] = t_23;
S_json_tree_Tree * t_25 = f_object_json_tree(t_7, t_24);
v6 = t_25;
if (v5) {
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563187, t_26, v1->len);
tn_str * t_27 = ((tn_str * *)v1->p)[t_26];
S_json_tree_Tree * t_28 = f_text_json_tree(t_27);
v22 = t_28;
tn_arr * t_29 = v6->f2;
static const struct { int32_t len; char d[5]; } s_30 = { 4, { 115,105,100,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_29->len == t_29->cap, 0)) tn_grow(t_29, 8);
#else
if (__builtin_expect(t_29->len == t_29->cap, 0)) tn_grow(t_29, 4);
#endif
((tn_str * *)t_29->p)[t_29->len++] = ((tn_str *)&s_30);
tn_arr * t_31 = v6->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_31->len == t_31->cap, 0)) tn_grow(t_31, 8);
#else
if (__builtin_expect(t_31->len == t_31->cap, 0)) tn_grow(t_31, 4);
#endif
((S_json_tree_Tree * *)t_31->p)[t_31->len++] = v22;
}
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_32), 0)) tn_panic(217, 16374563188, 0, 0);
v4 = t_32;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_33), 0)) tn_panic(217, 16374563189, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563189, t_34, v0->len);
double t_35 = ((double *)v0->p)[t_34];
S_json_tree_Tree * t_36 = f_decimals_json_tree(t_35, 1);
v7 = t_36;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_37 = tn_arr_new(0, 8, 16374563190);
#else
tn_arr * t_37 = tn_arr_new(0, 4, 16374563190);
#endif
v8 = t_37;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_38), 0)) tn_panic(217, 16374563191, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563191, t_39, v0->len);
double t_40 = ((double *)v0->p)[t_39];
int32_t t_41 = tn_f2i32(t_40);
v9 = t_41;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v3, 5, &t_42), 0)) tn_panic(217, 16374563192, 0, 0);
v3 = t_42;
int32_t t_43 = v9;
{
for (v10 = 0; v10 < t_43; v10++) {
int64_t t_44 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563194, t_44, v0->len);
double t_45 = ((double *)v0->p)[t_44];
S_json_tree_Tree * t_46 = f_decimals_json_tree(t_45, 2);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_47), 0)) tn_panic(217, 16374563194, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563194, t_48, v0->len);
double t_49 = ((double *)v0->p)[t_48];
S_json_tree_Tree * t_50 = f_decimals_json_tree(t_49, 2);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_51 = tn_arr_new(2, 8, 16374563194);
#else
tn_arr * t_51 = tn_arr_new(2, 4, 16374563194);
#endif
((S_json_tree_Tree * *)t_51->p)[0] = t_46;
((S_json_tree_Tree * *)t_51->p)[1] = t_50;
v11 = t_51;
if ((!v5)) {
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_52), 0)) tn_panic(217, 16374563195, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563195, t_53, v0->len);
double t_54 = ((double *)v0->p)[t_53];
S_json_tree_Tree * t_55 = f_decimals_json_tree(t_54, 1);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, 8);
#else
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, 4);
#endif
((S_json_tree_Tree * *)v11->p)[v11->len++] = t_55;
}
S_json_tree_Tree * t_56 = f_list_json_tree(v11);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((S_json_tree_Tree * *)v8->p)[v8->len++] = t_56;
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_57), 0)) tn_panic(217, 16374563197, 0, 0);
v3 = t_57;
}

}

tn_str * t_58;
uint8_t t_59 = v5;
switch (t_59) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_60 = { 5, { 115,104,111,114,101,0 } };
t_58 = ((tn_str *)&s_60);
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_61 = { 6, { 112,111,105,110,116,115,0 } };
t_58 = ((tn_str *)&s_61);
break;
}
}
v24 = t_58;
S_json_tree_Tree * t_62 = f_list_json_tree(v8);
v25 = t_62;
tn_arr * t_63 = v6->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_63->len == t_63->cap, 0)) tn_grow(t_63, 8);
#else
if (__builtin_expect(t_63->len == t_63->cap, 0)) tn_grow(t_63, 4);
#endif
((tn_str * *)t_63->p)[t_63->len++] = v24;
tn_arr * t_64 = v6->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_64->len == t_64->cap, 0)) tn_grow(t_64, 8);
#else
if (__builtin_expect(t_64->len == t_64->cap, 0)) tn_grow(t_64, 4);
#endif
((S_json_tree_Tree * *)t_64->p)[t_64->len++] = v25;
tn_arr * t_65 = v6->f2;
static const struct { int32_t len; char d[6]; } s_66 = { 5, { 100,101,112,116,104,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 8);
#else
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 4);
#endif
((tn_str * *)t_65->p)[t_65->len++] = ((tn_str *)&s_66);
tn_arr * t_67 = v6->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_67->len == t_67->cap, 0)) tn_grow(t_67, 8);
#else
if (__builtin_expect(t_67->len == t_67->cap, 0)) tn_grow(t_67, 4);
#endif
((S_json_tree_Tree * *)t_67->p)[t_67->len++] = v7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_68 = tn_arr_new(0, 8, 16374563201);
#else
tn_arr * t_68 = tn_arr_new(0, 4, 16374563201);
#endif
v12 = t_68;
int64_t t_69 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563202, t_69, v0->len);
double t_70 = ((double *)v0->p)[t_69];
int32_t t_71 = tn_f2i32(t_70);
v13 = t_71;
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_72), 0)) tn_panic(217, 16374563203, 0, 0);
v3 = t_72;
int32_t t_73 = v13;
{
for (v14 = 0; v14 < t_73; v14++) {
static const struct { int32_t len; char d[5]; } s_74 = { 4, { 115,105,100,101,0 } };
static const struct { int32_t len; char d[5]; } s_75 = { 4, { 102,114,111,109,0 } };
static const struct { int32_t len; char d[3]; } s_76 = { 2, { 116,111,0 } };
static const struct { int32_t len; char d[5]; } s_77 = { 4, { 116,121,112,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_78 = tn_arr_new(4, 8, 16374563205);
#else
tn_arr * t_78 = tn_arr_new(4, 4, 16374563205);
#endif
((tn_str * *)t_78->p)[0] = ((tn_str *)&s_74);
((tn_str * *)t_78->p)[1] = ((tn_str *)&s_75);
((tn_str * *)t_78->p)[2] = ((tn_str *)&s_76);
((tn_str * *)t_78->p)[3] = ((tn_str *)&s_77);
v15 = t_78;
int64_t t_79 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563206, t_79, v0->len);
double t_80 = ((double *)v0->p)[t_79];
int32_t t_81 = tn_f2i32(t_80);
tn_str * t_82 = tn_str_int(t_81);
S_json_tree_Tree * t_83 = f_literal_json_tree(t_82);
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_84), 0)) tn_panic(217, 16374563206, 0, 0);
int64_t t_85 = (int64_t)t_84;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563206, t_85, v0->len);
double t_86 = ((double *)v0->p)[t_85];
S_json_tree_Tree * t_87 = f_decimals_json_tree(t_86, 1);
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_88), 0)) tn_panic(217, 16374563206, 0, 0);
int64_t t_89 = (int64_t)t_88;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563206, t_89, v0->len);
double t_90 = ((double *)v0->p)[t_89];
S_json_tree_Tree * t_91 = f_decimals_json_tree(t_90, 1);
int64_t t_92 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563206, t_92, v1->len);
tn_str * t_93 = ((tn_str * *)v1->p)[t_92];
S_json_tree_Tree * t_94 = f_text_json_tree(t_93);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_95 = tn_arr_new(4, 8, 16374563206);
#else
tn_arr * t_95 = tn_arr_new(4, 4, 16374563206);
#endif
((S_json_tree_Tree * *)t_95->p)[0] = t_83;
((S_json_tree_Tree * *)t_95->p)[1] = t_87;
((S_json_tree_Tree * *)t_95->p)[2] = t_91;
((S_json_tree_Tree * *)t_95->p)[3] = t_94;
v16 = t_95;
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_96), 0)) tn_panic(217, 16374563207, 0, 0);
int64_t t_97 = (int64_t)t_96;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v0->len, 0)) tn_panic(1, 16374563207, t_97, v0->len);
double t_98 = ((double *)v0->p)[t_97];
if ((t_98 != (0.0))) {
static const struct { int32_t len; char d[5]; } s_99 = { 4, { 97,117,116,111,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v15->len == v15->cap, 0)) tn_grow(v15, 8);
#else
if (__builtin_expect(v15->len == v15->cap, 0)) tn_grow(v15, 4);
#endif
((tn_str * *)v15->p)[v15->len++] = ((tn_str *)&s_99);
S_json_tree_Tree * t_100 = f_flag_json_tree(1);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow(v16, 8);
#else
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow(v16, 4);
#endif
((S_json_tree_Tree * *)v16->p)[v16->len++] = t_100;
}
S_json_tree_Tree * t_101 = f_object_json_tree(v15, v16);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 8);
#else
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
#endif
((S_json_tree_Tree * *)v12->p)[v12->len++] = t_101;
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_102), 0)) tn_panic(217, 16374563212, 0, 0);
v4 = t_102;
int32_t t_103; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_103), 0)) tn_panic(217, 16374563213, 0, 0);
v3 = t_103;
}

}

S_json_tree_Tree * t_104;
uint8_t t_105 = (v13 == 0);
switch (t_105) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_106 = { 4, { 97,117,116,111,0 } };
S_json_tree_Tree * t_107 = f_text_json_tree(((tn_str *)&s_106));
t_104 = t_107;
break;
}
default: {
S_json_tree_Tree * t_108 = f_list_json_tree(v12);
t_104 = t_108;
break;
}
}
v31 = t_104;
tn_arr * t_109 = v6->f2;
static const struct { int32_t len; char d[7]; } s_110 = { 6, { 115,104,111,114,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_109->len == t_109->cap, 0)) tn_grow(t_109, 8);
#else
if (__builtin_expect(t_109->len == t_109->cap, 0)) tn_grow(t_109, 4);
#endif
((tn_str * *)t_109->p)[t_109->len++] = ((tn_str *)&s_110);
tn_arr * t_111 = v6->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_111->len == t_111->cap, 0)) tn_grow(t_111, 8);
#else
if (__builtin_expect(t_111->len == t_111->cap, 0)) tn_grow(t_111, 4);
#endif
((S_json_tree_Tree * *)t_111->p)[t_111->len++] = v31;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((S_json_tree_Tree * *)v2->p)[v2->len++] = v6;
}


static const struct { int32_t len; char d[7]; } s_112 = { 6, { 98,111,100,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_113 = tn_arr_new(1, 8, 16374563218);
#else
tn_arr * t_113 = tn_arr_new(1, 4, 16374563218);
#endif
((tn_str * *)t_113->p)[0] = ((tn_str *)&s_112);
S_json_tree_Tree * t_114 = f_list_json_tree(v2);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_115 = tn_arr_new(1, 8, 16374563218);
#else
tn_arr * t_115 = tn_arr_new(1, 4, 16374563218);
#endif
((S_json_tree_Tree * *)t_115->p)[0] = t_114;
S_json_tree_Tree * t_116 = f_object_json_tree(t_113, t_115);
v17 = t_116;
int32_t t_117 = v1->len;
if ((v4 < t_117)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_118 = tn_arr_new(0, 8, 16374563220);
tn_arr * t_119 = tn_arr_new(0, 8, 16374563220);
#else
tn_arr * t_118 = tn_arr_new(0, 4, 16374563220);
tn_arr * t_119 = tn_arr_new(0, 4, 16374563220);
#endif
S_json_tree_Tree * t_120 = f_object_json_tree(t_118, t_119);
v18 = t_120;
int32_t t_121 = v1->len;
int32_t t_122; if (__builtin_expect(__builtin_sub_overflow(t_121, v4, &t_122), 0)) tn_panic(217, 16374563221, 0, 0);
int32_t t_123 = (t_122 / 2);
tn_side sv0; tn_side_enter(&sv0);
char *m_124 = tn_mark();
int64_t dr_125 = tn_del_in();
{
for (v19 = 0; v19 < t_123; v19++) { tn_release(m_124); tn_del_round(dr_125);
tn_arr * t_126 = v18->f2;
int32_t t_127; if (__builtin_expect(__builtin_add_overflow(v4, (v19 * 2), &t_127), 0)) tn_panic(217, 16374563222, 0, 0);
int64_t t_128 = (int64_t)t_127;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563222, t_128, v1->len);
tn_str * t_129 = ((tn_str * *)v1->p)[t_128];
tn_str * t_130 = tn_keep_str(t_129, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_126->len == t_126->cap, 0)) tn_grow_in(t_126, 8, &sv0);
#else
if (__builtin_expect(t_126->len == t_126->cap, 0)) tn_grow_in(t_126, 4, &sv0);
#endif
((tn_str * *)t_126->p)[t_126->len++] = t_130;
tn_arr * t_131 = v18->f3;
int32_t t_132; if (__builtin_expect(__builtin_add_overflow(v4, (v19 * 2), &t_132), 0)) tn_panic(217, 16374563223, 0, 0);
int32_t t_133; if (__builtin_expect(__builtin_add_overflow(t_132, 1, &t_133), 0)) tn_panic(217, 16374563223, 0, 0);
int64_t t_134 = (int64_t)t_133;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v1->len, 0)) tn_panic(1, 16374563223, t_134, v1->len);
tn_str * t_135 = ((tn_str * *)v1->p)[t_134];
S_json_tree_Tree * t_136 = f_text_json_tree(t_135);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_137[] = { 0, 3, 28, 3, 0, 11, 8, 12, 16, 16, -1, 1, 2, 8, 11, -1, 2, 8, 1, -1 };
#else
static const int32_t D_137[] = { 0, 3, 16, 3, 4, 11, 8, 12, 12, 16, -1, 1, 2, 4, 11, -1, 2, 4, 1, -1 };
#endif
S_json_tree_Tree * t_138 = tn_keep_made(t_136, &sv0, D_137);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_131->len == t_131->cap, 0)) tn_grow_in(t_131, 8, &sv0);
#else
if (__builtin_expect(t_131->len == t_131->cap, 0)) tn_grow_in(t_131, 4, &sv0);
#endif
((S_json_tree_Tree * *)t_131->p)[t_131->len++] = t_138;
}
tn_release(m_124); tn_del_round(dr_125);
}
tn_side_exit(&sv0); tn_del_out(dr_125);
tn_arr * t_139 = v17->f2;
static const struct { int32_t len; char d[6]; } s_140 = { 5, { 116,105,108,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_139->len == t_139->cap, 0)) tn_grow(t_139, 8);
#else
if (__builtin_expect(t_139->len == t_139->cap, 0)) tn_grow(t_139, 4);
#endif
((tn_str * *)t_139->p)[t_139->len++] = ((tn_str *)&s_140);
tn_arr * t_141 = v17->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_141->len == t_141->cap, 0)) tn_grow(t_141, 8);
#else
if (__builtin_expect(t_141->len == t_141->cap, 0)) tn_grow(t_141, 4);
#endif
((S_json_tree_Tree * *)t_141->p)[t_141->len++] = v18;
}
tn_str * t_142 = f_write_json_tree(v17);
return t_142;
}
static inline tn_str * f_kind_name_terrain_look(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(0):
{
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 103,114,97,115,115,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 115,97,110,100,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 114,97,109,112,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 114,111,99,107,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 98,108,111,99,107,101,100,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 108,97,107,101,98,101,100,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 115,104,97,108,108,111,119,115,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(7):
{
static const struct { int32_t len; char d[4]; } s_10 = { 3, { 100,117,103,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 63,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
}
return t_1;
}
static inline int32_t f__bit_terrain_look(uint8_t v0) {
int32_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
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
static inline int32_t f__water(tn_str * v0) {
int32_t t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 115,104,101,101,116,0 } };
uint8_t t_3 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_2)));
switch (t_3) {
case INT64_C(1):
{
t_1 = 1;
break;
}
default: {
int32_t t_4;
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 98,111,100,105,101,115,0 } };
uint8_t t_6 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
t_4 = 2;
break;
}
default: {
t_4 = 0;
break;
}
}
t_1 = t_4;
break;
}
}
return t_1;
}
static inline float f__share_terrain_look(S_view_fields_Block * v0, tn_str * v1, float v2) {
float t_1 = f_number_view_fields(v0, v1, v2);
float t_2 = f_within_view_fields(t_1, (0.0f), (1.0f));
return t_2;
}
static void f__layers_terrain_look(S_game_rows_Doc * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
S_view_fields_Block * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
for (;;) {
int32_t t_1 = v2->len;
if (!(t_1 > 4)) break;
if (__builtin_expect(v2->len == 0, 0)) tn_panic(4, 16391340106, 0, 0);
tn_str * t_2 = ((tn_str * *)v2->p)[--v2->len];
tn_str * t_3 = t_2;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_3), D); }
}


int32_t t_4 = v1->len;
int32_t t_5 = 4 < t_4 ? 4 : t_4;
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16391340108, t_9, v1->len);
S_game_rows_At t_10 = ((S_game_rows_At *)v1->p)[t_9];
S_view_fields_Block * t_11 = f_open_view_fields(v0, t_10);
v5 = t_11;
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 108,97,121,101,114,0 } };
_Alignas(8) char b_14[72];
tn_str * t_15 = tn_str_int_at(b_14, v4);
tn_str * t_16 = tn_concat(((tn_str *)&s_13), t_15);
tn_str * t_17 = f_word_view_fields(v5, ((tn_str *)&s_12), t_16);
tn_str * t_18 = tn_keep_ks(t_17, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_18;
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 116,101,120,116,117,114,101,0 } };
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
tn_str * t_21 = f_word_view_fields(v5, ((tn_str *)&s_19), ((tn_str *)&s_20));
tn_str * t_22 = tn_keep_ks(t_21, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_22;
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 110,111,114,109,97,108,0 } };
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
tn_str * t_25 = f_word_view_fields(v5, ((tn_str *)&s_23), ((tn_str *)&s_24));
tn_str * t_26 = tn_keep_ks(t_25, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_26;
int64_t t_27 = (int64_t)v4;
static const struct { int32_t len; char d[6]; } s_28 = { 5, { 115,99,97,108,101,0 } };
float t_29 = f_number_view_fields(v5, ((tn_str *)&s_28), (4.0f));
float t_30 = tn_max_f32((0.05f), t_29);
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 116,105,110,116,0 } };
S_view_fields_Rgb t_32 = f_colour_view_fields(v5, ((tn_str *)&s_31), ((S_view_fields_Rgb){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f) }));
static const struct { int32_t len; char d[11]; } s_33 = { 10, { 115,116,111,99,104,97,115,116,105,99,0 } };
uint8_t t_34 = f_flag_view_fields(v5, ((tn_str *)&s_33), 0);
int32_t t_35 = f__bit_terrain_look(t_34);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16391340112, t_27, v3->len);
((S_terrain_look_GroundLayer *)v3->p)[t_27] = ((S_terrain_look_GroundLayer){ .f0 = t_30, .f1 = t_32, .f2 = t_35 });
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
}
static inline int32_t f__layer_of_terrain_look(tn_arr * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 - 4);
int32_t t_3 = (t_2 / 3);
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = INT64_C(0) * 3;
int64_t t_6 = 4;
int64_t t_7 = t_5 + t_6;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_7, (int64_t)(0) * 3, ((int64_t)(t_3) - 1) * 3 + 1, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
tn_str * t_8 = ((tn_str * *)d_4)[((int64_t)4 + ((int64_t)v2 * (int64_t)3))];
if (((uint8_t)tn_streq(t_8, v1))) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
int64_t t_9 = ((int64_t)4 + ((int64_t)v2 * (int64_t)3));
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 16391340121, t_9, l_4);
tn_str * t_10 = ((tn_str * *)d_4)[t_9];
if (((uint8_t)tn_streq(t_10, v1))) {
return v2;
}
}

}

return (-1);
}
static inline int32_t f__kind_of_name(S_game_rows_Doc * v0, int32_t v1) {
int32_t v2;
{
for (v2 = 0; v2 < 8; v2++) {
tn_str * t_1 = f_kind_name_terrain_look(v2);
uint8_t t_2 = f_says_game_rows(v0, v1, t_1);
if (t_2) {
return v2;
}
}

}

return (-1);
}
static void f__cells_terrain_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3) {
S_game_rows_Object * v4;
int32_t v5;
int32_t v6;
S_game_rows_At v7;
S_terrain_look_GroundKind v8;
S_view_fields_Block * v9;
S_game_rows_At v10;
int32_t v11;
S_game_rows_At v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Object * t_1 = f_object_of(v0, v1);
v4 = t_1;
tn_arr * t_2 = v4->f1;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v5 = 0; v5 < t_4; v5++) { tn_release(m_6); tn_del_round(dr_7);
tn_arr * t_8 = v4->f1;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16391340133, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
int32_t t_11 = f__kind_of_name(v0, t_10);
v6 = t_11;
if ((v6 < 0)) {
continue;
}
tn_arr * t_12 = v4->f2;
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16391340135, t_13, t_12->len);
S_game_rows_At t_14 = ((S_game_rows_At *)t_12->p)[t_13];
v7 = t_14;
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_5, 0)) tn_panic(1, 16391340136, t_15, l_5);
S_terrain_look_GroundKind t_16 = ((S_terrain_look_GroundKind *)d_5)[t_15];
v8 = t_16;
S_view_fields_Block * t_17 = f_open_view_fields(v0, v7);
v9 = t_17;
S_game_rows_At t_18;
uint8_t t_19 = f_is_text_view_fields(v0, v7);
uint8_t t_20 = t_19;
switch (t_20) {
case INT64_C(1):
{
t_18 = v7;
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 108,97,121,101,114,0 } };
S_game_rows_At t_22 = f_part_view_fields(v9, ((tn_str *)&s_21));
t_18 = t_22;
break;
}
}
v10 = t_18;
uint8_t t_23 = f_is_text_view_fields(v0, v10);
if (t_23) {
int32_t t_24 = v10.f0;
tn_str * t_25 = f_text_of_game_rows(v0, t_24);
int32_t t_26 = f__layer_of_terrain_look(v2, t_25);
v11 = t_26;
if ((v11 >= 0)) {
v8.f0 = v11;
}
} else {
uint8_t t_27 = f_is_number_view_fields(v0, v10);
if (t_27) {
double t_28 = f_number_game_rows(v0, v10);
double t_29 = tn_max_f64(t_28, (0.0));
double t_30 = tn_min_f64(t_29, (3.0));
int32_t t_31 = tn_f2i32(t_30);
v8.f0 = t_31;
}
}
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_33 = f_part_view_fields(v9, ((tn_str *)&s_32));
v12 = t_33;
int32_t t_34 = f_kind_of_game_rows(v0, v12);
if ((t_34 == 4)) {
v8.f1 = 1;
S_view_fields_Rgb t_35 = f_colour_at_view_fields(v0, v12, ((S_view_fields_Rgb){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f) }));
v8.f2 = t_35;
}
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_5, 0)) tn_panic(1, 16391340148, t_36, l_5);
((S_terrain_look_GroundKind *)d_5)[t_36] = v8;
}
tn_release(m_6); tn_del_round(dr_7);
}
 tn_del_out(dr_7);
}
static inline S_terrain_look_TerrainRow f__water_of(S_view_fields_Block * v0, S_terrain_look_TerrainRow v1, void * v2) {
S_game_rows_Doc * v3;
S_terrain_look_TerrainRow v4;
S_game_rows_At v5;
tn_arr * v6;
tn_str * v7;
S_game_rows_Doc * t_1 = v0->f0;
v3 = t_1;
v4 = v1;
S_game_rows_At t_2 = v0->f1;
uint8_t t_3 = f_is_text_view_fields(v3, t_2);
if (t_3) {
int32_t t_4 = v0->f1.f0;
tn_str * t_5 = f_text_of_game_rows(v3, t_4);
int32_t t_6 = f__water(t_5);
v4.f9 = t_6;
}
S_game_rows_At t_7 = v0->f1;
uint8_t t_8 = f_is_object_view_fields(v3, t_7);
if ((!t_8)) {
return v4;
}
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 109,111,100,101,0 } };
uint8_t t_10 = f_has_view_fields(v0, ((tn_str *)&s_9));
if (t_10) {
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 109,111,100,101,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 97,117,116,111,0 } };
tn_str * t_13 = f_word_view_fields(v0, ((tn_str *)&s_11), ((tn_str *)&s_12));
int32_t t_14 = f__water(t_13);
v4.f9 = t_14;
}
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_16 = f_part_view_fields(v0, ((tn_str *)&s_15));
v5 = t_16;
tn_enum * t_17 = f_list_view_fields(v3, v5, 3);
tn_enum * t_18 = t_17;
switch (t_18->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_caa9cd69_72 *)t_18)->f0;
#else
v6 = ((V_9cbc26ad_72 *)t_18)->f0;
#endif
S_view_fields_Rgb t_19 = v4.f10;
S_view_fields_Rgb t_20 = f_colour_at_view_fields(v3, v5, t_19);
v4.f10 = t_20;
float t_21;
int32_t t_22 = v6->len;
uint8_t t_23 = (t_22 > 3);
switch (t_23) {
case INT64_C(1):
{
int64_t t_24 = (int64_t)3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v6->len, 0)) tn_panic(1, 16391340162, t_24, v6->len);
S_game_rows_At t_25 = ((S_game_rows_At *)v6->p)[t_24];
float t_26 = f_number_at_view_fields(v3, t_25, (0.0f));
t_21 = t_26;
break;
}
default: {
t_21 = (0.78f);
break;
}
}
v4.f11 = t_21;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[7]; } s_27 = { 6, { 111,102,102,115,101,116,0 } };
float t_28 = v4.f12;
float t_29 = f_number_view_fields(v0, ((tn_str *)&s_27), t_28);
v4.f12 = t_29;
static const struct { int32_t len; char d[9]; } s_30 = { 8, { 102,108,111,111,100,77,97,120,0 } };
float t_31 = v4.f13;
float t_32 = f_number_view_fields(v0, ((tn_str *)&s_30), t_31);
float t_33 = f_within_view_fields(t_32, (0.0f), (10.0f));
v4.f13 = t_33;
static const struct { int32_t len; char d[9]; } s_34 = { 8, { 114,101,110,100,101,114,101,114,0 } };
uint8_t t_35 = f_has_view_fields(v0, ((tn_str *)&s_34));
if (t_35) {
static const struct { int32_t len; char d[9]; } s_36 = { 8, { 114,101,110,100,101,114,101,114,0 } };
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 108,101,103,97,99,121,0 } };
tn_str * t_38 = f_word_view_fields(v0, ((tn_str *)&s_36), ((tn_str *)&s_37));
v7 = t_38;
static const struct { int32_t len; char d[7]; } s_39 = { 6, { 110,101,114,101,105,100,0 } };
int32_t t_40 = f__bit_terrain_look(((uint8_t)tn_streq(v7, ((tn_str *)&s_39))));
v4.f14 = t_40;
static const struct { int32_t len; char d[7]; } s_41 = { 6, { 110,101,114,101,105,100,0 } };
uint8_t t_42 = ((uint8_t)!tn_streq(v7, ((tn_str *)&s_41)));
if (t_42) {
static const struct { int32_t len; char d[7]; } s_43 = { 6, { 108,101,103,97,99,121,0 } };
t_42 = ((uint8_t)!tn_streq(v7, ((tn_str *)&s_43)));
}
if (t_42) {
static const struct { int32_t len; char d[41]; } s_44 = { 40, { 91,119,97,116,101,114,93,32,117,110,107,110,111,119,110,32,116,101,114,114,97,105,110,46,119,97,116,101,114,46,114,101,110,100,101,114,101,114,32,34,0 } };
static const struct { int32_t len; char d[16]; } s_45 = { 15, { 34,44,32,117,115,105,110,103,32,108,101,103,97,99,121,0 } };
tn_str * t_46 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_44), v7, ((tn_str *)&s_45) }, 3);
((void (*)(void *, tn_str *))*(void **)v2)(v2, t_46);
}
}
return v4;
}
static inline int32_t f__level_terrain_look(S_view_fields_Block * v0, int32_t v1, void * v2) {
S_game_rows_Doc * v3;
S_game_rows_At v4;
tn_str * v5;
S_game_rows_Doc * t_1 = v0->f0;
v3 = t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 108,101,118,101,108,0 } };
S_game_rows_At t_3 = f_part_view_fields(v0, ((tn_str *)&s_2));
v4 = t_3;
int32_t t_4 = f_kind_of_game_rows(v3, v4);
if ((t_4 == 0)) {
return v1;
}
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
tn_str * t_6 = f_word_game_rows(v3, v4, ((tn_str *)&s_5));
v5 = t_6;
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 112,104,121,115,105,115,0 } };
if (((uint8_t)tn_streq(v5, ((tn_str *)&s_7)))) {
return 1;
}
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 97,109,111,117,110,116,0 } };
if (((uint8_t)tn_streq(v5, ((tn_str *)&s_8)))) {
return 0;
}
static const struct { int32_t len; char d[62]; } s_9 = { 61, { 91,116,101,114,114,97,105,110,93,32,99,111,118,101,114,32,108,101,118,101,108,58,32,101,120,112,101,99,116,101,100,32,34,112,104,121,115,105,115,34,32,111,114,32,34,97,109,111,117,110,116,34,44,32,105,103,110,111,114,101,100,0 } };
((void (*)(void *, tn_str *))*(void **)v2)(v2, ((tn_str *)&s_9));
return v1;
}
static inline S_terrain_look__Band f__band_terrain_look(S_view_fields_Block * v0, S_terrain_look__Band v1) {
S_game_rows_Doc * v2;
tn_arr * v3;
S_terrain_look__Band v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_game_rows_Doc * t_2 = v0->f0;
v2 = t_2;
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 98,97,110,100,0 } };
S_game_rows_At t_4 = f_part_view_fields(v0, ((tn_str *)&s_3));
tn_enum * t_5 = f_list_view_fields(v2, t_4, 2);
tn_enum * t_6 = t_5;
switch (t_6->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_caa9cd69_72 *)t_6)->f0;
#else
v3 = ((V_9cbc26ad_72 *)t_6)->f0;
#endif
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 16391340191, t_7, v3->len);
S_game_rows_At t_8 = ((S_game_rows_At *)v3->p)[t_7];
float t_9 = f_number_at_view_fields(v2, t_8, (0.0f));
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 16391340191, t_10, v3->len);
S_game_rows_At t_11 = ((S_game_rows_At *)v3->p)[t_10];
float t_12 = f_number_at_view_fields(v2, t_11, (0.0f));
v4 = ((S_terrain_look__Band){ .f0 = t_9, .f1 = t_12 });
float t_13 = v4.f0;
float t_14 = v4.f0;
uint8_t t_15 = ((t_13 - t_14) == (0.0f));
if (t_15) {
float t_16 = v4.f1;
float t_17 = v4.f1;
t_15 = ((t_16 - t_17) == (0.0f));
}
uint8_t t_18 = t_15;
if (t_18) {
float t_19 = v4.f1;
float t_20 = v4.f0;
t_18 = ((uint8_t)tn_lt_f32(t_20, t_19));
}
if (t_18) {
S_terrain_look__Band t_21 = v4;
tn_release(mark); tn_del_out(dr_1); return t_21;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_terrain_look__Band t_22 = v1;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
static inline S_terrain_look_CoverRow f__cover_terrain_look(S_view_fields_Block * v0, S_terrain_look_CoverRow v1, tn_arr * v2, void * v3) {
S_game_rows_Doc * v4;
S_terrain_look_CoverRow v5;
S_terrain_look__Band v6;
S_game_rows_At v7;
float v8;
S_view_fields_Block * v9;
S_terrain_look__Band v10;
S_game_rows_At v11;
S_game_rows_Doc * t_1 = v0->f0;
v4 = t_1;
v5 = v1;
int64_t t_2 = (int64_t)2;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 102,105,101,108,100,0 } };
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16391340200, t_4, v2->len);
tn_str * t_5 = ((tn_str * *)v2->p)[t_4];
tn_str * t_6 = f_word_view_fields(v0, ((tn_str *)&s_3), t_5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16391340200, t_2, v2->len);
((tn_str * *)v2->p)[t_2] = t_6;
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 99,111,108,111,114,0 } };
S_view_fields_Rgb t_8 = v5.f0;
S_view_fields_Rgb t_9 = f_colour_view_fields(v0, ((tn_str *)&s_7), t_8);
v5.f0 = t_9;
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 108,105,102,116,0 } };
float t_11 = v5.f2;
float t_12 = f_number_view_fields(v0, ((tn_str *)&s_10), t_11);
float t_13 = f_within_view_fields(t_12, (0.0f), (2.0f));
v5.f2 = t_13;
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 115,108,111,112,101,0 } };
float t_15 = v5.f3;
float t_16 = f__share_terrain_look(v0, ((tn_str *)&s_14), t_15);
v5.f3 = t_16;
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 115,112,101,99,117,108,97,114,0 } };
float t_18 = v5.f4;
float t_19 = f__share_terrain_look(v0, ((tn_str *)&s_17), t_18);
v5.f4 = t_19;
int32_t t_20 = v5.f8;
int32_t t_21 = f__level_terrain_look(v0, t_20, v3);
v5.f8 = t_21;
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 114,97,110,103,101,0 } };
float t_23 = v5.f10;
float t_24 = f_number_view_fields(v0, ((tn_str *)&s_22), t_23);
float t_25 = f_within_view_fields(t_24, (0.01f), (100.0f));
v5.f10 = t_25;
float t_26 = v5.f12;
float t_27 = v5.f13;
S_terrain_look__Band t_28 = f__band_terrain_look(v0, ((S_terrain_look__Band){ .f0 = t_26, .f1 = t_27 }));
v6 = t_28;
float t_29 = v6.f0;
v5.f12 = t_29;
float t_30 = v6.f1;
v5.f13 = t_30;
static const struct { int32_t len; char d[7]; } s_31 = { 6, { 109,111,100,101,108,115,0 } };
S_game_rows_At t_32 = f_part_view_fields(v0, ((tn_str *)&s_31));
v7 = t_32;
uint8_t t_33 = f_is_number_view_fields(v4, v7);
if (t_33) {
float t_34 = f_number_at_view_fields(v4, v7, (0.0f));
v8 = t_34;
float t_35;
uint8_t t_36 = ((v8 - v8) == (0.0f));
switch (t_36) {
case INT64_C(1):
{
float t_37 = f_within_view_fields(v8, (0.0f), (100.0f));
t_35 = t_37;
break;
}
default: {
t_35 = (0.0f);
break;
}
}
v5.f16 = t_35;
}
static const struct { int32_t len; char d[4]; } s_38 = { 3, { 105,99,101,0 } };
S_view_fields_Block * t_39 = f_below_view_fields(v0, ((tn_str *)&s_38));
v9 = t_39;
S_game_rows_At t_40 = v9->f1;
uint8_t t_41 = f_is_object_view_fields(v4, t_40);
if ((!t_41)) {
return v5;
}
int32_t t_42 = v5.f9;
int32_t t_43 = f__level_terrain_look(v9, t_42, v3);
v5.f9 = t_43;
static const struct { int32_t len; char d[6]; } s_44 = { 5, { 114,97,110,103,101,0 } };
float t_45 = v5.f11;
float t_46 = f_number_view_fields(v9, ((tn_str *)&s_44), t_45);
float t_47 = f_within_view_fields(t_46, (0.01f), (100.0f));
v5.f11 = t_47;
float t_48 = v5.f14;
float t_49 = v5.f15;
S_terrain_look__Band t_50 = f__band_terrain_look(v9, ((S_terrain_look__Band){ .f0 = t_48, .f1 = t_49 }));
v10 = t_50;
float t_51 = v10.f0;
v5.f14 = t_51;
float t_52 = v10.f1;
v5.f15 = t_52;
int64_t t_53 = (int64_t)3;
static const struct { int32_t len; char d[6]; } s_54 = { 5, { 102,105,101,108,100,0 } };
int64_t t_55 = (int64_t)3;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v2->len, 0)) tn_panic(1, 16391340222, t_55, v2->len);
tn_str * t_56 = ((tn_str * *)v2->p)[t_55];
tn_str * t_57 = f_word_view_fields(v9, ((tn_str *)&s_54), t_56);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v2->len, 0)) tn_panic(1, 16391340222, t_53, v2->len);
((tn_str * *)v2->p)[t_53] = t_57;
static const struct { int32_t len; char d[6]; } s_58 = { 5, { 99,111,108,111,114,0 } };
S_view_fields_Rgb t_59 = v5.f1;
S_view_fields_Rgb t_60 = f_colour_view_fields(v9, ((tn_str *)&s_58), t_59);
v5.f1 = t_60;
static const struct { int32_t len; char d[9]; } s_61 = { 8, { 115,112,101,99,117,108,97,114,0 } };
float t_62 = v5.f5;
float t_63 = f__share_terrain_look(v9, ((tn_str *)&s_61), t_62);
v5.f5 = t_63;
static const struct { int32_t len; char d[4]; } s_64 = { 3, { 116,111,112,0 } };
S_game_rows_At t_65 = f_part_view_fields(v9, ((tn_str *)&s_64));
v11 = t_65;
uint8_t t_66 = f_is_number_view_fields(v4, v11);
if (t_66) {
float t_67 = f_number_at_view_fields(v4, v11, (0.0f));
v5.f6 = t_67;
float t_68 = v5.f6;
float t_69 = v5.f6;
int32_t t_70 = f__bit_terrain_look(((t_68 - t_69) == (0.0f)));
v5.f7 = t_70;
}
return v5;
}
static tn_arr * f_read_terrain_look(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_game_rows_Doc * v4, void * v5) {
tn_arr * v6;
tn_str * v7;
S_view_fields_Block * v8;
S_terrain_look_TerrainRow v9;
S_view_fields_Block * v10;
tn_arr * v11;
S_game_rows_At v12;
S_view_fields_Block * v13;
tn_arr * v14;
S_view_fields_Block * v15;
S_game_rows_At v16;
tn_str * v17;
S_game_rows_At v18;
S_view_fields_Block * v19;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 16391340235);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 16391340235);
#endif
v6 = t_1;
tn_arr * t_2 = v3;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v7 = ((tn_str * *)t_2->p)[it_2];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = v7;
}


S_view_fields_Block * t_3 = f_open_view_fields(v4, ((S_game_rows_At){ .f0 = 0 }));
v8 = t_3;
S_game_rows_At t_4 = v8->f1;
uint8_t t_5 = f_is_object_view_fields(v4, t_4);
if ((!t_5)) {
return v6;
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16391340239, t_6, v0->len);
S_terrain_look_TerrainRow t_7 = ((S_terrain_look_TerrainRow *)v0->p)[t_6];
v9 = t_7;
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 114,101,110,100,101,114,0 } };
int32_t t_9 = v9.f0;
uint8_t t_10 = f_flag_view_fields(v8, ((tn_str *)&s_8), (t_9 != 0));
int32_t t_11 = f__bit_terrain_look(t_10);
v9.f0 = t_11;
static const struct { int32_t len; char d[4]; } s_12 = { 3, { 112,98,114,0 } };
S_view_fields_Block * t_13 = f_below_view_fields(v8, ((tn_str *)&s_12));
v10 = t_13;
S_game_rows_At t_14 = v10->f1;
uint8_t t_15 = f_is_object_view_fields(v4, t_14);
if (t_15) {
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 101,110,97,98,108,101,100,0 } };
int32_t t_17 = v9.f1;
uint8_t t_18 = f_flag_view_fields(v10, ((tn_str *)&s_16), (t_17 != 0));
int32_t t_19 = f__bit_terrain_look(t_18);
v9.f1 = t_19;
static const struct { int32_t len; char d[11]; } s_20 = { 10, { 112,97,99,107,101,100,77,97,112,115,0 } };
int32_t t_21 = v9.f2;
uint8_t t_22 = f_flag_view_fields(v10, ((tn_str *)&s_20), (t_21 != 0));
int32_t t_23 = f__bit_terrain_look(t_22);
v9.f2 = t_23;
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 114,111,117,103,104,110,101,115,115,0 } };
float t_25 = v9.f3;
float t_26 = f_number_view_fields(v10, ((tn_str *)&s_24), t_25);
float t_27 = f_within_view_fields(t_26, (0.045f), (1.0f));
v9.f3 = t_27;
}
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 108,97,121,101,114,115,0 } };
S_game_rows_At t_29 = f_part_view_fields(v8, ((tn_str *)&s_28));
tn_enum * t_30 = f_list_view_fields(v4, t_29, 0);
tn_enum * t_31 = t_30;
switch (t_31->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_caa9cd69_72 *)t_31)->f0;
#else
v11 = ((V_9cbc26ad_72 *)t_31)->f0;
#endif
f__layers_terrain_look(v4, v11, v6, v2);
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 99,101,108,108,115,0 } };
S_game_rows_At t_33 = f_part_view_fields(v8, ((tn_str *)&s_32));
v12 = t_33;
uint8_t t_34 = f_is_object_view_fields(v4, v12);
if (t_34) {
f__cells_terrain_look(v4, v12, v6, v1);
}
static const struct { int32_t len; char d[6]; } s_35 = { 5, { 99,108,105,102,102,0 } };
S_view_fields_Block * t_36 = f_below_view_fields(v8, ((tn_str *)&s_35));
v13 = t_36;
S_game_rows_At t_37 = v13->f1;
uint8_t t_38 = f_is_object_view_fields(v4, t_37);
if (t_38) {
int64_t t_39 = (int64_t)0;
static const struct { int32_t len; char d[8]; } s_40 = { 7, { 116,101,120,116,117,114,101,0 } };
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v6->len, 0)) tn_panic(1, 16391340252, t_41, v6->len);
tn_str * t_42 = ((tn_str * *)v6->p)[t_41];
tn_str * t_43 = f_word_view_fields(v13, ((tn_str *)&s_40), t_42);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v6->len, 0)) tn_panic(1, 16391340252, t_39, v6->len);
((tn_str * *)v6->p)[t_39] = t_43;
int64_t t_44 = (int64_t)1;
static const struct { int32_t len; char d[7]; } s_45 = { 6, { 110,111,114,109,97,108,0 } };
int64_t t_46 = (int64_t)1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v6->len, 0)) tn_panic(1, 16391340253, t_46, v6->len);
tn_str * t_47 = ((tn_str * *)v6->p)[t_46];
tn_str * t_48 = f_word_view_fields(v13, ((tn_str *)&s_45), t_47);
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v6->len, 0)) tn_panic(1, 16391340253, t_44, v6->len);
((tn_str * *)v6->p)[t_44] = t_48;
static const struct { int32_t len; char d[6]; } s_49 = { 5, { 115,99,97,108,101,0 } };
float t_50 = v9.f4;
float t_51 = f_number_view_fields(v13, ((tn_str *)&s_49), t_50);
float t_52 = tn_max_f32((0.05f), t_51);
v9.f4 = t_52;
static const struct { int32_t len; char d[5]; } s_53 = { 4, { 116,105,110,116,0 } };
S_view_fields_Rgb t_54 = v9.f8;
S_view_fields_Rgb t_55 = f_colour_view_fields(v13, ((tn_str *)&s_53), t_54);
v9.f8 = t_55;
static const struct { int32_t len; char d[6]; } s_56 = { 5, { 115,108,111,112,101,0 } };
S_game_rows_At t_57 = f_part_view_fields(v13, ((tn_str *)&s_56));
tn_enum * t_58 = f_list_view_fields(v4, t_57, 2);
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_caa9cd69_72 *)t_59)->f0;
#else
v14 = ((V_9cbc26ad_72 *)t_59)->f0;
#endif
int64_t t_60 = (int64_t)0;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v14->len, 0)) tn_panic(1, 16391340257, t_60, v14->len);
S_game_rows_At t_61 = ((S_game_rows_At *)v14->p)[t_60];
float t_62 = f_number_at_view_fields(v4, t_61, (0.0f));
v9.f5 = t_62;
float t_63 = v9.f5;
int64_t t_64 = (int64_t)1;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v14->len, 0)) tn_panic(1, 16391340258, t_64, v14->len);
S_game_rows_At t_65 = ((S_game_rows_At *)v14->p)[t_64];
float t_66 = f_number_at_view_fields(v4, t_65, (0.0f));
float t_67 = tn_max_f32((t_63 + (0.01f)), t_66);
v9.f6 = t_67;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[14]; } s_68 = { 13, { 115,112,108,97,116,83,116,114,101,110,103,116,104,0 } };
uint8_t t_69 = f_has_view_fields(v8, ((tn_str *)&s_68));
if (t_69) {
static const struct { int32_t len; char d[14]; } s_70 = { 13, { 115,112,108,97,116,83,116,114,101,110,103,116,104,0 } };
float t_71 = f__share_terrain_look(v8, ((tn_str *)&s_70), (1.0f));
v9.f7 = t_71;
}
static const struct { int32_t len; char d[6]; } s_72 = { 5, { 119,97,116,101,114,0 } };
S_view_fields_Block * t_73 = f_below_view_fields(v8, ((tn_str *)&s_72));
S_terrain_look_TerrainRow t_74 = f__water_of(t_73, v9, v5);
v9 = t_74;
static const struct { int32_t len; char d[6]; } s_75 = { 5, { 99,111,118,101,114,0 } };
S_view_fields_Block * t_76 = f_below_view_fields(v8, ((tn_str *)&s_75));
v15 = t_76;
S_game_rows_At t_77 = v15->f1;
uint8_t t_78 = f_is_object_view_fields(v4, t_77);
if (t_78) {
S_terrain_look_CoverRow t_79 = v9.f27;
S_terrain_look_CoverRow t_80 = f__cover_terrain_look(v15, t_79, v6, v5);
v9.f27 = t_80;
}
static const struct { int32_t len; char d[4]; } s_81 = { 3, { 108,111,100,0 } };
S_game_rows_At t_82 = f_part_view_fields(v8, ((tn_str *)&s_81));
v16 = t_82;
int32_t t_83 = f_kind_of_game_rows(v4, v16);
if ((t_83 == 1)) {
uint8_t t_84 = f_is_true_view_fields(v4, v16);
int32_t t_85 = f__bit_terrain_look(t_84);
v9.f15 = t_85;
} else {
uint8_t t_86 = f_is_text_view_fields(v4, v16);
if (t_86) {
int32_t t_87 = v16.f0;
tn_str * t_88 = f_text_of_game_rows(v4, t_87);
v17 = t_88;
int32_t t_89;
static const struct { int32_t len; char d[3]; } s_90 = { 2, { 111,110,0 } };
uint8_t t_91 = ((uint8_t)tn_streq(v17, ((tn_str *)&s_90)));
switch (t_91) {
case INT64_C(1):
{
t_89 = 1;
break;
}
default: {
int32_t t_92;
static const struct { int32_t len; char d[4]; } s_93 = { 3, { 111,102,102,0 } };
uint8_t t_94 = ((uint8_t)tn_streq(v17, ((tn_str *)&s_93)));
switch (t_94) {
case INT64_C(1):
{
t_92 = 0;
break;
}
default: {
t_92 = (-1);
break;
}
}
t_89 = t_92;
break;
}
}
v9.f15 = t_89;
}
}
static const struct { int32_t len; char d[9]; } s_95 = { 8, { 108,111,100,82,97,110,103,101,0 } };
uint8_t t_96 = f_has_view_fields(v8, ((tn_str *)&s_95));
if (t_96) {
static const struct { int32_t len; char d[9]; } s_97 = { 8, { 108,111,100,82,97,110,103,101,0 } };
float t_98 = f_number_view_fields(v8, ((tn_str *)&s_97), (128.0f));
float t_99 = tn_max_f32((16.0f), t_98);
v9.f16 = t_99;
}
static const struct { int32_t len; char d[6]; } s_100 = { 5, { 115,116,121,108,101,0 } };
S_game_rows_At t_101 = f_part_view_fields(v8, ((tn_str *)&s_100));
v18 = t_101;
uint8_t t_102 = f_is_text_view_fields(v4, v18);
if (t_102) {
int32_t t_103 = v18.f0;
static const struct { int32_t len; char d[7]; } s_104 = { 6, { 115,109,111,111,116,104,0 } };
uint8_t t_105 = f_says_game_rows(v4, t_103, ((tn_str *)&s_104));
int32_t t_106 = f__bit_terrain_look(t_105);
v9.f17 = t_106;
}
static const struct { int32_t len; char d[11]; } s_107 = { 10, { 100,101,116,97,105,108,76,111,111,107,0 } };
S_view_fields_Block * t_108 = f_below_view_fields(v8, ((tn_str *)&s_107));
v19 = t_108;
S_game_rows_At t_109 = v19->f1;
uint8_t t_110 = f_is_object_view_fields(v4, t_109);
if (t_110) {
S_terrain_look_TerrainRow t_111 = f__detail_terrain_look(v19, v9);
v9 = t_111;
}
int64_t t_112 = (int64_t)0;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v0->len, 0)) tn_panic(1, 16391340277, t_112, v0->len);
((S_terrain_look_TerrainRow *)v0->p)[t_112] = v9;
return v6;
}
static inline S_terrain_look_TerrainRow f__detail_terrain_look(S_view_fields_Block * v0, S_terrain_look_TerrainRow v1) {
S_game_rows_Doc * v2;
S_terrain_look_TerrainRow v3;
S_game_rows_At v4;
S_game_rows_At v5;
S_game_rows_Doc * t_1 = v0->f0;
v2 = t_1;
v3 = v1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 115,99,97,108,101,0 } };
S_game_rows_At t_3 = f_part_view_fields(v0, ((tn_str *)&s_2));
v4 = t_3;
uint8_t t_4 = f_is_number_view_fields(v2, v4);
if (t_4) {
double t_5 = f_number_game_rows(v2, v4);
double t_6 = tn_max_f64(t_5, (1.0));
double t_7 = tn_min_f64(t_6, (8.0));
int32_t t_8 = tn_f2i32(t_7);
v3.f18 = t_8;
}
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 98,101,118,101,108,0 } };
float t_10 = v3.f19;
float t_11 = f_number_view_fields(v0, ((tn_str *)&s_9), t_10);
float t_12 = f_within_view_fields(t_11, (0.0f), (3.0f));
v3.f19 = t_12;
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 119,111,98,98,108,101,0 } };
float t_14 = v3.f20;
float t_15 = f_number_view_fields(v0, ((tn_str *)&s_13), t_14);
float t_16 = f_within_view_fields(t_15, (0.0f), (2.0f));
v3.f20 = t_16;
static const struct { int32_t len; char d[10]; } s_17 = { 9, { 114,111,117,103,104,110,101,115,115,0 } };
float t_18 = v3.f21;
float t_19 = f__share_terrain_look(v0, ((tn_str *)&s_17), t_18);
v3.f21 = t_19;
static const struct { int32_t len; char d[15]; } s_20 = { 14, { 98,108,101,110,100,83,104,97,114,112,110,101,115,115,0 } };
float t_21 = v3.f22;
float t_22 = f__share_terrain_look(v0, ((tn_str *)&s_20), t_21);
v3.f22 = t_22;
static const struct { int32_t len; char d[6]; } s_23 = { 5, { 109,97,99,114,111,0 } };
float t_24 = v3.f23;
float t_25 = f__share_terrain_look(v0, ((tn_str *)&s_23), t_24);
v3.f23 = t_25;
static const struct { int32_t len; char d[9]; } s_26 = { 8, { 108,111,100,82,97,110,103,101,0 } };
float t_27 = v3.f24;
float t_28 = f_number_view_fields(v0, ((tn_str *)&s_26), t_27);
float t_29 = f_within_view_fields(t_28, (4.0f), (1000.0f));
v3.f24 = t_29;
static const struct { int32_t len; char d[10]; } s_30 = { 9, { 114,111,99,107,67,111,108,111,114,0 } };
S_game_rows_At t_31 = f_part_view_fields(v0, ((tn_str *)&s_30));
v5 = t_31;
int32_t t_32 = f_kind_of_game_rows(v2, v5);
if ((t_32 == 4)) {
S_view_fields_Rgb t_33 = v3.f25;
S_view_fields_Rgb t_34 = f_colour_at_view_fields(v2, v5, t_33);
v3.f25 = t_34;
v3.f26 = 1;
}
return v3;
}
static void f_materials_terrain_look(S_game_rows_Doc * v0, int32_t v1, int32_t v2, tn_arr * v3) {
tn_arr * v4;
int32_t v5;
S_game_data_TextSpot v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = f_list_of_game_rows(v0, ((S_game_rows_At){ .f0 = 0 }));
v4 = t_2;
int32_t t_3 = v4->len;
int32_t t_4 = v2 < t_3 ? v2 : t_3;
int32_t t_5 = t_4;
int64_t l_6 = v4->len; void *d_6 = (void *)v4->p;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
{
for (v5 = 0; v5 < t_5; v5++) {
int64_t t_8 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 16391340304, t_8, l_6);
S_game_rows_At t_9 = ((S_game_rows_At *)d_6)[t_8];
uint8_t t_10 = f_is_text_view_fields(v0, t_9);
if ((!t_10)) {
continue;
}
tn_arr * t_11 = v0->f2;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_6, 0)) tn_panic(1, 16391340305, t_12, l_6);
int32_t t_13 = ((S_game_rows_At *)d_6)[t_12].f0;
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16391340305, t_14, t_11->len);
S_game_data_TextSpot t_15 = ((S_game_data_TextSpot *)t_11->p)[t_14];
v6 = t_15;
tn_arr * t_16;
int32_t t_17 = v6.f3;
uint8_t t_18 = (t_17 > 0);
switch (t_18) {
case INT64_C(1):
{
tn_arr * t_19 = v0->f1;
t_16 = t_19;
break;
}
default: {
tn_arr * t_20 = v0->f0;
t_16 = t_20;
break;
}
}
v7 = t_16;
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v5, v1, &t_21), 0)) tn_panic(217, 16391340307, 0, 0);
v8 = t_21;
int32_t t_22 = v6.f1;
int32_t t_23; if (__builtin_expect(__builtin_sub_overflow(t_22, v8, &t_23), 0)) tn_panic(217, 16391340308, 0, 0);
v9 = t_23;
int32_t t_24 = v6.f2;
int32_t t_25 = v6.f1;
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(t_24, t_25, &t_26), 0)) tn_panic(217, 16391340309, 0, 0);
int32_t t_27 = v1 < t_26 ? v1 : t_26;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v8, t_27, &t_28), 0)) tn_panic(217, 16391340309, 0, 0);
int32_t t_29 = t_28;
int64_t l_30 = v7->len; void *d_30 = (void *)v7->p;
int64_t t_31 = v9;
int64_t t_32 = INT64_C(0) + t_31;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_32, v8, t_29) && tn_fits(t_32, v8, t_29, l_30) && tn_fits(INT64_C(0), v8, t_29, l_7), 1), 1, 1.0)) {
for (v10 = v8; v10 < t_29; v10++) {
int32_t t_33 = ((tn_u8 *)d_30)[((int64_t)v10 + (int64_t)v9)];
v11 = t_33;
int64_t t_34 = (int64_t)v10;
int32_t t_35;
uint8_t t_36 = (v11 >= 48);
if (t_36) {
t_36 = (v11 <= 51);
}
uint8_t t_37 = t_36;
switch (t_37) {
case INT64_C(1):
{
t_35 = (v11 - 48);
break;
}
default: {
int32_t t_38 = ((tn_u8 *)d_7)[(int64_t)v10];
t_35 = t_38;
break;
}
}
if (__builtin_expect((uint8_t)t_35 != t_35, 0)) tn_panic(17, 16391340311, t_35, 1);
((tn_u8 *)d_7)[t_34] = t_35;
}
} else {
for (v10 = v8; v10 < t_29; v10++) {
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v10, v9, &t_39), 0)) tn_panic(217, 16391340310, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_30, 0)) tn_panic(1, 16391340310, t_40, l_30);
int32_t t_41 = ((tn_u8 *)d_30)[t_40];
v11 = t_41;
int64_t t_42 = (int64_t)v10;
int32_t t_43;
uint8_t t_44 = (v11 >= 48);
if (t_44) {
t_44 = (v11 <= 51);
}
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
t_43 = (v11 - 48);
break;
}
default: {
int64_t t_46 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_7, 0)) tn_panic(1, 16391340311, t_46, l_7);
int32_t t_47 = ((tn_u8 *)d_7)[t_46];
t_43 = t_47;
break;
}
}
if (__builtin_expect((uint8_t)t_43 != t_43, 0)) tn_panic(17, 16391340311, t_43, 1);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_7, 0)) tn_panic(1, 16391340311, t_42, l_7);
((tn_u8 *)d_7)[t_42] = t_43;
}

}

}

}

tn_release(mark); tn_del_out(dr_1);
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
static tn_enum * f__fraction(tn_arr * v0, int32_t v1, int32_t v2) {
tn_str * v3;
S_real_Fix v4;
S_real_Fix t_1;
tn_enum * t_2 = f__number_real_Fix__data_fields(v0, v1, v2, ((S_real_Fix){ .f0 = INT64_C(0) }));
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
v4 = ((V_26353413 *)t_3)->f0;
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_387 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_20));
#else
v3 = ((V_ea9277c9_387 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_20));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_20 *)t_4)->f0 = v3;
#else
((V_ea9277c9_20 *)t_4)->f0 = v3;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int64_t t_5 = f_cut_real(t_1);
tn_enum * t_6 = tn_alloc(sizeof(V_ccf3b86e));
t_6->tag = 0;
((V_ccf3b86e *)t_6)->f0 = t_5;
return t_6;
}
static tn_enum * f__whole_data_fields(tn_arr * v0, int32_t v1, int32_t v2) {
tn_str * v3;
int64_t v4;
uint8_t v5;
int32_t v6;
int32_t v7;
int64_t v8;
uint8_t v9;
int32_t v10;
tn_str * v11;
int64_t v12;
if ((v1 >= v2)) {
tn_enum * t_1;
tn_enum * t_2 = f__fraction(v0, v1, v2);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
v4 = ((V_ccf3b86e *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ccf3b86e));
t_4->tag = 0;
((V_ccf3b86e *)t_4)->f0 = v4;
t_1 = t_4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_20 *)t_3)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_20));
#else
v3 = ((V_ea9277c9_20 *)t_3)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_20));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_20 *)t_5)->f0 = v3;
#else
((V_ea9277c9_20 *)t_5)->f0 = v3;
#endif
return t_5;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
return t_1;
}
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 19428016152, t_6, v0->len);
int32_t t_7 = ((tn_u8 *)v0->p)[t_6];
v5 = (t_7 == 45);
int32_t t_8;
uint8_t t_9 = v5;
switch (t_9) {
case INT64_C(1):
{
t_8 = (v1 + 1);
break;
}
default: {
t_8 = v1;
break;
}
}
v6 = t_8;
for (;;) {
uint8_t t_10 = (v6 < (v2 - 1));
if (t_10) {
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 19428016154, t_11, v0->len);
int32_t t_12 = ((tn_u8 *)v0->p)[t_11];
t_10 = (t_12 == 48);
}
if (!t_10) break;
v6 = (v6 + 1);
}


v7 = v6;
v8 = INT64_C(0);
v9 = 1;
int64_t l_13 = v0->len; void *d_13 = (void *)v0->p;
for (;;) {
uint8_t t_14 = (v6 < v2);
if (t_14) {
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_13, 0)) tn_panic(1, 19428016158, t_15, l_13);
int32_t t_16 = ((tn_u8 *)d_13)[t_15];
t_14 = (t_16 >= 48);
}
uint8_t t_17 = t_14;
if (t_17) {
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_13, 0)) tn_panic(1, 19428016158, t_18, l_13);
int32_t t_19 = ((tn_u8 *)d_13)[t_18];
t_17 = (t_19 <= 57);
}
if (!t_17) break;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_13, 0)) tn_panic(1, 19428016159, t_20, l_13);
int32_t t_21 = ((tn_u8 *)d_13)[t_20];
v10 = (t_21 - 48);
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(v6, v7, &t_22), 0)) tn_panic(217, 19428016160, 0, 0);
uint8_t t_23 = (t_22 >= 18);
if (t_23) {
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(v6, v7, &t_24), 0)) tn_panic(217, 19428016160, 0, 0);
uint8_t t_25 = (t_24 > 18);
if (!t_25) {
t_25 = (v8 < INT64_C(-922337203685477580));
}
uint8_t t_26 = t_25;
if (!t_26) {
uint8_t t_27 = (v8 == INT64_C(-922337203685477580));
if (t_27) {
int32_t t_28;
uint8_t t_29 = v5;
switch (t_29) {
case INT64_C(1):
{
t_28 = 8;
break;
}
default: {
t_28 = 7;
break;
}
}
t_27 = (v10 > t_28);
}
t_26 = t_27;
}
t_23 = t_26;
}
if (t_23) {
v9 = 0;
} else {
v8 = ((v8 * INT64_C(10)) - ((int64_t)v10));
}
v6 = (v6 + 1);
}


uint8_t t_30 = (v6 < v2);
if (!t_30) {
int32_t t_31;
uint8_t t_32 = v5;
switch (t_32) {
case INT64_C(1):
{
t_31 = (v1 + 1);
break;
}
default: {
t_31 = v1;
break;
}
}
t_30 = (v2 == t_31);
}
if (t_30) {
tn_enum * t_33;
tn_enum * t_34 = f__fraction(v0, v1, v2);
tn_enum * t_35 = t_34;
switch (t_35->tag) {
case INT64_C(0):
{
v12 = ((V_ccf3b86e *)t_35)->f0;
tn_enum * t_36 = tn_alloc(sizeof(V_ccf3b86e));
t_36->tag = 0;
((V_ccf3b86e *)t_36)->f0 = v12;
t_33 = t_36;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_20 *)t_35)->f0;
tn_enum * t_37 = tn_alloc(sizeof(V_93a359bc_20));
#else
v11 = ((V_ea9277c9_20 *)t_35)->f0;
tn_enum * t_37 = tn_alloc(sizeof(V_ea9277c9_20));
#endif
t_37->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_20 *)t_37)->f0 = v11;
#else
((V_ea9277c9_20 *)t_37)->f0 = v11;
#endif
return t_37;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
return t_33;
}
if ((!v9)) {
static const struct { int32_t len; char d[10]; } s_38 = { 9, { 105,110,116,101,103,101,114,32,39,0 } };
tn_arr * t_39 = tn_arr_slice(v0, v1, (int64_t)v2, 1, 5175, 19428016168);
tn_str * t_40 = tn_str_bytes(t_39);
static const struct { int32_t len; char d[18]; } s_41 = { 17, { 39,32,105,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0 } };
tn_str * t_42 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_38), t_40, ((tn_str *)&s_41) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_93a359bc_20));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_ea9277c9_20));
#endif
t_43->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_20 *)t_43)->f0 = t_42;
#else
((V_ea9277c9_20 *)t_43)->f0 = t_42;
#endif
return t_43;
}
tn_enum * t_44;
uint8_t t_45 = v5;
switch (t_45) {
case INT64_C(1):
{
tn_enum * t_46 = tn_alloc(sizeof(V_ccf3b86e));
t_46->tag = 0;
((V_ccf3b86e *)t_46)->f0 = v8;
t_44 = t_46;
break;
}
default: {
tn_enum * t_47 = tn_alloc(sizeof(V_ccf3b86e));
t_47->tag = 0;
((V_ccf3b86e *)t_47)->f0 = (- v8);
t_44 = t_47;
break;
}
}
return t_44;
}
static tn_enum * f_whole_at_data_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2) {
S_game_data_TextSpot v3;
int32_t t_1 = f_kind_of_game_rows(v0, v1);
if ((t_1 != 2)) {
tn_enum * t_2 = tn_alloc(sizeof(V_ccf3b86e));
t_2->tag = 0;
((V_ccf3b86e *)t_2)->f0 = v2;
return t_2;
}
tn_arr * t_3 = v0->f2;
int32_t t_4 = v1.f0;
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 19428016194, t_5, t_3->len);
S_game_data_TextSpot t_6 = ((S_game_data_TextSpot *)t_3->p)[t_5];
v3 = t_6;
tn_arr * t_7 = v0->f0;
int32_t t_8 = v3.f1;
int32_t t_9 = v3.f2;
tn_enum * t_10 = f__whole_data_fields(t_7, t_8, t_9);
return t_10;
}
static inline int32_t f_narrow_data_fields(int64_t v0) {
int64_t v1;
v1 = (v0 & INT64_C(4294967295));
int64_t t_1;
uint8_t t_2 = (v1 >= INT64_C(2147483648));
switch (t_2) {
case INT64_C(1):
{
t_1 = (v1 - INT64_C(4294967296));
break;
}
default: {
t_1 = v1;
break;
}
}
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 19428016205, t_1, 4);
return ((int32_t)t_1);
}
static inline void * f_out_core(void) { return x_fdg_json_out(); }
static inline void f_text_core(void * v0, tn_str * v1, int64_t v2) { x_fdg_json_text(v0, (const char *)v1->d, v2); }
static inline tn_str * f_take_core(void * v0) { return tn_from_cstr(x_fdg_json_take(v0)); }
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 21307064411, t_4, t_2->len);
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
static inline S_view_fields_Rgb f_colour_view_fields(S_view_fields_Block * v0, tn_str * v1, S_view_fields_Rgb v2) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_part_view_fields(v0, v1);
S_view_fields_Rgb t_3 = f_colour_at_view_fields(t_1, t_2, v2);
return t_3;
}
static inline S_view_fields_Rgb f_colour_at_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, S_view_fields_Rgb v2) {
tn_arr * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_enum * t_2 = f_list_view_fields(v0, v1, 3);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_caa9cd69_72 *)t_3)->f0;
#else
v3 = ((V_9cbc26ad_72 *)t_3)->f0;
#endif
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 21307064445, t_4, v3->len);
S_game_rows_At t_5 = ((S_game_rows_At *)v3->p)[t_4];
float t_6 = f_number_at_view_fields(v0, t_5, (0.0f));
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 21307064445, t_7, v3->len);
S_game_rows_At t_8 = ((S_game_rows_At *)v3->p)[t_7];
float t_9 = f_number_at_view_fields(v0, t_8, (0.0f));
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 21307064445, t_10, v3->len);
S_game_rows_At t_11 = ((S_game_rows_At *)v3->p)[t_10];
float t_12 = f_number_at_view_fields(v0, t_11, (0.0f));
S_view_fields_Rgb t_13 = ((S_view_fields_Rgb){ .f0 = t_6, .f1 = t_9, .f2 = t_12 });
tn_release(mark); tn_del_out(dr_1); return t_13;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
S_view_fields_Rgb t_14 = v2;
tn_release(mark); tn_del_out(dr_1); return t_14;
}
static inline int32_t f__digit_view_fields(int32_t v0) {
uint8_t t_1 = (v0 >= 48);
if (t_1) {
t_1 = (v0 <= 57);
}
if (t_1) {
return (v0 - 48);
}
uint8_t t_2 = (v0 >= 97);
if (t_2) {
t_2 = (v0 <= 102);
}
if (t_2) {
return ((v0 - 97) + 10);
}
int32_t t_3;
uint8_t t_4 = (v0 >= 65);
if (t_4) {
t_4 = (v0 <= 70);
}
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t_6), 0)) tn_panic(217, 21307064452, 0, 0);
t_3 = (t_6 + 10);
break;
}
default: {
t_3 = (-1);
break;
}
}
return t_3;
}
static E_46a2fb23 f_hex_colour(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 != 7);
if (!t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21307064457, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
t_2 = (t_4 != 35);
}
if (t_2) {
return ((E_46a2fb23){ .tag = 1 });
}
v1 = 0;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->d;
{
for (v2 = 1; v2 < 7; v2++) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_5, 0)) tn_panic(1, 21307064460, t_6, l_5);
int32_t t_7 = (uint8_t)((char *)d_5)[t_6];
int32_t t_8 = f__digit_view_fields(t_7);
v3 = t_8;
if ((v3 < 0)) {
break;
}
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v1, 16, &t_9), 0)) tn_panic(217, 21307064462, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v3, &t_10), 0)) tn_panic(217, 21307064462, 0, 0);
v1 = t_10;
}

}

S_view_fields_Rgb t_11 = (S_view_fields_Rgb){ .f0 = (((float)((v1 >> (16 & 31)) & 255)) / (255.0f)), .f1 = (((float)((v1 >> (8 & 31)) & 255)) / (255.0f)), .f2 = (((float)(v1 & 255)) / (255.0f)) };
return ((E_46a2fb23){ .tag = 0, .v0_0 = t_11 });
}
static inline int64_t f_cut_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
int64_t t_2 = INT64_C(65536);
return (t_1 / t_2);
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
static tn_enum * f__number_real_Fix__data_fields(tn_arr * v0, int32_t v1, int32_t v2, S_real_Fix v3) {
S_real_Fix v4;
E_51123c24 t_1 = f_read_real(v3, v0, v1, v2);
E_51123c24 t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v4 = t_2.v0_0;
tn_enum * t_3 = tn_alloc(sizeof(V_26353413));
t_3->tag = 0;
((V_26353413 *)t_3)->f0 = v4;
return t_3;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 110,117,109,98,101,114,32,39,0 } };
tn_arr * t_5 = tn_arr_slice(v0, v1, (int64_t)v2, 1, 5175, 19428016139);
tn_str * t_6 = tn_str_bytes(t_5);
static const struct { int32_t len; char d[66]; } s_7 = { 65, { 39,32,105,115,32,110,111,116,32,97,32,112,108,97,105,110,32,100,101,99,105,109,97,108,32,40,101,120,112,111,110,101,110,116,115,32,97,114,101,32,110,111,116,32,97,108,108,111,119,101,100,32,105,110,32,103,97,109,101,32,100,97,116,97,41,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_6, ((tn_str *)&s_7) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_387));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_387));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_387 *)t_9)->f0 = t_8;
#else
((V_ea9277c9_387 *)t_9)->f0 = t_8;
#endif
return t_9;
}
static inline void f_marks_lambda(void * v0, int32_t v1, tn_str * v2, S_view_fields_Rgb v3) {
void * t_1 = *(void * *)((char *)v0 + 8);
float t_2 = v3.f0;
float t_3 = v3.f1;
float t_4 = v3.f2;
((void (*)(void *, int32_t, tn_str *, float, float, float))*(void **)t_1)(t_1, v1, v2, t_2, t_3, t_4);
}
static inline void f_planet_bodies_lambda(void * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
tn_str * t_2 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_2;
}
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
typedef struct Rgb { float r; float g; float b; } Rgb; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rgb) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Rgb) == 4);
FL_STATIC_ASSERT(offsetof(Rgb, r) == 0);
FL_STATIC_ASSERT(offsetof(Rgb, g) == 4);
FL_STATIC_ASSERT(offsetof(Rgb, b) == 8);
typedef struct CoverRow { Rgb colour; Rgb ice_colour; float lift; float slope; float specular; float ice_specular; float ice_top; int32_t ice_top_set; int32_t physis; int32_t ice_physis; float range; float ice_range; float from; float to; float ice_from; float ice_to; float models; } CoverRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CoverRow) == 84);
FL_STATIC_ASSERT(FL_ALIGNOF(CoverRow) == 4);
FL_STATIC_ASSERT(offsetof(CoverRow, colour) == 0);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_colour) == 12);
FL_STATIC_ASSERT(offsetof(CoverRow, lift) == 24);
FL_STATIC_ASSERT(offsetof(CoverRow, slope) == 28);
FL_STATIC_ASSERT(offsetof(CoverRow, specular) == 32);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_specular) == 36);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_top) == 40);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_top_set) == 44);
FL_STATIC_ASSERT(offsetof(CoverRow, physis) == 48);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_physis) == 52);
FL_STATIC_ASSERT(offsetof(CoverRow, range) == 56);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_range) == 60);
FL_STATIC_ASSERT(offsetof(CoverRow, from) == 64);
FL_STATIC_ASSERT(offsetof(CoverRow, to) == 68);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_from) == 72);
FL_STATIC_ASSERT(offsetof(CoverRow, ice_to) == 76);
FL_STATIC_ASSERT(offsetof(CoverRow, models) == 80);
typedef struct TerrainRow { int32_t visible; int32_t pbr; int32_t packed; float pbr_roughness; float cliff_scale; float slope_from; float slope_to; float splat; Rgb cliff_tint; int32_t water; Rgb water_colour; float water_alpha; float water_offset; float water_rise; int32_t nereid; int32_t lod; float lod_range; int32_t smooth; int32_t detail; float bevel; float wobble; float roughness; float sharpness; float macro; float detail_range; Rgb rock; int32_t rock_set; CoverRow cover; } TerrainRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TerrainRow) == 216);
FL_STATIC_ASSERT(FL_ALIGNOF(TerrainRow) == 4);
FL_STATIC_ASSERT(offsetof(TerrainRow, visible) == 0);
FL_STATIC_ASSERT(offsetof(TerrainRow, pbr) == 4);
FL_STATIC_ASSERT(offsetof(TerrainRow, packed) == 8);
FL_STATIC_ASSERT(offsetof(TerrainRow, pbr_roughness) == 12);
FL_STATIC_ASSERT(offsetof(TerrainRow, cliff_scale) == 16);
FL_STATIC_ASSERT(offsetof(TerrainRow, slope_from) == 20);
FL_STATIC_ASSERT(offsetof(TerrainRow, slope_to) == 24);
FL_STATIC_ASSERT(offsetof(TerrainRow, splat) == 28);
FL_STATIC_ASSERT(offsetof(TerrainRow, cliff_tint) == 32);
FL_STATIC_ASSERT(offsetof(TerrainRow, water) == 44);
FL_STATIC_ASSERT(offsetof(TerrainRow, water_colour) == 48);
FL_STATIC_ASSERT(offsetof(TerrainRow, water_alpha) == 60);
FL_STATIC_ASSERT(offsetof(TerrainRow, water_offset) == 64);
FL_STATIC_ASSERT(offsetof(TerrainRow, water_rise) == 68);
FL_STATIC_ASSERT(offsetof(TerrainRow, nereid) == 72);
FL_STATIC_ASSERT(offsetof(TerrainRow, lod) == 76);
FL_STATIC_ASSERT(offsetof(TerrainRow, lod_range) == 80);
FL_STATIC_ASSERT(offsetof(TerrainRow, smooth) == 84);
FL_STATIC_ASSERT(offsetof(TerrainRow, detail) == 88);
FL_STATIC_ASSERT(offsetof(TerrainRow, bevel) == 92);
FL_STATIC_ASSERT(offsetof(TerrainRow, wobble) == 96);
FL_STATIC_ASSERT(offsetof(TerrainRow, roughness) == 100);
FL_STATIC_ASSERT(offsetof(TerrainRow, sharpness) == 104);
FL_STATIC_ASSERT(offsetof(TerrainRow, macro) == 108);
FL_STATIC_ASSERT(offsetof(TerrainRow, detail_range) == 112);
FL_STATIC_ASSERT(offsetof(TerrainRow, rock) == 116);
FL_STATIC_ASSERT(offsetof(TerrainRow, rock_set) == 128);
FL_STATIC_ASSERT(offsetof(TerrainRow, cover) == 132);
typedef struct GroundKind { int32_t layer; int32_t coloured; Rgb colour; } GroundKind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundKind) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundKind) == 4);
FL_STATIC_ASSERT(offsetof(GroundKind, layer) == 0);
FL_STATIC_ASSERT(offsetof(GroundKind, coloured) == 4);
FL_STATIC_ASSERT(offsetof(GroundKind, colour) == 8);
typedef struct GroundLayer { float scale; Rgb tint; int32_t stochastic; } GroundLayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundLayer) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundLayer) == 4);
FL_STATIC_ASSERT(offsetof(GroundLayer, scale) == 0);
FL_STATIC_ASSERT(offsetof(GroundLayer, tint) == 4);
FL_STATIC_ASSERT(offsetof(GroundLayer, stochastic) == 16);
typedef struct TerritoryRow { int32_t on; float fill; float border; float glow; int32_t pulse; int32_t smooth; float transition; float lift; float room_fill; float scale; float strength; } TerritoryRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TerritoryRow) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(TerritoryRow) == 4);
FL_STATIC_ASSERT(offsetof(TerritoryRow, on) == 0);
FL_STATIC_ASSERT(offsetof(TerritoryRow, fill) == 4);
FL_STATIC_ASSERT(offsetof(TerritoryRow, border) == 8);
FL_STATIC_ASSERT(offsetof(TerritoryRow, glow) == 12);
FL_STATIC_ASSERT(offsetof(TerritoryRow, pulse) == 16);
FL_STATIC_ASSERT(offsetof(TerritoryRow, smooth) == 20);
FL_STATIC_ASSERT(offsetof(TerritoryRow, transition) == 24);
FL_STATIC_ASSERT(offsetof(TerritoryRow, lift) == 28);
FL_STATIC_ASSERT(offsetof(TerritoryRow, room_fill) == 32);
FL_STATIC_ASSERT(offsetof(TerritoryRow, scale) == 36);
FL_STATIC_ASSERT(offsetof(TerritoryRow, strength) == 40);
typedef struct DigRow { int32_t on; float height; Rgb mark; int32_t progress; } DigRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DigRow) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(DigRow) == 4);
FL_STATIC_ASSERT(offsetof(DigRow, on) == 0);
FL_STATIC_ASSERT(offsetof(DigRow, height) == 4);
FL_STATIC_ASSERT(offsetof(DigRow, mark) == 8);
FL_STATIC_ASSERT(offsetof(DigRow, progress) == 20);
typedef struct LaneRow { int32_t on; Rgb colour; Rgb edge; float alpha; float width; int32_t side_lanes; int32_t all; float scale; float strength; } LaneRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LaneRow) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(LaneRow) == 4);
FL_STATIC_ASSERT(offsetof(LaneRow, on) == 0);
FL_STATIC_ASSERT(offsetof(LaneRow, colour) == 4);
FL_STATIC_ASSERT(offsetof(LaneRow, edge) == 16);
FL_STATIC_ASSERT(offsetof(LaneRow, alpha) == 28);
FL_STATIC_ASSERT(offsetof(LaneRow, width) == 32);
FL_STATIC_ASSERT(offsetof(LaneRow, side_lanes) == 36);
FL_STATIC_ASSERT(offsetof(LaneRow, all) == 40);
FL_STATIC_ASSERT(offsetof(LaneRow, scale) == 44);
FL_STATIC_ASSERT(offsetof(LaneRow, strength) == 48);
typedef struct RoadRow { int32_t on; Rgb colour; Rgb edge; float width; float alpha; int32_t cobbles; float scale; float strength; } RoadRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RoadRow) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(RoadRow) == 4);
FL_STATIC_ASSERT(offsetof(RoadRow, on) == 0);
FL_STATIC_ASSERT(offsetof(RoadRow, colour) == 4);
FL_STATIC_ASSERT(offsetof(RoadRow, edge) == 16);
FL_STATIC_ASSERT(offsetof(RoadRow, width) == 28);
FL_STATIC_ASSERT(offsetof(RoadRow, alpha) == 32);
FL_STATIC_ASSERT(offsetof(RoadRow, cobbles) == 36);
FL_STATIC_ASSERT(offsetof(RoadRow, scale) == 40);
FL_STATIC_ASSERT(offsetof(RoadRow, strength) == 44);
typedef struct ConcreteRow { int32_t on; Rgb colour; Rgb seam; float alpha; float scale; float strength; } ConcreteRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ConcreteRow) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ConcreteRow) == 4);
FL_STATIC_ASSERT(offsetof(ConcreteRow, on) == 0);
FL_STATIC_ASSERT(offsetof(ConcreteRow, colour) == 4);
FL_STATIC_ASSERT(offsetof(ConcreteRow, seam) == 16);
FL_STATIC_ASSERT(offsetof(ConcreteRow, alpha) == 28);
FL_STATIC_ASSERT(offsetof(ConcreteRow, scale) == 32);
FL_STATIC_ASSERT(offsetof(ConcreteRow, strength) == 36);
typedef struct MarkRow { TerritoryRow territory; DigRow dig; LaneRow lanes; RoadRow roads; ConcreteRow concrete; } MarkRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MarkRow) == 208);
FL_STATIC_ASSERT(FL_ALIGNOF(MarkRow) == 4);
FL_STATIC_ASSERT(offsetof(MarkRow, territory) == 0);
FL_STATIC_ASSERT(offsetof(MarkRow, dig) == 44);
FL_STATIC_ASSERT(offsetof(MarkRow, lanes) == 68);
FL_STATIC_ASSERT(offsetof(MarkRow, roads) == 120);
FL_STATIC_ASSERT(offsetof(MarkRow, concrete) == 168);
typedef struct DigKind { Rgb rock; Rgb vein; int32_t style; float glow; } DigKind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DigKind) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(DigKind) == 4);
FL_STATIC_ASSERT(offsetof(DigKind, rock) == 0);
FL_STATIC_ASSERT(offsetof(DigKind, vein) == 12);
FL_STATIC_ASSERT(offsetof(DigKind, style) == 24);
FL_STATIC_ASSERT(offsetof(DigKind, glow) == 28);
typedef struct PlanetRow { int32_t kind; int32_t size; int32_t parent; float radius; float sea; float shell; float orbit; float period; float phase; Rgb place; Rgb colour; int32_t air; Rgb air_colour; float air_height; float plants; float plant_size; int32_t style; int32_t detail; float roughness; float craters; int32_t own_detail; int32_t ground; int32_t heights; } PlanetRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlanetRow) == 116);
FL_STATIC_ASSERT(FL_ALIGNOF(PlanetRow) == 4);
FL_STATIC_ASSERT(offsetof(PlanetRow, kind) == 0);
FL_STATIC_ASSERT(offsetof(PlanetRow, size) == 4);
FL_STATIC_ASSERT(offsetof(PlanetRow, parent) == 8);
FL_STATIC_ASSERT(offsetof(PlanetRow, radius) == 12);
FL_STATIC_ASSERT(offsetof(PlanetRow, sea) == 16);
FL_STATIC_ASSERT(offsetof(PlanetRow, shell) == 20);
FL_STATIC_ASSERT(offsetof(PlanetRow, orbit) == 24);
FL_STATIC_ASSERT(offsetof(PlanetRow, period) == 28);
FL_STATIC_ASSERT(offsetof(PlanetRow, phase) == 32);
FL_STATIC_ASSERT(offsetof(PlanetRow, place) == 36);
FL_STATIC_ASSERT(offsetof(PlanetRow, colour) == 48);
FL_STATIC_ASSERT(offsetof(PlanetRow, air) == 60);
FL_STATIC_ASSERT(offsetof(PlanetRow, air_colour) == 64);
FL_STATIC_ASSERT(offsetof(PlanetRow, air_height) == 76);
FL_STATIC_ASSERT(offsetof(PlanetRow, plants) == 80);
FL_STATIC_ASSERT(offsetof(PlanetRow, plant_size) == 84);
FL_STATIC_ASSERT(offsetof(PlanetRow, style) == 88);
FL_STATIC_ASSERT(offsetof(PlanetRow, detail) == 92);
FL_STATIC_ASSERT(offsetof(PlanetRow, roughness) == 96);
FL_STATIC_ASSERT(offsetof(PlanetRow, craters) == 100);
FL_STATIC_ASSERT(offsetof(PlanetRow, own_detail) == 104);
FL_STATIC_ASSERT(offsetof(PlanetRow, ground) == 108);
FL_STATIC_ASSERT(offsetof(PlanetRow, heights) == 112);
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
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TerrainRow
#define FL_TYPE_fl_arr_TerrainRow
typedef struct { TerrainRow *ptr; int64_t len; } fl_arr_TerrainRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TerrainRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GroundKind
#define FL_TYPE_fl_arr_GroundKind
typedef struct { GroundKind *ptr; int64_t len; } fl_arr_GroundKind;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GroundKind) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GroundLayer
#define FL_TYPE_fl_arr_GroundLayer
typedef struct { GroundLayer *ptr; int64_t len; } fl_arr_GroundLayer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GroundLayer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MarkRow
#define FL_TYPE_fl_arr_MarkRow
typedef struct { MarkRow *ptr; int64_t len; } fl_arr_MarkRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MarkRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DigKind
#define FL_TYPE_fl_arr_DigKind
typedef struct { DigKind *ptr; int64_t len; } fl_arr_DigKind;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DigKind) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_str_f32_f32_f32__void
#define FL_TYPE_fl_fn_int_str_f32_f32_f32__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str, float, float, float); void *ctx; } fl_fn_int_str_f32_f32_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str_f32_f32_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_PlanetRow
#define FL_TYPE_fl_arr_PlanetRow
typedef struct { PlanetRow *ptr; int64_t len; } fl_arr_PlanetRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlanetRow) == FL_ALIGNOF(int64_t));
#endif
fl_str nemi_fdg_look_kind_name(int32_t kind);
int32_t nemi_fdg_look_cell_kind(int32_t flags, bool dug);
fl_arr_str nemi_fdg_look_terrain(fl_arr_TerrainRow to, fl_arr_GroundKind kinds, fl_arr_GroundLayer layers, fl_arr_str known, fl_arr_u8 texts, fl_arr_TextSpot spots, fl_fn_str__void tell);
void nemi_fdg_look_materials(fl_arr_u8 texts, fl_arr_TextSpot spots, int32_t w, int32_t h, fl_arr_u8 to);
fl_arr_str nemi_fdg_look_marks(fl_arr_MarkRow to, fl_arr_DigKind kinds, fl_str letters, fl_arr_str known, fl_arr_u8 texts, fl_arr_TextSpot spots, bool fixed, fl_fn_int_str_f32_f32_f32__void tell);
fl_str nemi_fdg_shore_type_said(fl_arr_f32 row, fl_arr_str texts);
fl_str nemi_fdg_water_network_said(fl_arr_f64 row, fl_arr_str texts);
fl_str nemi_fdg_planet_detail_fault(int64_t bytes, int32_t size, int32_t scale);
void nemi_fdg_planet_heights(fl_arr_u8 from, fl_arr_u8 to);
static void fl_tramp_92103f32(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
static void fl_tramp_e5c12336(void *self, int32_t b0, tn_str * b1, float b2, float b3, float b4) {
	((void (*)(void *, int32_t, fl_str, float, float, float))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len }, (float)(b2), (float)(b3), (float)(b4));
}
__attribute__((visibility("default"))) fl_str nemi_fdg_look_kind_name(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_kind_name_view_data(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_look_cell_kind(int32_t fl_a0, bool fl_a1) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_cell_kind((int32_t)(fl_a0), (uint8_t)((fl_a1) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_look_terrain(fl_arr_TerrainRow fl_a0, fl_arr_GroundKind fl_a1, fl_arr_GroundLayer fl_a2, fl_arr_str fl_a3, fl_arr_u8 fl_a4, fl_arr_TextSpot fl_a5, fl_fn_str__void fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		void * q6 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a6).fn, (fl_a6).ctx);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_terrain_look_TerrainRow));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_terrain_look_GroundKind));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_terrain_look_GroundLayer));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_terrain(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) void nemi_fdg_look_materials(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_u8 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		f_materials_view_data(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_look_marks(fl_arr_MarkRow fl_a0, fl_arr_DigKind fl_a1, fl_str fl_a2, fl_arr_str fl_a3, fl_arr_u8 fl_a4, fl_arr_TextSpot fl_a5, bool fl_a6, fl_fn_int_str_f32_f32_f32__void fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		void * q7 = tn_lib_closure((void *)fl_tramp_e5c12336, (void *)(fl_a7).fn, (fl_a7).ctx);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_mark_look_MarkRow));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_mark_look_DigKind));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_marks_view_data(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_shore_types(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_fn_str__void fl_a2, fl_arr_f32 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q2 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a2).fn, (fl_a2).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t r;
		tn_enum * x = f_types_view_data(q0, q1, q2);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f32){ (float *)(((V_caa9cd69_10 *)x)->f0)->p, (((V_caa9cd69_10 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_10 *)x)->f0)->d, (((V_93a359bc_10 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f32){ (float *)(((V_9cbc26ad_10 *)x)->f0)->p, (((V_9cbc26ad_10 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_10 *)x)->f0)->d, (((V_ea9277c9_10 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_shore_type_said(fl_arr_f32 fl_a0, fl_arr_str fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_str * x = f_type_said(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_water_network(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_str fl_a2, fl_fn_str__void fl_a3, fl_arr_f64 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		void * q3 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a3).fn, (fl_a3).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t r;
		tn_enum * x = f_network_view_data(q0, q1, q2, q3);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f64){ (double *)(((V_caa9cd69_15 *)x)->f0)->p, (((V_caa9cd69_15 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_24 *)x)->f0)->d, (((V_93a359bc_24 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f64){ (double *)(((V_9cbc26ad_15 *)x)->f0)->p, (((V_9cbc26ad_15 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_24 *)x)->f0)->d, (((V_ea9277c9_24 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_water_network_said(fl_arr_f64 fl_a0, fl_arr_str fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(double));
		tn_str * x = f_network_said_view_data(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_planet_bodies(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_int fl_a2, fl_fn_str__void fl_a3, fl_fn_str__void fl_a4, fl_arr_PlanetRow *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q3 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a4).fn, (fl_a4).ctx);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		int32_t r;
		tn_enum * x = f_planet_bodies(q0, q1, q2, q3, q4);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_PlanetRow){ (PlanetRow *)(((V_caa9cd69_37 *)x)->f0)->p, (((V_caa9cd69_37 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_69 *)x)->f0)->d, (((V_93a359bc_69 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_PlanetRow){ (PlanetRow *)(((V_9cbc26ad_37 *)x)->f0)->p, (((V_9cbc26ad_37 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_69 *)x)->f0)->d, (((V_ea9277c9_69 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_planet_file_ground(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_i16 fl_a4, fl_arr_i16 fl_a5, fl_arr_u8 fl_a6, bool *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int16_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int16_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		int32_t r;
		tn_enum * x = f_planet_ground(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = ((((V_a7381ed0_2 *)x)->f0) != 0); r = 0; }
#if __SIZEOF_POINTER__ == 8
		else { tn_lib_fail((((V_93a359bc_25 *)x)->f0)->d, (((V_93a359bc_25 *)x)->f0)->len, -1); r = 1; }
#else
		else { tn_lib_fail((((V_ea9277c9_25 *)x)->f0)->d, (((V_ea9277c9_25 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_planet_detail_fault(int64_t fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_str * x = f_detail_fault_view_data(q0, q1, q2);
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
__attribute__((visibility("default"))) void nemi_fdg_planet_heights(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_heights_view_data(&s0, &s1);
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
		f_heights_view_data(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
