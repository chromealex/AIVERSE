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
typedef struct S_overlay_look_OverlayTint S_overlay_look_OverlayTint;
typedef struct S_overlay_look_OverlayStyle S_overlay_look_OverlayStyle;
typedef struct S_overlay_look_OverlayEvent S_overlay_look_OverlayEvent;
typedef struct S_overlay_look_OverlayRow S_overlay_look_OverlayRow;
typedef struct S_overlay_look_Reader S_overlay_look_Reader;
typedef struct S_overlay_look_Pair S_overlay_look_Pair;
typedef struct S_overlay_look_Texts S_overlay_look_Texts;
typedef struct S_overlay_look_Filter S_overlay_look_Filter;
typedef struct S_overlay_look_Condition S_overlay_look_Condition;
typedef struct S_overlay_look_Stop S_overlay_look_Stop;
typedef struct S_overlay_look_Kinds S_overlay_look_Kinds;
typedef struct S_overlay_look__Entry S_overlay_look__Entry;
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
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
struct S_overlay_look_Pair { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_Pair) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Pair, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Pair, f1) == 4, "layout");
_Static_assert(sizeof(struct S_overlay_look_Pair) == 8, "layout");
#endif
struct S_overlay_look_Texts { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_Texts) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Texts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Texts, f1) == 4, "layout");
_Static_assert(sizeof(struct S_overlay_look_Texts) == 8, "layout");
#endif
struct S_overlay_look_Stop { float f0; S_overlay_look_OverlayTint f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_Stop) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Stop, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Stop, f1) == 4, "layout");
_Static_assert(sizeof(struct S_overlay_look_Stop) == 20, "layout");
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
struct S_overlay_look_Reader { S_game_rows_Doc * f0; tn_str * f1; tn_arr * f2; tn_str * f3; void * f4; void * f5; tn_arr * f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_Reader) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Reader, f7) == 56, "layout");
struct S_overlay_look_Filter { tn_arr * f0; tn_arr * f1; int64_t f2; int32_t f3; int32_t f4; int32_t f5; float f6; float f7; };
_Static_assert((sizeof(struct S_overlay_look_Filter) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Filter, f7) == 40, "layout");
struct S_overlay_look_Condition { S_overlay_look_Filter * f7; tn_arr * f8; int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; int32_t f9; int32_t f10; };
_Static_assert((sizeof(struct S_overlay_look_Condition) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f7) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f8) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Condition, f10) == 48, "layout");
#else
struct S_overlay_look_Filter { int64_t f2; tn_arr * f0; tn_arr * f1; int32_t f3; int32_t f4; int32_t f5; float f6; float f7; };
struct S_overlay_look_Condition { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; S_overlay_look_Filter * f7; tn_arr * f8; int32_t f9; int32_t f10; };
#endif
struct S_overlay_look_Kinds { tn_arr * f0; S_overlay_look_Filter * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_overlay_look_Kinds) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Kinds, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look_Kinds, f1) == 8, "layout");
struct S_overlay_look__Entry { tn_str * f0; tn_arr * f3; int32_t f1; int32_t f2; uint8_t f4; uint8_t f5; };
_Static_assert((sizeof(struct S_overlay_look__Entry) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look__Entry, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look__Entry, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look__Entry, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look__Entry, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look__Entry, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_overlay_look__Entry, f5) == 25, "layout");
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
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_15;
_Static_assert((sizeof(V_caa9cd69_15) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_15, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_24;
_Static_assert((sizeof(V_93a359bc_24) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_24, f0) == 8, "layout");
#else
struct S_overlay_look__Entry { tn_str * f0; int32_t f1; int32_t f2; tn_arr * f3; uint8_t f4; uint8_t f5; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_15;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_24;
#endif
static S_game_rows_Doc * f__rows_of_view_overlays(tn_arr * v0, tn_arr * v1);
static tn_str * f_usual_view_overlays(void);
static tn_str * f_templates_view_overlays(void);
static tn_enum * f_read_view_overlays(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, void * v6, void * v7);
static tn_arr * f_merged_view_overlays(tn_arr * v0, tn_arr * v1);
static tn_arr * f_changes_view_overlays(tn_arr * v0, tn_arr * v1);
static tn_arr * f_way_back_view_overlays(tn_arr * v0, int32_t v1);
static tn_str * f_fault_view_overlays(tn_arr * v0, tn_arr * v1, void * v2);
static tn_str * f_players_view_overlays(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_event_kind_view_overlays(tn_str * v0);
static tn_str * f_event_name_view_overlays(int32_t v0);
static tn_arr * f_bytes_of_game_data(tn_str * v0);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline uint8_t f_flag_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_overlay_look_Reader * f__reader_overlay_look(S_game_rows_Doc * v0, tn_str * v1, void * v2, void * v3);
static void f__enter_overlay_look(S_overlay_look_Reader * v0, int32_t v1);
static void f__leave_overlay_look(S_overlay_look_Reader * v0);
static void f__wrong_overlay_look(S_overlay_look_Reader * v0, tn_str * v1);
static void f__wrong_above(S_overlay_look_Reader * v0, int32_t v1, tn_str * v2);
static inline int32_t f__small_overlay_look(int32_t v0);
static inline int32_t f__which_overlay_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, uint8_t v3);
static tn_str * f__said_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline int32_t f__next_overlay_look(S_game_rows_Doc * v0, int32_t v1);
static inline float f__f32_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline int32_t f__whole_overlay_look(float v0);
static inline int32_t f__truth_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline S_overlay_look_Pair f__pair_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline S_overlay_look_Texts f__texts_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline int32_t f__digit_overlay_look(int32_t v0);
static inline S_overlay_look_OverlayTint f__hex_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline S_overlay_look_OverlayTint f__tint_overlay_look(float v0, float v1, float v2);
static inline S_overlay_look_OverlayTint f__any_colour(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline uint8_t f__is_player(S_overlay_look_OverlayTint v0);
static inline S_overlay_look_OverlayTint f__colour_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline S_overlay_look_OverlayTint f__or_white(S_overlay_look_OverlayTint v0);
static S_overlay_look_Filter * f__filter_overlay_look(void);
static void f__put_overlay_look(S_overlay_look_Reader * v0, int32_t v1);
static void f__put_all_overlay_look(S_overlay_look_Reader * v0, tn_arr * v1);
static void f__put_filter(S_overlay_look_Reader * v0, S_overlay_look_Filter * v1);
static void f__types(S_overlay_look_Reader * v0, S_game_rows_At v1, S_overlay_look_Filter * v2);
static inline int32_t f__relations_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static tn_str * f__listed_overlay_look(tn_str * v0);
static void f__flags_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, S_overlay_look_Filter * v2);
static inline int32_t f__index_overlay_look(tn_str * v0, tn_str * v1);
static inline uint8_t f__filter_part(S_overlay_look_Reader * v0, int32_t v1, S_overlay_look_Filter * v2);
static S_overlay_look_Filter * f__read_filter(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline uint8_t f__says_nothing(S_overlay_look_Filter * v0);
static inline int32_t f__key_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline int32_t f__leading(tn_str * v0, int32_t v1);
static S_overlay_look_Condition * f__condition_overlay_look(int32_t v0);
static inline int32_t f__put_condition(S_overlay_look_Reader * v0, S_overlay_look_Condition * v1);
static inline int32_t f__put_plain(S_overlay_look_Reader * v0, int32_t v1);
static inline int32_t f__states_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static void f__conditions_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static void f__conditions_of(S_overlay_look_Reader * v0, S_game_rows_At v1, int32_t v2);
static void f__named_conditions(S_overlay_look_Reader * v0, S_game_rows_At v1);
static void f__named_overlay_look(S_overlay_look_Reader * v0, int32_t v1);
static void f__variable_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static S_overlay_look_Filter * f__anchor_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2);
static inline uint8_t f__of_entities(int32_t v0);
static void f__shape_of(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3);
static void f__only_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_str * v2);
static void f__radius_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2);
static void f__shape_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3);
static void f__put_colour(tn_arr * v0, int32_t v1, S_overlay_look_OverlayTint v2);
static void f__colours_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2);
static void f__stops_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2);
static void f__style_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3);
static void f__style_number(int32_t v0, float v1, tn_arr * v2);
static inline int32_t f_event_kind_overlay_look(tn_str * v0);
static tn_str * f_event_name_overlay_look(int32_t v0);
static inline int32_t f__event_of(S_overlay_look_Reader * v0, S_game_rows_At v1);
static void f__event_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, S_overlay_look_Kinds * v3);
static inline int32_t f__order_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1);
static inline S_game_rows_At f__part_overlay_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static tn_enum * f_read_overlay_look(S_game_rows_Doc * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, void * v6);
static void f__check_overlay_look(S_overlay_look_Reader * v0, tn_arr * v1, tn_arr * v2);
static void f__hears_nothing(int32_t v0, tn_str * v1);
static tn_arr * f__entries_overlay_look(S_game_rows_Doc * v0, tn_arr * v1);
static void f__copy_value(S_game_rows_Doc * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f__same_name(S_game_rows_Doc * v0, int32_t v1, int32_t v2);
static void f__lay_overlay_look(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4);
static void f__put_entry(S_game_rows_Doc * v0, S_overlay_look__Entry * v1, tn_arr * v2);
static tn_arr * f_merged_overlay_look(S_game_rows_Doc * v0, tn_arr * v1);
static tn_arr * f_changes_overlay_look(S_game_rows_Doc * v0, tn_arr * v1);
static tn_arr * f_way_back_overlay_look(tn_arr * v0, int32_t v1);
static void f__put_back(tn_arr * v0, int32_t v1, tn_arr * v2);
static tn_str * f_fault_overlay_look(S_game_rows_Doc * v0, S_game_rows_At v1, S_game_rows_At v2, void * v3);
static tn_str * f__wrong_of(S_game_rows_Doc * v0, int32_t v1, void * v2);
static inline S_overlay_look_OverlayRow f_plain_row(void);
static inline S_overlay_look_OverlayEvent f_plain_event(void);
static inline S_overlay_look_OverlayStyle f_plain_style(void);
static tn_arr * f_usual_players(void);
static tn_str * f_players_overlay_look(S_game_rows_Doc * v0, tn_arr * v1);
static tn_str * f_usual_overlay_texts(void);
static tn_str * f_templates_overlay_texts(void);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static void f__wrong_of_lambda(void * v0, int32_t v1, tn_str * v2);
static inline int64_t f_players_lambda_overlay_look(void * v0, int32_t v1, tn_str * v2);
static void f_players_lambda_overlay_look_n(void * v0, int32_t v1, tn_str * v2);
static tn_enum * f_read_direct_n(S_game_rows_Doc * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, void * v6);
static inline S_game_rows_Doc * f__rows_of_view_overlays(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
return t_1;
}
static tn_str * f_usual_view_overlays(void) {
tn_str * t_1 = f_usual_overlay_texts();
return t_1;
}
static tn_str * f_templates_view_overlays(void) {
tn_str * t_1 = f_templates_overlay_texts();
return t_1;
}
static tn_enum * f_read_view_overlays(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, void * v6, void * v7) {
S_game_rows_Doc * t_1 = f__rows_of_view_overlays(v0, v1);
tn_enum * t_2 = f_read_overlay_look(t_1, v2, v3, v4, v5, v6, v7);
return t_2;
}
static tn_arr * f_merged_view_overlays(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * v2;
S_game_rows_Doc * t_1 = f__rows_of_view_overlays(v0, v1);
v2 = t_1;
tn_arr * t_2 = f_list_of_game_rows(v2, ((S_game_rows_At){ .f0 = 0 }));
tn_arr * t_3 = f_merged_overlay_look(v2, t_2);
return t_3;
}
static tn_arr * f_changes_view_overlays(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * v2;
S_game_rows_Doc * t_1 = f__rows_of_view_overlays(v0, v1);
v2 = t_1;
tn_arr * t_2 = f_list_of_game_rows(v2, ((S_game_rows_At){ .f0 = 0 }));
tn_arr * t_3 = f_changes_overlay_look(v2, t_2);
return t_3;
}
static tn_arr * f_way_back_view_overlays(tn_arr * v0, int32_t v1) {
tn_arr * t_1 = f_way_back_overlay_look(v0, v1);
return t_1;
}
static tn_str * f_fault_view_overlays(tn_arr * v0, tn_arr * v1, void * v2) {
S_game_rows_Doc * v3;
tn_arr * v4;
S_game_rows_Doc * t_1 = f__rows_of_view_overlays(v0, v1);
v3 = t_1;
tn_arr * t_2 = f_list_of_game_rows(v3, ((S_game_rows_At){ .f0 = 0 }));
v4 = t_2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v4->len, 0)) tn_panic(1, 47362080805, t_3, v4->len);
S_game_rows_At t_4 = ((S_game_rows_At *)v4->p)[t_3];
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v4->len, 0)) tn_panic(1, 47362080805, t_5, v4->len);
S_game_rows_At t_6 = ((S_game_rows_At *)v4->p)[t_5];
tn_str * t_7 = f_fault_overlay_look(v3, t_4, t_6, v2);
return t_7;
}
static tn_str * f_players_view_overlays(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = f__rows_of_view_overlays(v0, v1);
tn_ks = ks; tn_ksd = 0;
tn_str * t_2 = f_players_overlay_look(t_1, v2);
return t_2;
}
static inline int32_t f_event_kind_view_overlays(tn_str * v0) {
int32_t t_1 = f_event_kind_overlay_look(v0);
return t_1;
}
static tn_str * f_event_name_view_overlays(int32_t v0) {
tn_str * t_1 = f_event_name_overlay_look(v0);
return t_1;
}
static tn_arr * f_bytes_of_game_data(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_del_arr_fill(t_1, &(uint8_t){ 0 }, 1, 5172, 9395241279);
v1 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) {
int64_t t_7 = (int64_t)v2;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 9395241280, t_8, l_6);
int32_t t_9 = (uint8_t)((char *)d_6)[t_8];
((tn_u8 *)d_5)[t_7] = t_9;
}
} else {
for (v2 = 0; v2 < t_4; v2++) {
int64_t t_10 = (int64_t)v2;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_6, 0)) tn_panic(1, 9395241280, t_11, l_6);
int32_t t_12 = (uint8_t)((char *)d_6)[t_11];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 9395241280, t_10, l_5);
((tn_u8 *)d_5)[t_10] = t_12;
}

}

return v1;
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
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 5172, 81570824229);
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
static inline S_overlay_look_Reader * f__reader_overlay_look(S_game_rows_Doc * v0, tn_str * v1, void * v2, void * v3) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5177, 16408117367);
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 5182, 16408117367);
S_overlay_look_Reader * t_4 = tn_alloc(sizeof(S_overlay_look_Reader));
t_4->f0 = v0;
t_4->f1 = v1;
t_4->f2 = t_1;
t_4->f3 = ((tn_str *)&s_2);
t_4->f4 = v2;
t_4->f5 = v3;
t_4->f6 = t_3;
t_4->f7 = 0;
return t_4;
}
static inline void f__enter_overlay_look(S_overlay_look_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
tn_del_alive(t_1, 0, 16408117369);
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
((int32_t *)t_1->p)[t_1->len++] = v1;
}
static inline void f__leave_overlay_look(S_overlay_look_Reader * v0) {
tn_arr * t_1 = v0->f2;
if (__builtin_expect(t_1->len == 0, 0)) tn_panic(4, 16408117371, 0, 0);
int32_t t_2 = ((int32_t *)t_1->p)[--t_1->len];
}
static void f__wrong_overlay_look(S_overlay_look_Reader * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
f__wrong_above(v0, 0, v1);
}
static void f__wrong_above(S_overlay_look_Reader * v0, int32_t v1, tn_str * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_1, ((tn_str *)&s_2)))) {
return;
}
tn_str * t_3 = v0->f1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(1, 8, 16408117378);
#else
tn_arr * t_4 = tn_arr_new(1, 4, 16408117378);
#endif
((tn_str * *)t_4->p)[0] = t_3;
v3 = t_4;
tn_arr * t_5 = v0->f2;
int32_t t_6 = t_5->len;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, v1, &t_7), 0)) tn_panic(217, 16408117379, 0, 0);
int32_t t_8 = t_7;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v4 = 0; v4 < t_8; v4++) { tn_release(m_9); tn_del_round(dr_10);
tn_arr * t_11 = v0->f2;
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16408117380, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
v5 = t_13;
v6 = ((-1) - v5);
if ((v5 < 0)) {
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 91,0 } };
_Alignas(8) char b_15[72];
tn_str * t_16 = tn_str_int_at(b_15, v6);
static const struct { int32_t len; char d[2]; } s_17 = { 1, { 93,0 } };
tn_str * t_18 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_14), t_16, ((tn_str *)&s_17) }, 3);
tn_str * t_19 = tn_keep_str(t_18, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_19;
} else {
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 46,0 } };
S_game_rows_Doc * t_21 = v0->f0;
tn_str * t_22 = f_text_of_game_rows(t_21, v5);
tn_str * t_23 = tn_concat(((tn_str *)&s_20), t_22);
tn_str * t_24 = tn_keep_str(t_23, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_24;
}
}
tn_release(m_9); tn_del_round(dr_10);
}
tn_side_exit(&sv0); tn_del_out(dr_10);
static const struct { int32_t len; char d[3]; } s_25 = { 2, { 58,32,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_str * *)v3->p)[v3->len++] = ((tn_str *)&s_25);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_str * *)v3->p)[v3->len++] = v2;
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
tn_str * t_27 = tn_join(v3, ((tn_str *)&s_26));
tn_str * t_28 = tn_keep_ks(t_27, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_28;
}
static inline int32_t f__small_overlay_look(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 >= 65);
if (t_2) {
t_2 = (v0 <= 90);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v0, 32, &t_4), 0)) tn_panic(217, 16408117391, 0, 0);
t_1 = t_4;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline int32_t f__which_overlay_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, uint8_t v3) {
S_game_data_TextSpot v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t v11;
int32_t v12;
int32_t v13;
int32_t t_1 = v1.f0;
if ((t_1 < 0)) {
return (-1);
}
tn_arr * t_2 = v0->f2;
int32_t t_3 = v1.f0;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16408117396, t_4, t_2->len);
S_game_data_TextSpot t_5 = ((S_game_data_TextSpot *)t_2->p)[t_4];
v4 = t_5;
int32_t t_6 = v4.f2;
int32_t t_7 = v4.f1;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_6, t_7, &t_8), 0)) tn_panic(217, 16408117397, 0, 0);
v5 = t_8;
if ((v5 == 0)) {
return (-1);
}
tn_arr * t_9;
int32_t t_10 = v4.f3;
uint8_t t_11 = (t_10 > 0);
switch (t_11) {
case INT64_C(1):
{
tn_arr * t_12 = v0->f1;
t_9 = t_12;
break;
}
default: {
tn_arr * t_13 = v0->f0;
t_9 = t_13;
break;
}
}
v6 = t_9;
int32_t t_14;
uint8_t t_15 = v3;
switch (t_15) {
case INT64_C(1):
{
int32_t t_16 = v4.f1;
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408117400, t_17, v6->len);
int32_t t_18 = ((tn_u8 *)v6->p)[t_17];
int32_t t_19 = f__small_overlay_look(t_18);
t_14 = t_19;
break;
}
default: {
int32_t t_20 = v4.f1;
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408117400, t_21, v6->len);
int32_t t_22 = ((tn_u8 *)v6->p)[t_21];
t_14 = t_22;
break;
}
}
v7 = t_14;
int32_t t_23 = v2->len;
v8 = t_23;
v9 = 0;
v10 = 0;
int64_t l_24 = v6->len; void *d_24 = (void *)v6->p;
int64_t l_25 = v2->len; void *d_25 = (void *)v2->d;
for (;;) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v9, v5, &t_26), 0)) tn_panic(217, 16408117404, 0, 0);
if (!(t_26 <= v8)) break;
int64_t t_27 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_25, 0)) tn_panic(1, 16408117405, t_27, l_25);
int32_t t_28 = (uint8_t)((char *)d_25)[t_27];
uint8_t t_29 = (t_28 == v7);
if (t_29) {
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v9, v5, &t_30), 0)) tn_panic(217, 16408117405, 0, 0);
uint8_t t_31 = (t_30 == v8);
if (!t_31) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v9, v5, &t_32), 0)) tn_panic(217, 16408117405, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_25, 0)) tn_panic(1, 16408117405, t_33, l_25);
int32_t t_34 = (uint8_t)((char *)d_25)[t_33];
t_31 = (t_34 == 32);
}
t_29 = t_31;
}
if (t_29) {
v11 = 1;
int32_t t_35 = v5;
{
for (v12 = 0; v12 < t_35; v12++) {
int32_t t_36 = v4.f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, v12, &t_37), 0)) tn_panic(217, 16408117408, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_24, 0)) tn_panic(1, 16408117408, t_38, l_24);
int32_t t_39 = ((tn_u8 *)d_24)[t_38];
v13 = t_39;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v9, v12, &t_40), 0)) tn_panic(217, 16408117409, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_25, 0)) tn_panic(1, 16408117409, t_41, l_25);
int32_t t_42 = (uint8_t)((char *)d_25)[t_41];
int32_t t_43;
uint8_t t_44 = v3;
switch (t_44) {
case INT64_C(1):
{
int32_t t_45 = f__small_overlay_look(v13);
t_43 = t_45;
break;
}
default: {
t_43 = v13;
break;
}
}
if ((t_42 != t_43)) {
v11 = 0;
break;
}
}

}

if (v11) {
return v10;
}
}
for (;;) {
uint8_t t_46 = (v9 < v8);
if (t_46) {
int64_t t_47 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_25, 0)) tn_panic(1, 16408117416, t_47, l_25);
int32_t t_48 = (uint8_t)((char *)d_25)[t_47];
t_46 = (t_48 != 32);
}
if (!t_46) break;
v9 = (v9 + 1);
}


int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_49), 0)) tn_panic(217, 16408117417, 0, 0);
v9 = t_49;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_50), 0)) tn_panic(217, 16408117418, 0, 0);
v10 = t_50;
}


