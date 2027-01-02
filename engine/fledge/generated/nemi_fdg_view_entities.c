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
typedef struct S_real_Float S_real_Float;
typedef struct S_vectors_Vec S_vectors_Vec;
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
typedef struct S_fx_entities_Binding S_fx_entities_Binding;
typedef struct S_fx_entities__Rule S_fx_entities__Rule;
typedef struct S_fx_entities_Meaning S_fx_entities_Meaning;
typedef struct S_fx_entities__Playing S_fx_entities__Playing;
typedef struct S_fx_entities__Thing S_fx_entities__Thing;
typedef struct S_fx_entities_Effects S_fx_entities_Effects;
typedef struct S_fx_entities__Reader S_fx_entities__Reader;
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
typedef struct S_asset_fields_Fields S_asset_fields_Fields;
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
struct S_vectors_Vec { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vectors_Vec) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vectors_Vec) == 12, "layout");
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
struct S_fx_entities__Playing { int64_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_entities__Playing) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Playing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Playing, f1) == 8, "layout");
_Static_assert(sizeof(struct S_fx_entities__Playing) == 16, "layout");
#endif
struct S_number_prefix_Parsed { double f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_number_prefix_Parsed) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f0) == 8, "layout");
_Static_assert(sizeof(struct S_number_prefix_Parsed) == 16, "layout");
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
#endif
struct S_fx_entities_Binding { int32_t f0; S_vectors_Vec f1; float f2; float f3; float f4; int32_t f5; int32_t f6; int32_t f8; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_entities_Binding) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Binding, f7) == 40, "layout");
#endif
struct S_fx_entities__Rule { tn_arr * f0; tn_map * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_entities__Rule) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Rule, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Rule, f1) == 8, "layout");
#endif
struct S_fx_entities_Meaning { tn_arr * f0; tn_map * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_entities_Meaning) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Meaning, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Meaning, f1) == 8, "layout");
struct S_fx_entities__Thing { int64_t f0; int64_t f1; tn_arr * f8; int32_t f2; S_vectors_Vec f4; S_vectors_Vec f5; float f6; float f7; uint8_t f3; };
_Static_assert((sizeof(struct S_fx_entities__Thing) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f8) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f6) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Thing, f3) == 60, "layout");
#else
struct S_fx_entities__Thing { int64_t f0; int64_t f1; int32_t f2; S_vectors_Vec f4; S_vectors_Vec f5; float f6; float f7; tn_arr * f8; uint8_t f3; };
#endif
struct S_fx_entities_Effects { void * f0; tn_arr * f1; tn_arr * f2; tn_map * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_map * f7; tn_arr * f8; tn_map * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_map * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_entities_Effects) + 7) / 8 == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities_Effects, f16) == 128, "layout");
#endif
struct S_fx_entities__Reader { S_fx_entities_Effects * f0; S_game_rows_Doc * f1; S_asset_fields_Fields * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_entities__Reader) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Reader, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_entities__Reader, f2) == 16, "layout");
#endif
struct S_asset_fields_Fields { S_game_rows_Doc * f0; tn_arr * f1; tn_arr * f2; int32_t f3; int32_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_asset_fields_Fields) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_asset_fields_Fields, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_asset_fields_Fields, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_asset_fields_Fields, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_asset_fields_Fields, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_asset_fields_Fields, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_asset_fields_Fields, f5) == 32, "layout");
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
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_afaa0ee1;
_Static_assert((sizeof(V_afaa0ee1) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_afaa0ee1, f0) == 8, "layout");
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_afaa0ee1_2;
_Static_assert((sizeof(V_afaa0ee1_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_afaa0ee1_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_96;
_Static_assert((sizeof(V_93a359bc_96) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_96, f0) == 8, "layout");
#else
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4;
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4_2;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_96;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_encoding_f32_bits fdg_encoding_f32_bits
static void * f_fx_entities_of(void * v0);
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
static inline int32_t f_most_rows(int32_t v0);
static tn_str * f_scan_game_data(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint64_t f_f32_bits_encoding(double v0);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline float f_number_gpu(int64_t v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static void * f_pointer_gpu(int64_t v0);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline S_vectors_Vec f___vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f___vectors_n(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f___vectors_n_2(S_vectors_Vec v0, float v1);
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2);
static inline S_vectors_Vec f_up_vectors(float v0);
static inline float f_dot_vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f_unit_vectors(S_vectors_Vec v0);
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
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static void f__bring_fx_entities(void * v0, void * v1, int64_t v2);
static void * f__float_at_fx_entities(tn_arr * v0, int64_t v1);
static void * f__long_at_fx_entities(tn_arr * v0, int64_t v1);
static void * f__byte_at_fx_entities(tn_arr * v0, int64_t v1);
static S_fx_entities_Effects * f_effects_fx_entities(void * v0);
static S_fx_entities__Reader * f__reader_fx_entities(S_fx_entities_Effects * v0, S_game_rows_Doc * v1);
static inline int32_t f__name_fx_entities(S_fx_entities_Effects * v0, tn_str * v1);
static inline uint8_t f__is_number_fx_entities(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline float f__number_fx_entities(S_asset_fields_Fields * v0, tn_str * v1, float v2);
static inline uint8_t f__is_finite_fx_entities(float v0);
static inline uint8_t f__are_finite_fx_entities(S_vectors_Vec v0);
static S_fx_entities_Binding * f__binding_fx_entities(int32_t v0);
static tn_str * f__read_binding(S_fx_entities__Reader * v0, S_game_rows_At v1, tn_str * v2);
static S_fx_entities__Rule * f__rule_of(S_fx_entities_Effects * v0, tn_str * v1);
static tn_str * f__read_rule(S_fx_entities__Reader * v0, tn_str * v1, S_game_rows_At v2);
static tn_str * f_read_fx_entities(S_fx_entities_Effects * v0, S_game_rows_Doc * v1);
static tn_str * f__each_fx_entities(S_fx_entities__Reader * v0, S_game_rows_At v1, void * v2);
static tn_str * f_read_list(S_fx_entities_Effects * v0, S_game_rows_Doc * v1, tn_str * v2, tn_str * v3);
static tn_str * f__read_inside(S_fx_entities__Reader * v0, tn_str * v1, S_game_rows_At v2);
static inline int32_t f_meaning_of(S_fx_entities_Effects * v0, tn_str * v1);
static void f__tell_fx_entities(S_fx_entities_Effects * v0, int32_t v1, int64_t v2, tn_str * v3);
static void f__tell_binding(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1, int64_t v2);
static void f__tell_bindings(S_fx_entities_Effects * v0, int32_t v1);
static tn_arr * f_effect_names(S_fx_entities_Effects * v0);
static inline float f__length_fx_entities(S_vectors_Vec v0);
static void f__put_fx_entities(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1, S_vectors_Vec v2, S_vectors_Vec v3);
static void f__set_pose(S_fx_entities_Effects * v0, S_vectors_Vec v1, S_vectors_Vec v2, float v3);
static inline int64_t f__ask_fx_entities(S_fx_entities_Effects * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int32_t f__kind_fx_entities(S_fx_entities_Effects * v0, int32_t v1);
static inline int64_t f__bits_fx_entities(float v0);
static inline int32_t f__way_fx_entities(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1);
static inline S_fx_entities__Playing f__nothing_fx_entities(void);
static inline S_fx_entities__Playing f__start_fx_entities(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1, S_vectors_Vec v2, S_vectors_Vec v3, uint8_t v4);
static void f__stop_fx_entities(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, int32_t v2, uint8_t v3);
static void f__stop_all(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, uint8_t v2);
static void f__play_fx_entities(S_fx_entities_Effects * v0, int32_t v1, tn_str * v2, S_vectors_Vec v3, S_vectors_Vec v4);
static void f__die(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, S_vectors_Vec v2, S_vectors_Vec v3);
static inline uint8_t f__wants_fx_entities(S_fx_entities__Thing * v0, S_fx_entities_Binding * v1);
static void f__follow_fx_entities(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, S_fx_entities_Binding * v2, int32_t v3);
static S_fx_entities__Thing * f__new_thing(S_fx_entities_Effects * v0, int64_t v1);
static inline uint8_t f__is_on_fx_entities(S_fx_entities_Effects * v0);
static void f_show_fx_entities(S_fx_entities_Effects * v0, int64_t v1, int32_t v2, S_vectors_Vec v3, S_vectors_Vec v4, float v5, uint8_t v6);
static void f_end_fx_entities(S_fx_entities_Effects * v0);
static void f_reset_fx_entities(S_fx_entities_Effects * v0, uint8_t v1);
static tn_str * f__text_fx_entities(void * v0, int32_t v1);
static tn_arr * f__pose_at_fx_entities(void * v0);
static void f__read_text(S_fx_entities_Effects * v0, int32_t v1, void * v2, tn_str * v3);
static void f__cue_fx_entities(S_fx_entities_Effects * v0, int32_t v1, tn_str * v2, S_vectors_Vec v3, S_vectors_Vec v4);
static void f__cue_of(S_fx_entities_Effects * v0, int64_t v1, tn_str * v2, void * v3);
static void f__configure(S_fx_entities_Effects * v0, uint8_t v1, uint8_t v2, void * v3);
static void f__begin_fx_entities(S_fx_entities_Effects * v0, float v1);
static inline int64_t f_operate_fx_entities(S_fx_entities_Effects * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5, int32_t v6);
static void f__cue_at(S_fx_entities_Effects * v0, int32_t v1, tn_str * v2, void * v3);
static void f__show_at(S_fx_entities_Effects * v0, int64_t v1, int64_t v2, void * v3);
static inline int64_t f__give_pose(S_fx_entities_Effects * v0, int64_t v1, void * v2);
static inline uint64_t f_f32_bits_core(double v0);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static S_asset_fields_Fields * f_fields_asset_fields(S_game_rows_Doc * v0);
static inline uint8_t f_enter(S_asset_fields_Fields * v0, S_game_rows_At v1, tn_arr * v2);
static tn_str * f_strange_asset_fields(S_asset_fields_Fields * v0);
static inline S_game_rows_At f_find_in_asset_fields(S_asset_fields_Fields * v0, tn_str * v1);
static tn_str * f_text_asset_fields(S_asset_fields_Fields * v0, tn_str * v1, tn_str * v2);
static inline int32_t f_choice_asset_fields(S_asset_fields_Fields * v0, tn_str * v1, tn_arr * v2, int32_t v3);
static inline int64_t f_fx_entities_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5, int32_t v6);
static tn_str * f_read_lambda_fx_entities(void * v0, tn_str * v1, S_game_rows_At v2);
static tn_str * f_read_list_lambda(void * v0, tn_str * v1, S_game_rows_At v2);
static void * f_fx_entities_of(void * v0) {
S_fx_entities_Effects * v1;
uint8_t v2;
int64_t v3;
int64_t v4;
void * v5;
void * v6;
int32_t v7;
S_fx_entities_Effects * t_1 = f_effects_fx_entities(v0);
v1 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_fx_entities_of_lambda;
*(S_fx_entities_Effects * *)((char *)t_2 + 8) = v1;
return t_2;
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_7, l_8) && tn_counts_in(v2, INT64_C(1), 0, t_7), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_7; v4++) {
int32_t t_9 = ((tn_u8 *)d_8)[(int64_t)v4];
if ((t_9 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 9395241092, 0, 0);
v3 = t_10;
}
}
} else {
for (v4 = 0; v4 < t_7; v4++) {
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 9395241088, t_12, t_11->len);
int32_t t_13 = ((tn_u8 *)t_11->p)[t_12];
if ((t_13 == 10)) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_14), 0)) tn_panic(217, 9395241089, 0, 0);
v2 = t_14;
v3 = 1;
} else {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_15), 0)) tn_panic(217, 9395241092, 0, 0);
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 9395241100, t_7, t_5->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241107, t_5, l_3);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241110, t_13, l_3);
int32_t t_14 = ((tn_u8 *)d_3)[t_13];
t_12 = (t_14 == 47);
}
if (t_12) {
for (;;) {
int32_t t_15 = v1->len;
uint8_t t_16 = (v2 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241111, t_17, l_3);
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
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v0, 48, &t_2), 0)) tn_panic(217, 9395241124, 0, 0);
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
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t_7), 0)) tn_panic(217, 9395241126, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241130, t_3, t_1->len);
((S_game_data_TextSpot *)t_1->p)[t_3] = ((S_game_data_TextSpot){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4 });
int32_t t_4 = v0->f5;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 9395241131, 0, 0);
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
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 9395241137, 0, 0);
v3 = t_3;
v4 = v3;
for (;;) {
int32_t t_4 = v2->len;
uint8_t t_5 = (v4 < t_4);
if (t_5) {
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 9395241139, t_6, v2->len);
int32_t t_7 = ((tn_u8 *)v2->p)[t_6];
t_5 = (t_7 != 34);
}
uint8_t t_8 = t_5;
if (t_8) {
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 9395241139, t_9, v2->len);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 9395241140, t_13, v2->len);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v2, t_4, l_6) && tn_counts_in(v7, INT64_C(1), v2, t_4), 1), 1, 1.0)) {
for (v8 = v2; v8 < t_4; v8++) {
int64_t t_7 = (int64_t)v7;
int32_t t_8 = ((tn_u8 *)d_6)[(int64_t)v8];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 9395241156, t_7, l_5);
((tn_u8 *)d_5)[t_7] = t_8;
v7 = (v7 + 1);
}
} else {
for (v8 = v2; v8 < t_4; v8++) {
int64_t t_9 = (int64_t)v7;
int64_t t_10 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 9395241156, t_10, l_6);
int32_t t_11 = ((tn_u8 *)d_6)[t_10];
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 9395241156, t_9, l_5);
((tn_u8 *)d_5)[t_9] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_12), 0)) tn_panic(217, 9395241157, 0, 0);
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
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241161, t_18, l_13);
int32_t t_19 = ((tn_u8 *)d_13)[t_18];
v10 = t_19;
if ((v10 == 34)) {
break;
}
v9 = (v9 + 1);
if ((v10 != 92)) {
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241165, t_20, l_14);
((tn_u8 *)d_14)[t_20] = v10;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_21), 0)) tn_panic(217, 9395241166, 0, 0);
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
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241171, t_27, l_13);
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
if (__builtin_expect((uint8_t)t_30 != t_30, 0)) tn_panic(17, 9395241174, t_30, 1);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241174, t_29, l_14);
((tn_u8 *)d_14)[t_29] = t_30;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_40), 0)) tn_panic(217, 9395241175, 0, 0);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_44, 0, 4) && tn_fits(t_44, 0, 4, l_13), 1), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) { tn_release(m_41); tn_del_round(dr_42);
int32_t t_45;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_46), 0)) tn_panic(217, 9395241181, 0, 0);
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
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t_55), 0)) tn_panic(217, 9395241183, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v14, &t_56), 0)) tn_panic(217, 9395241183, 0, 0);
v12 = t_56;
}
} else {
for (v13 = 0; v13 < 4; v13++) { tn_release(m_41); tn_del_round(dr_42);
int32_t t_57;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_58), 0)) tn_panic(217, 9395241181, 0, 0);
int32_t t_59 = v4->len;
uint8_t t_60 = (t_58 <= t_59);
switch (t_60) {
case INT64_C(1):
{
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v9, v13, &t_61), 0)) tn_panic(217, 9395241181, 0, 0);
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241181, t_62, l_13);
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
int32_t t_69; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t_69), 0)) tn_panic(217, 9395241183, 0, 0);
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(t_69, v14, &t_70), 0)) tn_panic(217, 9395241183, 0, 0);
v12 = t_70;
}
tn_release(m_41); tn_del_round(dr_42);
}
tn_side_exit(&sv1); tn_del_out(dr_42);
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_71), 0)) tn_panic(217, 9395241185, 0, 0);
v9 = t_71;
if ((v12 >= 2048)) {
int64_t t_72 = (int64_t)v7;
int32_t t_73 = (224 | (v12 >> (12 & 31)));
if (__builtin_expect((uint8_t)t_73 != t_73, 0)) tn_panic(17, 9395241187, t_73, 1);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241187, t_72, l_14);
((tn_u8 *)d_14)[t_72] = t_73;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_74), 0)) tn_panic(217, 9395241188, 0, 0);
int64_t t_75 = (int64_t)t_74;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241188, t_75, l_14);
((tn_u8 *)d_14)[t_75] = (128 | ((v12 >> (6 & 31)) & 63));
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_76), 0)) tn_panic(217, 9395241189, 0, 0);
v7 = t_76;
} else {
if ((v12 >= 128)) {
int64_t t_77 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241191, t_77, l_14);
((tn_u8 *)d_14)[t_77] = (192 | (v12 >> (6 & 31)));
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_78), 0)) tn_panic(217, 9395241192, 0, 0);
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
if (__builtin_expect((uint8_t)t_80 != t_80, 0)) tn_panic(17, 9395241194, t_80, 1);
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_14, 0)) tn_panic(1, 9395241194, t_79, l_14);
((tn_u8 *)d_14)[t_79] = t_80;
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_82), 0)) tn_panic(217, 9395241195, 0, 0);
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
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 9395241206, 0, 0);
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
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v2, &t_11), 0)) tn_panic(217, 9395241208, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241208, t_12, t_9->len);
int32_t t_13 = ((tn_u8 *)t_9->p)[t_12];
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_8, 0)) tn_panic(1, 9395241208, t_14, l_8);
int32_t t_15 = (uint8_t)((char *)d_8)[t_14];
if ((t_13 != t_15)) {
return 0;
}
}

}

