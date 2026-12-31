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
typedef struct S_game_sounds_SoundWeapon S_game_sounds_SoundWeapon;
typedef struct S_game_sounds_SoundVoice S_game_sounds_SoundVoice;
typedef struct S_game_sounds_Bank S_game_sounds_Bank;
typedef struct S_game_sounds__Reader S_game_sounds__Reader;
typedef struct S_game_sounds__Kind S_game_sounds__Kind;
typedef struct S_game_sounds_SoundNews S_game_sounds_SoundNews;
typedef struct S_game_sounds_SoundAnswer S_game_sounds_SoundAnswer;
typedef struct S_game_sounds_SoundClicks S_game_sounds_SoundClicks;
typedef struct S_game_sounds_SoundEar S_game_sounds_SoundEar;
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
typedef struct S_view_fields_Block S_view_fields_Block;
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
struct S_game_sounds_SoundWeapon { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds_SoundWeapon) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundWeapon, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundWeapon, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundWeapon, f2) == 8, "layout");
_Static_assert(sizeof(struct S_game_sounds_SoundWeapon) == 12, "layout");
#endif
struct S_game_sounds_SoundVoice { double f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds_SoundVoice) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f10) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundVoice, f11) == 48, "layout");
_Static_assert(sizeof(struct S_game_sounds_SoundVoice) == 56, "layout");
#endif
struct S_game_sounds_SoundNews { int64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds_SoundNews) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundNews, f7) == 32, "layout");
_Static_assert(sizeof(struct S_game_sounds_SoundNews) == 40, "layout");
#endif
struct S_game_sounds_SoundAnswer { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds_SoundAnswer) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundAnswer, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundAnswer, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundAnswer, f2) == 8, "layout");
_Static_assert(sizeof(struct S_game_sounds_SoundAnswer) == 12, "layout");
#endif
struct S_game_sounds_SoundClicks { double f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds_SoundClicks) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundClicks, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundClicks, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundClicks, f2) == 12, "layout");
_Static_assert(sizeof(struct S_game_sounds_SoundClicks) == 16, "layout");
#endif
struct S_game_sounds_SoundEar { S_vec3 f0; S_vec3 f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds_SoundEar) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundEar, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundEar, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_SoundEar, f2) == 24, "layout");
_Static_assert(sizeof(struct S_game_sounds_SoundEar) == 28, "layout");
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
#endif
struct S_game_sounds_Bank { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds_Bank) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_Bank, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_Bank, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_Bank, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_Bank, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds_Bank, f4) == 32, "layout");
#endif
struct S_game_sounds__Reader { S_game_rows_Doc * f0; S_game_sounds_Bank * f1; void * f2; void * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds__Reader) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds__Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds__Reader, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds__Reader, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds__Reader, f3) == 24, "layout");
#endif
struct S_game_sounds__Kind { tn_str * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_sounds__Kind) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds__Kind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds__Kind, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_sounds__Kind, f2) == 16, "layout");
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
#define x_exp exp
static S_game_sounds_Bank * f__bank_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_str * f_cue(int32_t v0);
static tn_str * f_read_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7, void * v8);
static inline int32_t f_cue_for_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6);
static inline int32_t f_missing_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5);
static inline int32_t f_plain_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static inline S_game_sounds_SoundAnswer f_answer_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_game_sounds_SoundNews v5);
static inline int32_t f_alarm_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, float v6, double v7);
static inline int32_t f_order_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6);
static inline int32_t f_click_view_sounds(S_game_sounds_SoundVoice v0, tn_arr * v1, tn_arr * v2, double v3, int32_t v4);
static inline float f_cooled_view_sounds(float v0, double v1);
static inline float f_level_view_sounds(float v0);
static inline int32_t f_change_view_sounds(float v0, double v1, uint8_t v2);
static inline S_game_sounds_SoundEar f_ear_view_sounds(S_vec3 v0, S_vec3 v1, float v2);
static inline double f_exp(double v0);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_get_game_rows(S_game_rows_Object * v0, tn_str * v1);
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_cue_name(int32_t v0);
static inline int32_t f__cue_game_sounds(tn_str * v0);
static inline int32_t f__sound_game_sounds(S_game_sounds__Reader * v0, S_game_rows_At v1, tn_str * v2);
static inline int32_t f__place_game_sounds(tn_arr * v0, tn_str * v1);
static tn_arr * f__words_game_sounds(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_read_game_sounds(S_game_rows_Doc * v0, S_game_sounds_Bank * v1, void * v2, void * v3);
static void f__events_game_sounds(S_game_sounds__Reader * v0, S_game_rows_Object * v1, tn_arr * v2);
static void f__weapon(S_game_sounds__Reader * v0, S_game_rows_At v1, tn_str * v2, int32_t v3, uint8_t v4);
static void f__kind_game_sounds(S_game_sounds__Reader * v0, S_game_rows_Object * v1, S_game_sounds__Kind * v2, int32_t v3);
static void f__again_game_sounds(S_game_sounds__Reader * v0, S_game_rows_At v1, tn_str * v2, int32_t v3);
static inline double f__number_game_sounds(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f_cue_for_game_sounds(S_game_sounds_Bank * v0, int32_t v1, int32_t v2);
static inline int32_t f__or_game_sounds(int32_t v0, int32_t v1);
static inline int32_t f_missing_game_sounds(S_game_sounds_Bank * v0, int64_t v1);
static inline int32_t f_plain_game_sounds(S_game_sounds_Bank * v0, int32_t v1);
static inline S_game_sounds_SoundAnswer f__own_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1, int32_t v2, int32_t v3, int32_t v4);
static inline S_game_sounds_SoundAnswer f__world_game_sounds(int32_t v0);
static inline S_game_sounds_SoundAnswer f__ear_game_sounds(int32_t v0);
static inline int32_t f__index_game_sounds(int64_t v0, int32_t v1);
static inline S_game_sounds_SoundAnswer f_answer_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1);
static inline S_game_sounds_SoundAnswer f__answer_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1);
static inline S_game_sounds_SoundWeapon f__weapon_of(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1);
static inline int32_t f__ability_of(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1);
static inline int32_t f__struck_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1);
static inline int32_t f_alarm_game_sounds(S_game_sounds_Bank * v0, int32_t v1, float v2, double v3);
static inline int32_t f_order_game_sounds(S_game_sounds_Bank * v0, int32_t v1, int32_t v2);
static inline int32_t f_click_game_sounds(S_game_sounds_SoundVoice v0, tn_arr * v1, tn_arr * v2, double v3, int32_t v4);
static inline float f_cooled_game_sounds(float v0, double v1);
static inline float f_level_game_sounds(float v0);
static inline int32_t f_change_game_sounds(float v0, double v1, uint8_t v2);
static inline S_game_sounds_SoundEar f_ear_game_sounds(S_vec3 v0, S_vec3 v1, float v2);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static inline uint8_t f_is_object_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_text_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_is_number_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int64_t f__mark_view_fields(int32_t v0, int32_t v1);
static S_view_fields_Block * f_open_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f__is_view_fields(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static inline S_game_rows_At f_part_view_fields(S_view_fields_Block * v0, tn_str * v1);
static inline uint8_t f_has_view_fields(S_view_fields_Block * v0, tn_str * v1);
static tn_str * f_word_view_fields(S_view_fields_Block * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_flag_view_fields(S_view_fields_Block * v0, tn_str * v1, uint8_t v2);
static inline int64_t f_whole_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_game_sounds_Bank * f__bank_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
S_game_sounds_Bank * t_1 = tn_alloc(sizeof(S_game_sounds_Bank));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
t_1->f4 = v4;
return t_1;
}
static tn_str * f_cue(int32_t v0) {
tn_str * t_1 = f_cue_name(v0);
return t_1;
}
static tn_str * f_read_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7, void * v8) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v5;
t_1->f1 = v5;
t_1->f2 = v6;
S_game_sounds_Bank * t_2 = f__bank_view_sounds(v0, v1, v2, v3, v4);
tn_str * t_3 = f_read_game_sounds(t_1, t_2, v7, v8);
return t_3;
}
static inline int32_t f_cue_for_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6) {
S_game_sounds_Bank * t_1 = f__bank_view_sounds(v0, v1, v2, v3, v4);
int32_t t_2 = f_cue_for_game_sounds(t_1, v5, v6);
return t_2;
}
static inline int32_t f_missing_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5) {
S_game_sounds_Bank * t_1 = f__bank_view_sounds(v0, v1, v2, v3, v4);
int32_t t_2 = f_missing_game_sounds(t_1, v5);
return t_2;
}
static inline int32_t f_plain_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
S_game_sounds_Bank * t_1 = f__bank_view_sounds(v0, v1, v2, v3, v4);
int32_t t_2 = f_plain_game_sounds(t_1, v5);
return t_2;
}
static inline S_game_sounds_SoundAnswer f_answer_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_game_sounds_SoundNews v5) {
S_game_sounds_Bank * t_1 = f__bank_view_sounds(v0, v1, v2, v3, v4);
S_game_sounds_SoundAnswer t_2 = f_answer_game_sounds(t_1, v5);
return t_2;
}
static inline int32_t f_alarm_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, float v6, double v7) {
S_game_sounds_Bank * t_1 = f__bank_view_sounds(v0, v1, v2, v3, v4);
int32_t t_2 = f_alarm_game_sounds(t_1, v5, v6, v7);
return t_2;
}
static inline int32_t f_order_view_sounds(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6) {
S_game_sounds_Bank * t_1 = f__bank_view_sounds(v0, v1, v2, v3, v4);
int32_t t_2 = f_order_game_sounds(t_1, v5, v6);
return t_2;
}
static inline int32_t f_click_view_sounds(S_game_sounds_SoundVoice v0, tn_arr * v1, tn_arr * v2, double v3, int32_t v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_click_game_sounds(v0, v1, v2, v3, v4);
return t_1;
}
static inline float f_cooled_view_sounds(float v0, double v1) {
float t_1 = f_cooled_game_sounds(v0, v1);
return t_1;
}
static inline float f_level_view_sounds(float v0) {
float t_1 = f_level_game_sounds(v0);
return t_1;
}
static inline int32_t f_change_view_sounds(float v0, double v1, uint8_t v2) {
int32_t t_1 = f_change_game_sounds(v0, v1, v2);
return t_1;
}
static inline S_game_sounds_SoundEar f_ear_view_sounds(S_vec3 v0, S_vec3 v1, float v2) {
S_game_sounds_SoundEar t_1 = f_ear_game_sounds(v0, v1, v2);
return t_1;
}
static inline double f_exp(double v0) { return x_exp(v0); }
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
static inline tn_str * f_cue_name(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 >= 0);
if (t_2) {
t_2 = (v0 < 41);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
S_0globals * t_4 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_5 = t_4->f230;
int64_t t_6 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16944988177, t_6, t_5->len);
tn_str * t_7 = ((tn_str * *)t_5->p)[t_6];
t_1 = t_7;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 63,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
}
return t_1;
}
static inline int32_t f__cue_game_sounds(tn_str * v0) {
int32_t v1;
{
for (v1 = 0; v1 < 41; v1++) {
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f230;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16944988180, t_3, t_2->len);
tn_str * t_4 = ((tn_str * *)t_2->p)[t_3];
if (((uint8_t)tn_streq(t_4, v0))) {
return v1;
}
}

}