return (-1);
}
static tn_str * f__said_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
S_game_rows_Doc * t_1 = v0->f0;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_word_game_rows(t_1, v1, ((tn_str *)&s_2));
return t_3;
}
static inline int32_t f__next_overlay_look(S_game_rows_Doc * v0, int32_t v1) {
int32_t t_1;
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16408117425, t_3, t_2->len);
int32_t t_4 = ((S_game_data_TextSpot *)t_2->p)[t_3].f0;
uint8_t t_5 = (t_4 < 4);
switch (t_5) {
case INT64_C(1):
{
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_6), 0)) tn_panic(217, 16408117425, 0, 0);
t_1 = t_6;
break;
}
default: {
int32_t t_7 = f_after_game_rows(v0, v1);
t_1 = t_7;
break;
}
}
return t_1;
}
static inline float f__f32_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
if ((t_2 == 2)) {
S_game_rows_Doc * t_3 = v0->f0;
double t_4 = f_number_game_rows(t_3, v1);
return ((float)t_4);
}
static const struct { int32_t len; char d[18]; } s_5 = { 17, { 101,120,112,101,99,116,101,100,32,97,32,110,117,109,98,101,114,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_5));
return (0.0f);
}
static inline int32_t f__whole_overlay_look(float v0) {
int32_t t_1;
uint8_t t_2 = (v0 > (-2000000000.0f));
if (t_2) {
t_2 = (v0 < (2000000000.0f));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = tn_f2i32(v0);
t_1 = t_4;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = ((uint8_t)tn_lt_f32((0.0f), v0));
switch (t_6) {
case INT64_C(1):
{
t_5 = 2000000000;
break;
}
default: {
t_5 = (-2000000000);
break;
}
}
t_1 = t_5;
break;
}
}
return t_1;
}
static inline int32_t f__truth_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
if ((t_2 == 1)) {
int32_t t_3;
S_game_rows_Doc * t_4 = v0->f0;
uint8_t t_5 = f_flag_game_rows(t_4, v1, 0);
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
return t_3;
}
static const struct { int32_t len; char d[23]; } s_7 = { 22, { 101,120,112,101,99,116,101,100,32,116,114,117,101,32,111,114,32,102,97,108,115,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_7));
return 0;
}
static inline S_overlay_look_Pair f__pair_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
float v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
if ((t_2 == 2)) {
tn_ks = ks; tn_ksd = ksd;
float t_3 = f__f32_overlay_look(v0, v1);
v2 = t_3;
return ((S_overlay_look_Pair){ .f0 = v2, .f1 = v2 });
}
S_game_rows_Doc * t_4 = v0->f0;
int32_t t_5 = f_kind_of_game_rows(t_4, v1);
uint8_t t_6 = (t_5 != 4);
if (!t_6) {
S_game_rows_Doc * t_7 = v0->f0;
int32_t t_8 = f_size_of_game_rows(t_7, v1);
t_6 = (t_8 != 2);
}
if (t_6) {
static const struct { int32_t len; char d[16]; } s_9 = { 15, { 101,120,112,101,99,116,101,100,32,91,97,44,32,98,93,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_9));
return ((S_overlay_look_Pair){ .f0 = (0.0f), .f1 = (0.0f) });
}
int32_t t_10 = v1.f0;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 16408117454, 0, 0);
v3 = t_11;
tn_ks = ks; tn_ksd = ksd;
float t_12 = f__f32_overlay_look(v0, ((S_game_rows_At){ .f0 = v3 }));
S_game_rows_Doc * t_13 = v0->f0;
int32_t t_14 = f__next_overlay_look(t_13, v3);
tn_ks = ks; tn_ksd = ksd;
float t_15 = f__f32_overlay_look(v0, ((S_game_rows_At){ .f0 = t_14 }));
return ((S_overlay_look_Pair){ .f0 = t_12, .f1 = t_15 });
}
static inline S_overlay_look_Texts f__texts_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
v2 = t_2;
if ((v2 == 3)) {
int32_t t_3 = v1.f0;
return ((S_overlay_look_Texts){ .f0 = t_3, .f1 = 1 });
}
if ((v2 != 4)) {
static const struct { int32_t len; char d[39]; } s_4 = { 38, { 101,120,112,101,99,116,101,100,32,97,32,115,116,114,105,110,103,32,111,114,32,97,32,108,105,115,116,32,111,102,32,115,116,114,105,110,103,115,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_4));
return ((S_overlay_look_Texts){ .f0 = 0, .f1 = 0 });
}
S_game_rows_Doc * t_5 = v0->f0;
int32_t t_6 = f_size_of_game_rows(t_5, v1);
v3 = t_6;
int32_t t_7 = v3;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
{
for (v4 = 0; v4 < t_7; v4++) { tn_release(m_8); tn_del_round(dr_9); tn_side_round(&sv0);
S_game_rows_Doc * t_10 = v0->f0;
tn_arr * t_11 = t_10->f2;
int32_t t_12 = v1.f0;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 16408117470, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, v4, &t_14), 0)) tn_panic(217, 16408117470, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16408117470, t_15, t_11->len);
int32_t t_16 = ((S_game_data_TextSpot *)t_11->p)[t_15].f0;
if ((t_16 != 3)) {
static const struct { int32_t len; char d[17]; } s_17 = { 16, { 101,120,112,101,99,116,101,100,32,115,116,114,105,110,103,115,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, ((tn_str *)&s_17));
S_overlay_look_Texts t_18 = ((S_overlay_look_Texts){ .f0 = 0, .f1 = 0 });
tn_side_exit(&sv0);
S_overlay_look_Texts t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
}
tn_release(m_8); tn_del_round(dr_9); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_9);
int32_t t_20 = v1.f0;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 16408117475, 0, 0);
return ((S_overlay_look_Texts){ .f0 = t_21, .f1 = v3 });
}
static inline int32_t f__digit_overlay_look(int32_t v0) {
int32_t v1;
uint8_t t_1 = (v0 >= 48);
if (t_1) {
t_1 = (v0 <= 57);
}
if (t_1) {
return (v0 - 48);
}
int32_t t_2 = f__small_overlay_look(v0);
v1 = t_2;
int32_t t_3;
uint8_t t_4 = (v1 >= 97);
if (t_4) {
t_4 = (v1 <= 102);
}
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v1, 97, &t_6), 0)) tn_panic(217, 16408117481, 0, 0);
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
static inline S_overlay_look_OverlayTint f__hex_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
tn_str * v2;
int32_t v3;
uint8_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = f__said_overlay_look(v0, v1);
v2 = t_1;
int32_t t_2 = v2->len;
v3 = (t_2 - 1);
uint8_t t_3 = (v3 == 3);
if (!t_3) {
t_3 = (v3 == 4);
}
v4 = t_3;
tn_arr * t_4 = tn_del_arr_new(0, 4, 4, 5180, 16408117488);
((float *)t_4->p)[0] = (1.0f);
((float *)t_4->p)[1] = (1.0f);
((float *)t_4->p)[2] = (1.0f);
((float *)t_4->p)[3] = (1.0f);
v5 = t_4;
uint8_t t_5 = (!v4);
if (t_5) {
t_5 = (v3 != 6);
}
uint8_t t_6 = t_5;
if (t_6) {
t_6 = (v3 != 8);
}
if (t_6) {
static const struct { int32_t len; char d[17]; } s_7 = { 16, { 98,97,100,32,104,101,120,32,99,111,108,111,117,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 39,0 } };
tn_str * t_9 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_7), v2, ((tn_str *)&s_8) }, 3);
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, t_9);
return ((S_overlay_look_OverlayTint){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f), .f3 = (1.0f) });
}
int32_t t_10;
uint8_t t_11 = v4;
switch (t_11) {
case INT64_C(1):
{
t_10 = v3;
break;
}
default: {
t_10 = (v3 / 2);
break;
}
}
int32_t t_12 = t_10;
int64_t l_13 = v5->len; void *d_13 = (void *)v5->p;
int64_t l_14 = v2->len; void *d_14 = (void *)v2->d;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_12, l_13), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_12; v6++) { tn_release(m_15); tn_del_round(dr_16); tn_side_round(&sv0);
int32_t t_17;
uint8_t t_18 = v4;
switch (t_18) {
case INT64_C(1):
{
t_17 = (v6 + 1);
break;
}
default: {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_19), 0)) tn_panic(217, 16408117494, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 16408117494, 0, 0);
t_17 = t_20;
break;
}
}
int64_t t_21 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_14, 0)) tn_panic(1, 16408117494, t_21, l_14);
int32_t t_22 = (uint8_t)((char *)d_14)[t_21];
int32_t t_23 = f__digit_overlay_look(t_22);
v7 = t_23;
int32_t t_24;
uint8_t t_25 = v4;
switch (t_25) {
case INT64_C(1):
{
t_24 = v7;
break;
}
default: {
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_26), 0)) tn_panic(217, 16408117495, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 2, &t_27), 0)) tn_panic(217, 16408117495, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_14, 0)) tn_panic(1, 16408117495, t_28, l_14);
int32_t t_29 = (uint8_t)((char *)d_14)[t_28];
int32_t t_30 = f__digit_overlay_look(t_29);
t_24 = t_30;
break;
}
}
v8 = t_24;
uint8_t t_31 = (v7 < 0);
if (!t_31) {
t_31 = (v8 < 0);
}
if (t_31) {
static const struct { int32_t len; char d[17]; } s_32 = { 16, { 98,97,100,32,104,101,120,32,99,111,108,111,117,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 39,0 } };
tn_str * t_34 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_32), v2, ((tn_str *)&s_33) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, t_34);
break;
}
int64_t t_35 = (int64_t)v6;
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(v7, 16, &t_36), 0)) tn_panic(217, 16408117500, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, v8, &t_37), 0)) tn_panic(217, 16408117500, 0, 0);
((float *)d_13)[t_35] = (((float)t_37) / (255.0f));
}
} else {
for (v6 = 0; v6 < t_12; v6++) { tn_release(m_15); tn_del_round(dr_16); tn_side_round(&sv0);
int32_t t_38;
uint8_t t_39 = v4;
switch (t_39) {
case INT64_C(1):
{
t_38 = (v6 + 1);
break;
}
default: {
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_40), 0)) tn_panic(217, 16408117494, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, 1, &t_41), 0)) tn_panic(217, 16408117494, 0, 0);
t_38 = t_41;
break;
}
}
int64_t t_42 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_14, 0)) tn_panic(1, 16408117494, t_42, l_14);
int32_t t_43 = (uint8_t)((char *)d_14)[t_42];
int32_t t_44 = f__digit_overlay_look(t_43);
v7 = t_44;
int32_t t_45;
uint8_t t_46 = v4;
switch (t_46) {
case INT64_C(1):
{
t_45 = v7;
break;
}
default: {
int32_t t_47; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_47), 0)) tn_panic(217, 16408117495, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, 2, &t_48), 0)) tn_panic(217, 16408117495, 0, 0);
int64_t t_49 = (int64_t)t_48;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_14, 0)) tn_panic(1, 16408117495, t_49, l_14);
int32_t t_50 = (uint8_t)((char *)d_14)[t_49];
int32_t t_51 = f__digit_overlay_look(t_50);
t_45 = t_51;
break;
}
}
v8 = t_45;
uint8_t t_52 = (v7 < 0);
if (!t_52) {
t_52 = (v8 < 0);
}
if (t_52) {
static const struct { int32_t len; char d[17]; } s_53 = { 16, { 98,97,100,32,104,101,120,32,99,111,108,111,117,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 39,0 } };
tn_str * t_55 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_53), v2, ((tn_str *)&s_54) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, t_55);
break;
}
int64_t t_56 = (int64_t)v6;
int32_t t_57; if (__builtin_expect(__builtin_mul_overflow(v7, 16, &t_57), 0)) tn_panic(217, 16408117500, 0, 0);
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_57, v8, &t_58), 0)) tn_panic(217, 16408117500, 0, 0);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_13, 0)) tn_panic(1, 16408117500, t_56, l_13);
((float *)d_13)[t_56] = (((float)t_58) / (255.0f));
}
tn_release(m_15); tn_del_round(dr_16); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_16);
int64_t t_59 = (int64_t)0;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117502, t_59, v5->len);
float t_60 = ((float *)v5->p)[t_59];
int64_t t_61 = (int64_t)1;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117502, t_61, v5->len);
float t_62 = ((float *)v5->p)[t_61];
int64_t t_63 = (int64_t)2;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117502, t_63, v5->len);
float t_64 = ((float *)v5->p)[t_63];
int64_t t_65 = (int64_t)3;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117502, t_65, v5->len);
float t_66 = ((float *)v5->p)[t_65];
return ((S_overlay_look_OverlayTint){ .f0 = t_60, .f1 = t_62, .f2 = t_64, .f3 = t_66 });
}
static inline S_overlay_look_OverlayTint f__tint_overlay_look(float v0, float v1, float v2) {
return ((S_overlay_look_OverlayTint){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = (1.0f) });
}
static inline S_overlay_look_OverlayTint f__any_colour(S_overlay_look_Reader * v0, S_game_rows_At v1) {
S_overlay_look_OverlayTint v2;
int32_t v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
uint8_t v7;
int32_t v8;
int32_t v9;
S_game_data_TextSpot v10;
int32_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_overlay_look_OverlayTint t_1 = f__tint_overlay_look((1.0f), (1.0f), (1.0f));
v2 = t_1;
S_game_rows_Doc * t_2 = v0->f0;
int32_t t_3 = f_kind_of_game_rows(t_2, v1);
v3 = t_3;
if ((v3 == 4)) {
S_game_rows_Doc * t_4 = v0->f0;
int32_t t_5 = f_size_of_game_rows(t_4, v1);
v4 = t_5;
uint8_t t_6 = (v4 != 3);
if (t_6) {
t_6 = (v4 != 4);
}
if (t_6) {
static const struct { int32_t len; char d[35]; } s_7 = { 34, { 101,120,112,101,99,116,101,100,32,91,114,44,32,103,44,32,98,93,32,111,114,32,91,114,44,32,103,44,32,98,44,32,97,93,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_7));
return v2;
}
tn_arr * t_8 = tn_del_arr_new(0, 4, 4, 5180, 16408117519);
((float *)t_8->p)[0] = (1.0f);
((float *)t_8->p)[1] = (1.0f);
((float *)t_8->p)[2] = (1.0f);
((float *)t_8->p)[3] = (1.0f);
v5 = t_8;
int32_t t_9 = v1.f0;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 16408117520, 0, 0);
v6 = t_10;
v7 = 0;
int32_t t_11 = v4;
int64_t l_12 = v5->len; void *d_12 = (void *)v5->p;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_13 = tn_mark();
int64_t dr_14 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_11, l_12), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_11; v8++) { tn_release(m_13); tn_del_round(dr_14); tn_side_round(&sv0);
int64_t t_15 = (int64_t)v8;
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
float t_16 = f__f32_overlay_look(v0, ((S_game_rows_At){ .f0 = v6 }));
((float *)d_12)[t_15] = t_16;
uint8_t t_17 = v7;
if (!t_17) {
float t_18 = ((float *)d_12)[(int64_t)v8];
t_17 = (t_18 > (1.0f));
}
v7 = t_17;
S_game_rows_Doc * t_19 = v0->f0;
int32_t t_20 = f__next_overlay_look(t_19, v6);
v6 = t_20;
}
} else {
for (v8 = 0; v8 < t_11; v8++) { tn_release(m_13); tn_del_round(dr_14); tn_side_round(&sv0);
int64_t t_21 = (int64_t)v8;
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
float t_22 = f__f32_overlay_look(v0, ((S_game_rows_At){ .f0 = v6 }));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_12, 0)) tn_panic(1, 16408117523, t_21, l_12);
((float *)d_12)[t_21] = t_22;
uint8_t t_23 = v7;
if (!t_23) {
int64_t t_24 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_12, 0)) tn_panic(1, 16408117524, t_24, l_12);
float t_25 = ((float *)d_12)[t_24];
t_23 = (t_25 > (1.0f));
}
v7 = t_23;
S_game_rows_Doc * t_26 = v0->f0;
int32_t t_27 = f__next_overlay_look(t_26, v6);
v6 = t_27;
}
tn_release(m_13); tn_del_round(dr_14); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_14);
if (v7) {
int32_t t_28 = v4;
int64_t l_29 = v5->len; void *d_29 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_28, l_29), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_28; v9++) {
int64_t t_30 = (int64_t)v9;
float t_31 = ((float *)d_29)[(int64_t)v9];
((float *)d_29)[t_30] = (t_31 / (255.0f));
}
} else {
for (v9 = 0; v9 < t_28; v9++) {
int64_t t_32 = (int64_t)v9;
int64_t t_33 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_29, 0)) tn_panic(1, 16408117527, t_33, l_29);
float t_34 = ((float *)d_29)[t_33];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_29, 0)) tn_panic(1, 16408117527, t_32, l_29);
((float *)d_29)[t_32] = (t_34 / (255.0f));
}

}

}
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117528, t_35, v5->len);
float t_36 = ((float *)v5->p)[t_35];
int64_t t_37 = (int64_t)1;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117528, t_37, v5->len);
float t_38 = ((float *)v5->p)[t_37];
int64_t t_39 = (int64_t)2;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117528, t_39, v5->len);
float t_40 = ((float *)v5->p)[t_39];
int64_t t_41 = (int64_t)3;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408117528, t_41, v5->len);
float t_42 = ((float *)v5->p)[t_41];
return ((S_overlay_look_OverlayTint){ .f0 = t_36, .f1 = t_38, .f2 = t_40, .f3 = t_42 });
}
if ((v3 != 3)) {
static const struct { int32_t len; char d[83]; } s_43 = { 82, { 101,120,112,101,99,116,101,100,32,97,32,99,111,108,111,117,114,58,32,91,114,44,32,103,44,32,98,44,32,97,93,32,40,48,46,46,49,41,44,32,34,35,114,114,103,103,98,98,34,44,32,34,35,114,114,103,103,98,98,97,97,34,44,32,97,32,110,97,109,101,32,111,114,32,34,112,108,97,121,101,114,34,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_43));
return v2;
}
S_game_rows_Doc * t_44 = v0->f0;
tn_arr * t_45 = t_44->f2;
int32_t t_46 = v1.f0;
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16408117534, t_47, t_45->len);
S_game_data_TextSpot t_48 = ((S_game_data_TextSpot *)t_45->p)[t_47];
v10 = t_48;
int32_t t_49 = v10.f2;
int32_t t_50 = v10.f1;
uint8_t t_51 = (t_49 > t_50);
if (t_51) {
tn_arr * t_52;
int32_t t_53 = v10.f3;
uint8_t t_54 = (t_53 > 0);
switch (t_54) {
case INT64_C(1):
{
S_game_rows_Doc * t_55 = v0->f0;
tn_arr * t_56 = t_55->f1;
t_52 = t_56;
break;
}
default: {
S_game_rows_Doc * t_57 = v0->f0;
tn_arr * t_58 = t_57->f0;
t_52 = t_58;
break;
}
}
int32_t t_59 = v10.f1;
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16408117535, t_60, t_52->len);
int32_t t_61 = ((tn_u8 *)t_52->p)[t_60];
t_51 = (t_61 == 35);
}
if (t_51) {
tn_ks = ks; tn_ksd = ksd;
S_overlay_look_OverlayTint t_62 = f__hex_overlay_look(v0, v1);
return t_62;
}
S_game_rows_Doc * t_63 = v0->f0;
static const struct { int32_t len; char d[82]; } s_64 = { 81, { 112,108,97,121,101,114,32,111,119,110,101,114,32,119,104,105,116,101,32,98,108,97,99,107,32,114,101,100,32,103,114,101,101,110,32,98,108,117,101,32,121,101,108,108,111,119,32,99,121,97,110,32,109,97,103,101,110,116,97,32,111,114,97,110,103,101,32,103,114,97,121,32,103,114,101,121,32,103,111,108,100,0 } };
int32_t t_65 = f__which_overlay_look(t_63, v1, ((tn_str *)&s_64), 1);
v11 = t_65;
uint8_t t_66 = (v11 == 0);
if (!t_66) {
t_66 = (v11 == 1);
}
if (t_66) {
S_overlay_look_OverlayTint t_67 = f__tint_overlay_look((2.0f), (1.0f), (1.0f));
return t_67;
}
if ((v11 == 3)) {
S_overlay_look_OverlayTint t_68 = f__tint_overlay_look((0.0f), (0.0f), (0.0f));
return t_68;
}
if ((v11 == 4)) {
S_overlay_look_OverlayTint t_69 = f__tint_overlay_look((0.95f), (0.25f), (0.2f));
return t_69;
}
if ((v11 == 5)) {
S_overlay_look_OverlayTint t_70 = f__tint_overlay_look((0.3f), (0.9f), (0.35f));
return t_70;
}
if ((v11 == 6)) {
S_overlay_look_OverlayTint t_71 = f__tint_overlay_look((0.25f), (0.5f), (1.0f));
return t_71;
}
if ((v11 == 7)) {
S_overlay_look_OverlayTint t_72 = f__tint_overlay_look((1.0f), (0.9f), (0.25f));
return t_72;
}
if ((v11 == 8)) {
S_overlay_look_OverlayTint t_73 = f__tint_overlay_look((0.3f), (0.9f), (1.0f));
return t_73;
}
if ((v11 == 9)) {
S_overlay_look_OverlayTint t_74 = f__tint_overlay_look((0.9f), (0.3f), (0.9f));
return t_74;
}
if ((v11 == 10)) {
S_overlay_look_OverlayTint t_75 = f__tint_overlay_look((1.0f), (0.6f), (0.15f));
return t_75;
}
uint8_t t_76 = (v11 == 11);
if (!t_76) {
t_76 = (v11 == 12);
}
if (t_76) {
S_overlay_look_OverlayTint t_77 = f__tint_overlay_look((0.6f), (0.6f), (0.6f));
return t_77;
}
if ((v11 == 13)) {
S_overlay_look_OverlayTint t_78 = f__tint_overlay_look((1.0f), (0.8f), (0.2f));
return t_78;
}
if ((v11 < 0)) {
static const struct { int32_t len; char d[17]; } s_79 = { 16, { 117,110,107,110,111,119,110,32,99,111,108,111,117,114,32,39,0 } };
tn_str * t_80 = f__said_overlay_look(v0, v1);
static const struct { int32_t len; char d[2]; } s_81 = { 1, { 39,0 } };
tn_str * t_82 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_79), t_80, ((tn_str *)&s_81) }, 3);
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, t_82);
}
return v2;
}
static inline uint8_t f__is_player(S_overlay_look_OverlayTint v0) {
float t_1 = v0.f0;
return (t_1 == (2.0f));
}
static inline S_overlay_look_OverlayTint f__colour_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
S_overlay_look_OverlayTint v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_overlay_look_OverlayTint t_1 = f__any_colour(v0, v1);
v2 = t_1;
uint8_t t_2 = f__is_player(v2);
if (t_2) {
static const struct { int32_t len; char d[36]; } s_3 = { 35, { 34,112,108,97,121,101,114,34,32,99,111,108,111,117,114,32,105,115,32,110,111,116,32,97,108,108,111,119,101,100,32,104,101,114,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_3));
}
return v2;
}
static inline S_overlay_look_OverlayTint f__or_white(S_overlay_look_OverlayTint v0) {
S_overlay_look_OverlayTint t_1;
uint8_t t_2 = f__is_player(v0);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
S_overlay_look_OverlayTint t_4 = f__tint_overlay_look((1.0f), (1.0f), (1.0f));
t_1 = t_4;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline S_overlay_look_Filter * f__filter_overlay_look(void) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5177, 16408117571);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5177, 16408117571);
S_overlay_look_Filter * t_3 = tn_alloc(sizeof(S_overlay_look_Filter));
t_3->f0 = t_1;
t_3->f1 = t_2;
t_3->f2 = INT64_C(0);
t_3->f3 = 0;
t_3->f4 = 0;
t_3->f5 = 0;
t_3->f6 = (-1.0f);
t_3->f7 = (2.0f);
return t_3;
}
static inline void f__put_overlay_look(S_overlay_look_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f6;
tn_del_alive(t_1, 0, 16408117573);
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
((double *)t_1->p)[t_1->len++] = ((double)v1);
}
static void f__put_all_overlay_look(S_overlay_look_Reader * v0, tn_arr * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_1);
tn_arr * t_2 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { tn_release(m_3); tn_del_round(dr_4);
v2 = ((int32_t *)t_2->p)[it_2];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_overlay_look(v0, v2);
}
tn_release(m_3); tn_del_round(dr_4);
tn_side_exit(&sv0); tn_del_out(dr_4);
}
static void f__put_filter(S_overlay_look_Reader * v0, S_overlay_look_Filter * v1) {
uint8_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f__says_nothing(v1);
uint8_t t_2 = t_1;
if (t_2) {
float t_3 = v1->f6;
t_2 = (t_3 == (-1.0f));
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v1->f7;
t_4 = (t_5 == (2.0f));
}
v2 = t_4;
int32_t t_6;
uint8_t t_7 = v2;
switch (t_7) {
case INT64_C(1):
{
t_6 = 0;
break;
}
default: {
t_6 = 1;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_6);
if (v2) {
return;
}
tn_arr * t_8 = v0->f6;
int64_t t_9 = v1->f2;
tn_del_alive(t_8, 0, 16408117585);
if (__builtin_expect(t_8->len == t_8->cap, 0)) tn_grow_in(t_8, 8, ks);
((double *)t_8->p)[t_8->len++] = ((double)((t_9 >> (32 & 63)) & INT64_C(4294967295)));
tn_arr * t_10 = v0->f6;
int64_t t_11 = v1->f2;
tn_del_alive(t_10, 0, 16408117586);
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow_in(t_10, 8, ks);
((double *)t_10->p)[t_10->len++] = ((double)(t_11 & INT64_C(4294967295)));
int32_t t_12 = v1->f3;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_12);
int32_t t_13 = v1->f4;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_13);
int32_t t_14 = v1->f5;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_14);
tn_arr * t_15 = v0->f6;
float t_16 = v1->f6;
tn_del_alive(t_15, 0, 16408117590);
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
((double *)t_15->p)[t_15->len++] = ((double)t_16);
tn_arr * t_17 = v0->f6;
float t_18 = v1->f7;
tn_del_alive(t_17, 0, 16408117591);
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow_in(t_17, 8, ks);
((double *)t_17->p)[t_17->len++] = ((double)t_18);
tn_arr * t_19 = v1->f0;
tn_ks = ks; tn_ksd = 0;
f__put_all_overlay_look(v0, t_19);
tn_arr * t_20 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__put_all_overlay_look(v0, t_20);
}
static void f__types(S_overlay_look_Reader * v0, S_game_rows_At v1, S_overlay_look_Filter * v2) {
void * v3;
S_overlay_look_Texts v4;
int32_t v5;
tn_str * v6;
int32_t v7;
S_overlay_look_Reader * v8;
S_overlay_look_Filter * v9;
tn_str * v10;
void * v11;
int64_t v12;
void * t_1 = v0->f4;
v3 = t_1;
S_overlay_look_Texts t_2 = f__texts_overlay_look(v0, v1);
v4 = t_2;
int32_t t_3 = v4.f1;
int32_t t_4 = t_3;
{
for (v5 = 0; v5 < t_4; v5++) {
S_game_rows_Doc * t_5 = v0->f0;
int32_t t_6 = v4.f0;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v5, &t_7), 0)) tn_panic(217, 16408117608, 0, 0);
tn_str * t_8 = f_text_of_game_rows(t_5, t_7);
v6 = t_8;
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 116,97,103,58,0 } };
uint8_t t_10 = tn_starts(v6, ((tn_str *)&s_9));
if (t_10) {
v9 = v2;
int32_t t_11 = v6->len;
tn_str * t_12 = tn_slice(v6, 4, (int64_t)t_11, 16408117610);
v10 = t_12;
void * t_13 = v0->f4;
v11 = t_13;
int64_t t_14 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v11)(v11, 0, v10);
v12 = t_14;
if ((v12 == INT64_C(0))) {
static const struct { int32_t len; char d[14]; } s_15 = { 13, { 117,110,107,110,111,119,110,32,116,97,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 39,0 } };
tn_str * t_17 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_15), v10, ((tn_str *)&s_16) }, 3);
f__wrong_overlay_look(v0, t_17);
}
int64_t t_18 = v9->f2;
v9->f2 = (t_18 | v12);
continue;
}
int64_t t_19 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v3)(v3, 1, v6);
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 16408117613, t_19, 4);
v7 = ((int32_t)t_19);
if ((v7 < 0)) {
static const struct { int32_t len; char d[15]; } s_20 = { 14, { 117,110,107,110,111,119,110,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 39,0 } };
tn_str * t_22 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_20), v6, ((tn_str *)&s_21) }, 3);
f__wrong_overlay_look(v0, t_22);
}
tn_arr * t_23 = v2->f0;
tn_del_alive(t_23, 0, 16408117615);
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow(t_23, 4);
((int32_t *)t_23->p)[t_23->len++] = v7;
}

}

}
static inline int32_t f__relations_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
int32_t v2;
S_overlay_look_Texts v3;
int32_t v4;
S_game_rows_At v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v2 = 0;
tn_ks = ks; tn_ksd = ksd;
S_overlay_look_Texts t_1 = f__texts_overlay_look(v0, v1);
v3 = t_1;
int32_t t_2 = v3.f1;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
int32_t t_6 = v3.f0;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v4, &t_7), 0)) tn_panic(217, 16408117628, 0, 0);
v5 = ((S_game_rows_At){ .f0 = t_7 });
S_game_rows_Doc * t_8 = v0->f0;
static const struct { int32_t len; char d[80]; } s_9 = { 79, { 111,119,110,32,109,105,110,101,32,115,101,108,102,32,97,108,108,121,32,97,108,108,105,101,100,32,97,108,108,105,101,115,32,102,114,105,101,110,100,108,121,32,101,110,101,109,121,32,101,110,101,109,105,101,115,32,104,111,115,116,105,108,101,32,110,101,117,116,114,97,108,32,97,110,121,32,97,108,108,0 } };
int32_t t_10 = f__which_overlay_look(t_8, v5, ((tn_str *)&s_9), 1);
v6 = t_10;
if ((v6 < 0)) {
static const struct { int32_t len; char d[16]; } s_11 = { 15, { 117,110,107,110,111,119,110,32,111,119,110,101,114,32,39,0 } };
tn_str * t_12 = f__said_overlay_look(v0, v5);
static const struct { int32_t len; char d[45]; } s_13 = { 44, { 39,32,40,111,119,110,44,32,97,108,108,121,44,32,102,114,105,101,110,100,108,121,44,32,101,110,101,109,121,44,32,110,101,117,116,114,97,108,44,32,97,110,121,41,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), t_12, ((tn_str *)&s_13) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, t_14);
}
int32_t t_15;
uint8_t t_16 = (v6 < 3);
switch (t_16) {
case INT64_C(1):
{
t_15 = 1;
break;
}
default: {
int32_t t_17;
uint8_t t_18 = (v6 < 6);
switch (t_18) {
case INT64_C(1):
{
t_17 = 2;
break;
}
default: {
int32_t t_19;
uint8_t t_20 = (v6 == 6);
switch (t_20) {
case INT64_C(1):
{
t_19 = (1 | 2);
break;
}
default: {
int32_t t_21;
uint8_t t_22 = (v6 < 10);
switch (t_22) {
case INT64_C(1):
{
t_21 = 4;
break;
}
default: {
int32_t t_23;
uint8_t t_24 = (v6 == 10);
switch (t_24) {
case INT64_C(1):
{
t_23 = 8;
break;
}
default: {
t_23 = 15;
break;
}
}
t_21 = t_23;
break;
}
}
t_19 = t_21;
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
v2 = (v2 | t_15);
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v2;
}
static inline tn_str * f__listed_overlay_look(tn_str * v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 32,0 } };
tn_arr * t_2 = tn_split(v0, ((tn_str *)&s_1), 16408117638);
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 44,32,0 } };
tn_str * t_4 = tn_join(t_2, ((tn_str *)&s_3));
return t_4;
}
static void f__flags_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, S_overlay_look_Filter * v2) {
S_overlay_look_Texts v3;
int32_t v4;
tn_str * v5;
uint8_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_overlay_look_Texts t_1 = f__texts_overlay_look(v0, v1);
v3 = t_1;
int32_t t_2 = v3.f1;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
S_game_rows_Doc * t_6 = v0->f0;
int32_t t_7 = v3.f0;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, v4, &t_8), 0)) tn_panic(217, 16408117643, 0, 0);
tn_str * t_9 = f_text_of_game_rows(t_6, t_8);
v5 = t_9;
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 33,0 } };
uint8_t t_11 = tn_starts(v5, ((tn_str *)&s_10));
v6 = t_11;
static const struct { int32_t len; char d[143]; } s_12 = { 142, { 115,116,114,117,99,116,117,114,101,32,117,110,105,116,32,99,111,110,115,116,114,117,99,116,105,110,103,32,100,97,109,97,103,101,100,32,103,97,114,114,105,115,111,110,32,109,111,118,105,110,103,32,112,114,111,100,117,99,105,110,103,32,105,100,108,101,32,104,101,114,111,32,119,111,114,107,101,114,32,105,110,118,117,108,110,101,114,97,98,108,101,32,97,105,114,32,99,97,114,114,121,105,110,103,32,97,116,116,97,99,107,105,110,103,32,114,101,115,111,117,114,99,101,32,101,110,101,114,103,121,32,114,97,110,103,101,100,32,97,117,114,97,0 } };
tn_str * t_13;
uint8_t t_14 = v6;
switch (t_14) {
case INT64_C(1):
{
int32_t t_15 = v5->len;
tn_str * t_16 = tn_slice(v5, 1, (int64_t)t_15, 16408117645);
t_13 = t_16;
break;
}
default: {
t_13 = v5;
break;
}
}
int32_t t_17 = f__index_overlay_look(((tn_str *)&s_12), t_13);
v7 = t_17;
if ((v7 < 0)) {
static const struct { int32_t len; char d[15]; } s_18 = { 14, { 117,110,107,110,111,119,110,32,102,108,97,103,32,39,0 } };
static const struct { int32_t len; char d[4]; } s_19 = { 3, { 39,32,40,0 } };
static const struct { int32_t len; char d[143]; } s_20 = { 142, { 115,116,114,117,99,116,117,114,101,32,117,110,105,116,32,99,111,110,115,116,114,117,99,116,105,110,103,32,100,97,109,97,103,101,100,32,103,97,114,114,105,115,111,110,32,109,111,118,105,110,103,32,112,114,111,100,117,99,105,110,103,32,105,100,108,101,32,104,101,114,111,32,119,111,114,107,101,114,32,105,110,118,117,108,110,101,114,97,98,108,101,32,97,105,114,32,99,97,114,114,121,105,110,103,32,97,116,116,97,99,107,105,110,103,32,114,101,115,111,117,114,99,101,32,101,110,101,114,103,121,32,114,97,110,103,101,100,32,97,117,114,97,0 } };
tn_str * t_21 = f__listed_overlay_look(((tn_str *)&s_20));
static const struct { int32_t len; char d[15]; } s_22 = { 14, { 59,32,39,33,39,32,110,101,103,97,116,101,115,41,0 } };
tn_str * t_23 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), v5, ((tn_str *)&s_19), t_21, ((tn_str *)&s_22) }, 5);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, t_23);
tn_side_exit(&sv0);
tn_del_out(dr_5);
return;
}
if (v6) {
int32_t t_24 = v2->f5;
v2->f5 = (t_24 | ((int32_t)((uint32_t)1 << (v7 & 31))));
} else {
int32_t t_25 = v2->f4;
v2->f4 = (t_25 | ((int32_t)((uint32_t)1 << (v7 & 31))));
}
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
}
static inline int32_t f__index_overlay_look(tn_str * v0, tn_str * v1) {
tn_arr * v2;
tn_arr * t_1 = f_bytes_of_game_data(v1);
v2 = t_1;
int32_t t_2 = v2->len;
tn_arr * t_3 = tn_arr_new(1, sizeof(S_game_data_TextSpot), 16408117657);
((S_game_data_TextSpot *)t_3->p)[0] = ((S_game_data_TextSpot){ .f0 = 3, .f1 = 0, .f2 = t_2, .f3 = 0 });
S_game_rows_Doc * t_4 = tn_alloc(sizeof(S_game_rows_Doc));
t_4->f0 = v2;
t_4->f1 = v2;
t_4->f2 = t_3;
int32_t t_5 = f__which_overlay_look(t_4, ((S_game_rows_At){ .f0 = 0 }), v0, 1);
return t_5;
}
static inline uint8_t f__filter_part(S_overlay_look_Reader * v0, int32_t v1, S_overlay_look_Filter * v2) {
S_game_rows_At v3;
int32_t v4;
S_overlay_look_Texts v5;
int32_t v6;
void * v7;
S_overlay_look_Texts v8;
int32_t v9;
int32_t v10;
S_overlay_look_Pair v11;
S_overlay_look_Reader * v12;
S_overlay_look_Filter * v13;
tn_str * v14;
void * v15;
int64_t v16;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 16408117662, 0, 0);
v3 = ((S_game_rows_At){ .f0 = t_1 });
S_game_rows_Doc * t_2 = v0->f0;
static const struct { int32_t len; char d[38]; } s_3 = { 37, { 116,121,112,101,115,32,116,121,112,101,32,116,97,103,115,32,111,119,110,101,114,32,102,108,97,103,115,32,115,116,97,116,117,115,32,104,112,0 } };
int32_t t_4 = f__which_overlay_look(t_2, ((S_game_rows_At){ .f0 = v1 }), ((tn_str *)&s_3), 0);
v4 = t_4;
if ((v4 < 0)) {
return 0;
}
if ((v4 < 2)) {
f__types(v0, v3, v2);
} else {
if ((v4 == 2)) {
S_overlay_look_Texts t_5 = f__texts_overlay_look(v0, v3);
v5 = t_5;
int32_t t_6 = v5.f1;
int32_t t_7 = t_6;
{
for (v6 = 0; v6 < t_7; v6++) {
v13 = v2;
S_game_rows_Doc * t_8 = v0->f0;
int32_t t_9 = v5.f0;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v6, &t_10), 0)) tn_panic(217, 16408117669, 0, 0);
tn_str * t_11 = f_text_of_game_rows(t_8, t_10);
v14 = t_11;
void * t_12 = v0->f4;
v15 = t_12;
int64_t t_13 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v15)(v15, 0, v14);
v16 = t_13;
if ((v16 == INT64_C(0))) {
static const struct { int32_t len; char d[14]; } s_14 = { 13, { 117,110,107,110,111,119,110,32,116,97,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 39,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_14), v14, ((tn_str *)&s_15) }, 3);
f__wrong_overlay_look(v0, t_16);
}
int64_t t_17 = v13->f2;
v13->f2 = (t_17 | v16);
}

}

} else {
if ((v4 == 3)) {
int32_t t_18 = v2->f3;
int32_t t_19 = f__relations_overlay_look(v0, v3);
v2->f3 = (t_18 | t_19);
} else {
if ((v4 == 4)) {
f__flags_overlay_look(v0, v3, v2);
} else {
if ((v4 == 5)) {
void * t_20 = v0->f4;
v7 = t_20;
S_overlay_look_Texts t_21 = f__texts_overlay_look(v0, v3);
v8 = t_21;
int32_t t_22 = v8.f1;
int32_t t_23 = t_22;
{
for (v9 = 0; v9 < t_23; v9++) {
S_game_rows_Doc * t_24 = v0->f0;
int32_t t_25 = v8.f0;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v9, &t_26), 0)) tn_panic(217, 16408117678, 0, 0);
tn_str * t_27 = f_text_of_game_rows(t_24, t_26);
int64_t t_28 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v7)(v7, 2, t_27);
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 16408117678, t_28, 4);
v10 = ((int32_t)t_28);
if ((v10 < 0)) {
static const struct { int32_t len; char d[17]; } s_29 = { 16, { 117,110,107,110,111,119,110,32,115,116,97,116,117,115,32,39,0 } };
S_game_rows_Doc * t_30 = v0->f0;
int32_t t_31 = v8.f0;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, v9, &t_32), 0)) tn_panic(217, 16408117679, 0, 0);
tn_str * t_33 = f_text_of_game_rows(t_30, t_32);
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 39,0 } };
tn_str * t_35 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_29), t_33, ((tn_str *)&s_34) }, 3);
f__wrong_overlay_look(v0, t_35);
}
tn_arr * t_36 = v2->f1;
tn_del_alive(t_36, 0, 16408117680);
if (__builtin_expect(t_36->len == t_36->cap, 0)) tn_grow(t_36, 4);
((int32_t *)t_36->p)[t_36->len++] = v10;
}

}

} else {
S_overlay_look_Pair t_37 = f__pair_overlay_look(v0, v3);
v11 = t_37;
float t_38 = v11.f0;
v2->f6 = t_38;
float t_39 = v11.f1;
v2->f7 = t_39;
}
}
}
}
}
return 1;
}
static S_overlay_look_Filter * f__read_filter(S_overlay_look_Reader * v0, S_game_rows_At v1) {
S_overlay_look_Filter * v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_overlay_look_Filter * t_1 = f__filter_overlay_look();
v2 = t_1;
S_game_rows_Doc * t_2 = v0->f0;
int32_t t_3 = f_kind_of_game_rows(t_2, v1);
v3 = t_3;
uint8_t t_4 = (v3 == 3);
if (!t_4) {
t_4 = (v3 == 4);
}
if (t_4) {
f__types(v0, v1, v2);
} else {
if ((v3 != 5)) {
static const struct { int32_t len; char d[66]; } s_5 = { 65, { 101,120,112,101,99,116,101,100,32,97,110,32,101,110,116,105,116,121,32,102,105,108,116,101,114,32,123,116,121,112,101,115,44,32,116,97,103,115,44,32,111,119,110,101,114,44,32,102,108,97,103,115,44,32,115,116,97,116,117,115,44,32,104,112,125,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_5));
} else {
int32_t t_6 = v1.f0;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16408117698, 0, 0);
v4 = t_7;
S_game_rows_Doc * t_8 = v0->f0;
int32_t t_9 = f_size_of_game_rows(t_8, v1);
int32_t t_10 = t_9;
{
for (v5 = 0; v5 < t_10; v5++) {
f__enter_overlay_look(v0, v4);
uint8_t t_11 = f__filter_part(v0, v4, v2);
if ((!t_11)) {
static const struct { int32_t len; char d[14]; } s_12 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
S_game_rows_Doc * t_13 = v0->f0;
tn_str * t_14 = f_text_of_game_rows(t_13, v4);
static const struct { int32_t len; char d[42]; } s_15 = { 41, { 39,32,40,116,121,112,101,115,44,32,116,97,103,115,44,32,111,119,110,101,114,44,32,102,108,97,103,115,44,32,115,116,97,116,117,115,44,32,104,112,41,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_12), t_14, ((tn_str *)&s_15) }, 3);
f__wrong_above(v0, 1, t_16);
}
f__leave_overlay_look(v0);
S_game_rows_Doc * t_17 = v0->f0;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_18), 0)) tn_panic(217, 16408117703, 0, 0);
int32_t t_19 = f__next_overlay_look(t_17, t_18);
v4 = t_19;
}

}

}
}
return v2;
}
static inline uint8_t f__says_nothing(S_overlay_look_Filter * v0) {
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
uint8_t t_3 = (t_2 == 0);
if (t_3) {
int64_t t_4 = v0->f2;
t_3 = (t_4 == INT64_C(0));
}
uint8_t t_5 = t_3;
if (t_5) {
int32_t t_6 = v0->f3;
t_5 = (t_6 == 0);
}
uint8_t t_7 = t_5;
if (t_7) {
int32_t t_8 = v0->f4;
t_7 = (t_8 == 0);
}
uint8_t t_9 = t_7;
if (t_9) {
int32_t t_10 = v0->f5;
t_9 = (t_10 == 0);
}
uint8_t t_11 = t_9;
if (t_11) {
tn_arr * t_12 = v0->f1;
int32_t t_13 = t_12->len;
t_11 = (t_13 == 0);
}
return t_11;
}
static inline int32_t f__key_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
tn_str * v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = f__said_overlay_look(v0, v1);
tn_str * t_2 = tn_case(t_1, 0);
v2 = t_2;
int32_t t_3 = v2->len;
uint8_t t_4 = (t_3 == 1);
if (t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117721, t_5, v2->len);
int32_t t_6 = (uint8_t)v2->d[t_5];
t_4 = (t_6 >= 97);
}
uint8_t t_7 = t_4;
if (t_7) {
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117721, t_8, v2->len);
int32_t t_9 = (uint8_t)v2->d[t_8];
t_7 = (t_9 <= 122);
}
if (t_7) {
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117721, t_10, v2->len);
int32_t t_11 = (uint8_t)v2->d[t_10];
return (1 + (t_11 - 97));
}
int32_t t_12 = v2->len;
uint8_t t_13 = (t_12 == 1);
if (t_13) {
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117722, t_14, v2->len);
int32_t t_15 = (uint8_t)v2->d[t_14];
t_13 = (t_15 >= 48);
}
uint8_t t_16 = t_13;
if (t_16) {
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117722, t_17, v2->len);
int32_t t_18 = (uint8_t)v2->d[t_17];
t_16 = (t_18 <= 57);
}
if (t_16) {
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117722, t_19, v2->len);
int32_t t_20 = (uint8_t)v2->d[t_19];
return (27 + (t_20 - 48));
}
int32_t t_21 = v2->len;
uint8_t t_22 = (t_21 >= 2);
if (t_22) {
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117723, t_23, v2->len);
int32_t t_24 = (uint8_t)v2->d[t_23];
t_22 = (t_24 == 102);
}
uint8_t t_25 = t_22;
if (t_25) {
int64_t t_26 = (int64_t)1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117723, t_26, v2->len);
int32_t t_27 = (uint8_t)v2->d[t_26];
t_25 = (t_27 >= 48);
}
uint8_t t_28 = t_25;
if (t_28) {
int64_t t_29 = (int64_t)1;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117723, t_29, v2->len);
int32_t t_30 = (uint8_t)v2->d[t_29];
t_28 = (t_30 <= 57);
}
if (t_28) {
int32_t t_31 = f__leading(v2, 1);
v3 = t_31;
uint8_t t_32 = (v3 >= 1);
if (t_32) {
t_32 = (v3 <= 12);
}
if (t_32) {
return ((60 + v3) - 1);
}
}
S_game_rows_Doc * t_33 = v0->f0;
static const struct { int32_t len; char d[157]; } s_34 = { 156, { 115,104,105,102,116,32,99,116,114,108,32,99,111,110,116,114,111,108,32,97,108,116,32,111,112,116,105,111,110,32,115,117,112,101,114,32,99,109,100,32,115,112,97,99,101,32,116,97,98,32,101,110,116,101,114,32,101,115,99,97,112,101,32,98,97,99,107,115,112,97,99,101,32,108,101,102,116,32,114,105,103,104,116,32,117,112,32,100,111,119,110,32,108,101,102,116,115,104,105,102,116,32,114,105,103,104,116,115,104,105,102,116,32,108,101,102,116,99,116,114,108,32,114,105,103,104,116,99,116,114,108,32,108,101,102,116,97,108,116,32,114,105,103,104,116,97,108,116,32,103,114,97,118,101,32,96,0 } };
int32_t t_35 = f__which_overlay_look(t_33, v1, ((tn_str *)&s_34), 1);
v4 = t_35;
if ((v4 >= 0)) {
S_0globals * t_36 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_37 = t_36->f223;
int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16408117728, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
return t_39;
}
static const struct { int32_t len; char d[14]; } s_40 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
tn_str * t_41 = f__said_overlay_look(v0, v1);
static const struct { int32_t len; char d[63]; } s_42 = { 62, { 39,32,40,65,45,90,44,32,48,45,57,44,32,70,49,45,70,49,50,44,32,83,104,105,102,116,44,32,67,116,114,108,44,32,65,108,116,44,32,83,117,112,101,114,44,32,83,112,97,99,101,44,32,84,97,98,44,32,46,46,46,41,0 } };
tn_str * t_43 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_40), t_41, ((tn_str *)&s_42) }, 3);
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, t_43);
return 0;
}
static inline int32_t f__leading(tn_str * v0, int32_t v1) {
int32_t v2;
uint8_t v3;
int32_t v4;
v2 = v1;
for (;;) {
int32_t t_1 = v0->len;
uint8_t t_2 = (v2 < t_1);
if (t_2) {
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408117736, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = (t_4 == 32);
if (!t_5) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408117736, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
uint8_t t_8 = (t_7 >= 9);
if (t_8) {
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408117736, t_9, v0->len);
int32_t t_10 = (uint8_t)v0->d[t_9];
t_8 = (t_10 <= 13);
}
t_5 = t_8;
}
t_2 = t_5;
}
if (!t_2) break;
v2 = (v2 + 1);
}


int32_t t_11 = v0->len;
uint8_t t_12 = (v2 < t_11);
if (t_12) {
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408117737, t_13, v0->len);
int32_t t_14 = (uint8_t)v0->d[t_13];
t_12 = (t_14 == 45);
}
v3 = t_12;
int32_t t_15 = v0->len;
uint8_t t_16 = (v2 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408117738, t_17, v0->len);
int32_t t_18 = (uint8_t)v0->d[t_17];
uint8_t t_19 = (t_18 == 45);
if (!t_19) {
int64_t t_20 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408117738, t_20, v0->len);
int32_t t_21 = (uint8_t)v0->d[t_20];
t_19 = (t_21 == 43);
}
t_16 = t_19;
}
if (t_16) {
v2 = (v2 + 1);
}
v4 = 0;
int64_t l_22 = v0->len; void *d_22 = (void *)v0->d;
for (;;) {
int32_t t_23 = v0->len;
uint8_t t_24 = (v2 < t_23);
if (t_24) {
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_22, 0)) tn_panic(1, 16408117740, t_25, l_22);
int32_t t_26 = (uint8_t)((char *)d_22)[t_25];
t_24 = (t_26 >= 48);
}
uint8_t t_27 = t_24;
if (t_27) {
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_22, 0)) tn_panic(1, 16408117740, t_28, l_22);
int32_t t_29 = (uint8_t)((char *)d_22)[t_28];
t_27 = (t_29 <= 57);
}
uint8_t t_30 = t_27;
if (t_30) {
t_30 = (v4 < 100000000);
}
if (!t_30) break;
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v4, 10, &t_31), 0)) tn_panic(217, 16408117741, 0, 0);
int64_t t_32 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_22, 0)) tn_panic(1, 16408117741, t_32, l_22);
int32_t t_33 = (uint8_t)((char *)d_22)[t_32];
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_31, (t_33 - 48), &t_34), 0)) tn_panic(217, 16408117741, 0, 0);
v4 = t_34;
v2 = (v2 + 1);
}


int32_t t_35;
uint8_t t_36 = v3;
switch (t_36) {
case INT64_C(1):
{
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(0, v4, &t_37), 0)) tn_panic(217, 16408117744, 0, 0);
t_35 = t_37;
break;
}
default: {
t_35 = v4;
break;
}
}
return t_35;
}
static S_overlay_look_Condition * f__condition_overlay_look(int32_t v0) {
S_overlay_look_Filter * t_1 = f__filter_overlay_look();
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5177, 16408117761);
S_overlay_look_Condition * t_3 = tn_alloc(sizeof(S_overlay_look_Condition));
t_3->f0 = v0;
t_3->f1 = 1;
t_3->f2 = 0;
t_3->f3 = 0;
t_3->f4 = (0.0f);
t_3->f5 = (0.0f);
t_3->f6 = (1000000000.0f);
t_3->f7 = t_1;
t_3->f8 = t_2;
t_3->f9 = 0;
t_3->f10 = 0;
return t_3;
}
static inline int32_t f__put_condition(S_overlay_look_Reader * v0, S_overlay_look_Condition * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_1);
int32_t t_2 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_2);
int32_t t_3 = v1->f2;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_3);
int32_t t_4 = v1->f3;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_4);
tn_arr * t_5 = v0->f6;
float t_6 = v1->f4;
tn_del_alive(t_5, 0, 16408117769);
if (__builtin_expect(t_5->len == t_5->cap, 0)) tn_grow_in(t_5, 8, ks);
((double *)t_5->p)[t_5->len++] = ((double)t_6);
tn_arr * t_7 = v0->f6;
float t_8 = v1->f5;
tn_del_alive(t_7, 0, 16408117770);
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow_in(t_7, 8, ks);
((double *)t_7->p)[t_7->len++] = ((double)t_8);
tn_arr * t_9 = v0->f6;
float t_10 = v1->f6;
tn_del_alive(t_9, 0, 16408117771);
if (__builtin_expect(t_9->len == t_9->cap, 0)) tn_grow_in(t_9, 8, ks);
((double *)t_9->p)[t_9->len++] = ((double)t_10);
S_overlay_look_Filter * t_11 = v1->f7;
tn_ks = ks; tn_ksd = 0;
f__put_filter(v0, t_11);
tn_arr * t_12 = v1->f8;
tn_ks = ks; tn_ksd = 0;
f__put_all_overlay_look(v0, t_12);
int32_t t_13 = v1->f9;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_13);
int32_t t_14 = v1->f10;
tn_ks = ks; tn_ksd = 0;
f__put_overlay_look(v0, t_14);
tn_arr * t_15 = v0->f6;
int32_t t_16 = t_15->len;
return (t_16 - 1);
}
static inline int32_t f__put_plain(S_overlay_look_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_overlay_look_Condition * t_1 = f__condition_overlay_look(v1);
tn_ks = ks; tn_ksd = 0;
int32_t t_2 = f__put_condition(v0, t_1);
return t_2;
}
static inline int32_t f__states_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
static const struct { int32_t len; char d[65]; } s_2 = { 64, { 112,108,97,121,105,110,103,32,112,97,117,115,101,100,32,111,118,101,114,32,97,108,119,97,121,115,32,110,101,118,101,114,32,112,108,97,99,105,110,103,32,115,101,108,101,99,116,101,100,32,104,111,118,101,114,101,100,32,99,117,114,115,111,114,0 } };
int32_t t_3 = f__which_overlay_look(t_1, v1, ((tn_str *)&s_2), 1);
v2 = t_3;
if ((v2 < 0)) {
static const struct { int32_t len; char d[20]; } s_4 = { 19, { 117,110,107,110,111,119,110,32,99,111,110,100,105,116,105,111,110,32,39,0 } };
tn_str * t_5 = f__said_overlay_look(v0, v1);
static const struct { int32_t len; char d[90]; } s_6 = { 89, { 39,32,40,97,108,119,97,121,115,44,32,110,101,118,101,114,44,32,112,108,97,99,105,110,103,44,32,115,101,108,101,99,116,101,100,44,32,104,111,118,101,114,101,100,44,32,99,117,114,115,111,114,44,32,112,108,97,121,105,110,103,44,32,112,97,117,115,101,100,44,32,111,118,101,114,32,111,114,32,97,110,32,111,98,106,101,99,116,41,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_5, ((tn_str *)&s_6) }, 3);
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, t_7);
return 0;
}
int32_t t_8;
uint8_t t_9 = (v2 < 3);
switch (t_9) {
case INT64_C(1):
{
t_8 = ((int32_t)((uint32_t)1 << (v2 & 31)));
break;
}
default: {
t_8 = (- (v2 - 3));
break;
}
}
return t_8;
}
static void f__conditions_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
S_game_rows_Doc * v2;
int32_t v3;
int32_t v4;
S_overlay_look_Condition * v5;
S_game_rows_Doc * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = f_kind_of_game_rows(v2, v1);
v3 = t_2;
if ((v3 == 0)) {
int32_t t_3 = f__put_plain(v0, 3);
} else {
if ((v3 == 1)) {
int32_t t_4;
uint8_t t_5 = f_flag_game_rows(v2, v1, 0);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = 3;
break;
}
default: {
t_4 = 4;
break;
}
}
int32_t t_7 = f__put_plain(v0, t_4);
} else {
if ((v3 == 3)) {
int32_t t_8 = f__states_overlay_look(v0, v1);
v4 = t_8;
int32_t t_9;
uint8_t t_10 = (v4 > 0);
switch (t_10) {
case INT64_C(1):
{
t_9 = 10;
break;
}
default: {
S_0globals * t_11 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_12 = t_11->f224;
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(0, v4, &t_13), 0)) tn_panic(217, 16408117801, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16408117801, t_14, t_12->len);
int32_t t_15 = ((int32_t *)t_12->p)[t_14];
t_9 = t_15;
break;
}
}
S_overlay_look_Condition * t_16 = f__condition_overlay_look(t_9);
v5 = t_16;
int32_t t_17 = 0 > v4 ? 0 : v4;
v5->f2 = t_17;
int32_t t_18 = f__put_condition(v0, v5);
} else {
if ((v3 == 4)) {
f__conditions_of(v0, v1, 0);
} else {
if ((v3 == 5)) {
f__named_conditions(v0, v1);
} else {
static const struct { int32_t len; char d[46]; } s_19 = { 45, { 101,120,112,101,99,116,101,100,32,97,32,99,111,110,100,105,116,105,111,110,32,40,115,116,114,105,110,103,44,32,108,105,115,116,32,111,114,32,111,98,106,101,99,116,41,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_19));
}
}
}
}
}
}
static void f__conditions_of(S_overlay_look_Reader * v0, S_game_rows_At v1, int32_t v2) {
S_overlay_look_Condition * v3;
int32_t v4;
int32_t v5;
S_overlay_look_Condition * t_1 = f__condition_overlay_look(v2);
v3 = t_1;
S_game_rows_Doc * t_2 = v0->f0;
int32_t t_3 = f_size_of_game_rows(t_2, v1);
v3->f10 = t_3;
int32_t t_4 = f__put_condition(v0, v3);
int32_t t_5 = v1.f0;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16408117817, 0, 0);
v4 = t_6;
int32_t t_7 = v3->f10;
int32_t t_8 = t_7;
{
for (v5 = 0; v5 < t_8; v5++) {
f__enter_overlay_look(v0, ((-1) - v5));
f__conditions_overlay_look(v0, ((S_game_rows_At){ .f0 = v4 }));
f__leave_overlay_look(v0);
S_game_rows_Doc * t_9 = v0->f0;
int32_t t_10 = f__next_overlay_look(t_9, v4);
v4 = t_10;
}

}

}
static void f__named_conditions(S_overlay_look_Reader * v0, S_game_rows_At v1) {
S_game_rows_Doc * v2;
S_overlay_look_Condition * v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_game_rows_Doc * t_1 = v0->f0;
v2 = t_1;
S_overlay_look_Condition * t_2 = f__condition_overlay_look(8);
v3 = t_2;
tn_arr * t_3 = v0->f6;
int32_t t_4 = t_3->len;
v4 = t_4;
int32_t t_5 = f__put_plain(v0, 0);
v5 = t_5;
tn_arr * t_6 = v0->f6;
int32_t t_7 = t_6->len;
v6 = t_7;
v7 = 0;
v8 = 0;
int32_t t_8 = v1.f0;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16408117837, 0, 0);
v9 = t_9;
int32_t t_10 = f_size_of_game_rows(v2, v1);
int32_t t_11 = t_10;
{
for (v10 = 0; v10 < t_11; v10++) {
f__enter_overlay_look(v0, v9);
S_overlay_look_Filter * t_12 = v3->f7;
uint8_t t_13 = f__filter_part(v0, v9, t_12);
if (t_13) {
v8 = 1;
} else {
f__named_overlay_look(v0, v9);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_14), 0)) tn_panic(217, 16408117844, 0, 0);
v7 = t_14;
}
f__leave_overlay_look(v0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_15), 0)) tn_panic(217, 16408117847, 0, 0);
int32_t t_16 = f__next_overlay_look(v2, t_15);
v9 = t_16;
}

}