int32_t t_16 = v0->f1;
int32_t t_17 = v1->len;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_16, t_17, &t_18), 0)) tn_panic(217, 9395241210, 0, 0);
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 9395241217, t_8, t_6->len);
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
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_19), 0)) tn_panic(217, 9395241223, 0, 0);
v4 = t_19;
int64_t l_20 = v3->len; void *d_20 = (void *)v3->p;
for (;;) {
int32_t t_21 = v3->len;
if (!(v4 < t_21)) break;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_20, 0)) tn_panic(1, 9395241225, t_22, l_20);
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
tn_str * t_42 = tn_chr(v1, 9395241236);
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
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 9395241249, 0, 0);
v0->f2 = t_13;
int32_t t_14 = v0->f1;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 9395241250, 0, 0);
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
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 9395241258, 0, 0);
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
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_37), 0)) tn_panic(217, 9395241261, 0, 0);
v3 = t_37;
f__skip_game_data(v0);
uint8_t t_38 = f__at_game_data(v0, 44);
if (t_38) {
int32_t t_39 = v0->f1;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, 1, &t_40), 0)) tn_panic(217, 9395241264, 0, 0);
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
tn_str * t_50 = tn_chr(v5, 9395241269);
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
int32_t t_57; if (__builtin_expect(__builtin_sub_overflow(t_56, 1, &t_57), 0)) tn_panic(217, 9395241272, 0, 0);
v0->f2 = t_57;
int32_t t_58 = v0->f1;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 9395241273, 0, 0);
v0->f1 = t_59;
tn_arr * t_60 = v0->f4;
int64_t t_61 = (int64_t)v2;
int32_t t_62 = v0->f5;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 9395241274, t_61, t_60->len);
((S_game_data_TextSpot *)t_60->p)[t_61] = ((S_game_data_TextSpot){ .f0 = v1, .f1 = v4, .f2 = t_62, .f3 = v3 });
return 1;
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
static inline uint64_t f_f32_bits_encoding(double v0) {
uint64_t t_1 = f_f32_bits_core(v0);
return t_1;
}
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static inline void * f_pointer_gpu(int64_t v0) { return x_nemi_gpu_pointer(v0); }
static inline int64_t f_yes_gpu(uint8_t v0) {
int64_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(1);
break;
}
default: {
t_1 = INT64_C(0);
break;
}
}
return t_1;
}
static inline S_vectors_Vec f___vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vectors_Vec){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static inline S_vectors_Vec f___vectors_n(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vectors_Vec){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6) });
}
static inline S_vectors_Vec f___vectors_n_2(S_vectors_Vec v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vectors_Vec){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2) {
return ((S_vectors_Vec){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vectors_Vec f_up_vectors(float v0) {
S_vectors_Vec t_1 = f_vec_vectors((0.0f), v0, (0.0f));
return t_1;
}
static inline float f_dot_vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return (((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6));
}
static inline S_vectors_Vec f_unit_vectors(S_vectors_Vec v0) {
float v1;
float t_1 = f_dot_vectors(v0, v0);
float t_2 = sqrtf(t_1);
v1 = t_2;
S_vectors_Vec t_3;
uint8_t t_4 = (v1 > (1e-8f));
switch (t_4) {
case INT64_C(1):
{
S_vectors_Vec t_5 = f___vectors_n_2(v0, ((1.0f) / v1));
t_3 = t_5;
break;
}
default: {
S_vectors_Vec t_6 = f_up_vectors((1.0f));
t_3 = t_6;
break;
}
}
return t_3;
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
tn_arr * t_2 = tn_del_arr_fill(t_1, &(uint8_t){ 0 }, 1, 5174, 81570824211);
int32_t t_3 = v0->len;
int32_t t_4 = f_most_rows(t_3);
tn_arr * t_5 = tn_arr_fill(t_4, (S_game_data_TextSpot[]){ ((S_game_data_TextSpot){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 }) }, sizeof(S_game_data_TextSpot), 81570824211);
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
static inline void f__bring_fx_entities(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__float_at_fx_entities(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_fx_entities(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__byte_at_fx_entities(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline S_fx_entities_Effects * f_effects_fx_entities(void * v0) {
S_fx_entities_Effects * v1;
tn_arr * t_1 = tn_del_arr_fill(17, &(int64_t){ INT64_C(0) }, 8, 5183, 16810770563);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 16810770563);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 16810770563);
#endif
tn_map * t_3 = tn_map_new(0);
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 5179, 16810770563);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 16810770563);
tn_arr * t_6 = tn_arr_new(0, 8, 16810770563);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 16810770563);
tn_arr * t_6 = tn_arr_new(0, 4, 16810770563);
#endif
tn_map * t_7 = tn_map_new(0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 16810770563);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 16810770563);
#endif
tn_map * t_9 = tn_map_new(0);
tn_arr * t_10 = tn_del_arr_new(0, 0, 8, 5183, 16810770563);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 16810770563);
tn_arr * t_12 = tn_arr_new(0, 8, 16810770564);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 16810770563);
tn_arr * t_12 = tn_arr_new(0, 4, 16810770564);
#endif
tn_map * t_13 = tn_map_new(0);
tn_arr * t_14 = tn_del_arr_fill(7, &(float){ (0.0f) }, 4, 5182, 16810770564);
tn_arr * t_15 = tn_del_arr_fill(7, &(float){ (0.0f) }, 4, 5182, 16810770564);
tn_arr * t_16 = tn_del_arr_new(0, 1, 4, 5182, 16810770564);
((float *)t_16->p)[0] = (0.0f);
S_fx_entities_Effects * t_17 = tn_alloc(sizeof(S_fx_entities_Effects));
t_17->f0 = v0;
t_17->f1 = t_1;
t_17->f2 = t_2;
t_17->f3 = t_3;
t_17->f4 = t_4;
t_17->f5 = t_5;
t_17->f6 = t_6;
t_17->f7 = t_7;
t_17->f8 = t_8;
t_17->f9 = t_9;
t_17->f10 = t_10;
t_17->f11 = t_11;
t_17->f12 = t_12;
t_17->f13 = t_13;
t_17->f14 = t_14;
t_17->f15 = t_15;
t_17->f16 = t_16;
v1 = t_17;
tn_arr * t_18 = v1->f1;
int64_t t_19 = (int64_t)14;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16810770566, t_19, t_18->len);
((int64_t *)t_18->p)[t_19] = INT64_C(6845471433603153920);
return v1;
}
static S_fx_entities__Reader * f__reader_fx_entities(S_fx_entities_Effects * v0, S_game_rows_Doc * v1) {
S_asset_fields_Fields * t_1 = f_fields_asset_fields(v1);
S_fx_entities__Reader * t_2 = tn_alloc(sizeof(S_fx_entities__Reader));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = t_1;
return t_2;
}
static inline int32_t f__name_fx_entities(S_fx_entities_Effects * v0, tn_str * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_map * t_1 = v0->f3;
int32_t *p_2 = tn_map_find(t_1, (int64_t)v1, 1);
int32_t t_3 = p_2 ? *p_2 : (-1);
v2 = t_3;
if ((v2 >= 0)) {
return v2;
}
tn_arr * t_4 = v0->f2;
tn_str * t_5 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 8, ks);
#else
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
#endif
((tn_str * *)t_4->p)[t_4->len++] = t_5;
tn_arr * t_6 = v0->f4;
tn_del_alive(t_6, 0, 16810770584);
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
((int32_t *)t_6->p)[t_6->len++] = 0;
tn_map * t_7 = v0->f3;
tn_arr * t_8 = v0->f2;
int32_t t_9 = t_8->len;
*(int32_t *)tn_map_put_in(t_7, (int64_t)v1, 1, ks) = (t_9 - 1);
tn_arr * t_10 = v0->f2;
int32_t t_11 = t_10->len;
return (t_11 - 1);
}
static inline uint8_t f__is_number_fx_entities(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1 = f_kind_of_game_rows(v0, v1);
return (t_1 == 2);
}
static inline float f__number_fx_entities(S_asset_fields_Fields * v0, tn_str * v1, float v2) {
S_game_rows_At v3;
S_game_rows_At t_1 = f_find_in_asset_fields(v0, v1);
v3 = t_1;
float t_2;
S_game_rows_Doc * t_3 = v0->f0;
uint8_t t_4 = f__is_number_fx_entities(t_3, v3);
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
S_game_rows_Doc * t_6 = v0->f0;
double t_7 = f_number_game_rows(t_6, v3);
t_2 = ((float)t_7);
break;
}
default: {
t_2 = v2;
break;
}
}
return t_2;
}
static inline uint8_t f__is_finite_fx_entities(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f__are_finite_fx_entities(S_vectors_Vec v0) {
float t_1 = v0.f0;
uint8_t t_2 = f__is_finite_fx_entities(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f__is_finite_fx_entities(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f__is_finite_fx_entities(t_7);
t_6 = t_8;
}
return t_6;
}
static S_fx_entities_Binding * f__binding_fx_entities(int32_t v0) {
S_vectors_Vec t_1 = f_vec_vectors((0.0f), (0.0f), (0.0f));
S_fx_entities_Binding * t_2 = tn_alloc(sizeof(S_fx_entities_Binding));
t_2->f0 = v0;
t_2->f1 = t_1;
t_2->f2 = (1.0f);
t_2->f3 = (0.5f);
t_2->f4 = (3.0f);
t_2->f5 = 0;
t_2->f6 = 0;
t_2->f7 = 0;
t_2->f8 = (-1);
return t_2;
}
static tn_str * f__read_binding(S_fx_entities__Reader * v0, S_game_rows_At v1, tn_str * v2) {
S_game_rows_Doc * v3;
S_asset_fields_Fields * v4;
int32_t v5;
tn_str * v6;
S_fx_entities_Binding * v7;
S_game_rows_At v8;
tn_arr * v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f1;
v3 = t_1;
S_asset_fields_Fields * t_2 = v0->f2;
v4 = t_2;
int32_t t_3 = f_kind_of_game_rows(v3, v1);
v5 = t_3;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
v6 = ((tn_str *)&s_4);
S_fx_entities_Binding * t_5 = f__binding_fx_entities(0);
static const int32_t D_6[] = { 0, 3, 44, 0, -1 };
S_fx_entities_Binding * t_7 = tn_keep_made(t_5, ks, D_6);
v7 = t_7;
if ((v5 == 3)) {
int32_t t_8 = v1.f0;
tn_str * t_9 = f_text_of_game_rows(v3, t_8);
v6 = t_9;
} else {
if ((v5 == 5)) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 101,102,102,101,99,116,0 } };
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 111,102,102,115,101,116,0 } };
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 115,99,97,108,101,0 } };
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 119,104,101,110,0 } };
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 98,101,108,111,119,0 } };
static const struct { int32_t len; char d[10]; } s_15 = { 9, { 100,105,114,101,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 107,105,108,108,0 } };
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 115,101,99,111,110,100,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_18 = tn_arr_new(8, 8, 16810770612);
#else
tn_arr * t_18 = tn_arr_new(8, 4, 16810770612);
#endif
((tn_str * *)t_18->p)[0] = ((tn_str *)&s_10);
((tn_str * *)t_18->p)[1] = ((tn_str *)&s_11);
((tn_str * *)t_18->p)[2] = ((tn_str *)&s_12);
((tn_str * *)t_18->p)[3] = ((tn_str *)&s_13);
((tn_str * *)t_18->p)[4] = ((tn_str *)&s_14);
((tn_str * *)t_18->p)[5] = ((tn_str *)&s_15);
((tn_str * *)t_18->p)[6] = ((tn_str *)&s_16);
((tn_str * *)t_18->p)[7] = ((tn_str *)&s_17);
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f_enter(v4, v1, t_18);
if ((!t_19)) {
static const struct { int32_t len; char d[17]; } s_20 = { 16, { 58,32,117,110,107,110,111,119,110,32,102,105,101,108,100,32,0 } };
tn_str * t_21 = f_strange_asset_fields(v4);
tn_str * t_22 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_20), t_21 }, 3);
return t_22;
}
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 101,102,102,101,99,116,0 } };
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
tn_str * t_25 = f_text_asset_fields(v4, ((tn_str *)&s_23), ((tn_str *)&s_24));
v6 = t_25;
static const struct { int32_t len; char d[7]; } s_26 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_27 = f_find_in_asset_fields(v4, ((tn_str *)&s_26));
v8 = t_27;
int32_t t_28 = f_kind_of_game_rows(v3, v8);
if ((t_28 != 0)) {
tn_arr * t_29 = f_list_of_game_rows(v3, v8);
v9 = t_29;
int32_t t_30 = v9->len;
uint8_t t_31 = (t_30 != 3);
if (!t_31) {
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770617, t_32, v9->len);
S_game_rows_At t_33 = ((S_game_rows_At *)v9->p)[t_32];
uint8_t t_34 = f__is_number_fx_entities(v3, t_33);
t_31 = (!t_34);
}
uint8_t t_35 = t_31;
if (!t_35) {
int64_t t_36 = (int64_t)1;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770617, t_36, v9->len);
S_game_rows_At t_37 = ((S_game_rows_At *)v9->p)[t_36];
uint8_t t_38 = f__is_number_fx_entities(v3, t_37);
t_35 = (!t_38);
}
uint8_t t_39 = t_35;
if (!t_39) {
int64_t t_40 = (int64_t)2;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770617, t_40, v9->len);
S_game_rows_At t_41 = ((S_game_rows_At *)v9->p)[t_40];
uint8_t t_42 = f__is_number_fx_entities(v3, t_41);
t_39 = (!t_42);
}
if (t_39) {
static const struct { int32_t len; char d[25]; } s_43 = { 24, { 58,32,111,102,102,115,101,116,32,109,117,115,116,32,98,101,32,91,120,44,121,44,122,93,0 } };
tn_str * t_44 = tn_concat(v2, ((tn_str *)&s_43));
return t_44;
}
int64_t t_45 = (int64_t)0;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770618, t_45, v9->len);
S_game_rows_At t_46 = ((S_game_rows_At *)v9->p)[t_45];
double t_47 = f_number_game_rows(v3, t_46);
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770618, t_48, v9->len);
S_game_rows_At t_49 = ((S_game_rows_At *)v9->p)[t_48];
double t_50 = f_number_game_rows(v3, t_49);
int64_t t_51 = (int64_t)2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770618, t_51, v9->len);
S_game_rows_At t_52 = ((S_game_rows_At *)v9->p)[t_51];
double t_53 = f_number_game_rows(v3, t_52);
S_vectors_Vec t_54 = f_vec_vectors(((float)t_47), ((float)t_50), ((float)t_53));
v7->f1 = t_54;
S_vectors_Vec t_55 = v7->f1;
uint8_t t_56 = f__are_finite_fx_entities(t_55);
if ((!t_56)) {
static const struct { int32_t len; char d[25]; } s_57 = { 24, { 58,32,111,102,102,115,101,116,32,109,117,115,116,32,98,101,32,91,120,44,121,44,122,93,0 } };
tn_str * t_58 = tn_concat(v2, ((tn_str *)&s_57));
return t_58;
}
}
static const struct { int32_t len; char d[6]; } s_59 = { 5, { 115,99,97,108,101,0 } };
float t_60 = f__number_fx_entities(v4, ((tn_str *)&s_59), (1.0f));
v7->f2 = t_60;
static const struct { int32_t len; char d[6]; } s_61 = { 5, { 98,101,108,111,119,0 } };
float t_62 = f__number_fx_entities(v4, ((tn_str *)&s_61), (0.5f));
v7->f3 = t_62;
static const struct { int32_t len; char d[8]; } s_63 = { 7, { 115,101,99,111,110,100,115,0 } };
float t_64 = f__number_fx_entities(v4, ((tn_str *)&s_63), (3.0f));
v7->f4 = t_64;
static const struct { int32_t len; char d[5]; } s_65 = { 4, { 107,105,108,108,0 } };
S_game_rows_At t_66 = f_find_in_asset_fields(v4, ((tn_str *)&s_65));
uint8_t t_67 = f_flag_game_rows(v3, t_66, 0);
v7->f7 = t_67;
static const struct { int32_t len; char d[5]; } s_68 = { 4, { 119,104,101,110,0 } };
static const struct { int32_t len; char d[7]; } s_69 = { 6, { 97,108,119,97,121,115,0 } };
static const struct { int32_t len; char d[7]; } s_70 = { 6, { 109,111,118,105,110,103,0 } };
static const struct { int32_t len; char d[5]; } s_71 = { 4, { 105,100,108,101,0 } };
static const struct { int32_t len; char d[8]; } s_72 = { 7, { 100,97,109,97,103,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_73 = tn_arr_new(4, 8, 16810770625);
#else
tn_arr * t_73 = tn_arr_new(4, 4, 16810770625);
#endif
((tn_str * *)t_73->p)[0] = ((tn_str *)&s_69);
((tn_str * *)t_73->p)[1] = ((tn_str *)&s_70);
((tn_str * *)t_73->p)[2] = ((tn_str *)&s_71);
((tn_str * *)t_73->p)[3] = ((tn_str *)&s_72);
int32_t t_74 = f_choice_asset_fields(v4, ((tn_str *)&s_68), t_73, 0);
v7->f5 = t_74;
int32_t t_75 = v7->f5;
if ((t_75 < 0)) {
static const struct { int32_t len; char d[47]; } s_76 = { 46, { 58,32,119,104,101,110,32,109,117,115,116,32,98,101,32,97,108,119,97,121,115,44,32,109,111,118,105,110,103,44,32,105,100,108,101,32,111,114,32,100,97,109,97,103,101,100,0 } };
tn_str * t_77 = tn_concat(v2, ((tn_str *)&s_76));
return t_77;
}
static const struct { int32_t len; char d[10]; } s_78 = { 9, { 100,105,114,101,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[3]; } s_79 = { 2, { 117,112,0 } };
static const struct { int32_t len; char d[8]; } s_80 = { 7, { 102,111,114,119,97,114,100,0 } };
static const struct { int32_t len; char d[9]; } s_81 = { 8, { 98,97,99,107,119,97,114,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_82 = tn_arr_new(3, 8, 16810770627);
#else
tn_arr * t_82 = tn_arr_new(3, 4, 16810770627);
#endif
((tn_str * *)t_82->p)[0] = ((tn_str *)&s_79);
((tn_str * *)t_82->p)[1] = ((tn_str *)&s_80);
((tn_str * *)t_82->p)[2] = ((tn_str *)&s_81);
int32_t t_83 = f_choice_asset_fields(v4, ((tn_str *)&s_78), t_82, 0);
v7->f6 = t_83;
int32_t t_84 = v7->f6;
if ((t_84 < 0)) {
static const struct { int32_t len; char d[44]; } s_85 = { 43, { 58,32,100,105,114,101,99,116,105,111,110,32,109,117,115,116,32,98,101,32,117,112,44,32,102,111,114,119,97,114,100,32,111,114,32,98,97,99,107,119,97,114,100,0 } };
tn_str * t_86 = tn_concat(v2, ((tn_str *)&s_85));
return t_86;
}
} else {
static const struct { int32_t len; char d[37]; } s_87 = { 36, { 58,32,101,102,102,101,99,116,32,109,117,115,116,32,98,101,32,97,32,110,97,109,101,32,111,114,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_88 = tn_concat(v2, ((tn_str *)&s_87));
return t_88;
}
}
int32_t t_89 = v6->len;
uint8_t t_90 = (t_89 == 0);
if (!t_90) {
int32_t t_91 = v6->len;
t_90 = (t_91 > 128);
}
if (t_90) {
static const struct { int32_t len; char d[22]; } s_92 = { 21, { 58,32,101,102,102,101,99,116,32,110,97,109,101,32,109,105,115,115,105,110,103,0 } };
tn_str * t_93 = tn_concat(v2, ((tn_str *)&s_92));
return t_93;
}
float t_94 = v7->f2;
uint8_t t_95 = ((uint8_t)tn_lt_f32((0.0f), t_94));
if (t_95) {
float t_96 = v7->f2;
t_95 = (t_96 <= (100.0f));
}
uint8_t t_97 = t_95;
if (t_97) {
float t_98 = v7->f3;
uint8_t t_99 = f__is_finite_fx_entities(t_98);
t_97 = t_99;
}
uint8_t t_100 = t_97;
if (t_100) {
float t_101 = v7->f4;
t_100 = ((uint8_t)tn_lt_f32((0.0f), t_101));
}
uint8_t t_102 = t_100;
if (t_102) {
float t_103 = v7->f4;
t_102 = (t_103 <= (60.0f));
}
if ((!t_102)) {
static const struct { int32_t len; char d[35]; } s_104 = { 34, { 58,32,115,99,97,108,101,47,98,101,108,111,119,47,115,101,99,111,110,100,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0 } };
tn_str * t_105 = tn_concat(v2, ((tn_str *)&s_104));
return t_105;
}
S_fx_entities_Effects * t_106 = v0->f0;
tn_ks = ks; tn_ksd = 0;
int32_t t_107 = f__name_fx_entities(t_106, v6);
v7->f0 = t_107;
S_fx_entities_Effects * t_108 = v0->f0;
tn_arr * t_109 = t_108->f5;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_109->len == t_109->cap, 0)) tn_grow_in(t_109, 8, ks);
#else
if (__builtin_expect(t_109->len == t_109->cap, 0)) tn_grow_in(t_109, 4, ks);
#endif
((S_fx_entities_Binding * *)t_109->p)[t_109->len++] = v7;
static const struct { int32_t len; char d[1]; } s_110 = { 0, { 0 } };
return ((tn_str *)&s_110);
}
static inline S_fx_entities__Rule * f__rule_of(S_fx_entities_Effects * v0, tn_str * v1) {
int32_t v2;
S_fx_entities__Rule * v3;
tn_map * t_1 = v0->f7;
int32_t *p_2 = tn_map_find(t_1, (int64_t)v1, 1);
int32_t t_3 = p_2 ? *p_2 : (-1);
v2 = t_3;
if ((v2 >= 0)) {
tn_arr * t_4 = v0->f6;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16810770639, t_5, t_4->len);
S_fx_entities__Rule * t_6 = ((S_fx_entities__Rule * *)t_4->p)[t_5];
return t_6;
}
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5179, 16810770640);
tn_map * t_8 = tn_map_new(0);
S_fx_entities__Rule * t_9 = tn_alloc(sizeof(S_fx_entities__Rule));
t_9->f0 = t_7;
t_9->f1 = t_8;
v3 = t_9;
tn_arr * t_10 = v0->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow(t_10, 8);
#else
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow(t_10, 4);
#endif
((S_fx_entities__Rule * *)t_10->p)[t_10->len++] = v3;
tn_map * t_11 = v0->f7;
tn_arr * t_12 = v0->f6;
int32_t t_13 = t_12->len;
*(int32_t *)tn_map_put(t_11, (int64_t)v1, 1) = (t_13 - 1);
tn_arr * t_14 = v0->f1;
int64_t t_15 = (int64_t)11;
tn_arr * t_16 = v0->f6;
int32_t t_17 = t_16->len;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16810770643, t_15, t_14->len);
((int64_t *)t_14->p)[t_15] = ((int64_t)t_17);
return v3;
}
static tn_str * f__read_rule(S_fx_entities__Reader * v0, tn_str * v1, S_game_rows_At v2) {
tn_str * v3;
S_fx_entities_Effects * v4;
S_game_rows_Doc * v5;
S_fx_entities__Rule * v6;
S_game_rows_At v7;
S_game_rows_At v8;
int32_t v9;
tn_arr * v10;
S_game_rows_At v11;
tn_str * v12;
int32_t v13;
int32_t v14;
tn_str * v15;
S_game_rows_At v16;
tn_str * v17;
static const struct { int32_t len; char d[11]; } s_1 = { 10, { 115,112,101,99,116,114,97,70,120,46,0 } };
tn_str * t_2 = tn_concat(((tn_str *)&s_1), v1);
v3 = t_2;
S_fx_entities_Effects * t_3 = v0->f0;
v4 = t_3;
S_game_rows_Doc * t_4 = v0->f1;
v5 = t_4;
int32_t t_5 = f_kind_of_game_rows(v5, v2);
if ((t_5 != 5)) {
static const struct { int32_t len; char d[19]; } s_6 = { 18, { 32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_7 = tn_concat(v3, ((tn_str *)&s_6));
return t_7;
}
S_fx_entities__Rule * t_8 = f__rule_of(v4, v1);
v6 = t_8;
S_asset_fields_Fields * t_9 = v0->f2;
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 97,116,116,97,99,104,0 } };
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_12 = tn_arr_new(2, 8, 16810770653);
#else
tn_arr * t_12 = tn_arr_new(2, 4, 16810770653);
#endif
((tn_str * *)t_12->p)[0] = ((tn_str *)&s_10);
((tn_str * *)t_12->p)[1] = ((tn_str *)&s_11);
uint8_t t_13 = f_enter(t_9, v2, t_12);
if ((!t_13)) {
static const struct { int32_t len; char d[17]; } s_14 = { 16, { 58,32,117,110,107,110,111,119,110,32,102,105,101,108,100,32,0 } };
S_asset_fields_Fields * t_15 = v0->f2;
tn_str * t_16 = f_strange_asset_fields(t_15);
tn_str * t_17 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_14), t_16 }, 3);
return t_17;
}
S_asset_fields_Fields * t_18 = v0->f2;
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 97,116,116,97,99,104,0 } };
S_game_rows_At t_20 = f_find_in_asset_fields(t_18, ((tn_str *)&s_19));
v7 = t_20;
S_asset_fields_Fields * t_21 = v0->f2;
static const struct { int32_t len; char d[3]; } s_22 = { 2, { 111,110,0 } };
S_game_rows_At t_23 = f_find_in_asset_fields(t_21, ((tn_str *)&s_22));
v8 = t_23;
int32_t t_24 = v7.f0;
if ((t_24 >= 0)) {
for (;;) {
tn_arr * t_25 = v6->f0;
int32_t t_26 = t_25->len;
if (!(t_26 > 0)) break;
tn_arr * t_27 = v6->f0;
if (__builtin_expect(t_27->len == 0, 0)) tn_panic(4, 16810770657, 0, 0);
int32_t t_28 = ((int32_t *)t_27->p)[--t_27->len];
}


int32_t t_29 = f_kind_of_game_rows(v5, v7);
v9 = t_29;
tn_arr * t_30;
uint8_t t_31 = (v9 == 4);
switch (t_31) {
case INT64_C(1):
{
tn_arr * t_32 = f_list_of_game_rows(v5, v7);
t_30 = t_32;
break;
}
default: {
tn_arr * t_33;
uint8_t t_34 = (v9 == 0);
switch (t_34) {
case INT64_C(1):
{
tn_arr * t_35 = tn_arr_new(0, sizeof(S_game_rows_At), 16810770659);
t_33 = t_35;
break;
}
default: {
tn_arr * t_36 = tn_arr_new(1, sizeof(S_game_rows_At), 16810770659);
((S_game_rows_At *)t_36->p)[0] = v7;
t_33 = t_36;
break;
}
}
t_30 = t_33;
break;
}
}
v10 = t_30;
tn_arr * t_37 = v10;
tn_side sv0; tn_side_enter(&sv0);
char *m_38 = tn_mark();
int64_t dr_39 = tn_del_in();
for (int64_t it_37 = 0; it_37 < t_37->len; it_37++) { tn_release(m_38); tn_del_round(dr_39);
v11 = ((S_game_rows_At *)t_37->p)[it_37];
static const struct { int32_t len; char d[8]; } s_40 = { 7, { 46,97,116,116,97,99,104,0 } };
tn_str * t_41 = tn_concat(v3, ((tn_str *)&s_40));
tn_ks = &sv0; tn_ksd = 0;
tn_str * t_42 = f__read_binding(v0, v11, t_41);
v12 = t_42;
static const struct { int32_t len; char d[1]; } s_43 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v12, ((tn_str *)&s_43)))) {
tn_str * t_44 = tn_keep_str(v12, &sv0);
tn_side_exit(&sv0);
tn_str * t_45 = t_44;
tn_del_out(dr_39);
return t_45;
}
tn_arr * t_46 = v6->f0;
tn_arr * t_47 = v4->f5;
int32_t t_48 = t_47->len;
tn_del_alive(t_46, 0, 16810770663);
if (__builtin_expect(t_46->len == t_46->cap, 0)) tn_grow_in(t_46, 4, &sv0);
((int32_t *)t_46->p)[t_46->len++] = (t_48 - 1);
}
tn_release(m_38); tn_del_round(dr_39);
tn_side_exit(&sv0); tn_del_out(dr_39);
}
int32_t t_49 = v8.f0;
if ((t_49 >= 0)) {
int32_t t_50 = f_kind_of_game_rows(v5, v8);
if ((t_50 != 5)) {
static const struct { int32_t len; char d[22]; } s_51 = { 21, { 46,111,110,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_52 = tn_concat(v3, ((tn_str *)&s_51));
return t_52;
}
int32_t t_53 = v8.f0;
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(t_53, 1, &t_54), 0)) tn_panic(217, 16810770668, 0, 0);
v13 = t_54;
tn_arr * t_55 = v5->f2;
int32_t t_56 = v8.f0;
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16810770669, t_57, t_55->len);
int32_t t_58 = ((S_game_data_TextSpot *)t_55->p)[t_57].f3;
int32_t t_59 = t_58;
tn_side sv1; tn_side_enter(&sv1);
char *m_60 = tn_mark();
int64_t dr_61 = tn_del_in();
{
for (v14 = 0; v14 < t_59; v14++) { tn_release(m_60); tn_del_round(dr_61);
tn_str * t_62 = f_text_of_game_rows(v5, v13);
v15 = t_62;
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_63), 0)) tn_panic(217, 16810770671, 0, 0);
v16 = ((S_game_rows_At){ .f0 = t_63 });
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_64), 0)) tn_panic(217, 16810770672, 0, 0);
int32_t t_65 = f_after_game_rows(v5, t_64);
v13 = t_65;
int32_t t_66 = f_kind_of_game_rows(v5, v16);
if ((t_66 == 0)) {
tn_map * t_67 = v6->f1;
*(int32_t *)tn_map_put_in(t_67, (int64_t)v15, 1, &sv1) = (-1);
continue;
}
static const struct { int32_t len; char d[5]; } s_68 = { 4, { 46,111,110,46,0 } };
tn_str * t_69 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_68), v15 }, 3);
tn_ks = &sv1; tn_ksd = 0;
tn_str * t_70 = f__read_binding(v0, v16, t_69);
v17 = t_70;
static const struct { int32_t len; char d[1]; } s_71 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v17, ((tn_str *)&s_71)))) {
tn_str * t_72 = tn_keep_str(v17, &sv1);
tn_side_exit(&sv1);
tn_str * t_73 = t_72;
tn_del_out(dr_61);
return t_73;
}
tn_map * t_74 = v6->f1;
tn_arr * t_75 = v4->f5;
int32_t t_76 = t_75->len;
*(int32_t *)tn_map_put_in(t_74, (int64_t)v15, 1, &sv1) = (t_76 - 1);
}
tn_release(m_60); tn_del_round(dr_61);
}
tn_side_exit(&sv1); tn_del_out(dr_61);
}
tn_map * t_77 = tn_map_new(0);
v4->f9 = t_77;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_78 = tn_arr_new(0, 8, 16810770683);
#else
tn_arr * t_78 = tn_arr_new(0, 4, 16810770683);
#endif
v4->f8 = t_78;
static const struct { int32_t len; char d[1]; } s_79 = { 0, { 0 } };
return ((tn_str *)&s_79);
}
static tn_str * f_read_fx_entities(S_fx_entities_Effects * v0, S_game_rows_Doc * v1) {
S_game_rows_At v2;
int32_t v3;
S_fx_entities__Reader * v4;
S_game_rows_At v5;
tn_str * v6;
S_game_rows_At v7;
v2 = ((S_game_rows_At){ .f0 = 0 });
int32_t t_1 = f_kind_of_game_rows(v1, v2);
v3 = t_1;
if ((v3 == 0)) {
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
return ((tn_str *)&s_2);
}
if ((v3 != 5)) {
static const struct { int32_t len; char d[28]; } s_3 = { 27, { 115,112,101,99,116,114,97,70,120,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
return ((tn_str *)&s_3);
}
S_fx_entities__Reader * t_4 = f__reader_fx_entities(v0, v1);
v4 = t_4;
S_asset_fields_Fields * t_5 = v4->f2;
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 101,110,116,105,116,105,101,115,0 } };
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 118,101,114,115,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(2, 8, 16810770694);
#else
tn_arr * t_8 = tn_arr_new(2, 4, 16810770694);
#endif
((tn_str * *)t_8->p)[0] = ((tn_str *)&s_6);
((tn_str * *)t_8->p)[1] = ((tn_str *)&s_7);
uint8_t t_9 = f_enter(t_5, v2, t_8);
if ((!t_9)) {
static const struct { int32_t len; char d[26]; } s_10 = { 25, { 115,112,101,99,116,114,97,70,120,58,32,117,110,107,110,111,119,110,32,102,105,101,108,100,32,0 } };
S_asset_fields_Fields * t_11 = v4->f2;
tn_str * t_12 = f_strange_asset_fields(t_11);
tn_str * t_13 = tn_concat(((tn_str *)&s_10), t_12);
return t_13;
}
S_asset_fields_Fields * t_14 = v4->f2;
static const struct { int32_t len; char d[9]; } s_15 = { 8, { 101,110,116,105,116,105,101,115,0 } };
S_game_rows_At t_16 = f_find_in_asset_fields(t_14, ((tn_str *)&s_15));
v5 = t_16;
int32_t t_17 = f_kind_of_game_rows(v1, v5);
if ((t_17 == 0)) {
static const struct { int32_t len; char d[1]; } s_18 = { 0, { 0 } };
return ((tn_str *)&s_18);
}
int32_t t_19 = f_kind_of_game_rows(v1, v5);
if ((t_19 != 5)) {
static const struct { int32_t len; char d[37]; } s_20 = { 36, { 115,112,101,99,116,114,97,70,120,46,101,110,116,105,116,105,101,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
return ((tn_str *)&s_20);
}
#if __SIZEOF_POINTER__ == 8
void * t_21 = tn_alloc(16);
#else
void * t_21 = tn_alloc(12);
#endif
*(void **)t_21 = (void *)f_read_lambda_fx_entities;
*(S_fx_entities__Reader * *)((char *)t_21 + 8) = v4;
tn_str * t_22 = f__each_fx_entities(v4, v5, t_21);
return t_22;
}
static tn_str * f__each_fx_entities(S_fx_entities__Reader * v0, S_game_rows_At v1, void * v2) {
int32_t v3;
int32_t v4;
tn_str * v5;
int32_t t_1 = v1.f0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 16810770702, 0, 0);
v3 = t_2;
S_game_rows_Doc * t_3 = v0->f1;
tn_arr * t_4 = t_3->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16810770703, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f3;
int32_t t_8 = t_7;
{
for (v4 = 0; v4 < t_8; v4++) {
S_game_rows_Doc * t_9 = v0->f1;
tn_str * t_10 = f_text_of_game_rows(t_9, v3);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 16810770704, 0, 0);
tn_str * t_12 = ((tn_str * (*)(void *, tn_str *, S_game_rows_At))*(void **)v2)(v2, t_10, ((S_game_rows_At){ .f0 = t_11 }));
v5 = t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v5, ((tn_str *)&s_13)))) {
return v5;
}
S_game_rows_Doc * t_14 = v0->f1;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_15), 0)) tn_panic(217, 16810770706, 0, 0);
int32_t t_16 = f_after_game_rows(t_14, t_15);
v3 = t_16;
}

}

