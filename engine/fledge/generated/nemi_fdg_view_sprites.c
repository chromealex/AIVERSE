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
typedef struct S_view_ground_Ground S_view_ground_Ground;
typedef struct S_sprite_file_SpriteForm S_sprite_file_SpriteForm;
typedef struct S_sprite_file_SpriteClip S_sprite_file_SpriteClip;
typedef struct S_sprite_file_SpriteShade S_sprite_file_SpriteShade;
typedef struct S_sprite_file_SpriteUsual S_sprite_file_SpriteUsual;
typedef struct S_sprite_lay_SpriteEye S_sprite_lay_SpriteEye;
typedef struct S_sprite_lay_SpriteShow S_sprite_lay_SpriteShow;
typedef struct S_sprite_lay_SpriteSpot S_sprite_lay_SpriteSpot;
typedef struct S_sprite_lay_LaidPiece S_sprite_lay_LaidPiece;
typedef struct S_sprite_lay__Out S_sprite_lay__Out;
typedef struct S_sprite_lay_SpriteCell S_sprite_lay_SpriteCell;
typedef struct S_sprite_lay_SpriteCorners S_sprite_lay_SpriteCorners;
typedef struct S_sprite_lay__Rect S_sprite_lay__Rect;
typedef struct S_sprite_lay__Paint S_sprite_lay__Paint;
typedef struct S_sprite_lay__Stands S_sprite_lay__Stands;
typedef struct S_sprite_lay_SpriteShadow S_sprite_lay_SpriteShadow;
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
typedef struct S_view_fields_Block S_view_fields_Block;
typedef struct S_vec2 S_vec2;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_mat4 S_mat4;
typedef struct S_0globals S_0globals;
struct S_vec4 { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_vec4) == 16, "layout");
#endif
struct S_mat4 { S_vec4 f0; S_vec4 f1; S_vec4 f2; S_vec4 f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mat4) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f3) == 48, "layout");
_Static_assert(sizeof(struct S_mat4) == 64, "layout");
#endif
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
struct S_sprite_file_SpriteForm { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_file_SpriteForm) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f14) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f15) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteForm, f16) == 64, "layout");
_Static_assert(sizeof(struct S_sprite_file_SpriteForm) == 68, "layout");
#endif
struct S_sprite_file_SpriteClip { int32_t f0; int32_t f1; float f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_file_SpriteClip) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteClip, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteClip, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteClip, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteClip, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteClip, f4) == 16, "layout");
_Static_assert(sizeof(struct S_sprite_file_SpriteClip) == 20, "layout");
#endif
struct S_sprite_file_SpriteShade { int32_t f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; int32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_file_SpriteShade) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteShade, f8) == 32, "layout");
_Static_assert(sizeof(struct S_sprite_file_SpriteShade) == 36, "layout");
#endif
struct S_sprite_file_SpriteUsual { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_file_SpriteUsual) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_file_SpriteUsual, f8) == 32, "layout");
_Static_assert(sizeof(struct S_sprite_file_SpriteUsual) == 36, "layout");
#endif
struct S_sprite_lay_SpriteEye { S_vec3 f0; S_vec3 f1; S_vec3 f2; S_vec3 f3; S_vec3 f4; S_vec3 f5; float f6; int32_t f7; int32_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay_SpriteEye) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f4) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f5) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f6) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f7) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteEye, f8) == 80, "layout");
_Static_assert(sizeof(struct S_sprite_lay_SpriteEye) == 84, "layout");
#endif
struct S_sprite_lay_SpriteShow { S_vec3 f0; S_vec3 f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay_SpriteShow) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f13) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f14) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f15) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f16) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f17) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f18) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShow, f19) == 92, "layout");
_Static_assert(sizeof(struct S_sprite_lay_SpriteShow) == 96, "layout");
#endif
struct S_sprite_lay_SpriteSpot { float f0; float f1; float f2; float f3; float f4; uint32_t f5; uint32_t f6; float f7; float f8; float f9; float f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay_SpriteSpot) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteSpot, f10) == 40, "layout");
_Static_assert(sizeof(struct S_sprite_lay_SpriteSpot) == 44, "layout");
#endif
struct S_sprite_lay_LaidPiece { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay_LaidPiece) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_LaidPiece, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_LaidPiece, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_LaidPiece, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_LaidPiece, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_LaidPiece, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_LaidPiece, f5) == 20, "layout");
_Static_assert(sizeof(struct S_sprite_lay_LaidPiece) == 24, "layout");
#endif
struct S_sprite_lay_SpriteCell { float f0; float f1; float f2; float f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay_SpriteCell) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCell, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCell, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCell, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCell, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCell, f4) == 16, "layout");
_Static_assert(sizeof(struct S_sprite_lay_SpriteCell) == 20, "layout");
#endif
struct S_sprite_lay_SpriteCorners { S_vec3 f0; S_vec3 f1; S_vec3 f2; S_vec3 f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay_SpriteCorners) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCorners, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCorners, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCorners, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCorners, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteCorners, f4) == 48, "layout");
_Static_assert(sizeof(struct S_sprite_lay_SpriteCorners) == 52, "layout");
#endif
struct S_sprite_lay__Rect { S_vec3 f0; S_vec3 f1; S_vec3 f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay__Rect) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Rect, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Rect, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Rect, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Rect, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Rect, f4) == 40, "layout");
_Static_assert(sizeof(struct S_sprite_lay__Rect) == 44, "layout");
#endif
struct S_sprite_lay_SpriteShadow { float f1; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sprite_lay_SpriteShadow) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShadow, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay_SpriteShadow, f0) == 4, "layout");
_Static_assert(sizeof(struct S_sprite_lay_SpriteShadow) == 8, "layout");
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
struct S_view_ground_Ground { tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; int32_t f0; int32_t f1; float f7; };
_Static_assert((sizeof(struct S_view_ground_Ground) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f0) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f1) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_view_ground_Ground, f7) == 48, "layout");
struct S_sprite_lay__Out { tn_arr * f0; tn_arr * f1; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; int32_t f2; int32_t f3; };
_Static_assert((sizeof(struct S_sprite_lay__Out) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f2) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Out, f3) == 52, "layout");
struct S_sprite_lay__Paint { tn_arr * f9; tn_arr * f10; int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; float f5; S_vec4 f6; S_vec4 f7; uint8_t f8; };
_Static_assert((sizeof(struct S_sprite_lay__Paint) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f9) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f10) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Paint, f8) == 72, "layout");
struct S_sprite_lay__Stands { tn_arr * f5; S_sprite_lay_SpriteCorners f0; S_sprite_lay_SpriteCorners f1; S_sprite_lay_SpriteCorners f2; int32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_sprite_lay__Stands) + 7) / 8 == 23, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f5) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f1) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f2) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f6) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f7) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f8) == 172, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f9) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f3) == 180, "layout");
_Static_assert(__builtin_offsetof(struct S_sprite_lay__Stands, f4) == 181, "layout");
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
struct S_view_ground_Ground { int32_t f0; int32_t f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; float f7; };
struct S_sprite_lay__Out { tn_arr * f0; tn_arr * f1; int32_t f2; int32_t f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; };
struct S_sprite_lay__Paint { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; float f5; S_vec4 f6; S_vec4 f7; tn_arr * f9; tn_arr * f10; uint8_t f8; };
struct S_sprite_lay__Stands { S_sprite_lay_SpriteCorners f0; S_sprite_lay_SpriteCorners f1; S_sprite_lay_SpriteCorners f2; tn_arr * f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f3; uint8_t f4; };
struct S_view_fields_Block { int64_t f5; S_game_rows_Doc * f0; S_game_rows_At f1; int32_t f2; int32_t f3; int32_t f4; int32_t f6; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_acosf acosf
#define x_atan2f atan2f
extern int64_t x_llroundf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "llroundf");
static S_game_rows_Doc * f__sprite_doc(tn_arr * v0, tn_arr * v1);
static inline int32_t f_usual_view_sprites(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline S_sprite_file_SpriteShade f_shade_view_sprites(tn_arr * v0, tn_arr * v1, uint8_t v2, S_sprite_file_SpriteUsual v3, uint8_t v4, float v5, float v6);
static inline S_sprite_file_SpriteForm f_form_view_sprites(tn_arr * v0, tn_arr * v1, uint8_t v2, S_sprite_file_SpriteUsual v3, tn_arr * v4);
static inline S_sprite_lay_SpriteEye f_eye_view_sprites(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5, int32_t v6);
static inline S_sprite_lay_SpriteCell f_cell_view_sprites(S_sprite_file_SpriteForm v0, S_sprite_file_SpriteClip v1, S_sprite_lay_SpriteEye v2, S_vec3 v3, double v4, int32_t v5, int32_t v6);
static inline S_vec3 f_top_view_sprites(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2);
static inline uint8_t f_hit_view_sprites(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2, S_vec3 v3, tn_arr * v4, S_mat4 v5, float v6, float v7, float v8, float v9, tn_arr * v10, int32_t v11, int32_t v12, float v13);
static inline int64_t f_lay_view_sprites(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_sprite_lay_SpriteEye v6, S_sprite_file_SpriteForm v7, S_sprite_file_SpriteShade v8, S_sprite_lay_SpriteShow v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15);
static E_6f35766f f__digits_real(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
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
static inline uint8_t f_is_dug(S_view_ground_Ground * v0, int32_t v1);
static inline int32_t f_cell_view_ground(S_view_ground_Ground * v0, int32_t v1, int32_t v2);
static inline float f_fine_view_ground(S_view_ground_Ground * v0, int32_t v1);
static inline float f_at_corner_view_ground(S_view_ground_Ground * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static inline float f_corner_view_ground(S_view_ground_Ground * v0, int32_t v1, int32_t v2);
static inline float f_between_view_ground(float v0, float v1, float v2, float v3, float v4, float v5);
static inline int32_t f_below_view_ground(float v0);
static inline float f__on_corners(S_view_ground_Ground * v0, float v1, float v2);
static inline float f_on_levels(S_view_ground_Ground * v0, float v1, float v2);
static inline float f_height_view_ground(S_view_ground_Ground * v0, float v1, float v2);
static tn_arr * f__clip_names(void);
static inline int32_t f__shade_mode(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static inline int32_t f_usual_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static inline S_sprite_file_SpriteShade f_shade_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, S_sprite_file_SpriteUsual v3, uint8_t v4, float v5, float v6);
static inline int32_t f__on_sprite_file(uint8_t v0);
static inline S_sprite_file_SpriteForm f_form_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, S_sprite_file_SpriteUsual v3);
static void f_clips_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, tn_arr * v3);
static inline float f_atan2f_sprite_lay(float v0, float v1);
static inline float f_acosf_sprite_lay(float v0);
static inline float f_cosf_sprite_lay(float v0);
static inline float f_sinf_sprite_lay(float v0);
static inline int64_t f_llroundf_sprite_lay(float v0);
static inline S_vec3 f__unit_sprite_lay(S_vec3 v0);
static inline S_vec3 f_caster(S_vec3 v0, S_vec3 v1, S_vec3 v2);
static inline S_sprite_lay_SpriteEye f_eye_sprite_lay(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5, int32_t v6);
static inline int32_t f_facing_sprite_lay(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2);
static inline S_sprite_lay_SpriteCell f_cell_sprite_lay(S_sprite_file_SpriteForm v0, S_sprite_file_SpriteClip v1, S_sprite_lay_SpriteEye v2, S_vec3 v3, double v4, int32_t v5, int32_t v6);
static inline S_sprite_lay_SpriteCorners f_corners_sprite_lay(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2, tn_arr * v3);
static inline float f__above_sprite_lay(float v0);
static inline S_vec3 f__framed(tn_arr * v0, float v1, float v2);
static inline S_vec3 f__inside_sprite_lay(S_sprite_lay_SpriteCorners v0, S_vec2 v1);
static inline int32_t f__below_sprite_lay(float v0);
static tn_arr * f_surface_sprite_lay(S_view_ground_Ground * v0, uint8_t v1, float v2, float v3, float v4, float v5);
static inline float f__height_sprite_lay(S_view_ground_Ground * v0, S_sprite_lay_SpriteEye v1, float v2, float v3);
static inline S_vec2 f__along_sprite_lay(S_sprite_lay__Rect v0, S_vec3 v1);
static inline float f__left_sprite_lay(S_sprite_lay__Rect v0, int32_t v1, S_vec3 v2);
static inline int32_t f__cut_sprite_lay(S_sprite_lay__Out * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_sprite_lay__Rect v4);
static inline int32_t f__cut_shape(S_sprite_lay__Out * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4);
static void f__spot_sprite_lay(S_sprite_lay__Out * v0, S_vec3 v1, float v2, float v3, int32_t v4, int32_t v5, S_vec3 v6, float v7);
static void f__piece_sprite_lay(S_sprite_lay__Out * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, float v5);
static inline S_vec2 f__sheet_sprite_lay(tn_arr * v0, S_vec2 v1);
static inline S_vec2 f__on_page(S_sprite_lay__Paint * v0, float v1, float v2);
static void f__paint_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Paint * v1, S_sprite_lay__Rect v2, S_vec3 v3);
static void f__paint_shape(S_sprite_lay__Out * v0, S_sprite_lay__Paint * v1, S_vec3 v2, S_vec2 v3);
static inline float f__plane_sprite_lay(S_vec3 v0, S_vec3 v1, float v2, float v3);
static inline S_vec3 f__place_sprite_lay(S_sprite_lay__Rect v0, S_vec2 v1);
static void f__on_ground_sprite_lay(S_sprite_lay__Out * v0, S_view_ground_Ground * v1, S_sprite_lay_SpriteEye v2, S_sprite_lay__Rect v3, S_sprite_lay__Paint * v4);
static inline S_vec3 f__raised_sprite_lay(S_vec3 v0);
static void f__flat_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay_SpriteCorners v1, S_sprite_lay__Paint * v2);
static void f__stand_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Stands * v1, tn_arr * v2, tn_arr * v3, int32_t v4);
static void f__cast_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Stands * v1, S_sprite_lay_SpriteCorners v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static inline S_sprite_lay_SpriteCorners f__upright_sprite_lay(S_view_ground_Ground * v0, S_sprite_lay_SpriteEye v1, S_sprite_file_SpriteForm v2, S_sprite_file_SpriteShade v3, S_vec3 v4, float v5);
static inline S_sprite_lay_SpriteShadow f_shadow_sprite_lay(int32_t v0, int32_t v1, uint8_t v2);
static void f__bend_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Stands * v1, S_sprite_lay_SpriteShow v2, tn_arr * v3, tn_arr * v4);
static inline S_vec4 f__node_sprite_lay(tn_arr * v0, int32_t v1, uint8_t v2);
static inline int64_t f_lay_sprite_lay(S_view_ground_Ground * v0, S_sprite_lay_SpriteEye v1, S_sprite_file_SpriteForm v2, S_sprite_file_SpriteShade v3, S_sprite_lay_SpriteShow v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10);
static inline int32_t f__bits_sprite_lay(int64_t v0);
static inline uint8_t f__screen_sprite_lay(S_mat4 v0, S_vec3 v1, float v2, float v3, tn_arr * v4, int32_t v5);
static inline uint8_t f_hit_sprite_lay(S_mat4 v0, S_sprite_lay_SpriteCorners v1, float v2, float v3, float v4, float v5, tn_arr * v6, int32_t v7, int32_t v8, float v9, uint8_t v10);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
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
static inline float f_within_view_fields(float v0, float v1, float v2);
static inline float f_exact_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, float v3);
static inline int64_t f_whole_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int64_t v2);
static inline S_game_rows_At f_item_view_fields(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static inline S_vec2 f_shader_swz_vec4_xy(S_vec4 v0);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec2 f_shader_new_vec2_float_float(float v0, float v1);
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_fn_cross_vec3_vec3(S_vec3 v0, S_vec3 v1);
static tn_arr * f_shader_fill_vec3(int32_t v0, S_vec3 v1);
static tn_arr * f_shader_fill_vec2(int32_t v0, S_vec2 v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline double f_float_real(S_real_Fix v0);
static E_51123c24 f_read_real(S_real_Fix v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline S_game_rows_Doc * f__sprite_doc(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
return t_1;
}
static inline int32_t f_usual_view_sprites(tn_arr * v0, tn_arr * v1, int32_t v2) {
S_game_rows_Doc * t_1 = f__sprite_doc(v0, v1);
int32_t t_2 = f_usual_sprite_file(t_1, ((S_game_rows_At){ .f0 = 0 }), v2);
return t_2;
}
static inline S_sprite_file_SpriteShade f_shade_view_sprites(tn_arr * v0, tn_arr * v1, uint8_t v2, S_sprite_file_SpriteUsual v3, uint8_t v4, float v5, float v6) {
S_game_rows_Doc * t_1 = f__sprite_doc(v0, v1);
S_sprite_file_SpriteShade t_2 = f_shade_sprite_file(t_1, ((S_game_rows_At){ .f0 = 0 }), v2, v3, v4, v5, v6);
return t_2;
}
static inline S_sprite_file_SpriteForm f_form_view_sprites(tn_arr * v0, tn_arr * v1, uint8_t v2, S_sprite_file_SpriteUsual v3, tn_arr * v4) {
S_game_rows_Doc * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_game_rows_Doc * t_1 = f__sprite_doc(v0, v1);
v5 = t_1;
tn_ks = ks; tn_ksd = 0;
f_clips_sprite_file(v5, ((S_game_rows_At){ .f0 = 0 }), v2, v4);
S_sprite_file_SpriteForm t_2 = f_form_sprite_file(v5, ((S_game_rows_At){ .f0 = 0 }), v2, v3);
return t_2;
}
static inline S_sprite_lay_SpriteEye f_eye_view_sprites(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5, int32_t v6) {
S_sprite_lay_SpriteEye t_1 = f_eye_sprite_lay(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline S_sprite_lay_SpriteCell f_cell_view_sprites(S_sprite_file_SpriteForm v0, S_sprite_file_SpriteClip v1, S_sprite_lay_SpriteEye v2, S_vec3 v3, double v4, int32_t v5, int32_t v6) {
S_sprite_lay_SpriteCell t_1 = f_cell_sprite_lay(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline S_vec3 f_top_view_sprites(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2) {
S_sprite_lay_SpriteCorners v3;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5180, 25031606312);
S_sprite_lay_SpriteCorners t_2 = f_corners_sprite_lay(v0, v1, v2, t_1);
v3 = t_2;
S_vec3 t_3 = v3.f0;
S_vec3 t_4 = v3.f1;
S_vec3 t_5 = f_shader_add_vec3_vec3(t_3, t_4);
S_vec3 t_6 = f_shader_mul_vec3_float(t_5, (0.5f));
return t_6;
}
static inline uint8_t f_hit_view_sprites(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2, S_vec3 v3, tn_arr * v4, S_mat4 v5, float v6, float v7, float v8, float v9, tn_arr * v10, int32_t v11, int32_t v12, float v13) {
uint8_t v14;
int32_t t_1 = v4->len;
uint8_t t_2 = (t_1 == 0);
if (t_2) {
int32_t t_3 = f_facing_sprite_lay(v0, v1, v3);
t_2 = (t_3 < 0);
}
v14 = t_2;
S_sprite_lay_SpriteCorners t_4 = f_corners_sprite_lay(v0, v1, v2, v4);
uint8_t t_5 = f_hit_sprite_lay(v5, t_4, v6, v7, v8, v9, v10, v11, v12, v13, v14);
return t_5;
}
static inline int64_t f_lay_view_sprites(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_sprite_lay_SpriteEye v6, S_sprite_file_SpriteForm v7, S_sprite_file_SpriteShade v8, S_sprite_lay_SpriteShow v9, tn_arr * v10, tn_arr * v11, tn_arr * v12, tn_arr * v13, tn_arr * v14, tn_arr * v15) {
S_view_ground_Ground * v16;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5172, 25031606327);
float t_2 = v6.f6;
S_view_ground_Ground * t_3 = tn_alloc(sizeof(S_view_ground_Ground));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = v2;
t_3->f3 = v3;
t_3->f4 = v4;
t_3->f5 = t_1;
t_3->f6 = v5;
t_3->f7 = t_2;
v16 = t_3;
tn_ks = ks; tn_ksd = 0;
int64_t t_4 = f_lay_sprite_lay(v16, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15);
return t_4;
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
static inline uint8_t f_is_dug(S_view_ground_Ground * v0, int32_t v1) {
tn_arr * t_1 = v0->f5;
int32_t t_2 = t_1->len;
uint8_t t_3 = (t_2 > 0);
if (t_3) {
tn_arr * t_4 = v0->f5;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16005464123, t_5, t_4->len);
int32_t t_6 = ((tn_u8 *)t_4->p)[t_5];
t_3 = (t_6 != 0);
}
return t_3;
}
static inline int32_t f_cell_view_ground(S_view_ground_Ground * v0, int32_t v1, int32_t v2) {
int32_t t_1 = 0 > v2 ? 0 : v2;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 16005464127, 0, 0);
int32_t t_4 = t_3 < t_1 ? t_3 : t_1;
int32_t t_5 = v0->f0;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 16005464127, 0, 0);
int32_t t_7 = 0 > v1 ? 0 : v1;
int32_t t_8 = v0->f0;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16005464127, 0, 0);
int32_t t_10 = t_9 < t_7 ? t_9 : t_7;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_6, t_10, &t_11), 0)) tn_panic(217, 16005464127, 0, 0);
return t_11;
}
static inline float f_fine_view_ground(S_view_ground_Ground * v0, int32_t v1) {
float v2;
int32_t v3;
tn_arr * t_1 = v0->f4;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16005464141, t_2, t_1->len);
int32_t t_3 = ((int16_t *)t_1->p)[t_2];
v2 = (((float)t_3) * (0.0625f));
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16005464142, t_5, t_4->len);
int32_t t_6 = ((tn_u8 *)t_4->p)[t_5];
v3 = t_6;
uint8_t t_7 = ((v3 & 1) != 0);
if (!t_7) {
uint8_t t_8 = f_is_dug(v0, v1);
t_7 = t_8;
}
if (t_7) {
return v2;
}
float t_9;
uint8_t t_10 = ((v3 & 2) != 0);
switch (t_10) {
case INT64_C(1):
{
t_9 = (-0.45f);
break;
}
default: {
t_9 = (0.9f);
break;
}
}
return (v2 + t_9);
}
static inline float f_at_corner_view_ground(S_view_ground_Ground * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
int32_t v5;
int32_t v6;
uint8_t v7;
float v8;
float v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
uint8_t v15;
float v16;
int32_t t_1 = f_cell_view_ground(v0, v1, v2);
v5 = t_1;
tn_arr * t_2 = v0->f3;
int64_t t_3 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16005464151, t_3, t_2->len);
int32_t t_4 = ((tn_i8 *)t_2->p)[t_3];
v6 = t_4;
tn_arr * t_5 = v0->f2;
int64_t t_6 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16005464152, t_6, t_5->len);
int32_t t_7 = ((tn_u8 *)t_5->p)[t_6];
v7 = ((t_7 & 8) != 0);
v8 = (0.0f);
v9 = (0.0f);
v10 = v6;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_8), 0)) tn_panic(217, 16005464156, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16005464156, 0, 0);
int32_t t_10 = 0 > t_9 ? 0 : t_9;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_11), 0)) tn_panic(217, 16005464156, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 16005464156, 0, 0);
int32_t t_13 = v0->f1;
int32_t t_14 = t_13 < t_12 ? t_13 : t_12;
int32_t t_15 = t_14;
{
for (v11 = t_10; v11 < t_15; v11++) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_16), 0)) tn_panic(217, 16005464157, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 16005464157, 0, 0);
int32_t t_18 = 0 > t_17 ? 0 : t_17;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_19), 0)) tn_panic(217, 16005464157, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 16005464157, 0, 0);
int32_t t_21 = v0->f0;
int32_t t_22 = t_21 < t_20 ? t_21 : t_20;
int32_t t_23 = t_22;
{
for (v12 = t_18; v12 < t_23; v12++) {
int32_t t_24 = v0->f0;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v11, t_24, &t_25), 0)) tn_panic(217, 16005464158, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v12, &t_26), 0)) tn_panic(217, 16005464158, 0, 0);
v13 = t_26;
tn_arr * t_27 = v0->f3;
int64_t t_28 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16005464159, t_28, t_27->len);
int32_t t_29 = ((tn_i8 *)t_27->p)[t_28];
v14 = t_29;
tn_arr * t_30 = v0->f2;
int64_t t_31 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16005464160, t_31, t_30->len);
int32_t t_32 = ((tn_u8 *)t_30->p)[t_31];
v15 = ((t_32 & 8) != 0);
uint8_t t_33 = (v14 == v6);
if (!t_33) {
uint8_t t_34 = v7;
if (t_34) {
t_34 = v15;
}
uint8_t t_35 = t_34;
if (t_35) {
int32_t t_36 = (v14 - v6);
int32_t t_37 = t_36 < 0 ? -t_36 : t_36;
t_35 = (t_37 <= 1);
}
t_33 = t_35;
}
if (t_33) {
float t_38 = f_fine_view_ground(v0, v13);
v8 = (v8 + t_38);
v9 = (v9 + (1.0f));
}
if ((!v15)) {
int32_t t_39 = v14 > v10 ? v14 : v10;
v10 = t_39;
}
}

}

}

}