return (-1);
}
static inline int32_t f__sound_game_sounds(S_game_sounds__Reader * v0, S_game_rows_At v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int32_t t_1 = v1.f0;
uint8_t t_2 = (t_1 < 0);
if (!t_2) {
S_game_rows_Doc * t_3 = v0->f0;
int32_t t_4 = f_kind_of_game_rows(t_3, v1);
t_2 = (t_4 == 0);
}
if (t_2) {
return (-1);
}
S_game_rows_Doc * t_5 = v0->f0;
uint8_t t_6 = f_is_text_view_fields(t_5, v1);
if ((!t_6)) {
void * t_7 = v0->f3;
static const struct { int32_t len; char d[24]; } s_8 = { 23, { 58,32,101,120,112,101,99,116,101,100,32,97,32,115,111,117,110,100,32,110,97,109,101,0 } };
tn_str * t_9 = tn_concat(v2, ((tn_str *)&s_8));
((void (*)(void *, tn_str *))*(void **)t_7)(t_7, t_9);
return (-1);
}
S_game_rows_Doc * t_10 = v0->f0;
int32_t t_11 = v1.f0;
tn_str * t_12 = f_text_of_game_rows(t_10, t_11);
v3 = t_12;
void * t_13 = v0->f2;
int32_t t_14 = ((int32_t (*)(void *, tn_str *))*(void **)t_13)(t_13, v3);
v4 = t_14;
if ((v4 == (-1))) {
void * t_15 = v0->f3;
static const struct { int32_t len; char d[18]; } s_16 = { 17, { 58,32,117,110,107,110,111,119,110,32,115,111,117,110,100,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_17 = { 1, { 39,0 } };
tn_str * t_18 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_16), v3, ((tn_str *)&s_17) }, 4);
((void (*)(void *, tn_str *))*(void **)t_15)(t_15, t_18);
}
return v4;
}
static inline int32_t f__place_game_sounds(tn_arr * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
tn_str * t_4 = ((tn_str * *)d_3)[(int64_t)v2];
if (((uint8_t)tn_streq(t_4, v1))) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 16944988225, t_5, l_3);
tn_str * t_6 = ((tn_str * *)d_3)[t_5];
if (((uint8_t)tn_streq(t_6, v1))) {
return v2;
}
}

}

return (-1);
}
static tn_arr * f__words_game_sounds(S_game_rows_Doc * v0, S_game_rows_At v1) {
tn_arr * v2;
S_game_rows_At v3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 16944988230);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 16944988230);
#endif
v2 = t_1;
tn_arr * t_2 = f_list_of_game_rows(v0, v1);
tn_arr * t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((S_game_rows_At *)t_3->p)[it_3];
int32_t t_6 = v3.f0;
tn_str * t_7 = f_text_of_game_rows(v0, t_6);
tn_str * t_8 = tn_keep_str(t_7, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
return v2;
}
static tn_str * f_read_game_sounds(S_game_rows_Doc * v0, S_game_sounds_Bank * v1, void * v2, void * v3) {
tn_arr * v4;
S_game_rows_At v5;
S_game_sounds__Reader * v6;
tn_str * v7;
S_game_rows_At v8;
tn_arr * v9;
S_game_rows_At v10;
tn_arr * v11;
S_game_rows_Object * v12;
S_game_rows_Object * v13;
int32_t v14;
S_game_sounds__Kind * v15;
int32_t v16;
S_game_rows_At v17;
int32_t v18;
S_game_rows_Object * v19;
int32_t v20;
tn_str * v21;
int32_t v22;
int32_t v23;
tn_arr * t_1 = f_list_of_game_rows(v0, ((S_game_rows_At){ .f0 = 0 }));
v4 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16944988241, t_2, v4->len);
S_game_rows_At t_3 = ((S_game_rows_At *)v4->p)[t_2];
v5 = t_3;
S_game_sounds__Reader * t_4 = tn_alloc(sizeof(S_game_sounds__Reader));
t_4->f0 = v0;
t_4->f1 = v1;
t_4->f2 = v2;
t_4->f3 = v3;
v6 = t_4;
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 101,118,101,110,116,115,0 } };
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 116,121,112,101,115,0 } };
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 119,101,97,112,111,110,115,0 } };
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 97,98,105,108,105,116,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(4, 8, 16944988243);
#else
tn_arr * t_9 = tn_arr_new(4, 4, 16944988243);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_5);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[3] = ((tn_str *)&s_8);
tn_arr * t_10 = t_9;
int32_t t_11 = t_10->len;
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
for (int64_t it_10 = 0; it_10 < t_11; it_10++) { tn_release(m_12); tn_del_round(dr_13);
v7 = ((tn_str * *)t_10->p)[it_10];
S_game_rows_At t_14 = f_value_of_game_rows(v0, v5, v7);
v8 = t_14;
int32_t t_15 = f_kind_of_game_rows(v0, v8);
uint8_t t_16 = (t_15 != 0);
if (t_16) {
uint8_t t_17 = f_is_object_view_fields(v0, v8);
t_16 = (!t_17);
}
if (t_16) {
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 34,0 } };
static const struct { int32_t len; char d[20]; } s_19 = { 19, { 34,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), v7, ((tn_str *)&s_19) }, 3);
tn_str * t_21 = t_20;
tn_del_out(dr_13);
return t_21;
}
}
tn_release(m_12); tn_del_round(dr_13);
 tn_del_out(dr_13);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(0, 8, 16944988247);
#else
tn_arr * t_22 = tn_arr_new(0, 4, 16944988247);
#endif
v9 = t_22;
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v4->len, 0)) tn_panic(1, 16944988248, t_23, v4->len);
S_game_rows_At t_24 = ((S_game_rows_At *)v4->p)[t_23];
tn_arr * t_25 = f_list_of_game_rows(v0, t_24);
tn_arr * t_26 = t_25;
tn_side sv0; tn_side_enter(&sv0);
char *m_27 = tn_mark();
int64_t dr_28 = tn_del_in();
for (int64_t it_26 = 0; it_26 < t_26->len; it_26++) { tn_release(m_27); tn_del_round(dr_28);
v10 = ((S_game_rows_At *)t_26->p)[it_26];
tn_arr * t_29 = f_list_of_game_rows(v0, v10);
v11 = t_29;
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v11->len, 0)) tn_panic(1, 16944988250, t_30, v11->len);
int32_t t_31 = ((S_game_rows_At *)v11->p)[t_30].f0;
tn_str * t_32 = f_text_of_game_rows(v0, t_31);
int64_t t_33 = (int64_t)1;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v11->len, 0)) tn_panic(1, 16944988250, t_33, v11->len);
S_game_rows_At t_34 = ((S_game_rows_At *)v11->p)[t_33];
tn_arr * t_35 = f__words_game_sounds(v0, t_34);
int64_t t_36 = (int64_t)2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v11->len, 0)) tn_panic(1, 16944988250, t_36, v11->len);
S_game_rows_At t_37 = ((S_game_rows_At *)v11->p)[t_36];
tn_arr * t_38 = f__words_game_sounds(v0, t_37);
S_game_sounds__Kind * t_39 = tn_alloc(sizeof(S_game_sounds__Kind));
t_39->f0 = t_32;
t_39->f1 = t_35;
t_39->f2 = t_38;
#if __SIZEOF_POINTER__ == 8
static const int32_t D_40[] = { 0, 3, 24, 3, 0, 11, 8, 12, 16, 12, -1, 1, 2, 8, 11, -1 };
#else
static const int32_t D_40[] = { 0, 3, 12, 3, 0, 11, 4, 12, 8, 12, -1, 1, 2, 4, 11, -1 };
#endif
S_game_sounds__Kind * t_41 = tn_keep_made(t_39, &sv0, D_40);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow_in(v9, 8, &sv0);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow_in(v9, 4, &sv0);
#endif
((S_game_sounds__Kind * *)v9->p)[v9->len++] = t_41;
}
tn_release(m_27); tn_del_round(dr_28);
tn_side_exit(&sv0); tn_del_out(dr_28);
static const struct { int32_t len; char d[7]; } s_42 = { 6, { 101,118,101,110,116,115,0 } };
S_game_rows_At t_43 = f_value_of_game_rows(v0, v5, ((tn_str *)&s_42));
S_game_rows_Object * t_44 = f_object_of(v0, t_43);
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v4->len, 0)) tn_panic(1, 16944988252, t_45, v4->len);
S_game_rows_At t_46 = ((S_game_rows_At *)v4->p)[t_45];
tn_arr * t_47 = f__words_game_sounds(v0, t_46);
f__events_game_sounds(v6, t_44, t_47);
static const struct { int32_t len; char d[8]; } s_48 = { 7, { 119,101,97,112,111,110,115,0 } };
S_game_rows_At t_49 = f_value_of_game_rows(v0, v5, ((tn_str *)&s_48));
S_game_rows_Object * t_50 = f_object_of(v0, t_49);
v12 = t_50;
static const struct { int32_t len; char d[10]; } s_51 = { 9, { 97,98,105,108,105,116,105,101,115,0 } };
S_game_rows_At t_52 = f_value_of_game_rows(v0, v5, ((tn_str *)&s_51));
S_game_rows_Object * t_53 = f_object_of(v0, t_52);
v13 = t_53;
int32_t t_54 = v9->len;
int32_t t_55 = t_54;
{
for (v14 = 0; v14 < t_55; v14++) {
int64_t t_56 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v9->len, 0)) tn_panic(1, 16944988256, t_56, v9->len);
S_game_sounds__Kind * t_57 = ((S_game_sounds__Kind * *)v9->p)[t_56];
v15 = t_57;
tn_arr * t_58 = v15->f1;
int32_t t_59 = t_58->len;
int32_t t_60 = t_59;
{
for (v16 = 0; v16 < t_60; v16++) {
tn_arr * t_61 = v15->f1;
int64_t t_62 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16944988258, t_62, t_61->len);
tn_str * t_63 = ((tn_str * *)t_61->p)[t_62];
S_game_rows_At t_64 = f_get_game_rows(v12, t_63);
v17 = t_64;
int32_t t_65 = f_kind_of_game_rows(v0, v17);
if ((t_65 == 0)) {
continue;
}
static const struct { int32_t len; char d[9]; } s_66 = { 8, { 119,101,97,112,111,110,115,46,0 } };
tn_arr * t_67 = v15->f1;
int64_t t_68 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16944988260, t_68, t_67->len);
tn_str * t_69 = ((tn_str * *)t_67->p)[t_68];
tn_str * t_70 = tn_concat(((tn_str *)&s_66), t_69);
tn_arr * t_71 = v1->f1;
int64_t t_72 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16944988260, t_72, t_71->len);
int32_t t_73 = ((S_game_sounds_SoundVoice *)t_71->p)[t_72].f1;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(t_73, v16, &t_74), 0)) tn_panic(217, 16944988260, 0, 0);
f__weapon(v6, v17, t_70, t_74, 1);
}

}