static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
return ((tn_str *)&s_17);
}
static tn_str * f_read_list(S_fx_entities_Effects * v0, S_game_rows_Doc * v1, tn_str * v2, tn_str * v3) {
S_game_rows_At v4;
int32_t v5;
S_fx_entities__Reader * v6;
tn_str * v7;
S_game_rows_At v8;
tn_arr * v9;
int32_t v10;
tn_str * v11;
tn_str * v12;
v4 = ((S_game_rows_At){ .f0 = 0 });
int32_t t_1 = f_kind_of_game_rows(v1, v4);
v5 = t_1;
S_fx_entities__Reader * t_2 = f__reader_fx_entities(v0, v1);
v6 = t_2;
if ((v5 == 5)) {
#if __SIZEOF_POINTER__ == 8
void * t_3 = tn_alloc(24);
#else
void * t_3 = tn_alloc(16);
#endif
*(void **)t_3 = (void *)f_read_list_lambda;
*(S_fx_entities__Reader * *)((char *)t_3 + 8) = v6;
#if __SIZEOF_POINTER__ == 8
*(tn_str * *)((char *)t_3 + 16) = v2;
#else
*(tn_str * *)((char *)t_3 + 12) = v2;
#endif
tn_str * t_4 = f__each_fx_entities(v6, v4, t_3);
return t_4;
}
if ((v5 != 4)) {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
return ((tn_str *)&s_5);
}
tn_arr * t_6 = f_list_of_game_rows(v1, v4);
v9 = t_6;
int32_t t_7 = v9->len;
int32_t t_8 = t_7;
{
for (v10 = 0; v10 < t_8; v10++) {
tn_str * t_9;
int64_t t_10 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770720, t_10, v9->len);
S_game_rows_At t_11 = ((S_game_rows_At *)v9->p)[t_10];
int32_t t_12 = f_kind_of_game_rows(v1, t_11);
uint8_t t_13 = (t_12 == 5);
switch (t_13) {
case INT64_C(1):
{
int64_t t_14 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770720, t_14, v9->len);
S_game_rows_At t_15 = ((S_game_rows_At *)v9->p)[t_14];
S_game_rows_At t_16 = f_value_of_game_rows(v1, t_15, v3);
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
tn_str * t_18 = f_word_game_rows(v1, t_16, ((tn_str *)&s_17));
t_9 = t_18;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_19 = { 0, { 0 } };
t_9 = ((tn_str *)&s_19);
break;
}
}
v11 = t_9;
tn_str * t_20;
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
uint8_t t_22 = ((uint8_t)tn_streq(v11, ((tn_str *)&s_21)));
switch (t_22) {
case INT64_C(1):
{
tn_str * t_23 = tn_str_int(v10);
t_20 = t_23;
break;
}
default: {
t_20 = v11;
break;
}
}
tn_str * t_24 = tn_concat(v2, t_20);
int64_t t_25 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v9->len, 0)) tn_panic(1, 16810770721, t_25, v9->len);
S_game_rows_At t_26 = ((S_game_rows_At *)v9->p)[t_25];
tn_str * t_27 = f__read_inside(v6, t_24, t_26);
v12 = t_27;
static const struct { int32_t len; char d[1]; } s_28 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v12, ((tn_str *)&s_28)))) {
return v12;
}
}

}