float t_40;
uint8_t t_41 = ((uint8_t)tn_lt_f32((0.0f), v9));
switch (t_41) {
case INT64_C(1):
{
t_40 = (v8 / v9);
break;
}
default: {
float t_42 = f_fine_view_ground(v0, v5);
t_40 = t_42;
break;
}
}
float t_43 = v0->f7;
v16 = (t_40 + (((float)v6) * t_43));
float t_44;
uint8_t t_45 = v7;
if (t_45) {
t_45 = (v10 > v6);
}
uint8_t t_46 = t_45;
switch (t_46) {
case INT64_C(1):
{
int32_t t_47; if (__builtin_expect(__builtin_sub_overflow(v10, v6, &t_47), 0)) tn_panic(217, 16005464169, 0, 0);
float t_48 = v0->f7;
t_44 = (v16 + (((float)t_47) * t_48));
break;
}
default: {
t_44 = v16;
break;
}
}
return t_44;
}
static inline float f_corner_view_ground(S_view_ground_Ground * v0, int32_t v1, int32_t v2) {
tn_arr * t_1 = v0->f6;
int32_t t_2 = 0 > v2 ? 0 : v2;
int32_t t_3 = v0->f1;
int32_t t_4 = t_3 < t_2 ? t_3 : t_2;
int32_t t_5 = v0->f0;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16005464172, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(t_4, t_6, &t_7), 0)) tn_panic(217, 16005464172, 0, 0);
int32_t t_8 = 0 > v1 ? 0 : v1;
int32_t t_9 = v0->f0;
int32_t t_10 = t_9 < t_8 ? t_9 : t_8;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_7, t_10, &t_11), 0)) tn_panic(217, 16005464172, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16005464172, t_12, t_1->len);
int32_t t_13 = ((int16_t *)t_1->p)[t_12];
return (((float)t_13) * (0.0625f));
}
static inline float f_between_view_ground(float v0, float v1, float v2, float v3, float v4, float v5) {
if ((v4 >= v5)) {
return ((v0 + ((v1 - v0) * v4)) + ((v3 - v1) * v5));
}
return ((v0 + ((v3 - v2) * v4)) + ((v2 - v0) * v5));
}
static inline int32_t f_below_view_ground(float v0) {
int32_t v1;
int32_t t_1 = tn_f2i32(v0);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = ((uint8_t)tn_lt_f32(v0, ((float)v1)));
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_4), 0)) tn_panic(217, 16005464196, 0, 0);
t_2 = t_4;
break;
}
default: {
t_2 = v1;
break;
}
}
return t_2;
}
static inline float f__on_corners(S_view_ground_Ground * v0, float v1, float v2) {
float v3;
float v4;
int32_t v5;
int32_t v6;
float t_1 = tn_max_f32(v1, (0.0f));
int32_t t_2 = v0->f0;
float t_3 = tn_min_f32(t_1, ((float)t_2));
v3 = t_3;
float t_4 = tn_max_f32(v2, (0.0f));
int32_t t_5 = v0->f1;
float t_6 = tn_min_f32(t_4, ((float)t_5));
v4 = t_6;
int32_t t_7 = tn_f2i32(v3);
int32_t t_8 = v0->f0;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16005464202, 0, 0);
int32_t t_10 = t_9 < t_7 ? t_9 : t_7;
v5 = t_10;
int32_t t_11 = tn_f2i32(v4);
int32_t t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 16005464203, 0, 0);
int32_t t_14 = t_13 < t_11 ? t_13 : t_11;
v6 = t_14;
float t_15 = f_corner_view_ground(v0, v5, v6);
float t_16 = f_corner_view_ground(v0, (v5 + 1), v6);
float t_17 = f_corner_view_ground(v0, v5, (v6 + 1));
float t_18 = f_corner_view_ground(v0, (v5 + 1), (v6 + 1));
float t_19 = f_between_view_ground(t_15, t_16, t_17, t_18, (v3 - ((float)v5)), (v4 - ((float)v6)));
return t_19;
}
static inline float f_on_levels(S_view_ground_Ground * v0, float v1, float v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
float v8;
float v9;
int32_t v10;
float v11;
int32_t t_1 = f_below_view_ground(v1);
int32_t t_2 = 0 > t_1 ? 0 : t_1;
int32_t t_3 = v0->f0;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 16005464209, 0, 0);
int32_t t_5 = t_4 < t_2 ? t_4 : t_2;
v3 = t_5;
int32_t t_6 = f_below_view_ground(v2);
int32_t t_7 = 0 > t_6 ? 0 : t_6;
int32_t t_8 = v0->f1;
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16005464210, 0, 0);
int32_t t_10 = t_9 < t_7 ? t_9 : t_7;
v4 = t_10;
int32_t t_11 = v0->f0;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v4, t_11, &t_12), 0)) tn_panic(217, 16005464211, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v3, &t_13), 0)) tn_panic(217, 16005464211, 0, 0);
v5 = t_13;
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16005464212, t_15, t_14->len);
int32_t t_16 = ((tn_i8 *)t_14->p)[t_15];
v6 = t_16;
tn_arr * t_17 = v0->f4;
int64_t t_18 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16005464213, t_18, t_17->len);
int32_t t_19 = ((int16_t *)t_17->p)[t_18];
float t_20 = v0->f7;
v7 = ((((float)t_19) * (0.0625f)) + (((float)v6) * t_20));
tn_arr * t_21 = v0->f2;
int64_t t_22 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16005464214, t_22, t_21->len);
int32_t t_23 = ((tn_u8 *)t_21->p)[t_22];
if (((t_23 & 8) == 0)) {
return v7;
}
v8 = (v1 - ((float)v3));
v9 = (v2 - ((float)v4));
v10 = v6;
v11 = (0.5f);
int32_t t_24 = v0->f0;
uint8_t t_25 = ((v3 + 1) < t_24);
if (t_25) {
tn_arr * t_26 = v0->f3;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_27), 0)) tn_panic(217, 16005464219, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16005464219, t_28, t_26->len);
int32_t t_29 = ((tn_i8 *)t_26->p)[t_28];
t_25 = (t_29 > v10);
}
if (t_25) {
tn_arr * t_30 = v0->f3;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_31), 0)) tn_panic(217, 16005464220, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16005464220, t_32, t_30->len);
int32_t t_33 = ((tn_i8 *)t_30->p)[t_32];
v10 = t_33;
v11 = v8;
}
uint8_t t_34 = (v3 > 0);
if (t_34) {
tn_arr * t_35 = v0->f3;
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(v5, 1, &t_36), 0)) tn_panic(217, 16005464223, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16005464223, t_37, t_35->len);
int32_t t_38 = ((tn_i8 *)t_35->p)[t_37];
t_34 = (t_38 > v10);
}
if (t_34) {
tn_arr * t_39 = v0->f3;
int32_t t_40; if (__builtin_expect(__builtin_sub_overflow(v5, 1, &t_40), 0)) tn_panic(217, 16005464224, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16005464224, t_41, t_39->len);
int32_t t_42 = ((tn_i8 *)t_39->p)[t_41];
v10 = t_42;
v11 = ((1.0f) - v8);
}
int32_t t_43 = v0->f1;
uint8_t t_44 = ((v4 + 1) < t_43);
if (t_44) {
tn_arr * t_45 = v0->f3;
int32_t t_46 = v0->f0;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v5, t_46, &t_47), 0)) tn_panic(217, 16005464227, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16005464227, t_48, t_45->len);
int32_t t_49 = ((tn_i8 *)t_45->p)[t_48];
t_44 = (t_49 > v10);
}
if (t_44) {
tn_arr * t_50 = v0->f3;
int32_t t_51 = v0->f0;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v5, t_51, &t_52), 0)) tn_panic(217, 16005464228, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16005464228, t_53, t_50->len);
int32_t t_54 = ((tn_i8 *)t_50->p)[t_53];
v10 = t_54;
v11 = v9;
}
uint8_t t_55 = (v4 > 0);
if (t_55) {
tn_arr * t_56 = v0->f3;
int32_t t_57 = v0->f0;
int32_t t_58; if (__builtin_expect(__builtin_sub_overflow(v5, t_57, &t_58), 0)) tn_panic(217, 16005464231, 0, 0);
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_56->len, 0)) tn_panic(1, 16005464231, t_59, t_56->len);
int32_t t_60 = ((tn_i8 *)t_56->p)[t_59];
t_55 = (t_60 > v10);
}
if (t_55) {
tn_arr * t_61 = v0->f3;
int32_t t_62 = v0->f0;
int32_t t_63; if (__builtin_expect(__builtin_sub_overflow(v5, t_62, &t_63), 0)) tn_panic(217, 16005464232, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16005464232, t_64, t_61->len);
int32_t t_65 = ((tn_i8 *)t_61->p)[t_64];
v10 = t_65;
v11 = ((1.0f) - v9);
}
int32_t t_66; if (__builtin_expect(__builtin_sub_overflow(v10, v6, &t_66), 0)) tn_panic(217, 16005464235, 0, 0);
float t_67 = v0->f7;
return (v7 + ((((float)t_66) * t_67) * v11));
}
static inline float f_height_view_ground(S_view_ground_Ground * v0, float v1, float v2) {
int32_t t_1 = v0->f0;
if ((t_1 == 0)) {
return (0.0f);
}
float t_2;
tn_arr * t_3 = v0->f6;
int32_t t_4 = t_3->len;
uint8_t t_5 = (t_4 > 0);
switch (t_5) {
case INT64_C(1):
{
float t_6 = f__on_corners(v0, v1, v2);
t_2 = t_6;
break;
}
default: {
float t_7 = f_on_levels(v0, v1, v2);
t_2 = t_7;
break;
}
}
return t_2;
}
static inline tn_arr * f__clip_names(void) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 105,100,108,101,0 } };
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 109,111,118,101,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 97,116,116,97,99,107,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 119,111,114,107,0 } };
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 98,117,105,108,100,0 } };
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 100,105,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(6, 8, 16978542631);
#else
tn_arr * t_7 = tn_arr_new(6, 4, 16978542631);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_7->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_7->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_7->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[5] = ((tn_str *)&s_6);
return t_7;
}
static inline int32_t f__shade_mode(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2) {
uint8_t t_1 = f_is_text_view_fields(v0, v1);
if (t_1) {
int32_t t_2;
int32_t t_3 = v1.f0;
tn_str * t_4 = f_text_of_game_rows(v0, t_3);
tn_str * t_5 = t_4;
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 99,97,115,116,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 98,108,111,98,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 110,111,110,101,0 } };
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 111,102,102,0 } };
if (tn_streq(t_5, ((tn_str *)&s_6))) {
t_2 = 2;
} else
if (tn_streq(t_5, ((tn_str *)&s_7))) {
t_2 = 1;
} else
if (tn_streq(t_5, ((tn_str *)&s_8)) || tn_streq(t_5, ((tn_str *)&s_9))) {
t_2 = 0;
} else
if (1) {
t_2 = v2;
} else
__builtin_unreachable();
return t_2;
}
int32_t t_10;
int32_t t_11 = f_kind_of_game_rows(v0, v1);
uint8_t t_12 = (t_11 == 1);
switch (t_12) {
case INT64_C(1):
{
int32_t t_13;
uint8_t t_14 = f_is_true_view_fields(v0, v1);
uint8_t t_15 = t_14;
switch (t_15) {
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
t_10 = t_13;
break;
}
default: {
t_10 = v2;
break;
}
}
return t_10;
}
static inline int32_t f_usual_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2) {
S_view_fields_Block * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_view_fields_Block * t_2 = f_open_view_fields(v0, v1);
v3 = t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 115,104,97,100,111,119,0 } };
S_game_rows_At t_4 = f_part_view_fields(v3, ((tn_str *)&s_3));
int32_t t_5 = f__shade_mode(v0, t_4, (v2 & 3));
int32_t t_6;
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 108,105,116,0 } };
uint8_t t_8 = f_flag_view_fields(v3, ((tn_str *)&s_7), ((v2 & 4) != 0));
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
t_6 = 4;
break;
}
default: {
t_6 = 0;
break;
}
}
int32_t t_10 = (t_5 | t_6);
tn_release(mark); tn_del_out(dr_1); return t_10;
}
static inline S_sprite_file_SpriteShade f_shade_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, S_sprite_file_SpriteUsual v3, uint8_t v4, float v5, float v6) {
S_view_fields_Block * v7;
S_game_rows_At v8;
S_view_fields_Block * v9;
int32_t v10;
float v11;
float v12;
S_game_rows_At v13;
S_game_rows_At v14;
S_game_rows_At v15;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_view_fields_Block * t_2 = f_open_view_fields(v0, v1);
v7 = t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 115,104,97,100,111,119,0 } };
S_game_rows_At t_4 = f_part_view_fields(v7, ((tn_str *)&s_3));
v8 = t_4;
S_view_fields_Block * t_5 = f_open_view_fields(v0, v8);
v9 = t_5;
int32_t t_6 = v3.f4;
int32_t t_7 = f__shade_mode(v0, v8, t_6);
v10 = t_7;
int32_t t_8 = v8.f0;
uint8_t t_9 = (t_8 < 0);
if (!t_9) {
int32_t t_10 = f_kind_of_game_rows(v0, v8);
t_9 = (t_10 == 0);
}
if (t_9) {
int32_t t_11;
int32_t t_12 = v3.f4;
uint8_t t_13 = (t_12 == 1);
if (t_13) {
int32_t t_14 = v3.f6;
t_13 = (t_14 != 0);
}
uint8_t t_15 = t_13;
switch (t_15) {
case INT64_C(1):
{
t_11 = 0;
break;
}
default: {
int32_t t_16 = v3.f4;
t_11 = t_16;
break;
}
}
v10 = t_11;
}
uint8_t t_17 = f_is_object_view_fields(v0, v8);
if (t_17) {
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 109,111,100,101,0 } };
S_game_rows_At t_19 = f_part_view_fields(v9, ((tn_str *)&s_18));
int32_t t_20 = f__shade_mode(v0, t_19, 1);
v10 = t_20;
}
v11 = (v5 * (0.8f));
v12 = (v11 * (0.55f));
int32_t t_21 = v3.f6;
if ((t_21 != 0)) {
int32_t t_22 = v3.f2;
v11 = (((float)t_22) * (1.3f));
int32_t t_23 = v3.f3;
v12 = (((float)t_23) * (1.3f));
}
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 115,105,122,101,0 } };
S_game_rows_At t_25 = f_part_view_fields(v9, ((tn_str *)&s_24));
v13 = t_25;
S_game_rows_At t_26 = f_item_view_fields(v0, v13, 0);
v14 = t_26;
float t_27 = f_exact_view_fields(v0, v14, v2, v11);
v11 = t_27;
S_game_rows_At t_28 = f_item_view_fields(v0, v13, 1);
float t_29;
uint8_t t_30 = f_is_number_view_fields(v0, v14);
uint8_t t_31 = t_30;
switch (t_31) {
case INT64_C(1):
{
t_29 = (v11 * (0.55f));
break;
}
default: {
t_29 = v12;
break;
}
}
float t_32 = f_exact_view_fields(v0, t_28, v2, t_29);
v12 = t_32;
static const struct { int32_t len; char d[13]; } s_33 = { 12, { 115,104,97,100,111,119,79,102,102,115,101,116,0 } };
S_game_rows_At t_34 = f_part_view_fields(v7, ((tn_str *)&s_33));
v15 = t_34;
int32_t t_35;
uint8_t t_36 = v4;
switch (t_36) {
case INT64_C(1):
{
t_35 = 0;
break;
}
default: {
t_35 = v10;
break;
}
}
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 97,108,112,104,97,0 } };
S_game_rows_At t_38 = f_part_view_fields(v9, ((tn_str *)&s_37));
float t_39 = f_exact_view_fields(v0, t_38, v2, (0.35f));
float t_40 = f_within_view_fields(t_39, (0.0f), (1.0f));
static const struct { int32_t len; char d[11]; } s_41 = { 10, { 99,97,115,116,72,101,105,103,104,116,0 } };
S_game_rows_At t_42 = f_part_view_fields(v7, ((tn_str *)&s_41));
float t_43 = f_exact_view_fields(v0, t_42, v2, v6);
float t_44 = tn_max_f32((0.05f), t_43);
S_game_rows_At t_45 = f_item_view_fields(v0, v15, 0);
float t_46 = f_exact_view_fields(v0, t_45, v2, (0.0f));
S_game_rows_At t_47 = f_item_view_fields(v0, v15, 1);
float t_48 = f_exact_view_fields(v0, t_47, v2, (0.0f));
static const struct { int32_t len; char d[10]; } s_49 = { 9, { 99,97,115,116,68,101,112,116,104,0 } };
S_game_rows_At t_50 = f_part_view_fields(v7, ((tn_str *)&s_49));
float t_51;
int32_t t_52 = v3.f6;
uint8_t t_53 = (t_52 != 0);
switch (t_53) {
case INT64_C(1):
{
int32_t t_54 = v3.f3;
t_51 = ((float)t_54);
break;
}
default: {
t_51 = (0.0f);
break;
}
}
float t_55 = f_exact_view_fields(v0, t_50, v2, t_51);
float t_56 = tn_max_f32((0.0f), t_55);
int32_t t_57;
static const struct { int32_t len; char d[4]; } s_58 = { 3, { 108,105,116,0 } };
int32_t t_59 = v3.f5;
uint8_t t_60 = f_flag_view_fields(v7, ((tn_str *)&s_58), (t_59 != 0));
uint8_t t_61 = t_60;
switch (t_61) {
case INT64_C(1):
{
t_57 = 1;
break;
}
default: {
t_57 = 0;
break;
}
}
S_sprite_file_SpriteShade t_62 = (S_sprite_file_SpriteShade){ .f0 = t_35, .f1 = v11, .f2 = v12, .f3 = t_40, .f4 = t_44, .f5 = t_46, .f6 = t_48, .f7 = t_56, .f8 = t_57 };
S_sprite_file_SpriteShade t_63 = t_62;
tn_release(mark); tn_del_out(dr_1); return t_63;
}
static inline int32_t f__on_sprite_file(uint8_t v0) {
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
static inline S_sprite_file_SpriteForm f_form_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, S_sprite_file_SpriteUsual v3) {
S_view_fields_Block * v4;
S_game_rows_At v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
uint8_t v10;
float v11;
S_game_rows_At v12;
float v13;
float v14;
float v15;
float v16;
S_game_rows_At v17;
S_game_rows_At v18;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_view_fields_Block * t_2 = f_open_view_fields(v0, v1);
v4 = t_2;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 102,114,97,109,101,0 } };
S_game_rows_At t_4 = f_part_view_fields(v4, ((tn_str *)&s_3));
v5 = t_4;
S_game_rows_At t_5 = f_item_view_fields(v0, v5, 0);
int32_t t_6 = v3.f0;
int64_t t_7 = f_whole_view_fields(v0, t_5, ((int64_t)t_6));
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16978542694, t_7, 4);
v6 = ((int32_t)t_7);
S_game_rows_At t_8 = f_item_view_fields(v0, v5, 1);
int64_t t_9 = f_whole_view_fields(v0, t_8, ((int64_t)v6));
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16978542695, t_9, 4);
v7 = ((int32_t)t_9);
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 102,97,99,105,110,103,115,0 } };
S_game_rows_At t_11 = f_part_view_fields(v4, ((tn_str *)&s_10));
int64_t t_12 = f_whole_view_fields(v0, t_11, INT64_C(1));
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16978542696, t_12, 4);
int32_t t_13 = ((int32_t)t_12);
int32_t t_14 = t_13 > 1 ? t_13 : 1;
v8 = t_14;
int32_t t_15;
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 109,111,100,101,0 } };
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
tn_str * t_18 = f_word_view_fields(v4, ((tn_str *)&s_16), ((tn_str *)&s_17));
tn_str * t_19 = t_18;
static const struct { int32_t len; char d[7]; } s_20 = { 6, { 103,114,111,117,110,100,0 } };
static const struct { int32_t len; char d[8]; } s_21 = { 7, { 117,112,114,105,103,104,116,0 } };
if (tn_streq(t_19, ((tn_str *)&s_20))) {
t_15 = 2;
} else
if (tn_streq(t_19, ((tn_str *)&s_21))) {
t_15 = 1;
} else
if (1) {
t_15 = 0;
} else
__builtin_unreachable();
v9 = t_15;
v10 = (v9 == 2);
int32_t t_22 = v3.f8;
uint8_t t_23 = (t_22 != 0);
if (t_23) {
static const struct { int32_t len; char d[6]; } s_24 = { 5, { 102,114,97,109,101,0 } };
uint8_t t_25 = f_has_view_fields(v4, ((tn_str *)&s_24));
t_23 = (!t_25);
}
uint8_t t_26 = t_23;
if (t_26) {
static const struct { int32_t len; char d[8]; } s_27 = { 7, { 97,99,116,105,111,110,115,0 } };
uint8_t t_28 = f_has_view_fields(v4, ((tn_str *)&s_27));
t_26 = (!t_28);
}
uint8_t t_29 = t_26;
if (t_29) {
t_29 = (v8 == 1);
}
if (t_29) {
int32_t t_30 = v3.f1;
v7 = t_30;
}
int32_t t_31 = v6 > 1 ? v6 : 1;
v11 = (((float)v7) / ((float)t_31));
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 115,105,122,101,0 } };
S_game_rows_At t_33 = f_part_view_fields(v4, ((tn_str *)&s_32));
v12 = t_33;
v13 = (0.0f);
v14 = (0.0f);
static const struct { int32_t len; char d[14]; } s_34 = { 13, { 112,105,120,101,108,115,80,101,114,67,101,108,108,0 } };
uint8_t t_35 = f_has_view_fields(v4, ((tn_str *)&s_34));
if (t_35) {
static const struct { int32_t len; char d[14]; } s_36 = { 13, { 112,105,120,101,108,115,80,101,114,67,101,108,108,0 } };
S_game_rows_At t_37 = f_part_view_fields(v4, ((tn_str *)&s_36));
float t_38 = f_exact_view_fields(v0, t_37, v2, (32.0f));
float t_39 = tn_max_f32((1.0f), t_38);
v15 = t_39;
v13 = (((float)v6) / v15);
v14 = (((float)v7) / v15);
} else {
int32_t t_40 = f_kind_of_game_rows(v0, v12);
if ((t_40 == 4)) {
S_game_rows_At t_41 = f_item_view_fields(v0, v12, 0);
float t_42 = f_exact_view_fields(v0, t_41, v2, (1.0f));
v13 = t_42;
S_game_rows_At t_43 = f_item_view_fields(v0, v12, 1);
float t_44 = f_exact_view_fields(v0, t_43, v2, (v13 * v11));
v14 = t_44;
} else {
float t_45;
int32_t t_46 = v3.f6;
uint8_t t_47 = (t_46 != 0);
switch (t_47) {
case INT64_C(1):
{
int32_t t_48 = v3.f2;
t_45 = ((float)t_48);
break;
}
default: {
t_45 = (1.0f);
break;
}
}
float t_49 = f_exact_view_fields(v0, v12, v2, t_45);
v13 = t_49;
v14 = (v13 * v11);
}
}
static const struct { int32_t len; char d[6]; } s_50 = { 5, { 115,99,97,108,101,0 } };
S_game_rows_At t_51 = f_part_view_fields(v4, ((tn_str *)&s_50));
float t_52 = f_exact_view_fields(v0, t_51, v2, (1.0f));
v16 = t_52;
v13 = (v13 * v16);
v14 = (v14 * v16);
static const struct { int32_t len; char d[7]; } s_53 = { 6, { 97,110,99,104,111,114,0 } };
S_game_rows_At t_54 = f_part_view_fields(v4, ((tn_str *)&s_53));
v17 = t_54;
static const struct { int32_t len; char d[7]; } s_55 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_56 = f_part_view_fields(v4, ((tn_str *)&s_55));
v18 = t_56;
S_game_rows_At t_57 = f_item_view_fields(v0, v17, 0);
float t_58 = f_exact_view_fields(v0, t_57, v2, (0.5f));
S_game_rows_At t_59 = f_item_view_fields(v0, v17, 1);
float t_60;
uint8_t t_61 = v10;
switch (t_61) {
case INT64_C(1):
{
t_60 = (0.5f);
break;
}
default: {
t_60 = (1.0f);
break;
}
}
float t_62 = f_exact_view_fields(v0, t_59, v2, t_60);
S_game_rows_At t_63 = f_item_view_fields(v0, v18, 0);
float t_64 = f_exact_view_fields(v0, t_63, v2, (0.0f));
S_game_rows_At t_65 = f_item_view_fields(v0, v18, 1);
float t_66;
int32_t t_67 = v3.f6;
uint8_t t_68 = (t_67 != 0);
if (t_68) {
t_68 = (!v10);
}
uint8_t t_69 = t_68;
switch (t_69) {
case INT64_C(1):
{
int32_t t_70 = v3.f3;
t_66 = (((float)t_70) * (0.5f));
break;
}
default: {
t_66 = (0.0f);
break;
}
}
float t_71 = f_exact_view_fields(v0, t_65, v2, t_66);
static const struct { int32_t len; char d[10]; } s_72 = { 9, { 100,101,112,116,104,66,105,97,115,0 } };
S_game_rows_At t_73 = f_part_view_fields(v4, ((tn_str *)&s_72));
float t_74;
uint8_t t_75 = v10;
switch (t_75) {
case INT64_C(1):
{
t_74 = (0.0f);
break;
}
default: {
t_74 = ((v14 * (0.5f)) + (0.3f));
break;
}
}
float t_76 = f_exact_view_fields(v0, t_73, v2, t_74);
static const struct { int32_t len; char d[5]; } s_77 = { 4, { 108,105,102,116,0 } };
S_game_rows_At t_78 = f_part_view_fields(v4, ((tn_str *)&s_77));
float t_79;
int32_t t_80 = v3.f7;
uint8_t t_81 = (t_80 != 0);
switch (t_81) {
case INT64_C(1):
{
t_79 = (1.2f);
break;
}
default: {
t_79 = (0.0f);
break;
}
}
float t_82 = f_exact_view_fields(v0, t_78, v2, t_79);
static const struct { int32_t len; char d[11]; } s_83 = { 10, { 99,111,114,112,115,101,84,105,109,101,0 } };
S_game_rows_At t_84 = f_part_view_fields(v4, ((tn_str *)&s_83));
float t_85 = f_exact_view_fields(v0, t_84, v2, (4.0f));
static const struct { int32_t len; char d[7]; } s_86 = { 6, { 109,105,114,114,111,114,0 } };
uint8_t t_87 = f_flag_view_fields(v4, ((tn_str *)&s_86), 0);
uint8_t t_88 = t_87;
if (t_88) {
t_88 = ((v8 % 4) == 0);
}
int32_t t_89 = f__on_sprite_file(t_88);
static const struct { int32_t len; char d[5]; } s_90 = { 4, { 116,101,97,109,0 } };
static const struct { int32_t len; char d[8]; } s_91 = { 7, { 109,97,103,101,110,116,97,0 } };
tn_str * t_92 = f_word_view_fields(v4, ((tn_str *)&s_90), ((tn_str *)&s_91));
static const struct { int32_t len; char d[5]; } s_93 = { 4, { 110,111,110,101,0 } };
int32_t t_94 = f__on_sprite_file(((uint8_t)!tn_streq(t_92, ((tn_str *)&s_93))));
uint8_t t_95 = v10;
if (t_95) {
static const struct { int32_t len; char d[7]; } s_96 = { 6, { 114,111,116,97,116,101,0 } };
uint8_t t_97 = f_flag_view_fields(v4, ((tn_str *)&s_96), 0);
t_95 = t_97;
}
int32_t t_98 = f__on_sprite_file(t_95);
int32_t t_99 = v3.f6;
S_sprite_file_SpriteForm t_100 = (S_sprite_file_SpriteForm){ .f0 = v6, .f1 = v7, .f2 = v8, .f3 = v9, .f4 = t_58, .f5 = t_62, .f6 = v13, .f7 = v14, .f8 = t_64, .f9 = t_71, .f10 = t_76, .f11 = t_82, .f12 = t_85, .f13 = t_89, .f14 = t_94, .f15 = t_98, .f16 = t_99 };
S_sprite_file_SpriteForm t_101 = t_100;
tn_release(mark); tn_del_out(dr_1); return t_101;
}
static void f_clips_sprite_file(S_game_rows_Doc * v0, S_game_rows_At v1, uint8_t v2, tn_arr * v3) {
S_view_fields_Block * v4;
tn_arr * v5;
int32_t v6;
S_game_rows_At v7;
S_sprite_file_SpriteClip v8;
S_view_fields_Block * v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_view_fields_Block * t_1 = f_open_view_fields(v0, v1);
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 97,99,116,105,111,110,115,0 } };
S_view_fields_Block * t_3 = f_below_view_fields(t_1, ((tn_str *)&s_2));
v4 = t_3;
tn_arr * t_4 = f__clip_names();
v5 = t_4;
int32_t t_5 = v5->len;
int32_t t_6 = t_5;
int64_t l_7 = v5->len; void *d_7 = (void *)v5->p;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->p;
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_6; v6++) { tn_release(m_9); tn_del_round(dr_10);
tn_str * t_11 = ((tn_str * *)d_7)[(int64_t)v6];
S_game_rows_At t_12 = f_part_view_fields(v4, t_11);
v7 = t_12;
v8 = ((S_sprite_file_SpriteClip){ .f0 = 0, .f1 = 1, .f2 = (8.0f), .f3 = 1, .f4 = 0 });
int32_t t_13 = f_kind_of_game_rows(v0, v7);
if ((t_13 == 4)) {
S_game_rows_At t_14 = f_item_view_fields(v0, v7, 0);
int64_t t_15 = f_whole_view_fields(v0, t_14, INT64_C(0));
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 16978542746, t_15, 4);
v8.f0 = ((int32_t)t_15);
S_game_rows_At t_16 = f_item_view_fields(v0, v7, 1);
int64_t t_17 = f_whole_view_fields(v0, t_16, INT64_C(1));
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 16978542747, t_17, 4);
v8.f1 = ((int32_t)t_17);
S_game_rows_At t_18 = f_item_view_fields(v0, v7, 2);
float t_19 = f_exact_view_fields(v0, t_18, v2, (8.0f));
v8.f2 = t_19;
v8.f4 = 1;
} else {
uint8_t t_20 = f_is_object_view_fields(v0, v7);
if (t_20) {
S_view_fields_Block * t_21 = f_open_view_fields(v0, v7);
v9 = t_21;
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 115,116,97,114,116,0 } };
S_game_rows_At t_23 = f_part_view_fields(v9, ((tn_str *)&s_22));
int64_t t_24 = f_whole_view_fields(v0, t_23, INT64_C(0));
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 16978542752, t_24, 4);
v8.f0 = ((int32_t)t_24);
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 99,111,117,110,116,0 } };
S_game_rows_At t_26 = f_part_view_fields(v9, ((tn_str *)&s_25));
int64_t t_27 = f_whole_view_fields(v0, t_26, INT64_C(1));
if (__builtin_expect((int32_t)t_27 != t_27, 0)) tn_panic(17, 16978542753, t_27, 4);
v8.f1 = ((int32_t)t_27);
static const struct { int32_t len; char d[4]; } s_28 = { 3, { 102,112,115,0 } };
S_game_rows_At t_29 = f_part_view_fields(v9, ((tn_str *)&s_28));
float t_30 = f_exact_view_fields(v0, t_29, v2, (8.0f));
v8.f2 = t_30;
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 108,111,111,112,0 } };
uint8_t t_32 = f_flag_view_fields(v9, ((tn_str *)&s_31), 1);
int32_t t_33 = f__on_sprite_file(t_32);
v8.f3 = t_33;
v8.f4 = 1;
}
}
if ((v6 == 5)) {
v8.f3 = 0;
}
int32_t t_34 = v8.f1;
int32_t t_35 = t_34 > 1 ? t_34 : 1;
v8.f1 = t_35;
int64_t t_36 = (int64_t)v6;
((S_sprite_file_SpriteClip *)d_8)[t_36] = v8;
}
} else {
for (v6 = 0; v6 < t_6; v6++) { tn_release(m_9); tn_del_round(dr_10);
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_7, 0)) tn_panic(1, 16978542743, t_37, l_7);
tn_str * t_38 = ((tn_str * *)d_7)[t_37];
S_game_rows_At t_39 = f_part_view_fields(v4, t_38);
v7 = t_39;
v8 = ((S_sprite_file_SpriteClip){ .f0 = 0, .f1 = 1, .f2 = (8.0f), .f3 = 1, .f4 = 0 });
int32_t t_40 = f_kind_of_game_rows(v0, v7);
if ((t_40 == 4)) {
S_game_rows_At t_41 = f_item_view_fields(v0, v7, 0);
int64_t t_42 = f_whole_view_fields(v0, t_41, INT64_C(0));
if (__builtin_expect((int32_t)t_42 != t_42, 0)) tn_panic(17, 16978542746, t_42, 4);
v8.f0 = ((int32_t)t_42);
S_game_rows_At t_43 = f_item_view_fields(v0, v7, 1);
int64_t t_44 = f_whole_view_fields(v0, t_43, INT64_C(1));
if (__builtin_expect((int32_t)t_44 != t_44, 0)) tn_panic(17, 16978542747, t_44, 4);
v8.f1 = ((int32_t)t_44);
S_game_rows_At t_45 = f_item_view_fields(v0, v7, 2);
float t_46 = f_exact_view_fields(v0, t_45, v2, (8.0f));
v8.f2 = t_46;
v8.f4 = 1;
} else {
uint8_t t_47 = f_is_object_view_fields(v0, v7);
if (t_47) {
S_view_fields_Block * t_48 = f_open_view_fields(v0, v7);
v9 = t_48;
static const struct { int32_t len; char d[6]; } s_49 = { 5, { 115,116,97,114,116,0 } };
S_game_rows_At t_50 = f_part_view_fields(v9, ((tn_str *)&s_49));
int64_t t_51 = f_whole_view_fields(v0, t_50, INT64_C(0));
if (__builtin_expect((int32_t)t_51 != t_51, 0)) tn_panic(17, 16978542752, t_51, 4);
v8.f0 = ((int32_t)t_51);
static const struct { int32_t len; char d[6]; } s_52 = { 5, { 99,111,117,110,116,0 } };
S_game_rows_At t_53 = f_part_view_fields(v9, ((tn_str *)&s_52));
int64_t t_54 = f_whole_view_fields(v0, t_53, INT64_C(1));
if (__builtin_expect((int32_t)t_54 != t_54, 0)) tn_panic(17, 16978542753, t_54, 4);
v8.f1 = ((int32_t)t_54);
static const struct { int32_t len; char d[4]; } s_55 = { 3, { 102,112,115,0 } };
S_game_rows_At t_56 = f_part_view_fields(v9, ((tn_str *)&s_55));
float t_57 = f_exact_view_fields(v0, t_56, v2, (8.0f));
v8.f2 = t_57;
static const struct { int32_t len; char d[5]; } s_58 = { 4, { 108,111,111,112,0 } };
uint8_t t_59 = f_flag_view_fields(v9, ((tn_str *)&s_58), 1);
int32_t t_60 = f__on_sprite_file(t_59);
v8.f3 = t_60;
v8.f4 = 1;
}
}
if ((v6 == 5)) {
v8.f3 = 0;
}
int32_t t_61 = v8.f1;
int32_t t_62 = t_61 > 1 ? t_61 : 1;
v8.f1 = t_62;
int64_t t_63 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_8, 0)) tn_panic(1, 16978542760, t_63, l_8);
((S_sprite_file_SpriteClip *)d_8)[t_63] = v8;
}
tn_release(m_9); tn_del_round(dr_10);
}
 tn_del_out(dr_10);