if (v8) {
int32_t t_17 = f__put_condition(v0, v3);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_18), 0)) tn_panic(217, 16408117851, 0, 0);
v7 = t_18;
}
tn_arr * t_19 = v0->f6;
int64_t t_20 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16408117853, t_20, t_19->len);
((double *)t_19->p)[t_20] = ((double)v7);
if ((v7 > 1)) {
return;
}
if ((v7 == 0)) {
tn_arr * t_21 = v0->f6;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16408117856, t_22, t_21->len);
((double *)t_21->p)[t_22] = ((double)3);
} else {
tn_arr * t_23 = v0->f6;
int32_t t_24 = t_23->len;
v11 = (t_24 - v6);
int32_t t_25 = v11;
int64_t t_26 = v4;
int64_t t_27 = INT64_C(0) + t_26;
tn_arr *r_28 = v0->f6; int64_t l_28 = r_28 ? r_28->len : 0; void *d_28 = r_28 ? r_28->p : 0;
int64_t t_29 = v6;
int64_t t_30 = INT64_C(0) + t_29;
tn_arr *r_31 = v0->f6; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_27, 0, t_25) && tn_fits(t_27, 0, t_25, l_28) && tn_fits_int(t_30, 0, t_25) && tn_fits(t_30, 0, t_25, l_31), 1), 1, 1.0)) {
for (v12 = 0; v12 < t_25; v12++) {
int64_t t_32 = ((int64_t)v4 + (int64_t)v12);
double t_33 = ((double *)d_31)[((int64_t)v6 + (int64_t)v12)];
((double *)d_28)[t_32] = t_33;
}
} else {
for (v12 = 0; v12 < t_25; v12++) {
tn_arr * t_34 = v0->f6;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, v12, &t_35), 0)) tn_panic(217, 16408117858, 0, 0);
int64_t t_36 = (int64_t)t_35;
tn_arr * t_37 = v0->f6;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v6, v12, &t_38), 0)) tn_panic(217, 16408117858, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16408117858, t_39, t_37->len);
double t_40 = ((double *)t_37->p)[t_39];
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16408117858, t_36, t_34->len);
((double *)t_34->p)[t_36] = t_40;
}

}

int32_t t_41 = (v6 - v4);
{
for (v13 = 0; v13 < t_41; v13++) {
tn_arr * t_42 = v0->f6;
if (__builtin_expect(t_42->len == 0, 0)) tn_panic(4, 16408117859, 0, 0);
double t_43 = ((double *)t_42->p)[--t_42->len];
}

}

}
}
static void f__named_overlay_look(S_overlay_look_Reader * v0, int32_t v1) {
S_game_rows_Doc * v2;
S_game_rows_At v3;
int32_t v4;
int32_t v5;
S_overlay_look_Condition * v6;
S_overlay_look_Condition * v7;
S_overlay_look_Condition * v8;
S_overlay_look_Condition * v9;
S_overlay_look_Condition * v10;
S_overlay_look_Texts v11;
int32_t v12;
S_overlay_look_Condition * v13;
S_overlay_look_Texts v14;
int32_t v15;
S_overlay_look_Condition * v16;
S_overlay_look_Pair v17;
S_overlay_look_Condition * v18;
S_overlay_look_Condition * v19;
void * v20;
S_overlay_look_Texts v21;
int32_t v22;
S_game_rows_At v23;
S_overlay_look_Condition * v24;
S_game_rows_Doc * t_1 = v0->f0;
v2 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 16408117865, 0, 0);
v3 = ((S_game_rows_At){ .f0 = t_2 });
int32_t t_3 = f_kind_of_game_rows(v2, v3);
v4 = t_3;
static const struct { int32_t len; char d[92]; } s_4 = { 91, { 97,108,119,97,121,115,32,112,108,97,99,105,110,103,32,115,101,108,101,99,116,101,100,32,104,111,118,101,114,101,100,32,101,110,116,105,116,121,32,107,101,121,32,107,101,121,115,32,115,116,97,116,101,32,118,97,114,32,102,108,97,103,32,122,111,111,109,32,99,117,114,115,111,114,32,109,111,100,101,32,97,110,121,32,97,108,108,32,110,111,116,0 } };
int32_t t_5 = f__which_overlay_look(v2, ((S_game_rows_At){ .f0 = v1 }), ((tn_str *)&s_4), 0);
v5 = t_5;
if ((v5 == 0)) {
int32_t t_6;
int32_t t_7 = f__truth_overlay_look(v0, v3);
uint8_t t_8 = (t_7 != 0);
switch (t_8) {
case INT64_C(1):
{
t_6 = 3;
break;
}
default: {
t_6 = 4;
break;
}
}
int32_t t_9 = f__put_plain(v0, t_6);
} else {
if ((v5 == 1)) {
S_overlay_look_Condition * t_10 = f__condition_overlay_look(5);
v6 = t_10;
if ((v4 == 1)) {
uint8_t t_11 = f_flag_game_rows(v2, v3, 0);
if ((!t_11)) {
S_overlay_look_Condition * t_12 = f__condition_overlay_look(2);
v7 = t_12;
v7->f10 = 1;
int32_t t_13 = f__put_condition(v0, v7);
}
} else {
S_overlay_look_Filter * t_14 = v6->f7;
f__types(v0, v3, t_14);
}
int32_t t_15 = f__put_condition(v0, v6);
} else {
uint8_t t_16 = (v5 == 2);
if (!t_16) {
t_16 = (v5 == 3);
}
if (t_16) {
int32_t t_17;
uint8_t t_18 = (v5 == 2);
switch (t_18) {
case INT64_C(1):
{
t_17 = 6;
break;
}
default: {
t_17 = 7;
break;
}
}
S_overlay_look_Condition * t_19 = f__condition_overlay_look(t_17);
v8 = t_19;
if ((v4 == 1)) {
int32_t t_20;
uint8_t t_21 = f_flag_game_rows(v2, v3, 0);
uint8_t t_22 = t_21;
switch (t_22) {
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
v8->f1 = t_20;
} else {
S_overlay_look_Filter * t_23 = f__read_filter(v0, v3);
v8->f7 = t_23;
}
int32_t t_24 = f__put_condition(v0, v8);
} else {
if ((v5 == 4)) {
S_overlay_look_Condition * t_25 = f__condition_overlay_look(8);
v9 = t_25;
S_overlay_look_Filter * t_26 = f__read_filter(v0, v3);
v9->f7 = t_26;
int32_t t_27 = f__put_condition(v0, v9);
} else {
uint8_t t_28 = (v5 == 5);
if (!t_28) {
t_28 = (v5 == 6);
}
if (t_28) {
S_overlay_look_Condition * t_29 = f__condition_overlay_look(9);
v10 = t_29;
S_overlay_look_Texts t_30 = f__texts_overlay_look(v0, v3);
v11 = t_30;
int32_t t_31 = v11.f1;
int32_t t_32 = t_31;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_33 = tn_mark();
int64_t dr_34 = tn_del_in();
{
for (v12 = 0; v12 < t_32; v12++) { tn_release(m_33); tn_del_round(dr_34); tn_side_round(&sv0);
tn_arr * t_35 = v10->f8;
int32_t t_36 = v11.f0;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, v12, &t_37), 0)) tn_panic(217, 16408117891, 0, 0);
tn_ks = &sv0; tn_ksd = 1;
int32_t t_38 = f__key_overlay_look(v0, ((S_game_rows_At){ .f0 = t_37 }));
tn_del_alive(t_35, 0, 16408117891);
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow_in(t_35, 4, &sv0);
((int32_t *)t_35->p)[t_35->len++] = t_38;
}
tn_release(m_33); tn_del_round(dr_34); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_34);
int32_t t_39 = f__put_condition(v0, v10);
} else {
if ((v5 == 7)) {
S_overlay_look_Condition * t_40 = f__condition_overlay_look(10);
v13 = t_40;
S_overlay_look_Texts t_41 = f__texts_overlay_look(v0, v3);
v14 = t_41;
int32_t t_42 = v14.f1;
int32_t t_43 = t_42;
tn_side sv1; tn_side_enter_f(&sv1);
char *m_44 = tn_mark();
int64_t dr_45 = tn_del_in();
{
for (v15 = 0; v15 < t_43; v15++) { tn_release(m_44); tn_del_round(dr_45); tn_side_round(&sv1);
int32_t t_46 = v13->f2;
int32_t t_47 = v14.f0;
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, v15, &t_48), 0)) tn_panic(217, 16408117896, 0, 0);
tn_ks = &sv1; tn_ksd = 1;
int32_t t_49 = f__states_overlay_look(v0, ((S_game_rows_At){ .f0 = t_48 }));
int32_t t_50 = 0 > t_49 ? 0 : t_49;
v13->f2 = (t_46 | t_50);
}
tn_release(m_44); tn_del_round(dr_45); tn_side_round(&sv1);
}
tn_side_exit(&sv1); tn_del_out(dr_45);
int32_t t_51 = v13->f2;
if ((t_51 == 0)) {
static const struct { int32_t len; char d[33]; } s_52 = { 32, { 101,120,112,101,99,116,101,100,32,112,108,97,121,105,110,103,44,32,112,97,117,115,101,100,32,111,114,32,111,118,101,114,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_52));
}
int32_t t_53 = f__put_condition(v0, v13);
} else {
uint8_t t_54 = (v5 == 8);
if (!t_54) {
t_54 = (v5 == 9);
}
if (t_54) {
f__variable_overlay_look(v0, v3);
} else {
if ((v5 == 10)) {
S_overlay_look_Condition * t_55 = f__condition_overlay_look(12);
v16 = t_55;
S_overlay_look_Pair t_56 = f__pair_overlay_look(v0, v3);
v17 = t_56;
float t_57 = v17.f0;
v16->f5 = t_57;
float t_58 = v17.f1;
v16->f6 = t_58;
int32_t t_59 = f__put_condition(v0, v16);
} else {
if ((v5 == 11)) {
S_overlay_look_Condition * t_60 = f__condition_overlay_look(13);
v18 = t_60;
int32_t t_61 = f__truth_overlay_look(v0, v3);
v18->f1 = t_61;
int32_t t_62 = f__put_condition(v0, v18);
} else {
if ((v5 == 12)) {
S_overlay_look_Condition * t_63 = f__condition_overlay_look(14);
v19 = t_63;
void * t_64 = v0->f5;
v20 = t_64;
S_overlay_look_Texts t_65 = f__texts_overlay_look(v0, v3);
v21 = t_65;
int32_t t_66 = v21.f1;
v19->f9 = t_66;
int32_t t_67 = v21.f1;
int32_t t_68 = t_67;
{
for (v22 = 0; v22 < t_68; v22++) {
int32_t t_69 = v21.f0;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(t_69, v22, &t_70), 0)) tn_panic(217, 16408117917, 0, 0);
v23 = ((S_game_rows_At){ .f0 = t_70 });
static const struct { int32_t len; char d[47]; } s_71 = { 46, { 110,111,114,109,97,108,32,97,116,116,97,99,107,32,112,97,116,114,111,108,32,112,108,97,99,101,32,114,97,108,108,121,32,97,98,105,108,105,116,121,32,99,108,97,105,109,0 } };
int32_t t_72 = f__which_overlay_look(v2, v23, ((tn_str *)&s_71), 1);
if ((t_72 < 0)) {
static const struct { int32_t len; char d[15]; } s_73 = { 14, { 117,110,107,110,111,119,110,32,109,111,100,101,32,39,0 } };
tn_str * t_74 = f__said_overlay_look(v0, v23);
static const struct { int32_t len; char d[57]; } s_75 = { 56, { 39,32,40,110,111,114,109,97,108,44,32,97,116,116,97,99,107,44,32,112,97,116,114,111,108,44,32,112,108,97,99,101,44,32,114,97,108,108,121,44,32,97,98,105,108,105,116,121,44,32,99,108,97,105,109,41,0 } };
tn_str * t_76 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_73), t_74, ((tn_str *)&s_75) }, 3);
f__wrong_overlay_look(v0, t_76);
}
tn_str * t_77 = f__said_overlay_look(v0, v23);
tn_str * t_78 = tn_case(t_77, 0);
((void (*)(void *, int32_t, tn_str *))*(void **)v20)(v20, 4, t_78);
}

}

int32_t t_79 = f__put_condition(v0, v19);
} else {
uint8_t t_80 = (v5 == 13);
if (!t_80) {
t_80 = (v5 == 14);
}
if (t_80) {
if ((v4 != 4)) {
static const struct { int32_t len; char d[30]; } s_81 = { 29, { 101,120,112,101,99,116,101,100,32,97,32,108,105,115,116,32,111,102,32,99,111,110,100,105,116,105,111,110,115,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_81));
return;
}
int32_t t_82;
uint8_t t_83 = (v5 == 13);
switch (t_83) {
case INT64_C(1):
{
t_82 = 1;
break;
}
default: {
t_82 = 0;
break;
}
}
f__conditions_of(v0, v3, t_82);
} else {
if ((v5 == 15)) {
S_overlay_look_Condition * t_84 = f__condition_overlay_look(2);
v24 = t_84;
v24->f10 = 1;
int32_t t_85 = f__put_condition(v0, v24);
f__conditions_overlay_look(v0, v3);
} else {
static const struct { int32_t len; char d[14]; } s_86 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
tn_str * t_87 = f_text_of_game_rows(v2, v1);
static const struct { int32_t len; char d[10]; } s_88 = { 9, { 39,32,40,97,108,119,97,121,115,0 } };
static const struct { int32_t len; char d[135]; } s_89 = { 134, { 44,32,112,108,97,99,105,110,103,44,32,115,101,108,101,99,116,101,100,44,32,104,111,118,101,114,101,100,44,32,101,110,116,105,116,121,44,32,116,121,112,101,115,44,32,116,97,103,115,44,32,111,119,110,101,114,44,32,102,108,97,103,115,44,32,115,116,97,116,117,115,44,32,104,112,44,32,107,101,121,44,32,115,116,97,116,101,44,32,118,97,114,44,32,102,108,97,103,44,32,122,111,111,109,44,32,99,117,114,115,111,114,44,32,109,111,100,101,44,32,97,110,121,44,32,97,108,108,44,32,110,111,116,41,0 } };
tn_str * t_90 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_86), t_87, ((tn_str *)&s_88), ((tn_str *)&s_89) }, 4);
f__wrong_above(v0, 1, t_90);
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
static void f__variable_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
S_game_rows_Doc * v2;
void * v3;
S_overlay_look_Condition * v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_game_rows_At v8;
int32_t v9;
S_game_rows_Doc * t_1 = v0->f0;
v2 = t_1;
void * t_2 = v0->f5;
v3 = t_2;
S_overlay_look_Condition * t_3 = f__condition_overlay_look(11);
v4 = t_3;
int32_t t_4 = f_kind_of_game_rows(v2, v1);
v5 = t_4;
if ((v5 == 3)) {
tn_str * t_5 = f__said_overlay_look(v0, v1);
((void (*)(void *, int32_t, tn_str *))*(void **)v3)(v3, 4, t_5);
v4->f9 = 1;
} else {
if ((v5 == 5)) {
int32_t t_6 = v1.f0;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16408117949, 0, 0);
v6 = t_7;
int32_t t_8 = f_size_of_game_rows(v2, v1);
int32_t t_9 = t_8;
{
for (v7 = 0; v7 < t_9; v7++) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_10), 0)) tn_panic(217, 16408117951, 0, 0);
v8 = ((S_game_rows_At){ .f0 = t_10 });
static const struct { int32_t len; char d[21]; } s_11 = { 20, { 110,97,109,101,32,61,61,32,33,61,32,60,32,60,61,32,62,32,62,61,0 } };
int32_t t_12 = f__which_overlay_look(v2, ((S_game_rows_At){ .f0 = v6 }), ((tn_str *)&s_11), 0);
v9 = t_12;
if ((v9 == 0)) {
int32_t t_13 = f_kind_of_game_rows(v2, v8);
if ((t_13 != 3)) {
static const struct { int32_t len; char d[24]; } s_14 = { 23, { 110,97,109,101,58,32,101,120,112,101,99,116,101,100,32,97,32,115,116,114,105,110,103,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_14));
}
tn_str * t_15 = f__said_overlay_look(v0, v8);
((void (*)(void *, int32_t, tn_str *))*(void **)v3)(v3, 4, t_15);
int32_t t_16 = v4->f9;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 16408117956, 0, 0);
v4->f9 = t_17;
} else {
if ((v9 > 0)) {
f__enter_overlay_look(v0, v6);
v4->f3 = v9;
float t_18 = f__f32_overlay_look(v0, v8);
v4->f4 = t_18;
f__leave_overlay_look(v0);
} else {
static const struct { int32_t len; char d[14]; } s_19 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
tn_str * t_20 = f_text_of_game_rows(v2, v6);
static const struct { int32_t len; char d[31]; } s_21 = { 30, { 39,32,40,110,97,109,101,44,32,61,61,44,32,33,61,44,32,60,44,32,60,61,44,32,62,44,32,62,61,41,0 } };
tn_str * t_22 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), t_20, ((tn_str *)&s_21) }, 3);
f__wrong_overlay_look(v0, t_22);
}
}
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_23), 0)) tn_panic(217, 16408117963, 0, 0);
int32_t t_24 = f__next_overlay_look(v2, t_23);
v6 = t_24;
}

}

int32_t t_25 = v4->f9;
if ((t_25 == 0)) {
static const struct { int32_t len; char d[13]; } s_26 = { 12, { 110,101,101,100,115,32,34,110,97,109,101,34,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_26));
}
} else {
static const struct { int32_t len; char d[51]; } s_27 = { 50, { 101,120,112,101,99,116,101,100,32,97,32,118,97,114,105,97,98,108,101,32,110,97,109,101,32,111,114,32,123,34,110,97,109,101,34,58,32,46,46,46,44,32,34,62,61,34,58,32,49,125,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_27));
}
}
int32_t t_28 = f__put_condition(v0, v4);
}
static S_overlay_look_Filter * f__anchor_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2) {
S_game_rows_Doc * v3;
S_overlay_look_Filter * v4;
int32_t v5;
S_game_rows_At v6;
tn_str * v7;
int32_t v8;
int32_t v9;
tn_str * v10;
int32_t v11;
int32_t v12;
S_game_rows_At v13;
int32_t v14;
tn_arr * v15;
S_overlay_look_Pair v16;
void * v17;
S_game_rows_Doc * t_1 = v0->f0;
v3 = t_1;
S_overlay_look_Filter * t_2 = f__filter_overlay_look();
v4 = t_2;
int32_t t_3 = f_kind_of_game_rows(v3, v1);
v5 = t_3;
S_game_rows_At t_4;
uint8_t t_5 = (v5 == 3);
switch (t_5) {
case INT64_C(1):
{
t_4 = v1;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 116,121,112,101,0 } };
S_game_rows_At t_7 = f_value_of_game_rows(v3, v1, ((tn_str *)&s_6));
t_4 = t_7;
break;
}
}
v6 = t_4;
tn_str * t_8 = f__said_overlay_look(v0, v6);
v7 = t_8;
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(v7, ((tn_str *)&s_9)))) {
static const struct { int32_t len; char d[33]; } s_10 = { 32, { 101,120,112,101,99,116,101,100,32,97,32,110,97,109,101,32,111,114,32,123,34,116,121,112,101,34,58,32,46,46,46,125,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_10));
return v4;
}
static const struct { int32_t len; char d[98]; } s_11 = { 97, { 99,117,114,115,111,114,32,115,101,108,101,99,116,101,100,32,104,111,118,101,114,101,100,32,101,110,116,105,116,105,101,115,32,103,104,111,115,116,32,97,114,101,97,32,112,111,105,110,116,32,115,99,114,101,101,110,32,111,114,100,101,114,115,32,114,111,117,116,101,32,114,97,108,108,121,32,109,97,114,107,101,114,115,32,109,97,112,32,114,101,99,116,32,112,97,116,104,0 } };
int32_t t_12 = f__which_overlay_look(v3, v6, ((tn_str *)&s_11), 1);
v8 = t_12;
if ((v8 < 0)) {
static const struct { int32_t len; char d[17]; } s_13 = { 16, { 117,110,107,110,111,119,110,32,97,110,99,104,111,114,32,39,0 } };
static const struct { int32_t len; char d[110]; } s_14 = { 109, { 39,32,40,99,117,114,115,111,114,44,32,115,101,108,101,99,116,101,100,44,32,104,111,118,101,114,101,100,44,32,101,110,116,105,116,105,101,115,44,32,103,104,111,115,116,44,32,97,114,101,97,44,32,114,101,99,116,44,32,112,111,105,110,116,44,32,115,99,114,101,101,110,44,32,111,114,100,101,114,115,44,32,114,111,117,116,101,44,32,114,97,108,108,121,44,32,109,97,114,107,101,114,115,44,32,109,97,112,41,0 } };
tn_str * t_15 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_13), v7, ((tn_str *)&s_14) }, 3);
f__wrong_overlay_look(v0, t_15);
return v4;
}
int32_t t_16;
uint8_t t_17 = (v8 == 13);
switch (t_17) {
case INT64_C(1):
{
t_16 = 5;
break;
}
default: {
int32_t t_18;
uint8_t t_19 = (v8 == 14);
switch (t_19) {
case INT64_C(1):
{
t_18 = 9;
break;
}
default: {
t_18 = v8;
break;
}
}
t_16 = t_18;
break;
}
}
v9 = t_16;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408117988, t_20, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_20].f3 = v9;
if ((v5 != 5)) {
uint8_t t_21 = (v9 == 5);
if (!t_21) {
t_21 = (v9 == 6);
}
uint8_t t_22 = t_21;
if (!t_22) {
t_22 = (v9 == 7);
}
if (t_22) {
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 39,0 } };
static const struct { int32_t len; char d[32]; } s_24 = { 31, { 39,32,110,101,101,100,115,32,99,111,111,114,100,105,110,97,116,101,115,58,32,123,34,116,121,112,101,34,58,32,34,0 } };
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 34,44,32,46,46,46,125,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_23), v7, ((tn_str *)&s_24), v7, ((tn_str *)&s_25) }, 5);
f__wrong_overlay_look(v0, t_26);
}
return v4;
}
static const struct { int32_t len; char d[1]; } s_27 = { 0, { 0 } };
v10 = ((tn_str *)&s_27);
int32_t t_28 = v1.f0;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, 1, &t_29), 0)) tn_panic(217, 16408117994, 0, 0);
v11 = t_29;
int32_t t_30 = f_size_of_game_rows(v3, v1);
int32_t t_31 = t_30;
{
for (v12 = 0; v12 < t_31; v12++) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_32), 0)) tn_panic(217, 16408117996, 0, 0);
v13 = ((S_game_rows_At){ .f0 = t_32 });
f__enter_overlay_look(v0, v11);
static const struct { int32_t len; char d[40]; } s_33 = { 39, { 116,121,112,101,32,115,110,97,112,32,97,114,101,97,32,110,97,109,101,32,114,101,99,116,32,97,116,32,112,111,105,110,116,32,120,32,122,32,121,0 } };
int32_t t_34 = f__which_overlay_look(v3, ((S_game_rows_At){ .f0 = v11 }), ((tn_str *)&s_33), 0);
v14 = t_34;
uint8_t t_35 = (v14 > 0);
if (!t_35) {
uint8_t t_36 = (v14 == 0);
if (!t_36) {
uint8_t t_37 = f__filter_part(v0, v11, v4);
t_36 = t_37;
}
t_35 = (!t_36);
}
if (t_35) {
if ((v14 == 1)) {
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118001, t_38, v2->len);
int32_t t_39 = f__truth_overlay_look(v0, v13);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118001, t_38, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_38].f10 = t_39;
} else {
uint8_t t_40 = (v14 == 2);
if (!t_40) {
t_40 = (v14 == 3);
}
if (t_40) {
int32_t t_41 = f_kind_of_game_rows(v3, v13);
if ((t_41 != 3)) {
static const struct { int32_t len; char d[22]; } s_42 = { 21, { 101,120,112,101,99,116,101,100,32,97,110,32,97,114,101,97,32,110,97,109,101,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_42));
}
tn_str * t_43 = f__said_overlay_look(v0, v13);
v10 = t_43;
} else {
if ((v14 == 4)) {
int32_t t_44 = f_kind_of_game_rows(v3, v13);
uint8_t t_45 = (t_44 != 4);
if (!t_45) {
int32_t t_46 = f_size_of_game_rows(v3, v13);
t_45 = (t_46 != 4);
}
if (t_45) {
static const struct { int32_t len; char d[22]; } s_47 = { 21, { 101,120,112,101,99,116,101,100,32,91,120,44,32,122,44,32,119,44,32,104,93,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_47));
} else {
tn_arr * t_48 = f_list_of_game_rows(v3, v13);
v15 = t_48;
int64_t t_49 = (int64_t)0;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118010, t_49, v2->len);
int64_t t_50 = (int64_t)0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v15->len, 0)) tn_panic(1, 16408118010, t_50, v15->len);
S_game_rows_At t_51 = ((S_game_rows_At *)v15->p)[t_50];
float t_52 = f__f32_overlay_look(v0, t_51);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118010, t_49, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_49].f4 = t_52;
int64_t t_53 = (int64_t)0;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118011, t_53, v2->len);
int64_t t_54 = (int64_t)1;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v15->len, 0)) tn_panic(1, 16408118011, t_54, v15->len);
S_game_rows_At t_55 = ((S_game_rows_At *)v15->p)[t_54];
float t_56 = f__f32_overlay_look(v0, t_55);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118011, t_53, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_53].f5 = t_56;
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118012, t_57, v2->len);
int64_t t_58 = (int64_t)2;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v15->len, 0)) tn_panic(1, 16408118012, t_58, v15->len);
S_game_rows_At t_59 = ((S_game_rows_At *)v15->p)[t_58];
float t_60 = f__f32_overlay_look(v0, t_59);
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118012, t_57, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_57].f6 = t_60;
int64_t t_61 = (int64_t)0;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118013, t_61, v2->len);
int64_t t_62 = (int64_t)3;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v15->len, 0)) tn_panic(1, 16408118013, t_62, v15->len);
S_game_rows_At t_63 = ((S_game_rows_At *)v15->p)[t_62];
float t_64 = f__f32_overlay_look(v0, t_63);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118013, t_61, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_61].f7 = t_64;
}
} else {
uint8_t t_65 = (v14 == 5);
if (!t_65) {
t_65 = (v14 == 6);
}
if (t_65) {
S_overlay_look_Pair t_66 = f__pair_overlay_look(v0, v13);
v16 = t_66;
int64_t t_67 = (int64_t)0;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118017, t_67, v2->len);
float t_68 = v16.f0;
((S_overlay_look_OverlayRow *)v2->p)[t_67].f8 = t_68;
int64_t t_69 = (int64_t)0;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118018, t_69, v2->len);
float t_70 = v16.f1;
((S_overlay_look_OverlayRow *)v2->p)[t_69].f9 = t_70;
} else {
if ((v14 == 7)) {
int64_t t_71 = (int64_t)0;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118020, t_71, v2->len);
float t_72 = f__f32_overlay_look(v0, v13);
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118020, t_71, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_71].f8 = t_72;
} else {
if ((v14 >= 8)) {
int64_t t_73 = (int64_t)0;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118022, t_73, v2->len);
float t_74 = f__f32_overlay_look(v0, v13);
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118022, t_73, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_73].f9 = t_74;
} else {
static const struct { int32_t len; char d[14]; } s_75 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
tn_str * t_76 = f_text_of_game_rows(v3, v11);
static const struct { int32_t len; char d[80]; } s_77 = { 79, { 39,32,40,116,121,112,101,44,32,116,121,112,101,115,44,32,116,97,103,115,44,32,111,119,110,101,114,44,32,102,108,97,103,115,44,32,115,116,97,116,117,115,44,32,104,112,44,32,115,110,97,112,44,32,97,114,101,97,44,32,114,101,99,116,44,32,97,116,44,32,120,44,32,122,32,47,32,121,41,0 } };
tn_str * t_78 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_75), t_76, ((tn_str *)&s_77) }, 3);
f__wrong_above(v0, 1, t_78);
}
}
}
}
}
}
}
f__leave_overlay_look(v0);
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_79), 0)) tn_panic(217, 16408118026, 0, 0);
int32_t t_80 = f__next_overlay_look(v3, t_79);
v11 = t_80;
}

}

void * t_81 = v0->f5;
v17 = t_81;
((void (*)(void *, int32_t, tn_str *))*(void **)v17)(v17, 1, v10);
uint8_t t_82 = (v9 == 5);
if (t_82) {
static const struct { int32_t len; char d[1]; } s_83 = { 0, { 0 } };
t_82 = ((uint8_t)tn_streq(v10, ((tn_str *)&s_83)));
}
uint8_t t_84 = t_82;
if (t_84) {
int64_t t_85 = (int64_t)0;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118030, t_85, v2->len);
float t_86 = ((S_overlay_look_OverlayRow *)v2->p)[t_85].f6;
t_84 = (t_86 <= (0.0f));
}
if (t_84) {
static const struct { int32_t len; char d[48]; } s_87 = { 47, { 97,114,101,97,32,110,101,101,100,115,32,34,97,114,101,97,34,58,32,110,97,109,101,32,111,114,32,34,114,101,99,116,34,58,32,91,120,44,32,122,44,32,119,44,32,104,93,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_87));
}
uint8_t t_88 = f__of_entities(v9);
uint8_t t_89 = (!t_88);
if (t_89) {
uint8_t t_90 = f__says_nothing(v4);
t_89 = (!t_90);
}
if (t_89) {
static const struct { int32_t len; char d[71]; } s_91 = { 70, { 101,110,116,105,116,121,32,102,105,108,116,101,114,115,32,111,110,108,121,32,97,112,112,108,121,32,116,111,32,116,104,101,32,101,110,116,105,116,105,101,115,32,47,32,115,101,108,101,99,116,101,100,32,47,32,104,111,118,101,114,101,100,32,97,110,99,104,111,114,115,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_91));
}
return v4;
}
static inline uint8_t f__of_entities(int32_t v0) {
uint8_t t_1 = (v0 == 1);
if (!t_1) {
t_1 = (v0 == 2);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 3);
}
return t_2;
}
static void f__shape_of(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
static const struct { int32_t len; char d[96]; } s_2 = { 95, { 103,114,105,100,32,99,105,114,99,108,101,32,114,105,110,103,32,114,101,99,116,32,102,111,111,116,112,114,105,110,116,32,108,105,110,101,32,97,114,114,111,119,32,112,97,116,104,32,99,101,108,108,115,32,116,101,120,116,32,105,99,111,110,32,98,97,114,32,100,105,115,99,32,108,97,98,101,108,32,105,109,97,103,101,32,100,101,99,97,108,32,98,97,114,115,0 } };
int32_t t_3 = f__which_overlay_look(t_1, v1, ((tn_str *)&s_2), 1);
v4 = t_3;
if ((v4 < 0)) {
static const struct { int32_t len; char d[16]; } s_4 = { 15, { 117,110,107,110,111,119,110,32,115,104,97,112,101,32,39,0 } };
tn_str * t_5 = f__said_overlay_look(v0, v1);
static const struct { int32_t len; char d[83]; } s_6 = { 82, { 39,32,40,103,114,105,100,44,32,99,105,114,99,108,101,44,32,114,105,110,103,44,32,114,101,99,116,44,32,102,111,111,116,112,114,105,110,116,44,32,108,105,110,101,44,32,97,114,114,111,119,44,32,112,97,116,104,44,32,99,101,108,108,115,44,32,116,101,120,116,44,32,105,99,111,110,44,32,98,97,114,41,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_5, ((tn_str *)&s_6) }, 3);
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, t_7);
return;
}
int32_t t_8;
uint8_t t_9 = (v4 < 12);
switch (t_9) {
case INT64_C(1):
{
t_8 = v4;
break;
}
default: {
int32_t t_10;
uint8_t t_11 = (v4 == 12);
switch (t_11) {
case INT64_C(1):
{
t_10 = 1;
break;
}
default: {
int32_t t_12;
uint8_t t_13 = (v4 == 13);
switch (t_13) {
case INT64_C(1):
{
t_12 = 9;
break;
}
default: {
int32_t t_14;
uint8_t t_15 = (v4 == 16);
switch (t_15) {
case INT64_C(1):
{
t_14 = 11;
break;
}
default: {
t_14 = 10;
break;
}
}
t_12 = t_14;
break;
}
}
t_10 = t_12;
break;
}
}
t_8 = t_10;
break;
}
}
v5 = t_8;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118044, t_16, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_16].f11 = v5;
uint8_t t_17 = (v5 == 1);
if (!t_17) {
t_17 = (v5 == 0);
}
uint8_t t_18 = t_17;
if (!t_18) {
t_18 = (v5 == 8);
}
uint8_t t_19 = t_18;
if (!t_19) {
t_19 = (v5 == 10);
}
if (t_19) {
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 16408118046, t_20, v3->len);
((S_overlay_look_OverlayStyle *)v3->p)[t_20].f37 = 1;
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v3->len, 0)) tn_panic(1, 16408118047, t_21, v3->len);
((S_overlay_look_OverlayStyle *)v3->p)[t_21].f38 = 0;
} else {
uint8_t t_22 = (v5 == 9);
if (!t_22) {
t_22 = (v5 == 11);
}
if (t_22) {
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 16408118048, t_23, v3->len);
((S_overlay_look_OverlayStyle *)v3->p)[t_23].f43 = 2;
}
}
}
static void f__only_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_str * v2) {
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1.f0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 16408118054, 0, 0);
v3 = t_2;
S_game_rows_Doc * t_3 = v0->f0;
int32_t t_4 = f_size_of_game_rows(t_3, v1);
int32_t t_5 = t_4;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v4 = 0; v4 < t_5; v4++) { tn_release(m_6); tn_del_round(dr_7); tn_side_round(&sv0);
S_game_rows_Doc * t_8 = v0->f0;
int32_t t_9 = f__which_overlay_look(t_8, ((S_game_rows_At){ .f0 = v3 }), v2, 0);
if ((t_9 < 0)) {
static const struct { int32_t len; char d[14]; } s_10 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
S_game_rows_Doc * t_11 = v0->f0;
tn_str * t_12 = f_text_of_game_rows(t_11, v3);
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 39,32,40,0 } };
tn_str * t_14 = f__listed_overlay_look(v2);
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 41,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), t_12, ((tn_str *)&s_13), t_14, ((tn_str *)&s_15) }, 5);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, t_16);
}
S_game_rows_Doc * t_17 = v0->f0;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_18), 0)) tn_panic(217, 16408118057, 0, 0);
int32_t t_19 = f__next_overlay_look(t_17, t_18);
v3 = t_19;
}
tn_release(m_6); tn_del_round(dr_7); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
}
static void f__radius_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2) {
int32_t v3;
tn_str * v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
v3 = t_2;
if ((v3 == 2)) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118064, t_3, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_3].f13 = 0;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118065, t_4, v2->len);
tn_ks = ks; tn_ksd = ksd;
float t_5 = f__f32_overlay_look(v0, v1);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118065, t_4, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_4].f14 = t_5;
return;
}
if ((v3 != 3)) {
static const struct { int32_t len; char d[33]; } s_6 = { 32, { 101,120,112,101,99,116,101,100,32,97,32,110,117,109,98,101,114,32,111,114,32,97,32,115,116,97,116,32,110,97,109,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_6));
return;
}
tn_str * t_7 = f__said_overlay_look(v0, v1);
v4 = t_7;
v5 = 0;
for (;;) {
int32_t t_8 = v4->len;
uint8_t t_9 = (v5 < t_8);
if (t_9) {
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 16408118074, t_10, v4->len);
int32_t t_11 = (uint8_t)v4->d[t_10];
t_9 = (t_11 != 58);
}
if (!t_9) break;
v5 = (v5 + 1);
}