static const struct { int32_t len; char d[1]; } s_29 = { 0, { 0 } };
return ((tn_str *)&s_29);
}
static tn_str * f__read_inside(S_fx_entities__Reader * v0, tn_str * v1, S_game_rows_At v2) {
S_game_rows_At v3;
S_game_rows_Doc * t_1 = v0->f1;
int32_t t_2 = f_kind_of_game_rows(t_1, v2);
if ((t_2 != 5)) {
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
return ((tn_str *)&s_3);
}
S_game_rows_Doc * t_4 = v0->f1;
static const struct { int32_t len; char d[10]; } s_5 = { 9, { 115,112,101,99,116,114,97,70,120,0 } };
S_game_rows_At t_6 = f_value_of_game_rows(t_4, v2, ((tn_str *)&s_5));
v3 = t_6;
tn_str * t_7;
S_game_rows_Doc * t_8 = v0->f1;
int32_t t_9 = f_kind_of_game_rows(t_8, v3);
uint8_t t_10 = (t_9 == 0);
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
t_7 = ((tn_str *)&s_11);
break;
}
default: {
tn_str * t_12 = f__read_rule(v0, v1, v3);
t_7 = t_12;
break;
}
}
return t_7;
}
static inline int32_t f_meaning_of(S_fx_entities_Effects * v0, tn_str * v1) {
int32_t v2;
S_fx_entities_Meaning * v3;
tn_arr * v4;
int32_t v5;
tn_str * v6;
int32_t v7;
S_fx_entities__Rule * v8;
int32_t v9;
tn_str * v10;
int32_t v11;
tn_map * t_1 = v0->f9;
int32_t *p_2 = tn_map_find(t_1, (int64_t)v1, 1);
int32_t t_3 = p_2 ? *p_2 : (-1);
v2 = t_3;
if ((v2 >= 0)) {
return v2;
}
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 5179, 16810770739);
tn_map * t_5 = tn_map_new(0);
S_fx_entities_Meaning * t_6 = tn_alloc(sizeof(S_fx_entities_Meaning));
t_6->f0 = t_4;
t_6->f1 = t_5;
v3 = t_6;
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 10,0 } };
tn_arr * t_8 = tn_split(v1, ((tn_str *)&s_7), 16810770740);
v4 = t_8;
int32_t t_9 = v4->len;
int32_t t_10 = (t_9 - 1);
tn_side sv0; tn_side_enter_f(&sv0);
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v5 = 0; v5 < t_10; v5++) { tn_release(m_11); tn_del_round(dr_12); tn_side_round(&sv0);
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770742, t_13, v4->len);
tn_str * t_14 = ((tn_str * *)v4->p)[t_13];
v6 = t_14;
tn_map * t_15 = v0->f7;
int32_t *p_16 = tn_map_find(t_15, (int64_t)v6, 1);
int32_t t_17 = p_16 ? *p_16 : (-1);
v7 = t_17;
if ((v7 >= 0)) {
tn_arr * t_18 = v0->f6;
int64_t t_19 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16810770745, t_19, t_18->len);
S_fx_entities__Rule * t_20 = ((S_fx_entities__Rule * *)t_18->p)[t_19];
v8 = t_20;
tn_arr * t_21 = v8->f0;
tn_arr * t_22 = t_21;
for (int64_t it_22 = 0; it_22 < t_22->len; it_22++) {
v9 = ((int32_t *)t_22->p)[it_22];
tn_arr * t_23 = v3->f0;
tn_del_alive(t_23, 0, 16810770746);
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, 4, &sv0);
((int32_t *)t_23->p)[t_23->len++] = v9;
}


tn_map * t_24 = v8->f1;
tn_arr * t_25 = tn_map_keys(t_24, 10, 16810770747);
tn_arr * t_26 = t_25;
for (int64_t it_26 = 0; it_26 < t_26->len; it_26++) {
v10 = ((tn_str * *)t_26->p)[it_26];
tn_map * t_27 = v8->f1;
int32_t t_28 = *(int32_t *)tn_map_at(t_27, (int64_t)v10, 1, 16810770748);
v11 = t_28;
if ((v11 >= 0)) {
tn_map * t_29 = v3->f1;
*(int32_t *)tn_map_put_drop(t_29, (int64_t)v10, 1, &sv0, 0) = v11;
} else {
tn_map * t_30 = v3->f1;
{ tn_map_del_drop(t_30, (int64_t)v10, 1, &sv0, 0); }
}
}


}
}
tn_release(m_11); tn_del_round(dr_12); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_12);
tn_arr * t_31 = v0->f8;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_31->len == t_31->cap, 0)) tn_grow(t_31, 8);
#else
if (__builtin_expect(t_31->len == t_31->cap, 0)) tn_grow(t_31, 4);
#endif
((S_fx_entities_Meaning * *)t_31->p)[t_31->len++] = v3;
tn_map * t_32 = v0->f9;
tn_arr * t_33 = v0->f8;
int32_t t_34 = t_33->len;
*(int32_t *)tn_map_put(t_32, (int64_t)v1, 1) = (t_34 - 1);
tn_arr * t_35 = v0->f8;
int32_t t_36 = t_35->len;
return (t_36 - 1);
}
static void f__tell_fx_entities(S_fx_entities_Effects * v0, int32_t v1, int64_t v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 1, 8, 5183, 16810770759);
((int64_t *)t_3->p)[0] = INT64_C(0);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, v1, v2, t_3, t_4, INT64_C(0), v3);
tn_release(mark); tn_del_out(dr_1);
}
static void f__tell_binding(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1, int64_t v2) {
tn_arr * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
float t_2 = v1->f1.f0;
float t_3 = v1->f1.f1;
float t_4 = v1->f1.f2;
float t_5 = v1->f2;
float t_6 = v1->f3;
float t_7 = v1->f4;
int32_t t_8 = v1->f5;
int32_t t_9 = v1->f6;
float t_10;
uint8_t t_11 = v1->f7;
uint8_t t_12 = t_11;
switch (t_12) {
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
tn_arr * t_13 = tn_del_arr_new(0, 9, 4, 5182, 16810770763);
((float *)t_13->p)[0] = t_2;
((float *)t_13->p)[1] = t_3;
((float *)t_13->p)[2] = t_4;
((float *)t_13->p)[3] = t_5;
((float *)t_13->p)[4] = t_6;
((float *)t_13->p)[5] = t_7;
((float *)t_13->p)[6] = ((float)t_8);
((float *)t_13->p)[7] = ((float)t_9);
((float *)t_13->p)[8] = t_10;
v3 = t_13;
tn_arr * t_14 = v0->f2;
int32_t t_15 = v1->f0;
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16810770764, t_16, t_14->len);
tn_str * t_17 = ((tn_str * *)t_14->p)[t_16];
f__tell_fx_entities(v0, 0, INT64_C(0), t_17);
void * t_18 = v0->f0;
void * t_19 = f__float_at_fx_entities(v3, INT64_C(0));
int64_t t_20 = f_data_at(t_18, 8, v2, INT64_C(0), t_19, INT64_C(36));
tn_release(mark); tn_del_out(dr_1);
}
static void f__tell_bindings(S_fx_entities_Effects * v0, int32_t v1) {
S_fx_entities_Meaning * v2;
int32_t v3;
tn_str * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f8;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16810770769, t_3, t_2->len);
S_fx_entities_Meaning * t_4 = ((S_fx_entities_Meaning * *)t_2->p)[t_3];
v2 = t_4;
tn_arr * t_5 = v2->f0;
tn_arr * t_6 = t_5;
int32_t t_7 = t_6->len;
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v3 = ((int32_t *)t_6->p)[it_6];
tn_arr * t_8 = v0->f5;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16810770770, t_9, t_8->len);
S_fx_entities_Binding * t_10 = ((S_fx_entities_Binding * *)t_8->p)[t_9];
f__tell_binding(v0, t_10, INT64_C(0));
}


tn_map * t_11 = v2->f1;
tn_arr * t_12 = tn_map_keys(t_11, 10, 16810770771);
tn_arr * t_13 = t_12;
int32_t t_14 = t_13->len;
for (int64_t it_13 = 0; it_13 < t_14; it_13++) {
v4 = ((tn_str * *)t_13->p)[it_13];
f__tell_fx_entities(v0, 0, INT64_C(0), v4);
tn_arr * t_15 = v0->f5;
tn_map * t_16 = v2->f1;
int32_t t_17 = *(int32_t *)tn_map_at(t_16, (int64_t)v4, 1, 16810770773);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16810770773, t_18, t_15->len);
S_fx_entities_Binding * t_19 = ((S_fx_entities_Binding * *)t_15->p)[t_18];
f__tell_binding(v0, t_19, INT64_C(1));
}