int64_t t_64 = (int64_t)0;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v3->len, 0)) tn_panic(1, 16978542762, t_64, v3->len);
int32_t t_65 = ((S_sprite_file_SpriteClip *)v3->p)[t_64].f4;
if ((t_65 == 0)) {
int64_t t_66 = (int64_t)0;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v3->len, 0)) tn_panic(1, 16978542762, t_66, v3->len);
((S_sprite_file_SpriteClip *)v3->p)[t_66] = ((S_sprite_file_SpriteClip){ .f0 = 0, .f1 = 1, .f2 = (0.0f), .f3 = 1, .f4 = 1 });
}
}
static inline float f_atan2f_sprite_lay(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_acosf_sprite_lay(float v0) { return x_acosf(v0); }
static inline float f_cosf_sprite_lay(float v0) { return x_cosf(v0); }
static inline float f_sinf_sprite_lay(float v0) { return x_sinf(v0); }
static inline int64_t f_llroundf_sprite_lay(float v0) { return x_llroundf(v0); }
static inline S_vec3 f__unit_sprite_lay(S_vec3 v0) {
float v1;
float t_1 = f_shader_fn_dot_vec3_vec3(v0, v0);
float t_2 = sqrtf(t_1);
v1 = t_2;
S_vec3 t_3;
uint8_t t_4 = (v1 > (1e-8f));
switch (t_4) {
case INT64_C(1):
{
S_vec3 t_5 = f_shader_mul_vec3_float(v0, ((1.0f) / v1));
t_3 = t_5;
break;
}
default: {
S_vec3 t_6 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
t_3 = t_6;
break;
}
}
return t_3;
}
static inline S_vec3 f_caster(S_vec3 v0, S_vec3 v1, S_vec3 v2) {
S_vec3 v3;
float v4;
S_vec3 v5;
float v6;
float v7;
S_vec3 v8;
float v9;
float v10;
float v11;
float v12;
float v13;
S_vec3 v14;
float t_1 = v2.f0;
float t_2 = v2.f2;
S_vec3 t_3 = f_shader_new_vec3_float_float_float(t_1, (0.0f), t_2);
v3 = t_3;
float t_4 = f_shader_fn_dot_vec3_vec3(v3, v3);
float t_5 = sqrtf(t_4);
v4 = t_5;
if ((v4 < (0.001f))) {
return v0;
}
S_vec3 t_6 = f_shader_mul_vec3_float(v3, ((1.0f) / v4));
v5 = t_6;
float t_7 = f_shader_fn_dot_vec3_vec3(v1, v5);
v6 = t_7;
float t_8;
uint8_t t_9 = ((uint8_t)tn_lt_f32(v6, (0.0f)));
switch (t_9) {
case INT64_C(1):
{
t_8 = (-1.0f);
break;
}
default: {
t_8 = (1.0f);
break;
}
}
v7 = t_8;
S_vec3 t_10 = f_shader_mul_vec3_float(v1, v7);
v8 = t_10;
v9 = (v6 * v7);
float t_11 = tn_max_f32(v9, (-1.0f));
float t_12 = tn_min_f32(t_11, (1.0f));
float t_13 = f_acosf_sprite_lay(t_12);
v10 = t_13;
if ((v10 <= (0.96f))) {
return v0;
}
float t_14;
S_vec3 t_15 = f_shader_fn_cross_vec3_vec3(v8, v5);
float t_16 = t_15.f1;
uint8_t t_17 = (t_16 >= (0.0f));
switch (t_17) {
case INT64_C(1):
{
t_14 = (v10 - (0.96f));
break;
}
default: {
t_14 = (- (v10 - (0.96f)));
break;
}
}
v11 = t_14;
float t_18 = f_cosf_sprite_lay(v11);
v12 = t_18;
float t_19 = f_sinf_sprite_lay(v11);
v13 = t_19;
float t_20 = v8.f0;
float t_21 = v8.f2;
float t_22 = v8.f0;
float t_23 = v8.f2;
S_vec3 t_24 = f_shader_new_vec3_float_float_float(((t_20 * v12) + (t_21 * v13)), (0.0f), (((- t_22) * v13) + (t_23 * v12)));
v14 = t_24;
float t_25 = f_shader_fn_dot_vec3_vec3(v14, v5);
if (((uint8_t)tn_lt_f32(t_25, v9))) {
float t_26 = v8.f0;
float t_27 = v8.f2;
float t_28 = v8.f0;
float t_29 = v8.f2;
S_vec3 t_30 = f_shader_new_vec3_float_float_float(((t_26 * v12) - (t_27 * v13)), (0.0f), ((t_28 * v13) + (t_29 * v12)));
v14 = t_30;
}
S_vec3 t_31 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec3 t_32 = f_shader_mul_vec3_float(v14, v7);
S_vec3 t_33 = f_shader_fn_cross_vec3_vec3(t_31, t_32);
return t_33;
}
static inline S_sprite_lay_SpriteEye f_eye_sprite_lay(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, float v4, int32_t v5, int32_t v6) {
S_vec3 v7;
S_vec3 v8;
S_vec3 v9;
S_vec3 t_1 = f_shader_sub_vec3_vec3(v1, v0);
S_vec3 t_2 = f__unit_sprite_lay(t_1);
v7 = t_2;
float t_3 = f_cosf_sprite_lay(v3);
float t_4 = f_sinf_sprite_lay(v3);
S_vec3 t_5 = f_shader_new_vec3_float_float_float(t_3, (0.0f), (- t_4));
v8 = t_5;
float t_6 = f_sinf_sprite_lay(v3);
float t_7 = f_cosf_sprite_lay(v3);
S_vec3 t_8 = f_shader_new_vec3_float_float_float(t_6, (0.0f), t_7);
v9 = t_8;
S_vec3 t_9 = f_shader_fn_cross_vec3_vec3(v8, v7);
S_vec3 t_10 = f_caster(v8, v9, v2);
S_sprite_lay_SpriteEye t_11 = (S_sprite_lay_SpriteEye){ .f0 = v8, .f1 = t_9, .f2 = v7, .f3 = v8, .f4 = v9, .f5 = t_10, .f6 = v4, .f7 = v5, .f8 = v6 };
return t_11;
}
static inline int32_t f_facing_sprite_lay(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2) {
int32_t v3;
float v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t t_1 = v0.f2;
v3 = t_1;
if ((v3 <= 1)) {
return 0;
}
S_vec3 t_2 = v1.f4;
float t_3 = f_shader_fn_dot_vec3_vec3(v2, t_2);
S_vec3 t_4 = v1.f3;
float t_5 = f_shader_fn_dot_vec3_vec3(v2, t_4);
float t_6 = f_atan2f_sprite_lay(t_3, t_5);
v4 = t_6;
int64_t t_7 = f_llroundf_sprite_lay((v4 / ((6.2831855f) / ((float)v3))));
int64_t t_8 = ((int64_t)v3);
int64_t t_9 = ((t_7 % t_8) + ((int64_t)v3));
int64_t t_10 = ((int64_t)v3);
v5 = ((int32_t)(t_9 % t_10));
int32_t t_11 = v0.f13;
if ((t_11 == 0)) {
return v5;
}
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(3, v3, &t_12), 0)) tn_panic(217, 16995319923, 0, 0);
v6 = (t_12 / 4);
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v5, v6, &t_13), 0)) tn_panic(217, 16995319924, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow((t_13 % v3), v3, &t_14), 0)) tn_panic(217, 16995319924, 0, 0);
v7 = (t_14 % v3);
if ((v7 <= (v3 / 2))) {
return v7;
}
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow((v3 / 2), v5, &t_15), 0)) tn_panic(217, 16995319926, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow((t_15 % v3), v3, &t_16), 0)) tn_panic(217, 16995319926, 0, 0);
v8 = (t_16 % v3);
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v8, v6, &t_17), 0)) tn_panic(217, 16995319927, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow((t_17 % v3), v3, &t_18), 0)) tn_panic(217, 16995319927, 0, 0);
return ((-1) - (t_18 % v3));
}
static inline S_sprite_lay_SpriteCell f_cell_sprite_lay(S_sprite_file_SpriteForm v0, S_sprite_file_SpriteClip v1, S_sprite_lay_SpriteEye v2, S_vec3 v3, double v4, int32_t v5, int32_t v6) {
int32_t v7;
int64_t v8;
int32_t v9;
float v10;
float v11;
float v12;
float v13;
v7 = 0;
float t_1 = v1.f2;
if (((uint8_t)tn_lt_f32((0.0f), t_1))) {
float t_2 = v1.f2;
double t_3 = floor((v4 * ((double)t_2)));
int64_t t_4 = tn_f2i(t_3);
v8 = t_4;
int64_t t_5;
int32_t t_6 = v1.f3;
uint8_t t_7 = (t_6 != 0);
switch (t_7) {
case INT64_C(1):
{
int32_t t_8 = v1.f1;
int64_t t_9 = ((int64_t)t_8);
if (__builtin_expect(t_9 == 0, 0)) tn_panic(2, 16995319934, 0, 0);
if (__builtin_expect(t_9 == -1 && v8 == INT64_MIN, 0)) tn_panic(3, 16995319934, 0, 0);
int32_t t_10 = v1.f1;
int32_t t_11 = v1.f1;
int64_t t_12 = ((v8 % t_9) + ((int64_t)t_10));
int64_t t_13 = ((int64_t)t_11);
if (__builtin_expect(t_13 == 0, 0)) tn_panic(2, 16995319934, 0, 0);
t_5 = (t_12 % t_13);
break;
}
default: {
int64_t t_14 = INT64_C(0);
int64_t t_15 = t_14 > v8 ? t_14 : v8;
int32_t t_16 = v1.f1;
int64_t t_17 = ((int64_t)(((int64_t)t_16) - INT64_C(1)));
int64_t t_18 = t_17 < t_15 ? t_17 : t_15;
t_5 = t_18;
break;
}
}
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16995319934, t_5, 4);
v7 = ((int32_t)t_5);
}
int32_t t_19 = f_facing_sprite_lay(v0, v2, v3);
v9 = t_19;
int32_t t_20 = v0.f0;
v10 = (((float)t_20) / ((float)v5));
int32_t t_21 = v0.f1;
v11 = (((float)t_21) / ((float)v6));
int32_t t_22 = v1.f0;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v7, &t_23), 0)) tn_panic(217, 16995319939, 0, 0);
v12 = (((float)t_23) * v10);
int32_t t_24;
uint8_t t_25 = (v9 < 0);
switch (t_25) {
case INT64_C(1):
{
t_24 = ((-1) - v9);
break;
}
default: {
t_24 = v9;
break;
}
}
v13 = (((float)t_24) * v11);
S_sprite_lay_SpriteCell t_26;
uint8_t t_27 = (v9 < 0);
switch (t_27) {
case INT64_C(1):
{
t_26 = ((S_sprite_lay_SpriteCell){ .f0 = (v12 + v10), .f1 = v13, .f2 = v12, .f3 = (v13 + v11), .f4 = 1 });
break;
}
default: {
t_26 = ((S_sprite_lay_SpriteCell){ .f0 = v12, .f1 = v13, .f2 = (v12 + v10), .f3 = (v13 + v11), .f4 = 0 });
break;
}
}
return t_26;
}
static inline S_sprite_lay_SpriteCorners f_corners_sprite_lay(S_sprite_file_SpriteForm v0, S_sprite_lay_SpriteEye v1, S_vec3 v2, tn_arr * v3) {
float v4;
float v5;
float v6;
float v7;
S_vec3 v8;
S_vec3 v9;
S_vec3 v10;
S_vec3 v11;
S_vec3 v12;
S_vec3 v13;
int32_t t_1 = v3->len;
if ((t_1 >= 16)) {
float t_2 = v0.f4;
float t_3 = v0.f6;
v4 = ((- t_2) * t_3);
float t_4 = v0.f4;
float t_5 = v0.f6;
v5 = (((1.0f) - t_4) * t_5);
float t_6 = v0.f5;
float t_7 = v0.f7;
v6 = (t_6 * t_7);
float t_8 = v0.f5;
float t_9 = v0.f7;
v7 = ((t_8 - (1.0f)) * t_9);
S_vec3 t_10 = f__framed(v3, v4, v6);
S_vec3 t_11 = f__framed(v3, v5, v6);
S_vec3 t_12 = f__framed(v3, v5, v7);
S_vec3 t_13 = f__framed(v3, v4, v7);
S_vec3 t_14 = v1.f1;
float t_15 = f_shader_fn_dot_vec3_vec3(v2, t_14);
return ((S_sprite_lay_SpriteCorners){ .f0 = t_10, .f1 = t_11, .f2 = t_12, .f3 = t_13, .f4 = (- t_15) });
}
S_vec3 t_16 = v1.f0;
v8 = t_16;
S_vec3 t_17 = v1.f1;
v9 = t_17;
v10 = v2;
int32_t t_18 = v0.f3;
if ((t_18 == 1)) {
S_vec3 t_19 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
v9 = t_19;
}
int32_t t_20 = v0.f3;
if ((t_20 == 2)) {
S_vec3 t_21 = v1.f3;
v8 = t_21;
S_vec3 t_22 = v1.f4;
S_vec3 t_23 = f_shader_neg_vec3(t_22);
v9 = t_23;
float t_24 = v2.f0;
float t_25 = v2.f1;
float t_26 = f__above_sprite_lay(t_25);
float t_27 = v2.f2;
S_vec3 t_28 = f_shader_new_vec3_float_float_float(t_24, t_26, t_27);
v10 = t_28;
}
S_vec3 t_29 = v1.f3;
float t_30 = v0.f8;
S_vec3 t_31 = f_shader_mul_vec3_float(t_29, t_30);
S_vec3 t_32 = f_shader_add_vec3_vec3(v10, t_31);
S_vec3 t_33 = v1.f4;
float t_34 = v0.f9;
S_vec3 t_35 = f_shader_mul_vec3_float(t_33, t_34);
S_vec3 t_36 = f_shader_add_vec3_vec3(t_32, t_35);
S_vec3 t_37 = v1.f1;
float t_38 = v0.f11;
S_vec3 t_39 = f_shader_mul_vec3_float(t_37, t_38);
S_vec3 t_40 = f_shader_add_vec3_vec3(t_36, t_39);
v11 = t_40;
float t_41 = v0.f4;
float t_42 = v0.f6;
S_vec3 t_43 = f_shader_mul_vec3_float(v8, (t_41 * t_42));
S_vec3 t_44 = f_shader_sub_vec3_vec3(v11, t_43);
float t_45 = v0.f5;
float t_46 = v0.f7;
S_vec3 t_47 = f_shader_mul_vec3_float(v9, (t_45 * t_46));
S_vec3 t_48 = f_shader_add_vec3_vec3(t_44, t_47);
S_vec3 t_49 = v1.f2;
float t_50 = v0.f10;
S_vec3 t_51 = f_shader_mul_vec3_float(t_49, t_50);
S_vec3 t_52 = f_shader_sub_vec3_vec3(t_48, t_51);
v12 = t_52;
float t_53 = v0.f6;
S_vec3 t_54 = f_shader_mul_vec3_float(v8, t_53);
S_vec3 t_55 = f_shader_add_vec3_vec3(v12, t_54);
v13 = t_55;
float t_56 = v0.f7;
S_vec3 t_57 = f_shader_mul_vec3_float(v9, t_56);
S_vec3 t_58 = f_shader_sub_vec3_vec3(v13, t_57);
float t_59 = v0.f7;
S_vec3 t_60 = f_shader_mul_vec3_float(v9, t_59);
S_vec3 t_61 = f_shader_sub_vec3_vec3(v12, t_60);
S_vec3 t_62 = v1.f1;
float t_63 = f_shader_fn_dot_vec3_vec3(v10, t_62);
return ((S_sprite_lay_SpriteCorners){ .f0 = v12, .f1 = v13, .f2 = t_58, .f3 = t_61, .f4 = (- t_63) });
}
static inline float f__above_sprite_lay(float v0) {
return (v0 + (0.02f));
}
static inline S_vec3 f__framed(tn_arr * v0, float v1, float v2) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int64_t t_3 = (int64_t)4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
int64_t t_5 = (int64_t)8;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
int64_t t_7 = (int64_t)12;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
int64_t t_11 = (int64_t)5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
int64_t t_13 = (int64_t)9;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
int64_t t_15 = (int64_t)13;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_17, v0->len);
float t_18 = ((float *)v0->p)[t_17];
int64_t t_19 = (int64_t)6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_19, v0->len);
float t_20 = ((float *)v0->p)[t_19];
int64_t t_21 = (int64_t)10;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
int64_t t_23 = (int64_t)14;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995319978, t_23, v0->len);
float t_24 = ((float *)v0->p)[t_23];
S_vec3 t_25 = f_shader_new_vec3_float_float_float(((((t_2 * v1) + (t_4 * v2)) + (t_6 * (0.0f))) + t_8), ((((t_10 * v1) + (t_12 * v2)) + (t_14 * (0.0f))) + t_16), ((((t_18 * v1) + (t_20 * v2)) + (t_22 * (0.0f))) + t_24));
return t_25;
}
static inline S_vec3 f__inside_sprite_lay(S_sprite_lay_SpriteCorners v0, S_vec2 v1) {
S_vec3 v2;
S_vec3 v3;
S_vec3 t_1 = v0.f0;
S_vec3 t_2 = v0.f1;
S_vec3 t_3 = v0.f0;
S_vec3 t_4 = f_shader_sub_vec3_vec3(t_2, t_3);
float t_5 = v1.f0;
S_vec3 t_6 = f_shader_mul_vec3_float(t_4, t_5);
S_vec3 t_7 = f_shader_add_vec3_vec3(t_1, t_6);
v2 = t_7;
S_vec3 t_8 = v0.f3;
S_vec3 t_9 = v0.f2;
S_vec3 t_10 = v0.f3;
S_vec3 t_11 = f_shader_sub_vec3_vec3(t_9, t_10);
float t_12 = v1.f0;
S_vec3 t_13 = f_shader_mul_vec3_float(t_11, t_12);
S_vec3 t_14 = f_shader_add_vec3_vec3(t_8, t_13);
v3 = t_14;
S_vec3 t_15 = f_shader_sub_vec3_vec3(v3, v2);
float t_16 = v1.f1;
S_vec3 t_17 = f_shader_mul_vec3_float(t_15, t_16);
S_vec3 t_18 = f_shader_add_vec3_vec3(v2, t_17);
return t_18;
}
static inline int32_t f__below_sprite_lay(float v0) {
float t_1 = tn_max_f32(v0, (-1000000.0f));
float t_2 = tn_min_f32(t_1, (1000000.0f));
int32_t t_3 = f_below_view_ground(t_2);
return t_3;
}
static tn_arr * f_surface_sprite_lay(S_view_ground_Ground * v0, uint8_t v1, float v2, float v3, float v4, float v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
float v14;
float v15;
float v16;
float v17;
float v18;
float v19;
uint8_t v20;
int32_t v21;
S_vec3 v22;
S_vec3 v23;
S_vec3 v24;
S_vec3 v25;
uint8_t v26;
int32_t t_1 = v0->f0;
if ((t_1 <= 0)) {
tn_arr * t_2 = tn_arr_new(0, sizeof(S_vec3), 16995319993);
return t_2;
}
int32_t t_3 = f__below_sprite_lay(v2);
int32_t t_4 = t_3 > 0 ? t_3 : 0;
v6 = t_4;
int32_t t_5 = f__below_sprite_lay(v3);
int32_t t_6 = t_5 > 0 ? t_5 : 0;
v7 = t_6;
int32_t t_7 = v0->f0;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 16995319996, 0, 0);
int32_t t_9 = f__below_sprite_lay(v4);
int32_t t_10 = t_9 < t_8 ? t_9 : t_8;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, v6, &t_11), 0)) tn_panic(217, 16995319996, 0, 0);
v8 = (t_11 + 1);
int32_t t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 16995319997, 0, 0);
int32_t t_14 = f__below_sprite_lay(v5);
int32_t t_15 = t_14 < t_13 ? t_14 : t_13;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(t_15, v7, &t_16), 0)) tn_panic(217, 16995319997, 0, 0);
v9 = (t_16 + 1);
uint8_t t_17 = (v8 <= 0);
if (!t_17) {
t_17 = (v9 <= 0);
}
if (t_17) {
tn_arr * t_18 = tn_arr_new(0, sizeof(S_vec3), 16995319998);
return t_18;
}
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v8, v9, &t_19), 0)) tn_panic(217, 16995319999, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(t_19, 6, &t_20), 0)) tn_panic(217, 16995319999, 0, 0);
S_vec3 t_21 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
tn_arr * t_22 = f_shader_fill_vec3(t_20, t_21);
v10 = t_22;
v11 = 0;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v7, v9, &t_23), 0)) tn_panic(217, 16995320001, 0, 0);
int32_t t_24 = t_23;
int64_t l_25 = v10->len; void *d_25 = (void *)v10->p;
{
for (v12 = v7; v12 < t_24; v12++) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v6, v8, &t_26), 0)) tn_panic(217, 16995320002, 0, 0);
int32_t t_27 = t_26;
{
for (v13 = v6; v13 < t_27; v13++) {
v14 = ((float)v13);
v15 = ((float)v12);
v16 = (0.0f);
v17 = (0.0f);
v18 = (0.0f);
v19 = (0.0f);
tn_arr * t_28 = v0->f6;
int32_t t_29 = t_28->len;
v20 = (t_29 > 0);
if (v1) {
int32_t t_30 = v0->f0;
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v12, t_30, &t_31), 0)) tn_panic(217, 16995320011, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, v13, &t_32), 0)) tn_panic(217, 16995320011, 0, 0);
v21 = t_32;
tn_arr * t_33 = v0->f3;
int64_t t_34 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16995320012, t_34, t_33->len);
int32_t t_35 = ((tn_i8 *)t_33->p)[t_34];
float t_36 = v0->f7;
tn_arr * t_37 = v0->f4;
int64_t t_38 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16995320012, t_38, t_37->len);
int32_t t_39 = ((int16_t *)t_37->p)[t_38];
v16 = ((((float)t_35) * t_36) + (((float)t_39) / (16.0f)));
v17 = v16;
v18 = v16;
v19 = v16;
} else {
if (v20) {
float t_40 = f_corner_view_ground(v0, v13, v12);
v16 = t_40;
float t_41 = f_corner_view_ground(v0, (v13 + 1), v12);
v17 = t_41;
float t_42 = f_corner_view_ground(v0, v13, (v12 + 1));
v18 = t_42;
float t_43 = f_corner_view_ground(v0, (v13 + 1), (v12 + 1));
v19 = t_43;
} else {
float t_44 = f_at_corner_view_ground(v0, v13, v12, 0, 0);
v16 = t_44;
float t_45 = f_at_corner_view_ground(v0, v13, v12, 1, 0);
v17 = t_45;
float t_46 = f_at_corner_view_ground(v0, v13, v12, 0, 1);
v18 = t_46;
float t_47 = f_at_corner_view_ground(v0, v13, v12, 1, 1);
v19 = t_47;
}
}
S_vec3 t_48 = f_shader_new_vec3_float_float_float(v14, v16, v15);
v22 = t_48;
S_vec3 t_49 = f_shader_new_vec3_float_float_float((v14 + (1.0f)), v17, v15);
v23 = t_49;
S_vec3 t_50 = f_shader_new_vec3_float_float_float(v14, v18, (v15 + (1.0f)));
v24 = t_50;
S_vec3 t_51 = f_shader_new_vec3_float_float_float((v14 + (1.0f)), v19, (v15 + (1.0f)));
v25 = t_51;
uint8_t t_52 = v1;
if (!t_52) {
t_52 = v20;
}
v26 = t_52;
int64_t t_53 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_25, 0)) tn_panic(1, 16995320033, t_53, l_25);
((S_vec3 *)d_25)[t_53] = v22;
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_54), 0)) tn_panic(217, 16995320034, 0, 0);
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_25, 0)) tn_panic(1, 16995320034, t_55, l_25);
((S_vec3 *)d_25)[t_55] = v23;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_56), 0)) tn_panic(217, 16995320035, 0, 0);
int64_t t_57 = (int64_t)t_56;
S_vec3 t_58;
uint8_t t_59 = v26;
switch (t_59) {
case INT64_C(1):
{
t_58 = v25;
break;
}
default: {
t_58 = v24;
break;
}
}
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_25, 0)) tn_panic(1, 16995320035, t_57, l_25);
((S_vec3 *)d_25)[t_57] = t_58;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_60), 0)) tn_panic(217, 16995320036, 0, 0);
int64_t t_61 = (int64_t)t_60;
S_vec3 t_62;
uint8_t t_63 = v26;
switch (t_63) {
case INT64_C(1):
{
t_62 = v22;
break;
}
default: {
t_62 = v23;
break;
}
}
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_25, 0)) tn_panic(1, 16995320036, t_61, l_25);
((S_vec3 *)d_25)[t_61] = t_62;
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v11, 4, &t_64), 0)) tn_panic(217, 16995320037, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_25, 0)) tn_panic(1, 16995320037, t_65, l_25);
((S_vec3 *)d_25)[t_65] = v25;
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_66), 0)) tn_panic(217, 16995320038, 0, 0);
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_25, 0)) tn_panic(1, 16995320038, t_67, l_25);
((S_vec3 *)d_25)[t_67] = v24;
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v11, 6, &t_68), 0)) tn_panic(217, 16995320039, 0, 0);
v11 = t_68;
}

}

}

}