int32_t t_12 = v4->len;
if ((v5 < t_12)) {
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118075, t_13, v2->len);
int32_t t_14 = f__leading(v4, (v5 + 1));
((S_overlay_look_OverlayRow *)v2->p)[t_13].f17 = t_14;
}
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 114,97,110,103,101,0 } };
static const struct { int32_t len; char d[9]; } s_16 = { 8, { 109,105,110,82,97,110,103,101,0 } };
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 115,105,103,104,116,0 } };
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 97,117,114,97,0 } };
static const struct { int32_t len; char d[12]; } s_19 = { 11, { 98,117,105,108,100,82,97,100,105,117,115,0 } };
static const struct { int32_t len; char d[10]; } s_20 = { 9, { 115,101,108,101,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[8]; } s_21 = { 7, { 99,97,112,116,117,114,101,0 } };
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 99,108,97,105,109,0 } };
static const struct { int32_t len; char d[10]; } s_23 = { 9, { 102,111,111,116,112,114,105,110,116,0 } };
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 97,98,105,108,105,116,121,0 } };
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 108,101,97,115,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_26 = tn_arr_new(11, 8, 16408118076);
#else
tn_arr * t_26 = tn_arr_new(11, 4, 16408118076);
#endif
((tn_str * *)t_26->p)[0] = ((tn_str *)&s_15);
((tn_str * *)t_26->p)[1] = ((tn_str *)&s_16);
((tn_str * *)t_26->p)[2] = ((tn_str *)&s_17);
((tn_str * *)t_26->p)[3] = ((tn_str *)&s_18);
((tn_str * *)t_26->p)[4] = ((tn_str *)&s_19);
((tn_str * *)t_26->p)[5] = ((tn_str *)&s_20);
((tn_str * *)t_26->p)[6] = ((tn_str *)&s_21);
((tn_str * *)t_26->p)[7] = ((tn_str *)&s_22);
((tn_str * *)t_26->p)[8] = ((tn_str *)&s_23);
((tn_str * *)t_26->p)[9] = ((tn_str *)&s_24);
((tn_str * *)t_26->p)[10] = ((tn_str *)&s_25);
tn_str * t_27 = tn_slice(v4, 0, (int64_t)v5, 16408118076);
int32_t t_28 = (int32_t)tn_index_str(t_26, (int64_t)t_27);
v6 = t_28;
if ((v6 < 0)) {
static const struct { int32_t len; char d[17]; } s_29 = { 16, { 117,110,107,110,111,119,110,32,114,97,100,105,117,115,32,39,0 } };
static const struct { int32_t len; char d[121]; } s_30 = { 120, { 39,32,40,97,32,110,117,109,98,101,114,44,32,114,97,110,103,101,91,58,119,101,97,112,111,110,93,44,32,109,105,110,82,97,110,103,101,44,32,115,105,103,104,116,44,32,97,117,114,97,44,32,98,117,105,108,100,82,97,100,105,117,115,44,32,115,101,108,101,99,116,105,111,110,44,32,99,97,112,116,117,114,101,44,32,99,108,97,105,109,44,32,102,111,111,116,112,114,105,110,116,44,32,97,98,105,108,105,116,121,58,78,44,32,108,101,97,115,104,41,0 } };
tn_str * t_31 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_29), v4, ((tn_str *)&s_30) }, 3);
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, t_31);
}
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118078, t_32, v2->len);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_33), 0)) tn_panic(217, 16408118078, 0, 0);
((S_overlay_look_OverlayRow *)v2->p)[t_32].f13 = t_33;
}
static void f__shape_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3) {
S_game_rows_Doc * v4;
S_game_rows_At v5;
int32_t v6;
int32_t v7;
S_game_rows_At v8;
int32_t v9;
S_overlay_look_Pair v10;
int32_t v11;
int32_t v12;
S_overlay_look_Pair v13;
int32_t v14;
S_overlay_look_Reader * v15;
S_game_rows_At v16;
int32_t v17;
tn_str * v18;
void * v19;
S_overlay_look_Reader * v20;
S_game_rows_At v21;
int32_t v22;
tn_str * v23;
void * v24;
int32_t v25;
int32_t v26;
S_game_rows_Doc * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = f_kind_of_game_rows(v4, v1);
if ((t_2 == 3)) {
f__shape_of(v0, v1, v2, v3);
return;
}
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,121,112,101,0 } };
S_game_rows_At t_4 = f_value_of_game_rows(v4, v1, ((tn_str *)&s_3));
v5 = t_4;
int32_t t_5 = f_kind_of_game_rows(v4, v5);
if ((t_5 != 3)) {
static const struct { int32_t len; char d[39]; } s_6 = { 38, { 101,120,112,101,99,116,101,100,32,97,32,115,104,97,112,101,32,110,97,109,101,32,111,114,32,123,34,116,121,112,101,34,58,32,46,46,46,125,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_6));
return;
}
int32_t t_7 = v5.f0;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 16408118101, 0, 0);
f__enter_overlay_look(v0, t_8);
f__shape_of(v0, v5, v2, v3);
f__leave_overlay_look(v0);
static const struct { int32_t len; char d[141]; } s_9 = { 140, { 116,121,112,101,32,114,97,100,105,117,115,32,114,97,100,105,117,115,65,100,100,32,114,97,100,105,117,115,83,99,97,108,101,32,115,105,122,101,32,109,97,114,103,105,110,32,115,113,117,97,114,101,32,112,114,101,100,105,99,97,116,101,32,116,101,120,116,32,105,109,97,103,101,32,118,97,108,117,101,32,119,105,100,116,104,32,119,105,100,116,104,83,116,114,117,99,116,117,114,101,32,104,101,105,103,104,116,32,116,111,32,104,101,97,100,32,104,105,103,104,108,105,103,104,116,70,111,111,116,112,114,105,110,116,32,105,110,100,101,120,0 } };
f__only_overlay_look(v0, v1, ((tn_str *)&s_9));
int32_t t_10 = v1.f0;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 16408118105, 0, 0);
v6 = t_11;
int32_t t_12 = f_size_of_game_rows(v4, v1);
int32_t t_13 = t_12;
{
for (v7 = 0; v7 < t_13; v7++) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_14), 0)) tn_panic(217, 16408118107, 0, 0);
v8 = ((S_game_rows_At){ .f0 = t_14 });
f__enter_overlay_look(v0, v6);
static const struct { int32_t len; char d[141]; } s_15 = { 140, { 116,121,112,101,32,114,97,100,105,117,115,32,114,97,100,105,117,115,65,100,100,32,114,97,100,105,117,115,83,99,97,108,101,32,115,105,122,101,32,109,97,114,103,105,110,32,115,113,117,97,114,101,32,112,114,101,100,105,99,97,116,101,32,116,101,120,116,32,105,109,97,103,101,32,118,97,108,117,101,32,119,105,100,116,104,32,119,105,100,116,104,83,116,114,117,99,116,117,114,101,32,104,101,105,103,104,116,32,116,111,32,104,101,97,100,32,104,105,103,104,108,105,103,104,116,70,111,111,116,112,114,105,110,116,32,105,110,100,101,120,0 } };
int32_t t_16 = f__which_overlay_look(v4, ((S_game_rows_At){ .f0 = v6 }), ((tn_str *)&s_15), 0);
v9 = t_16;
if ((v9 == 1)) {
f__radius_overlay_look(v0, v8, v2);
} else {
if ((v9 == 2)) {
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118113, t_17, v2->len);
float t_18 = f__f32_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118113, t_17, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_17].f15 = t_18;
} else {
if ((v9 == 3)) {
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118115, t_19, v2->len);
float t_20 = f__f32_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118115, t_19, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_19].f16 = t_20;
} else {
if ((v9 == 4)) {
S_overlay_look_Pair t_21 = f__pair_overlay_look(v0, v8);
v10 = t_21;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118118, t_22, v2->len);
float t_23 = v10.f0;
((S_overlay_look_OverlayRow *)v2->p)[t_22].f18 = t_23;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118119, t_24, v2->len);
float t_25 = v10.f1;
((S_overlay_look_OverlayRow *)v2->p)[t_24].f19 = t_25;
} else {
if ((v9 == 5)) {
int64_t t_26 = (int64_t)0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118121, t_26, v2->len);
float t_27 = f__f32_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118121, t_26, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_26].f20 = t_27;
} else {
if ((v9 == 6)) {
int64_t t_28 = (int64_t)0;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118123, t_28, v2->len);
int32_t t_29 = f__truth_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118123, t_28, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_28].f21 = t_29;
} else {
if ((v9 == 7)) {
int32_t t_30 = f_kind_of_game_rows(v4, v8);
if ((t_30 != 3)) {
static const struct { int32_t len; char d[26]; } s_31 = { 25, { 101,120,112,101,99,116,101,100,32,97,32,112,114,101,100,105,99,97,116,101,32,110,97,109,101,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_31));
} else {
static const struct { int32_t len; char d[172]; } s_32 = { 171, { 111,107,32,98,117,105,108,100,97,98,108,101,32,98,108,111,99,107,101,100,32,98,117,105,108,100,114,97,100,105,117,115,32,119,97,108,107,97,98,108,101,32,119,97,116,101,114,32,114,101,115,111,117,114,99,101,32,99,114,101,101,112,32,114,111,97,100,32,114,101,103,105,111,110,32,116,101,114,114,105,116,111,114,121,32,101,110,101,109,121,116,101,114,114,105,116,111,114,121,32,97,110,121,116,101,114,114,105,116,111,114,121,32,116,101,114,114,105,116,111,114,121,101,100,103,101,32,118,105,115,105,98,108,101,32,101,120,112,108,111,114,101,100,32,102,111,103,103,101,100,32,117,110,101,120,112,108,111,114,101,100,32,112,108,97,99,101,97,98,108,101,0 } };
int32_t t_33 = f__which_overlay_look(v4, v8, ((tn_str *)&s_32), 1);
v11 = t_33;
if ((v11 < 0)) {
static const struct { int32_t len; char d[20]; } s_34 = { 19, { 117,110,107,110,111,119,110,32,112,114,101,100,105,99,97,116,101,32,39,0 } };
tn_str * t_35 = f__said_overlay_look(v0, v8);
static const struct { int32_t len; char d[183]; } s_36 = { 182, { 39,32,40,111,107,44,32,98,117,105,108,100,97,98,108,101,44,32,98,108,111,99,107,101,100,44,32,98,117,105,108,100,82,97,100,105,117,115,44,32,119,97,108,107,97,98,108,101,44,32,119,97,116,101,114,44,32,114,101,115,111,117,114,99,101,44,32,99,114,101,101,112,44,32,114,111,97,100,44,32,114,101,103,105,111,110,44,32,116,101,114,114,105,116,111,114,121,44,32,101,110,101,109,121,84,101,114,114,105,116,111,114,121,44,32,97,110,121,84,101,114,114,105,116,111,114,121,44,32,116,101,114,114,105,116,111,114,121,69,100,103,101,44,32,118,105,115,105,98,108,101,44,32,101,120,112,108,111,114,101,100,44,32,102,111,103,103,101,100,44,32,117,110,101,120,112,108,111,114,101,100,41,0 } };
tn_str * t_37 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), t_35, ((tn_str *)&s_36) }, 3);
f__wrong_overlay_look(v0, t_37);
}
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118132, t_38, v2->len);
int32_t t_39;
uint8_t t_40 = (v11 == 18);
switch (t_40) {
case INT64_C(1):
{
t_39 = 1;
break;
}
default: {
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_41), 0)) tn_panic(217, 16408118132, 0, 0);
t_39 = t_41;
break;
}
}
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118132, t_38, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_38].f12 = t_39;
}
} else {
if ((v9 == 8)) {
v15 = v0;
v16 = v8;
S_game_rows_Doc * t_42 = v15->f0;
int32_t t_43 = f_kind_of_game_rows(t_42, v16);
if ((t_43 != 3)) {
static const struct { int32_t len; char d[18]; } s_44 = { 17, { 101,120,112,101,99,116,101,100,32,97,32,115,116,114,105,110,103,0 } };
f__wrong_overlay_look(v15, ((tn_str *)&s_44));
}
void * t_45 = v15->f5;
v19 = t_45;
char *m_46 = tn_mark();
int64_t dr_47 = tn_del_in();
{
for (v25 = 0; v25 < 1; v25++) { tn_release(m_46); tn_del_round(dr_47);
if ((2 == 3)) {
tn_str * t_48 = f__said_overlay_look(v15, v16);
static const struct { int32_t len; char d[1]; } s_49 = { 0, { 0 } };
v15->f7 = ((uint8_t)!tn_streq(t_48, ((tn_str *)&s_49)));
}
}
tn_release(m_46); tn_del_round(dr_47);
}
 tn_del_out(dr_47);
tn_str * t_50 = f__said_overlay_look(v15, v16);
((void (*)(void *, int32_t, tn_str *))*(void **)v19)(v19, 2, t_50);
} else {
if ((v9 == 9)) {
v20 = v0;
v21 = v8;
S_game_rows_Doc * t_51 = v20->f0;
int32_t t_52 = f_kind_of_game_rows(t_51, v21);
if ((t_52 != 3)) {
static const struct { int32_t len; char d[24]; } s_53 = { 23, { 101,120,112,101,99,116,101,100,32,97,32,116,101,120,116,117,114,101,32,112,97,116,104,0 } };
f__wrong_overlay_look(v20, ((tn_str *)&s_53));
}
void * t_54 = v20->f5;
v24 = t_54;
char *m_55 = tn_mark();
int64_t dr_56 = tn_del_in();
{
for (v26 = 0; v26 < 1; v26++) { tn_release(m_55); tn_del_round(dr_56);
if ((3 == 3)) {
tn_str * t_57 = f__said_overlay_look(v20, v21);
static const struct { int32_t len; char d[1]; } s_58 = { 0, { 0 } };
v20->f7 = ((uint8_t)!tn_streq(t_57, ((tn_str *)&s_58)));
}
}
tn_release(m_55); tn_del_round(dr_56);
}
 tn_del_out(dr_56);
tn_str * t_59 = f__said_overlay_look(v20, v21);
((void (*)(void *, int32_t, tn_str *))*(void **)v24)(v24, 3, t_59);
} else {
if ((v9 == 10)) {
static const struct { int32_t len; char d[50]; } s_60 = { 49, { 104,112,32,101,110,101,114,103,121,32,98,117,105,108,100,32,103,97,114,114,105,115,111,110,32,112,114,111,100,117,99,116,105,111,110,32,99,97,114,114,121,32,99,97,112,116,117,114,101,0 } };
int32_t t_61 = f__which_overlay_look(v4, v8, ((tn_str *)&s_60), 0);
v12 = t_61;
uint8_t t_62 = (v12 < 0);
if (!t_62) {
int32_t t_63 = f_kind_of_game_rows(v4, v8);
t_62 = (t_63 != 3);
}
if (t_62) {
static const struct { int32_t len; char d[16]; } s_64 = { 15, { 117,110,107,110,111,119,110,32,118,97,108,117,101,32,39,0 } };
tn_str * t_65 = f__said_overlay_look(v0, v8);
static const struct { int32_t len; char d[60]; } s_66 = { 59, { 39,32,40,104,112,44,32,101,110,101,114,103,121,44,32,98,117,105,108,100,44,32,103,97,114,114,105,115,111,110,44,32,112,114,111,100,117,99,116,105,111,110,44,32,99,97,114,114,121,44,32,99,97,112,116,117,114,101,41,0 } };
tn_str * t_67 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_64), t_65, ((tn_str *)&s_66) }, 3);
f__wrong_overlay_look(v0, t_67);
}
int64_t t_68 = (int64_t)0;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118141, t_68, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_68].f23 = v12;
} else {
if ((v9 == 11)) {
int64_t t_69 = (int64_t)0;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118143, t_69, v2->len);
float t_70 = f__f32_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118143, t_69, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_69].f24 = t_70;
int64_t t_71 = (int64_t)0;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118144, t_71, v2->len);
int64_t t_72 = (int64_t)0;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118144, t_72, v2->len);
float t_73 = ((S_overlay_look_OverlayRow *)v2->p)[t_72].f24;
((S_overlay_look_OverlayRow *)v2->p)[t_71].f25 = t_73;
} else {
if ((v9 == 12)) {
int64_t t_74 = (int64_t)0;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118146, t_74, v2->len);
float t_75 = f__f32_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118146, t_74, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_74].f25 = t_75;
} else {
if ((v9 == 13)) {
int64_t t_76 = (int64_t)0;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118148, t_76, v2->len);
float t_77 = f__f32_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118148, t_76, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_76].f26 = t_77;
} else {
if ((v9 == 14)) {
int32_t t_78 = f_kind_of_game_rows(v4, v8);
if ((t_78 == 4)) {
S_overlay_look_Pair t_79 = f__pair_overlay_look(v0, v8);
v13 = t_79;
int64_t t_80 = (int64_t)0;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118152, t_80, v2->len);
float t_81 = v13.f0;
((S_overlay_look_OverlayRow *)v2->p)[t_80].f28 = t_81;
int64_t t_82 = (int64_t)0;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118153, t_82, v2->len);
float t_83 = v13.f1;
((S_overlay_look_OverlayRow *)v2->p)[t_82].f29 = t_83;
int64_t t_84 = (int64_t)0;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118154, t_84, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_84].f27 = 4;
} else {
int32_t t_85;
int32_t t_86 = f_kind_of_game_rows(v4, v8);
uint8_t t_87 = (t_86 == 3);
switch (t_87) {
case INT64_C(1):
{
static const struct { int32_t len; char d[28]; } s_88 = { 27, { 116,97,114,103,101,116,32,114,97,108,108,121,32,99,117,114,115,111,114,32,45,32,111,114,100,101,114,0 } };
int32_t t_89 = f__which_overlay_look(v4, v8, ((tn_str *)&s_88), 0);
t_85 = t_89;
break;
}
default: {
t_85 = (-1);
break;
}
}
v14 = t_85;
uint8_t t_90 = (v14 < 0);
if (!t_90) {
t_90 = (v14 == 3);
}
if (t_90) {
static const struct { int32_t len; char d[48]; } s_91 = { 47, { 101,120,112,101,99,116,101,100,32,116,97,114,103,101,116,44,32,114,97,108,108,121,44,32,99,117,114,115,111,114,44,32,111,114,100,101,114,32,111,114,32,91,120,44,32,122,93,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_91));
}
int64_t t_92 = (int64_t)0;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118158, t_92, v2->len);
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v14, 1, &t_93), 0)) tn_panic(217, 16408118158, 0, 0);
((S_overlay_look_OverlayRow *)v2->p)[t_92].f27 = t_93;
}
} else {
if ((v9 == 15)) {
int64_t t_94 = (int64_t)0;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118161, t_94, v2->len);
float t_95 = f__f32_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118161, t_94, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_94].f30 = t_95;
} else {
if ((v9 == 16)) {
int64_t t_96 = (int64_t)0;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118163, t_96, v2->len);
int32_t t_97 = f__truth_overlay_look(v0, v8);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118163, t_96, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_96].f22 = t_97;
} else {
if ((v9 == 17)) {
int64_t t_98 = (int64_t)0;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118164, t_98, v2->len);
float t_99 = f__f32_overlay_look(v0, v8);
int32_t t_100 = f__whole_overlay_look(t_99);
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118164, t_98, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_98].f17 = t_100;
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
f__leave_overlay_look(v0);
int32_t t_101; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_101), 0)) tn_panic(217, 16408118166, 0, 0);
int32_t t_102 = f__next_overlay_look(v4, t_101);
v6 = t_102;
}

}

}
static inline void f__put_colour(tn_arr * v0, int32_t v1, S_overlay_look_OverlayTint v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 == 0)) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118172, t_1, v0->len);
((S_overlay_look_OverlayStyle *)v0->p)[t_1].f1 = v2;
}
if ((v1 == 1)) {
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118173, t_2, v0->len);
((S_overlay_look_OverlayStyle *)v0->p)[t_2].f2 = v2;
}
if ((v1 == 2)) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118174, t_3, v0->len);
((S_overlay_look_OverlayStyle *)v0->p)[t_3].f3 = v2;
}
if ((v1 == 3)) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118175, t_4, v0->len);
((S_overlay_look_OverlayStyle *)v0->p)[t_4].f4 = v2;
}
if ((v1 == 4)) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118176, t_5, v0->len);
((S_overlay_look_OverlayStyle *)v0->p)[t_5].f5 = v2;
}
if ((v1 == 5)) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118177, t_6, v0->len);
((S_overlay_look_OverlayStyle *)v0->p)[t_6].f6 = v2;
}
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118178, t_7, v0->len);
int32_t t_8 = ((S_overlay_look_OverlayStyle *)v0->p)[t_7].f10;
((S_overlay_look_OverlayStyle *)v0->p)[t_7].f10 = (t_8 | ((int32_t)((uint32_t)1 << (v1 & 31))));
}
static void f__colours_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
if ((t_2 != 5)) {
static const struct { int32_t len; char d[69]; } s_3 = { 68, { 101,120,112,101,99,116,101,100,32,123,34,116,114,117,101,34,58,32,99,111,108,111,117,114,44,32,34,102,97,108,115,101,34,58,32,99,111,108,111,117,114,44,32,34,111,119,110,34,58,32,46,46,46,44,32,34,101,110,101,109,121,34,58,32,46,46,46,125,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_3));
return;
}
int32_t t_4 = v1.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16408118188, 0, 0);
v3 = t_5;
S_game_rows_Doc * t_6 = v0->f0;
int32_t t_7 = f_size_of_game_rows(t_6, v1);
int32_t t_8 = t_7;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v4 = 0; v4 < t_8; v4++) { tn_release(m_9); tn_del_round(dr_10); tn_side_round(&sv0);
S_game_rows_Doc * t_11 = v0->f0;
static const struct { int32_t len; char d[48]; } s_12 = { 47, { 116,114,117,101,32,102,97,108,115,101,32,111,119,110,32,97,108,108,121,32,101,110,101,109,121,32,110,101,117,116,114,97,108,32,111,107,32,121,101,115,32,98,97,100,32,110,111,0 } };
int32_t t_13 = f__which_overlay_look(t_11, ((S_game_rows_At){ .f0 = v3 }), ((tn_str *)&s_12), 0);
v5 = t_13;
if ((v5 < 0)) {
static const struct { int32_t len; char d[14]; } s_14 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
S_game_rows_Doc * t_15 = v0->f0;
tn_str * t_16 = f_text_of_game_rows(t_15, v3);
static const struct { int32_t len; char d[43]; } s_17 = { 42, { 39,32,40,116,114,117,101,44,32,102,97,108,115,101,44,32,111,119,110,44,32,97,108,108,121,44,32,101,110,101,109,121,44,32,110,101,117,116,114,97,108,41,0 } };
tn_str * t_18 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_14), t_16, ((tn_str *)&s_17) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, t_18);
} else {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__enter_overlay_look(v0, v3);
S_0globals * t_19 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_20 = t_19->f225;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16408118195, t_21, t_20->len);
int32_t t_22 = ((int32_t *)t_20->p)[t_21];
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_23), 0)) tn_panic(217, 16408118195, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_OverlayTint t_24 = f__colour_overlay_look(v0, ((S_game_rows_At){ .f0 = t_23 }));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_colour(v2, t_22, t_24);
f__leave_overlay_look(v0);
}
S_game_rows_Doc * t_25 = v0->f0;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_26), 0)) tn_panic(217, 16408118198, 0, 0);
int32_t t_27 = f__next_overlay_look(t_25, t_26);
v3 = t_27;
}
tn_release(m_9); tn_del_round(dr_10); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_10);
}
static void f__stops_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
float v5;
int32_t v6;
S_overlay_look_Stop v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
if ((t_2 != 4)) {
static const struct { int32_t len; char d[59]; } s_3 = { 58, { 101,120,112,101,99,116,101,100,32,91,91,118,97,108,117,101,44,32,99,111,108,111,117,114,93,44,32,46,46,46,93,32,40,102,105,114,115,116,32,115,116,111,112,32,62,61,32,118,97,108,117,101,32,119,105,110,115,41,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_3));
return;
}
int32_t t_4 = v1.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16408118212, 0, 0);
v3 = t_5;
S_game_rows_Doc * t_6 = v0->f0;
int32_t t_7 = f_size_of_game_rows(t_6, v1);
int32_t t_8 = t_7;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v4 = 0; v4 < t_8; v4++) { tn_release(m_9); tn_del_round(dr_10); tn_side_round(&sv0);
S_game_rows_Doc * t_11 = v0->f0;
tn_arr * t_12 = t_11->f2;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16408118214, t_13, t_12->len);
int32_t t_14 = ((S_game_data_TextSpot *)t_12->p)[t_13].f0;
uint8_t t_15 = (t_14 != 4);
if (!t_15) {
S_game_rows_Doc * t_16 = v0->f0;
tn_arr * t_17 = t_16->f2;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16408118214, t_18, t_17->len);
int32_t t_19 = ((S_game_data_TextSpot *)t_17->p)[t_18].f3;
t_15 = (t_19 != 2);
}
if (t_15) {
static const struct { int32_t len; char d[25]; } s_20 = { 24, { 101,120,112,101,99,116,101,100,32,91,118,97,108,117,101,44,32,99,111,108,111,117,114,93,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, ((tn_str *)&s_20));
tn_side_exit(&sv0);
tn_del_out(dr_10);
return;
}
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_21), 0)) tn_panic(217, 16408118218, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
float t_22 = f__f32_overlay_look(v0, ((S_game_rows_At){ .f0 = t_21 }));
v5 = t_22;
S_game_rows_Doc * t_23 = v0->f0;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_24), 0)) tn_panic(217, 16408118219, 0, 0);
int32_t t_25 = f__next_overlay_look(t_23, t_24);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_OverlayTint t_26 = f__colour_overlay_look(v0, ((S_game_rows_At){ .f0 = t_25 }));
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, sizeof(S_overlay_look_Stop), (ks ? ks : &sv0));
((S_overlay_look_Stop *)v2->p)[v2->len++] = ((S_overlay_look_Stop){ .f0 = v5, .f1 = t_26 });
S_game_rows_Doc * t_27 = v0->f0;
int32_t t_28 = f__next_overlay_look(t_27, v3);
v3 = t_28;
}
tn_release(m_9); tn_del_round(dr_10); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_10);
int32_t t_29 = v2->len;
int32_t t_30 = t_29;
int64_t l_31 = v2->len; void *d_31 = (void *)v2->p;
{
for (v6 = 1; v6 < t_30; v6++) {
int64_t t_32 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_31, 0)) tn_panic(1, 16408118223, t_32, l_31);
S_overlay_look_Stop t_33 = ((S_overlay_look_Stop *)d_31)[t_32];
v7 = t_33;
v8 = v6;
for (;;) {
uint8_t t_34 = (v8 > 0);
if (t_34) {
float t_35 = v7.f0;
int64_t t_36 = ((int64_t)v8 - (int64_t)1);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_31, 0)) tn_panic(1, 16408118225, t_36, l_31);
float t_37 = ((S_overlay_look_Stop *)d_31)[t_36].f0;
t_34 = ((uint8_t)tn_lt_f32(t_35, t_37));
}
if (!t_34) break;
int64_t t_38 = (int64_t)v8;
int64_t t_39 = ((int64_t)v8 - (int64_t)1);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_31, 0)) tn_panic(1, 16408118226, t_39, l_31);
S_overlay_look_Stop t_40 = ((S_overlay_look_Stop *)d_31)[t_39];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_31, 0)) tn_panic(1, 16408118226, t_38, l_31);
((S_overlay_look_Stop *)d_31)[t_38] = t_40;
v8 = (v8 - 1);
}


