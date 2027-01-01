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
typedef struct S_field_sheet_MapFieldLook S_field_sheet_MapFieldLook;
typedef struct S_field_sheet_MapFieldKind S_field_sheet_MapFieldKind;
typedef struct S_field_sheet_MapFieldGrid S_field_sheet_MapFieldGrid;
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
struct S_trees_Spot { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_trees_Spot) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f2) == 16, "layout");
_Static_assert(sizeof(struct S_trees_Spot) == 24, "layout");
#endif
struct S_field_sheet_MapFieldLook { double f0; double f1; double f2; double f3; float f4; float f5; float f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_field_sheet_MapFieldLook) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldLook, f12) == 64, "layout");
_Static_assert(sizeof(struct S_field_sheet_MapFieldLook) == 72, "layout");
#endif
struct S_field_sheet_MapFieldKind { int32_t f0; int32_t f1; int32_t f2; uint8_t f3; uint8_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_field_sheet_MapFieldKind) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldKind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldKind, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldKind, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldKind, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldKind, f4) == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldKind, f5) == 14, "layout");
_Static_assert(sizeof(struct S_field_sheet_MapFieldKind) == 16, "layout");
#endif
struct S_field_sheet_MapFieldGrid { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_field_sheet_MapFieldGrid) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldGrid, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldGrid, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldGrid, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldGrid, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldGrid, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_field_sheet_MapFieldGrid, f5) == 20, "layout");
_Static_assert(sizeof(struct S_field_sheet_MapFieldGrid) == 24, "layout");
#endif
struct S_view_fields_Rgb { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_fields_Rgb) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Rgb, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Rgb, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_fields_Rgb, f2) == 8, "layout");
_Static_assert(sizeof(struct S_view_fields_Rgb) == 12, "layout");
#endif
struct S_number_prefix_Parsed { double f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_number_prefix_Parsed) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f0) == 8, "layout");
_Static_assert(sizeof(struct S_number_prefix_Parsed) == 16, "layout");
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
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
static inline S_field_sheet_MapFieldLook f_view_field_look(tn_arr * v0, tn_arr * v1, S_field_sheet_MapFieldKind v2, tn_arr * v3, void * v4);
static void f_view_field_picture(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, tn_arr * v7);
static tn_arr * f_view_field_sparks(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static inline int32_t f_view_field_step(int32_t v0, int32_t v1);
static void f_view_field_sheet_of(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4);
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
static inline int32_t f_squares_view_ground(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static void f__stops_field_sheet(tn_arr * v0, tn_arr * v1);
static tn_str * f__word_field_sheet(S_game_rows_Doc * v0, S_view_fields_Block * v1, tn_str * v2);
static inline double f__f64_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1, double v2);
static inline S_field_sheet_MapFieldLook f_read_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1, S_field_sheet_MapFieldKind v2, tn_arr * v3, void * v4);
static void f__colours_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1, S_field_sheet_MapFieldLook v2, tn_arr * v3);
static inline S_view_fields_Rgb f__colour_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline float f__part_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f__sight_field_sheet(S_field_sheet_MapFieldGrid v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f_picture_field_sheet(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, tn_arr * v7);
static tn_arr * f_sparks(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static inline int32_t f_step_field_sheet(int32_t v0, int32_t v1);
static inline int32_t f_points_field_sheet(int32_t v0, int32_t v1);
static void f_sheet_field_sheet(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4);
static inline float f__middle_field_sheet(float v0, int32_t v1);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static inline uint8_t f_is_object_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_number_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int64_t f__mark_view_fields(int32_t v0, int32_t v1);
static S_view_fields_Block * f_open_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f__is_view_fields(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static inline S_game_rows_At f_part_view_fields(S_view_fields_Block * v0, tn_str * v1);
static inline uint8_t f_has_view_fields(S_view_fields_Block * v0, tn_str * v1);
static tn_str * f_word_view_fields(S_view_fields_Block * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_flag_view_fields(S_view_fields_Block * v0, tn_str * v1, uint8_t v2);
static inline float f_number_view_fields(S_view_fields_Block * v0, tn_str * v1, float v2);
static inline float f_number_at_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, float v2);
static inline int64_t f_whole_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2);
static inline S_game_rows_At f_item_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_enum * f_list_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static inline int32_t f__digit_view_fields(int32_t v0);
static E_46a2fb23 f_hex_colour(tn_str * v0);
struct c_mesh_reduce_930 { int64_t a_279; int32_t *o_279; tn_arr * v7; int32_t v5; int32_t v13; int32_t v8; };
static void w_mesh_reduce_836(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_930 *c = c_;
int64_t a_279 = c->a_279; int32_t *o_279 = c->o_279;
tn_arr * v7 = c->v7;
int32_t v5 = c->v5;
int32_t v13 = c->v13;
int32_t v8 = c->v8;
int32_t v14;
for (int64_t i_279 = lo; i_279 < hi; i_279++) {
v14 = a_279 + i_279;
int32_t t_280; if (__builtin_expect(__builtin_mul_overflow(v14, v13, &t_280), 0)) tn_panic(217, 16106127574, 0, 0);
int32_t t_281; if (__builtin_expect(__builtin_add_overflow(v5, t_280, &t_281), 0)) tn_panic(217, 16106127574, 0, 0);
if (__builtin_expect(v8 == 0, 0)) tn_panic(2, 16106127574, 0, 0);
if (__builtin_expect(v8 == -1 && t_281 == INT32_MIN, 0)) tn_panic(3, 16106127574, 0, 0);
int64_t t_282 = (int64_t)(t_281 % v8);
if (__builtin_expect((uint64_t)t_282 >= (uint64_t)v7->len, 0)) tn_panic(1, 16106127574, t_282, v7->len);
int32_t t_283 = ((int32_t *)v7->p)[t_282];
o_279[i_279] = t_283;
}
}
static inline S_field_sheet_MapFieldLook f_view_field_look(tn_arr * v0, tn_arr * v1, S_field_sheet_MapFieldKind v2, tn_arr * v3, void * v4) {
S_game_rows_Doc * v5;
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
v5 = t_1;
S_field_sheet_MapFieldLook t_2 = f_read_field_sheet(v5, ((S_game_rows_At){ .f0 = 0 }), v2, v3, v4);
return t_2;
}
static void f_view_field_picture(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, tn_arr * v7) {
f_picture_field_sheet(v0, v1, v2, v3, v4, v5, v6, v7);
}
static tn_arr * f_view_field_sparks(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
tn_arr * t_1 = f_sparks(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline int32_t f_view_field_step(int32_t v0, int32_t v1) {
int32_t t_1 = f_step_field_sheet(v0, v1);
return t_1;
}
static void f_view_field_sheet_of(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4) {
f_sheet_field_sheet(v0, v1, v2, v3, v4);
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
static inline int32_t f_squares_view_ground(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
v4 = v1;
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_1), 0)) tn_panic(217, 16005464535, 0, 0);
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v5 = 0; v5 < t_2; v5++) {
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_4), 0)) tn_panic(217, 16005464536, 0, 0);
int32_t t_5 = t_4;
if (__builtin_expect(tn_counts_in(v4, INT64_C(6), 0, t_5), 1)) {
for (v6 = 0; v6 < t_5; v6++) {
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v5, v2, &t_6), 0)) tn_panic(217, 16005464537, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v6, &t_7), 0)) tn_panic(217, 16005464537, 0, 0);
v7 = t_7;
int64_t t_8 = (int64_t)v4;
int64_t t_9 = ((int64_t)v7);
if (__builtin_expect((uint32_t)t_9 != t_9, 0)) tn_panic(17, 16005464538, t_9, 5);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464538, t_8, l_3);
((uint32_t *)d_3)[t_8] = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_10), 0)) tn_panic(217, 16005464539, 0, 0);
int64_t t_11 = (int64_t)t_10;
int64_t t_12 = ((((int64_t)v7) + ((int64_t)v2)) + INT64_C(1));
if (__builtin_expect((uint32_t)t_12 != t_12, 0)) tn_panic(17, 16005464539, t_12, 5);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464539, t_11, l_3);
((uint32_t *)d_3)[t_11] = t_12;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_13), 0)) tn_panic(217, 16005464540, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15 = (((int64_t)v7) + INT64_C(1));
if (__builtin_expect((uint32_t)t_15 != t_15, 0)) tn_panic(17, 16005464540, t_15, 5);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464540, t_14, l_3);
((uint32_t *)d_3)[t_14] = t_15;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_16), 0)) tn_panic(217, 16005464541, 0, 0);
int64_t t_17 = (int64_t)t_16;
int64_t t_18 = ((int64_t)v7);
if (__builtin_expect((uint32_t)t_18 != t_18, 0)) tn_panic(17, 16005464541, t_18, 5);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464541, t_17, l_3);
((uint32_t *)d_3)[t_17] = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_19), 0)) tn_panic(217, 16005464542, 0, 0);
int64_t t_20 = (int64_t)t_19;
int64_t t_21 = (((int64_t)v7) + ((int64_t)v2));
if (__builtin_expect((uint32_t)t_21 != t_21, 0)) tn_panic(17, 16005464542, t_21, 5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464542, t_20, l_3);
((uint32_t *)d_3)[t_20] = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v4, 5, &t_22), 0)) tn_panic(217, 16005464543, 0, 0);
int64_t t_23 = (int64_t)t_22;
int64_t t_24 = ((((int64_t)v7) + ((int64_t)v2)) + INT64_C(1));
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 16005464543, t_24, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464543, t_23, l_3);
((uint32_t *)d_3)[t_23] = t_24;
v4 = (v4 + 6);
}
} else {
for (v6 = 0; v6 < t_5; v6++) {
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v5, v2, &t_25), 0)) tn_panic(217, 16005464537, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v6, &t_26), 0)) tn_panic(217, 16005464537, 0, 0);
v7 = t_26;
int64_t t_27 = (int64_t)v4;
int64_t t_28 = ((int64_t)v7);
if (__builtin_expect((uint32_t)t_28 != t_28, 0)) tn_panic(17, 16005464538, t_28, 5);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464538, t_27, l_3);
((uint32_t *)d_3)[t_27] = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_29), 0)) tn_panic(217, 16005464539, 0, 0);
int64_t t_30 = (int64_t)t_29;
int64_t t_31 = ((((int64_t)v7) + ((int64_t)v2)) + INT64_C(1));
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 16005464539, t_31, 5);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464539, t_30, l_3);
((uint32_t *)d_3)[t_30] = t_31;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_32), 0)) tn_panic(217, 16005464540, 0, 0);
int64_t t_33 = (int64_t)t_32;
int64_t t_34 = (((int64_t)v7) + INT64_C(1));
if (__builtin_expect((uint32_t)t_34 != t_34, 0)) tn_panic(17, 16005464540, t_34, 5);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464540, t_33, l_3);
((uint32_t *)d_3)[t_33] = t_34;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_35), 0)) tn_panic(217, 16005464541, 0, 0);
int64_t t_36 = (int64_t)t_35;
int64_t t_37 = ((int64_t)v7);
if (__builtin_expect((uint32_t)t_37 != t_37, 0)) tn_panic(17, 16005464541, t_37, 5);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464541, t_36, l_3);
((uint32_t *)d_3)[t_36] = t_37;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_38), 0)) tn_panic(217, 16005464542, 0, 0);
int64_t t_39 = (int64_t)t_38;
int64_t t_40 = (((int64_t)v7) + ((int64_t)v2));
if (__builtin_expect((uint32_t)t_40 != t_40, 0)) tn_panic(17, 16005464542, t_40, 5);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464542, t_39, l_3);
((uint32_t *)d_3)[t_39] = t_40;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v4, 5, &t_41), 0)) tn_panic(217, 16005464543, 0, 0);
int64_t t_42 = (int64_t)t_41;
int64_t t_43 = ((((int64_t)v7) + ((int64_t)v2)) + INT64_C(1));
if (__builtin_expect((uint32_t)t_43 != t_43, 0)) tn_panic(17, 16005464543, t_43, 5);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_3, 0)) tn_panic(1, 16005464543, t_42, l_3);
((uint32_t *)d_3)[t_42] = t_43;
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_44), 0)) tn_panic(217, 16005464544, 0, 0);
v4 = t_44;
}

}

}

}