return v10;
}
static inline float f__height_sprite_lay(S_view_ground_Ground * v0, S_sprite_lay_SpriteEye v1, float v2, float v3) {
int32_t v4;
int32_t t_1 = v0->f0;
if ((t_1 <= 0)) {
return (0.0f);
}
int32_t t_2 = v1.f7;
if ((t_2 == 0)) {
float t_3 = f_height_view_ground(v0, v2, v3);
return t_3;
}
int32_t t_4 = f__below_sprite_lay(v3);
int32_t t_5 = 0 > t_4 ? 0 : t_4;
int32_t t_6 = v0->f1;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16995320048, 0, 0);
int32_t t_8 = t_7 < t_5 ? t_7 : t_5;
int32_t t_9 = v0->f0;
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(t_8, t_9, &t_10), 0)) tn_panic(217, 16995320048, 0, 0);
int32_t t_11 = f__below_sprite_lay(v2);
int32_t t_12 = 0 > t_11 ? 0 : t_11;
int32_t t_13 = v0->f0;
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 16995320048, 0, 0);
int32_t t_15 = t_14 < t_12 ? t_14 : t_12;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_10, t_15, &t_16), 0)) tn_panic(217, 16995320048, 0, 0);
v4 = t_16;
tn_arr * t_17 = v0->f3;
int64_t t_18 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16995320049, t_18, t_17->len);
int32_t t_19 = ((tn_i8 *)t_17->p)[t_18];
float t_20 = v1.f6;
tn_arr * t_21 = v0->f4;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16995320049, t_22, t_21->len);
int32_t t_23 = ((int16_t *)t_21->p)[t_22];
return ((((float)t_19) * t_20) + (((float)t_23) / (16.0f)));
}
static inline S_vec2 f__along_sprite_lay(S_sprite_lay__Rect v0, S_vec3 v1) {
S_vec3 v2;
float t_1 = v1.f0;
float t_2 = v0.f0.f0;
float t_3 = v1.f2;
float t_4 = v0.f0.f2;
S_vec3 t_5 = f_shader_new_vec3_float_float_float((t_1 - t_2), (0.0f), (t_3 - t_4));
v2 = t_5;
S_vec3 t_6 = v0.f1;
float t_7 = f_shader_fn_dot_vec3_vec3(v2, t_6);
S_vec3 t_8 = v0.f2;
float t_9 = f_shader_fn_dot_vec3_vec3(v2, t_8);
S_vec2 t_10 = f_shader_new_vec2_float_float(t_7, t_9);
return t_10;
}
static inline float f__left_sprite_lay(S_sprite_lay__Rect v0, int32_t v1, S_vec3 v2) {
S_vec2 v3;
S_vec2 t_1 = f__along_sprite_lay(v0, v2);
v3 = t_1;
float t_2;
int32_t t_3 = v1;
switch (t_3) {
case INT64_C(0):
{
float t_4 = v3.f0;
t_2 = t_4;
break;
}
case INT64_C(1):
{
float t_5 = v0.f3;
float t_6 = v3.f0;
t_2 = (t_5 - t_6);
break;
}
case INT64_C(2):
{
float t_7 = v3.f1;
t_2 = t_7;
break;
}
default: {
float t_8 = v0.f4;
float t_9 = v3.f1;
t_2 = (t_8 - t_9);
break;
}
}
return t_2;
}
static inline int32_t f__cut_sprite_lay(S_sprite_lay__Out * v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, S_sprite_lay__Rect v4) {
int32_t v5;
int32_t v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
S_vec3 v11;
S_vec3 v12;
float v13;
float v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f4;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16995320075, t_2, t_1->len);
((S_vec3 *)t_1->p)[t_2] = v1;
tn_arr * t_3 = v0->f4;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16995320076, t_4, t_3->len);
((S_vec3 *)t_3->p)[t_4] = v2;
tn_arr * t_5 = v0->f4;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16995320077, t_6, t_5->len);
((S_vec3 *)t_5->p)[t_6] = v3;
v5 = 3;
{
for (v6 = 0; v6 < 4; v6++) {
tn_arr * t_7;
uint8_t t_8 = ((v6 % 2) == 0);
switch (t_8) {
case INT64_C(1):
{
tn_arr * t_9 = v0->f4;
t_7 = t_9;
break;
}
default: {
tn_arr * t_10 = v0->f5;
t_7 = t_10;
break;
}
}
v7 = t_7;
tn_arr * t_11;
uint8_t t_12 = ((v6 % 2) == 0);
switch (t_12) {
case INT64_C(1):
{
tn_arr * t_13 = v0->f5;
t_11 = t_13;
break;
}
default: {
tn_arr * t_14 = v0->f4;
t_11 = t_14;
break;
}
}
v8 = t_11;
v9 = 0;
int32_t t_15 = v5;
int64_t l_16 = v7->len; void *d_16 = (void *)v7->p;
int64_t l_17 = v8->len; void *d_17 = (void *)v8->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_15, l_16) && tn_counts_in(v9, INT64_C(2), 0, t_15), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_15; v10++) {
S_vec3 t_18 = ((S_vec3 *)d_16)[(int64_t)v10];
v11 = t_18;
int32_t t_19 = (v10 + 1);
if (__builtin_expect(v5 == 0, 0)) tn_panic(2, 16995320085, 0, 0);
int64_t t_20 = (int64_t)(t_19 % v5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_16, 0)) tn_panic(1, 16995320085, t_20, l_16);
S_vec3 t_21 = ((S_vec3 *)d_16)[t_20];
v12 = t_21;
float t_22 = f__left_sprite_lay(v4, v6, v11);
v13 = t_22;
float t_23 = f__left_sprite_lay(v4, v6, v12);
v14 = t_23;
uint8_t t_24 = (v13 >= (0.0f));
if (t_24) {
t_24 = (v9 < 8);
}
if (t_24) {
int64_t t_25 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_17, 0)) tn_panic(1, 16995320089, t_25, l_17);
((S_vec3 *)d_17)[t_25] = v11;
v9 = (v9 + 1);
}
uint8_t t_26 = ((v13 >= (0.0f)) != (v14 >= (0.0f)));
if (t_26) {
t_26 = (v9 < 8);
}
if (t_26) {
int64_t t_27 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_17, 0)) tn_panic(1, 16995320093, t_27, l_17);
S_vec3 t_28 = f_shader_sub_vec3_vec3(v12, v11);
S_vec3 t_29 = f_shader_mul_vec3_float(t_28, (v13 / (v13 - v14)));
S_vec3 t_30 = f_shader_add_vec3_vec3(v11, t_29);
((S_vec3 *)d_17)[t_27] = t_30;
v9 = (v9 + 1);
}
}
} else {
for (v10 = 0; v10 < t_15; v10++) {
int64_t t_31 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_16, 0)) tn_panic(1, 16995320084, t_31, l_16);
S_vec3 t_32 = ((S_vec3 *)d_16)[t_31];
v11 = t_32;
int32_t t_33 = (v10 + 1);
if (__builtin_expect(v5 == 0, 0)) tn_panic(2, 16995320085, 0, 0);
int64_t t_34 = (int64_t)(t_33 % v5);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_16, 0)) tn_panic(1, 16995320085, t_34, l_16);
S_vec3 t_35 = ((S_vec3 *)d_16)[t_34];
v12 = t_35;
float t_36 = f__left_sprite_lay(v4, v6, v11);
v13 = t_36;
float t_37 = f__left_sprite_lay(v4, v6, v12);
v14 = t_37;
uint8_t t_38 = (v13 >= (0.0f));
if (t_38) {
t_38 = (v9 < 8);
}
if (t_38) {
int64_t t_39 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_17, 0)) tn_panic(1, 16995320089, t_39, l_17);
((S_vec3 *)d_17)[t_39] = v11;
v9 = (v9 + 1);
}
uint8_t t_40 = ((v13 >= (0.0f)) != (v14 >= (0.0f)));
if (t_40) {
t_40 = (v9 < 8);
}
if (t_40) {
int64_t t_41 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_17, 0)) tn_panic(1, 16995320093, t_41, l_17);
S_vec3 t_42 = f_shader_sub_vec3_vec3(v12, v11);
S_vec3 t_43 = f_shader_mul_vec3_float(t_42, (v13 / (v13 - v14)));
S_vec3 t_44 = f_shader_add_vec3_vec3(v11, t_43);
((S_vec3 *)d_17)[t_41] = t_44;
v9 = (v9 + 1);
}
}

}

v5 = v9;
}

}

int32_t t_45;
uint8_t t_46 = (v5 < 3);
switch (t_46) {
case INT64_C(1):
{
t_45 = 0;
break;
}
default: {
t_45 = v5;
break;
}
}
return t_45;
}
static inline int32_t f__cut_shape(S_sprite_lay__Out * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4) {
float v5;
int32_t v6;
S_vec2 v7;
S_vec2 v8;
float v9;
int32_t v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
S_vec2 v15;
S_vec2 v16;
int32_t v17;
int32_t v18;
S_vec2 v19;
S_vec2 v20;
float v21;
float v22;
float v23;
tn_arr * v24;
int32_t v25;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v5 = (0.0f);
int32_t t_1 = v4;
int64_t l_2 = v3->len; void *d_2 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_1, l_2), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_1; v6++) {
S_vec2 t_3 = ((S_vec2 *)d_2)[(int64_t)v6];
v7 = t_3;
int32_t t_4 = (v6 + 1);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16995320107, 0, 0);
int64_t t_5 = (int64_t)(t_4 % v4);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_2, 0)) tn_panic(1, 16995320107, t_5, l_2);
S_vec2 t_6 = ((S_vec2 *)d_2)[t_5];
v8 = t_6;
float t_7 = v7.f0;
float t_8 = v8.f1;
float t_9 = v8.f0;
float t_10 = v7.f1;
v5 = (v5 + ((t_7 * t_8) - (t_9 * t_10)));
}
} else {
for (v6 = 0; v6 < t_1; v6++) {
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_2, 0)) tn_panic(1, 16995320106, t_11, l_2);
S_vec2 t_12 = ((S_vec2 *)d_2)[t_11];
v7 = t_12;
int32_t t_13 = (v6 + 1);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16995320107, 0, 0);
int64_t t_14 = (int64_t)(t_13 % v4);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_2, 0)) tn_panic(1, 16995320107, t_14, l_2);
S_vec2 t_15 = ((S_vec2 *)d_2)[t_14];
v8 = t_15;
float t_16 = v7.f0;
float t_17 = v8.f1;
float t_18 = v8.f0;
float t_19 = v7.f1;
v5 = (v5 + ((t_16 * t_17) - (t_18 * t_19)));
}

}

float t_20;
uint8_t t_21 = (v5 >= (0.0f));
switch (t_21) {
case INT64_C(1):
{
t_20 = (1.0f);
break;
}
default: {
t_20 = (-1.0f);
break;
}
}
v9 = t_20;
int32_t t_22 = 40 < v2 ? 40 : v2;
v10 = t_22;
tn_arr * t_23 = v0->f6;
v11 = t_23;
tn_arr * t_24 = v0->f7;
v12 = t_24;
int32_t t_25 = v10;
int64_t l_26 = v11->len; void *d_26 = (void *)v11->p;
int64_t l_27 = v1->len; void *d_27 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_25, l_26) && tn_fits(INT64_C(0), 0, t_25, l_27), 1), 1, 1.0)) {
for (v13 = 0; v13 < t_25; v13++) {
int64_t t_28 = (int64_t)v13;
S_vec2 t_29 = ((S_vec2 *)d_27)[(int64_t)v13];
((S_vec2 *)d_26)[t_28] = t_29;
}
} else {
for (v13 = 0; v13 < t_25; v13++) {
int64_t t_30 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_26, 0)) tn_panic(1, 16995320114, t_30, l_26);
int64_t t_31 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_27, 0)) tn_panic(1, 16995320114, t_31, l_27);
S_vec2 t_32 = ((S_vec2 *)d_27)[t_31];
((S_vec2 *)d_26)[t_30] = t_32;
}

}

int32_t t_33 = v4;
int64_t l_34 = v3->len; void *d_34 = (void *)v3->p;
{
for (v14 = 0; v14 < t_33; v14++) {
if ((v10 <= 0)) {
break;
}
int64_t t_35 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_34, 0)) tn_panic(1, 16995320117, t_35, l_34);
S_vec2 t_36 = ((S_vec2 *)d_34)[t_35];
v15 = t_36;
int32_t t_37 = (v14 + 1);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16995320118, 0, 0);
int64_t t_38 = (int64_t)(t_37 % v4);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_34, 0)) tn_panic(1, 16995320118, t_38, l_34);
S_vec2 t_39 = ((S_vec2 *)d_34)[t_38];
v16 = t_39;
v17 = 0;
int32_t t_40 = v10;
int64_t l_41 = v11->len; void *d_41 = (void *)v11->p;
int64_t l_42 = v12->len; void *d_42 = (void *)v12->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_40, l_41) && tn_counts_in(v17, INT64_C(2), 0, t_40), 1), 1, 1.0)) {
for (v18 = 0; v18 < t_40; v18++) {
S_vec2 t_43 = ((S_vec2 *)d_41)[(int64_t)v18];
v19 = t_43;
int32_t t_44 = (v18 + 1);
int64_t t_45 = (int64_t)(t_44 % v10);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_41, 0)) tn_panic(1, 16995320122, t_45, l_41);
S_vec2 t_46 = ((S_vec2 *)d_41)[t_45];
v20 = t_46;
float t_47 = v16.f0;
float t_48 = v15.f0;
float t_49 = v19.f1;
float t_50 = v15.f1;
float t_51 = v16.f1;
float t_52 = v15.f1;
float t_53 = v19.f0;
float t_54 = v15.f0;
v21 = (v9 * (((t_47 - t_48) * (t_49 - t_50)) - ((t_51 - t_52) * (t_53 - t_54))));
float t_55 = v16.f0;
float t_56 = v15.f0;
float t_57 = v20.f1;
float t_58 = v15.f1;
float t_59 = v16.f1;
float t_60 = v15.f1;
float t_61 = v20.f0;
float t_62 = v15.f0;
v22 = (v9 * (((t_55 - t_56) * (t_57 - t_58)) - ((t_59 - t_60) * (t_61 - t_62))));
uint8_t t_63 = (v21 >= (0.0f));
if (t_63) {
t_63 = (v17 < 40);
}
if (t_63) {
int64_t t_64 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_42, 0)) tn_panic(1, 16995320126, t_64, l_42);
((S_vec2 *)d_42)[t_64] = v19;
v17 = (v17 + 1);
}
uint8_t t_65 = ((v21 >= (0.0f)) != (v22 >= (0.0f)));
if (t_65) {
t_65 = (v17 < 40);
}
if (t_65) {
v23 = (v21 / (v21 - v22));
int64_t t_66 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_42, 0)) tn_panic(1, 16995320131, t_66, l_42);
float t_67 = v19.f0;
float t_68 = v20.f0;
float t_69 = v19.f0;
float t_70 = v19.f1;
float t_71 = v20.f1;
float t_72 = v19.f1;
S_vec2 t_73 = f_shader_new_vec2_float_float((t_67 + ((t_68 - t_69) * v23)), (t_70 + ((t_71 - t_72) * v23)));
((S_vec2 *)d_42)[t_66] = t_73;
v17 = (v17 + 1);
}
}
} else {
for (v18 = 0; v18 < t_40; v18++) {
int64_t t_74 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_41, 0)) tn_panic(1, 16995320121, t_74, l_41);
S_vec2 t_75 = ((S_vec2 *)d_41)[t_74];
v19 = t_75;
int32_t t_76 = (v18 + 1);
int64_t t_77 = (int64_t)(t_76 % v10);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_41, 0)) tn_panic(1, 16995320122, t_77, l_41);
S_vec2 t_78 = ((S_vec2 *)d_41)[t_77];
v20 = t_78;
float t_79 = v16.f0;
float t_80 = v15.f0;
float t_81 = v19.f1;
float t_82 = v15.f1;
float t_83 = v16.f1;
float t_84 = v15.f1;
float t_85 = v19.f0;
float t_86 = v15.f0;
v21 = (v9 * (((t_79 - t_80) * (t_81 - t_82)) - ((t_83 - t_84) * (t_85 - t_86))));
float t_87 = v16.f0;
float t_88 = v15.f0;
float t_89 = v20.f1;
float t_90 = v15.f1;
float t_91 = v16.f1;
float t_92 = v15.f1;
float t_93 = v20.f0;
float t_94 = v15.f0;
v22 = (v9 * (((t_87 - t_88) * (t_89 - t_90)) - ((t_91 - t_92) * (t_93 - t_94))));
uint8_t t_95 = (v21 >= (0.0f));
if (t_95) {
t_95 = (v17 < 40);
}
if (t_95) {
int64_t t_96 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_42, 0)) tn_panic(1, 16995320126, t_96, l_42);
((S_vec2 *)d_42)[t_96] = v19;
v17 = (v17 + 1);
}
uint8_t t_97 = ((v21 >= (0.0f)) != (v22 >= (0.0f)));
if (t_97) {
t_97 = (v17 < 40);
}
if (t_97) {
v23 = (v21 / (v21 - v22));
int64_t t_98 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)l_42, 0)) tn_panic(1, 16995320131, t_98, l_42);
float t_99 = v19.f0;
float t_100 = v20.f0;
float t_101 = v19.f0;
float t_102 = v19.f1;
float t_103 = v20.f1;
float t_104 = v19.f1;
S_vec2 t_105 = f_shader_new_vec2_float_float((t_99 + ((t_100 - t_101) * v23)), (t_102 + ((t_103 - t_104) * v23)));
((S_vec2 *)d_42)[t_98] = t_105;
v17 = (v17 + 1);
}
}

}