tn_arr * t_75 = v15->f2;
int32_t t_76 = t_75->len;
int32_t t_77 = t_76;
{
for (v18 = 0; v18 < t_77; v18++) {
tn_arr * t_78 = v1->f3;
tn_arr * t_79 = v1->f1;
int64_t t_80 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16944988263, t_80, t_79->len);
int32_t t_81 = ((S_game_sounds_SoundVoice *)t_79->p)[t_80].f3;
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(t_81, v18, &t_82), 0)) tn_panic(217, 16944988263, 0, 0);
int64_t t_83 = (int64_t)t_82;
tn_arr * t_84 = v15->f2;
int64_t t_85 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_84->len, 0)) tn_panic(1, 16944988263, t_85, t_84->len);
tn_str * t_86 = ((tn_str * *)t_84->p)[t_85];
S_game_rows_At t_87 = f_get_game_rows(v13, t_86);
static const struct { int32_t len; char d[11]; } s_88 = { 10, { 97,98,105,108,105,116,105,101,115,46,0 } };
tn_arr * t_89 = v15->f2;
int64_t t_90 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 16944988263, t_90, t_89->len);
tn_str * t_91 = ((tn_str * *)t_89->p)[t_90];
tn_str * t_92 = tn_concat(((tn_str *)&s_88), t_91);
int32_t t_93 = f__sound_game_sounds(v6, t_87, t_92);
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)t_78->len, 0)) tn_panic(1, 16944988263, t_83, t_78->len);
((int32_t *)t_78->p)[t_83] = t_93;
}

}

}

}

static const struct { int32_t len; char d[6]; } s_94 = { 5, { 116,121,112,101,115,0 } };
S_game_rows_At t_95 = f_value_of_game_rows(v0, v5, ((tn_str *)&s_94));
S_game_rows_Object * t_96 = f_object_of(v0, t_95);
v19 = t_96;
tn_arr * t_97 = v19->f1;
int32_t t_98 = t_97->len;
int32_t t_99 = t_98;
{
for (v20 = 0; v20 < t_99; v20++) {
tn_arr * t_100 = v19->f1;
int64_t t_101 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16944988268, t_101, t_100->len);
int32_t t_102 = ((int32_t *)t_100->p)[t_101];
tn_str * t_103 = f_text_of_game_rows(v0, t_102);
v21 = t_103;
v22 = (-1);
int32_t t_104 = v9->len;
int32_t t_105 = t_104;
int64_t l_106 = v9->len; void *d_106 = (void *)v9->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_105, l_106), 1), 1, 1.0)) {
for (v23 = 0; v23 < t_105; v23++) {
uint8_t t_107 = (v22 < 0);
if (t_107) {
S_game_sounds__Kind * t_108 = ((S_game_sounds__Kind * *)d_106)[(int64_t)v23];
tn_str * t_109 = t_108->f0;
t_107 = ((uint8_t)tn_streq(t_109, v21));
}
if (t_107) {
v22 = v23;
}
}
} else {
for (v23 = 0; v23 < t_105; v23++) {
uint8_t t_110 = (v22 < 0);
if (t_110) {
int64_t t_111 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)l_106, 0)) tn_panic(1, 16944988270, t_111, l_106);
S_game_sounds__Kind * t_112 = ((S_game_sounds__Kind * *)d_106)[t_111];
tn_str * t_113 = t_112->f0;
t_110 = ((uint8_t)tn_streq(t_113, v21));
}
if (t_110) {
v22 = v23;
}
}

}

if ((v22 < 0)) {
static const struct { int32_t len; char d[22]; } s_114 = { 21, { 116,121,112,101,115,58,32,117,110,107,110,111,119,110,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_115 = { 1, { 39,0 } };
tn_str * t_116 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_114), v21, ((tn_str *)&s_115) }, 3);
((void (*)(void *, tn_str *))*(void **)v3)(v3, t_116);
continue;
}
tn_arr * t_117 = v19->f2;
int64_t t_118 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)t_117->len, 0)) tn_panic(1, 16944988275, t_118, t_117->len);
S_game_rows_At t_119 = ((S_game_rows_At *)t_117->p)[t_118];
uint8_t t_120 = f_is_object_view_fields(v0, t_119);
if ((!t_120)) {
static const struct { int32_t len; char d[7]; } s_121 = { 6, { 116,121,112,101,115,46,0 } };
static const struct { int32_t len; char d[19]; } s_122 = { 18, { 32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_123 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_121), v21, ((tn_str *)&s_122) }, 3);
return t_123;
}
tn_arr * t_124 = v19->f2;
int64_t t_125 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)t_124->len, 0)) tn_panic(1, 16944988276, t_125, t_124->len);
S_game_rows_At t_126 = ((S_game_rows_At *)t_124->p)[t_125];
S_game_rows_Object * t_127 = f_object_of(v0, t_126);
int64_t t_128 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v9->len, 0)) tn_panic(1, 16944988276, t_128, v9->len);
S_game_sounds__Kind * t_129 = ((S_game_sounds__Kind * *)v9->p)[t_128];
f__kind_game_sounds(v6, t_127, t_129, v22);
}

}