tn_release(mark); tn_del_out(dr_1);
}
static tn_arr * f_effect_names(S_fx_entities_Effects * v0) {
tn_arr * v1;
S_fx_entities__Rule * v2;
int32_t v3;
tn_str * v4;
tn_arr * v5;
int32_t v6;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
tn_arr * t_3 = tn_del_arr_fill(t_2, &(uint8_t){ 0 }, 1, 5186, 16810770779);
v1 = t_3;
tn_arr * t_4 = v0->f6;
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->p;
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_5 = 0; it_5 < t_6; it_5++) { tn_release(m_8); tn_del_round(dr_9);
v2 = ((S_fx_entities__Rule * *)t_5->p)[it_5];
tn_arr * t_10 = v2->f0;
tn_arr * t_11 = t_10;
int32_t t_12 = t_11->len;
for (int64_t it_11 = 0; it_11 < t_12; it_11++) {
v3 = ((int32_t *)t_11->p)[it_11];
tn_arr * t_13 = v0->f5;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16810770781, t_14, t_13->len);
S_fx_entities_Binding * t_15 = ((S_fx_entities_Binding * *)t_13->p)[t_14];
int32_t t_16 = t_15->f0;
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_7, 0)) tn_panic(1, 16810770781, t_17, l_7);
((tn_u8 *)d_7)[t_17] = 1;
}


tn_map * t_18 = v2->f1;
tn_arr * t_19 = tn_map_keys(t_18, 10, 16810770782);
tn_arr * t_20 = t_19;
int32_t t_21 = t_20->len;
for (int64_t it_20 = 0; it_20 < t_21; it_20++) {
v4 = ((tn_str * *)t_20->p)[it_20];
tn_map * t_22 = v2->f1;
int32_t t_23 = *(int32_t *)tn_map_at(t_22, (int64_t)v4, 1, 16810770782);
if ((t_23 >= 0)) {
tn_arr * t_24 = v0->f5;
tn_map * t_25 = v2->f1;
int32_t t_26 = *(int32_t *)tn_map_at(t_25, (int64_t)v4, 1, 16810770782);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16810770782, t_27, t_24->len);
S_fx_entities_Binding * t_28 = ((S_fx_entities_Binding * *)t_24->p)[t_27];
int32_t t_29 = t_28->f0;
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_7, 0)) tn_panic(1, 16810770782, t_30, l_7);
((tn_u8 *)d_7)[t_30] = 1;
}
}


}
tn_release(m_8); tn_del_round(dr_9);
 tn_del_out(dr_9);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_31 = tn_arr_new(0, 8, 16810770784);
#else
tn_arr * t_31 = tn_arr_new(0, 4, 16810770784);
#endif
v5 = t_31;
int32_t t_32 = v1->len;
int32_t t_33 = t_32;
{
for (v6 = 0; v6 < t_33; v6++) {
int64_t t_34 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 16810770785, t_34, v1->len);
uint8_t t_35 = ((tn_u8 *)v1->p)[t_34];
if (t_35) {
tn_arr * t_36 = v0->f2;
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16810770785, t_37, t_36->len);
tn_str * t_38 = ((tn_str * *)t_36->p)[t_37];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((tn_str * *)v5->p)[v5->len++] = t_38;
}
}

}

tn_sort(v5, 10);
return v5;
}
static inline float f__length_fx_entities(S_vectors_Vec v0) {
float t_1 = f_dot_vectors(v0, v0);
float t_2 = sqrtf(t_1);
return t_2;
}
static void f__put_fx_entities(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1, S_vectors_Vec v2, S_vectors_Vec v3) {
S_vectors_Vec v4;
float v5;
S_vectors_Vec v6;
S_vectors_Vec v7;
S_vectors_Vec v8;
float t_1 = v3.f0;
float t_2 = v3.f2;
S_vectors_Vec t_3 = f_vec_vectors(t_1, (0.0f), t_2);
v4 = t_3;
float t_4 = f__length_fx_entities(v4);
v5 = t_4;
S_vectors_Vec t_5;
uint8_t t_6 = (v5 > (1e-5f));
switch (t_6) {
case INT64_C(1):
{
S_vectors_Vec t_7 = f___vectors_n_2(v4, ((1.0f) / v5));
t_5 = t_7;
break;
}
default: {
S_vectors_Vec t_8 = f_vec_vectors((0.0f), (0.0f), (1.0f));
t_5 = t_8;
break;
}
}
v6 = t_5;
float t_9 = v6.f2;
float t_10 = v6.f0;
S_vectors_Vec t_11 = f_vec_vectors((- t_9), (0.0f), t_10);
float t_12 = v1->f1.f0;
S_vectors_Vec t_13 = f___vectors_n_2(t_11, t_12);
S_vectors_Vec t_14 = f___vectors(v2, t_13);
float t_15 = v1->f1.f1;
S_vectors_Vec t_16 = f_up_vectors(t_15);
S_vectors_Vec t_17 = f___vectors(t_14, t_16);
float t_18 = v1->f1.f2;
S_vectors_Vec t_19 = f___vectors_n_2(v6, t_18);
S_vectors_Vec t_20 = f___vectors(t_17, t_19);
v7 = t_20;
S_vectors_Vec t_21;
int32_t t_22 = v1->f6;
uint8_t t_23 = (t_22 == 0);
switch (t_23) {
case INT64_C(1):
{
S_vectors_Vec t_24 = f_up_vectors((1.0f));
t_21 = t_24;
break;
}
default: {
S_vectors_Vec t_25;
int32_t t_26 = v1->f6;
uint8_t t_27 = (t_26 == 1);
switch (t_27) {
case INT64_C(1):
{
S_vectors_Vec t_28 = f_unit_vectors(v3);
t_25 = t_28;
break;
}
default: {
S_vectors_Vec t_29 = f_unit_vectors(v3);
S_vectors_Vec t_30 = f___vectors_n_2(t_29, (-1.0f));
t_25 = t_30;
break;
}
}
t_21 = t_25;
break;
}
}
v8 = t_21;
float t_31 = v1->f2;
f__set_pose(v0, v7, v8, t_31);
}
static inline void f__set_pose(S_fx_entities_Effects * v0, S_vectors_Vec v1, S_vectors_Vec v2, float v3) {
tn_arr * v4;
tn_arr * t_1 = v0->f14;
v4 = t_1;
int64_t t_2 = (int64_t)0;
float t_3 = v1.f0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770806, t_2, v4->len);
((float *)v4->p)[t_2] = t_3;
int64_t t_4 = (int64_t)1;
float t_5 = v1.f1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770807, t_4, v4->len);
((float *)v4->p)[t_4] = t_5;
int64_t t_6 = (int64_t)2;
float t_7 = v1.f2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770808, t_6, v4->len);
((float *)v4->p)[t_6] = t_7;
int64_t t_8 = (int64_t)3;
float t_9 = v2.f0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770809, t_8, v4->len);
((float *)v4->p)[t_8] = t_9;
int64_t t_10 = (int64_t)4;
float t_11 = v2.f1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770810, t_10, v4->len);
((float *)v4->p)[t_10] = t_11;
int64_t t_12 = (int64_t)5;
float t_13 = v2.f2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770811, t_12, v4->len);
((float *)v4->p)[t_12] = t_13;
int64_t t_14 = (int64_t)6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810770812, t_14, v4->len);
((float *)v4->p)[t_14] = v3;
}
static inline int64_t f__ask_fx_entities(S_fx_entities_Effects * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f0;
tn_arr * t_2 = v0->f14;
void * t_3 = f__float_at_fx_entities(t_2, INT64_C(0));
int64_t t_4 = f_data_at(t_1, v1, v2, v3, t_3, INT64_C(28));
return t_4;
}
static inline int32_t f__kind_fx_entities(S_fx_entities_Effects * v0, int32_t v1) {
tn_arr * t_1 = v0->f4;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770818, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
if ((t_3 == 0)) {
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16810770819, t_5, t_4->len);
tn_str * t_6 = ((tn_str * *)t_4->p)[t_5];
f__tell_fx_entities(v0, 1, ((int64_t)v1), t_6);
tn_arr * t_7 = v0->f4;
int64_t t_8 = (int64_t)v1;
int64_t t_9 = f__ask_fx_entities(v0, 2, ((int64_t)v1), INT64_C(0));
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16810770820, t_9, 4);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16810770820, t_8, t_7->len);
((int32_t *)t_7->p)[t_8] = ((int32_t)t_9);
}
tn_arr * t_10 = v0->f4;
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16810770822, t_11, t_10->len);
int32_t t_12 = ((int32_t *)t_10->p)[t_11];
return t_12;
}
static inline int64_t f__bits_fx_entities(float v0) {
uint64_t t_1 = f_f32_bits_encoding(((double)v0));
return ((int64_t)t_1);
}
static inline int32_t f__way_fx_entities(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1) {
int64_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f8;
if ((t_1 >= 0)) {
int32_t t_2 = v1->f8;
return t_2;
}
float t_3 = v1->f4;
int32_t t_4 = tn_f2i32((t_3 * (100.0f)));
int32_t t_5 = v1->f0;
v2 = (((int64_t)((uint64_t)((int64_t)((int64_t)t_4)) << (32 & 63))) | ((int64_t)((int64_t)t_5)));
tn_arr * t_6 = v0->f10;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
tn_arr *r_9 = v0->f10; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
int32_t k_10_8 = v1->f8;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_8, l_9), 1), 1, 1.0)) {
TN_UNROLL
for (v3 = 0; v3 < t_8; v3++) {
int64_t t_11 = ((int64_t *)d_9)[(int64_t)v3];
if ((t_11 == v2)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(1593835520, v3, &t_12), 0)) tn_panic(217, 16810770832, 0, 0);
k_10_8 = t_12;
}
}
} else {
TN_UNROLL
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_13 = v0->f10;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16810770832, t_14, t_13->len);
int64_t t_15 = ((int64_t *)t_13->p)[t_14];
if ((t_15 == v2)) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(1593835520, v3, &t_16), 0)) tn_panic(217, 16810770832, 0, 0);
k_10_8 = t_16;
}
}

}
v1->f8 = k_10_8;