return v4;
}
static void f__stops_field_sheet(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = (4 * 5);
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_1, l_2) && tn_fits(INT64_C(0), 0, t_1, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_1; v2++) {
int32_t t_4 = v1->len;
v3 = ((t_4 - 5) + (v2 % 5));
int64_t t_5 = (int64_t)v2;
float t_6;
int32_t t_7 = v1->len;
uint8_t t_8 = (v2 < t_7);
switch (t_8) {
case INT64_C(1):
{
float t_9 = ((float *)d_3)[(int64_t)v2];
t_6 = t_9;
break;
}
default: {
float t_10;
uint8_t t_11 = ((v2 % 5) == 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = (1.0f);
break;
}
default: {
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127397, t_12, l_3);
float t_13 = ((float *)d_3)[t_12];
t_10 = t_13;
break;
}
}
t_6 = t_10;
break;
}
}
((float *)d_2)[t_5] = t_6;
}
} else {
for (v2 = 0; v2 < t_1; v2++) {
int32_t t_14 = v1->len;
v3 = ((t_14 - 5) + (v2 % 5));
int64_t t_15 = (int64_t)v2;
float t_16;
int32_t t_17 = v1->len;
uint8_t t_18 = (v2 < t_17);
switch (t_18) {
case INT64_C(1):
{
int64_t t_19 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127397, t_19, l_3);
float t_20 = ((float *)d_3)[t_19];
t_16 = t_20;
break;
}
default: {
float t_21;
uint8_t t_22 = ((v2 % 5) == 0);
switch (t_22) {
case INT64_C(1):
{
t_21 = (1.0f);
break;
}
default: {
int64_t t_23 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 16106127397, t_23, l_3);
float t_24 = ((float *)d_3)[t_23];
t_21 = t_24;
break;
}
}
t_16 = t_21;
break;
}
}
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_2, 0)) tn_panic(1, 16106127397, t_15, l_2);
((float *)d_2)[t_15] = t_16;
}

}

}
static tn_str * f__word_field_sheet(S_game_rows_Doc * v0, S_view_fields_Block * v1, tn_str * v2) {
S_game_rows_At t_1 = f_part_view_fields(v1, v2);
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_word_game_rows(v0, t_1, ((tn_str *)&s_2));
return t_3;
}
static inline double f__f64_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1, double v2) {
double t_1;
uint8_t t_2 = f_is_number_view_fields(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
double t_4 = f_number_game_rows(v0, v1);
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
static inline S_field_sheet_MapFieldLook f_read_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1, S_field_sheet_MapFieldKind v2, tn_arr * v3, void * v4) {
S_view_fields_Block * v5;
double v6;
double v7;
double v8;
double v9;
double v10;
S_field_sheet_MapFieldLook v11;
S_game_rows_At v12;
S_game_rows_At v13;
S_view_fields_Block * v14;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
v5 = t_1;
double t_2;
uint8_t t_3 = v2.f4;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
t_2 = ((1.0) / (65536.0));
break;
}
default: {
t_2 = (1.0);
break;
}
}
v6 = t_2;
int32_t t_5 = v2.f2;
v7 = (((double)t_5) * v6);
double t_6;
uint8_t t_7 = v2.f3;
uint8_t t_8 = t_7;
switch (t_8) {
case INT64_C(1):
{
int32_t t_9 = v2.f0;
double t_10 = tn_max_f64((((double)t_9) * v6), v7);
t_6 = t_10;
break;
}
default: {
t_6 = v7;
break;
}
}
v8 = t_6;
double t_11;
uint8_t t_12 = v2.f3;
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
int32_t t_14 = v2.f1;
t_11 = (((double)t_14) * v6);
break;
}
default: {
double t_15;
uint8_t t_16 = v2.f4;
uint8_t t_17 = t_16;
switch (t_17) {
case INT64_C(1):
{
t_15 = (1.0);
break;
}
default: {
t_15 = (100.0);
break;
}
}
t_11 = (v8 + t_15);
break;
}
}
v9 = t_11;
double t_18;
uint8_t t_19 = v2.f4;
uint8_t t_20 = t_19;
switch (t_20) {
case INT64_C(1):
{
t_18 = (0.01);
break;
}
default: {
t_18 = (1.0);
break;
}
}
v10 = (v8 + t_18);
int32_t t_21;
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 115,104,111,119,0 } };
uint8_t t_23 = f_flag_view_fields(v5, ((tn_str *)&s_22), 1);
uint8_t t_24 = t_23;
switch (t_24) {
case INT64_C(1):
{
t_21 = 1;
break;
}
default: {
t_21 = 0;
break;
}
}
S_field_sheet_MapFieldLook t_25 = (S_field_sheet_MapFieldLook){ .f0 = v8, .f1 = v9, .f2 = v10, .f3 = (1.0), .f4 = (1.0f), .f5 = (0.06f), .f6 = (1.5f), .f7 = 0, .f8 = 1, .f9 = 24, .f10 = t_21, .f11 = 0, .f12 = 0 };
v11 = t_25;
static const struct { int32_t len; char d[7]; } s_26 = { 6, { 112,114,101,115,101,116,0 } };
tn_str * t_27;
uint8_t t_28 = v2.f5;
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 99,114,101,101,112,0 } };
t_27 = ((tn_str *)&s_30);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 104,101,97,116,0 } };
t_27 = ((tn_str *)&s_31);
break;
}
}
tn_str * t_32 = f_word_view_fields(v5, ((tn_str *)&s_26), t_27);
tn_str * t_33 = t_32;
static const struct { int32_t len; char d[5]; } s_34 = { 4, { 102,105,114,101,0 } };
static const struct { int32_t len; char d[5]; } s_35 = { 4, { 108,97,118,97,0 } };
static const struct { int32_t len; char d[6]; } s_36 = { 5, { 119,97,116,101,114,0 } };
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 103,97,115,0 } };
static const struct { int32_t len; char d[6]; } s_38 = { 5, { 99,114,101,101,112,0 } };
if (tn_streq(t_33, ((tn_str *)&s_34))) {
tn_arr * t_39 = tn_del_arr_new(0, 20, 4, 5184, 16106127418);
((float *)t_39->p)[0] = (0.0f);
((float *)t_39->p)[1] = (0.35f);
((float *)t_39->p)[2] = (0.05f);
((float *)t_39->p)[3] = (0.0f);
((float *)t_39->p)[4] = (0.35f);
((float *)t_39->p)[5] = (0.35f);
((float *)t_39->p)[6] = (0.95f);
((float *)t_39->p)[7] = (0.3f);
((float *)t_39->p)[8] = (0.04f);
((float *)t_39->p)[9] = (0.75f);
((float *)t_39->p)[10] = (0.75f);
((float *)t_39->p)[11] = (1.0f);
((float *)t_39->p)[12] = (0.62f);
((float *)t_39->p)[13] = (0.15f);
((float *)t_39->p)[14] = (0.9f);
((float *)t_39->p)[15] = (1.0f);
((float *)t_39->p)[16] = (1.0f);
((float *)t_39->p)[17] = (0.93f);
((float *)t_39->p)[18] = (0.6f);
((float *)t_39->p)[19] = (0.95f);
f__stops_field_sheet(v3, t_39);
v11.f7 = 1;
v11.f11 = 1;
v11.f3 = v10;
} else
if (tn_streq(t_33, ((tn_str *)&s_35))) {
tn_arr * t_40 = tn_del_arr_new(0, 20, 4, 5184, 16106127424);
((float *)t_40->p)[0] = (0.0f);
((float *)t_40->p)[1] = (0.15f);
((float *)t_40->p)[2] = (0.03f);
((float *)t_40->p)[3] = (0.02f);
((float *)t_40->p)[4] = (0.8f);
((float *)t_40->p)[5] = (0.4f);
((float *)t_40->p)[6] = (0.75f);
((float *)t_40->p)[7] = (0.12f);
((float *)t_40->p)[8] = (0.02f);
((float *)t_40->p)[9] = (0.92f);
((float *)t_40->p)[10] = (0.8f);
((float *)t_40->p)[11] = (1.0f);
((float *)t_40->p)[12] = (0.45f);
((float *)t_40->p)[13] = (0.05f);
((float *)t_40->p)[14] = (0.96f);
((float *)t_40->p)[15] = (1.0f);
((float *)t_40->p)[16] = (1.0f);
((float *)t_40->p)[17] = (0.85f);
((float *)t_40->p)[18] = (0.35f);
((float *)t_40->p)[19] = (1.0f);
f__stops_field_sheet(v3, t_40);
v11.f7 = 1;
v11.f4 = (0.3f);
} else
if (tn_streq(t_33, ((tn_str *)&s_36))) {
tn_arr * t_41 = tn_del_arr_new(0, 15, 4, 5184, 16106127429);
((float *)t_41->p)[0] = (0.0f);
((float *)t_41->p)[1] = (0.25f);
((float *)t_41->p)[2] = (0.5f);
((float *)t_41->p)[3] = (0.75f);
((float *)t_41->p)[4] = (0.35f);
((float *)t_41->p)[5] = (0.25f);
((float *)t_41->p)[6] = (0.18f);
((float *)t_41->p)[7] = (0.42f);
((float *)t_41->p)[8] = (0.72f);
((float *)t_41->p)[9] = (0.6f);
((float *)t_41->p)[10] = (1.0f);
((float *)t_41->p)[11] = (0.06f);
((float *)t_41->p)[12] = (0.18f);
((float *)t_41->p)[13] = (0.45f);
((float *)t_41->p)[14] = (0.85f);
f__stops_field_sheet(v3, t_41);
v11.f7 = 2;
} else
if (tn_streq(t_33, ((tn_str *)&s_37))) {
tn_arr * t_42 = tn_del_arr_new(0, 10, 4, 5184, 16106127433);
((float *)t_42->p)[0] = (0.0f);
((float *)t_42->p)[1] = (0.45f);
((float *)t_42->p)[2] = (0.75f);
((float *)t_42->p)[3] = (0.2f);
((float *)t_42->p)[4] = (0.1f);
((float *)t_42->p)[5] = (1.0f);
((float *)t_42->p)[6] = (0.55f);
((float *)t_42->p)[7] = (0.85f);
((float *)t_42->p)[8] = (0.15f);
((float *)t_42->p)[9] = (0.6f);
f__stops_field_sheet(v3, t_42);
v11.f7 = 4;
v11.f5 = (0.5f);
} else
if (tn_streq(t_33, ((tn_str *)&s_38))) {
tn_arr * t_43 = tn_del_arr_new(0, 10, 4, 5184, 16106127438);
((float *)t_43->p)[0] = (0.0f);
((float *)t_43->p)[1] = (0.45f);
((float *)t_43->p)[2] = (0.2f);
((float *)t_43->p)[3] = (0.55f);
((float *)t_43->p)[4] = (0.25f);
((float *)t_43->p)[5] = (1.0f);
((float *)t_43->p)[6] = (0.55f);
((float *)t_43->p)[7] = (0.25f);
((float *)t_43->p)[8] = (0.65f);
((float *)t_43->p)[9] = (0.55f);
f__stops_field_sheet(v3, t_43);
v11.f7 = 3;
} else
if (1) {
tn_arr * t_44 = tn_del_arr_new(0, 15, 4, 5184, 16106127441);
((float *)t_44->p)[0] = (0.0f);
((float *)t_44->p)[1] = (0.1f);
((float *)t_44->p)[2] = (0.2f);
((float *)t_44->p)[3] = (0.9f);
((float *)t_44->p)[4] = (0.3f);
((float *)t_44->p)[5] = (0.5f);
((float *)t_44->p)[6] = (0.95f);
((float *)t_44->p)[7] = (0.85f);
((float *)t_44->p)[8] = (0.2f);
((float *)t_44->p)[9] = (0.55f);
((float *)t_44->p)[10] = (1.0f);
((float *)t_44->p)[11] = (0.95f);
((float *)t_44->p)[12] = (0.15f);
((float *)t_44->p)[13] = (0.1f);
((float *)t_44->p)[14] = (0.7f);
f__stops_field_sheet(v3, t_44);
} else
__builtin_unreachable();
static const struct { int32_t len; char d[6]; } s_45 = { 5, { 114,97,110,103,101,0 } };
S_game_rows_At t_46 = f_part_view_fields(v5, ((tn_str *)&s_45));
v12 = t_46;
int32_t t_47 = f_kind_of_game_rows(v0, v12);
uint8_t t_48 = (t_47 == 4);
if (t_48) {
int32_t t_49 = f_size_of_game_rows(v0, v12);
t_48 = (t_49 == 2);
}
if (t_48) {
S_game_rows_At t_50 = f_item_view_fields(v0, v12, 0);
double t_51 = v11.f0;
double t_52 = f__f64_field_sheet(v0, t_50, t_51);
v11.f0 = t_52;
S_game_rows_At t_53 = f_item_view_fields(v0, v12, 1);
double t_54 = v11.f1;
double t_55 = f__f64_field_sheet(v0, t_53, t_54);
v11.f1 = t_55;
}
double t_56 = v11.f1;
double t_57 = v11.f0;
if ((t_56 <= t_57)) {
double t_58 = v11.f0;
v11.f1 = (t_58 + (1.0));
}
static const struct { int32_t len; char d[10]; } s_59 = { 9, { 116,104,114,101,115,104,111,108,100,0 } };
S_game_rows_At t_60 = f_part_view_fields(v5, ((tn_str *)&s_59));
double t_61 = v11.f2;
double t_62 = f__f64_field_sheet(v0, t_60, t_61);
v11.f2 = t_62;
static const struct { int32_t len; char d[7]; } s_63 = { 6, { 99,111,108,111,114,115,0 } };
S_game_rows_At t_64 = f_part_view_fields(v5, ((tn_str *)&s_63));
f__colours_field_sheet(v0, t_64, v11, v3);
static const struct { int32_t len; char d[6]; } s_65 = { 5, { 98,108,101,110,100,0 } };
uint8_t t_66 = f_has_view_fields(v5, ((tn_str *)&s_65));
if (t_66) {
int32_t t_67;
static const struct { int32_t len; char d[6]; } s_68 = { 5, { 98,108,101,110,100,0 } };
tn_str * t_69 = f__word_field_sheet(v0, v5, ((tn_str *)&s_68));
static const struct { int32_t len; char d[4]; } s_70 = { 3, { 97,100,100,0 } };
uint8_t t_71 = ((uint8_t)tn_streq(t_69, ((tn_str *)&s_70)));
switch (t_71) {
case INT64_C(1):
{
t_67 = 1;
break;
}
default: {
t_67 = 0;
break;
}
}
v11.f11 = t_67;
}
static const struct { int32_t len; char d[8]; } s_72 = { 7, { 97,110,105,109,97,116,101,0 } };
uint8_t t_73 = f_has_view_fields(v5, ((tn_str *)&s_72));
if (t_73) {
int32_t t_74;
static const struct { int32_t len; char d[8]; } s_75 = { 7, { 97,110,105,109,97,116,101,0 } };
tn_str * t_76 = f__word_field_sheet(v0, v5, ((tn_str *)&s_75));
tn_str * t_77 = t_76;
static const struct { int32_t len; char d[5]; } s_78 = { 4, { 102,105,114,101,0 } };
static const struct { int32_t len; char d[6]; } s_79 = { 5, { 119,97,116,101,114,0 } };
static const struct { int32_t len; char d[6]; } s_80 = { 5, { 112,117,108,115,101,0 } };
static const struct { int32_t len; char d[6]; } s_81 = { 5, { 100,114,105,102,116,0 } };
if (tn_streq(t_77, ((tn_str *)&s_78))) {
t_74 = 1;
} else
if (tn_streq(t_77, ((tn_str *)&s_79))) {
t_74 = 2;
} else
if (tn_streq(t_77, ((tn_str *)&s_80))) {
t_74 = 3;
} else
if (tn_streq(t_77, ((tn_str *)&s_81))) {
t_74 = 4;
} else
if (1) {
t_74 = 0;
} else
__builtin_unreachable();
v11.f7 = t_74;
}
static const struct { int32_t len; char d[6]; } s_82 = { 5, { 115,112,101,101,100,0 } };
float t_83 = v11.f4;
float t_84 = f_number_view_fields(v5, ((tn_str *)&s_82), t_83);
v11.f4 = t_84;
static const struct { int32_t len; char d[7]; } s_85 = { 6, { 104,101,105,103,104,116,0 } };
float t_86 = v11.f5;
float t_87 = f_number_view_fields(v5, ((tn_str *)&s_85), t_86);
v11.f5 = t_87;
int32_t t_88;
static const struct { int32_t len; char d[6]; } s_89 = { 5, { 99,101,108,108,115,0 } };
uint8_t t_90 = f_flag_view_fields(v5, ((tn_str *)&s_89), 0);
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
v11.f12 = t_88;
static const struct { int32_t len; char d[4]; } s_92 = { 3, { 102,111,103,0 } };
uint8_t t_93 = f_has_view_fields(v5, ((tn_str *)&s_92));
if (t_93) {
int32_t t_94;
static const struct { int32_t len; char d[4]; } s_95 = { 3, { 102,111,103,0 } };
tn_str * t_96 = f__word_field_sheet(v0, v5, ((tn_str *)&s_95));
tn_str * t_97 = t_96;
static const struct { int32_t len; char d[5]; } s_98 = { 4, { 110,111,110,101,0 } };
static const struct { int32_t len; char d[8]; } s_99 = { 7, { 118,105,115,105,98,108,101,0 } };
if (tn_streq(t_97, ((tn_str *)&s_98))) {
t_94 = 0;
} else
if (tn_streq(t_97, ((tn_str *)&s_99))) {
t_94 = 2;
} else
if (1) {
t_94 = 1;
} else
__builtin_unreachable();
v11.f8 = t_94;
}
static const struct { int32_t len; char d[10]; } s_100 = { 9, { 112,97,114,116,105,99,108,101,115,0 } };
S_game_rows_At t_101 = f_part_view_fields(v5, ((tn_str *)&s_100));
v13 = t_101;
uint8_t t_102 = f_is_object_view_fields(v0, v13);
if (t_102) {
S_view_fields_Block * t_103 = f_open_view_fields(v0, v13);
v14 = t_103;
static const struct { int32_t len; char d[7]; } s_104 = { 6, { 101,102,102,101,99,116,0 } };
static const struct { int32_t len; char d[1]; } s_105 = { 0, { 0 } };
tn_str * t_106 = f_word_view_fields(v14, ((tn_str *)&s_104), ((tn_str *)&s_105));
((void (*)(void *, tn_str *))*(void **)v4)(v4, t_106);
static const struct { int32_t len; char d[6]; } s_107 = { 5, { 97,98,111,118,101,0 } };
S_game_rows_At t_108 = f_part_view_fields(v14, ((tn_str *)&s_107));
double t_109 = v11.f2;
double t_110 = f__f64_field_sheet(v0, t_108, t_109);
v11.f3 = t_110;
static const struct { int32_t len; char d[4]; } s_111 = { 3, { 109,97,120,0 } };
S_game_rows_At t_112 = f_part_view_fields(v14, ((tn_str *)&s_111));
int64_t t_113 = f_whole_view_fields(v0, t_112, INT64_C(24));
int64_t t_114 = INT64_C(0);
int64_t t_115 = t_114 > t_113 ? t_114 : t_113;
int64_t t_116 = INT64_C(256);
int64_t t_117 = t_116 < t_115 ? t_116 : t_115;
v11.f9 = ((int32_t)t_117);
static const struct { int32_t len; char d[6]; } s_118 = { 5, { 101,118,101,114,121,0 } };
S_game_rows_At t_119 = f_part_view_fields(v14, ((tn_str *)&s_118));
double t_120 = f__f64_field_sheet(v0, t_119, (1.5));
double t_121 = tn_max_f64((0.1), t_120);
v11.f6 = ((float)t_121);
}
return v11;
}
static void f__colours_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1, S_field_sheet_MapFieldLook v2, tn_arr * v3) {
int32_t v4;
S_game_rows_At v5;
tn_arr * v6;
S_view_fields_Rgb v7;
int32_t v8;
int32_t v9;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v4 = 0;
tn_arr * t_2 = f_list_of_game_rows(v0, v1);
tn_arr * t_3 = t_2;
int32_t t_4 = t_3->len;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
if (tn_counts(v4, INT64_C(1), t_4)) {
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { tn_release(m_6); tn_del_round(dr_7);
v5 = ((S_game_rows_At *)t_3->p)[it_3];
uint8_t t_8 = (v4 >= 4);
if (!t_8) {
int32_t t_9 = f_size_of_game_rows(v0, v5);
t_8 = (t_9 < 2);
}
uint8_t t_10 = t_8;
if (!t_10) {
int32_t t_11 = f_kind_of_game_rows(v0, v5);
t_10 = (t_11 != 4);
}
if (t_10) {
continue;
}
tn_arr * t_12 = f_list_of_game_rows(v0, v5);
v6 = t_12;
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106127488, t_13, v6->len);
S_game_rows_At t_14 = ((S_game_rows_At *)v6->p)[t_13];
S_view_fields_Rgb t_15 = f__colour_field_sheet(v0, t_14);
v7 = t_15;
v8 = (v4 * 5);
int64_t t_16 = (int64_t)v8;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106127490, t_17, v6->len);
S_game_rows_At t_18 = ((S_game_rows_At *)v6->p)[t_17];
double t_19 = f__f64_field_sheet(v0, t_18, (0.0));
double t_20 = v2.f0;
double t_21 = v2.f1;
double t_22 = v2.f0;
double t_23 = tn_max_f64(((t_19 - t_20) / (t_21 - t_22)), (0.0));
double t_24 = tn_min_f64(t_23, (1.0));
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127490, t_16, l_5);
((float *)d_5)[t_16] = ((float)t_24);
int64_t t_25 = ((int64_t)v8 + (int64_t)1);
float t_26 = v7.f0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127491, t_25, l_5);
((float *)d_5)[t_25] = t_26;
int64_t t_27 = ((int64_t)v8 + (int64_t)2);
float t_28 = v7.f1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127492, t_27, l_5);
((float *)d_5)[t_27] = t_28;
int64_t t_29 = ((int64_t)v8 + (int64_t)3);
float t_30 = v7.f2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127493, t_29, l_5);
((float *)d_5)[t_29] = t_30;
int64_t t_31 = ((int64_t)v8 + (int64_t)4);
float t_32;
int32_t t_33 = v6->len;
uint8_t t_34 = (t_33 > 2);
switch (t_34) {
case INT64_C(1):
{
int64_t t_35 = (int64_t)2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106127494, t_35, v6->len);
S_game_rows_At t_36 = ((S_game_rows_At *)v6->p)[t_35];
double t_37 = f__f64_field_sheet(v0, t_36, (0.7));
t_32 = ((float)t_37);
break;
}
default: {
t_32 = (0.7f);
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127494, t_31, l_5);
((float *)d_5)[t_31] = t_32;
v4 = (v4 + 1);
}
tn_release(m_6); tn_del_round(dr_7);
} else
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { tn_release(m_6); tn_del_round(dr_7);
v5 = ((S_game_rows_At *)t_3->p)[it_3];
uint8_t t_38 = (v4 >= 4);
if (!t_38) {
int32_t t_39 = f_size_of_game_rows(v0, v5);
t_38 = (t_39 < 2);
}
uint8_t t_40 = t_38;
if (!t_40) {
int32_t t_41 = f_kind_of_game_rows(v0, v5);
t_40 = (t_41 != 4);
}
if (t_40) {
continue;
}
tn_arr * t_42 = f_list_of_game_rows(v0, v5);
v6 = t_42;
int64_t t_43 = (int64_t)1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106127488, t_43, v6->len);
S_game_rows_At t_44 = ((S_game_rows_At *)v6->p)[t_43];
S_view_fields_Rgb t_45 = f__colour_field_sheet(v0, t_44);
v7 = t_45;
v8 = (v4 * 5);
int64_t t_46 = (int64_t)v8;
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106127490, t_47, v6->len);
S_game_rows_At t_48 = ((S_game_rows_At *)v6->p)[t_47];
double t_49 = f__f64_field_sheet(v0, t_48, (0.0));
double t_50 = v2.f0;
double t_51 = v2.f1;
double t_52 = v2.f0;
double t_53 = tn_max_f64(((t_49 - t_50) / (t_51 - t_52)), (0.0));
double t_54 = tn_min_f64(t_53, (1.0));
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127490, t_46, l_5);
((float *)d_5)[t_46] = ((float)t_54);
int64_t t_55 = ((int64_t)v8 + (int64_t)1);
float t_56 = v7.f0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127491, t_55, l_5);
((float *)d_5)[t_55] = t_56;
int64_t t_57 = ((int64_t)v8 + (int64_t)2);
float t_58 = v7.f1;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127492, t_57, l_5);
((float *)d_5)[t_57] = t_58;
int64_t t_59 = ((int64_t)v8 + (int64_t)3);
float t_60 = v7.f2;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127493, t_59, l_5);
((float *)d_5)[t_59] = t_60;
int64_t t_61 = ((int64_t)v8 + (int64_t)4);
float t_62;
int32_t t_63 = v6->len;
uint8_t t_64 = (t_63 > 2);
switch (t_64) {
case INT64_C(1):
{
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v6->len, 0)) tn_panic(1, 16106127494, t_65, v6->len);
S_game_rows_At t_66 = ((S_game_rows_At *)v6->p)[t_65];
double t_67 = f__f64_field_sheet(v0, t_66, (0.7));
t_62 = ((float)t_67);
break;
}
default: {
t_62 = (0.7f);
break;
}
}
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_5, 0)) tn_panic(1, 16106127494, t_61, l_5);
((float *)d_5)[t_61] = t_62;
v4 = (v4 + 1);
}
tn_release(m_6); tn_del_round(dr_7);
 tn_del_out(dr_7);