static const struct { int32_t len; char d[1]; } s_130 = { 0, { 0 } };
return ((tn_str *)&s_130);
}
static void f__events_game_sounds(S_game_sounds__Reader * v0, S_game_rows_Object * v1, tn_arr * v2) {
int32_t v3;
tn_str * v4;
tn_str * v5;
int32_t v6;
tn_str * v7;
int32_t v8;
tn_arr * t_1 = v1->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v3 = 0; v3 < t_3; v3++) {
S_game_rows_Doc * t_4 = v0->f0;
tn_arr * t_5 = v1->f1;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16944988283, t_6, t_5->len);
int32_t t_7 = ((int32_t *)t_5->p)[t_6];
tn_str * t_8 = f_text_of_game_rows(t_4, t_7);
v4 = t_8;
static const struct { int32_t len; char d[8]; } s_9 = { 7, { 101,118,101,110,116,115,46,0 } };
tn_str * t_10 = tn_concat(((tn_str *)&s_9), v4);
v5 = t_10;
int32_t t_11 = f__cue_game_sounds(v4);
v6 = t_11;
static const struct { int32_t len; char d[11]; } s_12 = { 10, { 110,111,116,69,110,111,117,103,104,46,0 } };
uint8_t t_13 = tn_starts(v4, ((tn_str *)&s_12));
if (t_13) {
int32_t t_14 = v4->len;
tn_str * t_15 = tn_slice(v4, 10, (int64_t)t_14, 16944988287);
v7 = t_15;
int32_t t_16 = f__place_game_sounds(v2, v7);
v8 = t_16;
if ((v8 < 0)) {
void * t_17 = v0->f3;
static const struct { int32_t len; char d[21]; } s_18 = { 20, { 58,32,117,110,107,110,111,119,110,32,114,101,115,111,117,114,99,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 39,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ v5, ((tn_str *)&s_18), v7, ((tn_str *)&s_19) }, 4);
((void (*)(void *, tn_str *))*(void **)t_17)(t_17, t_20);
} else {
S_game_sounds_Bank * t_21 = v0->f1;
tn_arr * t_22 = t_21->f4;
int64_t t_23 = (int64_t)v8;
tn_arr * t_24 = v1->f2;
int64_t t_25 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16944988289, t_25, t_24->len);
S_game_rows_At t_26 = ((S_game_rows_At *)t_24->p)[t_25];
int32_t t_27 = f__sound_game_sounds(v0, t_26, v5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16944988289, t_23, t_22->len);
((int32_t *)t_22->p)[t_23] = t_27;
}
} else {
if ((v6 >= 0)) {
S_game_sounds_Bank * t_28 = v0->f1;
tn_arr * t_29 = t_28->f0;
int64_t t_30 = (int64_t)v6;
tn_arr * t_31 = v1->f2;
int64_t t_32 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16944988290, t_32, t_31->len);
S_game_rows_At t_33 = ((S_game_rows_At *)t_31->p)[t_32];
int32_t t_34 = f__sound_game_sounds(v0, t_33, v5);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16944988290, t_30, t_29->len);
((int32_t *)t_29->p)[t_30] = t_34;
} else {
void * t_35 = v0->f3;
static const struct { int32_t len; char d[22]; } s_36 = { 21, { 101,118,101,110,116,115,58,32,117,110,107,110,111,119,110,32,99,117,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_37 = { 1, { 39,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_36), v4, ((tn_str *)&s_37) }, 3);
((void (*)(void *, tn_str *))*(void **)t_35)(t_35, t_38);
}
}
}

}

}
static void f__weapon(S_game_sounds__Reader * v0, S_game_rows_At v1, tn_str * v2, int32_t v3, uint8_t v4) {
S_game_sounds_SoundWeapon v5;
S_game_rows_At v6;
S_game_rows_At v7;
S_game_rows_At v8;
S_game_sounds_Bank * t_1 = v0->f1;
tn_arr * t_2 = t_1->f2;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16944988296, t_3, t_2->len);
S_game_sounds_SoundWeapon t_4 = ((S_game_sounds_SoundWeapon *)t_2->p)[t_3];
v5 = t_4;
S_game_rows_Doc * t_5 = v0->f0;
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 97,116,116,97,99,107,0 } };
S_game_rows_At t_7 = f_value_of_game_rows(t_5, v1, ((tn_str *)&s_6));
v6 = t_7;
S_game_rows_Doc * t_8 = v0->f0;
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 104,105,116,0 } };
S_game_rows_At t_10 = f_value_of_game_rows(t_8, v1, ((tn_str *)&s_9));
v7 = t_10;
S_game_rows_Doc * t_11 = v0->f0;
static const struct { int32_t len; char d[4]; } s_12 = { 3, { 101,110,100,0 } };
S_game_rows_At t_13 = f_value_of_game_rows(t_11, v1, ((tn_str *)&s_12));
v8 = t_13;
uint8_t t_14 = v4;
if (!t_14) {
int32_t t_15 = v6.f0;
t_14 = (t_15 >= 0);
}
if (t_14) {
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 46,97,116,116,97,99,107,0 } };
tn_str * t_17 = tn_concat(v2, ((tn_str *)&s_16));
int32_t t_18 = f__sound_game_sounds(v0, v6, t_17);
v5.f0 = t_18;
}
uint8_t t_19 = v4;
if (!t_19) {
int32_t t_20 = v7.f0;
t_19 = (t_20 >= 0);
}
if (t_19) {
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 46,104,105,116,0 } };
tn_str * t_22 = tn_concat(v2, ((tn_str *)&s_21));
int32_t t_23 = f__sound_game_sounds(v0, v7, t_22);
v5.f1 = t_23;
}
uint8_t t_24 = v4;
if (!t_24) {
int32_t t_25 = v8.f0;
t_24 = (t_25 >= 0);
}
if (t_24) {
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 46,101,110,100,0 } };
tn_str * t_27 = tn_concat(v2, ((tn_str *)&s_26));
int32_t t_28 = f__sound_game_sounds(v0, v8, t_27);
v5.f2 = t_28;
}
S_game_sounds_Bank * t_29 = v0->f1;
tn_arr * t_30 = t_29->f2;
int64_t t_31 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16944988303, t_31, t_30->len);
((S_game_sounds_SoundWeapon *)t_30->p)[t_31] = v5;
}
static void f__kind_game_sounds(S_game_sounds__Reader * v0, S_game_rows_Object * v1, S_game_sounds__Kind * v2, int32_t v3) {
S_game_sounds_Bank * v4;
int32_t v5;
tn_str * v6;
tn_str * v7;
S_game_rows_At v8;
uint8_t v9;
S_game_rows_Object * v10;
int32_t v11;
tn_str * v12;
int32_t v13;
int32_t v14;
S_game_sounds_Bank * t_1 = v0->f1;
v4 = t_1;
tn_arr * t_2 = v1->f1;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v5 = 0; v5 < t_4; v5++) {
S_game_rows_Doc * t_5 = v0->f0;
tn_arr * t_6 = v1->f1;
int64_t t_7 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16944988309, t_7, t_6->len);
int32_t t_8 = ((int32_t *)t_6->p)[t_7];
tn_str * t_9 = f_text_of_game_rows(t_5, t_8);
v6 = t_9;
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 116,121,112,101,115,46,0 } };
tn_str * t_11 = v2->f0;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 46,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), t_11, ((tn_str *)&s_12), v6 }, 4);
v7 = t_13;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16944988311, t_15, t_14->len);
S_game_rows_At t_16 = ((S_game_rows_At *)t_14->p)[t_15];
v8 = t_16;
static const struct { int32_t len; char d[17]; } s_17 = { 16, { 99,111,110,115,116,114,117,99,116,105,111,110,76,111,111,112,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_17)))) {
tn_arr * t_18 = v4->f1;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16944988312, t_19, t_18->len);
int32_t t_20 = f__sound_game_sounds(v0, v8, v7);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16944988312, t_19, t_18->len);
((S_game_sounds_SoundVoice *)t_18->p)[t_19].f7 = t_20;
} else {
static const struct { int32_t len; char d[13]; } s_21 = { 12, { 114,101,112,101,97,116,83,101,108,101,99,116,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_21)))) {
f__again_game_sounds(v0, v8, v7, v3);
} else {
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 119,101,97,112,111,110,115,0 } };
uint8_t t_23 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_22)));
if (!t_23) {
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 97,98,105,108,105,116,105,101,115,0 } };
t_23 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_24)));
}
if (t_23) {
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 119,101,97,112,111,110,115,0 } };
v9 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_25)));
S_game_rows_Doc * t_26 = v0->f0;
S_game_rows_Object * t_27 = f_object_of(t_26, v8);
v10 = t_27;
tn_arr * t_28 = v10->f1;
int32_t t_29 = t_28->len;
int32_t t_30 = t_29;
{
for (v11 = 0; v11 < t_30; v11++) {
S_game_rows_Doc * t_31 = v0->f0;
tn_arr * t_32 = v10->f1;
int64_t t_33 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16944988316, t_33, t_32->len);
int32_t t_34 = ((int32_t *)t_32->p)[t_33];
tn_str * t_35 = f_text_of_game_rows(t_31, t_34);
v12 = t_35;
tn_arr * t_36;
uint8_t t_37 = v9;
switch (t_37) {
case INT64_C(1):
{
tn_arr * t_38 = v2->f1;
t_36 = t_38;
break;
}
default: {
tn_arr * t_39 = v2->f2;
t_36 = t_39;
break;
}
}
int32_t t_40 = f__place_game_sounds(t_36, v12);
v13 = t_40;
if ((v13 < 0)) {
void * t_41 = v0->f3;
tn_str * t_42;
uint8_t t_43 = v9;
switch (t_43) {
case INT64_C(1):
{
static const struct { int32_t len; char d[23]; } s_44 = { 22, { 58,32,116,121,112,101,32,104,97,115,32,110,111,32,119,101,97,112,111,110,32,39,0 } };
t_42 = ((tn_str *)&s_44);
break;
}
default: {
static const struct { int32_t len; char d[24]; } s_45 = { 23, { 58,32,116,121,112,101,32,104,97,115,32,110,111,32,97,98,105,108,105,116,121,32,39,0 } };
t_42 = ((tn_str *)&s_45);
break;
}
}
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 39,0 } };
tn_str * t_47 = tn_concat_n((tn_str *[]){ v7, t_42, v12, ((tn_str *)&s_46) }, 4);
((void (*)(void *, tn_str *))*(void **)t_41)(t_41, t_47);
} else {
if (v9) {
tn_arr * t_48 = v10->f2;
int64_t t_49 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16944988320, t_49, t_48->len);
S_game_rows_At t_50 = ((S_game_rows_At *)t_48->p)[t_49];
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 46,0 } };
tn_str * t_52 = tn_concat_n((tn_str *[]){ v7, ((tn_str *)&s_51), v12 }, 3);
tn_arr * t_53 = v4->f1;
int64_t t_54 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16944988320, t_54, t_53->len);
int32_t t_55 = ((S_game_sounds_SoundVoice *)t_53->p)[t_54].f1;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v13, &t_56), 0)) tn_panic(217, 16944988320, 0, 0);
f__weapon(v0, t_50, t_52, t_56, 0);
} else {
tn_arr * t_57 = v4->f3;
tn_arr * t_58 = v4->f1;
int64_t t_59 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16944988321, t_59, t_58->len);
int32_t t_60 = ((S_game_sounds_SoundVoice *)t_58->p)[t_59].f3;
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(t_60, v13, &t_61), 0)) tn_panic(217, 16944988321, 0, 0);
int64_t t_62 = (int64_t)t_61;
tn_arr * t_63 = v10->f2;
int64_t t_64 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 16944988321, t_64, t_63->len);
S_game_rows_At t_65 = ((S_game_rows_At *)t_63->p)[t_64];
static const struct { int32_t len; char d[2]; } s_66 = { 1, { 46,0 } };
tn_str * t_67 = tn_concat_n((tn_str *[]){ v7, ((tn_str *)&s_66), v12 }, 3);
int32_t t_68 = f__sound_game_sounds(v0, t_65, t_67);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16944988321, t_62, t_57->len);
((int32_t *)t_57->p)[t_62] = t_68;
}
}
}

}

} else {
int32_t t_69 = f__cue_game_sounds(v6);
v14 = t_69;
if ((v14 >= 0)) {
tn_arr * t_70 = v4->f0;
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_71), 0)) tn_panic(217, 16944988326, 0, 0);
int32_t t_72; if (__builtin_expect(__builtin_mul_overflow(t_71, 41, &t_72), 0)) tn_panic(217, 16944988326, 0, 0);
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(t_72, v14, &t_73), 0)) tn_panic(217, 16944988326, 0, 0);
int64_t t_74 = (int64_t)t_73;
int32_t t_75 = f__sound_game_sounds(v0, v8, v7);
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_70->len, 0)) tn_panic(1, 16944988326, t_74, t_70->len);
((int32_t *)t_70->p)[t_74] = t_75;
} else {
void * t_76 = v0->f3;
static const struct { int32_t len; char d[14]; } s_77 = { 13, { 58,32,117,110,107,110,111,119,110,32,99,117,101,0 } };
tn_str * t_78 = tn_concat(v7, ((tn_str *)&s_77));
((void (*)(void *, tn_str *))*(void **)t_76)(t_76, t_78);
}
}
}
}
}

}

}
static void f__again_game_sounds(S_game_sounds__Reader * v0, S_game_rows_At v1, tn_str * v2, int32_t v3) {
S_game_rows_Doc * v4;
S_view_fields_Block * v5;
int64_t v6;
tn_str * v7;
uint8_t v8;
double v9;
uint8_t v10;
S_game_sounds_SoundVoice v11;
S_game_rows_Doc * t_1 = v0->f0;
v4 = t_1;
S_view_fields_Block * t_2 = f_open_view_fields(v4, v1);
v5 = t_2;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 99,111,117,110,116,0 } };
S_game_rows_At t_4 = f_part_view_fields(v5, ((tn_str *)&s_3));
int64_t t_5 = f_whole_view_fields(v4, t_4, INT64_C(3));
v6 = t_5;
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 111,114,100,101,114,0 } };
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
tn_str * t_8 = f_word_view_fields(v5, ((tn_str *)&s_6), ((tn_str *)&s_7));
v7 = t_8;
static const struct { int32_t len; char d[11]; } s_9 = { 10, { 115,101,113,117,101,110,116,105,97,108,0 } };
v8 = ((uint8_t)tn_streq(v7, ((tn_str *)&s_9)));
double t_10;
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 119,105,110,100,111,119,0 } };
uint8_t t_12 = f_has_view_fields(v5, ((tn_str *)&s_11));
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 119,105,110,100,111,119,0 } };
S_game_rows_At t_15 = f_part_view_fields(v5, ((tn_str *)&s_14));
double t_16 = f__number_game_sounds(v4, t_15);
t_10 = t_16;
break;
}
default: {
double t_17;
uint8_t t_18 = v8;
switch (t_18) {
case INT64_C(1):
{
t_17 = (0.0);
break;
}
default: {
t_17 = (2.0);
break;
}
}
t_10 = t_17;
break;
}
}
v9 = t_10;
uint8_t t_19 = f_is_object_view_fields(v4, v1);
uint8_t t_20 = t_19;
if (t_20) {
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 115,111,117,110,100,0 } };
S_game_rows_At t_22 = f_part_view_fields(v5, ((tn_str *)&s_21));
uint8_t t_23 = f_is_text_view_fields(v4, t_22);
t_20 = t_23;
}
uint8_t t_24 = t_20;
if (t_24) {
t_24 = (v6 >= INT64_C(2));
}
uint8_t t_25 = t_24;
if (t_25) {
t_25 = (v6 <= INT64_C(64));
}
uint8_t t_26 = t_25;
if (t_26) {
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 99,111,117,110,116,0 } };
uint8_t t_28 = f_has_view_fields(v5, ((tn_str *)&s_27));
uint8_t t_29 = (!t_28);
if (!t_29) {
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 99,111,117,110,116,0 } };
S_game_rows_At t_31 = f_part_view_fields(v5, ((tn_str *)&s_30));
uint8_t t_32 = f_is_number_view_fields(v4, t_31);
uint8_t t_33 = t_32;
if (t_33) {
static const struct { int32_t len; char d[6]; } s_34 = { 5, { 99,111,117,110,116,0 } };
S_game_rows_At t_35 = f_part_view_fields(v5, ((tn_str *)&s_34));
double t_36 = f__number_game_sounds(v4, t_35);
t_33 = (t_36 == ((double)v6));
}
t_29 = t_33;
}
t_26 = t_29;
}
uint8_t t_37 = t_26;
if (t_37) {
t_37 = (v9 >= (0.0));
}
uint8_t t_38 = t_37;
if (t_38) {
t_38 = (v9 < (1e300));
}
uint8_t t_39 = t_38;
if (t_39) {
static const struct { int32_t len; char d[7]; } s_40 = { 6, { 119,105,110,100,111,119,0 } };
uint8_t t_41 = f_has_view_fields(v5, ((tn_str *)&s_40));
uint8_t t_42 = (!t_41);
if (!t_42) {
static const struct { int32_t len; char d[7]; } s_43 = { 6, { 119,105,110,100,111,119,0 } };
S_game_rows_At t_44 = f_part_view_fields(v5, ((tn_str *)&s_43));
uint8_t t_45 = f_is_number_view_fields(v4, t_44);
t_42 = t_45;
}
t_39 = t_42;
}
uint8_t t_46 = t_39;
if (t_46) {
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
uint8_t t_48 = ((uint8_t)tn_streq(v7, ((tn_str *)&s_47)));
if (!t_48) {
static const struct { int32_t len; char d[7]; } s_49 = { 6, { 114,97,110,100,111,109,0 } };
t_48 = ((uint8_t)tn_streq(v7, ((tn_str *)&s_49)));
}
uint8_t t_50 = t_48;
if (!t_50) {
t_50 = v8;
}
t_46 = t_50;
}
uint8_t t_51 = t_46;
if (t_51) {
static const struct { int32_t len; char d[6]; } s_52 = { 5, { 99,121,99,108,101,0 } };
uint8_t t_53 = f_has_view_fields(v5, ((tn_str *)&s_52));
uint8_t t_54 = (!t_53);
if (!t_54) {
static const struct { int32_t len; char d[6]; } s_55 = { 5, { 99,121,99,108,101,0 } };
S_game_rows_At t_56 = f_part_view_fields(v5, ((tn_str *)&s_55));
int32_t t_57 = f_kind_of_game_rows(v4, t_56);
t_54 = (t_57 == 1);
}
t_51 = t_54;
}
v10 = t_51;
if ((!v10)) {
void * t_58 = v0->f3;
static const struct { int32_t len; char d[102]; } s_59 = { 101, { 58,32,101,120,112,101,99,116,101,100,32,115,111,117,110,100,44,32,99,111,117,110,116,32,50,46,46,54,52,44,32,111,112,116,105,111,110,97,108,32,110,111,110,110,101,103,97,116,105,118,101,32,119,105,110,100,111,119,44,32,111,114,100,101,114,32,114,97,110,100,111,109,47,115,101,113,117,101,110,116,105,97,108,32,97,110,100,32,98,111,111,108,101,97,110,32,99,121,99,108,101,0 } };
tn_str * t_60 = tn_concat(v2, ((tn_str *)&s_59));
((void (*)(void *, tn_str *))*(void **)t_58)(t_58, t_60);
return;
}
S_game_sounds_Bank * t_61 = v0->f1;
tn_arr * t_62 = t_61->f1;
int64_t t_63 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16944988346, t_63, t_62->len);
S_game_sounds_SoundVoice t_64 = ((S_game_sounds_SoundVoice *)t_62->p)[t_63];
v11 = t_64;
static const struct { int32_t len; char d[6]; } s_65 = { 5, { 115,111,117,110,100,0 } };
S_game_rows_At t_66 = f_part_view_fields(v5, ((tn_str *)&s_65));
static const struct { int32_t len; char d[7]; } s_67 = { 6, { 46,115,111,117,110,100,0 } };
tn_str * t_68 = tn_concat(v2, ((tn_str *)&s_67));
int32_t t_69 = f__sound_game_sounds(v0, t_66, t_68);
v11.f8 = t_69;
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 16944988348, v6, 4);
v11.f9 = ((int32_t)v6);
v11.f0 = v9;
int32_t t_70;
uint8_t t_71 = v8;
switch (t_71) {
case INT64_C(1):
{
t_70 = 1;
break;
}
default: {
t_70 = 0;
break;
}
}
v11.f10 = t_70;
int32_t t_72;
static const struct { int32_t len; char d[6]; } s_73 = { 5, { 99,121,99,108,101,0 } };
uint8_t t_74 = f_flag_view_fields(v5, ((tn_str *)&s_73), 0);
uint8_t t_75 = t_74;
switch (t_75) {
case INT64_C(1):
{
t_72 = 1;
break;
}
default: {
t_72 = 0;
break;
}
}
v11.f11 = t_72;
S_game_sounds_Bank * t_76 = v0->f1;
tn_arr * t_77 = t_76->f1;
int64_t t_78 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16944988352, t_78, t_77->len);
((S_game_sounds_SoundVoice *)t_77->p)[t_78] = v11;
}
static inline double f__number_game_sounds(S_game_rows_Doc * v0, S_game_rows_At v1) {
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
t_1 = (0.0);
break;
}
}
return t_1;
}
static inline int32_t f_cue_for_game_sounds(S_game_sounds_Bank * v0, int32_t v1, int32_t v2) {
int32_t v3;
uint8_t t_1 = (v1 >= 0);
if (t_1) {
tn_arr * t_2 = v0->f1;
int32_t t_3 = t_2->len;
t_1 = (v1 < t_3);
}
if (t_1) {
tn_arr * t_4 = v0->f0;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow((v1 + 1), 41, &t_5), 0)) tn_panic(217, 16944988399, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v2, &t_6), 0)) tn_panic(217, 16944988399, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16944988399, t_7, t_4->len);
int32_t t_8 = ((int32_t *)t_4->p)[t_7];
v3 = t_8;
if ((v3 != (-1))) {
return v3;
}
}
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16944988402, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
return t_11;
}
static inline int32_t f__or_game_sounds(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v0 != (-1));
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
static inline int32_t f_missing_game_sounds(S_game_sounds_Bank * v0, int64_t v1) {
int32_t v2;
int32_t t_1;
uint8_t t_2 = (v1 >= INT64_C(0));
if (t_2) {
tn_arr * t_3 = v0->f4;
int32_t t_4 = t_3->len;
t_2 = (v1 < ((int64_t)((int64_t)t_4)));
}
uint8_t t_5 = t_2;
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f4;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16944988409, v1, 4);
int64_t t_7 = (int64_t)((int32_t)v1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16944988409, t_7, t_6->len);
int32_t t_8 = ((int32_t *)t_6->p)[t_7];
t_1 = t_8;
break;
}
default: {
t_1 = (-1);
break;
}
}
v2 = t_1;
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)15;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16944988410, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
int32_t t_12 = f__or_game_sounds(v2, t_11);
tn_arr * t_13 = v0->f0;
int64_t t_14 = (int64_t)35;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16944988410, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
int32_t t_16 = f__or_game_sounds(t_12, t_15);
return t_16;
}
static inline int32_t f_plain_game_sounds(S_game_sounds_Bank * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16944988414, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
int32_t t_4;
uint8_t t_5 = (v1 >= 36);
if (t_5) {
t_5 = (v1 <= 38);
}
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)34;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16944988414, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
t_4 = t_9;
break;
}
default: {
t_4 = (-1);
break;
}
}
int32_t t_10 = f__or_game_sounds(t_3, t_4);
return t_10;
}
static inline S_game_sounds_SoundAnswer f__own_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1, int32_t v2, int32_t v3, int32_t v4) {
S_game_sounds_SoundAnswer t_1;
int32_t t_2 = v1.f5;
uint8_t t_3 = (t_2 != 0);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = f_cue_for_game_sounds(v0, v3, v2);
t_1 = ((S_game_sounds_SoundAnswer){ .f0 = t_4, .f1 = v4, .f2 = 0 });
break;
}
default: {
t_1 = ((S_game_sounds_SoundAnswer){ .f0 = (-1), .f1 = 0, .f2 = 0 });
break;
}
}
return t_1;
}
static inline S_game_sounds_SoundAnswer f__world_game_sounds(int32_t v0) {
return ((S_game_sounds_SoundAnswer){ .f0 = v0, .f1 = 1, .f2 = 0 });
}
static inline S_game_sounds_SoundAnswer f__ear_game_sounds(int32_t v0) {
return ((S_game_sounds_SoundAnswer){ .f0 = v0, .f1 = 3, .f2 = 0 });
}
static inline int32_t f__index_game_sounds(int64_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v0 >= INT64_C(0));
if (t_2) {
t_2 = (v0 < ((int64_t)((int64_t)v1)));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
if (__builtin_expect((int32_t)v0 != v0, 0)) tn_panic(17, 16944988445, v0, 4);
t_1 = ((int32_t)v0);
break;
}
default: {
t_1 = (-1);
break;
}
}
return t_1;
}
static inline S_game_sounds_SoundAnswer f_answer_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1) {
S_game_sounds_SoundAnswer v2;
int32_t v3;
S_game_sounds_SoundAnswer t_1 = f__answer_game_sounds(v0, v1);
v2 = t_1;
int32_t t_2;
int32_t t_3 = v1.f1;
uint8_t t_4 = (t_3 == 2);
switch (t_4) {
case INT64_C(1):
{
int64_t t_5 = v1.f0;
tn_arr * t_6 = v0->f1;
int32_t t_7 = t_6->len;
int32_t t_8 = f__index_game_sounds(t_5, t_7);
t_2 = t_8;
break;
}
default: {
int32_t t_9 = v1.f2;
t_2 = t_9;
break;
}
}
v3 = t_2;
int32_t t_10;
uint8_t t_11 = (v3 >= 0);
if (t_11) {
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16944988450, t_13, t_12->len);
int32_t t_14 = ((S_game_sounds_SoundVoice *)t_12->p)[t_13].f6;
t_11 = (t_14 != 0);
}
uint8_t t_15 = t_11;
switch (t_15) {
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
v2.f2 = t_10;
return v2;
}
static inline S_game_sounds_SoundAnswer f__answer_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1) {
int32_t v2;
int64_t t_1 = v1.f0;
tn_arr * t_2 = v0->f1;
int32_t t_3 = t_2->len;
int32_t t_4 = f__index_game_sounds(t_1, t_3);
v2 = t_4;
S_game_sounds_SoundAnswer t_5;
int32_t t_6 = v1.f1;
int32_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
int32_t t_8 = f_cue_for_game_sounds(v0, v2, 4);
S_game_sounds_SoundAnswer t_9 = f__world_game_sounds(t_8);
t_5 = t_9;
break;
}
case INT64_C(2):
{
int32_t t_10 = f_cue_for_game_sounds(v0, v2, 3);
S_game_sounds_SoundAnswer t_11 = f__world_game_sounds(t_10);
t_5 = t_11;
break;
}
case INT64_C(3):
{
S_game_sounds_SoundWeapon t_12 = f__weapon_of(v0, v1);
int32_t t_13 = t_12.f0;
int32_t t_14 = v1.f2;
int32_t t_15 = f_cue_for_game_sounds(v0, t_14, 0);
int32_t t_16 = f__or_game_sounds(t_13, t_15);
S_game_sounds_SoundAnswer t_17 = f__world_game_sounds(t_16);
t_5 = t_17;
break;
}
case INT64_C(4):
{
int32_t t_18 = f__struck_game_sounds(v0, v1);
int32_t t_19 = v1.f3;
int32_t t_20 = f_cue_for_game_sounds(v0, t_19, 1);
int32_t t_21 = f__or_game_sounds(t_18, t_20);
S_game_sounds_SoundAnswer t_22 = f__world_game_sounds(t_21);
t_5 = t_22;
break;
}
case INT64_C(5):
{
S_game_sounds_SoundAnswer t_23 = f__own_game_sounds(v0, v1, 5, v2, 3);
t_5 = t_23;
break;
}
case INT64_C(6):
{
S_game_sounds_SoundAnswer t_24 = f__own_game_sounds(v0, v1, 6, v2, 3);
t_5 = t_24;
break;
}
case INT64_C(7):
{
S_game_sounds_SoundAnswer t_25 = f__own_game_sounds(v0, v1, 7, v2, 2);
t_5 = t_25;
break;
}
case INT64_C(8):
{
S_game_sounds_SoundAnswer t_26 = f__own_game_sounds(v0, v1, 8, v2, 3);
t_5 = t_26;
break;
}
case INT64_C(9):
{
int32_t t_27 = v1.f2;
S_game_sounds_SoundAnswer t_28 = f__own_game_sounds(v0, v1, 9, t_27, 2);
t_5 = t_28;
break;
}
case INT64_C(10):
{
S_game_sounds_SoundAnswer t_29;
int32_t t_30 = v1.f5;
uint8_t t_31 = (t_30 != 0);
switch (t_31) {
case INT64_C(1):
{
int32_t t_32 = v1.f2;
int32_t t_33 = f_cue_for_game_sounds(v0, t_32, 10);
S_game_sounds_SoundAnswer t_34 = f__ear_game_sounds(t_33);
t_29 = t_34;
break;
}
default: {
S_game_sounds_SoundAnswer t_35;
int32_t t_36 = v1.f6;
uint8_t t_37 = (t_36 != 0);
if (t_37) {
int64_t t_38 = v1.f0;
int32_t t_39 = v1.f6;
t_37 = (t_38 == ((int64_t)((int64_t)t_39)));
}
uint8_t t_40 = t_37;
switch (t_40) {
case INT64_C(1):
{
int32_t t_41 = v1.f2;
int32_t t_42 = f_cue_for_game_sounds(v0, t_41, 11);
S_game_sounds_SoundAnswer t_43 = f__ear_game_sounds(t_42);
t_35 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f0;
int64_t t_45 = (int64_t)10;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 16944988467, t_45, t_44->len);
int32_t t_46 = ((int32_t *)t_44->p)[t_45];
S_game_sounds_SoundAnswer t_47 = f__world_game_sounds(t_46);
t_35 = t_47;
break;
}
}
t_29 = t_35;
break;
}
}
t_5 = t_29;
break;
}
case INT64_C(11):
{
S_game_sounds_SoundAnswer t_48;
int32_t t_49 = v1.f7;
int32_t t_50 = v1.f6;
uint8_t t_51 = (t_49 != t_50);
switch (t_51) {
case INT64_C(1):
{
tn_arr * t_52 = v0->f0;
int64_t t_53 = (int64_t)12;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16944988468, t_53, t_52->len);
int32_t t_54 = ((int32_t *)t_52->p)[t_53];
S_game_sounds_SoundAnswer t_55 = f__ear_game_sounds(t_54);
t_48 = t_55;
break;
}
default: {
S_game_sounds_SoundAnswer t_56 = f__own_game_sounds(v0, v1, 12, (-1), 0);
t_48 = t_56;
break;
}
}
t_5 = t_48;
break;
}
case INT64_C(12):
{
S_game_sounds_SoundAnswer t_57;
int32_t t_58 = v1.f5;
uint8_t t_59 = (t_58 == 0);
switch (t_59) {
case INT64_C(1):
{
S_game_sounds_SoundAnswer t_60 = f__ear_game_sounds((-1));
t_57 = t_60;
break;
}
default: {
S_game_sounds_SoundAnswer t_61;
int64_t t_62 = v1.f0;
uint8_t t_63 = (t_62 == INT64_C(255));
switch (t_63) {
case INT64_C(1):
{
tn_arr * t_64 = v0->f0;
int64_t t_65 = (int64_t)16;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16944988469, t_65, t_64->len);
int32_t t_66 = ((int32_t *)t_64->p)[t_65];
tn_arr * t_67 = v0->f0;
int64_t t_68 = (int64_t)15;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16944988469, t_68, t_67->len);
int32_t t_69 = ((int32_t *)t_67->p)[t_68];
int32_t t_70 = f__or_game_sounds(t_66, t_69);
S_game_sounds_SoundAnswer t_71 = f__ear_game_sounds(t_70);
t_61 = t_71;
break;
}
default: {
S_game_sounds_SoundAnswer t_72;
int64_t t_73 = v1.f0;
uint8_t t_74 = (t_73 == INT64_C(254));
switch (t_74) {
case INT64_C(1):
{
tn_arr * t_75 = v0->f0;
int64_t t_76 = (int64_t)17;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_75->len, 0)) tn_panic(1, 16944988469, t_76, t_75->len);
int32_t t_77 = ((int32_t *)t_75->p)[t_76];
tn_arr * t_78 = v0->f0;
int64_t t_79 = (int64_t)35;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)t_78->len, 0)) tn_panic(1, 16944988469, t_79, t_78->len);
int32_t t_80 = ((int32_t *)t_78->p)[t_79];
int32_t t_81 = f__or_game_sounds(t_77, t_80);
S_game_sounds_SoundAnswer t_82 = f__ear_game_sounds(t_81);
t_72 = t_82;
break;
}
default: {
int64_t t_83 = v1.f0;
int32_t t_84 = f_missing_game_sounds(v0, t_83);
S_game_sounds_SoundAnswer t_85 = f__ear_game_sounds(t_84);
t_72 = t_85;
break;
}
}
t_61 = t_72;
break;
}
}
t_57 = t_61;
break;
}
}
t_5 = t_57;
break;
}
case INT64_C(13):
{
S_game_sounds_SoundAnswer t_86 = f__own_game_sounds(v0, v1, 18, (-1), 3);
t_5 = t_86;
break;
}
case INT64_C(14):
{
int32_t t_87 = v1.f2;
S_game_sounds_SoundAnswer t_88 = f__own_game_sounds(v0, v1, 19, t_87, 3);
t_5 = t_88;
break;
}
case INT64_C(15):
{
int32_t t_89 = f__ability_of(v0, v1);
int32_t t_90 = v1.f2;
int32_t t_91 = f_cue_for_game_sounds(v0, t_90, 20);
int32_t t_92 = f__or_game_sounds(t_89, t_91);
S_game_sounds_SoundAnswer t_93 = f__world_game_sounds(t_92);
t_5 = t_93;
break;
}
case INT64_C(16):
{
int32_t t_94 = v1.f2;
int32_t t_95 = f_cue_for_game_sounds(v0, t_94, 2);
S_game_sounds_SoundAnswer t_96 = f__world_game_sounds(t_95);
t_5 = t_96;
break;
}
case INT64_C(17):
{
S_game_sounds_SoundAnswer t_97 = f__own_game_sounds(v0, v1, 21, v2, 3);
t_5 = t_97;
break;
}
case INT64_C(18):
{
S_game_sounds_SoundAnswer t_98 = f__own_game_sounds(v0, v1, 22, v2, 3);
t_5 = t_98;
break;
}
case INT64_C(19):
{
S_game_sounds_SoundAnswer t_99 = f__own_game_sounds(v0, v1, 23, (-1), 3);
t_5 = t_99;
break;
}
case INT64_C(20):
{
tn_arr * t_100 = v0->f0;
int64_t t_101 = (int64_t)24;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16944988477, t_101, t_100->len);
int32_t t_102 = ((int32_t *)t_100->p)[t_101];
S_game_sounds_SoundAnswer t_103 = f__ear_game_sounds(t_102);
t_5 = t_103;
break;
}
case INT64_C(21):
{
S_game_sounds_SoundAnswer t_104 = f__own_game_sounds(v0, v1, 25, (-1), 3);
t_5 = t_104;
break;
}
case INT64_C(22):
{
S_game_sounds_SoundAnswer t_105 = f__own_game_sounds(v0, v1, 26, v2, 3);
t_5 = t_105;
break;
}
case INT64_C(23):
{
S_game_sounds_SoundAnswer t_106;
int32_t t_107 = v1.f7;
uint8_t t_108 = (t_107 == 0);
if (!t_108) {
int32_t t_109 = v1.f5;
t_108 = (t_109 != 0);
}
uint8_t t_110 = t_108;
switch (t_110) {
case INT64_C(1):
{
tn_arr * t_111 = v0->f0;
int64_t t_112 = (int64_t)27;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_111->len, 0)) tn_panic(1, 16944988480, t_112, t_111->len);
int32_t t_113 = ((int32_t *)t_111->p)[t_112];
S_game_sounds_SoundAnswer t_114 = f__ear_game_sounds(t_113);
t_106 = t_114;
break;
}
default: {
S_game_sounds_SoundAnswer t_115 = f__ear_game_sounds((-1));
t_106 = t_115;
break;
}
}
t_5 = t_106;
break;
}
case INT64_C(103):
{
S_game_sounds_SoundWeapon t_116 = f__weapon_of(v0, v1);
int32_t t_117 = t_116.f2;
S_game_sounds_SoundAnswer t_118 = f__world_game_sounds(t_117);
t_5 = t_118;
break;
}
default: {
S_game_sounds_SoundAnswer t_119 = f__ear_game_sounds((-1));
t_5 = t_119;
break;
}
}
return t_5;
}
static inline S_game_sounds_SoundWeapon f__weapon_of(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1) {
int32_t v2;
int32_t t_1;
int32_t t_2 = v1.f2;
uint8_t t_3 = (t_2 >= 0);
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = v1.f0;
tn_arr * t_5 = v0->f1;
int32_t t_6 = v1.f2;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16944988487, t_7, t_5->len);
int32_t t_8 = ((S_game_sounds_SoundVoice *)t_5->p)[t_7].f2;
int32_t t_9 = f__index_game_sounds(t_4, t_8);
t_1 = t_9;
break;
}
default: {
t_1 = (-1);
break;
}
}
v2 = t_1;
S_game_sounds_SoundWeapon t_10;
uint8_t t_11 = (v2 >= 0);
switch (t_11) {
case INT64_C(1):
{
tn_arr * t_12 = v0->f2;
tn_arr * t_13 = v0->f1;
int32_t t_14 = v1.f2;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16944988488, t_15, t_13->len);
int32_t t_16 = ((S_game_sounds_SoundVoice *)t_13->p)[t_15].f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v2, &t_17), 0)) tn_panic(217, 16944988488, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16944988488, t_18, t_12->len);
S_game_sounds_SoundWeapon t_19 = ((S_game_sounds_SoundWeapon *)t_12->p)[t_18];
t_10 = t_19;
break;
}
default: {
t_10 = ((S_game_sounds_SoundWeapon){ .f0 = (-1), .f1 = (-1), .f2 = (-1) });
break;
}
}
return t_10;
}
static inline int32_t f__ability_of(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1) {
int32_t v2;
int32_t t_1;
int32_t t_2 = v1.f2;
uint8_t t_3 = (t_2 >= 0);
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = v1.f0;
tn_arr * t_5 = v0->f1;
int32_t t_6 = v1.f2;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16944988492, t_7, t_5->len);
int32_t t_8 = ((S_game_sounds_SoundVoice *)t_5->p)[t_7].f4;
int32_t t_9 = f__index_game_sounds(t_4, t_8);
t_1 = t_9;
break;
}
default: {
t_1 = (-1);
break;
}
}
v2 = t_1;
int32_t t_10;
uint8_t t_11 = (v2 >= 0);
switch (t_11) {
case INT64_C(1):
{
tn_arr * t_12 = v0->f3;
tn_arr * t_13 = v0->f1;
int32_t t_14 = v1.f2;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16944988493, t_15, t_13->len);
int32_t t_16 = ((S_game_sounds_SoundVoice *)t_13->p)[t_15].f3;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v2, &t_17), 0)) tn_panic(217, 16944988493, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16944988493, t_18, t_12->len);
int32_t t_19 = ((int32_t *)t_12->p)[t_18];
t_10 = t_19;
break;
}
default: {
t_10 = (-1);
break;
}
}
return t_10;
}
static inline int32_t f__struck_game_sounds(S_game_sounds_Bank * v0, S_game_sounds_SoundNews v1) {
S_game_sounds_SoundVoice v2;
int32_t v3;
int32_t v4;
int32_t t_1 = v1.f3;
if ((t_1 < 0)) {
return (-1);
}
tn_arr * t_2 = v0->f1;
int32_t t_3 = v1.f3;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16944988499, t_4, t_2->len);
S_game_sounds_SoundVoice t_5 = ((S_game_sounds_SoundVoice *)t_2->p)[t_4];
v2 = t_5;
int32_t t_6 = v1.f4;
uint8_t t_7 = (t_6 >= 0);
if (t_7) {
int32_t t_8 = v1.f4;
int32_t t_9 = v2.f2;
t_7 = (t_8 < t_9);
}
if (t_7) {
tn_arr * t_10 = v0->f2;
int32_t t_11 = v2.f1;
int32_t t_12 = v1.f4;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_11, t_12, &t_13), 0)) tn_panic(217, 16944988501, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16944988501, t_14, t_10->len);
int32_t t_15 = ((S_game_sounds_SoundWeapon *)t_10->p)[t_14].f1;
v3 = t_15;
if ((v3 != (-1))) {
return v3;
}
}
int32_t t_16 = v2.f1;
int32_t t_17 = v2.f1;
int32_t t_18 = v2.f2;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_17, t_18, &t_19), 0)) tn_panic(217, 16944988504, 0, 0);
int32_t t_20 = t_19;
tn_arr *r_21 = v0->f2; int64_t l_21 = r_21 ? r_21->len : 0; void *d_21 = r_21 ? r_21->p : 0;
tn_arr *r_22 = v0->f2; int64_t l_22 = r_22 ? r_22->len : 0; void *d_22 = r_22 ? r_22->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_16, t_20, l_21) && tn_fits(INT64_C(0), t_16, t_20, l_22), 1), 1, 1.0)) {
for (v4 = t_16; v4 < t_20; v4++) {
int64_t t_23 = (int64_t)v4;
int32_t t_24 = ((S_game_sounds_SoundWeapon *)d_21)[t_23].f1;
if ((t_24 != (-1))) {
int64_t t_25 = (int64_t)v4;
int32_t t_26 = ((S_game_sounds_SoundWeapon *)d_22)[t_25].f1;
return t_26;
}
}
} else {
for (v4 = t_16; v4 < t_20; v4++) {
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16944988504, t_28, t_27->len);
int32_t t_29 = ((S_game_sounds_SoundWeapon *)t_27->p)[t_28].f1;
if ((t_29 != (-1))) {
tn_arr * t_30 = v0->f2;
int64_t t_31 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16944988504, t_31, t_30->len);
int32_t t_32 = ((S_game_sounds_SoundWeapon *)t_30->p)[t_31].f1;
return t_32;
}
}

}