int32_t t_17 = v1->f8;
if ((t_17 < 0)) {
tn_arr * t_18 = v0->f10;
tn_del_alive(t_18, 0, 16810770835);
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow_in(t_18, 8, ks);
((int64_t *)t_18->p)[t_18->len++] = v2;
tn_arr * t_19 = v0->f10;
int32_t t_20 = t_19->len;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(1593835520, t_20, &t_21), 0)) tn_panic(217, 16810770836, 0, 0);
v1->f8 = (t_21 - 1);
int32_t t_22 = v1->f8;
float t_23 = v1->f4;
int64_t t_24 = f__bits_fx_entities(t_23);
int32_t t_25 = v1->f0;
int64_t t_26 = f__ask_fx_entities(v0, 3, ((int64_t)t_22), (((int64_t)((uint64_t)t_24 << (32 & 63))) | ((int64_t)((int64_t)t_25))));
}
int32_t t_27 = v1->f8;
return t_27;
}
static inline S_fx_entities__Playing f__nothing_fx_entities(void) {
return ((S_fx_entities__Playing){ .f0 = INT64_C(0), .f1 = 0 });
}
static inline S_fx_entities__Playing f__start_fx_entities(S_fx_entities_Effects * v0, S_fx_entities_Binding * v1, S_vectors_Vec v2, S_vectors_Vec v3, uint8_t v4) {
int32_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
int32_t t_2 = f__kind_fx_entities(v0, t_1);
v5 = t_2;
if ((v5 == 3)) {
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)8;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16810770851, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
((int64_t *)t_3->p)[t_4] = (t_5 + INT64_C(1));
S_fx_entities__Playing t_6 = f__nothing_fx_entities();
return t_6;
}
if ((v5 == 1)) {
tn_ks = ks; tn_ksd = 0;
int32_t t_7 = f__way_fx_entities(v0, v1);
v6 = ((int64_t)((int64_t)t_7));
v7 = INT64_C(0);
if (v4) {
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)14;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16810770858, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
((int64_t *)t_8->p)[t_9] = (t_10 + INT64_C(1));
tn_arr * t_11 = v0->f1;
int64_t t_12 = (int64_t)14;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16810770859, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
v7 = t_13;
}
f__put_fx_entities(v0, v1, v2, v3);
int64_t t_14 = f__ask_fx_entities(v0, 4, (((int64_t)((uint64_t)v6 << (8 & 63))) | INT64_C(0)), v7);
tn_arr * t_15 = v0->f1;
int64_t t_16 = (int64_t)7;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16810770863, t_16, t_15->len);
int64_t t_17 = ((int64_t *)t_15->p)[t_16];
((int64_t *)t_15->p)[t_16] = (t_17 + INT64_C(1));
return ((S_fx_entities__Playing){ .f0 = v7, .f1 = 1 });
}
f__put_fx_entities(v0, v1, v2, v3);
int32_t t_18 = v1->f0;
int64_t t_19 = f__ask_fx_entities(v0, 5, ((int64_t)t_18), INT64_C(0));
v8 = t_19;
if ((v8 == INT64_C(0))) {
S_fx_entities__Playing t_20 = f__nothing_fx_entities();
return t_20;
}
tn_arr * t_21 = v0->f1;
int64_t t_22 = (int64_t)6;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16810770869, t_22, t_21->len);
int64_t t_23 = ((int64_t *)t_21->p)[t_22];
((int64_t *)t_21->p)[t_22] = (t_23 + INT64_C(1));
return ((S_fx_entities__Playing){ .f0 = v8, .f1 = 2 });
}
static void f__stop_fx_entities(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, int32_t v2, uint8_t v3) {
S_fx_entities__Playing v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f8;
int64_t t_2 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770874, t_2, t_1->len);
S_fx_entities__Playing t_3 = ((S_fx_entities__Playing *)t_1->p)[t_2];
v4 = t_3;
int32_t t_4 = v4.f1;
if ((t_4 == 0)) {
return;
}
int32_t t_5 = v4.f1;
if ((t_5 == 1)) {
S_vectors_Vec t_6 = f_vec_vectors((0.0f), (0.0f), (0.0f));
S_vectors_Vec t_7 = f_up_vectors((1.0f));
f__set_pose(v0, t_6, t_7, (1.0f));
int64_t t_8;
uint8_t t_9 = v3;
switch (t_9) {
case INT64_C(1):
{
t_8 = INT64_C(3);
break;
}
default: {
t_8 = INT64_C(2);
break;
}
}
int64_t t_10 = v4.f0;
int64_t t_11 = f__ask_fx_entities(v0, 4, t_8, t_10);
} else {
int64_t t_12 = v4.f0;
int64_t t_13 = f_yes_gpu(v3);
int64_t t_14 = f__ask_fx_entities(v0, 7, t_12, t_13);
}
tn_arr * t_15 = v1->f8;
int64_t t_16 = (int64_t)v2;
S_fx_entities__Playing t_17 = f__nothing_fx_entities();
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16810770880, t_16, t_15->len);
((S_fx_entities__Playing *)t_15->p)[t_16] = t_17;
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16810770881, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
((int64_t *)t_18->p)[t_19] = (t_20 + INT64_C(1));
}
static void f__stop_all(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, uint8_t v2) {
tn_arr * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f8;
int32_t t_2 = v1->f2;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770885, t_3, t_1->len);
S_fx_entities_Meaning * t_4 = ((S_fx_entities_Meaning * *)t_1->p)[t_3];
tn_arr * t_5 = t_4->f0;
v3 = t_5;
tn_arr * t_6 = v1->f8;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_8, l_9), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_8; v4++) {
uint8_t t_10 = v2;
if (!t_10) {
int32_t t_11 = v3->len;
uint8_t t_12 = (v4 < t_11);
if (t_12) {
tn_arr * t_13 = v0->f5;
int32_t t_14 = ((int32_t *)d_9)[(int64_t)v4];
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16810770886, t_15, t_13->len);
S_fx_entities_Binding * t_16 = ((S_fx_entities_Binding * *)t_13->p)[t_15];
uint8_t t_17 = t_16->f7;
t_12 = t_17;
}
t_10 = t_12;
}
tn_ks = ks; tn_ksd = 0;
f__stop_fx_entities(v0, v1, v4, t_10);
}
} else {
for (v4 = 0; v4 < t_8; v4++) {
uint8_t t_18 = v2;
if (!t_18) {
int32_t t_19 = v3->len;
uint8_t t_20 = (v4 < t_19);
if (t_20) {
tn_arr * t_21 = v0->f5;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_9, 0)) tn_panic(1, 16810770886, t_22, l_9);
int32_t t_23 = ((int32_t *)d_9)[t_22];
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16810770886, t_24, t_21->len);
S_fx_entities_Binding * t_25 = ((S_fx_entities_Binding * *)t_21->p)[t_24];
uint8_t t_26 = t_25->f7;
t_20 = t_26;
}
t_18 = t_20;
}
tn_ks = ks; tn_ksd = 0;
f__stop_fx_entities(v0, v1, v4, t_18);
}

}

}
static void f__play_fx_entities(S_fx_entities_Effects * v0, int32_t v1, tn_str * v2, S_vectors_Vec v3, S_vectors_Vec v4) {
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f8;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770890, t_2, t_1->len);
S_fx_entities_Meaning * t_3 = ((S_fx_entities_Meaning * *)t_1->p)[t_2];
tn_map * t_4 = t_3->f1;
int32_t *p_5 = tn_map_find(t_4, (int64_t)v2, 1);
int32_t t_6 = p_5 ? *p_5 : (-1);
v5 = t_6;
if ((v5 >= 0)) {
tn_arr * t_7 = v0->f5;
int64_t t_8 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16810770891, t_8, t_7->len);
S_fx_entities_Binding * t_9 = ((S_fx_entities_Binding * *)t_7->p)[t_8];
tn_ks = ks; tn_ksd = 0;
S_fx_entities__Playing t_10 = f__start_fx_entities(v0, t_9, v3, v4, 0);
}
}
static void f__die(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, S_vectors_Vec v2, S_vectors_Vec v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__stop_all(v0, v1, 0);
int32_t t_1 = v1->f2;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 100,105,101,100,0 } };
tn_ks = ks; tn_ksd = 0;
f__play_fx_entities(v0, t_1, ((tn_str *)&s_2), v2, v3);
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16810770897, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
((int64_t *)t_3->p)[t_4] = (t_5 + INT64_C(1));
}
static inline uint8_t f__wants_fx_entities(S_fx_entities__Thing * v0, S_fx_entities_Binding * v1) {
uint8_t t_1 = v0->f3;
if ((!t_1)) {
return 0;
}
uint8_t t_2;
int32_t t_3 = v1->f5;
int32_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
float t_5 = v0->f6;
t_2 = (t_5 > (0.25f));
break;
}
case INT64_C(2):
{
float t_6 = v0->f6;
t_2 = (t_6 <= (0.25f));
break;
}
case INT64_C(3):
{
float t_7 = v0->f7;
uint8_t t_8 = (t_7 >= (0.0f));
if (t_8) {
float t_9 = v0->f7;
float t_10 = v1->f3;
t_8 = ((uint8_t)tn_lt_f32(t_9, t_10));
}
t_2 = t_8;
break;
}
default: {
t_2 = 1;
break;
}
}
return t_2;
}
static void f__follow_fx_entities(S_fx_entities_Effects * v0, S_fx_entities__Thing * v1, S_fx_entities_Binding * v2, int32_t v3) {
S_fx_entities__Playing v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f8;
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770911, t_2, t_1->len);
S_fx_entities__Playing t_3 = ((S_fx_entities__Playing *)t_1->p)[t_2];
v4 = t_3;
uint8_t t_4 = f__wants_fx_entities(v1, v2);
if ((!t_4)) {
uint8_t t_5 = v2->f7;
tn_ks = ks; tn_ksd = 0;
f__stop_fx_entities(v0, v1, v3, t_5);
} else {
int32_t t_6 = v4.f1;
if ((t_6 == 0)) {
tn_arr * t_7 = v1->f8;
int64_t t_8 = (int64_t)v3;
S_vectors_Vec t_9 = v1->f4;
S_vectors_Vec t_10 = v1->f5;
tn_ks = ks; tn_ksd = 0;
S_fx_entities__Playing t_11 = f__start_fx_entities(v0, v2, t_9, t_10, 1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16810770915, t_8, t_7->len);
((S_fx_entities__Playing *)t_7->p)[t_8] = t_11;
tn_arr * t_12 = v1->f8;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16810770916, t_13, t_12->len);
int32_t t_14 = ((S_fx_entities__Playing *)t_12->p)[t_13].f1;
if ((t_14 != 0)) {
tn_arr * t_15 = v0->f1;
int64_t t_16 = (int64_t)4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16810770916, t_16, t_15->len);
int64_t t_17 = ((int64_t *)t_15->p)[t_16];
((int64_t *)t_15->p)[t_16] = (t_17 + INT64_C(1));
}
} else {
S_vectors_Vec t_18 = v1->f4;
S_vectors_Vec t_19 = v1->f5;
f__put_fx_entities(v0, v2, t_18, t_19);
int32_t t_20 = v4.f1;
if ((t_20 == 1)) {
tn_arr * t_21 = v0->f14;
int64_t t_22 = (int64_t)6;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16810770920, t_22, t_21->len);
((float *)t_21->p)[t_22] = (1.0f);
int64_t t_23 = v4.f0;
int64_t t_24 = f__ask_fx_entities(v0, 4, INT64_C(1), t_23);
} else {
int64_t t_25 = v4.f0;
int64_t t_26 = f__ask_fx_entities(v0, 6, t_25, INT64_C(0));
}
}
}
}
static S_fx_entities__Thing * f__new_thing(S_fx_entities_Effects * v0, int64_t v1) {
S_vectors_Vec v2;
S_fx_entities__Thing * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f12;
int32_t t_2 = t_1->len;
if ((t_2 == 0)) {
S_vectors_Vec t_3 = f_vec_vectors((0.0f), (0.0f), (0.0f));
v2 = t_3;
tn_arr * t_4 = v0->f12;
tn_arr * t_5 = tn_arr_new_in(ks, 0, sizeof(S_fx_entities__Playing), 16810770929);
S_fx_entities__Thing * t_6 = tn_alloc_in(ks, sizeof(S_fx_entities__Thing));
t_6->f0 = v1;
t_6->f1 = INT64_C(0);
t_6->f2 = (-1);
t_6->f3 = 1;
t_6->f4 = v2;
t_6->f5 = v2;
t_6->f6 = (0.0f);
t_6->f7 = (-1.0f);
t_6->f8 = t_5;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 8, ks);
#else
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
#endif
((S_fx_entities__Thing * *)t_4->p)[t_4->len++] = t_6;
}
tn_arr * t_7 = v0->f12;
if (__builtin_expect(t_7->len == 0, 0)) tn_panic(4, 16810770931, 0, 0);
S_fx_entities__Thing * t_8 = ((S_fx_entities__Thing * *)t_7->p)[--t_7->len];
v3 = t_8;
v3->f0 = v1;
tn_map * t_9 = v0->f13;
tn_arr * t_10 = v0->f11;
int32_t t_11 = t_10->len;
*(int32_t *)tn_map_put_in(t_9, (int64_t)v1, 0, ks) = t_11;
tn_arr * t_12 = v0->f11;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_12->len == t_12->cap, 0)) tn_grow_in(t_12, 8, ks);
#else
if (__builtin_expect(t_12->len == t_12->cap, 0)) tn_grow_in(t_12, 4, ks);
#endif
((S_fx_entities__Thing * *)t_12->p)[t_12->len++] = v3;
return v3;
}
static inline uint8_t f__is_on_fx_entities(S_fx_entities_Effects * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)12;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810770938, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)11;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810770938, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 > INT64_C(0));
}
return t_4;
}
static void f_show_fx_entities(S_fx_entities_Effects * v0, int64_t v1, int32_t v2, S_vectors_Vec v3, S_vectors_Vec v4, float v5, uint8_t v6) {
int32_t v7;
uint8_t v8;
S_fx_entities__Thing * v9;
float v10;
int32_t v11;
float v12;
tn_arr * v13;
int32_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f__is_on_fx_entities(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
t_2 = (v2 < 0);
}
if (t_2) {
return;
}
tn_map * t_3 = v0->f13;
int32_t *p_4 = tn_map_find(t_3, (int64_t)v1, 0);
int32_t t_5 = p_4 ? *p_4 : (-1);
v7 = t_5;
v8 = (v7 < 0);
S_fx_entities__Thing * t_6;
uint8_t t_7 = v8;
switch (t_7) {
case INT64_C(1):
{
tn_ks = ks; tn_ksd = 0;
S_fx_entities__Thing * t_8 = f__new_thing(v0, v1);
t_6 = t_8;
break;
}
default: {
tn_arr * t_9 = v0->f11;
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16810770945, t_10, t_9->len);
S_fx_entities__Thing * t_11 = ((S_fx_entities__Thing * *)t_9->p)[t_10];
t_6 = t_11;
break;
}
}
v9 = t_6;
tn_arr * t_12 = v0->f16;
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16810770946, t_13, t_12->len);
float t_14 = ((float *)t_12->p)[t_13];
v10 = t_14;
uint8_t t_15 = v8;
if (!t_15) {
int32_t t_16 = v9->f2;
t_15 = (t_16 != v2);
}
if (t_15) {
if ((!v8)) {
tn_ks = ks; tn_ksd = 0;
f__stop_all(v0, v9, 1);
}
v9->f2 = v2;
for (;;) {
tn_arr * t_17 = v9->f8;
int32_t t_18 = t_17->len;
if (!(t_18 > 0)) break;
tn_arr * t_19 = v9->f8;
if (__builtin_expect(t_19->len == 0, 0)) tn_panic(4, 16810770950, 0, 0);
S_fx_entities__Playing t_20 = ((S_fx_entities__Playing *)t_19->p)[--t_19->len];
}


tn_arr * t_21 = v0->f8;
int64_t t_22 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16810770951, t_22, t_21->len);
S_fx_entities_Meaning * t_23 = ((S_fx_entities_Meaning * *)t_21->p)[t_22];
tn_arr * t_24 = t_23->f0;
tn_arr * t_25 = t_24;
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) {
v11 = ((int32_t *)t_25->p)[it_25];
tn_arr * t_26 = v9->f8;
S_fx_entities__Playing t_27 = f__nothing_fx_entities();
if (__builtin_expect(t_26->len == t_26->cap, 0)) tn_grow_in(t_26, sizeof(S_fx_entities__Playing), ks);
((S_fx_entities__Playing *)t_26->p)[t_26->len++] = t_27;
}


v9->f3 = v6;
v9->f6 = (0.0f);
uint8_t t_28 = v8;
if (t_28) {
t_28 = v6;
}
uint8_t t_29 = t_28;
if (t_29) {
tn_arr * t_30 = v0->f1;
int64_t t_31 = (int64_t)15;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16810770954, t_31, t_30->len);
int64_t t_32 = ((int64_t *)t_30->p)[t_31];
t_29 = (t_32 == INT64_C(0));
}
if (t_29) {
static const struct { int32_t len; char d[8]; } s_33 = { 7, { 115,112,97,119,110,101,100,0 } };
tn_ks = ks; tn_ksd = 0;
f__play_fx_entities(v0, v2, ((tn_str *)&s_33), v3, v4);
tn_arr * t_34 = v0->f1;
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16810770956, t_35, t_34->len);
int64_t t_36 = ((int64_t *)t_34->p)[t_35];
((int64_t *)t_34->p)[t_35] = (t_36 + INT64_C(1));
}
} else {
if (((uint8_t)tn_lt_f32((0.0f), v10))) {
S_vectors_Vec t_37 = v9->f4;
S_vectors_Vec t_38 = f___vectors_n(v3, t_37);
float t_39 = f__length_fx_entities(t_38);
v12 = (t_39 / v10);
float t_40;
uint8_t t_41 = f__is_finite_fx_entities(v12);
uint8_t t_42 = t_41;
switch (t_42) {
case INT64_C(1):
{
float t_43 = v9->f6;
t_40 = ((t_43 * (0.6f)) + (v12 * (0.4f)));
break;
}
default: {
t_40 = (0.0f);
break;
}
}
v9->f6 = t_40;
}
}
v9->f4 = v3;
v9->f5 = v4;
v9->f7 = v5;
tn_arr * t_44 = v0->f1;
int64_t t_45 = (int64_t)13;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 16810770965, t_45, t_44->len);
int64_t t_46 = ((int64_t *)t_44->p)[t_45];
v9->f1 = t_46;
uint8_t t_47 = v9->f3;
uint8_t t_48 = t_47;
if (t_48) {
t_48 = (!v6);
}
if (t_48) {
tn_ks = ks; tn_ksd = 0;
f__die(v0, v9, v3, v4);
}
v9->f3 = v6;
tn_arr * t_49 = v0->f8;
int64_t t_50 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16810770968, t_50, t_49->len);
S_fx_entities_Meaning * t_51 = ((S_fx_entities_Meaning * *)t_49->p)[t_50];
tn_arr * t_52 = t_51->f0;
v13 = t_52;
int32_t t_53 = v13->len;
int32_t t_54 = t_53;
tn_side sv0; tn_side_enter(&sv0);
char *m_55 = tn_mark();
int64_t dr_56 = tn_del_in();
{
for (v14 = 0; v14 < t_54; v14++) { tn_release(m_55); tn_del_round(dr_56);
tn_arr * t_57 = v0->f5;
int64_t t_58 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v13->len, 0)) tn_panic(1, 16810770969, t_58, v13->len);
int32_t t_59 = ((int32_t *)v13->p)[t_58];
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16810770969, t_60, t_57->len);
S_fx_entities_Binding * t_61 = ((S_fx_entities_Binding * *)t_57->p)[t_60];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__follow_fx_entities(v0, v9, t_61, v14);
}
tn_release(m_55); tn_del_round(dr_56);
}
tn_side_exit(&sv0); tn_del_out(dr_56);
}
static void f_end_fx_entities(S_fx_entities_Effects * v0) {
int32_t v1;
int32_t v2;
S_fx_entities__Thing * v3;
int64_t v4;
S_fx_entities__Thing * v5;
S_fx_entities__Playing v6;
S_fx_entities_Effects * v7;
S_fx_entities__Thing * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v1 = 0;
tn_arr * t_1 = v0->f11;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5);
tn_arr * t_6 = v0->f11;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16810770976, t_7, t_6->len);
S_fx_entities__Thing * t_8 = ((S_fx_entities__Thing * *)t_6->p)[t_7];
v3 = t_8;
int64_t t_9 = v3->f1;
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)13;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16810770977, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
if ((t_9 != t_12)) {
uint8_t t_13 = v3->f3;
if (t_13) {
int32_t t_14 = v3->f2;
static const struct { int32_t len; char d[10]; } s_15 = { 9, { 100,101,115,112,97,119,110,101,100,0 } };
S_vectors_Vec t_16 = v3->f4;
S_vectors_Vec t_17 = v3->f5;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__play_fx_entities(v0, t_14, ((tn_str *)&s_15), t_16, t_17);
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16810770980, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
((int64_t *)t_18->p)[t_19] = (t_20 + INT64_C(1));
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__stop_all(v0, v3, 0);
tn_map * t_21 = v0->f13;
int64_t t_22 = v3->f0;
tn_map_del(t_21, (int64_t)t_22, 0);
tn_arr * t_23 = v0->f12;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, 4, (ks ? ks : &sv0));
#endif
((S_fx_entities__Thing * *)t_23->p)[t_23->len++] = v3;
continue;
}
if ((v1 != v2)) {
tn_arr * t_24 = v0->f11;
int64_t t_25 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16810770987, t_25, t_24->len);
((S_fx_entities__Thing * *)t_24->p)[t_25] = v3;
tn_map * t_26 = v0->f13;
int64_t t_27 = v3->f0;
*(int32_t *)tn_map_put_in(t_26, (int64_t)t_27, 0, (ks ? ks : &sv0)) = v1;
}
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_28), 0)) tn_panic(217, 16810770990, 0, 0);
v1 = t_28;
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
for (;;) {
tn_arr * t_29 = v0->f11;
int32_t t_30 = t_29->len;
if (!(t_30 > v1)) break;
tn_arr * t_31 = v0->f11;
if (__builtin_expect(t_31->len == 0, 0)) tn_panic(4, 16810770992, 0, 0);
S_fx_entities__Thing * t_32 = ((S_fx_entities__Thing * *)t_31->p)[--t_31->len];
}