if ((v4 == 0)) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
int32_t t_68 = (4 * 5);
int64_t l_69 = v3->len; void *d_69 = (void *)v3->p;
int32_t t_70 = (v4 * 5);
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_70, t_68, l_69), 1), 1, 1.0)) {
for (v9 = t_70; v9 < t_68; v9++) {
int64_t t_71 = (int64_t)v9;
float t_72;
uint8_t t_73 = ((v9 % 5) == 0);
switch (t_73) {
case INT64_C(1):
{
t_72 = (1.0f);
break;
}
default: {
int32_t t_74; if (__builtin_expect(__builtin_sub_overflow(v9, 5, &t_74), 0)) tn_panic(217, 16106127498, 0, 0);
int64_t t_75 = (int64_t)t_74;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_69, 0)) tn_panic(1, 16106127498, t_75, l_69);
float t_76 = ((float *)d_69)[t_75];
t_72 = t_76;
break;
}
}
((float *)d_69)[t_71] = t_72;
}
} else {
for (v9 = t_70; v9 < t_68; v9++) {
int64_t t_77 = (int64_t)v9;
float t_78;
uint8_t t_79 = ((v9 % 5) == 0);
switch (t_79) {
case INT64_C(1):
{
t_78 = (1.0f);
break;
}
default: {
int32_t t_80; if (__builtin_expect(__builtin_sub_overflow(v9, 5, &t_80), 0)) tn_panic(217, 16106127498, 0, 0);
int64_t t_81 = (int64_t)t_80;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_69, 0)) tn_panic(1, 16106127498, t_81, l_69);
float t_82 = ((float *)d_69)[t_81];
t_78 = t_82;
break;
}
}
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_69, 0)) tn_panic(1, 16106127498, t_77, l_69);
((float *)d_69)[t_77] = t_78;
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline S_view_fields_Rgb f__colour_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1) {
tn_arr * v2;
S_view_fields_Rgb v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_enum * t_2 = f_list_view_fields(v0, v1, 3);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_caa9cd69_72 *)t_3)->f0;
#else
v2 = ((V_9cbc26ad_72 *)t_3)->f0;
#endif
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16106127503, t_4, v2->len);
S_game_rows_At t_5 = ((S_game_rows_At *)v2->p)[t_4];
float t_6 = f__part_field_sheet(v0, t_5);
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16106127503, t_7, v2->len);
S_game_rows_At t_8 = ((S_game_rows_At *)v2->p)[t_7];
float t_9 = f__part_field_sheet(v0, t_8);
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16106127503, t_10, v2->len);
S_game_rows_At t_11 = ((S_game_rows_At *)v2->p)[t_10];
float t_12 = f__part_field_sheet(v0, t_11);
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
S_view_fields_Rgb t_14;
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
tn_str * t_16 = f_word_game_rows(v0, v1, ((tn_str *)&s_15));
E_46a2fb23 t_17 = f_hex_colour(t_16);
E_46a2fb23 t_18 = t_17;
switch (t_18.tag) {
case INT64_C(0):
{
v3 = t_18.v0_0;
t_14 = v3;
break;
}
case INT64_C(1):
{
t_14 = ((S_view_fields_Rgb){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f) });
break;
}
default: __builtin_unreachable();
}
S_view_fields_Rgb t_19 = t_14;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
static inline float f__part_field_sheet(S_game_rows_Doc * v0, S_game_rows_At v1) {
double v2;
double t_1 = f__f64_field_sheet(v0, v1, (0.0));
v2 = t_1;
double t_2;
uint8_t t_3 = (v2 > (1.0));
switch (t_3) {
case INT64_C(1):
{
t_2 = (v2 / (255.0));
break;
}
default: {
t_2 = v2;
break;
}
}
return ((float)t_2);
}
static inline int32_t f__sight_field_sheet(S_field_sheet_MapFieldGrid v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t t_1 = v0.f5;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 16106127520, 0, 0);
int32_t t_3 = v0.f2;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v3, t_3, &t_4), 0)) tn_panic(217, 16106127520, 0, 0);
int32_t t_5 = t_4 < t_2 ? t_4 : t_2;
int32_t t_6 = v0.f4;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(t_5, t_6, &t_7), 0)) tn_panic(217, 16106127520, 0, 0);
int32_t t_8 = v0.f4;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16106127520, 0, 0);
int32_t t_10 = v0.f2;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v2, t_10, &t_11), 0)) tn_panic(217, 16106127520, 0, 0);
int32_t t_12 = t_11 < t_9 ? t_11 : t_9;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_7, t_12, &t_13), 0)) tn_panic(217, 16106127520, 0, 0);
v4 = t_13;
int32_t t_14;
int32_t t_15 = v1->len;
uint8_t t_16 = (v4 < t_15);
switch (t_16) {
case INT64_C(1):
{
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16106127521, t_17, v1->len);
int32_t t_18 = ((tn_u8 *)v1->p)[t_17];
t_14 = t_18;
break;
}
default: {
t_14 = 2;
break;
}
}
return t_14;
}
static void f_picture_field_sheet(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, tn_arr * v7) {
int32_t v8;
int32_t v9;
uint8_t v10;
double v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
double v20;
int32_t v21;
int32_t v22;
int32_t t_1 = v0.f0;
int32_t t_2 = v0.f1;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 16106127526, 0, 0);
v8 = t_3;
int32_t t_4 = v0.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, v6, &t_5), 0)) tn_panic(217, 16106127527, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16106127527, 0, 0);
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 16106127527, 0, 0);
if (__builtin_expect(v6 == -1 && t_6 == INT32_MIN, 0)) tn_panic(3, 16106127527, 0, 0);
v9 = (t_6 / v6);
int32_t t_7 = v4->len;
uint8_t t_8 = (t_7 > 0);
if (t_8) {
int32_t t_9 = v1.f8;
t_8 = (t_9 > 0);
}
v10 = t_8;
double t_10 = v1.f1;
double t_11 = v1.f0;
v11 = (t_10 - t_11);
int32_t t_12 = v7->len;
int32_t t_13 = t_12;
int64_t l_14 = v7->len; void *d_14 = (void *)v7->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_13, l_14), 1), 1, 1.0)) {
for (v12 = 0; v12 < t_13; v12++) {
int64_t t_15 = (int64_t)v12;
((tn_u8 *)d_14)[t_15] = 0;
}
} else {
for (v12 = 0; v12 < t_13; v12++) {
int64_t t_16 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_14, 0)) tn_panic(1, 16106127530, t_16, l_14);
((tn_u8 *)d_14)[t_16] = 0;
}

}