v10 = v17;
v24 = v11;
v11 = v12;
v12 = v24;
}

}

if (((v4 % 2) == 1)) {
int32_t t_106 = v10;
int64_t l_107 = v11->len; void *d_107 = (void *)v11->p;
tn_arr *r_108 = v0->f6; int64_t l_108 = r_108 ? r_108->len : 0; void *d_108 = r_108 ? r_108->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_106, l_108) && tn_fits(INT64_C(0), 0, t_106, l_107), 1), 1, 1.0)) {
for (v25 = 0; v25 < t_106; v25++) {
int64_t t_109 = (int64_t)v25;
S_vec2 t_110 = ((S_vec2 *)d_107)[(int64_t)v25];
((S_vec2 *)d_108)[t_109] = t_110;
}
} else {
for (v25 = 0; v25 < t_106; v25++) {
tn_arr * t_111 = v0->f6;
int64_t t_112 = (int64_t)v25;
int64_t t_113 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)l_107, 0)) tn_panic(1, 16995320140, t_113, l_107);
S_vec2 t_114 = ((S_vec2 *)d_107)[t_113];
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_111->len, 0)) tn_panic(1, 16995320140, t_112, t_111->len);
((S_vec2 *)t_111->p)[t_112] = t_114;
}

}

}
return v10;
}
static inline void f__spot_sprite_lay(S_sprite_lay__Out * v0, S_vec3 v1, float v2, float v3, int32_t v4, int32_t v5, S_vec3 v6, float v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
if ((t_1 < t_3)) {
tn_arr * t_4 = v0->f0;
int32_t t_5 = v0->f2;
int64_t t_6 = (int64_t)t_5;
float t_7 = v1.f0;
float t_8 = v1.f1;
float t_9 = v1.f2;
float t_10 = v6.f0;
float t_11 = v6.f1;
float t_12 = v6.f2;
S_sprite_lay_SpriteSpot t_13 = (S_sprite_lay_SpriteSpot){ .f0 = t_7, .f1 = t_8, .f2 = t_9, .f3 = v2, .f4 = v3, .f5 = (((int64_t)((int64_t)v4)) & INT64_C(4294967295)), .f6 = (((int64_t)((int64_t)v5)) & INT64_C(4294967295)), .f7 = t_10, .f8 = t_11, .f9 = t_12, .f10 = v7 };
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16995320148, t_6, t_4->len);
((S_sprite_lay_SpriteSpot *)t_4->p)[t_6] = t_13;
}
int32_t t_14 = v0->f2;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 16995320150, 0, 0);
v0->f2 = t_15;
}
static inline void f__piece_sprite_lay(S_sprite_lay__Out * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, float v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f3;
tn_arr * t_2 = v0->f1;
int32_t t_3 = t_2->len;
if ((t_1 < t_3)) {
tn_arr * t_4 = v0->f1;
int32_t t_5 = v0->f3;
int64_t t_6 = (int64_t)t_5;
int32_t t_7 = v0->f2;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, v2, &t_8), 0)) tn_panic(217, 16995320155, 0, 0);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16995320155, t_6, t_4->len);
((S_sprite_lay_LaidPiece *)t_4->p)[t_6] = ((S_sprite_lay_LaidPiece){ .f0 = v1, .f1 = v2, .f2 = t_8, .f3 = v3, .f4 = v4, .f5 = v5 });
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 16995320156, 0, 0);
v0->f3 = t_10;
}
static inline S_vec2 f__sheet_sprite_lay(tn_arr * v0, S_vec2 v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320169, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
float t_3 = v1.f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320169, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
float t_6 = v1.f1;
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320169, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320169, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
float t_11 = v1.f0;
int64_t t_12 = (int64_t)4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320169, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
float t_14 = v1.f1;
int64_t t_15 = (int64_t)5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320169, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
S_vec2 t_17 = f_shader_new_vec2_float_float((((t_2 * t_3) + (t_5 * t_6)) + t_8), (((t_10 * t_11) + (t_13 * t_14)) + t_16));
return t_17;
}
static inline S_vec2 f__on_page(S_sprite_lay__Paint * v0, float v1, float v2) {
float t_1 = v0->f7.f0;
float t_2 = v0->f7.f2;
float t_3 = v0->f7.f0;
float t_4 = v0->f6.f0;
float t_5 = v0->f6.f2;
float t_6 = v0->f6.f0;
float t_7 = v0->f7.f1;
float t_8 = v0->f7.f3;
float t_9 = v0->f7.f1;
float t_10 = v0->f6.f1;
float t_11 = v0->f6.f3;
float t_12 = v0->f6.f1;
S_vec2 t_13 = f_shader_new_vec2_float_float((t_1 + ((t_2 - t_3) * (t_4 + ((t_5 - t_6) * v1)))), (t_7 + ((t_8 - t_9) * (t_10 + ((t_11 - t_12) * v2)))));
return t_13;
}
static void f__paint_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Paint * v1, S_sprite_lay__Rect v2, S_vec3 v3) {
S_vec2 v4;
S_vec2 v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec2 t_1 = f__along_sprite_lay(v2, v3);
v4 = t_1;
float t_2 = v4.f0;
float t_3 = v2.f3;
float t_4 = v4.f1;
float t_5 = v2.f4;
S_vec2 t_6 = f__on_page(v1, (t_2 / t_3), (t_4 / t_5));
v5 = t_6;
float t_7 = v5.f0;
float t_8 = v5.f1;
int32_t t_9 = v1->f3;
int32_t t_10 = v1->f4;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, v3, t_7, t_8, t_9, t_10, v3, (0.0f));
}
static void f__paint_shape(S_sprite_lay__Out * v0, S_sprite_lay__Paint * v1, S_vec3 v2, S_vec2 v3) {
S_vec2 v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f10;
S_vec2 t_2 = f__sheet_sprite_lay(t_1, v3);
v4 = t_2;
float t_3 = v4.f0;
float t_4 = v4.f1;
int32_t t_5 = v1->f3;
int32_t t_6 = v1->f4;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, v2, t_3, t_4, t_5, t_6, v2, (0.0f));
}
static inline float f__plane_sprite_lay(S_vec3 v0, S_vec3 v1, float v2, float v3) {
float t_1 = v0.f1;
float t_2 = v1.f0;
float t_3 = v0.f0;
float t_4 = v1.f2;
float t_5 = v0.f2;
float t_6 = v1.f1;
return (t_1 - (((t_2 * (v2 - t_3)) + (t_4 * (v3 - t_5))) / t_6));
}
static inline S_vec3 f__place_sprite_lay(S_sprite_lay__Rect v0, S_vec2 v1) {
S_vec3 t_1 = v0.f0;
S_vec3 t_2 = v0.f1;
float t_3 = v0.f3;
float t_4 = v1.f0;
S_vec3 t_5 = f_shader_mul_vec3_float(t_2, (t_3 * t_4));
S_vec3 t_6 = f_shader_add_vec3_vec3(t_1, t_5);
S_vec3 t_7 = v0.f2;
float t_8 = v0.f4;
float t_9 = v1.f1;
S_vec3 t_10 = f_shader_mul_vec3_float(t_7, (t_8 * t_9));
S_vec3 t_11 = f_shader_add_vec3_vec3(t_6, t_10);
return t_11;
}
static void f__on_ground_sprite_lay(S_sprite_lay__Out * v0, S_view_ground_Ground * v1, S_sprite_lay_SpriteEye v2, S_sprite_lay__Rect v3, S_sprite_lay__Paint * v4) {
S_vec3 v5;
S_vec3 v6;
S_vec3 v7;
float v8;
float v9;
float v10;
float v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
S_vec3 v15;
S_vec3 v16;
uint8_t v17;
float v18;
int32_t v19;
int32_t v20;
int32_t v21;
S_vec3 v22;
int32_t v23;
S_vec3 v24;
tn_arr * v25;
int32_t v26;
S_vec3 v27;
S_vec3 v28;
int32_t v29;
int32_t v30;
int32_t v31;
int32_t v32;
S_vec2 v33;
int32_t v34;
int32_t v35;
int32_t v36;
S_vec3 v37;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v3.f3;
uint8_t t_2 = (t_1 <= (0.0f));
if (!t_2) {
float t_3 = v3.f4;
t_2 = (t_3 <= (0.0f));
}
if (t_2) {
return;
}
S_vec3 t_4 = v3.f0;
S_vec3 t_5 = v3.f1;
float t_6 = v3.f3;
S_vec3 t_7 = f_shader_mul_vec3_float(t_5, t_6);
S_vec3 t_8 = f_shader_add_vec3_vec3(t_4, t_7);
v5 = t_8;
S_vec3 t_9 = v3.f2;
float t_10 = v3.f4;
S_vec3 t_11 = f_shader_mul_vec3_float(t_9, t_10);
S_vec3 t_12 = f_shader_add_vec3_vec3(v5, t_11);
v6 = t_12;
S_vec3 t_13 = v3.f0;
S_vec3 t_14 = v3.f2;
float t_15 = v3.f4;
S_vec3 t_16 = f_shader_mul_vec3_float(t_14, t_15);
S_vec3 t_17 = f_shader_add_vec3_vec3(t_13, t_16);
v7 = t_17;
int32_t t_18 = v1->f0;
if ((t_18 < 0)) {
S_vec3 t_19 = v3.f0;
S_vec3 t_20 = f__raised_sprite_lay(t_19);
S_vec3 t_21 = f__raised_sprite_lay(v5);
S_vec3 t_22 = f__raised_sprite_lay(v6);
S_vec3 t_23 = f__raised_sprite_lay(v7);
float t_24 = v4->f5;
tn_ks = ks; tn_ksd = 0;
f__flat_sprite_lay(v0, ((S_sprite_lay_SpriteCorners){ .f0 = t_20, .f1 = t_21, .f2 = t_22, .f3 = t_23, .f4 = t_24 }), v4);
return;
}
float t_25 = v3.f0.f0;
float t_26 = v5.f0;
float t_27 = tn_min_f32(t_25, t_26);
float t_28 = v6.f0;
float t_29 = v7.f0;
float t_30 = tn_min_f32(t_28, t_29);
float t_31 = tn_min_f32(t_27, t_30);
v8 = t_31;
float t_32 = v3.f0.f0;
float t_33 = v5.f0;
float t_34 = tn_max_f32(t_32, t_33);
float t_35 = v6.f0;
float t_36 = v7.f0;
float t_37 = tn_max_f32(t_35, t_36);
float t_38 = tn_max_f32(t_34, t_37);
v9 = t_38;
float t_39 = v3.f0.f2;
float t_40 = v5.f2;
float t_41 = tn_min_f32(t_39, t_40);
float t_42 = v6.f2;
float t_43 = v7.f2;
float t_44 = tn_min_f32(t_42, t_43);
float t_45 = tn_min_f32(t_41, t_44);
v10 = t_45;
float t_46 = v3.f0.f2;
float t_47 = v5.f2;
float t_48 = tn_max_f32(t_46, t_47);
float t_49 = v6.f2;
float t_50 = v7.f2;
float t_51 = tn_max_f32(t_49, t_50);
float t_52 = tn_max_f32(t_48, t_51);
v11 = t_52;
int32_t t_53 = v2.f7;
tn_arr * t_54 = f_surface_sprite_lay(v1, (t_53 != 0), v8, v10, v9, v11);
v12 = t_54;
tn_arr * t_55 = v4->f9;
int32_t t_56 = t_55->len;
v13 = t_56;
uint8_t t_57 = v4->f8;
uint8_t t_58 = t_57;
if (t_58) {
t_58 = (v13 < 3);
}
uint8_t t_59 = t_58;
if (!t_59) {
int32_t t_60 = v12->len;
t_59 = (t_60 < 3);
}
if (t_59) {
return;
}
int32_t t_61 = v4->f2;
v14 = (t_61 | 2);
int64_t t_62 = (int64_t)0;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v12->len, 0)) tn_panic(1, 16995320208, t_62, v12->len);
S_vec3 t_63 = ((S_vec3 *)v12->p)[t_62];
v15 = t_63;
int64_t t_64 = (int64_t)1;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v12->len, 0)) tn_panic(1, 16995320209, t_64, v12->len);
S_vec3 t_65 = ((S_vec3 *)v12->p)[t_64];
S_vec3 t_66 = f_shader_sub_vec3_vec3(t_65, v15);
int64_t t_67 = (int64_t)2;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v12->len, 0)) tn_panic(1, 16995320209, t_67, v12->len);
S_vec3 t_68 = ((S_vec3 *)v12->p)[t_67];
S_vec3 t_69 = f_shader_sub_vec3_vec3(t_68, v15);
S_vec3 t_70 = f_shader_fn_cross_vec3_vec3(t_66, t_69);
v16 = t_70;
float t_71 = v16.f1;
float t_72 = fabsf(t_71);
v17 = (t_72 > (1e-6f));
if (v17) {
float t_73 = v16.f1;
float t_74 = fabsf(t_73);
v18 = ((1e-5f) * t_74);
int32_t t_75 = v12->len;
int32_t t_76 = t_75;
int64_t l_77 = v12->len; void *d_77 = (void *)v12->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 3, t_76, l_77), 1), 1, 1.0)) {
for (v19 = 3; v19 < t_76; v19++) {
S_vec3 t_78 = ((S_vec3 *)d_77)[(int64_t)v19];
S_vec3 t_79 = f_shader_sub_vec3_vec3(t_78, v15);
float t_80 = f_shader_fn_dot_vec3_vec3(t_79, v16);
float t_81 = fabsf(t_80);
if ((!(t_81 <= v18))) {
v17 = 0;
break;
}
}
} else {
for (v19 = 3; v19 < t_76; v19++) {
int64_t t_82 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_77, 0)) tn_panic(1, 16995320214, t_82, l_77);
S_vec3 t_83 = ((S_vec3 *)d_77)[t_82];
S_vec3 t_84 = f_shader_sub_vec3_vec3(t_83, v15);
float t_85 = f_shader_fn_dot_vec3_vec3(t_84, v16);
float t_86 = fabsf(t_85);
if ((!(t_86 <= v18))) {
v17 = 0;
break;
}
}

}

}
if (v17) {
int32_t t_87 = v0->f2;
v20 = t_87;
uint8_t t_88 = v4->f8;
if (t_88) {
int32_t t_89 = v13;
{
for (v21 = 0; v21 < t_89; v21++) {
tn_arr * t_90 = v4->f9;
int64_t t_91 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 16995320224, t_91, t_90->len);
S_vec2 t_92 = ((S_vec2 *)t_90->p)[t_91];
S_vec3 t_93 = f__place_sprite_lay(v3, t_92);
v22 = t_93;
float t_94 = v22.f0;
float t_95 = v22.f0;
float t_96 = v22.f2;
float t_97 = f__plane_sprite_lay(v15, v16, t_95, t_96);
float t_98 = v22.f2;
S_vec3 t_99 = f_shader_new_vec3_float_float_float(t_94, t_97, t_98);
tn_arr * t_100 = v4->f9;
int64_t t_101 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16995320225, t_101, t_100->len);
S_vec2 t_102 = ((S_vec2 *)t_100->p)[t_101];
tn_ks = ks; tn_ksd = 0;
f__paint_shape(v0, v4, t_99, t_102);
}

}

} else {
{
for (v23 = 0; v23 < 4; v23++) {
S_vec3 t_103;
uint8_t t_104 = (v23 == 0);
switch (t_104) {
case INT64_C(1):
{
S_vec3 t_105 = v3.f0;
t_103 = t_105;
break;
}
default: {
S_vec3 t_106;
uint8_t t_107 = (v23 == 1);
switch (t_107) {
case INT64_C(1):
{
t_106 = v5;
break;
}
default: {
S_vec3 t_108;
uint8_t t_109 = (v23 == 2);
switch (t_109) {
case INT64_C(1):
{
t_108 = v6;
break;
}
default: {
t_108 = v7;
break;
}
}
t_106 = t_108;
break;
}
}
t_103 = t_106;
break;
}
}
v24 = t_103;
float t_110 = v24.f0;
float t_111 = v24.f0;
float t_112 = v24.f2;
float t_113 = f__plane_sprite_lay(v15, v16, t_111, t_112);
float t_114 = v24.f2;
S_vec3 t_115 = f_shader_new_vec3_float_float_float(t_110, t_113, t_114);
tn_ks = ks; tn_ksd = 0;
f__paint_sprite_lay(v0, v4, v3, t_115);
}

}

}
int32_t t_116 = v4->f0;
int32_t t_117 = v4->f1;
float t_118 = v4->f5;
tn_ks = ks; tn_ksd = 0;
f__piece_sprite_lay(v0, t_116, v20, t_117, v14, t_118);
return;
}
tn_arr * t_119;
uint8_t t_120 = v4->f8;
uint8_t t_121 = t_120;
switch (t_121) {
case INT64_C(1):
{
S_vec2 t_122 = f_shader_new_vec2_float_float((0.0f), (0.0f));
tn_arr * t_123 = f_shader_fill_vec2(8, t_122);
t_119 = t_123;
break;
}
default: {
tn_arr * t_124 = tn_arr_new(0, sizeof(S_vec2), 16995320236);
t_119 = t_124;
break;
}
}
v25 = t_119;
int32_t t_125 = v12->len;
int32_t t_126 = (t_125 / 3);
int64_t l_127 = v12->len; void *d_127 = (void *)v12->p;
int64_t l_128 = v25->len; void *d_128 = (void *)v25->p;
{
for (v26 = 0; v26 < t_126; v26++) {
int64_t t_129 = ((int64_t)v26 * (int64_t)3);
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)l_127, 0)) tn_panic(1, 16995320238, t_129, l_127);
S_vec3 t_130 = ((S_vec3 *)d_127)[t_129];
v27 = t_130;
int64_t t_131 = (((int64_t)v26 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)l_127, 0)) tn_panic(1, 16995320239, t_131, l_127);
S_vec3 t_132 = ((S_vec3 *)d_127)[t_131];
S_vec3 t_133 = f_shader_sub_vec3_vec3(t_132, v27);
int64_t t_134 = (((int64_t)v26 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)l_127, 0)) tn_panic(1, 16995320239, t_134, l_127);
S_vec3 t_135 = ((S_vec3 *)d_127)[t_134];
S_vec3 t_136 = f_shader_sub_vec3_vec3(t_135, v27);
S_vec3 t_137 = f_shader_fn_cross_vec3_vec3(t_133, t_136);
v28 = t_137;
uint8_t t_138 = v4->f8;
uint8_t t_139 = t_138;
if (t_139) {
float t_140 = v28.f1;
float t_141 = fabsf(t_140);
t_139 = (t_141 <= (1e-6f));
}
if (t_139) {
continue;
}
int64_t t_142 = (((int64_t)v26 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_127, 0)) tn_panic(1, 16995320241, t_142, l_127);
S_vec3 t_143 = ((S_vec3 *)d_127)[t_142];
int64_t t_144 = (((int64_t)v26 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)l_127, 0)) tn_panic(1, 16995320241, t_144, l_127);
S_vec3 t_145 = ((S_vec3 *)d_127)[t_144];
tn_ks = ks; tn_ksd = 0;
int32_t t_146 = f__cut_sprite_lay(v0, v27, t_143, t_145, v3);
v29 = t_146;
if ((v29 < 3)) {
continue;
}
uint8_t t_147 = v4->f8;
if ((!t_147)) {
int32_t t_148 = (v29 - 1);
int64_t t_149 = 1;
int64_t t_150 = INT64_C(0) + t_149;
{
for (v30 = 1; v30 < t_148; v30++) {
int32_t t_151 = v0->f2;
v31 = t_151;
tn_arr * t_152 = v0->f4;
int64_t t_153 = (int64_t)0;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)t_152->len, 0)) tn_panic(1, 16995320246, t_153, t_152->len);
S_vec3 t_154 = ((S_vec3 *)t_152->p)[t_153];
tn_ks = ks; tn_ksd = 0;
f__paint_sprite_lay(v0, v4, v3, t_154);
tn_arr * t_155 = v0->f4;
int64_t t_156 = (int64_t)v30;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)t_155->len, 0)) tn_panic(1, 16995320247, t_156, t_155->len);
S_vec3 t_157 = ((S_vec3 *)t_155->p)[t_156];
tn_ks = ks; tn_ksd = 0;
f__paint_sprite_lay(v0, v4, v3, t_157);
tn_arr * t_158 = v0->f4;
int64_t t_159 = ((int64_t)v30 + (int64_t)1);
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)t_158->len, 0)) tn_panic(1, 16995320248, t_159, t_158->len);
S_vec3 t_160 = ((S_vec3 *)t_158->p)[t_159];
tn_ks = ks; tn_ksd = 0;
f__paint_sprite_lay(v0, v4, v3, t_160);
int32_t t_161 = v4->f0;
int32_t t_162 = v4->f1;
float t_163 = v4->f5;
tn_ks = ks; tn_ksd = 0;
f__piece_sprite_lay(v0, t_161, v31, t_162, v14, t_163);
}

}

continue;
}
int32_t t_164 = v29;
tn_arr *r_165 = v0->f4; int64_t l_165 = r_165 ? r_165->len : 0; void *d_165 = r_165 ? r_165->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_164, l_165) && tn_fits(INT64_C(0), 0, t_164, l_128), 1), 1, 1.0)) {
for (v32 = 0; v32 < t_164; v32++) {
S_vec3 t_166 = ((S_vec3 *)d_165)[(int64_t)v32];
S_vec2 t_167 = f__along_sprite_lay(v3, t_166);
v33 = t_167;
int64_t t_168 = (int64_t)v32;
float t_169 = v33.f0;
float t_170 = v3.f3;
float t_171 = v33.f1;
float t_172 = v3.f4;
S_vec2 t_173 = f_shader_new_vec2_float_float((t_169 / t_170), (t_171 / t_172));
((S_vec2 *)d_128)[t_168] = t_173;
}
} else {
for (v32 = 0; v32 < t_164; v32++) {
tn_arr * t_174 = v0->f4;
int64_t t_175 = (int64_t)v32;
if (__builtin_expect((uint64_t)t_175 >= (uint64_t)t_174->len, 0)) tn_panic(1, 16995320254, t_175, t_174->len);
S_vec3 t_176 = ((S_vec3 *)t_174->p)[t_175];
S_vec2 t_177 = f__along_sprite_lay(v3, t_176);
v33 = t_177;
int64_t t_178 = (int64_t)v32;
float t_179 = v33.f0;
float t_180 = v3.f3;
float t_181 = v33.f1;
float t_182 = v3.f4;
S_vec2 t_183 = f_shader_new_vec2_float_float((t_179 / t_180), (t_181 / t_182));
if (__builtin_expect((uint64_t)t_178 >= (uint64_t)l_128, 0)) tn_panic(1, 16995320255, t_178, l_128);
((S_vec2 *)d_128)[t_178] = t_183;
}

}

tn_arr * t_184 = v4->f9;
tn_ks = ks; tn_ksd = 0;
int32_t t_185 = f__cut_shape(v0, v25, v29, t_184, v13);
v34 = t_185;
if ((v34 < 3)) {
continue;
}
int32_t t_186 = v0->f2;
v35 = t_186;
int32_t t_187 = v34;
{
for (v36 = 0; v36 < t_187; v36++) {
tn_arr * t_188 = v0->f6;
int64_t t_189 = (int64_t)v36;
if (__builtin_expect((uint64_t)t_189 >= (uint64_t)t_188->len, 0)) tn_panic(1, 16995320261, t_189, t_188->len);
S_vec2 t_190 = ((S_vec2 *)t_188->p)[t_189];
S_vec3 t_191 = f__place_sprite_lay(v3, t_190);
v37 = t_191;
float t_192 = v37.f0;
float t_193 = v37.f0;
float t_194 = v37.f2;
float t_195 = f__plane_sprite_lay(v27, v28, t_193, t_194);
float t_196 = v37.f2;
S_vec3 t_197 = f_shader_new_vec3_float_float_float(t_192, t_195, t_196);
tn_arr * t_198 = v0->f6;
int64_t t_199 = (int64_t)v36;
if (__builtin_expect((uint64_t)t_199 >= (uint64_t)t_198->len, 0)) tn_panic(1, 16995320262, t_199, t_198->len);
S_vec2 t_200 = ((S_vec2 *)t_198->p)[t_199];
tn_ks = ks; tn_ksd = 0;
f__paint_shape(v0, v4, t_197, t_200);
}

}