int64_t t_41 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_31, 0)) tn_panic(1, 16408118229, t_41, l_31);
((S_overlay_look_Stop *)d_31)[t_41] = v7;
}

}

}
static void f__style_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, tn_arr * v3) {
S_game_rows_Doc * v4;
int32_t v5;
int32_t v6;
S_game_rows_At v7;
uint8_t v8;
int32_t v9;
S_overlay_look_OverlayTint v10;
S_overlay_look_OverlayTint v11;
S_overlay_look_Pair v12;
S_overlay_look_Pair v13;
S_overlay_look_Pair v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = f_kind_of_game_rows(v4, v1);
if ((t_2 != 5)) {
static const struct { int32_t len; char d[19]; } s_3 = { 18, { 101,120,112,101,99,116,101,100,32,97,110,32,111,98,106,101,99,116,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_3));
return;
}
int32_t t_4 = v1.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16408118241, 0, 0);
v5 = t_5;
int32_t t_6 = f_size_of_game_rows(v4, v1);
int32_t t_7 = t_6;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
{
for (v6 = 0; v6 < t_7; v6++) { tn_release(m_8); tn_del_round(dr_9); tn_side_round(&sv0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_10), 0)) tn_panic(217, 16408118243, 0, 0);
v7 = ((S_game_rows_At){ .f0 = t_10 });
int32_t t_11 = f_kind_of_game_rows(v4, v7);
v8 = (t_11 == 1);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__enter_overlay_look(v0, v5);
static const struct { int32_t len; char d[286]; } s_12 = { 285, { 99,111,108,111,114,32,99,111,108,111,114,115,32,115,116,111,112,115,32,102,105,108,108,67,111,108,111,114,32,108,105,110,101,67,111,108,111,114,32,98,97,99,107,103,114,111,117,110,100,32,98,97,99,107,103,114,111,117,110,100,83,104,97,100,101,32,98,97,99,107,103,114,111,117,110,100,65,108,112,104,97,32,97,108,112,104,97,32,116,104,105,99,107,110,101,115,115,32,100,97,115,104,32,115,99,114,111,108,108,32,112,117,108,115,101,32,112,117,108,115,101,77,105,110,32,114,111,116,97,116,101,32,102,97,100,101,73,110,32,102,97,100,101,79,117,116,32,102,97,100,101,32,108,105,102,116,32,114,111,117,110,100,105,110,103,32,112,97,100,100,105,110,103,32,98,111,114,100,101,114,32,111,102,102,115,101,116,32,115,101,103,109,101,110,116,115,32,102,105,108,108,32,111,117,116,108,105,110,101,32,111,110,84,111,112,32,97,100,100,105,116,105,118,101,32,98,108,101,110,100,32,115,104,97,100,111,119,32,102,97,108,108,111,102,102,32,111,117,116,101,114,65,108,112,104,97,32,115,112,97,99,101,32,103,114,111,117,110,100,32,119,105,100,116,104,32,100,101,112,116,104,84,101,115,116,0 } };
int32_t t_13 = f__which_overlay_look(v4, ((S_game_rows_At){ .f0 = v5 }), ((tn_str *)&s_12), 0);
v9 = t_13;
if ((v9 < 0)) {
static const struct { int32_t len; char d[14]; } s_14 = { 13, { 117,110,107,110,111,119,110,32,107,101,121,32,39,0 } };
tn_str * t_15 = f_text_of_game_rows(v4, v5);
static const struct { int32_t len; char d[307]; } s_16 = { 306, { 39,32,40,99,111,108,111,114,44,32,99,111,108,111,114,115,44,32,115,116,111,112,115,44,32,102,105,108,108,67,111,108,111,114,44,32,108,105,110,101,67,111,108,111,114,44,32,98,97,99,107,103,114,111,117,110,100,44,32,98,97,99,107,103,114,111,117,110,100,83,104,97,100,101,44,32,98,97,99,107,103,114,111,117,110,100,65,108,112,104,97,44,32,97,108,112,104,97,44,32,116,104,105,99,107,110,101,115,115,44,32,100,97,115,104,44,32,115,99,114,111,108,108,44,32,112,117,108,115,101,44,32,112,117,108,115,101,77,105,110,44,32,114,111,116,97,116,101,44,32,102,97,100,101,73,110,44,32,102,97,100,101,79,117,116,44,32,102,97,100,101,44,32,108,105,102,116,44,32,114,111,117,110,100,105,110,103,44,32,112,97,100,100,105,110,103,44,32,98,111,114,100,101,114,44,32,111,102,102,115,101,116,44,32,115,101,103,109,101,110,116,115,44,32,102,105,108,108,44,32,111,117,116,108,105,110,101,44,32,111,110,84,111,112,44,32,97,100,100,105,116,105,118,101,44,32,98,108,101,110,100,44,32,115,104,97,100,111,119,44,32,102,97,108,108,111,102,102,44,32,111,117,116,101,114,65,108,112,104,97,44,32,115,112,97,99,101,44,32,103,114,111,117,110,100,41,0 } };
tn_str * t_17 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_14), t_15, ((tn_str *)&s_16) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_above(v0, 1, t_17);
} else {
if ((v9 == 0)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_OverlayTint t_18 = f__any_colour(v0, v7);
v10 = t_18;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118251, t_19, v2->len);
int32_t t_20;
uint8_t t_21 = f__is_player(v10);
uint8_t t_22 = t_21;
switch (t_22) {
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
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118251, t_19, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_19].f11 = t_20;
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118252, t_23, v2->len);
S_overlay_look_OverlayTint t_24 = f__or_white(v10);
((S_overlay_look_OverlayStyle *)v2->p)[t_23].f0 = t_24;
} else {
if ((v9 == 1)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__colours_overlay_look(v0, v7, v2);
} else {
if ((v9 == 2)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__stops_overlay_look(v0, v7, v3);
} else {
if ((v9 == 3)) {
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118258, t_25, v2->len);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_OverlayTint t_26 = f__colour_overlay_look(v0, v7);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118258, t_25, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_25].f7 = t_26;
int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118259, t_27, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_27].f12 = 1;
} else {
if ((v9 == 4)) {
int64_t t_28 = (int64_t)0;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118261, t_28, v2->len);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_OverlayTint t_29 = f__colour_overlay_look(v0, v7);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118261, t_28, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_28].f8 = t_29;
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118262, t_30, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_30].f13 = 1;
} else {
if ((v9 == 5)) {
uint8_t t_31 = v8;
if (t_31) {
uint8_t t_32 = f_flag_game_rows(v4, v7, 0);
t_31 = (!t_32);
}
if (t_31) {
int64_t t_33 = (int64_t)0;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118264, t_33, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_33].f14 = 0;
} else {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_OverlayTint t_34 = f__any_colour(v0, v7);
v11 = t_34;
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118266, t_35, v2->len);
int32_t t_36;
uint8_t t_37 = f__is_player(v11);
uint8_t t_38 = t_37;
switch (t_38) {
case INT64_C(1):
{
t_36 = 1;
break;
}
default: {
t_36 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118266, t_35, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_35].f15 = t_36;
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118267, t_39, v2->len);
S_overlay_look_OverlayTint t_40 = f__or_white(v11);
((S_overlay_look_OverlayStyle *)v2->p)[t_39].f9 = t_40;
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118268, t_41, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_41].f14 = 1;
}
} else {
if ((v9 == 10)) {
if (v8) {
int64_t t_42 = (int64_t)0;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118272, t_42, v2->len);
float t_43;
uint8_t t_44 = f_flag_game_rows(v4, v7, 0);
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
t_43 = (0.5f);
break;
}
default: {
t_43 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118272, t_42, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_42].f20 = t_43;
int64_t t_46 = (int64_t)0;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118273, t_46, v2->len);
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118273, t_47, v2->len);
float t_48 = ((S_overlay_look_OverlayStyle *)v2->p)[t_47].f20;
((S_overlay_look_OverlayStyle *)v2->p)[t_46].f21 = (t_48 * (0.6f));
} else {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_Pair t_49 = f__pair_overlay_look(v0, v7);
v12 = t_49;
int64_t t_50 = (int64_t)0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118276, t_50, v2->len);
float t_51 = v12.f0;
((S_overlay_look_OverlayStyle *)v2->p)[t_50].f20 = t_51;
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118277, t_52, v2->len);
float t_53 = v12.f1;
((S_overlay_look_OverlayStyle *)v2->p)[t_52].f21 = t_53;
}
} else {
if ((v9 == 20)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_Pair t_54 = f__pair_overlay_look(v0, v7);
v13 = t_54;
int64_t t_55 = (int64_t)0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118281, t_55, v2->len);
float t_56 = v13.f0;
((S_overlay_look_OverlayStyle *)v2->p)[t_55].f30 = t_56;
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118282, t_57, v2->len);
float t_58 = v13.f1;
((S_overlay_look_OverlayStyle *)v2->p)[t_57].f31 = t_58;
} else {
if ((v9 == 22)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_overlay_look_Pair t_59 = f__pair_overlay_look(v0, v7);
v14 = t_59;
int64_t t_60 = (int64_t)0;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118285, t_60, v2->len);
float t_61 = v14.f0;
((S_overlay_look_OverlayStyle *)v2->p)[t_60].f33 = t_61;
int64_t t_62 = (int64_t)0;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118286, t_62, v2->len);
float t_63 = v14.f1;
((S_overlay_look_OverlayStyle *)v2->p)[t_62].f34 = t_63;
} else {
uint8_t t_64 = (v9 >= 24);
if (t_64) {
t_64 = (v9 <= 27);
}
uint8_t t_65 = t_64;
if (!t_65) {
t_65 = (v9 == 29);
}
uint8_t t_66 = t_65;
if (!t_66) {
t_66 = (v9 == 30);
}
uint8_t t_67 = t_66;
if (!t_67) {
t_67 = (v9 == 35);
}
if (t_67) {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
int32_t t_68 = f__truth_overlay_look(v0, v7);
v15 = t_68;
if ((v9 == 24)) {
int64_t t_69 = (int64_t)0;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118289, t_69, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_69].f37 = v15;
}
if ((v9 == 25)) {
int64_t t_70 = (int64_t)0;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118290, t_70, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_70].f38 = v15;
}
if ((v9 == 26)) {
int64_t t_71 = (int64_t)0;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118291, t_71, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_71].f39 = v15;
}
if ((v9 == 27)) {
int64_t t_72 = (int64_t)0;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118292, t_72, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_72].f40 = v15;
}
if ((v9 == 29)) {
int64_t t_73 = (int64_t)0;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118293, t_73, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_73].f41 = v15;
}
if ((v9 == 30)) {
int64_t t_74 = (int64_t)0;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118294, t_74, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_74].f42 = v15;
}
if ((v9 == 35)) {
int64_t t_75 = (int64_t)0;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118295, t_75, v2->len);
int32_t t_76; if (__builtin_expect(__builtin_sub_overflow(1, v15, &t_76), 0)) tn_panic(217, 16408118295, 0, 0);
((S_overlay_look_OverlayStyle *)v2->p)[t_75].f39 = t_76;
}
} else {
if ((v9 == 28)) {
int32_t t_77;
int32_t t_78 = f_kind_of_game_rows(v4, v7);
uint8_t t_79 = (t_78 == 3);
switch (t_79) {
case INT64_C(1):
{
static const struct { int32_t len; char d[19]; } s_80 = { 18, { 97,108,112,104,97,32,97,100,100,32,97,100,100,105,116,105,118,101,0 } };
int32_t t_81 = f__which_overlay_look(v4, v7, ((tn_str *)&s_80), 0);
t_77 = t_81;
break;
}
default: {
t_77 = (-1);
break;
}
}
v16 = t_77;
if ((v16 < 0)) {
static const struct { int32_t len; char d[22]; } s_82 = { 21, { 101,120,112,101,99,116,101,100,32,97,108,112,104,97,32,111,114,32,97,100,100,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, ((tn_str *)&s_82));
}
int64_t t_83 = (int64_t)0;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118299, t_83, v2->len);
int32_t t_84;
uint8_t t_85 = (v16 > 0);
switch (t_85) {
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
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118299, t_83, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_83].f40 = t_84;
} else {
if ((v9 == 32)) {
int32_t t_86;
int32_t t_87 = f_kind_of_game_rows(v4, v7);
uint8_t t_88 = (t_87 == 3);
switch (t_88) {
case INT64_C(1):
{
static const struct { int32_t len; char d[32]; } s_89 = { 31, { 103,114,111,117,110,100,32,98,105,108,108,98,111,97,114,100,32,115,99,114,101,101,110,32,109,105,110,105,109,97,112,0 } };
int32_t t_90 = f__which_overlay_look(v4, v7, ((tn_str *)&s_89), 0);
t_86 = t_90;
break;
}
default: {
t_86 = (-1);
break;
}
}
v17 = t_86;
if ((v17 < 0)) {
static const struct { int32_t len; char d[46]; } s_91 = { 45, { 101,120,112,101,99,116,101,100,32,103,114,111,117,110,100,44,32,98,105,108,108,98,111,97,114,100,44,32,115,99,114,101,101,110,32,111,114,32,109,105,110,105,109,97,112,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, ((tn_str *)&s_91));
}
int64_t t_92 = (int64_t)0;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118303, t_92, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_92].f43 = v17;
} else {
if ((v9 == 33)) {
int32_t t_93;
int32_t t_94 = f_kind_of_game_rows(v4, v7);
uint8_t t_95 = (t_94 == 3);
switch (t_95) {
case INT64_C(1):
{
static const struct { int32_t len; char d[17]; } s_96 = { 16, { 102,111,108,108,111,119,32,102,108,97,116,32,122,101,114,111,0 } };
int32_t t_97 = f__which_overlay_look(v4, v7, ((tn_str *)&s_96), 0);
t_93 = t_97;
break;
}
default: {
t_93 = (-1);
break;
}
}
v18 = t_93;
if ((v18 < 0)) {
static const struct { int32_t len; char d[81]; } s_98 = { 80, { 101,120,112,101,99,116,101,100,32,102,111,108,108,111,119,32,40,100,114,97,112,101,32,111,118,101,114,32,116,104,101,32,116,101,114,114,97,105,110,41,44,32,102,108,97,116,32,40,104,101,105,103,104,116,32,117,110,100,101,114,32,116,104,101,32,97,110,99,104,111,114,41,32,111,114,32,122,101,114,111,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f__wrong_overlay_look(v0, ((tn_str *)&s_98));
}
int64_t t_99 = (int64_t)0;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118307, t_99, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_99].f44 = v18;
} else {
uint8_t t_100 = (v9 == 12);
if (t_100) {
t_100 = v8;
}
if (t_100) {
int64_t t_101 = (int64_t)0;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118309, t_101, v2->len);
float t_102;
uint8_t t_103 = f_flag_game_rows(v4, v7, 0);
uint8_t t_104 = t_103;
switch (t_104) {
case INT64_C(1):
{
t_102 = (1.0f);
break;
}
default: {
t_102 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118309, t_101, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_101].f23 = t_102;
} else {
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
float t_105 = f__f32_overlay_look(v0, v7);
f__style_number(v9, t_105, v2);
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
f__leave_overlay_look(v0);
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_106), 0)) tn_panic(217, 16408118312, 0, 0);
int32_t t_107 = f__next_overlay_look(v4, t_106);
v5 = t_107;
}
tn_release(m_8); tn_del_round(dr_9); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_9);
}
static void f__style_number(int32_t v0, float v1, tn_arr * v2) {
if ((v0 == 6)) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118317, t_1, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_1].f16 = v1;
}
if ((v0 == 7)) {
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118318, t_2, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_2].f17 = v1;
}
if ((v0 == 8)) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118319, t_3, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_3].f18 = v1;
}
uint8_t t_4 = (v0 == 9);
if (!t_4) {
t_4 = (v0 == 34);
}
if (t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118320, t_5, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_5].f19 = v1;
}
if ((v0 == 11)) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118321, t_6, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_6].f22 = v1;
}
if ((v0 == 12)) {
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118322, t_7, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_7].f23 = v1;
}
if ((v0 == 13)) {
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118323, t_8, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_8].f24 = v1;
}
if ((v0 == 14)) {
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118324, t_9, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_9].f25 = v1;
}
uint8_t t_10 = (v0 == 15);
if (!t_10) {
t_10 = (v0 == 17);
}
if (t_10) {
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118325, t_11, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_11].f26 = v1;
}
uint8_t t_12 = (v0 == 16);
if (!t_12) {
t_12 = (v0 == 17);
}
if (t_12) {
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118326, t_13, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_13].f27 = v1;
}
if ((v0 == 18)) {
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118327, t_14, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_14].f28 = v1;
}
if ((v0 == 19)) {
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118328, t_15, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_15].f29 = v1;
}
if ((v0 == 21)) {
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118329, t_16, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_16].f32 = v1;
}
if ((v0 == 23)) {
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118330, t_17, v2->len);
int32_t t_18 = f__whole_overlay_look(v1);
int32_t t_19 = 3 > t_18 ? 3 : t_18;
int32_t t_20 = 128 < t_19 ? 128 : t_19;
((S_overlay_look_OverlayStyle *)v2->p)[t_17].f36 = t_20;
}
if ((v0 == 31)) {
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118331, t_21, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_21].f35 = v1;
}
}
static inline int32_t f_event_kind_overlay_look(tn_str * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[212]; } s_2 = { 211, { 104,105,116,32,100,105,101,100,32,98,111,117,110,116,121,32,115,112,97,119,110,101,100,32,97,116,116,97,99,107,32,97,116,116,97,99,107,95,114,101,108,101,97,115,101,32,103,97,116,104,101,114,101,100,32,100,101,108,105,118,101,114,101,100,32,112,114,111,100,117,99,101,100,32,97,98,105,108,105,116,121,32,99,97,115,116,32,105,109,112,97,99,116,32,109,105,115,115,32,98,117,105,108,116,32,112,108,97,99,101,100,32,116,114,97,105,110,101,100,32,114,101,115,101,97,114,99,104,101,100,32,108,101,118,101,108,117,112,32,99,97,112,116,117,114,101,100,32,115,111,108,100,32,117,112,103,114,97,100,101,100,32,97,108,101,114,116,32,115,116,97,116,117,115,32,97,114,101,97,32,99,108,97,105,109,101,100,32,119,97,118,101,32,109,101,115,115,97,103,101,32,112,105,110,103,32,111,114,100,101,114,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 32,0 } };
tn_arr * t_4 = tn_split(((tn_str *)&s_2), ((tn_str *)&s_3), 16408118346);
int32_t t_5 = (int32_t)tn_index_str(t_4, (int64_t)v0);
v1 = t_5;
int32_t t_6;
uint8_t t_7 = (v1 < 0);
switch (t_7) {
case INT64_C(1):
{
t_6 = 0;
break;
}
default: {
S_0globals * t_8 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_9 = t_8->f226;
int64_t t_10 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16408118347, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
t_6 = t_11;
break;
}
}
int32_t t_12 = t_6;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
static tn_str * f_event_name_overlay_look(int32_t v0) {
int32_t v1;
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f226;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v1 = 0; v1 < t_4; v1++) { tn_release(m_5); tn_del_round(dr_6);
S_0globals * t_7 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_8 = t_7->f226;
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16408118351, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
if ((t_10 == v0)) {
static const struct { int32_t len; char d[212]; } s_11 = { 211, { 104,105,116,32,100,105,101,100,32,98,111,117,110,116,121,32,115,112,97,119,110,101,100,32,97,116,116,97,99,107,32,97,116,116,97,99,107,95,114,101,108,101,97,115,101,32,103,97,116,104,101,114,101,100,32,100,101,108,105,118,101,114,101,100,32,112,114,111,100,117,99,101,100,32,97,98,105,108,105,116,121,32,99,97,115,116,32,105,109,112,97,99,116,32,109,105,115,115,32,98,117,105,108,116,32,112,108,97,99,101,100,32,116,114,97,105,110,101,100,32,114,101,115,101,97,114,99,104,101,100,32,108,101,118,101,108,117,112,32,99,97,112,116,117,114,101,100,32,115,111,108,100,32,117,112,103,114,97,100,101,100,32,97,108,101,114,116,32,115,116,97,116,117,115,32,97,114,101,97,32,99,108,97,105,109,101,100,32,119,97,118,101,32,109,101,115,115,97,103,101,32,112,105,110,103,32,111,114,100,101,114,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 32,0 } };
tn_arr * t_13 = tn_split(((tn_str *)&s_11), ((tn_str *)&s_12), 16408118351);
int64_t t_14 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16408118351, t_14, t_13->len);
tn_str * t_15 = ((tn_str * *)t_13->p)[t_14];
tn_str * t_16 = t_15;
tn_del_out(dr_6);
return t_16;
}
}
tn_release(m_5); tn_del_round(dr_6);
}
 tn_del_out(dr_6);
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
return ((tn_str *)&s_17);
}
static inline int32_t f__event_of(S_overlay_look_Reader * v0, S_game_rows_At v1) {
int32_t v2;
S_game_rows_Doc * t_1 = v0->f0;
static const struct { int32_t len; char d[212]; } s_2 = { 211, { 104,105,116,32,100,105,101,100,32,98,111,117,110,116,121,32,115,112,97,119,110,101,100,32,97,116,116,97,99,107,32,97,116,116,97,99,107,95,114,101,108,101,97,115,101,32,103,97,116,104,101,114,101,100,32,100,101,108,105,118,101,114,101,100,32,112,114,111,100,117,99,101,100,32,97,98,105,108,105,116,121,32,99,97,115,116,32,105,109,112,97,99,116,32,109,105,115,115,32,98,117,105,108,116,32,112,108,97,99,101,100,32,116,114,97,105,110,101,100,32,114,101,115,101,97,114,99,104,101,100,32,108,101,118,101,108,117,112,32,99,97,112,116,117,114,101,100,32,115,111,108,100,32,117,112,103,114,97,100,101,100,32,97,108,101,114,116,32,115,116,97,116,117,115,32,97,114,101,97,32,99,108,97,105,109,101,100,32,119,97,118,101,32,109,101,115,115,97,103,101,32,112,105,110,103,32,111,114,100,101,114,0 } };
int32_t t_3 = f__which_overlay_look(t_1, v1, ((tn_str *)&s_2), 0);
v2 = t_3;
int32_t t_4;
uint8_t t_5 = (v2 < 0);
switch (t_5) {
case INT64_C(1):
{
t_4 = 0;
break;
}
default: {
S_0globals * t_6 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_7 = t_6->f226;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16408118357, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
t_4 = t_9;
break;
}
}
return t_4;
}
static void f__event_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1, tn_arr * v2, S_overlay_look_Kinds * v3) {
S_game_rows_Doc * v4;
int32_t v5;
int32_t v6;
tn_str * v7;
S_game_rows_At v8;
S_overlay_look_Texts v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_game_rows_At v14;
int32_t v15;
void * v16;
int32_t v17;
S_overlay_look_Reader * v18;
S_game_rows_At v19;
S_overlay_look_Filter * v20;
void * v21;
S_overlay_look_Texts v22;
int32_t v23;
tn_str * v24;
int32_t v25;
S_overlay_look_Reader * v26;
S_overlay_look_Filter * v27;
tn_str * v28;
void * v29;
int64_t v30;
S_game_rows_Doc * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = f_kind_of_game_rows(v4, v1);
v5 = t_2;
if ((v5 == 3)) {
int32_t t_3 = f__event_of(v0, v1);
v6 = t_3;
if ((v6 == 0)) {
static const struct { int32_t len; char d[16]; } s_4 = { 15, { 117,110,107,110,111,119,110,32,101,118,101,110,116,32,39,0 } };
tn_str * t_5 = f__said_overlay_look(v0, v1);
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_5, ((tn_str *)&s_6) }, 3);
f__wrong_overlay_look(v0, t_7);
}
tn_arr * t_8 = v3->f0;
tn_del_alive(t_8, 0, 16408118371);
if (__builtin_expect(t_8->len == t_8->cap, 0)) tn_grow(t_8, 4);
((int32_t *)t_8->p)[t_8->len++] = v6;
return;
}
if ((v5 != 5)) {
static const struct { int32_t len; char d[38]; } s_9 = { 37, { 101,120,112,101,99,116,101,100,32,97,110,32,101,118,101,110,116,32,110,97,109,101,32,111,114,32,123,34,111,110,34,58,32,46,46,46,125,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_9));
return;
}
static const struct { int32_t len; char d[72]; } s_10 = { 71, { 111,110,32,108,105,102,101,116,105,109,101,32,114,105,115,101,32,103,114,111,119,32,115,112,114,101,97,100,32,98,121,32,111,119,110,101,114,32,116,121,112,101,115,32,109,97,120,32,99,114,105,116,105,99,97,108,32,98,111,117,110,116,121,82,101,115,111,117,114,99,101,0 } };
v7 = ((tn_str *)&s_10);
f__only_overlay_look(v0, v1, v7);
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 111,110,0 } };
S_game_rows_At t_12 = f_value_of_game_rows(v4, v1, ((tn_str *)&s_11));
v8 = t_12;
int32_t t_13 = v8.f0;
if ((t_13 < 0)) {
static const struct { int32_t len; char d[26]; } s_14 = { 25, { 110,101,101,100,115,32,34,111,110,34,58,32,101,118,101,110,116,32,110,97,109,101,40,115,41,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_14));
return;
}
int32_t t_15 = v8.f0;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 16408118385, 0, 0);
f__enter_overlay_look(v0, t_16);
S_overlay_look_Texts t_17 = f__texts_overlay_look(v0, v8);
v9 = t_17;
int32_t t_18 = v9.f1;
int32_t t_19 = t_18;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
{
for (v10 = 0; v10 < t_19; v10++) { tn_release(m_20); tn_del_round(dr_21); tn_side_round(&sv0);
int32_t t_22 = v9.f0;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v10, &t_23), 0)) tn_panic(217, 16408118388, 0, 0);
int32_t t_24 = f__event_of(v0, ((S_game_rows_At){ .f0 = t_23 }));
v11 = t_24;
if ((v11 == 0)) {
static const struct { int32_t len; char d[16]; } s_25 = { 15, { 117,110,107,110,111,119,110,32,101,118,101,110,116,32,39,0 } };
int32_t t_26 = v9.f0;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, v10, &t_27), 0)) tn_panic(217, 16408118390, 0, 0);
tn_str * t_28 = f_text_of_game_rows(v4, t_27);
static const struct { int32_t len; char d[228]; } s_29 = { 227, { 39,32,40,104,105,116,44,32,100,105,101,100,44,32,98,111,117,110,116,121,44,32,115,112,97,119,110,101,100,44,32,97,116,116,97,99,107,44,32,103,97,116,104,101,114,101,100,44,32,100,101,108,105,118,101,114,101,100,44,32,112,114,111,100,117,99,101,100,44,32,97,98,105,108,105,116,121,44,32,99,97,115,116,44,32,105,109,112,97,99,116,44,32,109,105,115,115,44,32,98,117,105,108,116,44,32,112,108,97,99,101,100,44,32,116,114,97,105,110,101,100,44,32,114,101,115,101,97,114,99,104,101,100,44,32,108,101,118,101,108,117,112,44,32,99,97,112,116,117,114,101,100,44,32,115,111,108,100,44,32,117,112,103,114,97,100,101,100,44,32,97,108,101,114,116,44,32,115,116,97,116,117,115,44,32,97,114,101,97,44,32,99,108,97,105,109,101,100,44,32,119,97,118,101,44,32,109,101,115,115,97,103,101,44,32,112,105,110,103,44,32,111,114,100,101,114,41,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), t_28, ((tn_str *)&s_29) }, 3);
tn_ks = &sv0; tn_ksd = 1;
f__wrong_overlay_look(v0, t_30);
}
tn_arr * t_31 = v3->f0;
tn_del_alive(t_31, 0, 16408118392);
if (__builtin_expect(t_31->len == t_31->cap, 0)) tn_grow_in(t_31, 4, &sv0);
((int32_t *)t_31->p)[t_31->len++] = v11;
}
tn_release(m_20); tn_del_round(dr_21); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
f__leave_overlay_look(v0);
int32_t t_32 = v1.f0;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 16408118395, 0, 0);
v12 = t_33;
int32_t t_34 = f_size_of_game_rows(v4, v1);
int32_t t_35 = t_34;
{
for (v13 = 0; v13 < t_35; v13++) {
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_36), 0)) tn_panic(217, 16408118397, 0, 0);
v14 = ((S_game_rows_At){ .f0 = t_36 });
f__enter_overlay_look(v0, v12);
int32_t t_37 = f__which_overlay_look(v4, ((S_game_rows_At){ .f0 = v12 }), v7, 0);
v15 = t_37;
if ((v15 == 1)) {
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118400, t_38, v2->len);
float t_39 = f__f32_overlay_look(v0, v14);
float t_40 = tn_max_f32((0.05f), t_39);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118400, t_38, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_38].f0 = t_40;
}
if ((v15 == 2)) {
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118401, t_41, v2->len);
float t_42 = f__f32_overlay_look(v0, v14);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118401, t_41, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_41].f1 = t_42;
}
if ((v15 == 3)) {
int64_t t_43 = (int64_t)0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118402, t_43, v2->len);
float t_44 = f__f32_overlay_look(v0, v14);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118402, t_43, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_43].f2 = t_44;
}
if ((v15 == 4)) {
int64_t t_45 = (int64_t)0;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118403, t_45, v2->len);
float t_46 = f__f32_overlay_look(v0, v14);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118403, t_45, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_45].f3 = t_46;
}
if ((v15 == 5)) {
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118404, t_47, v2->len);
int32_t t_48 = f__relations_overlay_look(v0, v14);
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118404, t_47, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_47].f4 = t_48;
}
if ((v15 == 6)) {
int64_t t_49 = (int64_t)0;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118405, t_49, v2->len);
int32_t t_50 = f__relations_overlay_look(v0, v14);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118405, t_49, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_49].f5 = t_50;
}
if ((v15 == 7)) {
v19 = v14;
S_overlay_look_Filter * t_51 = v3->f1;
v20 = t_51;
void * t_52 = v0->f4;
v21 = t_52;
S_overlay_look_Texts t_53 = f__texts_overlay_look(v0, v19);
v22 = t_53;
int32_t t_54 = v22.f1;
int32_t t_55 = t_54;
{
for (v23 = 0; v23 < t_55; v23++) {
S_game_rows_Doc * t_56 = v0->f0;
int32_t t_57 = v22.f0;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_57, v23, &t_58), 0)) tn_panic(217, 16408117608, 0, 0);
tn_str * t_59 = f_text_of_game_rows(t_56, t_58);
v24 = t_59;
static const struct { int32_t len; char d[5]; } s_60 = { 4, { 116,97,103,58,0 } };
uint8_t t_61 = tn_starts(v24, ((tn_str *)&s_60));
if (t_61) {
v27 = v20;
int32_t t_62 = v24->len;
tn_str * t_63 = tn_slice(v24, 4, (int64_t)t_62, 16408117610);
v28 = t_63;
void * t_64 = v0->f4;
v29 = t_64;
int64_t t_65 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v29)(v29, 0, v28);
v30 = t_65;
if ((v30 == INT64_C(0))) {
static const struct { int32_t len; char d[14]; } s_66 = { 13, { 117,110,107,110,111,119,110,32,116,97,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_67 = { 1, { 39,0 } };
tn_str * t_68 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_66), v28, ((tn_str *)&s_67) }, 3);
f__wrong_overlay_look(v0, t_68);
}
int64_t t_69 = v27->f2;
v27->f2 = (t_69 | v30);
continue;
}
int64_t t_70 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v21)(v21, 1, v24);
if (__builtin_expect((int32_t)t_70 != t_70, 0)) tn_panic(17, 16408117613, t_70, 4);
v25 = ((int32_t)t_70);
if ((v25 < 0)) {
static const struct { int32_t len; char d[15]; } s_71 = { 14, { 117,110,107,110,111,119,110,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_72 = { 1, { 39,0 } };
tn_str * t_73 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_71), v24, ((tn_str *)&s_72) }, 3);
f__wrong_overlay_look(v0, t_73);
}
tn_arr * t_74 = v20->f0;
tn_del_alive(t_74, 0, 16408117615);
if (__builtin_expect(t_74->len == t_74->cap, 0)) tn_grow(t_74, 4);
((int32_t *)t_74->p)[t_74->len++] = v25;
}

}

}
if ((v15 == 8)) {
int64_t t_75 = (int64_t)0;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118407, t_75, v2->len);
float t_76 = f__f32_overlay_look(v0, v14);
int32_t t_77 = f__whole_overlay_look(t_76);
int32_t t_78 = 1 > t_77 ? 1 : t_77;
int32_t t_79 = 512 < t_78 ? 512 : t_78;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118407, t_75, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_75].f6 = t_79;
}
if ((v15 == 9)) {
int32_t t_80 = f_kind_of_game_rows(v4, v14);
if ((t_80 != 1)) {
static const struct { int32_t len; char d[17]; } s_81 = { 16, { 101,120,112,101,99,116,101,100,32,98,111,111,108,101,97,110,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_81));
}
int64_t t_82 = (int64_t)0;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118410, t_82, v2->len);
int32_t t_83;
uint8_t t_84 = f_flag_game_rows(v4, v14, 0);
uint8_t t_85 = t_84;
switch (t_85) {
case INT64_C(1):
{
t_83 = 1;
break;
}
default: {
t_83 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118410, t_82, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_82].f7 = t_83;
}
if ((v15 == 10)) {
int32_t t_86 = f_kind_of_game_rows(v4, v14);
if ((t_86 != 3)) {
static const struct { int32_t len; char d[21]; } s_87 = { 20, { 101,120,112,101,99,116,101,100,32,114,101,115,111,117,114,99,101,32,73,68,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_87));
}
void * t_88 = v0->f4;
v16 = t_88;
int64_t t_89 = (int64_t)0;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118415, t_89, v2->len);
tn_str * t_90 = f__said_overlay_look(v0, v14);
int64_t t_91 = ((int64_t (*)(void *, int32_t, tn_str *))*(void **)v16)(v16, 3, t_90);
if (__builtin_expect((int32_t)t_91 != t_91, 0)) tn_panic(17, 16408118415, t_91, 4);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118415, t_89, v2->len);
((S_overlay_look_OverlayEvent *)v2->p)[t_89].f8 = ((int32_t)t_91);
int64_t t_92 = (int64_t)0;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118416, t_92, v2->len);
int32_t t_93 = ((S_overlay_look_OverlayEvent *)v2->p)[t_92].f8;
if ((t_93 < 0)) {
static const struct { int32_t len; char d[19]; } s_94 = { 18, { 117,110,107,110,111,119,110,32,114,101,115,111,117,114,99,101,32,39,0 } };
tn_str * t_95 = f__said_overlay_look(v0, v14);
static const struct { int32_t len; char d[2]; } s_96 = { 1, { 39,0 } };
tn_str * t_97 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_94), t_95, ((tn_str *)&s_96) }, 3);
f__wrong_overlay_look(v0, t_97);
}
}
f__leave_overlay_look(v0);
int32_t t_98; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_98), 0)) tn_panic(217, 16408118419, 0, 0);
int32_t t_99 = f__next_overlay_look(v4, t_98);
v12 = t_99;
}

}

int64_t t_100 = (int64_t)0;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118421, t_100, v2->len);
int32_t t_101 = ((S_overlay_look_OverlayEvent *)v2->p)[t_100].f7;
uint8_t t_102 = (t_101 >= 0);
if (t_102) {
tn_arr * t_103 = v3->f0;
int32_t t_104 = t_103->len;
uint8_t t_105 = (t_104 != 1);
if (!t_105) {
tn_arr * t_106 = v3->f0;
int64_t t_107 = (int64_t)0;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)t_106->len, 0)) tn_panic(1, 16408118421, t_107, t_106->len);
int32_t t_108 = ((int32_t *)t_106->p)[t_107];
t_105 = (t_108 != 4);
}
t_102 = t_105;
}
if (t_102) {
static const struct { int32_t len; char d[32]; } s_109 = { 31, { 99,114,105,116,105,99,97,108,32,114,101,113,117,105,114,101,115,32,101,118,101,110,116,32,111,110,58,32,104,105,116,0 } };
f__wrong_overlay_look(v0, ((tn_str *)&s_109));
}
int64_t t_110 = (int64_t)0;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118422, t_110, v2->len);
int32_t t_111 = ((S_overlay_look_OverlayEvent *)v2->p)[t_110].f8;
if ((t_111 >= 0)) {
tn_arr * t_112 = v3->f0;
tn_arr * t_113 = t_112;
int32_t t_114 = t_113->len;
tn_side sv1; tn_side_enter_f(&sv1);
char *m_115 = tn_mark();
int64_t dr_116 = tn_del_in();
for (int64_t it_113 = 0; it_113 < t_114; it_113++) { tn_release(m_115); tn_del_round(dr_116); tn_side_round(&sv1);
v17 = ((int32_t *)t_113->p)[it_113];
uint8_t t_117 = (v17 != 2);
if (t_117) {
t_117 = (v17 != 110);
}
if (t_117) {
static const struct { int32_t len; char d[46]; } s_118 = { 45, { 98,111,117,110,116,121,82,101,115,111,117,114,99,101,32,114,101,113,117,105,114,101,115,32,100,105,101,100,32,111,114,32,98,111,117,110,116,121,32,101,118,101,110,116,115,0 } };
tn_ks = &sv1; tn_ksd = 1;
f__wrong_overlay_look(v0, ((tn_str *)&s_118));
}
}
tn_release(m_115); tn_del_round(dr_116); tn_side_round(&sv1);
tn_side_exit(&sv1); tn_del_out(dr_116);
}
}
static inline int32_t f__order_overlay_look(S_overlay_look_Reader * v0, S_game_rows_At v1) {
tn_str * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = v0->f0;
int32_t t_2 = f_kind_of_game_rows(t_1, v1);
if ((t_2 != 2)) {
return 0;
}
S_game_rows_Doc * t_3 = v0->f0;
int32_t t_4 = v1.f0;
tn_str * t_5 = f_text_of_game_rows(t_3, t_4);
v2 = t_5;
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 101,0 } };
uint8_t t_7 = tn_find(v2, ((tn_str *)&s_6)) >= 0;
uint8_t t_8 = t_7;
if (!t_8) {
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 69,0 } };
uint8_t t_10 = tn_find(v2, ((tn_str *)&s_9)) >= 0;
t_8 = t_10;
}
if (t_8) {
static const struct { int32_t len; char d[16]; } s_11 = { 15, { 111,114,100,101,114,58,32,110,117,109,98,101,114,32,39,0 } };
static const struct { int32_t len; char d[66]; } s_12 = { 65, { 39,32,105,115,32,110,111,116,32,97,32,112,108,97,105,110,32,100,101,99,105,109,97,108,32,40,101,120,112,111,110,101,110,116,115,32,97,114,101,32,110,111,116,32,97,108,108,111,119,101,100,32,105,110,32,103,97,109,101,32,100,97,116,97,41,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v2, ((tn_str *)&s_12) }, 3);
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, t_13);
}
S_game_rows_Doc * t_14 = v0->f0;
double t_15 = f_number_game_rows(t_14, v1);
double t_16 = tn_max_f64(t_15, (-2000000000.0));
double t_17 = tn_min_f64(t_16, (2000000000.0));
int32_t t_18 = tn_f2i32(t_17);
return t_18;
}
static inline S_game_rows_At f__part_overlay_look(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
S_game_rows_At t_1 = f_value_of_game_rows(v0, v1, v2);
return t_1;
}
static tn_enum * f_read_overlay_look(S_game_rows_Doc * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, void * v6) {
S_game_rows_At v7;
tn_str * v8;
S_overlay_look_Reader * v9;
S_game_rows_At v10;
S_overlay_look_Kinds * v11;
S_game_rows_At v12;
S_game_rows_At v13;
S_overlay_look_Filter * v14;
tn_arr * v15;
S_game_rows_At v16;
S_overlay_look_Stop v17;
S_game_rows_At v18;
v7 = ((S_game_rows_At){ .f0 = v1 });
int32_t t_1 = f_kind_of_game_rows(v0, v7);
if ((t_1 != 5)) {
static const struct { int32_t len; char d[38]; } s_2 = { 37, { 111,118,101,114,108,97,121,58,32,101,120,112,101,99,116,101,100,32,97,110,32,111,98,106,101,99,116,32,119,105,116,104,32,34,105,100,34,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_3)->f0 = ((tn_str *)&s_2);
#else
((V_ea9277c9_24 *)t_3)->f0 = ((tn_str *)&s_2);
#endif
return t_3;
}
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 105,100,0 } };
S_game_rows_At t_5 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_4));
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
tn_str * t_7 = f_word_game_rows(v0, t_5, ((tn_str *)&s_6));
v8 = t_7;
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
if (((uint8_t)tn_streq(v8, ((tn_str *)&s_8)))) {
static const struct { int32_t len; char d[22]; } s_9 = { 21, { 111,118,101,114,108,97,121,58,32,109,105,115,115,105,110,103,32,34,105,100,34,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_10->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_10)->f0 = ((tn_str *)&s_9);
#else
((V_ea9277c9_24 *)t_10)->f0 = ((tn_str *)&s_9);
#endif
return t_10;
}
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 111,118,101,114,108,97,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v8, ((tn_str *)&s_12) }, 3);
S_overlay_look_Reader * t_14 = f__reader_overlay_look(v0, t_13, v5, v6);
v9 = t_14;
((void (*)(void *, int32_t, tn_str *))*(void **)v6)(v6, 0, v8);
static const struct { int32_t len; char d[80]; } s_15 = { 79, { 105,100,32,101,110,97,98,108,101,100,32,111,114,100,101,114,32,119,104,101,110,32,97,110,99,104,111,114,32,115,104,97,112,101,32,115,116,121,108,101,32,101,118,101,110,116,32,114,101,112,108,97,99,101,32,110,97,109,101,32,100,101,115,99,114,105,112,116,105,111,110,32,98,117,105,108,116,105,110,0 } };
f__only_overlay_look(v9, v7, ((tn_str *)&s_15));
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118450, t_16, v2->len);
int32_t t_17;
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 101,110,97,98,108,101,100,0 } };
S_game_rows_At t_19 = f__part_overlay_look(v0, v7, ((tn_str *)&s_18));
uint8_t t_20 = f_flag_game_rows(v0, t_19, 1);
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
t_17 = 1;
break;
}
default: {
t_17 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118450, t_16, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_16].f0 = t_17;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118451, t_22, v2->len);
int32_t t_23;
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 98,117,105,108,116,105,110,0 } };
S_game_rows_At t_25 = f__part_overlay_look(v0, v7, ((tn_str *)&s_24));
uint8_t t_26 = f_flag_game_rows(v0, t_25, 0);
uint8_t t_27 = t_26;
switch (t_27) {
case INT64_C(1):
{
t_23 = 1;
break;
}
default: {
t_23 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118451, t_22, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_22].f1 = t_23;
int64_t t_28 = (int64_t)0;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118452, t_28, v2->len);
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 111,114,100,101,114,0 } };
S_game_rows_At t_30 = f__part_overlay_look(v0, v7, ((tn_str *)&s_29));
int32_t t_31 = f__order_overlay_look(v9, t_30);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118452, t_28, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_28].f2 = t_31;
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 115,104,97,112,101,0 } };
S_game_rows_At t_33 = f__part_overlay_look(v0, v7, ((tn_str *)&s_32));
v10 = t_33;
int32_t t_34 = v10.f0;
if ((t_34 < 0)) {
static const struct { int32_t len; char d[16]; } s_35 = { 15, { 109,105,115,115,105,110,103,32,34,115,104,97,112,101,34,0 } };
f__wrong_overlay_look(v9, ((tn_str *)&s_35));
} else {
int32_t t_36 = v10.f0;
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(t_36, 1, &t_37), 0)) tn_panic(217, 16408118455, 0, 0);
f__enter_overlay_look(v9, t_37);
f__shape_overlay_look(v9, v10, v2, v3);
f__leave_overlay_look(v9);
}
tn_arr * t_38 = tn_del_arr_new(0, 0, 4, 5177, 16408118459);
S_overlay_look_Filter * t_39 = f__filter_overlay_look();
S_overlay_look_Kinds * t_40 = tn_alloc(sizeof(S_overlay_look_Kinds));
t_40->f0 = t_38;
t_40->f1 = t_39;
v11 = t_40;
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 101,118,101,110,116,0 } };
S_game_rows_At t_42 = f__part_overlay_look(v0, v7, ((tn_str *)&s_41));
v12 = t_42;
int32_t t_43 = v12.f0;
if ((t_43 >= 0)) {
int32_t t_44 = v12.f0;
int32_t t_45; if (__builtin_expect(__builtin_sub_overflow(t_44, 1, &t_45), 0)) tn_panic(217, 16408118462, 0, 0);
f__enter_overlay_look(v9, t_45);
f__event_overlay_look(v9, v12, v4, v11);
f__leave_overlay_look(v9);
int64_t t_46 = (int64_t)0;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118465, t_46, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_46].f31 = 1;
}
static const struct { int32_t len; char d[7]; } s_47 = { 6, { 97,110,99,104,111,114,0 } };
S_game_rows_At t_48 = f__part_overlay_look(v0, v7, ((tn_str *)&s_47));
v13 = t_48;
S_overlay_look_Filter * t_49 = f__filter_overlay_look();
v14 = t_49;
int32_t t_50 = v12.f0;
if ((t_50 >= 0)) {
int32_t t_51 = v13.f0;
uint8_t t_52 = (t_51 >= 0);
if (t_52) {
tn_str * t_53 = f__said_overlay_look(v9, v13);
static const struct { int32_t len; char d[6]; } s_54 = { 5, { 101,118,101,110,116,0 } };
t_52 = ((uint8_t)!tn_streq(t_53, ((tn_str *)&s_54)));
}
if (t_52) {
static const struct { int32_t len; char d[54]; } s_55 = { 53, { 101,118,101,110,116,32,111,118,101,114,108,97,121,115,32,97,114,101,32,112,108,97,99,101,100,32,97,116,32,116,104,101,32,101,118,101,110,116,58,32,111,109,105,116,32,34,97,110,99,104,111,114,34,0 } };
f__wrong_overlay_look(v9, ((tn_str *)&s_55));
}
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118471, t_56, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_56].f3 = 13;
} else {
int32_t t_57 = v13.f0;
if ((t_57 >= 0)) {
int32_t t_58 = v13.f0;
int32_t t_59; if (__builtin_expect(__builtin_sub_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 16408118473, 0, 0);
f__enter_overlay_look(v9, t_59);
S_overlay_look_Filter * t_60 = f__anchor_overlay_look(v9, v13, v2);
v14 = t_60;
f__leave_overlay_look(v9);
} else {
int64_t t_61 = (int64_t)0;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118476, t_61, v2->len);
int32_t t_62 = ((S_overlay_look_OverlayRow *)v2->p)[t_61].f11;
if ((t_62 == 8)) {
int64_t t_63 = (int64_t)0;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118476, t_63, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_63].f3 = 12;
}
}
}
tn_arr * t_64 = tn_arr_new(0, sizeof(S_overlay_look_Stop), 16408118477);
v15 = t_64;
static const struct { int32_t len; char d[6]; } s_65 = { 5, { 115,116,121,108,101,0 } };
S_game_rows_At t_66 = f__part_overlay_look(v0, v7, ((tn_str *)&s_65));
v16 = t_66;
int32_t t_67 = v16.f0;
if ((t_67 >= 0)) {
int32_t t_68 = v16.f0;
int32_t t_69; if (__builtin_expect(__builtin_sub_overflow(t_68, 1, &t_69), 0)) tn_panic(217, 16408118480, 0, 0);
f__enter_overlay_look(v9, t_69);
f__style_overlay_look(v9, v16, v3, v15);
f__leave_overlay_look(v9);
}
f__put_filter(v9, v14);
tn_arr * t_70 = v11->f0;
f__put_all_overlay_look(v9, t_70);
S_overlay_look_Filter * t_71 = v11->f1;
f__put_filter(v9, t_71);
int32_t t_72 = v15->len;
f__put_overlay_look(v9, t_72);
tn_arr * t_73 = v15;
for (int64_t it_73 = 0; it_73 < t_73->len; it_73++) {
v17 = ((S_overlay_look_Stop *)t_73->p)[it_73];
tn_arr * t_74 = v9->f6;
float t_75 = v17.f0;
tn_del_alive(t_74, 0, 16408118489);
if (__builtin_expect(t_74->len == t_74->cap, 0)) tn_grow(t_74, 8);
((double *)t_74->p)[t_74->len++] = ((double)t_75);
tn_arr * t_76 = v9->f6;
float t_77 = v17.f1.f0;
tn_del_alive(t_76, 0, 16408118490);
if (__builtin_expect(t_76->len == t_76->cap, 0)) tn_grow(t_76, 8);
((double *)t_76->p)[t_76->len++] = ((double)t_77);
tn_arr * t_78 = v9->f6;
float t_79 = v17.f1.f1;
tn_del_alive(t_78, 0, 16408118491);
if (__builtin_expect(t_78->len == t_78->cap, 0)) tn_grow(t_78, 8);
((double *)t_78->p)[t_78->len++] = ((double)t_79);
tn_arr * t_80 = v9->f6;
float t_81 = v17.f1.f2;
tn_del_alive(t_80, 0, 16408118492);
if (__builtin_expect(t_80->len == t_80->cap, 0)) tn_grow(t_80, 8);
((double *)t_80->p)[t_80->len++] = ((double)t_81);
tn_arr * t_82 = v9->f6;
float t_83 = v17.f1.f3;
tn_del_alive(t_82, 0, 16408118493);
if (__builtin_expect(t_82->len == t_82->cap, 0)) tn_grow(t_82, 8);
((double *)t_82->p)[t_82->len++] = ((double)t_83);
}