int32_t t_17 = v0.f1;
int32_t t_18 = t_17;
int64_t l_19 = v3->len; void *d_19 = (void *)v3->p;
int64_t l_20 = v7->len; void *d_20 = (void *)v7->p;
int64_t l_21 = v5->len; void *d_21 = (void *)v5->p;
{
for (v13 = 0; v13 < t_18; v13++) {
int32_t t_22 = v0.f0;
int32_t t_23 = t_22;
{
for (v14 = 0; v14 < t_23; v14++) {
int32_t t_24 = v0.f0;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v13, t_24, &t_25), 0)) tn_panic(217, 16106127533, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v14, &t_26), 0)) tn_panic(217, 16106127533, 0, 0);
v15 = t_26;
uint8_t t_27 = v10;
if (t_27) {
int32_t t_28 = f__sight_field_sheet(v0, v4, v14, v13);
int32_t t_29 = v1.f8;
t_27 = (t_28 < t_29);
}
if (t_27) {
continue;
}
int64_t t_30 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_19, 0)) tn_panic(1, 16106127535, t_30, l_19);
int32_t t_31 = ((int32_t *)d_19)[t_30];
v16 = t_31;
v17 = 0;
int32_t t_32 = v0.f3;
int32_t t_33 = t_32;
{
for (v18 = 1; v18 < t_33; v18++) {
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(v18, v8, &t_34), 0)) tn_panic(217, 16106127538, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, v15, &t_35), 0)) tn_panic(217, 16106127538, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_19, 0)) tn_panic(1, 16106127538, t_36, l_19);
int32_t t_37 = ((int32_t *)d_19)[t_36];
v19 = t_37;
if ((v19 > v16)) {
v16 = v19;
v17 = v18;
}
}

}