int32_t t_201 = v4->f0;
int32_t t_202 = v4->f1;
float t_203 = v4->f5;
tn_ks = ks; tn_ksd = 0;
f__piece_sprite_lay(v0, t_201, v35, t_202, v14, t_203);
}

}

}
static inline S_vec3 f__raised_sprite_lay(S_vec3 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = f__above_sprite_lay(t_2);
float t_4 = v0.f2;
S_vec3 t_5 = f_shader_new_vec3_float_float_float(t_1, t_3, t_4);
return t_5;
}
static void f__flat_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay_SpriteCorners v1, S_sprite_lay__Paint * v2) {
int32_t v3;
S_vec2 v4;
float v5;
float v6;
float v7;
float v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
v3 = t_1;
uint8_t t_2 = v2->f8;
if (t_2) {
tn_arr * t_3 = v2->f9;
int32_t t_4 = t_3->len;
if ((t_4 < 3)) {
return;
}
tn_arr * t_5 = v2->f9;
tn_arr * t_6 = t_5;
int32_t t_7 = t_6->len;
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v4 = ((S_vec2 *)t_6->p)[it_6];
S_vec3 t_8 = f__inside_sprite_lay(v1, v4);
tn_ks = ks; tn_ksd = 0;
f__paint_shape(v0, v2, t_8, v4);
}


} else {
float t_9 = v2->f7.f0;
float t_10 = v2->f7.f2;
float t_11 = v2->f7.f0;
float t_12 = v2->f6.f0;
v5 = (t_9 + ((t_10 - t_11) * t_12));
float t_13 = v2->f7.f0;
float t_14 = v2->f7.f2;
float t_15 = v2->f7.f0;
float t_16 = v2->f6.f2;
v6 = (t_13 + ((t_14 - t_15) * t_16));
float t_17 = v2->f7.f1;
float t_18 = v2->f7.f3;
float t_19 = v2->f7.f1;
float t_20 = v2->f6.f1;
v7 = (t_17 + ((t_18 - t_19) * t_20));
float t_21 = v2->f7.f1;
float t_22 = v2->f7.f3;
float t_23 = v2->f7.f1;
float t_24 = v2->f6.f3;
v8 = (t_21 + ((t_22 - t_23) * t_24));
S_vec3 t_25 = v1.f0;
int32_t t_26 = v2->f3;
int32_t t_27 = v2->f4;
S_vec3 t_28 = v1.f0;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, t_25, v5, v7, t_26, t_27, t_28, (0.0f));
S_vec3 t_29 = v1.f1;
int32_t t_30 = v2->f3;
int32_t t_31 = v2->f4;
S_vec3 t_32 = v1.f1;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, t_29, v6, v7, t_30, t_31, t_32, (0.0f));
S_vec3 t_33 = v1.f2;
int32_t t_34 = v2->f3;
int32_t t_35 = v2->f4;
S_vec3 t_36 = v1.f2;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, t_33, v6, v8, t_34, t_35, t_36, (0.0f));
S_vec3 t_37 = v1.f3;
int32_t t_38 = v2->f3;
int32_t t_39 = v2->f4;
S_vec3 t_40 = v1.f3;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, t_37, v5, v8, t_38, t_39, t_40, (0.0f));
}
int32_t t_41 = v2->f0;
int32_t t_42 = v2->f1;
float t_43 = v2->f5;
tn_ks = ks; tn_ksd = 0;
f__piece_sprite_lay(v0, t_41, v3, t_42, 0, t_43);
}
static void f__stand_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Stands * v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
int32_t v5;
int32_t v6;
S_vec2 v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v4 < 3)) {
return;
}
int32_t t_1 = v0->f2;
v5 = t_1;
int32_t t_2 = v4;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v3->len; void *d_4 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) {
tn_arr * t_5 = v1->f5;
S_vec2 t_6 = ((S_vec2 *)d_3)[(int64_t)v6];
S_vec2 t_7 = f__sheet_sprite_lay(t_5, t_6);
v7 = t_7;
S_sprite_lay_SpriteCorners t_8 = v1->f0;
S_vec2 t_9 = ((S_vec2 *)d_4)[(int64_t)v6];
S_vec3 t_10 = f__inside_sprite_lay(t_8, t_9);
float t_11 = v7.f0;
float t_12 = v7.f1;
int32_t t_13 = v1->f6;
int32_t t_14 = v1->f7;
S_sprite_lay_SpriteCorners t_15 = v1->f1;
S_vec2 t_16 = ((S_vec2 *)d_4)[(int64_t)v6];
S_vec3 t_17 = f__inside_sprite_lay(t_15, t_16);
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, t_10, t_11, t_12, t_13, t_14, t_17, (0.15f));
}
} else {
for (v6 = 0; v6 < t_2; v6++) {
tn_arr * t_18 = v1->f5;
int64_t t_19 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 16995320300, t_19, l_3);
S_vec2 t_20 = ((S_vec2 *)d_3)[t_19];
S_vec2 t_21 = f__sheet_sprite_lay(t_18, t_20);
v7 = t_21;
S_sprite_lay_SpriteCorners t_22 = v1->f0;
int64_t t_23 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 16995320301, t_23, l_4);
S_vec2 t_24 = ((S_vec2 *)d_4)[t_23];
S_vec3 t_25 = f__inside_sprite_lay(t_22, t_24);
float t_26 = v7.f0;
float t_27 = v7.f1;
int32_t t_28 = v1->f6;
int32_t t_29 = v1->f7;
S_sprite_lay_SpriteCorners t_30 = v1->f1;
int64_t t_31 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_4, 0)) tn_panic(1, 16995320301, t_31, l_4);
S_vec2 t_32 = ((S_vec2 *)d_4)[t_31];
S_vec3 t_33 = f__inside_sprite_lay(t_30, t_32);
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, t_25, t_26, t_27, t_28, t_29, t_33, (0.15f));
}

}

int32_t t_34 = v1->f8;
int32_t t_35 = v1->f9;
float t_36 = v1->f0.f4;
tn_ks = ks; tn_ksd = 0;
f__piece_sprite_lay(v0, 0, v5, t_34, t_35, t_36);
uint8_t t_37 = v1->f3;
if (t_37) {
S_sprite_lay_SpriteCorners t_38 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__cast_sprite_lay(v0, v1, t_38, v2, v3, v4);
}
uint8_t t_39 = v1->f3;
uint8_t t_40 = t_39;
if (t_40) {
uint8_t t_41 = v1->f4;
t_40 = t_41;
}
if (t_40) {
S_sprite_lay_SpriteCorners t_42 = v1->f2;
tn_ks = ks; tn_ksd = 0;
f__cast_sprite_lay(v0, v1, t_42, v2, v3, v4);
}
}
static void f__cast_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Stands * v1, S_sprite_lay_SpriteCorners v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
int32_t v6;
int32_t v7;
S_vec2 v8;
S_vec3 v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
v6 = t_1;
int32_t t_2 = v5;
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
int64_t l_4 = v4->len; void *d_4 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_2; v7++) {
tn_arr * t_5 = v1->f5;
S_vec2 t_6 = ((S_vec2 *)d_3)[(int64_t)v7];
S_vec2 t_7 = f__sheet_sprite_lay(t_5, t_6);
v8 = t_7;
S_vec2 t_8 = ((S_vec2 *)d_4)[(int64_t)v7];
S_vec3 t_9 = f__inside_sprite_lay(v2, t_8);
v9 = t_9;
float t_10 = v8.f0;
float t_11 = v8.f1;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, v9, t_10, t_11, 0, 0, v9, (0.0f));
}
} else {
for (v7 = 0; v7 < t_2; v7++) {
tn_arr * t_12 = v1->f5;
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 16995320311, t_13, l_3);
S_vec2 t_14 = ((S_vec2 *)d_3)[t_13];
S_vec2 t_15 = f__sheet_sprite_lay(t_12, t_14);
v8 = t_15;
int64_t t_16 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_4, 0)) tn_panic(1, 16995320312, t_16, l_4);
S_vec2 t_17 = ((S_vec2 *)d_4)[t_16];
S_vec3 t_18 = f__inside_sprite_lay(v2, t_17);
v9 = t_18;
float t_19 = v8.f0;
float t_20 = v8.f1;
tn_ks = ks; tn_ksd = 0;
f__spot_sprite_lay(v0, v9, t_19, t_20, 0, 0, v9, (0.0f));
}

}

tn_ks = ks; tn_ksd = 0;
f__piece_sprite_lay(v0, 1, v6, 0, 0, (0.0f));
}
static inline S_sprite_lay_SpriteCorners f__upright_sprite_lay(S_view_ground_Ground * v0, S_sprite_lay_SpriteEye v1, S_sprite_file_SpriteForm v2, S_sprite_file_SpriteShade v3, S_vec3 v4, float v5) {
S_vec3 v6;
S_vec3 v7;
S_vec3 v8;
float v9;
S_vec3 v10;
S_vec3 v11;
S_vec3 v12;
S_vec3 t_1 = v1.f3;
float t_2 = v3.f5;
float t_3 = v2.f8;
S_vec3 t_4 = f_shader_mul_vec3_float(t_1, (t_2 + t_3));
S_vec3 t_5 = f_shader_add_vec3_vec3(v4, t_4);
S_vec3 t_6 = v1.f4;
S_vec3 t_7 = f_shader_mul_vec3_float(t_6, v5);
S_vec3 t_8 = f_shader_add_vec3_vec3(t_5, t_7);
v6 = t_8;
S_vec3 t_9 = v1.f5;
float t_10 = v2.f4;
float t_11 = v2.f6;
S_vec3 t_12 = f_shader_mul_vec3_float(t_9, (t_10 * t_11));
S_vec3 t_13 = f_shader_sub_vec3_vec3(v6, t_12);
v7 = t_13;
S_vec3 t_14 = v1.f5;
float t_15 = v2.f6;
S_vec3 t_16 = f_shader_mul_vec3_float(t_14, t_15);
S_vec3 t_17 = f_shader_add_vec3_vec3(v7, t_16);
v8 = t_17;
float t_18 = v4.f1;
float t_19 = v7.f0;
float t_20 = v7.f2;
float t_21 = f__height_sprite_lay(v0, v1, t_19, t_20);
float t_22 = tn_min_f32(t_18, t_21);
float t_23 = v6.f0;
float t_24 = v6.f2;
float t_25 = f__height_sprite_lay(v0, v1, t_23, t_24);
float t_26 = v8.f0;
float t_27 = v8.f2;
float t_28 = f__height_sprite_lay(v0, v1, t_26, t_27);
float t_29 = tn_min_f32(t_25, t_28);
float t_30 = tn_min_f32(t_22, t_29);
float t_31 = v2.f11;
v9 = (t_30 + t_31);
S_vec3 t_32 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
v10 = t_32;
float t_33 = v6.f0;
float t_34 = v6.f2;
S_vec3 t_35 = f_shader_new_vec3_float_float_float(t_33, v9, t_34);
S_vec3 t_36 = v1.f5;
float t_37 = v2.f4;
float t_38 = v2.f6;
S_vec3 t_39 = f_shader_mul_vec3_float(t_36, (t_37 * t_38));
S_vec3 t_40 = f_shader_sub_vec3_vec3(t_35, t_39);
float t_41 = v2.f5;
float t_42 = v3.f4;
S_vec3 t_43 = f_shader_mul_vec3_float(v10, (t_41 * t_42));
S_vec3 t_44 = f_shader_add_vec3_vec3(t_40, t_43);
v11 = t_44;
S_vec3 t_45 = v1.f5;
float t_46 = v2.f6;
S_vec3 t_47 = f_shader_mul_vec3_float(t_45, t_46);
S_vec3 t_48 = f_shader_add_vec3_vec3(v11, t_47);
v12 = t_48;
float t_49 = v3.f4;
S_vec3 t_50 = f_shader_mul_vec3_float(v10, t_49);
S_vec3 t_51 = f_shader_sub_vec3_vec3(v12, t_50);
float t_52 = v3.f4;
S_vec3 t_53 = f_shader_mul_vec3_float(v10, t_52);
S_vec3 t_54 = f_shader_sub_vec3_vec3(v11, t_53);
return ((S_sprite_lay_SpriteCorners){ .f0 = v11, .f1 = v12, .f2 = t_51, .f3 = t_54, .f4 = (0.0f) });
}
static inline S_sprite_lay_SpriteShadow f_shadow_sprite_lay(int32_t v0, int32_t v1, uint8_t v2) {
if ((v0 == 0)) {
return ((S_sprite_lay_SpriteShadow){ .f0 = 0, .f1 = (0.0f) });
}
uint8_t t_1 = (v0 == 1);
if (!t_1) {
t_1 = (v1 == 0);
}
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = (v1 == 1);
if (t_3) {
t_3 = (!v2);
}
t_2 = t_3;
}
if (t_2) {
return ((S_sprite_lay_SpriteShadow){ .f0 = 0, .f1 = (1.0f) });
}
float t_4;
uint8_t t_5 = v2;
switch (t_5) {
case INT64_C(1):
{
t_4 = (0.0f);
break;
}
default: {
t_4 = (0.5f);
break;
}
}
return ((S_sprite_lay_SpriteShadow){ .f0 = 1, .f1 = t_4 });
}
static void f__bend_sprite_lay(S_sprite_lay__Out * v0, S_sprite_lay__Stands * v1, S_sprite_lay_SpriteShow v2, tn_arr * v3, tn_arr * v4) {
uint8_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_vec4 v14;
int32_t v15;
int32_t v16;
int32_t v17;
S_vec4 v18;
S_vec4 v19;
S_vec4 v20;
int32_t v21;
int32_t v22;
S_vec2 v23;
float v24;
float v25;
float v26;
float v27;
float v28;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2.f16;
uint8_t t_2 = (t_1 != 0);
if (t_2) {
int32_t t_3 = v2.f19;
t_2 = (t_3 == 0);
}
v5 = t_2;
S_vec2 t_4 = f_shader_new_vec2_float_float((0.0f), (0.0f));
tn_arr * t_5 = f_shader_fill_vec2(40, t_4);
v6 = t_5;
S_vec2 t_6 = f_shader_new_vec2_float_float((0.0f), (0.0f));
tn_arr * t_7 = f_shader_fill_vec2(40, t_6);
v7 = t_7;
int32_t t_8 = v2.f14;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16995320347, 0, 0);
v8 = t_9;
int32_t t_10 = v2.f15;
int32_t t_11 = t_10;
int64_t l_12 = v6->len; void *d_12 = (void *)v6->p;
int64_t l_13 = v7->len; void *d_13 = (void *)v7->p;
{
for (v9 = 0; v9 < t_11; v9++) {
int32_t t_14 = v2.f14;
int32_t t_15 = t_14;
{
for (v10 = 0; v10 < t_15; v10++) {
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v9, v8, &t_16), 0)) tn_panic(217, 16995320350, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v10, &t_17), 0)) tn_panic(217, 16995320350, 0, 0);
v11 = t_17;
int32_t t_18 = v2.f18;
if ((t_18 == 0)) {
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_12) && tn_fits(INT64_C(0), 0, 4, l_13), 1), 1, 1.0)) {
for (v12 = 0; v12 < 4; v12++) {
int32_t t_19;
uint8_t t_20 = (v12 == 0);
switch (t_20) {
case INT64_C(1):
{
t_19 = v11;
break;
}
default: {
int32_t t_21;
uint8_t t_22 = (v12 == 1);
switch (t_22) {
case INT64_C(1):
{
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_23), 0)) tn_panic(217, 16995320353, 0, 0);
t_21 = t_23;
break;
}
default: {
int32_t t_24;
uint8_t t_25 = (v12 == 2);
switch (t_25) {
case INT64_C(1):
{
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v11, v8, &t_26), 0)) tn_panic(217, 16995320353, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 1, &t_27), 0)) tn_panic(217, 16995320353, 0, 0);
t_24 = t_27;
break;
}
default: {
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v11, v8, &t_28), 0)) tn_panic(217, 16995320353, 0, 0);
t_24 = t_28;
break;
}
}
t_21 = t_24;
break;
}
}
t_19 = t_21;
break;
}
}
v13 = t_19;
S_vec4 t_29 = f__node_sprite_lay(v3, v13, v5);
v14 = t_29;
int64_t t_30 = (int64_t)v12;
S_vec2 t_31 = f_shader_swz_vec4_xy(v14);
((S_vec2 *)d_12)[t_30] = t_31;
int64_t t_32 = (int64_t)v12;
float t_33 = v14.f0;
float t_34 = v2.f11;
float t_35 = v14.f2;
float t_36 = v14.f1;
float t_37 = v2.f11;
float t_38 = v14.f3;
S_vec2 t_39 = f_shader_new_vec2_float_float((t_33 + (t_34 * t_35)), (t_36 + (t_37 * t_38)));
((S_vec2 *)d_13)[t_32] = t_39;
}
} else {
for (v12 = 0; v12 < 4; v12++) {
int32_t t_40;
uint8_t t_41 = (v12 == 0);
switch (t_41) {
case INT64_C(1):
{
t_40 = v11;
break;
}
default: {
int32_t t_42;
uint8_t t_43 = (v12 == 1);
switch (t_43) {
case INT64_C(1):
{
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_44), 0)) tn_panic(217, 16995320353, 0, 0);
t_42 = t_44;
break;
}
default: {
int32_t t_45;
uint8_t t_46 = (v12 == 2);
switch (t_46) {
case INT64_C(1):
{
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v11, v8, &t_47), 0)) tn_panic(217, 16995320353, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, 1, &t_48), 0)) tn_panic(217, 16995320353, 0, 0);
t_45 = t_48;
break;
}
default: {
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v11, v8, &t_49), 0)) tn_panic(217, 16995320353, 0, 0);
t_45 = t_49;
break;
}
}
t_42 = t_45;
break;
}
}
t_40 = t_42;
break;
}
}
v13 = t_40;
S_vec4 t_50 = f__node_sprite_lay(v3, v13, v5);
v14 = t_50;
int64_t t_51 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_12, 0)) tn_panic(1, 16995320355, t_51, l_12);
S_vec2 t_52 = f_shader_swz_vec4_xy(v14);
((S_vec2 *)d_12)[t_51] = t_52;
int64_t t_53 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_13, 0)) tn_panic(1, 16995320356, t_53, l_13);
float t_54 = v14.f0;
float t_55 = v2.f11;
float t_56 = v14.f2;
float t_57 = v14.f1;
float t_58 = v2.f11;
float t_59 = v14.f3;
S_vec2 t_60 = f_shader_new_vec2_float_float((t_54 + (t_55 * t_56)), (t_57 + (t_58 * t_59)));
((S_vec2 *)d_13)[t_53] = t_60;
}

}

tn_ks = ks; tn_ksd = 0;
f__stand_sprite_lay(v0, v1, v6, v7, 4);
continue;
}
{
for (v15 = 0; v15 < 2; v15++) {
int32_t t_61;
uint8_t t_62 = (v15 == 0);
switch (t_62) {
case INT64_C(1):
{
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_63), 0)) tn_panic(217, 16995320362, 0, 0);
t_61 = t_63;
break;
}
default: {
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v11, v8, &t_64), 0)) tn_panic(217, 16995320362, 0, 0);
int32_t t_65; if (__builtin_expect(__builtin_add_overflow(t_64, 1, &t_65), 0)) tn_panic(217, 16995320362, 0, 0);
t_61 = t_65;
break;
}
}
v16 = t_61;
int32_t t_66;
uint8_t t_67 = (v15 == 0);
switch (t_67) {
case INT64_C(1):
{
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v11, v8, &t_68), 0)) tn_panic(217, 16995320363, 0, 0);
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(t_68, 1, &t_69), 0)) tn_panic(217, 16995320363, 0, 0);
t_66 = t_69;
break;
}
default: {
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v11, v8, &t_70), 0)) tn_panic(217, 16995320363, 0, 0);
t_66 = t_70;
break;
}
}
v17 = t_66;
S_vec4 t_71 = f__node_sprite_lay(v3, v11, v5);
v18 = t_71;
S_vec4 t_72 = f__node_sprite_lay(v3, v16, v5);
v19 = t_72;
S_vec4 t_73 = f__node_sprite_lay(v3, v17, v5);
v20 = t_73;
int64_t t_74 = (int64_t)0;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_12, 0)) tn_panic(1, 16995320367, t_74, l_12);
S_vec2 t_75 = f_shader_swz_vec4_xy(v18);
((S_vec2 *)d_12)[t_74] = t_75;
int64_t t_76 = (int64_t)1;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_12, 0)) tn_panic(1, 16995320368, t_76, l_12);
S_vec2 t_77 = f_shader_swz_vec4_xy(v19);
((S_vec2 *)d_12)[t_76] = t_77;
int64_t t_78 = (int64_t)2;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_12, 0)) tn_panic(1, 16995320369, t_78, l_12);
S_vec2 t_79 = f_shader_swz_vec4_xy(v20);
((S_vec2 *)d_12)[t_78] = t_79;
int32_t t_80 = v4->len;
tn_ks = ks; tn_ksd = 0;
int32_t t_81 = f__cut_shape(v0, v6, 3, v4, t_80);
v21 = t_81;
if ((v21 < 3)) {
continue;
}
int32_t t_82 = v21;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_82, l_13), 1), 1, 1.0)) {
for (v22 = 0; v22 < t_82; v22++) {
tn_arr * t_83 = v0->f6;
int64_t t_84 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)t_83->len, 0)) tn_panic(1, 16995320374, t_84, t_83->len);
S_vec2 t_85 = ((S_vec2 *)t_83->p)[t_84];
v23 = t_85;
float t_86 = v23.f0;
float t_87 = v18.f0;
int32_t t_88 = v2.f14;
float t_89;
uint8_t t_90 = v5;
switch (t_90) {
case INT64_C(1):
{
t_89 = (-1.0f);
break;
}
default: {
t_89 = (1.0f);
break;
}
}
v24 = (((t_86 - t_87) * ((float)t_88)) * t_89);
float t_91 = v23.f1;
float t_92 = v18.f1;
int32_t t_93 = v2.f15;
v25 = ((t_91 - t_92) * ((float)t_93));
float t_94;
uint8_t t_95 = (v15 == 0);
switch (t_95) {
case INT64_C(1):
{
t_94 = (v24 - v25);
break;
}
default: {
t_94 = v24;
break;
}
}
v26 = t_94;
float t_96;
uint8_t t_97 = (v15 == 0);
switch (t_97) {
case INT64_C(1):
{
t_96 = v25;
break;
}
default: {
t_96 = (v25 - v24);
break;
}
}
v27 = t_96;
v28 = (((1.0f) - v26) - v27);
int64_t t_98 = (int64_t)v22;
float t_99 = v23.f0;
float t_100 = v2.f11;
float t_101 = v18.f2;
float t_102 = v19.f2;
float t_103 = v20.f2;
float t_104 = v23.f1;
float t_105 = v2.f11;
float t_106 = v18.f3;
float t_107 = v19.f3;
float t_108 = v20.f3;
S_vec2 t_109 = f_shader_new_vec2_float_float((t_99 + (t_100 * (((v28 * t_101) + (v26 * t_102)) + (v27 * t_103)))), (t_104 + (t_105 * (((v28 * t_106) + (v26 * t_107)) + (v27 * t_108)))));
((S_vec2 *)d_13)[t_98] = t_109;
}
} else {
for (v22 = 0; v22 < t_82; v22++) {
tn_arr * t_110 = v0->f6;
int64_t t_111 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_110->len, 0)) tn_panic(1, 16995320374, t_111, t_110->len);
S_vec2 t_112 = ((S_vec2 *)t_110->p)[t_111];
v23 = t_112;
float t_113 = v23.f0;
float t_114 = v18.f0;
int32_t t_115 = v2.f14;
float t_116;
uint8_t t_117 = v5;
switch (t_117) {
case INT64_C(1):
{
t_116 = (-1.0f);
break;
}
default: {
t_116 = (1.0f);
break;
}
}
v24 = (((t_113 - t_114) * ((float)t_115)) * t_116);
float t_118 = v23.f1;
float t_119 = v18.f1;
int32_t t_120 = v2.f15;
v25 = ((t_118 - t_119) * ((float)t_120));
float t_121;
uint8_t t_122 = (v15 == 0);
switch (t_122) {
case INT64_C(1):
{
t_121 = (v24 - v25);
break;
}
default: {
t_121 = v24;
break;
}
}
v26 = t_121;
float t_123;
uint8_t t_124 = (v15 == 0);
switch (t_124) {
case INT64_C(1):
{
t_123 = v25;
break;
}
default: {
t_123 = (v25 - v24);
break;
}
}
v27 = t_123;
v28 = (((1.0f) - v26) - v27);
int64_t t_125 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)l_13, 0)) tn_panic(1, 16995320380, t_125, l_13);
float t_126 = v23.f0;
float t_127 = v2.f11;
float t_128 = v18.f2;
float t_129 = v19.f2;
float t_130 = v20.f2;
float t_131 = v23.f1;
float t_132 = v2.f11;
float t_133 = v18.f3;
float t_134 = v19.f3;
float t_135 = v20.f3;
S_vec2 t_136 = f_shader_new_vec2_float_float((t_126 + (t_127 * (((v28 * t_128) + (v26 * t_129)) + (v27 * t_130)))), (t_131 + (t_132 * (((v28 * t_133) + (v26 * t_134)) + (v27 * t_135)))));
((S_vec2 *)d_13)[t_125] = t_136;
}

}