static const struct { int32_t len; char d[5]; } s_84 = { 4, { 119,104,101,110,0 } };
S_game_rows_At t_85 = f__part_overlay_look(v0, v7, ((tn_str *)&s_84));
v18 = t_85;
int32_t t_86 = v18.f0;
if ((t_86 >= 0)) {
int32_t t_87 = v18.f0;
int32_t t_88; if (__builtin_expect(__builtin_sub_overflow(t_87, 1, &t_88), 0)) tn_panic(217, 16408118496, 0, 0);
f__enter_overlay_look(v9, t_88);
}
f__conditions_overlay_look(v9, v18);
int32_t t_89 = v18.f0;
if ((t_89 >= 0)) {
f__leave_overlay_look(v9);
}
f__check_overlay_look(v9, v2, v3);
tn_str * t_90 = v9->f3;
static const struct { int32_t len; char d[1]; } s_91 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_90, ((tn_str *)&s_91)))) {
tn_str * t_92 = v9->f3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_93 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_93 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_93->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_93)->f0 = t_92;
#else
((V_ea9277c9_24 *)t_93)->f0 = t_92;
#endif
return t_93;
}
tn_arr * t_94 = v9->f6;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_95 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_95 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_95->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_95)->f0 = t_94;
#else
((V_9cbc26ad_15 *)t_95)->f0 = t_94;
#endif
return t_95;
}
static void f__check_overlay_look(S_overlay_look_Reader * v0, tn_arr * v1, tn_arr * v2) {
S_overlay_look_OverlayRow v3;
int32_t v4;
int32_t v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
uint8_t v9;
uint8_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118506, t_1, v1->len);
S_overlay_look_OverlayRow t_2 = ((S_overlay_look_OverlayRow *)v1->p)[t_1];
v3 = t_2;
int32_t t_3 = v3.f11;
v4 = t_3;
int32_t t_4 = v3.f3;
v5 = t_4;
uint8_t t_5 = f__of_entities(v5);
v6 = t_5;
uint8_t t_6 = (v5 == 8);
if (!t_6) {
t_6 = (v5 == 9);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v5 == 10);
}
v7 = t_7;
uint8_t t_8 = (v4 == 5);
if (!t_8) {
t_8 = (v4 == 6);
}
v8 = t_8;
uint8_t t_9 = (v4 == 11);
if (t_9) {
t_9 = (!v6);
}
if (t_9) {
static const struct { int32_t len; char d[59]; } s_10 = { 58, { 97,32,98,97,114,32,110,101,101,100,115,32,97,110,32,101,110,116,105,116,121,32,97,110,99,104,111,114,32,40,115,101,108,101,99,116,101,100,44,32,104,111,118,101,114,101,100,44,32,101,110,116,105,116,105,101,115,41,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_10));
}
uint8_t t_11 = (v4 == 9);
if (!t_11) {
t_11 = (v4 == 11);
}
uint8_t t_12 = t_11;
if (t_12) {
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118513, t_13, v2->len);
int32_t t_14 = ((S_overlay_look_OverlayStyle *)v2->p)[t_13].f43;
t_12 = (t_14 != 2);
}
if (t_12) {
static const struct { int32_t len; char d[63]; } s_15 = { 62, { 116,101,120,116,32,97,110,100,32,98,97,114,115,32,97,114,101,32,100,114,97,119,110,32,105,110,32,115,99,114,101,101,110,32,115,112,97,99,101,32,40,115,116,121,108,101,46,115,112,97,99,101,32,34,115,99,114,101,101,110,34,41,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_15));
}
uint8_t t_16 = (v4 == 4);
if (t_16) {
t_16 = (!v6);
}
uint8_t t_17 = t_16;
if (t_17) {
t_17 = (v5 != 4);
}
if (t_17) {
static const struct { int32_t len; char d[48]; } s_18 = { 47, { 97,32,102,111,111,116,112,114,105,110,116,32,110,101,101,100,115,32,116,104,101,32,103,104,111,115,116,32,111,114,32,97,110,32,101,110,116,105,116,121,32,97,110,99,104,111,114,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_18));
}
uint8_t t_19 = (v4 == 7);
if (t_19) {
t_19 = (!v7);
}
if (t_19) {
static const struct { int32_t len; char d[47]; } s_20 = { 46, { 97,32,112,97,116,104,32,110,101,101,100,115,32,116,104,101,32,111,114,100,101,114,115,44,32,114,111,117,116,101,32,111,114,32,114,97,108,108,121,32,97,110,99,104,111,114,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_20));
}
uint8_t t_21 = v7;
if (t_21) {
t_21 = (v4 != 7);
}
uint8_t t_22 = t_21;
if (t_22) {
t_22 = (!v8);
}
if (t_22) {
static const struct { int32_t len; char d[62]; } s_23 = { 61, { 116,104,101,32,111,114,100,101,114,115,32,47,32,114,111,117,116,101,32,47,32,114,97,108,108,121,32,97,110,99,104,111,114,115,32,100,114,97,119,32,97,32,112,97,116,104,44,32,108,105,110,101,32,111,114,32,97,114,114,111,119,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_23));
}
uint8_t t_24 = v8;
if (t_24) {
int32_t t_25 = v3.f27;
t_24 = (t_25 == 0);
}
uint8_t t_26 = t_24;
if (t_26) {
t_26 = (!v7);
}
if (t_26) {
static const struct { int32_t len; char d[66]; } s_27 = { 65, { 97,32,108,105,110,101,32,47,32,97,114,114,111,119,32,110,101,101,100,115,32,34,116,111,34,58,32,116,97,114,103,101,116,44,32,114,97,108,108,121,44,32,99,117,114,115,111,114,44,32,111,114,100,101,114,32,111,114,32,91,120,44,32,122,93,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_27));
}
int32_t t_28 = v3.f12;
uint8_t t_29 = (t_28 == 14);
if (t_29) {
t_29 = (v4 != 8);
}
if (t_29) {
static const struct { int32_t len; char d[51]; } s_30 = { 50, { 116,104,101,32,116,101,114,114,105,116,111,114,121,69,100,103,101,32,112,114,101,100,105,99,97,116,101,32,105,115,32,102,111,114,32,116,104,101,32,99,101,108,108,115,32,115,104,97,112,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_30));
}
if ((v5 == 7)) {
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118519, t_31, v2->len);
((S_overlay_look_OverlayStyle *)v2->p)[t_31].f43 = 2;
}
uint8_t t_32 = (v4 == 1);
if (!t_32) {
t_32 = (v4 == 2);
}
uint8_t t_33 = t_32;
if (!t_33) {
t_33 = (v4 == 3);
}
v9 = t_33;
int64_t t_34 = (int64_t)0;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118521, t_34, v2->len);
int32_t t_35 = ((S_overlay_look_OverlayStyle *)v2->p)[t_34].f43;
uint8_t t_36 = (t_35 == 3);
if (t_36) {
t_36 = (!v9);
}
if (t_36) {
static const struct { int32_t len; char d[43]; } s_37 = { 42, { 116,104,101,32,109,105,110,105,109,97,112,32,115,104,111,119,115,32,99,105,114,99,108,101,115,44,32,114,105,110,103,115,32,97,110,100,32,114,101,99,116,115,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_37));
}
uint8_t t_38 = v8;
if (!t_38) {
t_38 = (v4 == 0);
}
uint8_t t_39 = t_38;
if (!t_39) {
t_39 = (v4 == 8);
}
uint8_t t_40 = t_39;
if (!t_40) {
t_40 = (v4 == 4);
}
uint8_t t_41 = t_40;
if (!t_41) {
t_41 = (v4 == 7);
}
v10 = t_41;
int64_t t_42 = (int64_t)0;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118523, t_42, v2->len);
int32_t t_43 = ((S_overlay_look_OverlayStyle *)v2->p)[t_42].f43;
uint8_t t_44 = (t_43 == 2);
if (t_44) {
t_44 = v10;
}
if (t_44) {
static const struct { int32_t len; char d[80]; } s_45 = { 79, { 103,114,105,100,115,44,32,99,101,108,108,115,44,32,102,111,111,116,112,114,105,110,116,115,44,32,108,105,110,101,115,32,97,110,100,32,112,97,116,104,115,32,97,114,101,32,100,114,97,119,110,32,105,110,32,116,104,101,32,119,111,114,108,100,32,40,115,112,97,99,101,32,103,114,111,117,110,100,41,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_45));
}
uint8_t t_46 = (v4 == 10);
if (t_46) {
uint8_t t_47 = v0->f7;
t_46 = (!t_47);
}
if (t_46) {
static const struct { int32_t len; char d[37]; } s_48 = { 36, { 97,110,32,105,99,111,110,32,110,101,101,100,115,32,34,105,109,97,103,101,34,32,40,116,101,120,116,117,114,101,32,112,97,116,104,41,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_48));
}
int32_t t_49 = v3.f31;
uint8_t t_50 = (t_49 != 0);
if (t_50) {
t_50 = v10;
}
if (t_50) {
static const struct { int32_t len; char d[54]; } s_51 = { 53, { 101,118,101,110,116,32,112,111,112,117,112,115,32,97,114,101,32,116,101,120,116,44,32,105,99,111,110,115,44,32,99,105,114,99,108,101,115,44,32,114,105,110,103,115,32,111,114,32,114,101,99,116,115,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_51));
}
int32_t t_52 = v3.f13;
uint8_t t_53 = (t_52 == 1);
if (!t_53) {
int32_t t_54 = v3.f13;
t_53 = (t_54 == 2);
}
uint8_t t_55 = t_53;
if (t_55) {
int32_t t_56 = v3.f17;
uint8_t t_57 = (t_56 < 0);
if (!t_57) {
int32_t t_58 = v3.f17;
t_57 = (t_58 > 7);
}
t_55 = t_57;
}
if (t_55) {
static const struct { int32_t len; char d[24]; } s_59 = { 23, { 114,97,110,103,101,32,119,101,97,112,111,110,32,105,110,100,101,120,32,48,46,46,55,0 } };
tn_ks = ks; tn_ksd = ksd;
f__wrong_overlay_look(v0, ((tn_str *)&s_59));
}
}
static inline void f__hears_nothing(int32_t v0, tn_str * v1) {
}
static tn_arr * f__entries_overlay_look(S_game_rows_Doc * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_game_rows_At v6;
tn_str * v7;
int32_t v8;
int32_t v9;
uint8_t v10;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 16408118543);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 16408118543);
#endif
v2 = t_1;
int32_t t_2 = v1->len;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v3 = 0; v3 < t_3; v3++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118545, t_6, v1->len);
S_game_rows_At t_7 = ((S_game_rows_At *)v1->p)[t_6];
int32_t t_8 = f_kind_of_game_rows(v0, t_7);
if ((t_8 != 4)) {
continue;
}
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118546, t_9, v1->len);
int32_t t_10 = ((S_game_rows_At *)v1->p)[t_9].f0;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 16408118546, 0, 0);
v4 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118547, t_12, v1->len);
S_game_rows_At t_13 = ((S_game_rows_At *)v1->p)[t_12];
int32_t t_14 = f_size_of_game_rows(v0, t_13);
int32_t t_15 = t_14;
tn_side sv1; tn_side_enter(&sv1);
char *m_16 = tn_mark();
int64_t dr_17 = tn_del_in();
{
for (v5 = 0; v5 < t_15; v5++) { tn_release(m_16); tn_del_round(dr_17); tn_side_round(&sv0);
v6 = ((S_game_rows_At){ .f0 = v4 });
static const struct { int32_t len; char d[3]; } s_18 = { 2, { 105,100,0 } };
S_game_rows_At t_19 = f_value_of_game_rows(v0, v6, ((tn_str *)&s_18));
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
tn_str * t_21 = f_word_game_rows(v0, t_19, ((tn_str *)&s_20));
v7 = t_21;
v8 = (-1);
uint8_t t_22 = (v3 > 0);
if (t_22) {
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
t_22 = ((uint8_t)!tn_streq(v7, ((tn_str *)&s_23)));
}
if (t_22) {
int32_t t_24 = v2->len;
int32_t t_25 = t_24;
int64_t l_26 = v2->len; void *d_26 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_25, l_26), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_25; v9++) {
S_overlay_look__Entry * t_27 = ((S_overlay_look__Entry * *)d_26)[(int64_t)v9];
tn_str * t_28 = t_27->f0;
if (((uint8_t)tn_streq(t_28, v7))) {
v8 = v9;
break;
}
}
} else {
for (v9 = 0; v9 < t_25; v9++) {
int64_t t_29 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_26, 0)) tn_panic(1, 16408118551, t_29, l_26);
S_overlay_look__Entry * t_30 = ((S_overlay_look__Entry * *)d_26)[t_29];
tn_str * t_31 = t_30->f0;
if (((uint8_t)tn_streq(t_31, v7))) {
v8 = v9;
break;
}
}

}

}
static const struct { int32_t len; char d[8]; } s_32 = { 7, { 98,117,105,108,116,105,110,0 } };
S_game_rows_At t_33 = f_value_of_game_rows(v0, v6, ((tn_str *)&s_32));
uint8_t t_34 = f_flag_game_rows(v0, t_33, 0);
v10 = t_34;
if ((v8 < 0)) {
tn_str * t_35 = tn_keep_new(v7, &sv0);
tn_arr * t_36 = tn_del_arr_new(&sv0, 1, 4, 5177, 16408118554);
((int32_t *)t_36->p)[0] = v4;
S_overlay_look__Entry * t_37 = tn_alloc_in(&sv0, sizeof(S_overlay_look__Entry));
t_37->f0 = t_35;
t_37->f1 = v3;
t_37->f2 = v5;
t_37->f3 = t_36;
t_37->f4 = 0;
t_37->f5 = v10;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((S_overlay_look__Entry * *)v2->p)[v2->len++] = t_37;
} else {
static const struct { int32_t len; char d[8]; } s_38 = { 7, { 114,101,112,108,97,99,101,0 } };
S_game_rows_At t_39 = f_value_of_game_rows(v0, v6, ((tn_str *)&s_38));
uint8_t t_40 = f_flag_game_rows(v0, t_39, 0);
if (t_40) {
int64_t t_41 = (int64_t)v8;
tn_str * t_42 = tn_keep_new(v7, &sv0);
tn_arr * t_43 = tn_del_arr_new(&sv0, 1, 4, 5177, 16408118556);
((int32_t *)t_43->p)[0] = v4;
S_overlay_look__Entry * t_44 = tn_alloc_in(&sv0, sizeof(S_overlay_look__Entry));
t_44->f0 = t_42;
t_44->f1 = v3;
t_44->f2 = v5;
t_44->f3 = t_43;
t_44->f4 = 1;
t_44->f5 = v10;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118556, t_41, v2->len);
#if __SIZEOF_POINTER__ == 8
{ static const int32_t D[] = { 0, 3, 26, 2, 0, 9, 8, 0, -1, 1 }; tn_drop_in(&sv0, (void *)(((S_overlay_look__Entry * *)v2->p)[t_41]), D); }
#else
{ static const int32_t D[] = { 0, 3, 18, 2, 0, 9, 12, 0, -1, 1 }; tn_drop_in(&sv0, (void *)(((S_overlay_look__Entry * *)v2->p)[t_41]), D); }
#endif
((S_overlay_look__Entry * *)v2->p)[t_41] = t_44;
} else {
int64_t t_45 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118558, t_45, v2->len);
S_overlay_look__Entry * t_46 = ((S_overlay_look__Entry * *)v2->p)[t_45];
tn_arr * t_47 = t_46->f3;
tn_del_alive(t_47, 0, 16408118558);
if (__builtin_expect(t_47->len == t_47->cap, 0)) tn_grow_in(t_47, 4, &sv0);
((int32_t *)t_47->p)[t_47->len++] = v4;
int64_t t_48 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118559, t_48, v2->len);
S_overlay_look__Entry * t_49 = ((S_overlay_look__Entry * *)v2->p)[t_48];
int64_t t_50 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118559, t_50, v2->len);
S_overlay_look__Entry * t_51 = ((S_overlay_look__Entry * *)v2->p)[t_50];
uint8_t t_52 = t_51->f5;
uint8_t t_53 = t_52;
if (!t_53) {
t_53 = v10;
}
t_49->f5 = t_53;
}
}
int32_t t_54 = f__next_overlay_look(v0, v4);
v4 = t_54;
}
tn_release(m_16); tn_del_round(dr_17); tn_side_round(&sv0);
}
tn_side_exit(&sv1); tn_del_out(dr_17);
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v2;
}
static void f__copy_value(S_game_rows_Doc * v0, int32_t v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
S_game_data_TextSpot v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
v3 = t_1;
int32_t t_2 = f_after_game_rows(v0, v1);
int32_t t_3 = t_2;
{
for (v4 = v1; v4 < t_3; v4++) {
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16408118570, t_5, t_4->len);
S_game_data_TextSpot t_6 = ((S_game_data_TextSpot *)t_4->p)[t_5];
v5 = t_6;
int32_t t_7 = v5.f0;
uint8_t t_8 = (t_7 == 4);
if (!t_8) {
int32_t t_9 = v5.f0;
t_8 = (t_9 == 5);
}
uint8_t t_10 = t_8;
if (t_10) {
int32_t t_11 = v5.f2;
t_10 = (t_11 > 0);
}
if (t_10) {
int32_t t_12 = v5.f2;
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v3, v1, &t_13), 0)) tn_panic(217, 16408118571, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_12, t_13, &t_14), 0)) tn_panic(217, 16408118571, 0, 0);
v5.f2 = t_14;
}
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, sizeof(S_game_data_TextSpot), ks);
((S_game_data_TextSpot *)v2->p)[v2->len++] = v5;
}

}

}
static inline uint8_t f__same_name(S_game_rows_Doc * v0, int32_t v1, int32_t v2) {
S_game_data_TextSpot v3;
S_game_data_TextSpot v4;
tn_arr * v5;
tn_arr * v6;
int32_t v7;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16408118577, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16408118578, t_5, t_4->len);
S_game_data_TextSpot t_6 = ((S_game_data_TextSpot *)t_4->p)[t_5];
v4 = t_6;
int32_t t_7 = v3.f2;
int32_t t_8 = v3.f1;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_7, t_8, &t_9), 0)) tn_panic(217, 16408118579, 0, 0);
int32_t t_10 = v4.f2;
int32_t t_11 = v4.f1;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_10, t_11, &t_12), 0)) tn_panic(217, 16408118579, 0, 0);
if ((t_9 != t_12)) {
return 0;
}
tn_arr * t_13;
int32_t t_14 = v3.f3;
uint8_t t_15 = (t_14 > 0);
switch (t_15) {
case INT64_C(1):
{
tn_arr * t_16 = v0->f1;
t_13 = t_16;
break;
}
default: {
tn_arr * t_17 = v0->f0;
t_13 = t_17;
break;
}
}
v5 = t_13;
tn_arr * t_18;
int32_t t_19 = v4.f3;
uint8_t t_20 = (t_19 > 0);
switch (t_20) {
case INT64_C(1):
{
tn_arr * t_21 = v0->f1;
t_18 = t_21;
break;
}
default: {
tn_arr * t_22 = v0->f0;
t_18 = t_22;
break;
}
}
v6 = t_18;
int32_t t_23 = v3.f2;
int32_t t_24 = v3.f1;
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(t_23, t_24, &t_25), 0)) tn_panic(217, 16408118582, 0, 0);
int32_t t_26 = t_25;
int64_t l_27 = v5->len; void *d_27 = (void *)v5->p;
int64_t l_28 = v6->len; void *d_28 = (void *)v6->p;
{
for (v7 = 0; v7 < t_26; v7++) {
int32_t t_29 = v3.f1;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, v7, &t_30), 0)) tn_panic(217, 16408118582, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_27, 0)) tn_panic(1, 16408118582, t_31, l_27);
int32_t t_32 = ((tn_u8 *)d_27)[t_31];
int32_t t_33 = v4.f1;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, v7, &t_34), 0)) tn_panic(217, 16408118582, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_28, 0)) tn_panic(1, 16408118582, t_35, l_28);
int32_t t_36 = ((tn_u8 *)d_28)[t_35];
if ((t_32 != t_36)) {
return 0;
}
}

}

return 1;
}
static __attribute__((always_inline)) inline void f__lay_overlay_look__3(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
v5 = (t_1 - 1);
for (;;) {
uint8_t t_2 = (v5 > 0);
if (t_2) {
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16408118590, t_6, t_3->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_3->p)[t_6].f0;
t_2 = (t_7 == 5);
}
uint8_t t_8 = t_2;
if (t_8) {
tn_arr * t_9 = v0->f2;
int64_t t_10 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_10, v1->len);
int32_t t_11 = ((int32_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16408118590, t_12, t_9->len);
int32_t t_13 = ((S_game_data_TextSpot *)t_9->p)[t_12].f0;
t_8 = (t_13 == 5);
}
if (!t_8) break;
v5 = (v5 - 1);
}


int32_t t_14 = v1->len;
uint8_t t_15 = (v5 == (t_14 - 1));
if (t_15) {
t_15 = (v2 < 0);
}
if (t_15) {
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118592, t_16, v1->len);
int32_t t_17 = ((int32_t *)v1->p)[t_16];
tn_ks = ks; tn_ksd = 0;
f__copy_value(v0, t_17, v4);
return;
}
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 5177, 16408118595);
v6 = t_18;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_19 = tn_arr_new(0, 8, 16408118596);
#else
tn_arr * t_19 = tn_arr_new(0, 4, 16408118596);
#endif
v7 = t_19;
int32_t t_20 = v1->len;
int32_t t_21 = t_20;
{
for (v8 = v5; v8 < t_21; v8++) {
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118598, t_22, v1->len);
int32_t t_23 = ((int32_t *)v1->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 16408118598, 0, 0);
v9 = t_24;
tn_arr * t_25 = v0->f2;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118599, t_26, v1->len);
int32_t t_27 = ((int32_t *)v1->p)[t_26];
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16408118599, t_28, t_25->len);
int32_t t_29 = ((S_game_data_TextSpot *)t_25->p)[t_28].f3;
int32_t t_30 = t_29;
{
for (v10 = 0; v10 < t_30; v10++) {
if ((v9 != v2)) {
int32_t t_31;
uint8_t t_32 = (v8 == v5);
switch (t_32) {
case INT64_C(1):
{
int32_t t_33 = v6->len;
t_31 = t_33;
break;
}
default: {
t_31 = 0;
break;
}
}
v11 = t_31;
for (;;) {
int32_t t_34 = v6->len;
uint8_t t_35 = (v11 < t_34);
if (t_35) {
int64_t t_36 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118602, t_36, v6->len);
int32_t t_37 = ((int32_t *)v6->p)[t_36];
uint8_t t_38 = f__same_name(v0, t_37, v9);
t_35 = (!t_38);
}
if (!t_35) break;
v11 = (v11 + 1);
}


int32_t t_39 = v6->len;
if ((v11 < t_39)) {
int64_t t_40 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118603, t_40, v7->len);
tn_arr * t_41 = ((tn_arr * *)v7->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_42), 0)) tn_panic(217, 16408118603, 0, 0);
tn_del_alive(t_41, 0, 16408118603);
if (__builtin_expect(t_41->len == t_41->cap, 0)) tn_grow(t_41, 4);
((int32_t *)t_41->p)[t_41->len++] = t_42;
} else {
tn_del_alive(v6, 0, 16408118604);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v9;
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_43), 0)) tn_panic(217, 16408118605, 0, 0);
tn_arr * t_44 = tn_del_arr_new(0, 1, 4, 5177, 16408118605);
((int32_t *)t_44->p)[0] = t_43;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_arr * *)v7->p)[v7->len++] = t_44;
}
}
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_45), 0)) tn_panic(217, 16408118608, 0, 0);
int32_t t_46 = f__next_overlay_look(v0, t_45);
v9 = t_46;
}

}

}

}

int32_t t_47 = v4->len;
v12 = t_47;
int32_t t_48 = v6->len;
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), ks);
((S_game_data_TextSpot *)v4->p)[v4->len++] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = 0, .f3 = t_48 });
int32_t t_49 = v6->len;
int32_t t_50 = t_49;
tn_side sv0; tn_side_enter(&sv0);
char *m_51 = tn_mark();
int64_t dr_52 = tn_del_in();
{
for (v13 = 0; v13 < t_50; v13++) { tn_release(m_51); tn_del_round(dr_52);
tn_arr * t_53 = v0->f2;
int64_t t_54 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118614, t_54, v6->len);
int32_t t_55 = ((int32_t *)v6->p)[t_54];
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16408118614, t_56, t_53->len);
S_game_data_TextSpot t_57 = ((S_game_data_TextSpot *)t_53->p)[t_56];
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), (ks ? ks : &sv0));
((S_game_data_TextSpot *)v4->p)[v4->len++] = t_57;
tn_arr * t_58;
uint8_t t_59 = (v3 > 0);
if (t_59) {
int64_t t_60 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118615, t_60, v6->len);
int32_t t_61 = ((int32_t *)v6->p)[t_60];
int32_t t_62; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_62), 0)) tn_panic(217, 16408118615, 0, 0);
uint8_t t_63 = f__same_name(v0, t_61, t_62);
t_59 = t_63;
}
uint8_t t_64 = t_59;
switch (t_64) {
case INT64_C(1):
{
tn_arr * t_65 = tn_del_arr_new(0, 1, 4, 5177, 16408118615);
((int32_t *)t_65->p)[0] = v3;
t_58 = t_65;
break;
}
default: {
int64_t t_66 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118615, t_66, v7->len);
tn_arr * t_67 = ((tn_arr * *)v7->p)[t_66];
t_58 = t_67;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__lay_overlay_look(v0, t_58, (-1), (-1), v4);
}
tn_release(m_51); tn_del_round(dr_52);
}
tn_side_exit(&sv0); tn_del_out(dr_52);
int64_t t_68 = (int64_t)v12;
int32_t t_69 = v4->len;
int32_t t_70 = v6->len;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v4->len, 0)) tn_panic(1, 16408118617, t_68, v4->len);
((S_game_data_TextSpot *)v4->p)[t_68] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = t_69, .f3 = t_70 });
}
static __attribute__((always_inline)) inline void f__lay_overlay_look__2(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
v5 = (t_1 - 1);
for (;;) {
uint8_t t_2 = (v5 > 0);
if (t_2) {
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16408118590, t_6, t_3->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_3->p)[t_6].f0;
t_2 = (t_7 == 5);
}
uint8_t t_8 = t_2;
if (t_8) {
tn_arr * t_9 = v0->f2;
int64_t t_10 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_10, v1->len);
int32_t t_11 = ((int32_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16408118590, t_12, t_9->len);
int32_t t_13 = ((S_game_data_TextSpot *)t_9->p)[t_12].f0;
t_8 = (t_13 == 5);
}
if (!t_8) break;
v5 = (v5 - 1);
}


int32_t t_14 = v1->len;
uint8_t t_15 = (v5 == (t_14 - 1));
if (t_15) {
t_15 = (v2 < 0);
}
if (t_15) {
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118592, t_16, v1->len);
int32_t t_17 = ((int32_t *)v1->p)[t_16];
tn_ks = ks; tn_ksd = 0;
f__copy_value(v0, t_17, v4);
return;
}
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 5177, 16408118595);
v6 = t_18;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_19 = tn_arr_new(0, 8, 16408118596);
#else
tn_arr * t_19 = tn_arr_new(0, 4, 16408118596);
#endif
v7 = t_19;
int32_t t_20 = v1->len;
int32_t t_21 = t_20;
{
for (v8 = v5; v8 < t_21; v8++) {
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118598, t_22, v1->len);
int32_t t_23 = ((int32_t *)v1->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 16408118598, 0, 0);
v9 = t_24;
tn_arr * t_25 = v0->f2;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118599, t_26, v1->len);
int32_t t_27 = ((int32_t *)v1->p)[t_26];
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16408118599, t_28, t_25->len);
int32_t t_29 = ((S_game_data_TextSpot *)t_25->p)[t_28].f3;
int32_t t_30 = t_29;
{
for (v10 = 0; v10 < t_30; v10++) {
if ((v9 != v2)) {
int32_t t_31;
uint8_t t_32 = (v8 == v5);
switch (t_32) {
case INT64_C(1):
{
int32_t t_33 = v6->len;
t_31 = t_33;
break;
}
default: {
t_31 = 0;
break;
}
}
v11 = t_31;
for (;;) {
int32_t t_34 = v6->len;
uint8_t t_35 = (v11 < t_34);
if (t_35) {
int64_t t_36 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118602, t_36, v6->len);
int32_t t_37 = ((int32_t *)v6->p)[t_36];
uint8_t t_38 = f__same_name(v0, t_37, v9);
t_35 = (!t_38);
}
if (!t_35) break;
v11 = (v11 + 1);
}


int32_t t_39 = v6->len;
if ((v11 < t_39)) {
int64_t t_40 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118603, t_40, v7->len);
tn_arr * t_41 = ((tn_arr * *)v7->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_42), 0)) tn_panic(217, 16408118603, 0, 0);
tn_del_alive(t_41, 0, 16408118603);
if (__builtin_expect(t_41->len == t_41->cap, 0)) tn_grow(t_41, 4);
((int32_t *)t_41->p)[t_41->len++] = t_42;
} else {
tn_del_alive(v6, 0, 16408118604);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v9;
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_43), 0)) tn_panic(217, 16408118605, 0, 0);
tn_arr * t_44 = tn_del_arr_new(0, 1, 4, 5177, 16408118605);
((int32_t *)t_44->p)[0] = t_43;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_arr * *)v7->p)[v7->len++] = t_44;
}
}
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_45), 0)) tn_panic(217, 16408118608, 0, 0);
int32_t t_46 = f__next_overlay_look(v0, t_45);
v9 = t_46;
}

}

}

}

int32_t t_47 = v4->len;
v12 = t_47;
int32_t t_48 = v6->len;
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), ks);
((S_game_data_TextSpot *)v4->p)[v4->len++] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = 0, .f3 = t_48 });
int32_t t_49 = v6->len;
int32_t t_50 = t_49;
tn_side sv0; tn_side_enter(&sv0);
char *m_51 = tn_mark();
int64_t dr_52 = tn_del_in();
{
for (v13 = 0; v13 < t_50; v13++) { tn_release(m_51); tn_del_round(dr_52);
tn_arr * t_53 = v0->f2;
int64_t t_54 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118614, t_54, v6->len);
int32_t t_55 = ((int32_t *)v6->p)[t_54];
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16408118614, t_56, t_53->len);
S_game_data_TextSpot t_57 = ((S_game_data_TextSpot *)t_53->p)[t_56];
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), (ks ? ks : &sv0));
((S_game_data_TextSpot *)v4->p)[v4->len++] = t_57;
tn_arr * t_58;
uint8_t t_59 = (v3 > 0);
if (t_59) {
int64_t t_60 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118615, t_60, v6->len);
int32_t t_61 = ((int32_t *)v6->p)[t_60];
int32_t t_62; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_62), 0)) tn_panic(217, 16408118615, 0, 0);
uint8_t t_63 = f__same_name(v0, t_61, t_62);
t_59 = t_63;
}
uint8_t t_64 = t_59;
switch (t_64) {
case INT64_C(1):
{
tn_arr * t_65 = tn_del_arr_new(0, 1, 4, 5177, 16408118615);
((int32_t *)t_65->p)[0] = v3;
t_58 = t_65;
break;
}
default: {
int64_t t_66 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118615, t_66, v7->len);
tn_arr * t_67 = ((tn_arr * *)v7->p)[t_66];
t_58 = t_67;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__lay_overlay_look__3(v0, t_58, (-1), (-1), v4);
}
tn_release(m_51); tn_del_round(dr_52);
}
tn_side_exit(&sv0); tn_del_out(dr_52);
int64_t t_68 = (int64_t)v12;
int32_t t_69 = v4->len;
int32_t t_70 = v6->len;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v4->len, 0)) tn_panic(1, 16408118617, t_68, v4->len);
((S_game_data_TextSpot *)v4->p)[t_68] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = t_69, .f3 = t_70 });
}
static __attribute__((always_inline)) inline void f__lay_overlay_look__1(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
v5 = (t_1 - 1);
for (;;) {
uint8_t t_2 = (v5 > 0);
if (t_2) {
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16408118590, t_6, t_3->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_3->p)[t_6].f0;
t_2 = (t_7 == 5);
}
uint8_t t_8 = t_2;
if (t_8) {
tn_arr * t_9 = v0->f2;
int64_t t_10 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_10, v1->len);
int32_t t_11 = ((int32_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16408118590, t_12, t_9->len);
int32_t t_13 = ((S_game_data_TextSpot *)t_9->p)[t_12].f0;
t_8 = (t_13 == 5);
}
if (!t_8) break;
v5 = (v5 - 1);
}


int32_t t_14 = v1->len;
uint8_t t_15 = (v5 == (t_14 - 1));
if (t_15) {
t_15 = (v2 < 0);
}
if (t_15) {
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118592, t_16, v1->len);
int32_t t_17 = ((int32_t *)v1->p)[t_16];
tn_ks = ks; tn_ksd = 0;
f__copy_value(v0, t_17, v4);
return;
}
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 5177, 16408118595);
v6 = t_18;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_19 = tn_arr_new(0, 8, 16408118596);
#else
tn_arr * t_19 = tn_arr_new(0, 4, 16408118596);
#endif
v7 = t_19;
int32_t t_20 = v1->len;
int32_t t_21 = t_20;
{
for (v8 = v5; v8 < t_21; v8++) {
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118598, t_22, v1->len);
int32_t t_23 = ((int32_t *)v1->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 16408118598, 0, 0);
v9 = t_24;
tn_arr * t_25 = v0->f2;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118599, t_26, v1->len);
int32_t t_27 = ((int32_t *)v1->p)[t_26];
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16408118599, t_28, t_25->len);
int32_t t_29 = ((S_game_data_TextSpot *)t_25->p)[t_28].f3;
int32_t t_30 = t_29;
{
for (v10 = 0; v10 < t_30; v10++) {
if ((v9 != v2)) {
int32_t t_31;
uint8_t t_32 = (v8 == v5);
switch (t_32) {
case INT64_C(1):
{
int32_t t_33 = v6->len;
t_31 = t_33;
break;
}
default: {
t_31 = 0;
break;
}
}
v11 = t_31;
for (;;) {
int32_t t_34 = v6->len;
uint8_t t_35 = (v11 < t_34);
if (t_35) {
int64_t t_36 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118602, t_36, v6->len);
int32_t t_37 = ((int32_t *)v6->p)[t_36];
uint8_t t_38 = f__same_name(v0, t_37, v9);
t_35 = (!t_38);
}
if (!t_35) break;
v11 = (v11 + 1);
}


int32_t t_39 = v6->len;
if ((v11 < t_39)) {
int64_t t_40 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118603, t_40, v7->len);
tn_arr * t_41 = ((tn_arr * *)v7->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_42), 0)) tn_panic(217, 16408118603, 0, 0);
tn_del_alive(t_41, 0, 16408118603);
if (__builtin_expect(t_41->len == t_41->cap, 0)) tn_grow(t_41, 4);
((int32_t *)t_41->p)[t_41->len++] = t_42;
} else {
tn_del_alive(v6, 0, 16408118604);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v9;
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_43), 0)) tn_panic(217, 16408118605, 0, 0);
tn_arr * t_44 = tn_del_arr_new(0, 1, 4, 5177, 16408118605);
((int32_t *)t_44->p)[0] = t_43;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_arr * *)v7->p)[v7->len++] = t_44;
}
}
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_45), 0)) tn_panic(217, 16408118608, 0, 0);
int32_t t_46 = f__next_overlay_look(v0, t_45);
v9 = t_46;
}

}

}

}

int32_t t_47 = v4->len;
v12 = t_47;
int32_t t_48 = v6->len;
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), ks);
((S_game_data_TextSpot *)v4->p)[v4->len++] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = 0, .f3 = t_48 });
int32_t t_49 = v6->len;
int32_t t_50 = t_49;
tn_side sv0; tn_side_enter(&sv0);
char *m_51 = tn_mark();
int64_t dr_52 = tn_del_in();
{
for (v13 = 0; v13 < t_50; v13++) { tn_release(m_51); tn_del_round(dr_52);
tn_arr * t_53 = v0->f2;
int64_t t_54 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118614, t_54, v6->len);
int32_t t_55 = ((int32_t *)v6->p)[t_54];
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16408118614, t_56, t_53->len);
S_game_data_TextSpot t_57 = ((S_game_data_TextSpot *)t_53->p)[t_56];
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), (ks ? ks : &sv0));
((S_game_data_TextSpot *)v4->p)[v4->len++] = t_57;
tn_arr * t_58;
uint8_t t_59 = (v3 > 0);
if (t_59) {
int64_t t_60 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118615, t_60, v6->len);
int32_t t_61 = ((int32_t *)v6->p)[t_60];
int32_t t_62; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_62), 0)) tn_panic(217, 16408118615, 0, 0);
uint8_t t_63 = f__same_name(v0, t_61, t_62);
t_59 = t_63;
}
uint8_t t_64 = t_59;
switch (t_64) {
case INT64_C(1):
{
tn_arr * t_65 = tn_del_arr_new(0, 1, 4, 5177, 16408118615);
((int32_t *)t_65->p)[0] = v3;
t_58 = t_65;
break;
}
default: {
int64_t t_66 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118615, t_66, v7->len);
tn_arr * t_67 = ((tn_arr * *)v7->p)[t_66];
t_58 = t_67;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__lay_overlay_look__2(v0, t_58, (-1), (-1), v4);
}
tn_release(m_51); tn_del_round(dr_52);
}
tn_side_exit(&sv0); tn_del_out(dr_52);
int64_t t_68 = (int64_t)v12;
int32_t t_69 = v4->len;
int32_t t_70 = v6->len;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v4->len, 0)) tn_panic(1, 16408118617, t_68, v4->len);
((S_game_data_TextSpot *)v4->p)[t_68] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = t_69, .f3 = t_70 });
}
static void f__lay_overlay_look(S_game_rows_Doc * v0, tn_arr * v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
v5 = (t_1 - 1);
for (;;) {
uint8_t t_2 = (v5 > 0);
if (t_2) {
tn_arr * t_3 = v0->f2;
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16408118590, t_6, t_3->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_3->p)[t_6].f0;
t_2 = (t_7 == 5);
}
uint8_t t_8 = t_2;
if (t_8) {
tn_arr * t_9 = v0->f2;
int64_t t_10 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118590, t_10, v1->len);
int32_t t_11 = ((int32_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16408118590, t_12, t_9->len);
int32_t t_13 = ((S_game_data_TextSpot *)t_9->p)[t_12].f0;
t_8 = (t_13 == 5);
}
if (!t_8) break;
v5 = (v5 - 1);
}