v20 = (((double)v16) * v2);
double t_38 = v1.f2;
if (((uint8_t)tn_lt_f64(v20, t_38))) {
continue;
}
double t_39 = v1.f0;
double t_40 = tn_max_f64(((v20 - t_39) / v11), ((1.0) / (255.0)));
double t_41 = tn_min_f64(t_40, (1.0));
int32_t t_42 = tn_f2i32(((t_41 * (255.0)) + (0.5)));
v21 = t_42;
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 16106127547, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow((v13 / v6), v9, &t_43), 0)) tn_panic(217, 16106127547, 0, 0);
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 16106127547, 0, 0);
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(t_43, (v14 / v6), &t_44), 0)) tn_panic(217, 16106127547, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(t_44, 4, &t_45), 0)) tn_panic(217, 16106127547, 0, 0);
v22 = t_45;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v22, 3, &t_46), 0)) tn_panic(217, 16106127548, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_20, 0)) tn_panic(1, 16106127548, t_47, l_20);
int32_t t_48 = ((tn_u8 *)d_20)[t_47];
if ((v21 <= t_48)) {
continue;
}
int32_t t_49 = v0.f3;
if ((t_49 > 1)) {
int64_t t_50 = (int64_t)v22;
int32_t t_51; if (__builtin_expect(__builtin_mul_overflow(v17, 3, &t_51), 0)) tn_panic(217, 16106127550, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_21, 0)) tn_panic(1, 16106127550, t_52, l_21);
int32_t t_53 = ((tn_u8 *)d_21)[t_52];
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_20, 0)) tn_panic(1, 16106127550, t_50, l_20);
((tn_u8 *)d_20)[t_50] = t_53;
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v22, 1, &t_54), 0)) tn_panic(217, 16106127551, 0, 0);
int64_t t_55 = (int64_t)t_54;
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(v17, 3, &t_56), 0)) tn_panic(217, 16106127551, 0, 0);
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(t_56, 1, &t_57), 0)) tn_panic(217, 16106127551, 0, 0);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_21, 0)) tn_panic(1, 16106127551, t_58, l_21);
int32_t t_59 = ((tn_u8 *)d_21)[t_58];
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_20, 0)) tn_panic(1, 16106127551, t_55, l_20);
((tn_u8 *)d_20)[t_55] = t_59;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v22, 2, &t_60), 0)) tn_panic(217, 16106127552, 0, 0);
int64_t t_61 = (int64_t)t_60;
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(v17, 3, &t_62), 0)) tn_panic(217, 16106127552, 0, 0);
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(t_62, 2, &t_63), 0)) tn_panic(217, 16106127552, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_21, 0)) tn_panic(1, 16106127552, t_64, l_21);
int32_t t_65 = ((tn_u8 *)d_21)[t_64];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_20, 0)) tn_panic(1, 16106127552, t_61, l_20);
((tn_u8 *)d_20)[t_61] = t_65;
}
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v22, 3, &t_66), 0)) tn_panic(217, 16106127554, 0, 0);
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint8_t)v21 != v21, 0)) tn_panic(17, 16106127554, v21, 1);
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_20, 0)) tn_panic(1, 16106127554, t_67, l_20);
((tn_u8 *)d_20)[t_67] = v21;
}

}

}

}

}
static tn_arr * f_sparks(S_field_sheet_MapFieldGrid v0, S_field_sheet_MapFieldLook v1, double v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
int32_t v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t t_1 = v0.f0;
int32_t t_2 = v0.f1;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 16106127561, 0, 0);
v6 = t_3;
tn_arr * t_4 = tn_del_arr_fill(v6, &(int32_t){ 0 }, 4, 5181, 16106127562);
v7 = t_4;
v8 = 0;
int32_t t_5 = v6;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
int64_t l_7 = v7->len; void *d_7 = (void *)v7->p;
{
for (v9 = 0; v9 < t_5; v9++) {
int64_t t_8 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 16106127565, t_8, l_6);
int32_t t_9 = ((int32_t *)d_6)[t_8];
v10 = t_9;
int32_t t_10 = v0.f3;
int32_t t_11 = t_10;
{
for (v11 = 1; v11 < t_11; v11++) {
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v11, v6, &t_12), 0)) tn_panic(217, 16106127566, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v9, &t_13), 0)) tn_panic(217, 16106127566, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_6, 0)) tn_panic(1, 16106127566, t_14, l_6);
int32_t t_15 = ((int32_t *)d_6)[t_14];
int32_t t_16 = t_15 > v10 ? t_15 : v10;
v10 = t_16;
}

}