return (-1);
}
static inline int32_t f_alarm_game_sounds(S_game_sounds_Bank * v0, int32_t v1, float v2, double v3) {
uint8_t t_1 = (v2 >= (0.99f));
if (!t_1) {
t_1 = (v3 < (12.0));
}
if (t_1) {
return (-1);
}
int32_t t_2;
uint8_t t_3 = (v1 >= 0);
if (t_3) {
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16944988511, t_5, t_4->len);
int32_t t_6 = ((S_game_sounds_SoundVoice *)t_4->p)[t_5].f5;
t_3 = (t_6 != 0);
}
uint8_t t_7 = t_3;
switch (t_7) {
case INT64_C(1):
{
int32_t t_8 = f_cue_for_game_sounds(v0, v1, 29);
t_2 = t_8;
break;
}
default: {
t_2 = (-1);
break;
}
}
int32_t t_9 = f_cue_for_game_sounds(v0, v1, 28);
int32_t t_10 = f__or_game_sounds(t_2, t_9);
return t_10;
}
static inline int32_t f_order_game_sounds(S_game_sounds_Bank * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1;
int32_t t_2 = v2;
switch (t_2) {
case INT64_C(1):
case INT64_C(3):
case INT64_C(4):
case INT64_C(5):
case INT64_C(6):
case INT64_C(11):
case INT64_C(12):
case INT64_C(16):
{
t_1 = 31;
break;
}
case INT64_C(2):
{
t_1 = 32;
break;
}
case INT64_C(7):
{
t_1 = 33;
break;
}
case INT64_C(10):
{
t_1 = 40;
break;
}
default: {
t_1 = (-1);
break;
}
}
v3 = t_1;
int32_t t_3;
uint8_t t_4 = (v3 == (-1));
switch (t_4) {
case INT64_C(1):
{
t_3 = (-1);
break;
}
default: {
int32_t t_5 = f_cue_for_game_sounds(v0, v1, v3);
int32_t t_6 = f_cue_for_game_sounds(v0, v1, 31);
int32_t t_7 = f__or_game_sounds(t_5, t_6);
t_3 = t_7;
break;
}
}
return t_3;
}
static inline int32_t f_click_game_sounds(S_game_sounds_SoundVoice v0, tn_arr * v1, tn_arr * v2, double v3, int32_t v4) {
S_game_sounds_SoundClicks v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988539, t_1, v1->len);
S_game_sounds_SoundClicks t_2 = ((S_game_sounds_SoundClicks *)v1->p)[t_1];
v5 = t_2;
double t_3 = v0.f0;
uint8_t t_4 = ((uint8_t)tn_lt_f64((0.0), t_3));
if (t_4) {
double t_5 = v5.f0;
double t_6 = v0.f0;
t_4 = ((uint8_t)tn_lt_f64(t_6, (v3 - t_5)));
}
if (t_4) {
v5 = ((S_game_sounds_SoundClicks){ .f0 = v3, .f1 = 0, .f2 = 0 });
}
v5.f0 = v3;
v6 = (-1);
int32_t t_7 = v0.f10;
if ((t_7 != 0)) {
int32_t t_8 = v5.f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16944988544, 0, 0);
v5.f1 = t_9;
int32_t t_10 = v5.f1;
int32_t t_11 = v0.f9;
if ((t_10 >= t_11)) {
int32_t t_12 = v5.f1;
int32_t t_13 = v0.f9;
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(t_12, t_13, &t_14), 0)) tn_panic(217, 16944988546, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_15), 0)) tn_panic(217, 16944988546, 0, 0);
int32_t t_16 = t_15 < t_14 ? t_15 : t_14;
v6 = t_16;
int32_t t_17 = v5.f1;
int32_t t_18 = v0.f9;
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(t_17, t_18, &t_19), 0)) tn_panic(217, 16944988547, 0, 0);
uint8_t t_20 = (t_19 >= v4);
if (t_20) {
int32_t t_21 = v0.f11;
t_20 = (t_21 != 0);
}
if (t_20) {
v5.f1 = 1;
v6 = (-1);
}
}
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988552, t_22, v1->len);
((S_game_sounds_SoundClicks *)v1->p)[t_22] = v5;
return v6;
}
v7 = 0;
for (;;) {
double t_23 = v0.f0;
uint8_t t_24 = ((uint8_t)tn_lt_f64((0.0), t_23));
if (t_24) {
int32_t t_25 = v5.f2;
t_24 = (v7 < t_25);
}
uint8_t t_26 = t_24;
if (t_26) {
int64_t t_27 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988556, t_27, v2->len);
double t_28 = ((double *)v2->p)[t_27];
double t_29 = v0.f0;
t_26 = ((uint8_t)tn_lt_f64(t_29, (v3 - t_28)));
}
if (!t_26) break;
v7 = (v7 + 1);
}