int32_t t_14 = v1->len;
uint8_t t_15 = (v5 == (t_14 - 1));
if (t_15) {
t_15 = (v2 < 0);
}
if (t_15) {
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118592, t_16, v1->len);
int32_t t_17 = ((int32_t *)v1->p)[t_16];
tn_ks = ks; tn_ksd = 0;
f__copy_value(v0, t_17, v4);
return;
}
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 5177, 16408118595);
v6 = t_18;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_19 = tn_arr_new(0, 8, 16408118596);
#else
tn_arr * t_19 = tn_arr_new(0, 4, 16408118596);
#endif
v7 = t_19;
int32_t t_20 = v1->len;
int32_t t_21 = t_20;
{
for (v8 = v5; v8 < t_21; v8++) {
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118598, t_22, v1->len);
int32_t t_23 = ((int32_t *)v1->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 16408118598, 0, 0);
v9 = t_24;
tn_arr * t_25 = v0->f2;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118599, t_26, v1->len);
int32_t t_27 = ((int32_t *)v1->p)[t_26];
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16408118599, t_28, t_25->len);
int32_t t_29 = ((S_game_data_TextSpot *)t_25->p)[t_28].f3;
int32_t t_30 = t_29;
{
for (v10 = 0; v10 < t_30; v10++) {
if ((v9 != v2)) {
int32_t t_31;
uint8_t t_32 = (v8 == v5);
switch (t_32) {
case INT64_C(1):
{
int32_t t_33 = v6->len;
t_31 = t_33;
break;
}
default: {
t_31 = 0;
break;
}
}
v11 = t_31;
for (;;) {
int32_t t_34 = v6->len;
uint8_t t_35 = (v11 < t_34);
if (t_35) {
int64_t t_36 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118602, t_36, v6->len);
int32_t t_37 = ((int32_t *)v6->p)[t_36];
uint8_t t_38 = f__same_name(v0, t_37, v9);
t_35 = (!t_38);
}
if (!t_35) break;
v11 = (v11 + 1);
}


int32_t t_39 = v6->len;
if ((v11 < t_39)) {
int64_t t_40 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118603, t_40, v7->len);
tn_arr * t_41 = ((tn_arr * *)v7->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_42), 0)) tn_panic(217, 16408118603, 0, 0);
tn_del_alive(t_41, 0, 16408118603);
if (__builtin_expect(t_41->len == t_41->cap, 0)) tn_grow(t_41, 4);
((int32_t *)t_41->p)[t_41->len++] = t_42;
} else {
tn_del_alive(v6, 0, 16408118604);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v9;
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_43), 0)) tn_panic(217, 16408118605, 0, 0);
tn_arr * t_44 = tn_del_arr_new(0, 1, 4, 5177, 16408118605);
((int32_t *)t_44->p)[0] = t_43;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_arr * *)v7->p)[v7->len++] = t_44;
}
}
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_45), 0)) tn_panic(217, 16408118608, 0, 0);
int32_t t_46 = f__next_overlay_look(v0, t_45);
v9 = t_46;
}

}

}

}

int32_t t_47 = v4->len;
v12 = t_47;
int32_t t_48 = v6->len;
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), ks);
((S_game_data_TextSpot *)v4->p)[v4->len++] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = 0, .f3 = t_48 });
int32_t t_49 = v6->len;
int32_t t_50 = t_49;
tn_side sv0; tn_side_enter(&sv0);
char *m_51 = tn_mark();
int64_t dr_52 = tn_del_in();
{
for (v13 = 0; v13 < t_50; v13++) { tn_release(m_51); tn_del_round(dr_52);
tn_arr * t_53 = v0->f2;
int64_t t_54 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118614, t_54, v6->len);
int32_t t_55 = ((int32_t *)v6->p)[t_54];
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16408118614, t_56, t_53->len);
S_game_data_TextSpot t_57 = ((S_game_data_TextSpot *)t_53->p)[t_56];
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, sizeof(S_game_data_TextSpot), (ks ? ks : &sv0));
((S_game_data_TextSpot *)v4->p)[v4->len++] = t_57;
tn_arr * t_58;
uint8_t t_59 = (v3 > 0);
if (t_59) {
int64_t t_60 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v6->len, 0)) tn_panic(1, 16408118615, t_60, v6->len);
int32_t t_61 = ((int32_t *)v6->p)[t_60];
int32_t t_62; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_62), 0)) tn_panic(217, 16408118615, 0, 0);
uint8_t t_63 = f__same_name(v0, t_61, t_62);
t_59 = t_63;
}
uint8_t t_64 = t_59;
switch (t_64) {
case INT64_C(1):
{
tn_arr * t_65 = tn_del_arr_new(0, 1, 4, 5177, 16408118615);
((int32_t *)t_65->p)[0] = v3;
t_58 = t_65;
break;
}
default: {
int64_t t_66 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v7->len, 0)) tn_panic(1, 16408118615, t_66, v7->len);
tn_arr * t_67 = ((tn_arr * *)v7->p)[t_66];
t_58 = t_67;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__lay_overlay_look__1(v0, t_58, (-1), (-1), v4);
}
tn_release(m_51); tn_del_round(dr_52);
}
tn_side_exit(&sv0); tn_del_out(dr_52);
int64_t t_68 = (int64_t)v12;
int32_t t_69 = v4->len;
int32_t t_70 = v6->len;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v4->len, 0)) tn_panic(1, 16408118617, t_68, v4->len);
((S_game_data_TextSpot *)v4->p)[t_68] = ((S_game_data_TextSpot){ .f0 = 5, .f1 = 0, .f2 = t_69, .f3 = t_70 });
}
static void f__put_entry(S_game_rows_Doc * v0, S_overlay_look__Entry * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
S_game_rows_At v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = (-1);
uint8_t t_1 = v1->f5;
uint8_t t_2 = t_1;
if (t_2) {
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 > 1);
}
if (t_2) {
tn_arr * t_5 = v1->f3;
tn_arr * t_6 = t_5;
int32_t t_7 = t_6->len;
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v4 = ((int32_t *)t_6->p)[it_6];
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 98,117,105,108,116,105,110,0 } };
S_game_rows_At t_9 = f_value_of_game_rows(v0, ((S_game_rows_At){ .f0 = v4 }), ((tn_str *)&s_8));
v5 = t_9;
uint8_t t_10 = f_flag_game_rows(v0, v5, 0);
if (t_10) {
int32_t t_11 = v5.f0;
v3 = t_11;
}
}


}
tn_arr * t_12 = v1->f3;
int32_t t_13;
uint8_t t_14 = v1->f4;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
tn_arr * t_16 = v1->f3;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16408118628, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 114,101,112,108,97,99,101,0 } };
S_game_rows_At t_20 = f_value_of_game_rows(v0, ((S_game_rows_At){ .f0 = t_18 }), ((tn_str *)&s_19));
int32_t t_21 = t_20.f0;
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(t_21, 1, &t_22), 0)) tn_panic(217, 16408118628, 0, 0);
t_13 = t_22;
break;
}
default: {
t_13 = (-1);
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__lay_overlay_look(v0, t_12, t_13, v3, v2);
}
static tn_arr * f_merged_overlay_look(S_game_rows_Doc * v0, tn_arr * v1) {
tn_arr * v2;
tn_arr * v3;
S_overlay_look__Entry * v4;
tn_arr * t_1 = f__entries_overlay_look(v0, v1);
v2 = t_1;
int32_t t_2 = v2->len;
tn_arr * t_3 = tn_arr_new(1, sizeof(S_game_data_TextSpot), 16408118634);
((S_game_data_TextSpot *)t_3->p)[0] = ((S_game_data_TextSpot){ .f0 = 4, .f1 = 0, .f2 = 0, .f3 = t_2 });
v3 = t_3;
tn_arr * t_4 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (int64_t it_4 = 0; it_4 < t_4->len; it_4++) { tn_release(m_5); tn_del_round(dr_6);
v4 = ((S_overlay_look__Entry * *)t_4->p)[it_4];
tn_ks = &sv0; tn_ksd = 0;
f__put_entry(v0, v4, v3);
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 16408118636, t_7, v3->len);
int32_t t_8 = v3->len;
((S_game_data_TextSpot *)v3->p)[t_7].f2 = t_8;
return v3;
}
static tn_arr * f_changes_overlay_look(S_game_rows_Doc * v0, tn_arr * v1) {
tn_arr * v2;
S_overlay_look__Entry * v3;
tn_arr * v4;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5177, 16408118643);
v2 = t_1;
tn_arr * t_2 = f__entries_overlay_look(v0, v1);
tn_arr * t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((S_overlay_look__Entry * *)t_3->p)[it_3];
tn_arr * t_6 = v3->f3;
int32_t t_7 = t_6->len;
uint8_t t_8 = (t_7 == 1);
if (t_8) {
uint8_t t_9 = v3->f4;
t_8 = (!t_9);
}
if (t_8) {
int32_t t_10 = v3->f1;
tn_del_alive(v2, 0, 16408118646);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((int32_t *)v2->p)[v2->len++] = t_10;
int32_t t_11 = v3->f2;
tn_del_alive(v2, 0, 16408118647);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((int32_t *)v2->p)[v2->len++] = t_11;
continue;
}
tn_arr * t_12 = tn_arr_new(0, sizeof(S_game_data_TextSpot), 16408118650);
v4 = t_12;
f__put_entry(v0, v3, v4);
tn_del_alive(v2, 0, 16408118652);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((int32_t *)v2->p)[v2->len++] = (-1);
tn_ks = &sv0; tn_ksd = 0;
f__put_back(v4, 0, v2);
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
return v2;
}
static tn_arr * f_way_back_overlay_look(tn_arr * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5177, 16408118660);
v2 = t_1;
f__put_back(v0, v1, v2);
return v2;
}
static void f__put_back(tn_arr * v0, int32_t v1, tn_arr * v2) {
S_game_rows_Doc * v3;
int32_t v4;
S_game_data_TextSpot v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5172, 16408118666);
tn_arr * t_2 = tn_del_arr_new(0, 0, 1, 5172, 16408118666);
S_game_rows_Doc * t_3 = tn_alloc(sizeof(S_game_rows_Doc));
t_3->f0 = t_1;
t_3->f1 = t_2;
t_3->f2 = v0;
v3 = t_3;
int32_t t_4 = f_after_game_rows(v3, v1);
int32_t t_5 = t_4;
{
for (v4 = v1; v4 < t_5; v4++) {
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16408118668, t_6, v0->len);
S_game_data_TextSpot t_7 = ((S_game_data_TextSpot *)v0->p)[t_6];
v5 = t_7;
int32_t t_8 = v5.f0;
if ((t_8 != 6)) {
int32_t t_9 = v5.f0;
tn_del_alive(v2, 0, 16408118670);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((int32_t *)v2->p)[v2->len++] = t_9;
int32_t t_10 = v5.f3;
tn_del_alive(v2, 0, 16408118671);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((int32_t *)v2->p)[v2->len++] = t_10;
}
int32_t t_11 = v5.f0;
uint8_t t_12 = (t_11 != 0);
if (t_12) {
int32_t t_13 = v5.f0;
t_12 = (t_13 < 4);
}
uint8_t t_14 = t_12;
if (!t_14) {
int32_t t_15 = v5.f0;
t_14 = (t_15 == 6);
}
if (t_14) {
int32_t t_16 = v5.f1;
tn_del_alive(v2, 0, 16408118674);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((int32_t *)v2->p)[v2->len++] = t_16;
int32_t t_17 = v5.f2;
tn_del_alive(v2, 0, 16408118675);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((int32_t *)v2->p)[v2->len++] = t_17;
}
}

}

}
static tn_str * f_fault_overlay_look(S_game_rows_Doc * v0, S_game_rows_At v1, S_game_rows_At v2, void * v3) {
tn_arr * v4;
S_game_rows_At v5;
tn_arr * v6;
S_game_rows_At v7;
tn_str * v8;
tn_str * v9;
S_game_rows_Doc * v10;
S_game_rows_At v11;
tn_str * v12;
int32_t t_1 = f_kind_of_game_rows(v0, v2);
if ((t_1 != 4)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 111,118,101,114,108,97,121,115,58,32,101,120,112,101,99,116,101,100,32,97,32,108,105,115,116,0 } };
return ((tn_str *)&s_2);
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(0, 8, 16408118683);
#else
tn_arr * t_3 = tn_arr_new(0, 4, 16408118683);
#endif
v4 = t_3;
tn_arr * t_4 = f_list_of_game_rows(v0, v1);
tn_arr * t_5 = t_4;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
for (int64_t it_5 = 0; it_5 < t_5->len; it_5++) { tn_release(m_6); tn_del_round(dr_7);
v5 = ((S_game_rows_At *)t_5->p)[it_5];
static const struct { int32_t len; char d[3]; } s_8 = { 2, { 105,100,0 } };
S_game_rows_At t_9 = f_value_of_game_rows(v0, v5, ((tn_str *)&s_8));
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
tn_str * t_11 = f_word_game_rows(v0, t_9, ((tn_str *)&s_10));
tn_str * t_12 = tn_keep_str(t_11, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, &sv0);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
#endif
((tn_str * *)v4->p)[v4->len++] = t_12;
}
tn_release(m_6); tn_del_round(dr_7);
tn_side_exit(&sv0); tn_del_out(dr_7);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(0, 8, 16408118685);
#else
tn_arr * t_13 = tn_arr_new(0, 4, 16408118685);
#endif
v6 = t_13;
tn_arr * t_14 = f_list_of_game_rows(v0, v2);
tn_arr * t_15 = t_14;
for (int64_t it_15 = 0; it_15 < t_15->len; it_15++) {
v7 = ((S_game_rows_At *)t_15->p)[it_15];
static const struct { int32_t len; char d[3]; } s_16 = { 2, { 105,100,0 } };
S_game_rows_At t_17 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_16));
static const struct { int32_t len; char d[1]; } s_18 = { 0, { 0 } };
tn_str * t_19 = f_word_game_rows(v0, t_17, ((tn_str *)&s_18));
v8 = t_19;
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
if (((uint8_t)tn_streq(v8, ((tn_str *)&s_20)))) {
static const struct { int32_t len; char d[22]; } s_21 = { 21, { 111,118,101,114,108,97,121,58,32,109,105,115,115,105,110,103,32,34,105,100,34,0 } };
return ((tn_str *)&s_21);
}
int32_t t_22 = (int32_t)tn_index_str(v6, (int64_t)v8);
if ((t_22 >= 0)) {
static const struct { int32_t len; char d[10]; } s_23 = { 9, { 111,118,101,114,108,97,121,32,39,0 } };
static const struct { int32_t len; char d[16]; } s_24 = { 15, { 39,58,32,100,117,112,108,105,99,97,116,101,32,105,100,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_23), v8, ((tn_str *)&s_24) }, 3);
return t_25;
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = v8;
int32_t t_26 = (int32_t)tn_index_str(v4, (int64_t)v8);
uint8_t t_27 = (t_26 < 0);
if (!t_27) {
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 114,101,112,108,97,99,101,0 } };
S_game_rows_At t_29 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_28));
uint8_t t_30 = f_flag_game_rows(v0, t_29, 0);
t_27 = t_30;
}
if (t_27) {
int32_t t_31 = v7.f0;
tn_str * t_32 = f__wrong_of(v0, t_31, v3);
v9 = t_32;
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v9, ((tn_str *)&s_33)))) {
return v9;
}
}
}


tn_arr * t_34 = v0->f0;
tn_arr * t_35 = v0->f1;
tn_arr * t_36 = tn_arr_new(2, sizeof(S_game_rows_At), 16408118696);
((S_game_rows_At *)t_36->p)[0] = v1;
((S_game_rows_At *)t_36->p)[1] = v2;
tn_arr * t_37 = f_merged_overlay_look(v0, t_36);
S_game_rows_Doc * t_38 = tn_alloc(sizeof(S_game_rows_Doc));
t_38->f0 = t_34;
t_38->f1 = t_35;
t_38->f2 = t_37;
v10 = t_38;
tn_arr * t_39 = f_list_of_game_rows(v10, ((S_game_rows_At){ .f0 = 0 }));
tn_arr * t_40 = t_39;
for (int64_t it_40 = 0; it_40 < t_40->len; it_40++) {
v11 = ((S_game_rows_At *)t_40->p)[it_40];
int32_t t_41 = v11.f0;
tn_str * t_42 = f__wrong_of(v10, t_41, v3);
v12 = t_42;
static const struct { int32_t len; char d[1]; } s_43 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v12, ((tn_str *)&s_43)))) {
return v12;
}
}


static const struct { int32_t len; char d[1]; } s_44 = { 0, { 0 } };
return ((tn_str *)&s_44);
}
static tn_str * f__wrong_of(S_game_rows_Doc * v0, int32_t v1, void * v2) {
int32_t v3;
tn_str * v4;
tn_str * v5;
S_overlay_look_OverlayRow t_1 = f_plain_row();
tn_arr * t_2 = tn_arr_new(1, sizeof(S_overlay_look_OverlayRow), 16408118705);
((S_overlay_look_OverlayRow *)t_2->p)[0] = t_1;
S_overlay_look_OverlayStyle t_3 = f_plain_style();
tn_arr * t_4 = tn_arr_new(1, sizeof(S_overlay_look_OverlayStyle), 16408118705);
((S_overlay_look_OverlayStyle *)t_4->p)[0] = t_3;
S_overlay_look_OverlayEvent t_5 = f_plain_event();
tn_arr * t_6 = tn_arr_new(1, sizeof(S_overlay_look_OverlayEvent), 16408118705);
((S_overlay_look_OverlayEvent *)t_6->p)[0] = t_5;
static void *const k_7 = (void *)f__wrong_of_lambda;
tn_enum * t_8 = f_read_direct_n(v0, v1, t_2, t_4, t_6, v2, ((void *)&k_7));
tn_enum * t_9 = t_8;
switch (t_9->tag) {
case INT64_C(0):
{
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
return ((tn_str *)&s_10);
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_24 *)t_9)->f0;
#else
v5 = ((V_ea9277c9_24 *)t_9)->f0;
#endif
return v5;
break;
}
default: __builtin_unreachable();
}
}
static inline S_overlay_look_OverlayRow f_plain_row(void) {
S_overlay_look_OverlayRow t_1 = (S_overlay_look_OverlayRow){ .f0 = 1, .f1 = 0, .f2 = 0, .f3 = 1, .f4 = (0.0f), .f5 = (0.0f), .f6 = (0.0f), .f7 = (0.0f), .f8 = (0.0f), .f9 = (0.0f), .f10 = 0, .f11 = 2, .f12 = 0, .f13 = 0, .f14 = (1.0f), .f15 = (0.0f), .f16 = (1.0f), .f17 = 0, .f18 = (1.0f), .f19 = (1.0f), .f20 = (0.0f), .f21 = 0, .f22 = 1, .f23 = 0, .f24 = (26.0f), .f25 = (26.0f), .f26 = (4.0f), .f27 = 0, .f28 = (0.0f), .f29 = (0.0f), .f30 = (0.6f), .f31 = 0 };
return t_1;
}
static inline S_overlay_look_OverlayEvent f_plain_event(void) {
S_overlay_look_OverlayEvent t_1 = (S_overlay_look_OverlayEvent){ .f0 = (1.2f), .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f), .f4 = 0, .f5 = 0, .f6 = 32, .f7 = (-1), .f8 = (-1) };
return t_1;
}
static inline S_overlay_look_OverlayStyle f_plain_style(void) {
S_overlay_look_OverlayTint v0;
v0 = ((S_overlay_look_OverlayTint){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f) });
S_overlay_look_OverlayTint t_1 = f__tint_overlay_look((1.0f), (1.0f), (1.0f));
S_overlay_look_OverlayStyle t_2 = (S_overlay_look_OverlayStyle){ .f0 = t_1, .f1 = v0, .f2 = v0, .f3 = v0, .f4 = v0, .f5 = v0, .f6 = v0, .f7 = v0, .f8 = v0, .f9 = v0, .f10 = 0, .f11 = 0, .f12 = 0, .f13 = 0, .f14 = 0, .f15 = 0, .f16 = (1.0f), .f17 = (1.0f), .f18 = (1.0f), .f19 = (0.0f), .f20 = (0.0f), .f21 = (0.0f), .f22 = (0.0f), .f23 = (0.0f), .f24 = (0.35f), .f25 = (0.0f), .f26 = (0.0f), .f27 = (0.0f), .f28 = (0.05f), .f29 = (0.0f), .f30 = (0.0f), .f31 = (0.0f), .f32 = (1.0f), .f33 = (0.0f), .f34 = (0.0f), .f35 = (1.0f), .f36 = 40, .f37 = 0, .f38 = 1, .f39 = 0, .f40 = 0, .f41 = 1, .f42 = 1, .f43 = 0, .f44 = 0 };
return t_2;
}
static tn_arr * f_usual_players(void) {
S_overlay_look_OverlayTint t_1 = f__tint_overlay_look((0.7f), (0.7f), (0.68f));
S_overlay_look_OverlayTint t_2 = f__tint_overlay_look((0.2f), (0.45f), (0.95f));
S_overlay_look_OverlayTint t_3 = f__tint_overlay_look((0.92f), (0.22f), (0.2f));
S_overlay_look_OverlayTint t_4 = f__tint_overlay_look((0.25f), (0.8f), (0.3f));
S_overlay_look_OverlayTint t_5 = f__tint_overlay_look((0.97f), (0.8f), (0.15f));
S_overlay_look_OverlayTint t_6 = f__tint_overlay_look((0.68f), (0.35f), (0.9f));
S_overlay_look_OverlayTint t_7 = f__tint_overlay_look((0.15f), (0.82f), (0.85f));
S_overlay_look_OverlayTint t_8 = f__tint_overlay_look((0.98f), (0.55f), (0.15f));
S_overlay_look_OverlayTint t_9 = f__tint_overlay_look((0.95f), (0.45f), (0.72f));
tn_arr * t_10 = tn_arr_new(9, sizeof(S_overlay_look_OverlayTint), 16408118731);
((S_overlay_look_OverlayTint *)t_10->p)[0] = t_1;
((S_overlay_look_OverlayTint *)t_10->p)[1] = t_2;
((S_overlay_look_OverlayTint *)t_10->p)[2] = t_3;
((S_overlay_look_OverlayTint *)t_10->p)[3] = t_4;
((S_overlay_look_OverlayTint *)t_10->p)[4] = t_5;
((S_overlay_look_OverlayTint *)t_10->p)[5] = t_6;
((S_overlay_look_OverlayTint *)t_10->p)[6] = t_7;
((S_overlay_look_OverlayTint *)t_10->p)[7] = t_8;
((S_overlay_look_OverlayTint *)t_10->p)[8] = t_9;
return t_10;
}
static tn_str * f_players_overlay_look(S_game_rows_Doc * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
S_game_rows_At v4;
tn_arr * v5;
tn_str * v6;
int32_t v7;
int32_t v8;
tn_str * v9;
int32_t v10;
tn_str * v11;
S_overlay_look_Reader * v12;
S_overlay_look_OverlayTint v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int own6 = 0;
tn_arr * t_1 = f_usual_players();
v2 = t_1;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 9, l_2) && tn_fits(INT64_C(0), 0, 9, l_3), 1), 1, 1.0)) {
for (v3 = 0; v3 < 9; v3++) {
int64_t t_4 = (int64_t)v3;
S_overlay_look_OverlayTint t_5 = ((S_overlay_look_OverlayTint *)d_3)[(int64_t)v3];
((S_overlay_look_OverlayTint *)d_2)[t_4] = t_5;
}
} else {
for (v3 = 0; v3 < 9; v3++) {
int64_t t_6 = (int64_t)v3;
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16408118739, t_7, l_3);
S_overlay_look_OverlayTint t_8 = ((S_overlay_look_OverlayTint *)d_3)[t_7];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 16408118739, t_6, l_2);
((S_overlay_look_OverlayTint *)d_2)[t_6] = t_8;
}

}