tn_arr * t_137 = v0->f6;
tn_ks = ks; tn_ksd = 0;
f__stand_sprite_lay(v0, v1, t_137, v7, v21);
}

}

}

}

}

}

}
static inline S_vec4 f__node_sprite_lay(tn_arr * v0, int32_t v1, uint8_t v2) {
int32_t v3;
float v4;
float v5;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 16995320389, 0, 0);
v3 = t_1;
float t_2;
uint8_t t_3 = v2;
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320390, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
t_2 = ((1.0f) - t_5);
break;
}
default: {
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320390, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
t_2 = t_7;
break;
}
}
v4 = t_2;
float t_8;
uint8_t t_9 = v2;
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_10), 0)) tn_panic(217, 16995320391, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320391, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
t_8 = (- t_12);
break;
}
default: {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_13), 0)) tn_panic(217, 16995320391, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320391, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
t_8 = t_15;
break;
}
}
v5 = t_8;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_16), 0)) tn_panic(217, 16995320392, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320392, t_17, v0->len);
float t_18 = ((float *)v0->p)[t_17];
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_19), 0)) tn_panic(217, 16995320392, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320392, t_20, v0->len);
float t_21 = ((float *)v0->p)[t_20];
S_vec4 t_22 = f_shader_new_vec4_float_float_float_float(v4, t_18, v5, t_21);
return t_22;
}
static inline int64_t f_lay_sprite_lay(S_view_ground_Ground * v0, S_sprite_lay_SpriteEye v1, S_sprite_file_SpriteForm v2, S_sprite_file_SpriteShade v3, S_sprite_lay_SpriteShow v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10) {
S_vec3 v11;
S_sprite_lay__Out * v12;
S_sprite_lay_SpriteCorners v13;
S_sprite_lay_SpriteShadow v14;
int32_t v15;
int64_t v16;
uint8_t v17;
int32_t v18;
int32_t v19;
S_sprite_lay__Paint * v20;
S_sprite_lay__Rect v21;
float v22;
S_vec3 v23;
S_vec3 v24;
uint8_t v25;
float v26;
uint8_t v27;
S_sprite_lay_SpriteCorners v28;
uint8_t v29;
S_sprite_lay__Stands * v30;
float v31;
S_vec3 v32;
float v33;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_vec3 t_1 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
v11 = t_1;
tn_arr * t_2 = f_shader_fill_vec3(8, v11);
tn_arr * t_3 = f_shader_fill_vec3(8, v11);
S_vec2 t_4 = f_shader_new_vec2_float_float((0.0f), (0.0f));
tn_arr * t_5 = f_shader_fill_vec2(40, t_4);
S_vec2 t_6 = f_shader_new_vec2_float_float((0.0f), (0.0f));
tn_arr * t_7 = f_shader_fill_vec2(40, t_6);
S_sprite_lay__Out * t_8 = tn_alloc(sizeof(S_sprite_lay__Out));
t_8->f0 = v9;
t_8->f1 = v10;
t_8->f2 = 0;
t_8->f3 = 0;
t_8->f4 = t_2;
t_8->f5 = t_3;
t_8->f6 = t_5;
t_8->f7 = t_7;
v12 = t_8;
S_vec3 t_9 = v4.f0;
S_sprite_lay_SpriteCorners t_10 = f_corners_sprite_lay(v2, v1, t_9, v5);
v13 = t_10;
int32_t t_11 = v3.f0;
int32_t t_12 = v1.f8;
int32_t t_13 = v2.f16;
S_sprite_lay_SpriteShadow t_14 = f_shadow_sprite_lay(t_11, t_12, (t_13 != 0));
v14 = t_14;
int32_t t_15 = v4.f12;
v15 = t_15;
float t_16 = v4.f10;
if ((t_16 < (1.0f))) {
int32_t t_17 = v4.f12;
float t_18 = v4.f10;
float t_19 = tn_max_f32((0.0f), t_18);
int64_t t_20 = tn_f2i((((float)((((int64_t)((int64_t)t_17)) >> (24 & 63)) & INT64_C(255))) * t_19));
v16 = (t_20 & INT64_C(255));
int32_t t_21 = v4.f12;
int32_t t_22 = f__bits_sprite_lay(((((int64_t)((int64_t)t_21)) & INT64_C(16777215)) | ((int64_t)((uint64_t)v16 << (24 & 63)))));
v15 = t_22;
}
int32_t t_23 = v4.f17;
v17 = (t_23 != 0);
int32_t t_24;
uint8_t t_25 = v17;
if (!t_25) {
int32_t t_26 = v2.f3;
t_25 = (t_26 == 2);
}
uint8_t t_27 = t_25;
switch (t_27) {
case INT64_C(1):
{
t_24 = 1;
break;
}
default: {
int32_t t_28;
float t_29 = v2.f11;
uint8_t t_30 = ((uint8_t)tn_lt_f32((0.0f), t_29));
switch (t_30) {
case INT64_C(1):
{
t_28 = 3;
break;
}
default: {
t_28 = 2;
break;
}
}
t_24 = t_28;
break;
}
}
v18 = t_24;
int32_t t_31;
int32_t t_32 = v3.f8;
uint8_t t_33 = (t_32 != 0);
switch (t_33) {
case INT64_C(1):
{
t_31 = 1;
break;
}
default: {
t_31 = 0;
break;
}
}
v19 = t_31;
int32_t t_34 = v2.f3;
if ((t_34 == 2)) {
int32_t t_35 = v4.f13;
float t_36 = v13.f4;
float t_37 = v4.f2;
float t_38 = v4.f3;
float t_39 = v4.f4;
float t_40 = v4.f5;
S_vec4 t_41 = f_shader_new_vec4_float_float_float_float(t_37, t_38, t_39, t_40);
float t_42 = v4.f6;
float t_43 = v4.f7;
float t_44 = v4.f8;
float t_45 = v4.f9;
S_vec4 t_46 = f_shader_new_vec4_float_float_float_float(t_42, t_43, t_44, t_45);
int32_t t_47 = v4.f18;
S_sprite_lay__Paint * t_48 = tn_alloc(sizeof(S_sprite_lay__Paint));
t_48->f0 = 0;
t_48->f1 = v18;
t_48->f2 = v19;
t_48->f3 = v15;
t_48->f4 = t_35;
t_48->f5 = t_36;
t_48->f6 = t_41;
t_48->f7 = t_46;
t_48->f8 = (t_47 != 0);
t_48->f9 = v7;
t_48->f10 = v8;
v20 = t_48;
S_vec3 t_49 = v13.f0;
S_vec3 t_50 = v1.f3;
S_vec3 t_51 = v1.f4;
float t_52 = v2.f6;
float t_53 = v2.f7;
v21 = ((S_sprite_lay__Rect){ .f0 = t_49, .f1 = t_50, .f2 = t_51, .f3 = t_52, .f4 = t_53 });
int32_t t_54 = v2.f15;
uint8_t t_55 = (t_54 != 0);
if (t_55) {
int32_t t_56 = v2.f2;
t_55 = (t_56 <= 1);
}
uint8_t t_57 = t_55;
if (t_57) {
float t_58 = v4.f1.f0;
uint8_t t_59 = (t_58 != (0.0f));
if (!t_59) {
float t_60 = v4.f1.f2;
t_59 = (t_60 != (0.0f));
}
t_57 = t_59;
}
if (t_57) {
float t_61 = v4.f1.f0;
float t_62 = v4.f1.f0;
float t_63 = v4.f1.f2;
float t_64 = v4.f1.f2;
float t_65 = sqrtf(((t_61 * t_62) + (t_63 * t_64)));
v22 = t_65;
float t_66 = v4.f1.f0;
float t_67 = v4.f1.f2;
S_vec3 t_68 = f_shader_new_vec3_float_float_float(((- t_66) / v22), (0.0f), ((- t_67) / v22));
v23 = t_68;
float t_69 = v4.f1.f2;
float t_70 = v4.f1.f0;
S_vec3 t_71 = f_shader_new_vec3_float_float_float(((- t_69) / v22), (0.0f), (t_70 / v22));
v24 = t_71;
S_vec3 t_72 = v4.f0;
float t_73 = v2.f4;
float t_74 = v2.f6;
S_vec3 t_75 = f_shader_mul_vec3_float(v24, (t_73 * t_74));
S_vec3 t_76 = f_shader_sub_vec3_vec3(t_72, t_75);
float t_77 = v2.f5;
float t_78 = v2.f7;
S_vec3 t_79 = f_shader_mul_vec3_float(v23, (t_77 * t_78));
S_vec3 t_80 = f_shader_sub_vec3_vec3(t_76, t_79);
S_vec3 t_81 = f__raised_sprite_lay(t_80);
float t_82 = v2.f6;
float t_83 = v2.f7;
v21 = ((S_sprite_lay__Rect){ .f0 = t_81, .f1 = v24, .f2 = v23, .f3 = t_82, .f4 = t_83 });
}
tn_ks = ks; tn_ksd = 0;
f__on_ground_sprite_lay(v12, v0, v1, v21, v20);
} else {
int32_t t_84 = v4.f19;
v25 = (t_84 != 0);
float t_85 = v3.f6;
float t_86 = v2.f9;
float t_87;
float t_88 = v3.f7;
uint8_t t_89 = ((uint8_t)tn_lt_f32((0.0f), t_88));
switch (t_89) {
case INT64_C(1):
{
t_87 = (-0.25f);
break;
}
default: {
t_87 = (0.0f);
break;
}
}
v26 = ((t_85 + t_86) + t_87);
uint8_t t_90 = v14.f0;
uint8_t t_91 = t_90;
if (t_91) {
float t_92 = v4.f10;
t_91 = (t_92 >= (1.0f));
}
uint8_t t_93 = t_91;
if (t_93) {
int32_t t_94 = v1.f8;
t_93 = (t_94 != 0);
}
v27 = t_93;
S_sprite_lay_SpriteCorners t_95;
uint8_t t_96 = v25;
switch (t_96) {
case INT64_C(1):
{
t_95 = v13;
break;
}
default: {
S_vec3 t_97 = v4.f0;
S_sprite_lay_SpriteCorners t_98 = f__upright_sprite_lay(v0, v1, v2, v3, t_97, v26);
t_95 = t_98;
break;
}
}
v28 = t_95;
uint8_t t_99 = v27;
if (t_99) {
float t_100 = v3.f7;
t_99 = ((uint8_t)tn_lt_f32((0.0f), t_100));
}
v29 = t_99;
S_sprite_lay_SpriteCorners t_101;
uint8_t t_102 = v29;
if (t_102) {
t_102 = (!v25);
}
uint8_t t_103 = t_102;
switch (t_103) {
case INT64_C(1):
{
S_vec3 t_104 = v4.f0;
float t_105 = v3.f7;
S_sprite_lay_SpriteCorners t_106 = f__upright_sprite_lay(v0, v1, v2, v3, t_104, (v26 - t_105));
t_101 = t_106;
break;
}
default: {
t_101 = v28;
break;
}
}
int32_t t_107 = v4.f13;
S_sprite_lay__Stands * t_108 = tn_alloc(sizeof(S_sprite_lay__Stands));
t_108->f0 = v13;
t_108->f1 = v28;
t_108->f2 = t_101;
t_108->f3 = v27;
t_108->f4 = v29;
t_108->f5 = v8;
t_108->f6 = v15;
t_108->f7 = t_107;
t_108->f8 = v18;
t_108->f9 = v19;
v30 = t_108;
float t_109 = v4.f11;
uint8_t t_110 = (t_109 == (0.0f));
if (!t_110) {
int32_t t_111 = v6->len;
t_110 = (t_111 == 0);
}
uint8_t t_112 = t_110;
if (!t_112) {
int32_t t_113 = v7->len;
t_112 = (t_113 < 3);
}
if (t_112) {
int32_t t_114 = v7->len;
tn_ks = ks; tn_ksd = 0;
f__stand_sprite_lay(v12, v30, v7, v7, t_114);
} else {
tn_ks = ks; tn_ksd = 0;
f__bend_sprite_lay(v12, v30, v4, v6, v7);
}
}
int32_t t_115 = v3.f0;
uint8_t t_116 = (t_115 != 0);
if (t_116) {
t_116 = (!v17);
}
if (t_116) {
float t_117;
int32_t t_118 = v2.f16;
uint8_t t_119 = (t_118 != 0);
switch (t_119) {
case INT64_C(1):
{
float t_120;
int32_t t_121 = v1.f8;
uint8_t t_122 = (t_121 == 0);
switch (t_122) {
case INT64_C(1):
{
t_120 = (0.45f);
break;
}
default: {
t_120 = (0.3f);
break;
}
}
t_117 = t_120;
break;
}
default: {
float t_123;
int32_t t_124 = v1.f8;
uint8_t t_125 = (t_124 == 0);
switch (t_125) {
case INT64_C(1):
{
t_123 = (0.5f);
break;
}
default: {
float t_126;
int32_t t_127 = v1.f8;
uint8_t t_128 = (t_127 == 1);
switch (t_128) {
case INT64_C(1):
{
t_126 = (0.38f);
break;
}
default: {
t_126 = (0.2f);
break;
}
}
t_123 = t_126;
break;
}
}
t_117 = t_123;
break;
}
}
v31 = t_117;
S_vec3 t_129 = v4.f0;
S_vec3 t_130 = v1.f3;
float t_131 = v3.f1;
S_vec3 t_132 = f_shader_mul_vec3_float(t_130, (t_131 * (0.5f)));
S_vec3 t_133 = f_shader_sub_vec3_vec3(t_129, t_132);
S_vec3 t_134 = v1.f4;
float t_135 = v3.f2;
S_vec3 t_136 = f_shader_mul_vec3_float(t_134, (t_135 * (0.5f)));
S_vec3 t_137 = f_shader_sub_vec3_vec3(t_133, t_136);
v32 = t_137;
float t_138 = v3.f3;
float t_139 = v14.f1;
float t_140 = tn_max_f32(((1.0f) - (((1.0f) - (t_138 * t_139)) * ((1.0f) - v31))), (0.0f));
float t_141 = tn_min_f32(t_140, (1.0f));
v33 = t_141;
S_vec3 t_142 = v1.f3;
S_vec3 t_143 = v1.f4;
float t_144 = v3.f1;
float t_145 = v3.f2;
int64_t t_146 = tn_f2i((v33 * (255.0f)));
int32_t t_147 = f__bits_sprite_lay(((int64_t)((uint64_t)t_146 << (24 & 63))));
float t_148 = v13.f4;
S_vec4 t_149 = f_shader_new_vec4_float_float_float_float((0.0f), (0.0f), (1.0f), (1.0f));
S_vec4 t_150 = f_shader_new_vec4_float_float_float_float((0.0f), (0.0f), (1.0f), (1.0f));
tn_arr * t_151 = tn_arr_new(0, sizeof(S_vec2), 16995320451);
tn_arr * t_152 = tn_del_arr_new(0, 0, 4, 5180, 16995320451);
S_sprite_lay__Paint * t_153 = tn_alloc(sizeof(S_sprite_lay__Paint));
t_153->f0 = 2;
t_153->f1 = 0;
t_153->f2 = 0;
t_153->f3 = t_147;
t_153->f4 = 0;
t_153->f5 = t_148;
t_153->f6 = t_149;
t_153->f7 = t_150;
t_153->f8 = 0;
t_153->f9 = t_151;
t_153->f10 = t_152;
tn_ks = ks; tn_ksd = 0;
f__on_ground_sprite_lay(v12, v0, v1, ((S_sprite_lay__Rect){ .f0 = v32, .f1 = t_142, .f2 = t_143, .f3 = t_144, .f4 = t_145 }), t_153);
}
int32_t t_154 = v12->f2;
int32_t t_155 = v12->f3;
return (((int64_t)((int64_t)t_154)) | ((int64_t)((uint64_t)((int64_t)((int64_t)t_155)) << (32 & 63))));
}
static inline int32_t f__bits_sprite_lay(int64_t v0) {
int64_t t_1;
uint8_t t_2 = (v0 > INT64_C(2147483647));
switch (t_2) {
case INT64_C(1):
{
t_1 = (v0 - INT64_C(4294967296));
break;
}
default: {
t_1 = v0;
break;
}
}
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 16995320458, t_1, 4);
return ((int32_t)t_1);
}
static inline uint8_t f__screen_sprite_lay(S_mat4 v0, S_vec3 v1, float v2, float v3, tn_arr * v4, int32_t v5) {
S_vec4 v6;
float t_1 = v1.f0;
float t_2 = v1.f1;
float t_3 = v1.f2;
S_vec4 t_4 = f_shader_new_vec4_float_float_float_float(t_1, t_2, t_3, (1.0f));
S_vec4 t_5 = f_shader_mul_mat4_vec4(v0, t_4);
v6 = t_5;
float t_6 = v6.f3;
if ((t_6 <= (0.0001f))) {
return 0;
}
int64_t t_7 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 16995320465, t_7, v4->len);
float t_8 = v6.f0;
float t_9 = v6.f3;
float t_10 = v6.f1;
float t_11 = v6.f3;
S_vec2 t_12 = f_shader_new_vec2_float_float(((((t_8 / t_9) * (0.5f)) + (0.5f)) * v2), (((1.0f) - (((t_10 / t_11) * (0.5f)) + (0.5f))) * v3));
((S_vec2 *)v4->p)[t_7] = t_12;
return 1;
}
static inline uint8_t f_hit_sprite_lay(S_mat4 v0, S_sprite_lay_SpriteCorners v1, float v2, float v3, float v4, float v5, tn_arr * v6, int32_t v7, int32_t v8, float v9, uint8_t v10) {
tn_arr * v11;
int32_t v12;
uint8_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
float v18;
float v19;
S_vec2 v20;
S_vec2 v21;
S_vec2 v22;
int32_t v23;
uint8_t v24;
uint8_t v25;
int32_t v26;
S_vec2 v27;
S_vec2 v28;
float v29;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_vec2 t_2 = f_shader_new_vec2_float_float((0.0f), (0.0f));
tn_arr * t_3 = f_shader_fill_vec2(4, t_2);
v11 = t_3;
S_vec3 t_4 = v1.f0;
uint8_t t_5 = f__screen_sprite_lay(v0, t_4, v4, v5, v11, 0);
uint8_t t_6 = (!t_5);
if (!t_6) {
S_vec3 t_7 = v1.f1;
uint8_t t_8 = f__screen_sprite_lay(v0, t_7, v4, v5, v11, 1);
t_6 = (!t_8);
}
uint8_t t_9 = t_6;
if (!t_9) {
S_vec3 t_10 = v1.f2;
uint8_t t_11 = f__screen_sprite_lay(v0, t_10, v4, v5, v11, 2);
t_9 = (!t_11);
}
uint8_t t_12 = t_9;
if (!t_12) {
S_vec3 t_13 = v1.f3;
uint8_t t_14 = f__screen_sprite_lay(v0, t_13, v4, v5, v11, 3);
t_12 = (!t_14);
}
if (t_12) {
uint8_t t_15 = 0;
tn_release(mark); tn_del_out(dr_1); return t_15;
}
int32_t t_16 = v6->len;
if ((t_16 > 0)) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_17), 0)) tn_panic(217, 16995320474, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(2, t_17, &t_18), 0)) tn_panic(217, 16995320474, 0, 0);
v12 = t_18;
v13 = 0;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_19), 0)) tn_panic(217, 16995320476, 0, 0);
int32_t t_20 = t_19;
int64_t l_21 = v6->len; void *d_21 = (void *)v6->p;
int64_t l_22 = v11->len; void *d_22 = (void *)v11->p;
{
for (v14 = 0; v14 < t_20; v14++) {
int32_t t_23;
uint8_t t_24 = (v14 <= v7);
switch (t_24) {
case INT64_C(1):
{
t_23 = v14;
break;
}
default: {
int32_t t_25;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_26), 0)) tn_panic(217, 16995320477, 0, 0);
uint8_t t_27 = (v14 <= t_26);
switch (t_27) {
case INT64_C(1):
{
t_25 = v7;
break;
}
default: {
int32_t t_28;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_29), 0)) tn_panic(217, 16995320477, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, v8, &t_30), 0)) tn_panic(217, 16995320477, 0, 0);
uint8_t t_31 = (v14 <= t_30);
switch (t_31) {
case INT64_C(1):
{
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_32), 0)) tn_panic(217, 16995320477, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, v8, &t_33), 0)) tn_panic(217, 16995320477, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_sub_overflow(t_33, v14, &t_34), 0)) tn_panic(217, 16995320477, 0, 0);
t_28 = t_34;
break;
}
default: {
t_28 = 0;
break;
}
}
t_25 = t_28;
break;
}
}
t_23 = t_25;
break;
}
}
v15 = t_23;
int32_t t_35;
uint8_t t_36 = (v14 <= v7);
switch (t_36) {
case INT64_C(1):
{
t_35 = 0;
break;
}
default: {
int32_t t_37;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_38), 0)) tn_panic(217, 16995320478, 0, 0);
uint8_t t_39 = (v14 <= t_38);
switch (t_39) {
case INT64_C(1):
{
int32_t t_40; if (__builtin_expect(__builtin_sub_overflow(v14, v7, &t_40), 0)) tn_panic(217, 16995320478, 0, 0);
t_37 = t_40;
break;
}
default: {
int32_t t_41;
int32_t t_42; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_42), 0)) tn_panic(217, 16995320478, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, v8, &t_43), 0)) tn_panic(217, 16995320478, 0, 0);
uint8_t t_44 = (v14 <= t_43);
switch (t_44) {
case INT64_C(1):
{
t_41 = v8;
break;
}
default: {
int32_t t_45; if (__builtin_expect(__builtin_sub_overflow(v12, v14, &t_45), 0)) tn_panic(217, 16995320478, 0, 0);
t_41 = t_45;
break;
}
}
t_37 = t_41;
break;
}
}
t_35 = t_37;
break;
}
}
v16 = t_35;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_46), 0)) tn_panic(217, 16995320479, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_mul_overflow(v16, t_46, &t_47), 0)) tn_panic(217, 16995320479, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, v15, &t_48), 0)) tn_panic(217, 16995320479, 0, 0);
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(t_48, 4, &t_49), 0)) tn_panic(217, 16995320479, 0, 0);
v17 = t_49;
int64_t t_50 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_21, 0)) tn_panic(1, 16995320480, t_50, l_21);
float t_51 = ((float *)d_21)[t_50];
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v17, 2, &t_52), 0)) tn_panic(217, 16995320480, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_21, 0)) tn_panic(1, 16995320480, t_53, l_21);
float t_54 = ((float *)d_21)[t_53];
v18 = (t_51 + (t_54 * v9));
float t_55;
uint8_t t_56 = v10;
switch (t_56) {
case INT64_C(1):
{
t_55 = ((1.0f) - v18);
break;
}
default: {
t_55 = v18;
break;
}
}
v19 = t_55;
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v17, 1, &t_57), 0)) tn_panic(217, 16995320482, 0, 0);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_21, 0)) tn_panic(1, 16995320482, t_58, l_21);
float t_59 = ((float *)d_21)[t_58];
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v17, 3, &t_60), 0)) tn_panic(217, 16995320482, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_21, 0)) tn_panic(1, 16995320482, t_61, l_21);
float t_62 = ((float *)d_21)[t_61];
S_vec2 t_63 = f_shader_new_vec2_float_float(v19, (t_59 + (t_62 * v9)));
S_vec3 t_64 = f__inside_sprite_lay(v1, t_63);
uint8_t t_65 = f__screen_sprite_lay(v0, t_64, v4, v5, v11, 1);
if ((!t_65)) {
uint8_t t_66 = 0;
tn_release(mark); tn_del_out(dr_1); return t_66;
}
int64_t t_67 = (int64_t)0;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_22, 0)) tn_panic(1, 16995320483, t_67, l_22);
S_vec2 t_68 = ((S_vec2 *)d_22)[t_67];
v20 = t_68;
int64_t t_69 = (int64_t)1;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_22, 0)) tn_panic(1, 16995320484, t_69, l_22);
S_vec2 t_70 = ((S_vec2 *)d_22)[t_69];
v21 = t_70;
uint8_t t_71 = (v14 > 0);
if (t_71) {
float t_72 = v20.f1;
float t_73 = v21.f1;
t_71 = (((uint8_t)tn_lt_f32(v3, t_72)) != ((uint8_t)tn_lt_f32(v3, t_73)));
}
uint8_t t_74 = t_71;
if (t_74) {
float t_75 = v20.f0;
float t_76 = v20.f1;
float t_77 = v21.f0;
float t_78 = v20.f0;
float t_79 = v21.f1;
float t_80 = v20.f1;
t_74 = ((uint8_t)tn_lt_f32(v2, (t_75 + (((v3 - t_76) * (t_77 - t_78)) / (t_79 - t_80)))));
}
if (t_74) {
v13 = (!v13);
}
int64_t t_81 = (int64_t)0;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_22, 0)) tn_panic(1, 16995320486, t_81, l_22);
((S_vec2 *)d_22)[t_81] = v21;
}

}

uint8_t t_82 = v13;
tn_release(mark); tn_del_out(dr_1); return t_82;
}
int64_t t_83 = (int64_t)0;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320490, t_83, v11->len);
float t_84 = ((S_vec2 *)v11->p)[t_83].f0;
int64_t t_85 = (int64_t)2;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320490, t_85, v11->len);
float t_86 = ((S_vec2 *)v11->p)[t_85].f0;
int64_t t_87 = (int64_t)0;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320490, t_87, v11->len);
float t_88 = ((S_vec2 *)v11->p)[t_87].f1;
int64_t t_89 = (int64_t)2;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320490, t_89, v11->len);
float t_90 = ((S_vec2 *)v11->p)[t_89].f1;
S_vec2 t_91 = f_shader_new_vec2_float_float(((t_84 + t_86) * (0.5f)), ((t_88 + t_90) * (0.5f)));
v22 = t_91;
int64_t l_92 = v11->len; void *d_92 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_92), 1), 1, 1.0)) {
for (v23 = 0; v23 < 4; v23++) {
int64_t t_93 = (int64_t)v23;
float t_94 = v22.f0;
int64_t t_95 = (int64_t)v23;
float t_96 = ((S_vec2 *)d_92)[t_95].f0;
float t_97 = v22.f0;
float t_98 = v22.f1;
int64_t t_99 = (int64_t)v23;
float t_100 = ((S_vec2 *)d_92)[t_99].f1;
float t_101 = v22.f1;
S_vec2 t_102 = f_shader_new_vec2_float_float((t_94 + ((t_96 - t_97) * (0.7f))), (t_98 + ((t_100 - t_101) * (0.7f))));
((S_vec2 *)d_92)[t_93] = t_102;
}
} else {
for (v23 = 0; v23 < 4; v23++) {
int64_t t_103 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_92, 0)) tn_panic(1, 16995320491, t_103, l_92);
float t_104 = v22.f0;
int64_t t_105 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_92, 0)) tn_panic(1, 16995320491, t_105, l_92);
float t_106 = ((S_vec2 *)d_92)[t_105].f0;
float t_107 = v22.f0;
float t_108 = v22.f1;
int64_t t_109 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)l_92, 0)) tn_panic(1, 16995320491, t_109, l_92);
float t_110 = ((S_vec2 *)d_92)[t_109].f1;
float t_111 = v22.f1;
S_vec2 t_112 = f_shader_new_vec2_float_float((t_104 + ((t_106 - t_107) * (0.7f))), (t_108 + ((t_110 - t_111) * (0.7f))));
((S_vec2 *)d_92)[t_103] = t_112;
}

}