double t_17 = v1.f3;
uint8_t t_18 = ((uint8_t)tn_lt_f64((((double)v10) * v2), t_17));
if (!t_18) {
int32_t t_19 = v4->len;
uint8_t t_20 = (t_19 > 0);
if (t_20) {
int32_t t_21 = v0.f0;
if (__builtin_expect(t_21 == 0, 0)) tn_panic(2, 16106127567, 0, 0);
int32_t t_22 = v0.f0;
if (__builtin_expect(t_22 == 0, 0)) tn_panic(2, 16106127567, 0, 0);
int32_t t_23 = f__sight_field_sheet(v0, v4, (v9 % t_21), (v9 / t_22));
t_20 = (t_23 < 2);
}
t_18 = t_20;
}
if (t_18) {
continue;
}
int64_t t_24 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_7, 0)) tn_panic(1, 16106127568, t_24, l_7);
((int32_t *)d_7)[t_24] = v9;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_25), 0)) tn_panic(217, 16106127569, 0, 0);
v8 = t_25;
}

}

int32_t t_26 = v1.f9;
int32_t t_27 = t_26 < v8 ? t_26 : v8;
v12 = t_27;
if ((v12 <= 0)) {
tn_arr * t_28 = tn_del_arr_new(0, 0, 4, 5181, 16106127572);
return t_28;
}
int32_t t_29 = (v8 / v12);
int32_t t_30 = t_29 > 1 ? t_29 : 1;
v13 = t_30;
int64_t a_31 = 0, n_31 = tn_range_len(a_31, v12, 16106127574);
tn_arr *t_31 = tn_arr_new(n_31, 4, 16106127574);
int32_t *o_31 = t_31->p;
struct c_mesh_reduce_930 c_mesh_reduce_930 = { a_31, o_31, v7, v5, v13, v8 };
if (tn_par(w_mesh_reduce_836, &c_mesh_reduce_930, sizeof c_mesh_reduce_930, n_31, 21, 0)) {
} else {
for (int64_t i_31 = 0; i_31 < n_31; i_31++) {
v14 = a_31 + i_31;
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(v14, v13, &t_32), 0)) tn_panic(217, 16106127574, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v5, t_32, &t_33), 0)) tn_panic(217, 16106127574, 0, 0);
if (__builtin_expect(v8 == 0, 0)) tn_panic(2, 16106127574, 0, 0);
if (__builtin_expect(v8 == -1 && t_33 == INT32_MIN, 0)) tn_panic(3, 16106127574, 0, 0);
int64_t t_34 = (int64_t)(t_33 % v8);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v7->len, 0)) tn_panic(1, 16106127574, t_34, v7->len);
int32_t t_35 = ((int32_t *)v7->p)[t_34];
o_31[i_31] = t_35;
}
}
return t_31;
}
static inline int32_t f_step_field_sheet(int32_t v0, int32_t v1) {
int32_t t_1 = v1 > v0 ? v1 : v0;
int32_t t_2 = (t_1 / 256);
int32_t t_3 = t_2 > 1 ? t_2 : 1;
return t_3;
}
static inline int32_t f_points_field_sheet(int32_t v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v0, v1, &t_1), 0)) tn_panic(217, 16106127579, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 16106127579, 0, 0);
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 16106127579, 0, 0);
if (__builtin_expect(v1 == -1 && t_2 == INT32_MIN, 0)) tn_panic(3, 16106127579, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow((t_2 / v1), 1, &t_3), 0)) tn_panic(217, 16106127579, 0, 0);
return t_3;
}
static void f_sheet_field_sheet(int32_t v0, int32_t v1, void * v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
float v8;
int32_t v9;
int32_t v10;
float v11;
float v12;
float v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t t_1 = f_step_field_sheet(v0, v1);
v5 = t_1;
int32_t t_2 = f_points_field_sheet(v0, v5);
v6 = t_2;
int32_t t_3 = f_points_field_sheet(v1, v5);
v7 = t_3;
v8 = (((float)v5) * (0.5f));
int32_t t_4 = v7;
{
for (v9 = 0; v9 < t_4; v9++) {
int32_t t_5 = v6;
{
for (v10 = 0; v10 < t_5; v10++) {
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v10, v5, &t_6), 0)) tn_panic(217, 16106127589, 0, 0);
int32_t t_7 = v0 < t_6 ? v0 : t_6;
v11 = ((float)t_7);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v9, v5, &t_8), 0)) tn_panic(217, 16106127590, 0, 0);
int32_t t_9 = v1 < t_8 ? v1 : t_8;
v12 = ((float)t_9);
v13 = (-1000000000.0f);
{
for (v14 = 0; v14 < 2; v14++) {
{
for (v15 = 0; v15 < 2; v15++) {
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow((v15 - 1), v5, &t_10), 0)) tn_panic(217, 16106127594, 0, 0);
float t_11 = f__middle_field_sheet(((v11 + ((float)t_10)) + v8), v0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow((v14 - 1), v5, &t_12), 0)) tn_panic(217, 16106127594, 0, 0);
float t_13 = f__middle_field_sheet(((v12 + ((float)t_12)) + v8), v1);
float t_14 = ((float (*)(void *, float, float))*(void **)v2)(v2, t_11, t_13);
float t_15 = tn_max_f32(v13, t_14);
v13 = t_15;
}

}

}

}