v4 = ((S_game_rows_At){ .f0 = 0 });
int32_t t_9 = f_kind_of_game_rows(v0, v4);
if ((t_9 == 0)) {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
return ((tn_str *)&s_10);
}
int32_t t_11 = f_kind_of_game_rows(v0, v4);
if ((t_11 != 4)) {
static const struct { int32_t len; char d[75]; } s_12 = { 74, { 103,97,109,101,46,106,115,111,110,32,34,112,108,97,121,101,114,67,111,108,111,114,115,34,58,32,101,120,112,101,99,116,101,100,32,97,110,32,97,114,114,97,121,32,111,102,32,99,111,108,111,117,114,115,32,40,105,110,100,101,120,32,48,32,61,32,110,101,117,116,114,97,108,41,0 } };
return ((tn_str *)&s_12);
}
tn_arr * t_13 = f_list_of_game_rows(v0, v4);
v5 = t_13;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
v6 = ((tn_str *)&s_14);
own6 = 0;
int32_t t_15 = v5->len;
int32_t t_16 = 9 < t_15 ? 9 : t_15;
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v7 = 0; v7 < t_17; v7++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408118746, t_20, v5->len);
S_game_rows_At t_21 = ((S_game_rows_At *)v5->p)[t_20];
int32_t t_22 = f_kind_of_game_rows(v0, t_21);
if ((t_22 == 0)) {
continue;
}
static const struct { int32_t len; char d[13]; } s_23 = { 12, { 112,108,97,121,101,114,67,111,108,111,114,115,0 } };
static void *const k_24 = (void *)f_players_lambda_overlay_look;
static void *const k_25 = (void *)f_players_lambda_overlay_look_n;
S_overlay_look_Reader * t_26 = f__reader_overlay_look(v0, ((tn_str *)&s_23), ((void *)&k_24), ((void *)&k_25));
v12 = t_26;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__enter_overlay_look(v12, ((-1) - v7));
int64_t t_27 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v5->len, 0)) tn_panic(1, 16408118749, t_27, v5->len);
S_game_rows_At t_28 = ((S_game_rows_At *)v5->p)[t_27];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
S_overlay_look_OverlayTint t_29 = f__colour_overlay_look(v12, t_28);
v13 = t_29;
tn_str * t_30 = v12->f3;
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_30, ((tn_str *)&s_31)))) {
int64_t t_32 = (int64_t)v7;
float t_33 = v13.f0;
float t_34 = v13.f1;
float t_35 = v13.f2;
S_overlay_look_OverlayTint t_36 = f__tint_overlay_look(t_33, t_34, t_35);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v1->len, 0)) tn_panic(1, 16408118750, t_32, v1->len);
((S_overlay_look_OverlayTint *)v1->p)[t_32] = t_36;
} else {
static const struct { int32_t len; char d[1]; } s_37 = { 0, { 0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_37)))) {
tn_str * t_38 = v12->f3;
v6 = tn_set_in(v6, own6, t_38, &sv0); own6 = 1;
}
}
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
tn_str * t_39;
int32_t t_40 = v5->len;
uint8_t t_41 = (t_40 > 9);
if (t_41) {
static const struct { int32_t len; char d[1]; } s_42 = { 0, { 0 } };
t_41 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_42)));
}
uint8_t t_43 = t_41;
switch (t_43) {
case INT64_C(1):
{
static const struct { int32_t len; char d[39]; } s_44 = { 38, { 112,108,97,121,101,114,67,111,108,111,114,115,58,32,111,110,108,121,32,115,108,111,116,115,32,48,46,46,56,32,97,114,101,32,117,115,101,100,0 } };
t_39 = ((tn_str *)&s_44);
break;
}
default: {
own6 = 0;
t_39 = v6;
break;
}
}
return t_39;
}
static tn_str * f_usual_overlay_texts(void) {
static const struct { int32_t len; char d[1659]; } s_1 = { 1658, { 91,10,123,34,105,100,34,58,34,115,101,108,101,99,116,105,111,110,34,44,34,98,117,105,108,116,105,110,34,58,116,114,117,101,44,34,97,110,99,104,111,114,34,58,34,115,101,108,101,99,116,101,100,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,34,115,101,108,101,99,116,105,111,110,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,55,56,102,102,55,56,101,54,34,44,34,99,111,108,111,114,115,34,58,123,34,110,101,117,116,114,97,108,34,58,34,35,102,102,102,102,97,48,101,54,34,125,44,34,103,114,111,117,110,100,34,58,34,102,108,97,116,34,44,34,108,105,102,116,34,58,48,46,48,53,44,34,115,101,103,109,101,110,116,115,34,58,51,50,125,125,44,10,123,34,105,100,34,58,34,104,111,118,101,114,34,44,34,98,117,105,108,116,105,110,34,58,116,114,117,101,44,34,97,110,99,104,111,114,34,58,34,104,111,118,101,114,101,100,34,44,34,119,104,101,110,34,58,123,34,115,101,108,101,99,116,101,100,34,58,102,97,108,115,101,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,34,115,101,108,101,99,116,105,111,110,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,102,102,102,102,56,50,34,44,34,103,114,111,117,110,100,34,58,34,102,108,97,116,34,44,34,108,105,102,116,34,58,48,46,48,53,44,34,115,101,103,109,101,110,116,115,34,58,51,50,125,125,44,10,123,34,105,100,34,58,34,109,111,118,101,95,109,97,114,107,101,114,115,34,44,34,98,117,105,108,116,105,110,34,58,116,114,117,101,44,34,97,110,99,104,111,114,34,58,34,109,97,114,107,101,114,115,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,48,46,51,53,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,55,56,102,102,55,56,99,56,34,44,34,103,114,111,117,110,100,34,58,34,122,101,114,111,34,44,34,108,105,102,116,34,58,48,46,48,54,44,34,115,101,103,109,101,110,116,115,34,58,49,54,125,125,44,10,123,34,105,100,34,58,34,112,108,97,99,101,109,101,110,116,34,44,34,98,117,105,108,116,105,110,34,58,116,114,117,101,44,34,97,110,99,104,111,114,34,58,34,103,104,111,115,116,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,102,111,111,116,112,114,105,110,116,34,44,34,112,114,101,100,105,99,97,116,101,34,58,34,111,107,34,125,44,34,115,116,121,108,101,34,58,123,34,102,105,108,108,34,58,116,114,117,101,44,34,111,117,116,108,105,110,101,34,58,102,97,108,115,101,44,34,99,111,108,111,114,115,34,58,123,34,116,114,117,101,34,58,34,35,53,48,102,102,55,56,54,101,34,44,34,102,97,108,115,101,34,58,34,35,102,102,52,54,51,99,54,101,34,125,44,34,103,114,111,117,110,100,34,58,34,122,101,114,111,34,44,34,108,105,102,116,34,58,48,46,48,56,125,125,44,10,123,34,105,100,34,58,34,103,97,114,114,105,115,111,110,95,99,111,117,110,116,34,44,34,98,117,105,108,116,105,110,34,58,116,114,117,101,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,101,110,116,105,116,105,101,115,34,44,34,102,108,97,103,115,34,58,91,34,103,97,114,114,105,115,111,110,34,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,116,101,120,116,34,44,34,116,101,120,116,34,58,34,123,103,97,114,114,105,115,111,110,125,34,44,34,115,105,122,101,34,58,49,46,50,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,102,102,102,102,102,102,34,44,34,98,97,99,107,103,114,111,117,110,100,34,58,34,112,108,97,121,101,114,34,44,34,98,97,99,107,103,114,111,117,110,100,83,104,97,100,101,34,58,48,46,52,53,44,34,98,97,99,107,103,114,111,117,110,100,65,108,112,104,97,34,58,48,46,56,53,44,34,114,111,117,110,100,105,110,103,34,58,55,44,34,112,97,100,100,105,110,103,34,58,91,54,44,49,93,44,34,115,104,97,100,111,119,34,58,102,97,108,115,101,125,125,44,10,123,34,105,100,34,58,34,104,101,97,108,116,104,95,98,97,114,115,34,44,34,98,117,105,108,116,105,110,34,58,116,114,117,101,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,101,110,116,105,116,105,101,115,34,44,34,102,108,97,103,115,34,58,91,34,33,105,110,118,117,108,110,101,114,97,98,108,101,34,44,34,33,103,97,114,114,105,115,111,110,34,93,125,44,34,119,104,101,110,34,58,123,34,97,110,121,34,58,91,123,34,115,101,108,101,99,116,101,100,34,58,116,114,117,101,125,44,123,34,104,111,118,101,114,101,100,34,58,116,114,117,101,125,44,123,34,102,108,97,103,115,34,58,91,34,100,97,109,97,103,101,100,34,93,125,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,98,97,114,34,44,34,118,97,108,117,101,34,58,34,104,112,34,44,34,119,105,100,116,104,34,58,50,54,44,34,119,105,100,116,104,83,116,114,117,99,116,117,114,101,34,58,52,54,44,34,104,101,105,103,104,116,34,58,52,125,44,34,115,116,121,108,101,34,58,123,34,98,97,99,107,103,114,111,117,110,100,34,58,34,35,48,48,48,48,48,48,97,97,34,44,34,115,116,111,112,115,34,58,91,91,48,46,51,44,34,35,101,54,52,54,51,99,102,102,34,93,44,91,48,46,54,44,34,35,102,48,99,56,51,99,102,102,34,93,44,91,49,44,34,35,53,48,100,99,53,97,102,102,34,93,93,125,125,44,10,123,34,105,100,34,58,34,98,117,105,108,100,95,112,114,111,103,114,101,115,115,34,44,34,98,117,105,108,116,105,110,34,58,116,114,117,101,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,101,110,116,105,116,105,101,115,34,44,34,102,108,97,103,115,34,58,91,34,99,111,110,115,116,114,117,99,116,105,110,103,34,44,34,33,103,97,114,114,105,115,111,110,34,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,98,97,114,34,44,34,118,97,108,117,101,34,58,34,98,117,105,108,100,34,44,34,119,105,100,116,104,34,58,52,54,44,34,104,101,105,103,104,116,34,58,51,125,44,34,115,116,121,108,101,34,58,123,34,111,102,102,115,101,116,34,58,91,48,44,55,93,44,34,98,97,99,107,103,114,111,117,110,100,34,58,34,35,48,48,48,48,48,48,97,97,34,44,34,99,111,108,111,114,34,58,34,35,55,56,98,101,102,102,102,102,34,125,125,10,93,0 } };
return ((tn_str *)&s_1);
}
static tn_str * f_templates_overlay_texts(void) {
static const struct { int32_t len; char d[7168]; } s_1 = { 7167, { 91,10,123,34,105,100,34,58,34,98,117,105,108,100,95,103,114,105,100,34,44,34,110,97,109,101,34,58,34,66,117,105,108,100,32,103,114,105,100,32,119,104,105,108,101,32,112,108,97,99,105,110,103,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,67,101,108,108,32,103,114,105,100,32,97,114,111,117,110,100,32,116,104,101,32,98,117,105,108,100,105,110,103,32,103,104,111,115,116,58,32,103,114,101,101,110,32,98,117,105,108,100,97,98,108,101,44,32,114,101,100,32,98,108,111,99,107,101,100,59,32,99,101,108,108,115,32,117,110,100,101,114,32,116,104,101,32,102,111,111,116,112,114,105,110,116,32,98,114,105,103,104,116,101,114,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,98,117,105,108,100,95,103,114,105,100,34,44,34,119,104,101,110,34,58,34,112,108,97,99,105,110,103,34,44,34,97,110,99,104,111,114,34,58,34,103,104,111,115,116,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,103,114,105,100,34,44,34,114,97,100,105,117,115,34,58,52,44,34,112,114,101,100,105,99,97,116,101,34,58,34,98,117,105,108,100,97,98,108,101,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,115,34,58,123,34,116,114,117,101,34,58,34,35,51,99,102,102,54,52,53,48,34,44,34,102,97,108,115,101,34,58,34,35,102,102,51,99,51,99,54,48,34,125,44,34,108,105,110,101,67,111,108,111,114,34,58,34,35,102,102,102,102,102,102,51,56,34,44,34,111,117,116,101,114,65,108,112,104,97,34,58,48,46,53,53,44,34,108,105,102,116,34,58,48,46,48,55,125,125,125,44,10,123,34,105,100,34,58,34,97,116,116,97,99,107,95,114,97,110,103,101,95,111,110,95,115,101,108,101,99,116,34,44,34,110,97,109,101,34,58,34,65,116,116,97,99,107,32,114,97,110,103,101,32,111,102,32,115,101,108,101,99,116,101,100,32,117,110,105,116,115,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,68,97,115,104,101,100,32,114,105,110,103,32,97,116,32,119,101,97,112,111,110,32,114,97,110,103,101,32,97,114,111,117,110,100,32,101,97,99,104,32,115,101,108,101,99,116,101,100,32,111,119,110,32,117,110,105,116,32,111,114,32,116,111,119,101,114,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,97,116,116,97,99,107,95,114,97,110,103,101,34,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,115,101,108,101,99,116,101,100,34,44,34,111,119,110,101,114,34,58,34,111,119,110,34,44,34,102,108,97,103,115,34,58,91,34,114,97,110,103,101,100,34,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,34,114,97,110,103,101,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,54,97,52,97,99,48,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,54,44,34,100,97,115,104,34,58,91,48,46,54,44,48,46,51,53,93,44,34,115,99,114,111,108,108,34,58,48,46,52,44,34,115,101,103,109,101,110,116,115,34,58,54,52,125,125,125,44,10,123,34,105,100,34,58,34,116,111,119,101,114,95,114,97,110,103,101,95,111,110,95,112,108,97,99,101,34,44,34,110,97,109,101,34,58,34,82,97,110,103,101,32,112,114,101,118,105,101,119,32,119,104,105,108,101,32,112,108,97,99,105,110,103,32,97,32,116,111,119,101,114,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,82,105,110,103,32,97,116,32,116,104,101,32,119,101,97,112,111,110,32,114,97,110,103,101,32,111,102,32,116,104,101,32,115,116,114,117,99,116,117,114,101,32,98,101,105,110,103,32,112,108,97,99,101,100,32,40,119,111,114,107,115,32,102,111,114,32,97,110,121,32,116,121,112,101,32,119,105,116,104,32,97,32,119,101,97,112,111,110,41,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,112,108,97,99,105,110,103,95,114,97,110,103,101,34,44,34,119,104,101,110,34,58,34,112,108,97,99,105,110,103,34,44,34,97,110,99,104,111,114,34,58,34,103,104,111,115,116,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,34,114,97,110,103,101,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,100,50,52,97,100,48,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,53,44,34,115,101,103,109,101,110,116,115,34,58,54,52,125,125,125,44,10,123,34,105,100,34,58,34,97,117,114,97,95,114,97,100,105,117,115,34,44,34,110,97,109,101,34,58,34,65,117,114,97,32,114,97,100,105,117,115,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,83,111,102,116,32,100,105,115,99,32,115,104,111,119,105,110,103,32,116,104,101,32,97,117,114,97,32,114,97,100,105,117,115,32,111,102,32,115,101,108,101,99,116,101,100,32,117,110,105,116,115,32,119,105,116,104,32,97,110,32,97,117,114,97,32,97,98,105,108,105,116,121,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,97,117,114,97,95,114,97,100,105,117,115,34,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,115,101,108,101,99,116,101,100,34,44,34,102,108,97,103,115,34,58,91,34,97,117,114,97,34,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,99,105,114,99,108,101,34,44,34,114,97,100,105,117,115,34,58,34,97,117,114,97,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,55,97,99,56,102,102,52,48,34,44,34,111,117,116,108,105,110,101,34,58,116,114,117,101,44,34,108,105,110,101,67,111,108,111,114,34,58,34,35,57,97,100,56,102,102,99,48,34,44,34,112,117,108,115,101,34,58,48,46,53,44,34,112,117,108,115,101,77,105,110,34,58,48,46,54,125,125,125,44,10,123,34,105,100,34,58,34,115,105,103,104,116,95,114,97,110,103,101,95,97,108,116,34,44,34,110,97,109,101,34,58,34,83,105,103,104,116,32,114,97,110,103,101,32,119,104,105,108,101,32,65,108,116,32,105,115,32,104,101,108,100,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,82,105,110,103,115,32,97,116,32,115,105,103,104,116,32,114,97,110,103,101,32,111,102,32,111,119,110,32,117,110,105,116,115,32,119,104,105,108,101,32,65,108,116,32,105,115,32,104,101,108,100,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,115,105,103,104,116,95,97,108,116,34,44,34,119,104,101,110,34,58,123,34,107,101,121,34,58,34,65,108,116,34,125,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,101,110,116,105,116,105,101,115,34,44,34,111,119,110,101,114,34,58,34,111,119,110,34,44,34,102,108,97,103,115,34,58,91,34,117,110,105,116,34,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,34,115,105,103,104,116,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,102,102,102,102,53,48,34,44,34,115,101,103,109,101,110,116,115,34,58,52,56,125,125,125,44,10,123,34,105,100,34,58,34,114,97,108,108,121,95,108,105,110,101,34,44,34,110,97,109,101,34,58,34,82,97,108,108,121,32,108,105,110,101,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,68,97,115,104,101,100,32,97,110,105,109,97,116,101,100,32,108,105,110,101,32,102,114,111,109,32,115,101,108,101,99,116,101,100,32,112,114,111,100,117,99,101,114,115,32,116,111,32,116,104,101,105,114,32,114,97,108,108,121,32,112,111,105,110,116,44,32,119,105,116,104,32,97,32,109,97,114,107,101,114,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,114,97,108,108,121,95,108,105,110,101,34,44,34,97,110,99,104,111,114,34,58,34,114,97,108,108,121,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,97,114,114,111,119,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,55,56,102,102,55,56,100,48,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,55,44,34,100,97,115,104,34,58,91,48,46,53,44,48,46,51,93,44,34,115,99,114,111,108,108,34,58,49,46,53,44,34,108,105,102,116,34,58,48,46,49,50,125,125,125,44,10,123,34,105,100,34,58,34,111,114,100,101,114,95,112,97,116,104,34,44,34,110,97,109,101,34,58,34,81,117,101,117,101,100,32,111,114,100,101,114,115,32,112,97,116,104,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,76,105,110,101,32,116,104,114,111,117,103,104,32,116,104,101,32,113,117,101,117,101,100,32,111,114,100,101,114,32,112,111,105,110,116,115,32,111,102,32,115,101,108,101,99,116,101,100,32,117,110,105,116,115,32,40,115,104,105,102,116,45,113,117,101,117,101,41,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,111,114,100,101,114,95,112,97,116,104,34,44,34,97,110,99,104,111,114,34,58,34,111,114,100,101,114,115,34,44,34,115,104,97,112,101,34,58,34,112,97,116,104,34,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,102,102,102,102,97,48,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,53,44,34,100,97,115,104,34,58,91,48,46,52,44,48,46,50,53,93,44,34,115,99,114,111,108,108,34,58,49,125,125,125,44,10,123,34,105,100,34,58,34,100,97,109,97,103,101,95,110,117,109,98,101,114,115,34,44,34,110,97,109,101,34,58,34,68,97,109,97,103,101,32,110,117,109,98,101,114,115,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,70,108,111,97,116,105,110,103,32,110,117,109,98,101,114,115,32,97,98,111,118,101,32,104,105,116,32,117,110,105,116,115,44,32,114,105,115,105,110,103,32,97,110,100,32,102,97,100,105,110,103,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,100,97,109,97,103,101,95,110,117,109,98,101,114,115,34,44,34,101,118,101,110,116,34,58,123,34,111,110,34,58,34,104,105,116,34,44,34,108,105,102,101,116,105,109,101,34,58,49,46,48,44,34,114,105,115,101,34,58,49,46,54,44,34,115,112,114,101,97,100,34,58,48,46,53,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,116,101,120,116,34,44,34,116,101,120,116,34,58,34,45,123,118,97,108,117,101,125,34,44,34,115,105,122,101,34,58,49,46,49,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,101,48,55,48,102,102,34,44,34,99,111,108,111,114,115,34,58,123,34,111,119,110,34,58,34,35,102,102,55,48,54,48,102,102,34,125,44,34,102,97,100,101,79,117,116,34,58,48,46,52,44,34,108,105,102,116,34,58,49,46,52,125,125,125,44,10,123,34,105,100,34,58,34,99,114,105,116,105,99,97,108,95,100,97,109,97,103,101,95,110,117,109,98,101,114,115,34,44,34,110,97,109,101,34,58,34,67,114,105,116,105,99,97,108,32,100,97,109,97,103,101,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,67,114,105,116,105,99,97,108,32,104,105,116,115,32,111,110,108,121,44,32,119,105,116,104,32,97,32,115,101,112,97,114,97,116,101,32,115,116,121,108,101,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,99,114,105,116,105,99,97,108,95,100,97,109,97,103,101,95,110,117,109,98,101,114,115,34,44,34,101,118,101,110,116,34,58,123,34,111,110,34,58,34,104,105,116,34,44,34,99,114,105,116,105,99,97,108,34,58,116,114,117,101,44,34,108,105,102,101,116,105,109,101,34,58,49,46,50,44,34,114,105,115,101,34,58,49,46,54,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,116,101,120,116,34,44,34,116,101,120,116,34,58,34,67,82,73,84,32,45,123,118,97,108,117,101,125,34,44,34,115,105,122,101,34,58,49,46,52,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,57,56,53,48,102,102,34,44,34,102,97,100,101,79,117,116,34,58,48,46,52,44,34,108,105,102,116,34,58,49,46,56,125,125,125,44,10,123,34,105,100,34,58,34,98,111,117,110,116,121,95,112,111,112,117,112,34,44,34,110,97,109,101,34,58,34,75,105,108,108,32,114,101,119,97,114,100,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,65,99,116,117,97,108,32,114,101,115,111,117,114,99,101,115,32,99,114,101,100,105,116,101,100,32,116,111,32,116,104,101,32,108,111,99,97,108,32,112,108,97,121,101,114,32,102,111,114,32,97,32,107,105,108,108,44,32,111,110,101,32,112,111,112,117,112,32,112,101,114,32,114,101,115,111,117,114,99,101,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,98,111,117,110,116,121,95,112,111,112,117,112,34,44,34,101,118,101,110,116,34,58,123,34,111,110,34,58,34,98,111,117,110,116,121,34,44,34,98,121,34,58,34,111,119,110,34,44,34,108,105,102,101,116,105,109,101,34,58,49,46,52,44,34,114,105,115,101,34,58,49,46,50,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,116,101,120,116,34,44,34,116,101,120,116,34,58,34,43,123,97,109,111,117,110,116,125,32,123,114,101,115,111,117,114,99,101,125,34,44,34,115,105,122,101,34,58,49,46,49,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,100,56,52,97,102,102,34,44,34,102,97,100,101,79,117,116,34,58,48,46,53,44,34,108,105,102,116,34,58,49,46,54,125,125,125,44,10,123,34,105,100,34,58,34,114,101,115,111,117,114,99,101,95,112,111,112,117,112,34,44,34,110,97,109,101,34,58,34,82,101,115,111,117,114,99,101,32,103,97,105,110,101,100,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,39,43,78,32,103,111,108,100,39,32,102,108,111,97,116,105,110,103,32,117,112,32,119,104,101,114,101,32,97,110,32,111,119,110,32,119,111,114,107,101,114,32,100,101,108,105,118,101,114,115,32,114,101,115,111,117,114,99,101,115,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,114,101,115,111,117,114,99,101,95,112,111,112,117,112,34,44,34,101,118,101,110,116,34,58,123,34,111,110,34,58,34,103,97,116,104,101,114,101,100,34,44,34,98,121,34,58,34,111,119,110,34,44,34,108,105,102,101,116,105,109,101,34,58,49,46,52,44,34,114,105,115,101,34,58,49,46,50,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,116,101,120,116,34,44,34,116,101,120,116,34,58,34,43,123,97,109,111,117,110,116,125,32,123,114,101,115,111,117,114,99,101,125,34,44,34,115,105,122,101,34,58,49,46,48,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,100,56,52,97,102,102,34,44,34,102,97,100,101,79,117,116,34,58,48,46,53,44,34,108,105,102,116,34,58,49,46,54,125,125,125,44,10,123,34,105,100,34,58,34,116,101,114,114,105,116,111,114,121,95,98,111,114,100,101,114,95,111,110,95,104,111,118,101,114,34,44,34,110,97,109,101,34,58,34,84,101,114,114,105,116,111,114,121,32,98,111,114,100,101,114,115,32,111,110,32,104,111,118,101,114,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,79,119,110,101,114,45,99,111,108,111,117,114,101,100,32,98,111,114,100,101,114,115,32,111,102,32,116,101,114,114,105,116,111,114,121,32,99,101,108,108,115,32,110,101,97,114,32,116,104,101,32,104,111,118,101,114,101,100,32,115,116,114,117,99,116,117,114,101,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,116,101,114,114,105,116,111,114,121,95,104,111,118,101,114,34,44,34,119,104,101,110,34,58,123,34,104,111,118,101,114,101,100,34,58,123,34,102,108,97,103,115,34,58,91,34,115,116,114,117,99,116,117,114,101,34,93,125,125,44,34,97,110,99,104,111,114,34,58,34,99,117,114,115,111,114,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,99,101,108,108,115,34,44,34,112,114,101,100,105,99,97,116,101,34,58,34,116,101,114,114,105,116,111,114,121,69,100,103,101,34,44,34,114,97,100,105,117,115,34,58,49,52,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,112,108,97,121,101,114,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,56,44,34,108,105,102,116,34,58,48,46,48,56,125,125,125,44,10,123,34,105,100,34,58,34,98,117,105,108,100,95,114,97,100,105,117,115,95,111,110,95,112,108,97,99,101,34,44,34,110,97,109,101,34,58,34,66,117,105,108,100,32,114,97,100,105,117,115,32,119,104,105,108,101,32,112,108,97,99,105,110,103,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,84,105,110,116,115,32,116,104,101,32,99,101,108,108,115,32,119,105,116,104,105,110,32,116,104,101,32,98,117,105,108,100,32,114,97,100,105,117,115,32,111,102,32,111,119,110,32,115,116,114,117,99,116,117,114,101,115,32,119,104,105,108,101,32,112,108,97,99,105,110,103,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,98,117,105,108,100,95,114,97,100,105,117,115,34,44,34,119,104,101,110,34,58,34,112,108,97,99,105,110,103,34,44,34,97,110,99,104,111,114,34,58,34,103,104,111,115,116,34,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,99,101,108,108,115,34,44,34,112,114,101,100,105,99,97,116,101,34,58,34,98,117,105,108,100,82,97,100,105,117,115,34,44,34,114,97,100,105,117,115,34,58,49,56,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,115,34,58,123,34,116,114,117,101,34,58,34,35,54,48,98,48,102,102,50,50,34,125,44,34,108,105,102,116,34,58,48,46,48,53,125,125,125,44,10,123,34,105,100,34,58,34,108,111,99,97,108,95,111,114,100,101,114,95,114,105,110,103,34,44,34,110,97,109,101,34,58,34,76,111,99,97,108,32,111,114,100,101,114,32,114,105,110,103,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,65,110,32,101,120,112,97,110,100,105,110,103,32,114,105,110,103,32,97,116,32,116,104,101,32,112,111,105,110,116,32,111,102,32,97,32,108,111,99,97,108,32,109,111,118,101,109,101,110,116,32,111,114,32,116,97,114,103,101,116,32,111,114,100,101,114,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,108,111,99,97,108,95,111,114,100,101,114,95,114,105,110,103,34,44,34,101,118,101,110,116,34,58,123,34,111,110,34,58,34,111,114,100,101,114,34,44,34,108,105,102,101,116,105,109,101,34,58,49,46,52,44,34,103,114,111,119,34,58,49,46,56,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,48,46,52,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,54,101,102,102,100,97,102,102,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,56,44,34,102,97,100,101,79,117,116,34,58,48,46,53,44,34,111,110,84,111,112,34,58,116,114,117,101,125,125,125,44,10,123,34,105,100,34,58,34,112,105,110,103,95,109,97,114,107,101,114,34,44,34,110,97,109,101,34,58,34,80,105,110,103,32,109,97,114,107,101,114,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,69,120,112,97,110,100,105,110,103,32,112,117,108,115,105,110,103,32,114,105,110,103,32,119,104,101,114,101,32,97,32,112,105,110,103,32,111,114,32,97,110,32,117,110,100,101,114,45,97,116,116,97,99,107,32,97,108,101,114,116,32,104,97,112,112,101,110,115,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,112,105,110,103,95,109,97,114,107,101,114,34,44,34,101,118,101,110,116,34,58,123,34,111,110,34,58,91,34,112,105,110,103,34,44,34,97,108,101,114,116,34,93,44,34,108,105,102,101,116,105,109,101,34,58,50,46,48,44,34,103,114,111,119,34,58,49,46,53,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,48,46,54,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,100,48,52,48,102,102,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,49,44,34,102,97,100,101,79,117,116,34,58,48,46,56,44,34,112,117,108,115,101,34,58,51,44,34,111,110,84,111,112,34,58,116,114,117,101,125,125,125,44,10,123,34,105,100,34,58,34,109,105,110,105,109,97,112,95,112,105,110,103,34,44,34,110,97,109,101,34,58,34,77,105,110,105,109,97,112,32,112,105,110,103,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,82,105,110,103,32,111,110,32,116,104,101,32,109,105,110,105,109,97,112,32,119,104,101,114,101,32,97,110,32,97,108,101,114,116,32,47,32,112,105,110,103,32,104,97,112,112,101,110,115,32,40,99,108,105,101,110,116,32,109,105,110,105,109,97,112,41,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,109,105,110,105,109,97,112,95,112,105,110,103,34,44,34,101,118,101,110,116,34,58,123,34,111,110,34,58,91,34,112,105,110,103,34,44,34,97,108,101,114,116,34,93,44,34,108,105,102,101,116,105,109,101,34,58,51,46,48,44,34,103,114,111,119,34,58,50,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,50,125,44,34,115,116,121,108,101,34,58,123,34,115,112,97,99,101,34,58,34,109,105,110,105,109,97,112,34,44,34,99,111,108,111,114,34,58,34,35,102,102,101,48,52,48,102,102,34,44,34,112,117,108,115,101,34,58,50,44,34,102,97,100,101,79,117,116,34,58,49,125,125,125,44,10,123,34,105,100,34,58,34,108,111,119,95,104,112,95,119,97,114,110,105,110,103,34,44,34,110,97,109,101,34,58,34,76,111,119,32,104,112,32,119,97,114,110,105,110,103,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,80,117,108,115,105,110,103,32,114,101,100,32,114,105,110,103,32,117,110,100,101,114,32,111,119,110,32,117,110,105,116,115,32,98,101,108,111,119,32,51,48,37,32,104,112,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,108,111,119,95,104,112,34,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,101,110,116,105,116,105,101,115,34,44,34,111,119,110,101,114,34,58,34,111,119,110,34,44,34,104,112,34,58,91,48,44,48,46,51,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,114,105,110,103,34,44,34,114,97,100,105,117,115,34,58,34,115,101,108,101,99,116,105,111,110,34,44,34,114,97,100,105,117,115,65,100,100,34,58,48,46,49,53,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,51,48,51,48,102,102,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,54,44,34,112,117,108,115,101,34,58,50,125,125,125,44,10,123,34,105,100,34,58,34,101,110,101,114,103,121,95,98,97,114,34,44,34,110,97,109,101,34,58,34,69,110,101,114,103,121,32,98,97,114,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,66,108,117,101,32,101,110,101,114,103,121,32,98,97,114,32,117,110,100,101,114,32,116,104,101,32,104,101,97,108,116,104,32,98,97,114,32,111,102,32,115,101,108,101,99,116,101,100,32,99,97,115,116,101,114,115,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,101,110,101,114,103,121,95,98,97,114,34,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,115,101,108,101,99,116,101,100,34,44,34,102,108,97,103,115,34,58,91,34,101,110,101,114,103,121,34,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,98,97,114,34,44,34,118,97,108,117,101,34,58,34,101,110,101,114,103,121,34,44,34,119,105,100,116,104,34,58,50,54,44,34,104,101,105,103,104,116,34,58,51,125,44,34,115,116,121,108,101,34,58,123,34,111,102,102,115,101,116,34,58,91,48,44,54,93,44,34,98,97,99,107,103,114,111,117,110,100,34,58,34,35,48,48,48,48,48,48,97,97,34,44,34,99,111,108,111,114,34,58,34,35,52,97,97,48,102,102,102,102,34,125,125,125,44,10,123,34,105,100,34,58,34,116,97,114,103,101,116,95,108,105,110,101,34,44,34,110,97,109,101,34,58,34,65,116,116,97,99,107,32,116,97,114,103,101,116,32,108,105,110,101,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,82,101,100,32,108,105,110,101,32,102,114,111,109,32,115,101,108,101,99,116,101,100,32,117,110,105,116,115,32,116,111,32,119,104,97,116,32,116,104,101,121,32,97,116,116,97,99,107,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,116,97,114,103,101,116,95,108,105,110,101,34,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,115,101,108,101,99,116,101,100,34,44,34,102,108,97,103,115,34,58,91,34,97,116,116,97,99,107,105,110,103,34,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,108,105,110,101,34,44,34,116,111,34,58,34,116,97,114,103,101,116,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,52,48,52,48,97,48,34,44,34,116,104,105,99,107,110,101,115,115,34,58,48,46,48,52,44,34,108,105,102,116,34,58,48,46,51,125,125,125,44,10,123,34,105,100,34,58,34,99,117,114,115,111,114,95,99,101,108,108,34,44,34,110,97,109,101,34,58,34,67,101,108,108,32,117,110,100,101,114,32,116,104,101,32,99,117,114,115,111,114,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,79,117,116,108,105,110,101,32,111,102,32,116,104,101,32,99,101,108,108,32,117,110,100,101,114,32,116,104,101,32,99,117,114,115,111,114,44,32,103,114,101,101,110,32,119,104,101,110,32,98,117,105,108,100,97,98,108,101,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,99,117,114,115,111,114,95,99,101,108,108,34,44,34,119,104,101,110,34,58,34,99,117,114,115,111,114,34,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,99,117,114,115,111,114,34,44,34,115,110,97,112,34,58,116,114,117,101,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,103,114,105,100,34,44,34,114,97,100,105,117,115,34,58,48,44,34,115,113,117,97,114,101,34,58,116,114,117,101,44,34,112,114,101,100,105,99,97,116,101,34,58,34,98,117,105,108,100,97,98,108,101,34,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,115,34,58,123,34,116,114,117,101,34,58,34,35,54,48,102,102,54,48,52,48,34,44,34,102,97,108,115,101,34,58,34,35,102,102,54,48,54,48,52,48,34,125,44,34,108,105,110,101,67,111,108,111,114,34,58,34,35,102,102,102,102,102,102,97,48,34,125,125,125,44,10,123,34,105,100,34,58,34,104,117,100,95,108,97,98,101,108,34,44,34,110,97,109,101,34,58,34,72,85,68,32,108,97,98,101,108,34,44,34,100,101,115,99,114,105,112,116,105,111,110,34,58,34,84,101,120,116,32,112,105,110,110,101,100,32,116,111,32,116,104,101,32,115,99,114,101,101,110,32,40,116,111,112,45,108,101,102,116,41,44,32,101,46,103,46,32,97,32,104,105,110,116,59,32,123,115,101,108,101,99,116,101,100,125,32,61,32,115,101,108,101,99,116,101,100,32,99,111,117,110,116,46,34,44,34,111,118,101,114,108,97,121,34,58,123,34,105,100,34,58,34,104,117,100,95,108,97,98,101,108,34,44,34,119,104,101,110,34,58,34,115,101,108,101,99,116,101,100,34,44,34,97,110,99,104,111,114,34,58,123,34,116,121,112,101,34,58,34,115,99,114,101,101,110,34,44,34,97,116,34,58,91,49,54,44,54,52,93,125,44,34,115,104,97,112,101,34,58,123,34,116,121,112,101,34,58,34,116,101,120,116,34,44,34,116,101,120,116,34,58,34,83,101,108,101,99,116,101,100,58,32,123,115,101,108,101,99,116,101,100,125,34,44,34,115,105,122,101,34,58,49,46,48,125,44,34,115,116,121,108,101,34,58,123,34,99,111,108,111,114,34,58,34,35,102,102,102,102,102,102,102,102,34,44,34,98,97,99,107,103,114,111,117,110,100,34,58,34,35,48,48,48,48,48,48,57,48,34,44,34,112,97,100,100,105,110,103,34,58,91,54,44,51,93,44,34,114,111,117,110,100,105,110,103,34,58,52,125,125,125,10,93,0 } };
return ((tn_str *)&s_1);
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
static void f__wrong_of_lambda(void * v0, int32_t v1, tn_str * v2) {
f__hears_nothing(v1, v2);
}
static inline int64_t f_players_lambda_overlay_look(void * v0, int32_t v1, tn_str * v2) {
return ((int64_t)INT64_C(0));
}
static void f_players_lambda_overlay_look_n(void * v0, int32_t v1, tn_str * v2) {
f__hears_nothing(v1, v2);
}
static tn_enum * f_read_direct_n(S_game_rows_Doc * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, void * v6) {
S_game_rows_At v7;
tn_str * v8;
S_overlay_look_Reader * v9;
S_game_rows_At v10;
S_overlay_look_Kinds * v11;
S_game_rows_At v12;
S_game_rows_At v13;
S_overlay_look_Filter * v14;
tn_arr * v15;
S_game_rows_At v16;
S_overlay_look_Stop v17;
S_game_rows_At v18;
v7 = ((S_game_rows_At){ .f0 = v1 });
int32_t t_1 = f_kind_of_game_rows(v0, v7);
if ((t_1 != 5)) {
static const struct { int32_t len; char d[38]; } s_2 = { 37, { 111,118,101,114,108,97,121,58,32,101,120,112,101,99,116,101,100,32,97,110,32,111,98,106,101,99,116,32,119,105,116,104,32,34,105,100,34,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_3)->f0 = ((tn_str *)&s_2);
#else
((V_ea9277c9_24 *)t_3)->f0 = ((tn_str *)&s_2);
#endif
return t_3;
}
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 105,100,0 } };
S_game_rows_At t_5 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_4));
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
tn_str * t_7 = f_word_game_rows(v0, t_5, ((tn_str *)&s_6));
v8 = t_7;
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
if (((uint8_t)tn_streq(v8, ((tn_str *)&s_8)))) {
static const struct { int32_t len; char d[22]; } s_9 = { 21, { 111,118,101,114,108,97,121,58,32,109,105,115,115,105,110,103,32,34,105,100,34,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_10->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_10)->f0 = ((tn_str *)&s_9);
#else
((V_ea9277c9_24 *)t_10)->f0 = ((tn_str *)&s_9);
#endif
return t_10;
}
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 111,118,101,114,108,97,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v8, ((tn_str *)&s_12) }, 3);
S_overlay_look_Reader * t_14 = f__reader_overlay_look(v0, t_13, v5, v6);
v9 = t_14;
f__wrong_of_lambda(v6, 0, v8);
static const struct { int32_t len; char d[80]; } s_15 = { 79, { 105,100,32,101,110,97,98,108,101,100,32,111,114,100,101,114,32,119,104,101,110,32,97,110,99,104,111,114,32,115,104,97,112,101,32,115,116,121,108,101,32,101,118,101,110,116,32,114,101,112,108,97,99,101,32,110,97,109,101,32,100,101,115,99,114,105,112,116,105,111,110,32,98,117,105,108,116,105,110,0 } };
f__only_overlay_look(v9, v7, ((tn_str *)&s_15));
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118450, t_16, v2->len);
int32_t t_17;
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 101,110,97,98,108,101,100,0 } };
S_game_rows_At t_19 = f__part_overlay_look(v0, v7, ((tn_str *)&s_18));
uint8_t t_20 = f_flag_game_rows(v0, t_19, 1);
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
t_17 = 1;
break;
}
default: {
t_17 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118450, t_16, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_16].f0 = t_17;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118451, t_22, v2->len);
int32_t t_23;
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 98,117,105,108,116,105,110,0 } };
S_game_rows_At t_25 = f__part_overlay_look(v0, v7, ((tn_str *)&s_24));
uint8_t t_26 = f_flag_game_rows(v0, t_25, 0);
uint8_t t_27 = t_26;
switch (t_27) {
case INT64_C(1):
{
t_23 = 1;
break;
}
default: {
t_23 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118451, t_22, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_22].f1 = t_23;
int64_t t_28 = (int64_t)0;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118452, t_28, v2->len);
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 111,114,100,101,114,0 } };
S_game_rows_At t_30 = f__part_overlay_look(v0, v7, ((tn_str *)&s_29));
int32_t t_31 = f__order_overlay_look(v9, t_30);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118452, t_28, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_28].f2 = t_31;
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 115,104,97,112,101,0 } };
S_game_rows_At t_33 = f__part_overlay_look(v0, v7, ((tn_str *)&s_32));
v10 = t_33;
int32_t t_34 = v10.f0;
if ((t_34 < 0)) {
static const struct { int32_t len; char d[16]; } s_35 = { 15, { 109,105,115,115,105,110,103,32,34,115,104,97,112,101,34,0 } };
f__wrong_overlay_look(v9, ((tn_str *)&s_35));
} else {
int32_t t_36 = v10.f0;
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(t_36, 1, &t_37), 0)) tn_panic(217, 16408118455, 0, 0);
f__enter_overlay_look(v9, t_37);
f__shape_overlay_look(v9, v10, v2, v3);
f__leave_overlay_look(v9);
}
tn_arr * t_38 = tn_del_arr_new(0, 0, 4, 5177, 16408118459);
S_overlay_look_Filter * t_39 = f__filter_overlay_look();
S_overlay_look_Kinds * t_40 = tn_alloc(sizeof(S_overlay_look_Kinds));
t_40->f0 = t_38;
t_40->f1 = t_39;
v11 = t_40;
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 101,118,101,110,116,0 } };
S_game_rows_At t_42 = f__part_overlay_look(v0, v7, ((tn_str *)&s_41));
v12 = t_42;
int32_t t_43 = v12.f0;
if ((t_43 >= 0)) {
int32_t t_44 = v12.f0;
int32_t t_45; if (__builtin_expect(__builtin_sub_overflow(t_44, 1, &t_45), 0)) tn_panic(217, 16408118462, 0, 0);
f__enter_overlay_look(v9, t_45);
f__event_overlay_look(v9, v12, v4, v11);
f__leave_overlay_look(v9);
int64_t t_46 = (int64_t)0;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118465, t_46, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_46].f31 = 1;
}
static const struct { int32_t len; char d[7]; } s_47 = { 6, { 97,110,99,104,111,114,0 } };
S_game_rows_At t_48 = f__part_overlay_look(v0, v7, ((tn_str *)&s_47));
v13 = t_48;
S_overlay_look_Filter * t_49 = f__filter_overlay_look();
v14 = t_49;
int32_t t_50 = v12.f0;
if ((t_50 >= 0)) {
int32_t t_51 = v13.f0;
uint8_t t_52 = (t_51 >= 0);
if (t_52) {
tn_str * t_53 = f__said_overlay_look(v9, v13);
static const struct { int32_t len; char d[6]; } s_54 = { 5, { 101,118,101,110,116,0 } };
t_52 = ((uint8_t)!tn_streq(t_53, ((tn_str *)&s_54)));
}
if (t_52) {
static const struct { int32_t len; char d[54]; } s_55 = { 53, { 101,118,101,110,116,32,111,118,101,114,108,97,121,115,32,97,114,101,32,112,108,97,99,101,100,32,97,116,32,116,104,101,32,101,118,101,110,116,58,32,111,109,105,116,32,34,97,110,99,104,111,114,34,0 } };
f__wrong_overlay_look(v9, ((tn_str *)&s_55));
}
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118471, t_56, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_56].f3 = 13;
} else {
int32_t t_57 = v13.f0;
if ((t_57 >= 0)) {
int32_t t_58 = v13.f0;
int32_t t_59; if (__builtin_expect(__builtin_sub_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 16408118473, 0, 0);
f__enter_overlay_look(v9, t_59);
S_overlay_look_Filter * t_60 = f__anchor_overlay_look(v9, v13, v2);
v14 = t_60;
f__leave_overlay_look(v9);
} else {
int64_t t_61 = (int64_t)0;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118476, t_61, v2->len);
int32_t t_62 = ((S_overlay_look_OverlayRow *)v2->p)[t_61].f11;
if ((t_62 == 8)) {
int64_t t_63 = (int64_t)0;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 16408118476, t_63, v2->len);
((S_overlay_look_OverlayRow *)v2->p)[t_63].f3 = 12;
}
}
}
tn_arr * t_64 = tn_arr_new(0, sizeof(S_overlay_look_Stop), 16408118477);
v15 = t_64;
static const struct { int32_t len; char d[6]; } s_65 = { 5, { 115,116,121,108,101,0 } };
S_game_rows_At t_66 = f__part_overlay_look(v0, v7, ((tn_str *)&s_65));
v16 = t_66;
int32_t t_67 = v16.f0;
if ((t_67 >= 0)) {
int32_t t_68 = v16.f0;
int32_t t_69; if (__builtin_expect(__builtin_sub_overflow(t_68, 1, &t_69), 0)) tn_panic(217, 16408118480, 0, 0);
f__enter_overlay_look(v9, t_69);
f__style_overlay_look(v9, v16, v3, v15);
f__leave_overlay_look(v9);
}
f__put_filter(v9, v14);
tn_arr * t_70 = v11->f0;
f__put_all_overlay_look(v9, t_70);
S_overlay_look_Filter * t_71 = v11->f1;
f__put_filter(v9, t_71);
int32_t t_72 = v15->len;
f__put_overlay_look(v9, t_72);
tn_arr * t_73 = v15;
for (int64_t it_73 = 0; it_73 < t_73->len; it_73++) {
v17 = ((S_overlay_look_Stop *)t_73->p)[it_73];
tn_arr * t_74 = v9->f6;
float t_75 = v17.f0;
tn_del_alive(t_74, 0, 16408118489);
if (__builtin_expect(t_74->len == t_74->cap, 0)) tn_grow(t_74, 8);
((double *)t_74->p)[t_74->len++] = ((double)t_75);
tn_arr * t_76 = v9->f6;
float t_77 = v17.f1.f0;
tn_del_alive(t_76, 0, 16408118490);
if (__builtin_expect(t_76->len == t_76->cap, 0)) tn_grow(t_76, 8);
((double *)t_76->p)[t_76->len++] = ((double)t_77);
tn_arr * t_78 = v9->f6;
float t_79 = v17.f1.f1;
tn_del_alive(t_78, 0, 16408118491);
if (__builtin_expect(t_78->len == t_78->cap, 0)) tn_grow(t_78, 8);
((double *)t_78->p)[t_78->len++] = ((double)t_79);
tn_arr * t_80 = v9->f6;
float t_81 = v17.f1.f2;
tn_del_alive(t_80, 0, 16408118492);
if (__builtin_expect(t_80->len == t_80->cap, 0)) tn_grow(t_80, 8);
((double *)t_80->p)[t_80->len++] = ((double)t_81);
tn_arr * t_82 = v9->f6;
float t_83 = v17.f1.f3;
tn_del_alive(t_82, 0, 16408118493);
if (__builtin_expect(t_82->len == t_82->cap, 0)) tn_grow(t_82, 8);
((double *)t_82->p)[t_82->len++] = ((double)t_83);
}


static const struct { int32_t len; char d[5]; } s_84 = { 4, { 119,104,101,110,0 } };
S_game_rows_At t_85 = f__part_overlay_look(v0, v7, ((tn_str *)&s_84));
v18 = t_85;
int32_t t_86 = v18.f0;
if ((t_86 >= 0)) {
int32_t t_87 = v18.f0;
int32_t t_88; if (__builtin_expect(__builtin_sub_overflow(t_87, 1, &t_88), 0)) tn_panic(217, 16408118496, 0, 0);
f__enter_overlay_look(v9, t_88);
}
f__conditions_overlay_look(v9, v18);
int32_t t_89 = v18.f0;
if ((t_89 >= 0)) {
f__leave_overlay_look(v9);
}
f__check_overlay_look(v9, v2, v3);
tn_str * t_90 = v9->f3;
static const struct { int32_t len; char d[1]; } s_91 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_90, ((tn_str *)&s_91)))) {
tn_str * t_92 = v9->f3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_93 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_93 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_93->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_93)->f0 = t_92;
#else
((V_ea9277c9_24 *)t_93)->f0 = t_92;
#endif
return t_93;
}
tn_arr * t_94 = v9->f6;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_95 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_95 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_95->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_95)->f0 = t_94;
#else
((V_9cbc26ad_15 *)t_95)->f0 = t_94;
#endif
return t_95;
}
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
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
#ifndef FL_TYPE_fl_fn_int_str__void
#define FL_TYPE_fl_fn_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__void) == FL_ALIGNOF(void *));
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
#ifndef FL_TYPE_fl_fn_int_str__long
#define FL_TYPE_fl_fn_int_str__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_OverlayTint
#define FL_TYPE_fl_arr_OverlayTint
typedef struct { OverlayTint *ptr; int64_t len; } fl_arr_OverlayTint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OverlayTint) == FL_ALIGNOF(int64_t));
#endif
fl_str nemi_fdg_overlays_usual(void);
fl_str nemi_fdg_overlays_templates(void);
fl_arr_TextSpot nemi_fdg_overlays_merged(fl_arr_u8 texts, fl_arr_TextSpot spots);
fl_arr_int nemi_fdg_overlays_changes(fl_arr_u8 texts, fl_arr_TextSpot spots);
fl_arr_int nemi_fdg_overlays_way_back(fl_arr_TextSpot spots, int32_t row);
fl_str nemi_fdg_overlays_fault(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_fn_int_str__long ask);
fl_str nemi_fdg_overlay_players(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_arr_OverlayTint to);
int32_t nemi_fdg_overlay_event_kind(fl_str name);
fl_str nemi_fdg_overlay_event_name(int32_t kind);
static void fl_tramp_cc37c39f(void *self, int32_t b0, tn_str * b1) {
	((void (*)(void *, int32_t, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len });
}
static int64_t fl_tramp_b54abea7(void *self, int32_t b0, tn_str * b1) {
	int64_t r = ((int64_t (*)(void *, int32_t, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len });
	return (int64_t)(r);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_overlays_usual(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * x = f_usual_view_overlays();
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
__attribute__((visibility("default"))) fl_str nemi_fdg_overlays_templates(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * x = f_templates_view_overlays();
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
__attribute__((visibility("default"))) int32_t nemi_fdg_overlay_read(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, int32_t fl_a2, fl_arr_OverlayRow fl_a3, fl_arr_OverlayStyle fl_a4, fl_arr_OverlayEvent fl_a5, fl_fn_int_str__long fl_a6, fl_fn_int_str__void fl_a7, fl_arr_f64 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		void * q6 = tn_lib_closure((void *)fl_tramp_b54abea7, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp_cc37c39f, (void *)(fl_a7).fn, (fl_a7).ctx);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_overlay_look_OverlayRow));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_overlay_look_OverlayStyle));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_overlay_look_OverlayEvent));
		int32_t r;
		tn_enum * x = f_read_view_overlays(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) fl_arr_TextSpot nemi_fdg_overlays_merged(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_merged_view_overlays(q0, q1);
		tn_lib_ok();
		fl_arr_TextSpot r = (fl_arr_TextSpot){ (TextSpot *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_TextSpot r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_overlays_changes(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_changes_view_overlays(q0, q1);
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
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_overlays_way_back(fl_arr_TextSpot fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_game_data_TextSpot));
		tn_arr * x = f_way_back_view_overlays(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_overlays_fault(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_fn_int_str__long fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q2 = tn_lib_closure((void *)fl_tramp_b54abea7, (void *)(fl_a2).fn, (fl_a2).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_str * x = f_fault_view_overlays(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_overlay_players(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_OverlayTint fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_overlay_look_OverlayTint));
		tn_str * x = f_players_view_overlays(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_overlay_event_kind(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_event_kind_view_overlays(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_overlay_event_name(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_event_name_view_overlays(q0);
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