v24 = 0;
v25 = 0;
int64_t l_113 = v11->len; void *d_113 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_113), 1), 1, 1.0)) {
for (v26 = 0; v26 < 4; v26++) {
S_vec2 t_114 = ((S_vec2 *)d_113)[(int64_t)v26];
v27 = t_114;
int32_t t_115 = (v26 + 1);
int64_t t_116 = (int64_t)(t_115 % 4);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_113, 0)) tn_panic(1, 16995320496, t_116, l_113);
S_vec2 t_117 = ((S_vec2 *)d_113)[t_116];
v28 = t_117;
float t_118 = v28.f0;
float t_119 = v27.f0;
float t_120 = v27.f1;
float t_121 = v28.f1;
float t_122 = v27.f1;
float t_123 = v27.f0;
v29 = (((t_118 - t_119) * (v3 - t_120)) - ((t_121 - t_122) * (v2 - t_123)));
if (((uint8_t)tn_lt_f32((0.0f), v29))) {
v24 = 1;
}
if (((uint8_t)tn_lt_f32(v29, (0.0f)))) {
v25 = 1;
}
}
} else {
for (v26 = 0; v26 < 4; v26++) {
int64_t t_124 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)l_113, 0)) tn_panic(1, 16995320495, t_124, l_113);
S_vec2 t_125 = ((S_vec2 *)d_113)[t_124];
v27 = t_125;
int32_t t_126 = (v26 + 1);
int64_t t_127 = (int64_t)(t_126 % 4);
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)l_113, 0)) tn_panic(1, 16995320496, t_127, l_113);
S_vec2 t_128 = ((S_vec2 *)d_113)[t_127];
v28 = t_128;
float t_129 = v28.f0;
float t_130 = v27.f0;
float t_131 = v27.f1;
float t_132 = v28.f1;
float t_133 = v27.f1;
float t_134 = v27.f0;
v29 = (((t_129 - t_130) * (v3 - t_131)) - ((t_132 - t_133) * (v2 - t_134)));
if (((uint8_t)tn_lt_f32((0.0f), v29))) {
v24 = 1;
}
if (((uint8_t)tn_lt_f32(v29, (0.0f)))) {
v25 = 1;
}
}

}

uint8_t t_135 = v24;
if (t_135) {
t_135 = v25;
}
uint8_t t_136 = (!t_135);
tn_release(mark); tn_del_out(dr_1); return t_136;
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 21307064420, t_4, t_2->len);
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
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v5, t_15, &t_16), 0)) tn_panic(217, 21307064425, 0, 0);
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
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 21307064423, t_20, t_19->len);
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
int32_t t_27; if (__builtin_expect(__builtin_sub_overflow(v5, t_26, &t_27), 0)) tn_panic(217, 21307064425, 0, 0);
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
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_31->len, 0)) tn_panic(1, 21307064428, t_33, t_31->len);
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 21307064434, t_7, t_6->len);
S_game_rows_At t_8 = ((S_game_rows_At *)t_6->p)[t_7];
S_game_rows_At t_9 = t_8;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
static inline S_vec2 f_shader_swz_vec4_xy(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
return ((S_vec2){ .f0 = t_1, .f1 = t_2 });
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
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3) {
return ((S_vec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec2 f_shader_new_vec2_float_float(float v0, float v1) {
return ((S_vec2){ .f0 = v0, .f1 = v1 });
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
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1) {
float t_1 = v0.f0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1.f0;
float t_4 = v1.f1;
float t_5 = v0.f2.f0;
float t_6 = v1.f2;
float t_7 = v0.f3.f0;
float t_8 = v1.f3;
float t_9 = v0.f0.f1;
float t_10 = v1.f0;
float t_11 = v0.f1.f1;
float t_12 = v1.f1;
float t_13 = v0.f2.f1;
float t_14 = v1.f2;
float t_15 = v0.f3.f1;
float t_16 = v1.f3;
float t_17 = v0.f0.f2;
float t_18 = v1.f0;
float t_19 = v0.f1.f2;
float t_20 = v1.f1;
float t_21 = v0.f2.f2;
float t_22 = v1.f2;
float t_23 = v0.f3.f2;
float t_24 = v1.f3;
float t_25 = v0.f0.f3;
float t_26 = v1.f0;
float t_27 = v0.f1.f3;
float t_28 = v1.f1;
float t_29 = v0.f2.f3;
float t_30 = v1.f2;
float t_31 = v0.f3.f3;
float t_32 = v1.f3;
S_vec4 t_33 = (S_vec4){ .f0 = ((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)) + (t_7 * t_8)), .f1 = ((((t_9 * t_10) + (t_11 * t_12)) + (t_13 * t_14)) + (t_15 * t_16)), .f2 = ((((t_17 * t_18) + (t_19 * t_20)) + (t_21 * t_22)) + (t_23 * t_24)), .f3 = ((((t_25 * t_26) + (t_27 * t_28)) + (t_29 * t_30)) + (t_31 * t_32)) };
return t_33;
}
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return (((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6));
}
static inline S_vec3 f_shader_fn_cross_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f1;
float t_2 = v1.f2;
float t_3 = v0.f2;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f0;
float t_7 = v0.f0;
float t_8 = v1.f2;
float t_9 = v0.f0;
float t_10 = v1.f1;
float t_11 = v0.f1;
float t_12 = v1.f0;
S_vec3 t_13 = (S_vec3){ .f0 = ((t_1 * t_2) - (t_3 * t_4)), .f1 = ((t_5 * t_6) - (t_7 * t_8)), .f2 = ((t_9 * t_10) - (t_11 * t_12)) };
return t_13;
}
static inline tn_arr * f_shader_fill_vec3(int32_t v0, S_vec3 v1) { return tn_arr_fill(v0 > 0 ? v0 : 0, &v1, sizeof(S_vec3), 16777217); }
static inline tn_arr * f_shader_fill_vec2(int32_t v0, S_vec2 v1) { return tn_arr_fill(v0 > 0 ? v0 : 0, &v1, sizeof(S_vec2), 16777217); }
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
typedef struct vec4 { float x; float y; float z; float w; } vec4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(vec4) == 4);
FL_STATIC_ASSERT(offsetof(vec4, x) == 0);
FL_STATIC_ASSERT(offsetof(vec4, y) == 4);
FL_STATIC_ASSERT(offsetof(vec4, z) == 8);
FL_STATIC_ASSERT(offsetof(vec4, w) == 12);
typedef struct mat4 { vec4 x; vec4 y; vec4 z; vec4 w; } mat4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(mat4) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(mat4) == 4);
FL_STATIC_ASSERT(offsetof(mat4, x) == 0);
FL_STATIC_ASSERT(offsetof(mat4, y) == 16);
FL_STATIC_ASSERT(offsetof(mat4, z) == 32);
FL_STATIC_ASSERT(offsetof(mat4, w) == 48);
typedef struct vec2 { float x; float y; } vec2; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec2) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(vec2) == 4);
FL_STATIC_ASSERT(offsetof(vec2, x) == 0);
FL_STATIC_ASSERT(offsetof(vec2, y) == 4);
typedef struct SpriteShade { int32_t mode; float blob_w; float blob_h; float blob_alpha; float height; float right; float front; float deep; int32_t is_lit; } SpriteShade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteShade) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteShade) == 4);
FL_STATIC_ASSERT(offsetof(SpriteShade, mode) == 0);
FL_STATIC_ASSERT(offsetof(SpriteShade, blob_w) == 4);
FL_STATIC_ASSERT(offsetof(SpriteShade, blob_h) == 8);
FL_STATIC_ASSERT(offsetof(SpriteShade, blob_alpha) == 12);
FL_STATIC_ASSERT(offsetof(SpriteShade, height) == 16);
FL_STATIC_ASSERT(offsetof(SpriteShade, right) == 20);
FL_STATIC_ASSERT(offsetof(SpriteShade, front) == 24);
FL_STATIC_ASSERT(offsetof(SpriteShade, deep) == 28);
FL_STATIC_ASSERT(offsetof(SpriteShade, is_lit) == 32);
typedef struct SpriteUsual { int32_t picture_w; int32_t picture_h; int32_t across; int32_t down; int32_t shade; int32_t is_lit; int32_t is_structure; int32_t flies; int32_t is_soft; } SpriteUsual; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteUsual) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteUsual) == 4);
FL_STATIC_ASSERT(offsetof(SpriteUsual, picture_w) == 0);
FL_STATIC_ASSERT(offsetof(SpriteUsual, picture_h) == 4);
FL_STATIC_ASSERT(offsetof(SpriteUsual, across) == 8);
FL_STATIC_ASSERT(offsetof(SpriteUsual, down) == 12);
FL_STATIC_ASSERT(offsetof(SpriteUsual, shade) == 16);
FL_STATIC_ASSERT(offsetof(SpriteUsual, is_lit) == 20);
FL_STATIC_ASSERT(offsetof(SpriteUsual, is_structure) == 24);
FL_STATIC_ASSERT(offsetof(SpriteUsual, flies) == 28);
FL_STATIC_ASSERT(offsetof(SpriteUsual, is_soft) == 32);
typedef struct SpriteForm { int32_t frame_w; int32_t frame_h; int32_t facings; int32_t mode; float anchor_x; float anchor_y; float width; float height; float right; float front; float nearer; float lift; float corpse; int32_t is_mirrored; int32_t has_team; int32_t turns; int32_t is_structure; } SpriteForm; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteForm) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteForm) == 4);
FL_STATIC_ASSERT(offsetof(SpriteForm, frame_w) == 0);
FL_STATIC_ASSERT(offsetof(SpriteForm, frame_h) == 4);
FL_STATIC_ASSERT(offsetof(SpriteForm, facings) == 8);
FL_STATIC_ASSERT(offsetof(SpriteForm, mode) == 12);
FL_STATIC_ASSERT(offsetof(SpriteForm, anchor_x) == 16);
FL_STATIC_ASSERT(offsetof(SpriteForm, anchor_y) == 20);
FL_STATIC_ASSERT(offsetof(SpriteForm, width) == 24);
FL_STATIC_ASSERT(offsetof(SpriteForm, height) == 28);
FL_STATIC_ASSERT(offsetof(SpriteForm, right) == 32);
FL_STATIC_ASSERT(offsetof(SpriteForm, front) == 36);
FL_STATIC_ASSERT(offsetof(SpriteForm, nearer) == 40);
FL_STATIC_ASSERT(offsetof(SpriteForm, lift) == 44);
FL_STATIC_ASSERT(offsetof(SpriteForm, corpse) == 48);
FL_STATIC_ASSERT(offsetof(SpriteForm, is_mirrored) == 52);
FL_STATIC_ASSERT(offsetof(SpriteForm, has_team) == 56);
FL_STATIC_ASSERT(offsetof(SpriteForm, turns) == 60);
FL_STATIC_ASSERT(offsetof(SpriteForm, is_structure) == 64);
typedef struct SpriteClip { int32_t start; int32_t count; float fps; int32_t loops; int32_t is_there; } SpriteClip; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteClip) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteClip) == 4);
FL_STATIC_ASSERT(offsetof(SpriteClip, start) == 0);
FL_STATIC_ASSERT(offsetof(SpriteClip, count) == 4);
FL_STATIC_ASSERT(offsetof(SpriteClip, fps) == 8);
FL_STATIC_ASSERT(offsetof(SpriteClip, loops) == 12);
FL_STATIC_ASSERT(offsetof(SpriteClip, is_there) == 16);
typedef struct SpriteEye { vec3 right; vec3 up; vec3 forward; vec3 side; vec3 front; vec3 caster; float raised; int32_t in_tiles; int32_t quality; } SpriteEye; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteEye) == 84);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteEye) == 4);
FL_STATIC_ASSERT(offsetof(SpriteEye, right) == 0);
FL_STATIC_ASSERT(offsetof(SpriteEye, up) == 12);
FL_STATIC_ASSERT(offsetof(SpriteEye, forward) == 24);
FL_STATIC_ASSERT(offsetof(SpriteEye, side) == 36);
FL_STATIC_ASSERT(offsetof(SpriteEye, front) == 48);
FL_STATIC_ASSERT(offsetof(SpriteEye, caster) == 60);
FL_STATIC_ASSERT(offsetof(SpriteEye, raised) == 72);
FL_STATIC_ASSERT(offsetof(SpriteEye, in_tiles) == 76);
FL_STATIC_ASSERT(offsetof(SpriteEye, quality) == 80);
typedef struct SpriteCell { float u0; float v0; float u1; float v1; int32_t is_mirrored; } SpriteCell; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteCell) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteCell) == 4);
FL_STATIC_ASSERT(offsetof(SpriteCell, u0) == 0);
FL_STATIC_ASSERT(offsetof(SpriteCell, v0) == 4);
FL_STATIC_ASSERT(offsetof(SpriteCell, u1) == 8);
FL_STATIC_ASSERT(offsetof(SpriteCell, v1) == 12);
FL_STATIC_ASSERT(offsetof(SpriteCell, is_mirrored) == 16);
typedef struct SpriteShow { vec3 at; vec3 facing; float u0; float v0; float u1; float v1; float page_u0; float page_v0; float page_u1; float page_v1; float fade; float bend; int32_t tint; int32_t team; int32_t columns; int32_t rows; int32_t is_mirrored; int32_t is_dead; int32_t is_packed; int32_t is_framed; } SpriteShow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteShow) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteShow) == 4);
FL_STATIC_ASSERT(offsetof(SpriteShow, at) == 0);
FL_STATIC_ASSERT(offsetof(SpriteShow, facing) == 12);
FL_STATIC_ASSERT(offsetof(SpriteShow, u0) == 24);
FL_STATIC_ASSERT(offsetof(SpriteShow, v0) == 28);
FL_STATIC_ASSERT(offsetof(SpriteShow, u1) == 32);
FL_STATIC_ASSERT(offsetof(SpriteShow, v1) == 36);
FL_STATIC_ASSERT(offsetof(SpriteShow, page_u0) == 40);
FL_STATIC_ASSERT(offsetof(SpriteShow, page_v0) == 44);
FL_STATIC_ASSERT(offsetof(SpriteShow, page_u1) == 48);
FL_STATIC_ASSERT(offsetof(SpriteShow, page_v1) == 52);
FL_STATIC_ASSERT(offsetof(SpriteShow, fade) == 56);
FL_STATIC_ASSERT(offsetof(SpriteShow, bend) == 60);
FL_STATIC_ASSERT(offsetof(SpriteShow, tint) == 64);
FL_STATIC_ASSERT(offsetof(SpriteShow, team) == 68);
FL_STATIC_ASSERT(offsetof(SpriteShow, columns) == 72);
FL_STATIC_ASSERT(offsetof(SpriteShow, rows) == 76);
FL_STATIC_ASSERT(offsetof(SpriteShow, is_mirrored) == 80);
FL_STATIC_ASSERT(offsetof(SpriteShow, is_dead) == 84);
FL_STATIC_ASSERT(offsetof(SpriteShow, is_packed) == 88);
FL_STATIC_ASSERT(offsetof(SpriteShow, is_framed) == 92);
typedef struct SpriteSpot { float x; float y; float z; float u; float v; uint32_t colour; uint32_t team; float at_x; float at_y; float at_z; float upright; } SpriteSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpriteSpot) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(SpriteSpot) == 4);
FL_STATIC_ASSERT(offsetof(SpriteSpot, x) == 0);
FL_STATIC_ASSERT(offsetof(SpriteSpot, y) == 4);
FL_STATIC_ASSERT(offsetof(SpriteSpot, z) == 8);
FL_STATIC_ASSERT(offsetof(SpriteSpot, u) == 12);
FL_STATIC_ASSERT(offsetof(SpriteSpot, v) == 16);
FL_STATIC_ASSERT(offsetof(SpriteSpot, colour) == 20);
FL_STATIC_ASSERT(offsetof(SpriteSpot, team) == 24);
FL_STATIC_ASSERT(offsetof(SpriteSpot, at_x) == 28);
FL_STATIC_ASSERT(offsetof(SpriteSpot, at_y) == 32);
FL_STATIC_ASSERT(offsetof(SpriteSpot, at_z) == 36);
FL_STATIC_ASSERT(offsetof(SpriteSpot, upright) == 40);
typedef struct LaidPiece { int32_t kind; int32_t first; int32_t count; int32_t layer; int32_t flags; float key; } LaidPiece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LaidPiece) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(LaidPiece) == 4);
FL_STATIC_ASSERT(offsetof(LaidPiece, kind) == 0);
FL_STATIC_ASSERT(offsetof(LaidPiece, first) == 4);
FL_STATIC_ASSERT(offsetof(LaidPiece, count) == 8);
FL_STATIC_ASSERT(offsetof(LaidPiece, layer) == 12);
FL_STATIC_ASSERT(offsetof(LaidPiece, flags) == 16);
FL_STATIC_ASSERT(offsetof(LaidPiece, key) == 20);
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
#ifndef FL_TYPE_fl_arr_TextSpot
#define FL_TYPE_fl_arr_TextSpot
typedef struct { TextSpot *ptr; int64_t len; } fl_arr_TextSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TextSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_i8
#define FL_TYPE_fl_arr_i8
typedef struct { int8_t *ptr; int64_t len; } fl_arr_i8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec2
#define FL_TYPE_fl_arr_vec2
typedef struct { vec2 *ptr; int64_t len; } fl_arr_vec2;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec2) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpriteClip
#define FL_TYPE_fl_arr_SpriteClip
typedef struct { SpriteClip *ptr; int64_t len; } fl_arr_SpriteClip;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpriteClip) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpriteSpot
#define FL_TYPE_fl_arr_SpriteSpot
typedef struct { SpriteSpot *ptr; int64_t len; } fl_arr_SpriteSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpriteSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LaidPiece
#define FL_TYPE_fl_arr_LaidPiece
typedef struct { LaidPiece *ptr; int64_t len; } fl_arr_LaidPiece;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LaidPiece) == FL_ALIGNOF(int64_t));
#endif
int32_t nemi_fdg_sprites_usual(fl_arr_u8 texts, fl_arr_TextSpot spots, int32_t now);
SpriteShade nemi_fdg_sprite_shade(fl_arr_u8 texts, fl_arr_TextSpot spots, bool fixed, SpriteUsual u, bool flat, float width, float height);
SpriteForm nemi_fdg_sprite_form(fl_arr_u8 texts, fl_arr_TextSpot spots, bool fixed, SpriteUsual u, fl_arr_SpriteClip clips);
SpriteEye nemi_fdg_sprite_eye(vec3 from, vec3 target, vec3 sun, float turn, float raised, int32_t in_tiles, int32_t quality);
SpriteCell nemi_fdg_sprite_cell(SpriteForm f, SpriteClip c, SpriteEye e, vec3 way, double since, int32_t picture_w, int32_t picture_h);
vec3 nemi_fdg_sprite_top(SpriteForm f, SpriteEye e, vec3 at);
bool nemi_fdg_sprite_hit(SpriteForm f, SpriteEye e, vec3 at, vec3 way, fl_arr_f32 frame, mat4 view, float x, float y, float w, float h, fl_arr_f32 net, int32_t columns, int32_t rows, float bend);
int64_t nemi_fdg_sprite_lay(int32_t w, int32_t h, fl_arr_u8 flags, fl_arr_i8 level, fl_arr_i16 height, fl_arr_i16 corner, SpriteEye e, SpriteForm f, SpriteShade s, SpriteShow show, fl_arr_f32 frame, fl_arr_f32 net, fl_arr_vec2 shape, fl_arr_f32 sheet, fl_arr_SpriteSpot spots, fl_arr_LaidPiece pieces);
static inline vec3 fl_out_vec3(S_vec3 v) { vec3 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
static inline S_mat4 fl_in_mat4(mat4 v) { S_mat4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(mat4) == sizeof(S_mat4));
static inline SpriteShade fl_out_SpriteShade(S_sprite_file_SpriteShade v) { SpriteShade r; memcpy(&r, &v, sizeof r); return r; }
static inline S_sprite_file_SpriteShade fl_in_SpriteShade(SpriteShade v) { S_sprite_file_SpriteShade r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SpriteShade) == sizeof(S_sprite_file_SpriteShade));
static inline S_sprite_file_SpriteUsual fl_in_SpriteUsual(SpriteUsual v) { S_sprite_file_SpriteUsual r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SpriteUsual) == sizeof(S_sprite_file_SpriteUsual));
static inline SpriteForm fl_out_SpriteForm(S_sprite_file_SpriteForm v) { SpriteForm r; memcpy(&r, &v, sizeof r); return r; }
static inline S_sprite_file_SpriteForm fl_in_SpriteForm(SpriteForm v) { S_sprite_file_SpriteForm r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SpriteForm) == sizeof(S_sprite_file_SpriteForm));
static inline S_sprite_file_SpriteClip fl_in_SpriteClip(SpriteClip v) { S_sprite_file_SpriteClip r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SpriteClip) == sizeof(S_sprite_file_SpriteClip));
static inline SpriteEye fl_out_SpriteEye(S_sprite_lay_SpriteEye v) { SpriteEye r; memcpy(&r, &v, sizeof r); return r; }
static inline S_sprite_lay_SpriteEye fl_in_SpriteEye(SpriteEye v) { S_sprite_lay_SpriteEye r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SpriteEye) == sizeof(S_sprite_lay_SpriteEye));
static inline SpriteCell fl_out_SpriteCell(S_sprite_lay_SpriteCell v) { SpriteCell r; memcpy(&r, &v, sizeof r); return r; }
static inline S_sprite_lay_SpriteShow fl_in_SpriteShow(SpriteShow v) { S_sprite_lay_SpriteShow r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SpriteShow) == sizeof(S_sprite_lay_SpriteShow));
__attribute__((visibility("default"))) int32_t nemi_fdg_sprites_usual(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t x = f_usual_view_sprites(q0, q1, q2);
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
__attribute__((visibility("default"))) SpriteShade nemi_fdg_sprite_shade(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, bool fl_a2, SpriteUsual fl_a3, bool fl_a4, float fl_a5, float fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		S_sprite_file_SpriteUsual q3 = fl_in_SpriteUsual(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		S_sprite_file_SpriteShade x = f_shade_view_sprites(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		SpriteShade r = fl_out_SpriteShade(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SpriteShade r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) SpriteForm nemi_fdg_sprite_form(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, bool fl_a2, SpriteUsual fl_a3, fl_arr_SpriteClip fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		S_sprite_file_SpriteUsual q3 = fl_in_SpriteUsual(fl_a3);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_sprite_file_SpriteClip));
		S_sprite_file_SpriteForm x = f_form_view_sprites(q0, q1, q2, q3, q4);
		tn_lib_ok();
		SpriteForm r = fl_out_SpriteForm(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SpriteForm r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) SpriteEye nemi_fdg_sprite_eye(vec3 fl_a0, vec3 fl_a1, vec3 fl_a2, float fl_a3, float fl_a4, int32_t fl_a5, int32_t fl_a6) {
	{
		tn_lib_ok(); // a short call
		S_sprite_lay_SpriteEye x = f_eye_view_sprites(fl_in_vec3(fl_a0), fl_in_vec3(fl_a1), fl_in_vec3(fl_a2), (float)(fl_a3), (float)(fl_a4), (int32_t)(fl_a5), (int32_t)(fl_a6));
		return fl_out_SpriteEye(x);
	}
}
__attribute__((visibility("default"))) SpriteCell nemi_fdg_sprite_cell(SpriteForm fl_a0, SpriteClip fl_a1, SpriteEye fl_a2, vec3 fl_a3, double fl_a4, int32_t fl_a5, int32_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_sprite_file_SpriteForm q0 = fl_in_SpriteForm(fl_a0);
		S_sprite_file_SpriteClip q1 = fl_in_SpriteClip(fl_a1);
		S_sprite_lay_SpriteEye q2 = fl_in_SpriteEye(fl_a2);
		S_vec3 q3 = fl_in_vec3(fl_a3);
		double q4 = (double)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		S_sprite_lay_SpriteCell x = f_cell_view_sprites(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		SpriteCell r = fl_out_SpriteCell(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SpriteCell r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) vec3 nemi_fdg_sprite_top(SpriteForm fl_a0, SpriteEye fl_a1, vec3 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_sprite_file_SpriteForm q0 = fl_in_SpriteForm(fl_a0);
		S_sprite_lay_SpriteEye q1 = fl_in_SpriteEye(fl_a1);
		S_vec3 q2 = fl_in_vec3(fl_a2);
		S_vec3 x = f_top_view_sprites(q0, q1, q2);
		tn_lib_ok();
		vec3 r = fl_out_vec3(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	vec3 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_sprite_hit(SpriteForm fl_a0, SpriteEye fl_a1, vec3 fl_a2, vec3 fl_a3, fl_arr_f32 fl_a4, mat4 fl_a5, float fl_a6, float fl_a7, float fl_a8, float fl_a9, fl_arr_f32 fl_a10, int32_t fl_a11, int32_t fl_a12, float fl_a13) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_sprite_file_SpriteForm q0 = fl_in_SpriteForm(fl_a0);
		S_sprite_lay_SpriteEye q1 = fl_in_SpriteEye(fl_a1);
		S_vec3 q2 = fl_in_vec3(fl_a2);
		S_vec3 q3 = fl_in_vec3(fl_a3);
		S_mat4 q5 = fl_in_mat4(fl_a5);
		float q6 = (float)(fl_a6);
		float q7 = (float)(fl_a7);
		float q8 = (float)(fl_a8);
		float q9 = (float)(fl_a9);
		int32_t q11 = (int32_t)(fl_a11);
		int32_t q12 = (int32_t)(fl_a12);
		float q13 = (float)(fl_a13);
		int room = tn_lib_room(2);
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(float));
		uint8_t x = f_hit_view_sprites(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_sprite_lay(int32_t fl_a0, int32_t fl_a1, fl_arr_u8 fl_a2, fl_arr_i8 fl_a3, fl_arr_i16 fl_a4, fl_arr_i16 fl_a5, SpriteEye fl_a6, SpriteForm fl_a7, SpriteShade fl_a8, SpriteShow fl_a9, fl_arr_f32 fl_a10, fl_arr_f32 fl_a11, fl_arr_vec2 fl_a12, fl_arr_f32 fl_a13, fl_arr_SpriteSpot fl_a14, fl_arr_LaidPiece fl_a15) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		S_sprite_lay_SpriteEye q6 = fl_in_SpriteEye(fl_a6);
		S_sprite_file_SpriteForm q7 = fl_in_SpriteForm(fl_a7);
		S_sprite_file_SpriteShade q8 = fl_in_SpriteShade(fl_a8);
		S_sprite_lay_SpriteShow q9 = fl_in_SpriteShow(fl_a9);
		int room = tn_lib_room(10);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int16_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int16_t));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(float));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(float));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(S_vec2));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(float));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(S_sprite_lay_SpriteSpot));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(S_sprite_lay_LaidPiece));
		int64_t x = f_lay_view_sprites(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15);
		tn_lib_ok();
		int64_t r = (int64_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