int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v9, v6, &t_16), 0)) tn_panic(217, 16106127597, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v10, &t_17), 0)) tn_panic(217, 16106127597, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(t_17, 3, &t_18), 0)) tn_panic(217, 16106127597, 0, 0);
v16 = t_18;
int64_t t_19 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 16106127598, t_19, v3->len);
((float *)v3->p)[t_19] = v11;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v16, 1, &t_20), 0)) tn_panic(217, 16106127599, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v3->len, 0)) tn_panic(1, 16106127599, t_21, v3->len);
((float *)v3->p)[t_21] = v13;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v16, 2, &t_22), 0)) tn_panic(217, 16106127600, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 16106127600, t_23, v3->len);
((float *)v3->p)[t_23] = v12;
}

}

}

}

int32_t t_24 = f_squares_view_ground(v4, 0, v6, v7);
v17 = t_24;
}
static inline float f__middle_field_sheet(float v0, int32_t v1) {
float t_1 = tn_max_f32(v0, (0.5f));
float t_2 = tn_min_f32(t_1, (((float)v1) - (0.5f)));
return t_2;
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
static inline int64_t f_whole_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2) {
S_game_data_TextSpot v3;
int64_t v4;
int32_t v5;
int32_t v6;
int32_t t_1 = f_kind_of_game_rows(v0, v1);
if ((t_1 != 2)) {
return v2;
}
tn_arr * t_2 = v0->f2;
int32_t t_3 = v1.f0;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 21323841636, t_4, t_2->len);
S_game_data_TextSpot t_5 = ((S_game_data_TextSpot *)t_2->p)[t_4];
v3 = t_5;
v4 = INT64_C(0);
int32_t t_6 = v3.f1;
int32_t t_7 = v3.f2;
int32_t t_8 = t_7;
tn_arr *r_9 = v0->f0; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_6, t_8, l_9), 1), 1, 1.0)) {
for (v5 = t_6; v5 < t_8; v5++) {
int32_t t_10 = ((tn_u8 *)d_9)[(int64_t)v5];
v6 = t_10;
uint8_t t_11 = (v6 == 45);
if (t_11) {
int32_t t_12 = v3.f1;
t_11 = (v5 == t_12);
}
if (t_11) {
continue;
}
uint8_t t_13 = (v6 < 48);
if (!t_13) {
t_13 = (v6 > 57);
}
uint8_t t_14 = t_13;
if (!t_14) {
int32_t t_15 = v3.f1;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v5, t_15, &t_16), 0)) tn_panic(217, 21323841641, 0, 0);
t_14 = (t_16 > 18);
}
if (t_14) {
double t_17 = f_number_game_rows(v0, v1);
int64_t t_18 = tn_f2i(t_17);
return t_18;
}
v4 = ((v4 * INT64_C(10)) + (((int64_t)v6) - INT64_C(48)));
}
} else {
for (v5 = t_6; v5 < t_8; v5++) {
tn_arr * t_19 = v0->f0;
int64_t t_20 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 21323841639, t_20, t_19->len);
int32_t t_21 = ((tn_u8 *)t_19->p)[t_20];
v6 = t_21;
uint8_t t_22 = (v6 == 45);
if (t_22) {
int32_t t_23 = v3.f1;
t_22 = (v5 == t_23);
}
if (t_22) {
continue;
}
uint8_t t_24 = (v6 < 48);
if (!t_24) {
t_24 = (v6 > 57);
}
uint8_t t_25 = t_24;
if (!t_25) {
int32_t t_26 = v3.f1;
int32_t t_27; if (__builtin_expect(__builtin_sub_overflow(v5, t_26, &t_27), 0)) tn_panic(217, 21323841641, 0, 0);
t_25 = (t_27 > 18);
}
if (t_25) {
double t_28 = f_number_game_rows(v0, v1);
int64_t t_29 = tn_f2i(t_28);
return t_29;
}
v4 = ((v4 * INT64_C(10)) + (((int64_t)v6) - INT64_C(48)));
}

}

int64_t t_30;
tn_arr * t_31 = v0->f0;
int32_t t_32 = v3.f1;
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_31->len, 0)) tn_panic(1, 21323841644, t_33, t_31->len);
int32_t t_34 = ((tn_u8 *)t_31->p)[t_33];
uint8_t t_35 = (t_34 == 45);
switch (t_35) {
case INT64_C(1):
{
t_30 = (- v4);
break;
}
default: {
t_30 = v4;
break;
}
}
return t_30;
}
static inline S_game_rows_At f_item_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 != 4);
if (!t_3) {
int32_t t_4 = f_size_of_game_rows(v0, v1);
t_3 = (v2 >= t_4);
}
if (t_3) {
S_game_rows_At t_5 = ((S_game_rows_At){ .f0 = (-1) });
tn_release(mark); tn_del_out(dr_1); return t_5;
}
tn_arr * t_6 = f_list_of_game_rows(v0, v1);
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 21323841650, t_7, t_6->len);
S_game_rows_At t_8 = ((S_game_rows_At *)t_6->p)[t_7];
S_game_rows_At t_9 = t_8;
tn_release(mark); tn_del_out(dr_1); return t_9;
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
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t_6), 0)) tn_panic(217, 21323841668, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21323841673, t_3, v0->len);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_5, 0)) tn_panic(1, 21323841676, t_6, l_5);
int32_t t_7 = (uint8_t)((char *)d_5)[t_6];
int32_t t_8 = f__digit_view_fields(t_7);
v3 = t_8;
if ((v3 < 0)) {
break;
}
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v1, 16, &t_9), 0)) tn_panic(217, 21323841678, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v3, &t_10), 0)) tn_panic(217, 21323841678, 0, 0);
v1 = t_10;
}

}