v4 = INT64_C(0);
tn_arr * t_33 = v0->f11;
tn_arr * t_34 = t_33;
int32_t t_35 = t_34->len;
for (int64_t it_34 = 0; it_34 < t_35; it_34++) {
v5 = ((S_fx_entities__Thing * *)t_34->p)[it_34];
tn_arr * t_36 = v5->f8;
tn_arr * t_37 = t_36;
int32_t t_38 = t_37->len;
for (int64_t it_37 = 0; it_37 < t_38; it_37++) {
v6 = ((S_fx_entities__Playing *)t_37->p)[it_37];
int32_t t_39 = v6.f1;
if ((t_39 != 0)) {
v4 = (v4 + INT64_C(1));
}
}


}


tn_arr * t_40 = v0->f1;
int64_t t_41 = (int64_t)9;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16810770997, t_41, t_40->len);
((int64_t *)t_40->p)[t_41] = ((int64_t)v1);
tn_arr * t_42 = v0->f1;
int64_t t_43 = (int64_t)10;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16810770998, t_43, t_42->len);
((int64_t *)t_42->p)[t_43] = v4;
}
static void f_reset_fx_entities(S_fx_entities_Effects * v0, uint8_t v1) {
S_fx_entities__Thing * v2;
S_fx_entities_Effects * v3;
S_fx_entities__Thing * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f11;
tn_arr * t_2 = t_1;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v2 = ((S_fx_entities__Thing * *)t_2->p)[it_2];
tn_ks = ks; tn_ksd = 0;
f__stop_all(v0, v2, v1);
tn_map * t_3 = v0->f13;
int64_t t_4 = v2->f0;
tn_map_del(t_3, (int64_t)t_4, 0);
tn_arr * t_5 = v0->f12;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_5->len == t_5->cap, 0)) tn_grow_in(t_5, 8, ks);
#else
if (__builtin_expect(t_5->len == t_5->cap, 0)) tn_grow_in(t_5, 4, ks);
#endif
((S_fx_entities__Thing * *)t_5->p)[t_5->len++] = v2;
}


for (;;) {
tn_arr * t_6 = v0->f11;
int32_t t_7 = t_6->len;
if (!(t_7 > 0)) break;
tn_arr * t_8 = v0->f11;
if (__builtin_expect(t_8->len == 0, 0)) tn_panic(4, 16810771011, 0, 0);
S_fx_entities__Thing * t_9 = ((S_fx_entities__Thing * *)t_8->p)[--t_8->len];
}


}
static tn_str * f__text_fx_entities(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(v1, &(uint8_t){ 0 }, 1, 5174, 16810771017);
v2 = t_1;
if ((v1 > 0)) {
void * t_2 = f__byte_at_fx_entities(v2, INT64_C(0));
f__bring_fx_entities(t_2, v0, ((int64_t)v1));
}
tn_str * t_3 = tn_str_bytes(v2);
return t_3;
}
static tn_arr * f__pose_at_fx_entities(void * v0) {
tn_arr * v1;
tn_arr * t_1 = tn_del_arr_fill(6, &(float){ (0.0f) }, 4, 5182, 16810771023);
v1 = t_1;
void * t_2 = f__float_at_fx_entities(v1, INT64_C(0));
f__bring_fx_entities(t_2, v0, INT64_C(24));
return v1;
}
static void f__read_text(S_fx_entities_Effects * v0, int32_t v1, void * v2, tn_str * v3) {
tn_arr * v4;
S_game_rows_Doc * v5;
tn_str * v6;
tn_arr * v7;
tn_arr * t_1 = tn_del_arr_fill(v1, &(uint8_t){ 0 }, 1, 5174, 16810771030);
v4 = t_1;
if ((v1 > 0)) {
void * t_2 = f__byte_at_fx_entities(v4, INT64_C(0));
f__bring_fx_entities(t_2, v2, ((int64_t)v1));
}
tn_enum * t_3 = f_open_game_rows(v4);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_afaa0ee1 *)t_4)->f0;
#else
v5 = ((V_a6654ce4 *)t_4)->f0;
#endif
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
v6 = ((tn_str *)&s_5);
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s_6)))) {
tn_str * t_7 = f_read_fx_entities(v0, v5);
v6 = t_7;
} else {
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 10,0 } };
tn_arr * t_9 = tn_split(v3, ((tn_str *)&s_8), 16810771035);
v7 = t_9;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v7->len, 0)) tn_panic(1, 16810771036, t_10, v7->len);
tn_str * t_11 = ((tn_str * *)v7->p)[t_10];
int64_t t_12 = (int64_t)1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v7->len, 0)) tn_panic(1, 16810771036, t_12, v7->len);
tn_str * t_13 = ((tn_str * *)v7->p)[t_12];
tn_str * t_14 = f_read_list(v0, v5, t_11, t_13);
v6 = t_14;
}
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v6, ((tn_str *)&s_15)))) {
f__tell_fx_entities(v0, 0, INT64_C(0), v6);
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
static void f__cue_fx_entities(S_fx_entities_Effects * v0, int32_t v1, tn_str * v2, S_vectors_Vec v3, S_vectors_Vec v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810771043, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
tn_ks = ks; tn_ksd = 0;
f__play_fx_entities(v0, v1, v2, v3, v4);
}
static void f__cue_of(S_fx_entities_Effects * v0, int64_t v1, tn_str * v2, void * v3) {
int32_t v4;
S_fx_entities__Thing * v5;
S_vectors_Vec v6;
S_vectors_Vec v7;
tn_arr * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f__is_on_fx_entities(v0);
if ((!t_1)) {
return;
}
tn_map * t_2 = v0->f13;
int32_t *p_3 = tn_map_find(t_2, (int64_t)v1, 0);
int32_t t_4 = p_3 ? *p_3 : (-1);
v4 = t_4;
if ((v4 >= 0)) {
tn_arr * t_5 = v0->f11;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16810771051, t_6, t_5->len);
S_fx_entities__Thing * t_7 = ((S_fx_entities__Thing * *)t_5->p)[t_6];
v5 = t_7;
S_vectors_Vec t_8 = v5->f4;
v6 = t_8;
S_vectors_Vec t_9 = v5->f5;
v7 = t_9;
int64_t t_10 = f_address_gpu(v3);
if ((t_10 != INT64_C(0))) {
tn_arr * t_11 = f__pose_at_fx_entities(v3);
v8 = t_11;
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v8->len, 0)) tn_panic(1, 16810771056, t_12, v8->len);
float t_13 = ((float *)v8->p)[t_12];
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v8->len, 0)) tn_panic(1, 16810771056, t_14, v8->len);
float t_15 = ((float *)v8->p)[t_14];
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v8->len, 0)) tn_panic(1, 16810771056, t_16, v8->len);
float t_17 = ((float *)v8->p)[t_16];
S_vectors_Vec t_18 = f_vec_vectors(t_13, t_15, t_17);
v6 = t_18;
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v8->len, 0)) tn_panic(1, 16810771057, t_19, v8->len);
float t_20 = ((float *)v8->p)[t_19];
int64_t t_21 = (int64_t)4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v8->len, 0)) tn_panic(1, 16810771057, t_21, v8->len);
float t_22 = ((float *)v8->p)[t_21];
int64_t t_23 = (int64_t)5;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v8->len, 0)) tn_panic(1, 16810771057, t_23, v8->len);
float t_24 = ((float *)v8->p)[t_23];
S_vectors_Vec t_25 = f_vec_vectors(t_20, t_22, t_24);
v7 = t_25;
}
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 100,105,101,100,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_26)))) {
uint8_t t_27 = v5->f3;
if (t_27) {
tn_ks = ks; tn_ksd = 0;
f__die(v0, v5, v6, v7);
}
v5->f3 = 0;
} else {
int32_t t_28 = v5->f2;
tn_ks = ks; tn_ksd = 0;
f__cue_fx_entities(v0, t_28, v2, v6, v7);
}
}
}
static void f__configure(S_fx_entities_Effects * v0, uint8_t v1, uint8_t v2, void * v3) {
int64_t t_1 = f_address_gpu(v3);
if ((t_1 != INT64_C(0))) {
tn_arr * t_2 = v0->f1;
void * t_3 = f__long_at_fx_entities(t_2, INT64_C(0));
f__bring_fx_entities(t_3, v3, (INT64_C(8) * (INT64_C(10) + INT64_C(1))));
}
int64_t t_4 = f_address_gpu(v3);
if ((t_4 != INT64_C(0))) {
tn_arr * t_5 = v0->f1;
void * t_6 = f__long_at_fx_entities(t_5, (INT64_C(8) * INT64_C(13)));
int64_t t_7 = f_address_gpu(v3);
void * t_8 = f_pointer_gpu((t_7 + (INT64_C(8) * INT64_C(13))));
f__bring_fx_entities(t_6, t_8, INT64_C(24));
}
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)16;
int64_t t_11 = f_yes_gpu(v1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16810771070, t_10, t_9->len);
((int64_t *)t_9->p)[t_10] = t_11;
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)12;
int64_t t_14 = f_yes_gpu(v2);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16810771071, t_13, t_12->len);
((int64_t *)t_12->p)[t_13] = t_14;
}
static void f__begin_fx_entities(S_fx_entities_Effects * v0, float v1) {
tn_arr * t_1 = v0->f16;
int64_t t_2 = (int64_t)0;
float t_3;
uint8_t t_4 = ((uint8_t)tn_lt_f32((0.0f), v1));
if (t_4) {
uint8_t t_5 = f__is_finite_fx_entities(v1);
t_4 = t_5;
}
uint8_t t_6 = t_4;
switch (t_6) {
case INT64_C(1):
{
float t_7 = tn_min_f32(v1, (0.25f));
t_3 = t_7;
break;
}
default: {
t_3 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16810771075, t_2, t_1->len);
((float *)t_1->p)[t_2] = t_3;
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)13;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16810771076, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
((int64_t *)t_8->p)[t_9] = (t_10 + INT64_C(1));
tn_arr * t_11 = v0->f1;
int64_t t_12 = (int64_t)15;
tn_arr * t_13 = v0->f1;
int64_t t_14 = (int64_t)16;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16810771077, t_14, t_13->len);
int64_t t_15 = ((int64_t *)t_13->p)[t_14];
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16810771077, t_12, t_11->len);
((int64_t *)t_11->p)[t_12] = t_15;
tn_arr * t_16 = v0->f1;
int64_t t_17 = (int64_t)16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16810771078, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = INT64_C(0);
}
static inline int64_t f_operate_fx_entities(S_fx_entities_Effects * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5, int32_t v6) {
tn_str * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
tn_arr * t_2 = v0->f1;
void * t_3 = f__long_at_fx_entities(t_2, INT64_C(0));
int64_t t_4 = f_address_gpu(t_3);
return t_4;
break;
}
case INT64_C(1):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810771085, v2, 4);
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
f__read_text(v0, ((int32_t)v2), v4, ((tn_str *)&s_5));
break;
}
case INT64_C(2):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810771086, v2, 4);
tn_str * t_6 = f__text_fx_entities(v5, v6);
f__read_text(v0, ((int32_t)v2), v4, t_6);
break;
}
case INT64_C(3):
{
tn_arr * t_7 = f_effect_names(v0);
tn_arr * t_8 = t_7;
int32_t t_9 = t_8->len;
for (int64_t it_8 = 0; it_8 < t_9; it_8++) {
v7 = ((tn_str * *)t_8->p)[it_8];
f__tell_fx_entities(v0, 0, INT64_C(0), v7);
}


break;
}
case INT64_C(4):
{
v8 = (-1);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v9 = 0; v9 < 1; v9++) { tn_release(m_10); tn_del_round(dr_11);
tn_map * t_12 = v0->f9;
tn_str * t_13 = f__text_fx_entities(v5, v6);
int32_t *p_14 = tn_map_find(t_12, (int64_t)t_13, 1);
int32_t t_15 = p_14 ? *p_14 : (-1);
v8 = t_15;
}
tn_release(m_10); tn_del_round(dr_11);
}
 tn_del_out(dr_11);