int32_t t_30 = v5.f2;
int32_t t_31; if (__builtin_expect(__builtin_sub_overflow(t_30, v7, &t_31), 0)) tn_panic(217, 16944988557, 0, 0);
int32_t t_32 = v0.f9;
if ((t_31 >= t_32)) {
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_33), 0)) tn_panic(217, 16944988557, 0, 0);
v7 = t_33;
}
int32_t t_34 = v5.f2;
int32_t t_35 = t_34;
int64_t l_36 = v2->len; void *d_36 = (void *)v2->p;
int64_t t_37 = v7;
int64_t t_38 = INT64_C(0) - t_37;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_38, v7, t_35) && tn_fits(t_38, v7, t_35, l_36) && tn_fits(INT64_C(0), v7, t_35, l_36), 1), 1, 1.0)) {
for (v8 = v7; v8 < t_35; v8++) {
int64_t t_39 = ((int64_t)v8 - (int64_t)v7);
double t_40 = ((double *)d_36)[(int64_t)v8];
((double *)d_36)[t_39] = t_40;
}
} else {
for (v8 = v7; v8 < t_35; v8++) {
int32_t t_41; if (__builtin_expect(__builtin_sub_overflow(v8, v7, &t_41), 0)) tn_panic(217, 16944988558, 0, 0);
int64_t t_42 = (int64_t)t_41;
int64_t t_43 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_36, 0)) tn_panic(1, 16944988558, t_43, l_36);
double t_44 = ((double *)d_36)[t_43];
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_36, 0)) tn_panic(1, 16944988558, t_42, l_36);
((double *)d_36)[t_42] = t_44;
}

}