S_view_fields_Rgb t_11 = (S_view_fields_Rgb){ .f0 = (((float)((v1 >> (16 & 31)) & 255)) / (255.0f)), .f1 = (((float)((v1 >> (8 & 31)) & 255)) / (255.0f)), .f2 = (((float)(v1 & 255)) / (255.0f)) };
return ((E_46a2fb23){ .tag = 0, .v0_0 = t_11 });
}
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
typedef struct MapFieldLook { double low; double high; double least; double hot; float speed; float height; float every; int32_t moves; int32_t fog; int32_t most; int32_t shows; int32_t adds; int32_t has_cells; } MapFieldLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapFieldLook) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(MapFieldLook) == 8);
FL_STATIC_ASSERT(offsetof(MapFieldLook, low) == 0);
FL_STATIC_ASSERT(offsetof(MapFieldLook, high) == 8);
FL_STATIC_ASSERT(offsetof(MapFieldLook, least) == 16);
FL_STATIC_ASSERT(offsetof(MapFieldLook, hot) == 24);
FL_STATIC_ASSERT(offsetof(MapFieldLook, speed) == 32);
FL_STATIC_ASSERT(offsetof(MapFieldLook, height) == 36);
FL_STATIC_ASSERT(offsetof(MapFieldLook, every) == 40);
FL_STATIC_ASSERT(offsetof(MapFieldLook, moves) == 44);
FL_STATIC_ASSERT(offsetof(MapFieldLook, fog) == 48);
FL_STATIC_ASSERT(offsetof(MapFieldLook, most) == 52);
FL_STATIC_ASSERT(offsetof(MapFieldLook, shows) == 56);
FL_STATIC_ASSERT(offsetof(MapFieldLook, adds) == 60);
FL_STATIC_ASSERT(offsetof(MapFieldLook, has_cells) == 64);
typedef struct MapFieldKind { int32_t low; int32_t high; int32_t usual; bool has_ends; bool is_fixed; bool has_owners; } MapFieldKind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapFieldKind) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(MapFieldKind) == 4);
FL_STATIC_ASSERT(offsetof(MapFieldKind, low) == 0);
FL_STATIC_ASSERT(offsetof(MapFieldKind, high) == 4);
FL_STATIC_ASSERT(offsetof(MapFieldKind, usual) == 8);
FL_STATIC_ASSERT(offsetof(MapFieldKind, has_ends) == 12);
FL_STATIC_ASSERT(offsetof(MapFieldKind, is_fixed) == 13);
FL_STATIC_ASSERT(offsetof(MapFieldKind, has_owners) == 14);
typedef struct MapFieldGrid { int32_t w; int32_t h; int32_t cell; int32_t layers; int32_t map_w; int32_t map_h; } MapFieldGrid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapFieldGrid) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(MapFieldGrid) == 4);
FL_STATIC_ASSERT(offsetof(MapFieldGrid, w) == 0);
FL_STATIC_ASSERT(offsetof(MapFieldGrid, h) == 4);
FL_STATIC_ASSERT(offsetof(MapFieldGrid, cell) == 8);
FL_STATIC_ASSERT(offsetof(MapFieldGrid, layers) == 12);
FL_STATIC_ASSERT(offsetof(MapFieldGrid, map_w) == 16);
FL_STATIC_ASSERT(offsetof(MapFieldGrid, map_h) == 20);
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
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TextSpot
#define FL_TYPE_fl_arr_TextSpot
typedef struct { TextSpot *ptr; int64_t len; } fl_arr_TextSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TextSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__f32
#define FL_TYPE_fl_fn_f32_f32__f32
typedef struct { float (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
MapFieldLook nemi_fdg_view_field_look(fl_arr_u8 texts, fl_arr_TextSpot spots, MapFieldKind kind, fl_arr_f32 stops, fl_fn_str__void tell);
void nemi_fdg_view_field_picture(MapFieldGrid g, MapFieldLook l, double unit, fl_arr_int numbers, fl_arr_u8 sight, fl_arr_u8 owners, int32_t coarse, fl_arr_u8 a7);
fl_arr_int nemi_fdg_view_field_sparks(MapFieldGrid g, MapFieldLook l, double unit, fl_arr_int numbers, fl_arr_u8 sight, int32_t start);
int32_t nemi_fdg_view_field_step(int32_t w, int32_t h);
void nemi_fdg_view_field_sheet(int32_t w, int32_t h, fl_fn_f32_f32__f32 height, fl_arr_f32 a3, fl_arr_u32 corners);
static inline MapFieldLook fl_out_MapFieldLook(S_field_sheet_MapFieldLook v) { MapFieldLook r; memcpy(&r, &v, sizeof r); return r; }
static inline S_field_sheet_MapFieldLook fl_in_MapFieldLook(MapFieldLook v) { S_field_sheet_MapFieldLook r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(MapFieldLook) == sizeof(S_field_sheet_MapFieldLook));
static inline S_field_sheet_MapFieldKind fl_in_MapFieldKind(MapFieldKind v) { S_field_sheet_MapFieldKind r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(MapFieldKind) == sizeof(S_field_sheet_MapFieldKind));
static inline S_field_sheet_MapFieldGrid fl_in_MapFieldGrid(MapFieldGrid v) { S_field_sheet_MapFieldGrid r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(MapFieldGrid) == sizeof(S_field_sheet_MapFieldGrid));
static float fl_tramp_4ff75b80(void *self, float b0, float b1) {
	float r = ((float (*)(void *, float, float))((void **)self)[1])(((void **)self)[2], (float)(b0), (float)(b1));
	return (float)(r);
}
static void fl_tramp_92103f32(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
__attribute__((visibility("default"))) MapFieldLook nemi_fdg_view_field_look(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, MapFieldKind fl_a2, fl_arr_f32 fl_a3, fl_fn_str__void fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_field_sheet_MapFieldKind q2 = fl_in_MapFieldKind(fl_a2);
		void * q4 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a4).fn, (fl_a4).ctx);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		S_field_sheet_MapFieldLook x = f_view_field_look(q0, q1, q2, q3, q4);
		tn_lib_ok();
		MapFieldLook r = fl_out_MapFieldLook(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	MapFieldLook r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_view_field_picture(MapFieldGrid fl_a0, MapFieldLook fl_a1, double fl_a2, fl_arr_int fl_a3, fl_arr_u8 fl_a4, fl_arr_u8 fl_a5, int32_t fl_a6, fl_arr_u8 fl_a7) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a3.ptr, fl_a3.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len) && tn_lib_whole(fl_a5.ptr, fl_a5.len) && tn_lib_whole(fl_a7.ptr, fl_a7.len))) {
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_arr s5 = { (tn_len)fl_a5.len, (tn_len)fl_a5.len, (void *)fl_a5.ptr };
		tn_arr s7 = { (tn_len)fl_a7.len, (tn_len)fl_a7.len, (void *)fl_a7.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_view_field_picture(fl_in_MapFieldGrid(fl_a0), fl_in_MapFieldLook(fl_a1), (double)(fl_a2), &s3, &s4, &s5, (int32_t)(fl_a6), &s7);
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
		S_field_sheet_MapFieldGrid q0 = fl_in_MapFieldGrid(fl_a0);
		S_field_sheet_MapFieldLook q1 = fl_in_MapFieldLook(fl_a1);
		double q2 = (double)(fl_a2);
		int32_t q6 = (int32_t)(fl_a6);
		int room = tn_lib_room(4);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		f_view_field_picture(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_view_field_sparks(MapFieldGrid fl_a0, MapFieldLook fl_a1, double fl_a2, fl_arr_int fl_a3, fl_arr_u8 fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_field_sheet_MapFieldGrid q0 = fl_in_MapFieldGrid(fl_a0);
		S_field_sheet_MapFieldLook q1 = fl_in_MapFieldLook(fl_a1);
		double q2 = (double)(fl_a2);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * x = f_view_field_sparks(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_view_field_step(int32_t fl_a0, int32_t fl_a1) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_view_field_step((int32_t)(fl_a0), (int32_t)(fl_a1));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) void nemi_fdg_view_field_sheet(int32_t fl_a0, int32_t fl_a1, fl_fn_f32_f32__f32 fl_a2, fl_arr_f32 fl_a3, fl_arr_u32 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a2).fn, (fl_a2).ctx);
		int room = tn_lib_room(2);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint32_t));
		f_view_field_sheet_of(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