int64_t t_16;
uint8_t t_17 = (v8 >= 0);
switch (t_17) {
case INT64_C(1):
{
t_16 = ((int64_t)v8);
break;
}
default: {
tn_str * t_18 = f__text_fx_entities(v5, v6);
int32_t t_19 = f_meaning_of(v0, t_18);
t_16 = ((int64_t)t_19);
break;
}
}
return t_16;
break;
}
case INT64_C(5):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810771093, v2, 4);
f__tell_bindings(v0, ((int32_t)v2));
break;
}
case INT64_C(6):
{
f__configure(v0, (v2 != INT64_C(0)), (v3 != INT64_C(0)), v4);
break;
}
case INT64_C(7):
{
float t_20 = f_number_gpu(v2);
f__begin_fx_entities(v0, t_20);
break;
}
case INT64_C(8):
{
f__show_at(v0, v2, v3, v4);
break;
}
case INT64_C(9):
{
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
{
for (v10 = 0; v10 < 1; v10++) { tn_release(m_21); tn_del_round(dr_22);
tn_str * t_23 = f__text_fx_entities(v5, v6);
tn_ks = &sv0; tn_ksd = 0;
f__cue_of(v0, v2, t_23, v4);
}
tn_release(m_21); tn_del_round(dr_22);
}
tn_side_exit(&sv0); tn_del_out(dr_22);
break;
}
case INT64_C(10):
{
tn_side sv1; tn_side_enter(&sv1);
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
{
for (v11 = 0; v11 < 1; v11++) { tn_release(m_24); tn_del_round(dr_25);
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16810771098, v2, 4);
tn_str * t_26 = f__text_fx_entities(v5, v6);
tn_ks = &sv1; tn_ksd = 0;
f__cue_at(v0, ((int32_t)v2), t_26, v4);
}
tn_release(m_24); tn_del_round(dr_25);
}
tn_side_exit(&sv1); tn_del_out(dr_25);
break;
}
case INT64_C(11):
{
int64_t t_27 = f__give_pose(v0, v2, v4);
return t_27;
break;
}
case INT64_C(12):
{
tn_map * t_28 = v0->f13;
int32_t *p_29 = tn_map_find(t_28, (int64_t)v2, 0);
int32_t t_30 = p_29 ? *p_29 : (-1);
int64_t t_31 = f_yes_gpu((t_30 >= 0));
return t_31;
break;
}
case INT64_C(13):
{
f_end_fx_entities(v0);
break;
}
case INT64_C(14):
{
f_reset_fx_entities(v0, (v2 != INT64_C(0)));
break;
}
default: __builtin_unreachable();
}
return INT64_C(0);
}
static void f__cue_at(S_fx_entities_Effects * v0, int32_t v1, tn_str * v2, void * v3) {
tn_arr * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f__is_on_fx_entities(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
t_2 = (v1 < 0);
}
if (t_2) {
return;
}
tn_arr * t_3 = f__pose_at_fx_entities(v3);
v4 = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771110, t_4, v4->len);
float t_5 = ((float *)v4->p)[t_4];
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771110, t_6, v4->len);
float t_7 = ((float *)v4->p)[t_6];
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771110, t_8, v4->len);
float t_9 = ((float *)v4->p)[t_8];
S_vectors_Vec t_10 = f_vec_vectors(t_5, t_7, t_9);
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771110, t_11, v4->len);
float t_12 = ((float *)v4->p)[t_11];
int64_t t_13 = (int64_t)4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771110, t_13, v4->len);
float t_14 = ((float *)v4->p)[t_13];
int64_t t_15 = (int64_t)5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771110, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
S_vectors_Vec t_17 = f_vec_vectors(t_12, t_14, t_16);
tn_ks = ks; tn_ksd = 0;
f__cue_fx_entities(v0, v1, v2, t_10, t_17);
}
static void f__show_at(S_fx_entities_Effects * v0, int64_t v1, int64_t v2, void * v3) {
tn_arr * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f15;
v4 = t_1;
void * t_2 = f__float_at_fx_entities(v4, INT64_C(0));
f__bring_fx_entities(t_2, v3, INT64_C(28));
int64_t t_3 = (v2 & INT64_C(4294967295));
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16810771117, t_3, 4);
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771117, t_4, v4->len);
float t_5 = ((float *)v4->p)[t_4];
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771117, t_6, v4->len);
float t_7 = ((float *)v4->p)[t_6];
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771117, t_8, v4->len);
float t_9 = ((float *)v4->p)[t_8];
S_vectors_Vec t_10 = f_vec_vectors(t_5, t_7, t_9);
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771117, t_11, v4->len);
float t_12 = ((float *)v4->p)[t_11];
int64_t t_13 = (int64_t)4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771117, t_13, v4->len);
float t_14 = ((float *)v4->p)[t_13];
int64_t t_15 = (int64_t)5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771117, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
S_vectors_Vec t_17 = f_vec_vectors(t_12, t_14, t_16);
int64_t t_18 = (int64_t)6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v4->len, 0)) tn_panic(1, 16810771117, t_18, v4->len);
float t_19 = ((float *)v4->p)[t_18];
tn_ks = ks; tn_ksd = 0;
f_show_fx_entities(v0, v1, (((int32_t)t_3) - 1), t_10, t_17, t_19, ((v2 >> (32 & 63)) != INT64_C(0)));
}
static inline int64_t f__give_pose(S_fx_entities_Effects * v0, int64_t v1, void * v2) {
int32_t v3;
S_fx_entities__Thing * v4;
tn_map * t_1 = v0->f13;
int32_t *p_2 = tn_map_find(t_1, (int64_t)v1, 0);
int32_t t_3 = p_2 ? *p_2 : (-1);
v3 = t_3;
if ((v3 < 0)) {
return INT64_C(0);
}
tn_arr * t_4 = v0->f11;
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16810771123, t_5, t_4->len);
S_fx_entities__Thing * t_6 = ((S_fx_entities__Thing * *)t_4->p)[t_5];
v4 = t_6;
S_vectors_Vec t_7 = v4->f4;
S_vectors_Vec t_8 = v4->f5;
f__set_pose(v0, t_7, t_8, (0.0f));
tn_arr * t_9 = v0->f14;
void * t_10 = f__float_at_fx_entities(t_9, INT64_C(0));
f__bring_fx_entities(v2, t_10, INT64_C(24));
return INT64_C(1);
}
static inline uint64_t f_f32_bits_core(double v0) { return x_fdg_encoding_f32_bits(v0); }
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
static inline S_asset_fields_Fields * f_fields_asset_fields(S_game_rows_Doc * v0) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5179, 21256732682);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5179, 21256732682);
S_asset_fields_Fields * t_3 = tn_alloc(sizeof(S_asset_fields_Fields));
t_3->f0 = v0;
t_3->f1 = t_1;
t_3->f2 = t_2;
t_3->f3 = 0;
t_3->f4 = (-1);
t_3->f5 = 0;
return t_3;
}
static inline uint8_t f_enter(S_asset_fields_Fields * v0, S_game_rows_At v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v0->f3 = 0;
v0->f4 = (-1);
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
if ((t_2 != 5)) {
return 1;
}
S_game_rows_Doc * t_3 = v0->f0;
tn_arr * t_4 = t_3->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 21256732691, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f3;
v3 = t_7;
for (;;) {
tn_arr * t_8 = v0->f1;
int32_t t_9 = t_8->len;
if (!(t_9 < v3)) break;
tn_arr * t_10 = v0->f1;
tn_del_alive(t_10, 0, 21256732693);
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow_in(t_10, 4, ks);
((int32_t *)t_10->p)[t_10->len++] = 0;
tn_arr * t_11 = v0->f2;
tn_del_alive(t_11, 0, 21256732694);
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow_in(t_11, 4, ks);
((int32_t *)t_11->p)[t_11->len++] = 0;
}


v0->f3 = v3;
int32_t t_12 = v2->len;
v4 = t_12;
S_game_rows_Doc * t_13 = v0->f0;
tn_arr * t_14 = t_13->f2;
v5 = t_14;
int32_t t_15 = v1.f0;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 21256732699, 0, 0);
v6 = t_16;
v7 = 0;
int32_t t_17 = v3;
int64_t l_18 = v5->len; void *d_18 = (void *)v5->p;
int64_t l_19 = v2->len; void *d_19 = (void *)v2->p;
{
for (v8 = 0; v8 < t_17; v8++) {
v9 = 0;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_18, 0)) tn_panic(1, 21256732703, t_20, l_18);
int32_t t_21 = ((S_game_data_TextSpot *)d_18)[t_20].f2;
int64_t t_22 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_18, 0)) tn_panic(1, 21256732703, t_22, l_18);
int32_t t_23 = ((S_game_data_TextSpot *)d_18)[t_22].f1;
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(t_21, t_23, &t_24), 0)) tn_panic(217, 21256732703, 0, 0);
v10 = t_24;
for (;;) {
uint8_t t_25 = (v9 < v4);
if (t_25) {
int64_t t_26 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_19, 0)) tn_panic(1, 21256732704, t_26, l_19);
tn_str * t_27 = ((tn_str * *)d_19)[t_26];
int32_t t_28 = t_27->len;
uint8_t t_29 = (t_28 != v10);
if (!t_29) {
S_game_rows_Doc * t_30 = v0->f0;
int64_t t_31 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_19, 0)) tn_panic(1, 21256732704, t_31, l_19);
tn_str * t_32 = ((tn_str * *)d_19)[t_31];
uint8_t t_33 = f_says_game_rows(t_30, v6, t_32);
t_29 = (!t_33);
}
t_25 = t_29;
}
if (!t_25) break;
v9 = (v9 + 1);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_34), 0)) tn_panic(217, 21256732706, 0, 0);
v7 = t_34;
if ((v7 == v4)) {
v7 = 0;
}
}


uint8_t t_35 = (v9 == v4);
if (t_35) {
int32_t t_36 = v0->f4;
t_35 = (t_36 < 0);
}
if (t_35) {
v0->f4 = v6;
}
tn_arr * t_37 = v0->f1;
int64_t t_38 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 21256732710, t_38, t_37->len);
((int32_t *)t_37->p)[t_38] = v6;
tn_arr * t_39 = v0->f2;
int64_t t_40 = (int64_t)v8;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_41), 0)) tn_panic(217, 21256732711, 0, 0);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 21256732711, t_40, t_39->len);
((int32_t *)t_39->p)[t_40] = t_41;
int32_t t_42;
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_43), 0)) tn_panic(217, 21256732712, 0, 0);
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_18, 0)) tn_panic(1, 21256732712, t_44, l_18);
int32_t t_45 = ((S_game_data_TextSpot *)d_18)[t_44].f0;
uint8_t t_46 = (t_45 < 4);
switch (t_46) {
case INT64_C(1):
{
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_47), 0)) tn_panic(217, 21256732712, 0, 0);
t_42 = t_47;
break;
}
default: {
S_game_rows_Doc * t_48 = v0->f0;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_49), 0)) tn_panic(217, 21256732712, 0, 0);
int32_t t_50 = f_after_game_rows(t_48, t_49);
t_42 = t_50;
break;
}
}
v6 = t_42;
}

}

int32_t t_51 = v0->f4;
return (t_51 < 0);
}
static tn_str * f_strange_asset_fields(S_asset_fields_Fields * v0) {
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = v0->f4;
tn_str * t_3 = f_text_of_game_rows(t_1, t_2);
return t_3;
}
static inline S_game_rows_At f_find_in_asset_fields(S_asset_fields_Fields * v0, tn_str * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
S_game_rows_Doc * t_1 = v0->f0;
tn_arr * t_2 = t_1->f2;
v2 = t_2;
int32_t t_3 = v1->len;
v3 = t_3;
int32_t t_4 = v0->f3;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
tn_arr *r_7 = v0->f1; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
tn_arr *r_8 = v0->f1; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
tn_arr *r_9 = v0->f1; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
tn_arr *r_10 = v0->f2; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_7) && tn_fits(INT64_C(0), 0, t_5, l_8) && tn_fits(INT64_C(0), 0, t_5, l_9) && tn_fits(INT64_C(0), 0, t_5, l_10), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_5; v4++) {
int32_t t_11 = ((int32_t *)d_7)[(int64_t)v4];
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_6, 0)) tn_panic(1, 21256732744, t_12, l_6);
int32_t t_13 = ((S_game_data_TextSpot *)d_6)[t_12].f2;
int32_t t_14 = ((int32_t *)d_8)[(int64_t)v4];
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 21256732744, t_15, l_6);
int32_t t_16 = ((S_game_data_TextSpot *)d_6)[t_15].f1;
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_13, t_16, &t_17), 0)) tn_panic(217, 21256732744, 0, 0);
uint8_t t_18 = (t_17 == v3);
if (t_18) {
S_game_rows_Doc * t_19 = v0->f0;
int32_t t_20 = ((int32_t *)d_9)[(int64_t)v4];
uint8_t t_21 = f_says_game_rows(t_19, t_20, v1);
t_18 = t_21;
}
if (t_18) {
int32_t t_22 = ((int32_t *)d_10)[(int64_t)v4];
return ((S_game_rows_At){ .f0 = t_22 });
}
}
} else {
for (v4 = 0; v4 < t_5; v4++) {
tn_arr * t_23 = v0->f1;
int64_t t_24 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 21256732744, t_24, t_23->len);
int32_t t_25 = ((int32_t *)t_23->p)[t_24];
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_6, 0)) tn_panic(1, 21256732744, t_26, l_6);
int32_t t_27 = ((S_game_data_TextSpot *)d_6)[t_26].f2;
tn_arr * t_28 = v0->f1;
int64_t t_29 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 21256732744, t_29, t_28->len);
int32_t t_30 = ((int32_t *)t_28->p)[t_29];
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_6, 0)) tn_panic(1, 21256732744, t_31, l_6);
int32_t t_32 = ((S_game_data_TextSpot *)d_6)[t_31].f1;
int32_t t_33; if (__builtin_expect(__builtin_sub_overflow(t_27, t_32, &t_33), 0)) tn_panic(217, 21256732744, 0, 0);
uint8_t t_34 = (t_33 == v3);
if (t_34) {
S_game_rows_Doc * t_35 = v0->f0;
tn_arr * t_36 = v0->f1;
int64_t t_37 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 21256732744, t_37, t_36->len);
int32_t t_38 = ((int32_t *)t_36->p)[t_37];
uint8_t t_39 = f_says_game_rows(t_35, t_38, v1);
t_34 = t_39;
}
if (t_34) {
tn_arr * t_40 = v0->f2;
int64_t t_41 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 21256732744, t_41, t_40->len);
int32_t t_42 = ((int32_t *)t_40->p)[t_41];
return ((S_game_rows_At){ .f0 = t_42 });
}
}

}

return ((S_game_rows_At){ .f0 = (-1) });
}
static tn_str * f_text_asset_fields(S_asset_fields_Fields * v0, tn_str * v1, tn_str * v2) {
S_game_rows_At v3;
S_game_rows_At t_1 = f_find_in_asset_fields(v0, v1);
v3 = t_1;
tn_str * t_2;
S_game_rows_Doc * t_3 = v0->f0;
int32_t t_4 = f_kind_of_game_rows(t_3, v3);
uint8_t t_5 = (t_4 == 3);
switch (t_5) {
case INT64_C(1):
{
S_game_rows_Doc * t_6 = v0->f0;
int32_t t_7 = v3.f0;
tn_str * t_8 = f_text_of_game_rows(t_6, t_7);
t_2 = t_8;
break;
}
default: {
t_2 = v2;
break;
}
}
return t_2;
}
static inline int32_t f_choice_asset_fields(S_asset_fields_Fields * v0, tn_str * v1, tn_arr * v2, int32_t v3) {
S_game_rows_At v4;
int32_t v5;
S_game_rows_At t_1 = f_find_in_asset_fields(v0, v1);
v4 = t_1;
S_game_rows_Doc * t_2 = v0->f0;
int32_t t_3 = f_kind_of_game_rows(t_2, v4);
if ((t_3 != 3)) {
return v3;
}
int32_t t_4 = v2->len;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_5; v5++) {
S_game_rows_Doc * t_7 = v0->f0;
int32_t t_8 = v4.f0;
tn_str * t_9 = ((tn_str * *)d_6)[(int64_t)v5];
uint8_t t_10 = f_says_game_rows(t_7, t_8, t_9);
if (t_10) {
return v5;
}
}
} else {
for (v5 = 0; v5 < t_5; v5++) {
S_game_rows_Doc * t_11 = v0->f0;
int32_t t_12 = v4.f0;
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_6, 0)) tn_panic(1, 21256732809, t_13, l_6);
tn_str * t_14 = ((tn_str * *)d_6)[t_13];
uint8_t t_15 = f_says_game_rows(t_11, t_12, t_14);
if (t_15) {
return v5;
}
}

}

return (-1);
}
static inline int64_t f_fx_entities_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5, int32_t v6) {
S_fx_entities_Effects * t_1 = *(S_fx_entities_Effects * *)((char *)v0 + 8);
int64_t t_2 = f_operate_fx_entities(t_1, v1, v2, v3, v4, v5, v6);
return t_2;
}
static tn_str * f_read_lambda_fx_entities(void * v0, tn_str * v1, S_game_rows_At v2) {
S_fx_entities__Reader * t_1 = *(S_fx_entities__Reader * *)((char *)v0 + 8);
tn_str * t_2 = f__read_rule(t_1, v1, v2);
return t_2;
}
static tn_str * f_read_list_lambda(void * v0, tn_str * v1, S_game_rows_At v2) {
S_fx_entities__Reader * t_1 = *(S_fx_entities__Reader * *)((char *)v0 + 8);
#if __SIZEOF_POINTER__ == 8
tn_str * t_2 = *(tn_str * *)((char *)v0 + 16);
#else
tn_str * t_2 = *(tn_str * *)((char *)v0 + 12);
#endif
tn_str * t_3 = tn_concat(t_2, v1);
tn_str * t_4 = f__read_inside(t_1, t_3, v2);
return t_4;
}
typedef uint8_t EntityDo;
enum { EntityDo_FACTS = 0, EntityDo_READ = 1, EntityDo_READ_LIST = 2, EntityDo_NAMES = 3, EntityDo_RESOLVE = 4, EntityDo_SHOW_BINDINGS = 5, EntityDo_CONFIGURE = 6, EntityDo_BEGIN = 7, EntityDo_SHOW = 8, EntityDo_CUE = 9, EntityDo_CUE_AT = 10, EntityDo_POSE = 11, EntityDo_KNOWS = 12, EntityDo_END = 13, EntityDo_RESET = 14 };
#ifndef FL_TYPE_fl_fn_EntityDo_long_long_ptr_ptr_int__long
#define FL_TYPE_fl_fn_EntityDo_long_long_ptr_ptr_int__long
typedef struct { int64_t (*fn)(void *ctx, EntityDo, int64_t, int64_t, void *, void *, int32_t); void *ctx; } fl_fn_EntityDo_long_long_ptr_ptr_int__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_EntityDo_long_long_ptr_ptr_int__long) == FL_ALIGNOF(void *));
#endif
fl_fn_EntityDo_long_long_ptr_ptr_int__long nemi_fdg_fx_entities(void *host);
static int64_t fl_shim_4858028e(void *ctx, EntityDo a0, int64_t a1, int64_t a2, void * a3, void * a4, int32_t a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *, void *, int32_t))*(void **)ctx)(ctx, (uint8_t)(a0), (int64_t)(a1), (int64_t)(a2), (void *)(a3), (void *)(a4), (int32_t)(a5));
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
__attribute__((visibility("default"))) fl_fn_EntityDo_long_long_ptr_ptr_int__long nemi_fdg_fx_entities(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_fx_entities_of(q0);
		tn_lib_ok();
		fl_fn_EntityDo_long_long_ptr_ptr_int__long r = (fl_fn_EntityDo_long_long_ptr_ptr_int__long){ fl_shim_4858028e, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_EntityDo_long_long_ptr_ptr_int__long r;
	memset(&r, 0, sizeof r);
	return r;
}