int32_t t_45 = v5.f2;
int32_t t_46; if (__builtin_expect(__builtin_sub_overflow(t_45, v7, &t_46), 0)) tn_panic(217, 16944988559, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988559, t_47, v2->len);
((double *)v2->p)[t_47] = v3;
int32_t t_48 = v5.f2;
int32_t t_49; if (__builtin_expect(__builtin_sub_overflow(1, v7, &t_49), 0)) tn_panic(217, 16944988560, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_48, t_49, &t_50), 0)) tn_panic(217, 16944988560, 0, 0);
v5.f2 = t_50;
int64_t t_51 = (int64_t)0;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988561, t_51, v1->len);
((S_game_sounds_SoundClicks *)v1->p)[t_51] = v5;
int32_t t_52;
int32_t t_53 = v5.f2;
int32_t t_54 = v0.f9;
uint8_t t_55 = (t_53 == t_54);
switch (t_55) {
case INT64_C(1):
{
t_52 = 1000;
break;
}
default: {
t_52 = (-1);
break;
}
}
return t_52;
}
static inline float f_cooled_game_sounds(float v0, double v1) {
return (v0 * ((float)(f_exp(((- v1) / (4.0))))));
}
static inline float f_level_game_sounds(float v0) {
float t_1 = tn_max_f32((v0 / (12.0f)), (0.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
return t_2;
}
static inline int32_t f_change_game_sounds(float v0, double v1, uint8_t v2) {
int32_t t_1;
uint8_t t_2 = (!v2);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3;
uint8_t t_4 = (v0 > (8.0f));
switch (t_4) {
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
t_1 = t_3;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v1 > (15.0));
switch (t_6) {
case INT64_C(1):
{
t_5 = 2;
break;
}
default: {
t_5 = 0;
break;
}
}
t_1 = t_5;
break;
}
}
return t_1;
}
static inline S_game_sounds_SoundEar f_ear_game_sounds(S_vec3 v0, S_vec3 v1, float v2) {
S_vec3 v3;
float v4;
S_vec3 v5;
float v6;
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
v3 = t_1;
float t_2 = v3.f0;
float t_3 = v3.f0;
float t_4 = v3.f1;
float t_5 = v3.f1;
float t_6 = v3.f2;
float t_7 = v3.f2;
float t_8 = sqrtf((((t_2 * t_3) + (t_4 * t_5)) + (t_6 * t_7)));
v4 = t_8;
if ((v4 < (0.0001f))) {
S_vec3 t_9 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (-1.0f));
return ((S_game_sounds_SoundEar){ .f0 = v0, .f1 = t_9, .f2 = (1.0f) });
}
float t_10 = v3.f0;
float t_11 = v3.f1;
float t_12 = v3.f2;
S_vec3 t_13 = f_shader_new_vec3_float_float_float((t_10 / v4), (t_11 / v4), (t_12 / v4));
v5 = t_13;
float t_14 = tn_max_f32((v4 * (0.55f)), (3.0f));
float t_15 = tn_min_f32(t_14, (60.0f));
v6 = t_15;
S_vec3 t_16 = f_shader_mul_vec3_float(v5, v6);
S_vec3 t_17 = f_shader_add_vec3_vec3(v0, t_16);
S_vec3 t_18 = f_shader_neg_vec3(v5);
float t_19 = tn_max_f32((1.0f), v2);
float t_20 = sqrtf((v4 / t_19));
float t_21 = tn_max_f32((1.0f), t_20);
return ((S_game_sounds_SoundEar){ .f0 = t_17, .f1 = t_18, .f2 = t_21 });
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
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (- t_1), .f1 = (- t_2), .f2 = (- t_3) });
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
typedef struct SoundVoice { double window; int32_t weapons_from; int32_t weapons; int32_t abilities_from; int32_t abilities; int32_t structure; int32_t flies; int32_t loop; int32_t again; int32_t count; int32_t in_turn; int32_t cycle; } SoundVoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundVoice) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundVoice) == 8);
FL_STATIC_ASSERT(offsetof(SoundVoice, window) == 0);
FL_STATIC_ASSERT(offsetof(SoundVoice, weapons_from) == 8);
FL_STATIC_ASSERT(offsetof(SoundVoice, weapons) == 12);
FL_STATIC_ASSERT(offsetof(SoundVoice, abilities_from) == 16);
FL_STATIC_ASSERT(offsetof(SoundVoice, abilities) == 20);
FL_STATIC_ASSERT(offsetof(SoundVoice, structure) == 24);
FL_STATIC_ASSERT(offsetof(SoundVoice, flies) == 28);
FL_STATIC_ASSERT(offsetof(SoundVoice, loop) == 32);
FL_STATIC_ASSERT(offsetof(SoundVoice, again) == 36);
FL_STATIC_ASSERT(offsetof(SoundVoice, count) == 40);
FL_STATIC_ASSERT(offsetof(SoundVoice, in_turn) == 44);
FL_STATIC_ASSERT(offsetof(SoundVoice, cycle) == 48);
typedef struct SoundWeapon { int32_t attack; int32_t hit; int32_t end; } SoundWeapon; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundWeapon) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundWeapon) == 4);
FL_STATIC_ASSERT(offsetof(SoundWeapon, attack) == 0);
FL_STATIC_ASSERT(offsetof(SoundWeapon, hit) == 4);
FL_STATIC_ASSERT(offsetof(SoundWeapon, end) == 8);
typedef struct SoundAnswer { int32_t sound; int32_t how; int32_t above; } SoundAnswer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundAnswer) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundAnswer) == 4);
FL_STATIC_ASSERT(offsetof(SoundAnswer, sound) == 0);
FL_STATIC_ASSERT(offsetof(SoundAnswer, how) == 4);
FL_STATIC_ASSERT(offsetof(SoundAnswer, above) == 8);
typedef struct SoundNews { int64_t value; int32_t event; int32_t kind; int32_t source; int32_t last; int32_t mine; int32_t viewer; int32_t player; } SoundNews; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundNews) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundNews) == 8);
FL_STATIC_ASSERT(offsetof(SoundNews, value) == 0);
FL_STATIC_ASSERT(offsetof(SoundNews, event) == 8);
FL_STATIC_ASSERT(offsetof(SoundNews, kind) == 12);
FL_STATIC_ASSERT(offsetof(SoundNews, source) == 16);
FL_STATIC_ASSERT(offsetof(SoundNews, last) == 20);
FL_STATIC_ASSERT(offsetof(SoundNews, mine) == 24);
FL_STATIC_ASSERT(offsetof(SoundNews, viewer) == 28);
FL_STATIC_ASSERT(offsetof(SoundNews, player) == 32);
typedef struct SoundClicks { double last; int32_t count; int32_t kept; } SoundClicks; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundClicks) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundClicks) == 8);
FL_STATIC_ASSERT(offsetof(SoundClicks, last) == 0);
FL_STATIC_ASSERT(offsetof(SoundClicks, count) == 8);
FL_STATIC_ASSERT(offsetof(SoundClicks, kept) == 12);
typedef struct SoundEar { vec3 pos; vec3 forward; float hearing; } SoundEar; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundEar) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundEar) == 4);
FL_STATIC_ASSERT(offsetof(SoundEar, pos) == 0);
FL_STATIC_ASSERT(offsetof(SoundEar, forward) == 12);
FL_STATIC_ASSERT(offsetof(SoundEar, hearing) == 24);
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_fn_str__int
#define FL_TYPE_fl_fn_str__int
typedef struct { int32_t (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_SoundVoice
#define FL_TYPE_fl_arr_SoundVoice
typedef struct { SoundVoice *ptr; int64_t len; } fl_arr_SoundVoice;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SoundVoice) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SoundWeapon
#define FL_TYPE_fl_arr_SoundWeapon
typedef struct { SoundWeapon *ptr; int64_t len; } fl_arr_SoundWeapon;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SoundWeapon) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SoundClicks
#define FL_TYPE_fl_arr_SoundClicks
typedef struct { SoundClicks *ptr; int64_t len; } fl_arr_SoundClicks;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SoundClicks) == FL_ALIGNOF(int64_t));
#endif
fl_str nemi_fdg_sounds_cue(int32_t number);
fl_str nemi_fdg_sounds_read(fl_arr_int cues, fl_arr_SoundVoice voices, fl_arr_SoundWeapon weapons, fl_arr_int abilities, fl_arr_int lacking, fl_arr_u8 texts, fl_arr_TextSpot spots, fl_fn_str__int find, fl_fn_str__void warn);
int32_t nemi_fdg_sounds_for(fl_arr_int cues, fl_arr_SoundVoice voices, fl_arr_SoundWeapon weapons, fl_arr_int abilities, fl_arr_int lacking, int32_t kind, int32_t cue);
int32_t nemi_fdg_sounds_missing(fl_arr_int cues, fl_arr_SoundVoice voices, fl_arr_SoundWeapon weapons, fl_arr_int abilities, fl_arr_int lacking, int64_t resource);
int32_t nemi_fdg_sounds_plain(fl_arr_int cues, fl_arr_SoundVoice voices, fl_arr_SoundWeapon weapons, fl_arr_int abilities, fl_arr_int lacking, int32_t cue);
SoundAnswer nemi_fdg_sounds_answer(fl_arr_int cues, fl_arr_SoundVoice voices, fl_arr_SoundWeapon weapons, fl_arr_int abilities, fl_arr_int lacking, SoundNews n);
int32_t nemi_fdg_sounds_alarm(fl_arr_int cues, fl_arr_SoundVoice voices, fl_arr_SoundWeapon weapons, fl_arr_int abilities, fl_arr_int lacking, int32_t kind, float heard, double quiet);
int32_t nemi_fdg_sounds_order(fl_arr_int cues, fl_arr_SoundVoice voices, fl_arr_SoundWeapon weapons, fl_arr_int abilities, fl_arr_int lacking, int32_t kind, int32_t command);
int32_t nemi_fdg_sounds_click(SoundVoice v, fl_arr_SoundClicks state, fl_arr_f64 times, double time, int32_t clips);
float nemi_fdg_sounds_cooled(float heat, double seconds);
float nemi_fdg_sounds_level(float heat);
int32_t nemi_fdg_sounds_change(float heat, double calm, bool fights);
SoundEar nemi_fdg_sounds_ear(vec3 target, vec3 eye, float usual);
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
static inline S_game_sounds_SoundVoice fl_in_SoundVoice(SoundVoice v) { S_game_sounds_SoundVoice r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SoundVoice) == sizeof(S_game_sounds_SoundVoice));
static inline SoundAnswer fl_out_SoundAnswer(S_game_sounds_SoundAnswer v) { SoundAnswer r; memcpy(&r, &v, sizeof r); return r; }
static inline S_game_sounds_SoundNews fl_in_SoundNews(SoundNews v) { S_game_sounds_SoundNews r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SoundNews) == sizeof(S_game_sounds_SoundNews));
static inline SoundEar fl_out_SoundEar(S_game_sounds_SoundEar v) { SoundEar r; memcpy(&r, &v, sizeof r); return r; }
static int32_t fl_tramp_bb507b59(void *self, tn_str * b0) {
	int32_t r = ((int32_t (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
	return (int32_t)(r);
}
static void fl_tramp_92103f32(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
__attribute__((visibility("default"))) fl_str nemi_fdg_sounds_cue(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_cue(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_sounds_read(fl_arr_int fl_a0, fl_arr_SoundVoice fl_a1, fl_arr_SoundWeapon fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, fl_arr_u8 fl_a5, fl_arr_TextSpot fl_a6, fl_fn_str__int fl_a7, fl_fn_str__void fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q7 = tn_lib_closure((void *)fl_tramp_bb507b59, (void *)(fl_a7).fn, (fl_a7).ctx);
		void * q8 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a8).fn, (fl_a8).ctx);
		int room = tn_lib_room(7);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundVoice));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_game_sounds_SoundWeapon));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_game_data_TextSpot));
		tn_str * x = f_read_view_sounds(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sounds_for(fl_arr_int fl_a0, fl_arr_SoundVoice fl_a1, fl_arr_SoundWeapon fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundVoice));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_game_sounds_SoundWeapon));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		int32_t x = f_cue_for_view_sounds(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sounds_missing(fl_arr_int fl_a0, fl_arr_SoundVoice fl_a1, fl_arr_SoundWeapon fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, int64_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q5 = (int64_t)(fl_a5);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundVoice));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_game_sounds_SoundWeapon));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		int32_t x = f_missing_view_sounds(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sounds_plain(fl_arr_int fl_a0, fl_arr_SoundVoice fl_a1, fl_arr_SoundWeapon fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundVoice));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_game_sounds_SoundWeapon));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		int32_t x = f_plain_view_sounds(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) SoundAnswer nemi_fdg_sounds_answer(fl_arr_int fl_a0, fl_arr_SoundVoice fl_a1, fl_arr_SoundWeapon fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, SoundNews fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_game_sounds_SoundNews q5 = fl_in_SoundNews(fl_a5);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundVoice));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_game_sounds_SoundWeapon));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		S_game_sounds_SoundAnswer x = f_answer_view_sounds(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		SoundAnswer r = fl_out_SoundAnswer(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SoundAnswer r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_sounds_alarm(fl_arr_int fl_a0, fl_arr_SoundVoice fl_a1, fl_arr_SoundWeapon fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, int32_t fl_a5, float fl_a6, double fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q5 = (int32_t)(fl_a5);
		float q6 = (float)(fl_a6);
		double q7 = (double)(fl_a7);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundVoice));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_game_sounds_SoundWeapon));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		int32_t x = f_alarm_view_sounds(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sounds_order(fl_arr_int fl_a0, fl_arr_SoundVoice fl_a1, fl_arr_SoundWeapon fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundVoice));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_game_sounds_SoundWeapon));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		int32_t x = f_order_view_sounds(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sounds_click(SoundVoice fl_a0, fl_arr_SoundClicks fl_a1, fl_arr_f64 fl_a2, double fl_a3, int32_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_game_sounds_SoundVoice q0 = fl_in_SoundVoice(fl_a0);
		double q3 = (double)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_sounds_SoundClicks));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		int32_t x = f_click_view_sounds(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) float nemi_fdg_sounds_cooled(float fl_a0, double fl_a1) {
	{
		tn_lib_ok(); // a short call
		float x = f_cooled_view_sounds((float)(fl_a0), (double)(fl_a1));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) float nemi_fdg_sounds_level(float fl_a0) {
	{
		tn_lib_ok(); // a short call
		float x = f_level_view_sounds((float)(fl_a0));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_sounds_change(float fl_a0, double fl_a1, bool fl_a2) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_change_view_sounds((float)(fl_a0), (double)(fl_a1), (uint8_t)((fl_a2) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) SoundEar nemi_fdg_sounds_ear(vec3 fl_a0, vec3 fl_a1, float fl_a2) {
	{
		tn_lib_ok(); // a short call
		S_game_sounds_SoundEar x = f_ear_view_sounds(fl_in_vec3(fl_a0), fl_in_vec3(fl_a1), (float)(fl_a2));
		return fl_out_SoundEar(x);
	}
}
