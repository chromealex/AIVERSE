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
typedef struct S_game_data_Node S_game_data_Node;
typedef struct S_game_data__Reader S_game_data__Reader;
typedef struct S_game_data__Builder S_game_data__Builder;
typedef struct S_real_Fix S_real_Fix;
typedef struct S_real_Float S_real_Float;
typedef struct S_real__Digits S_real__Digits;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_city_CityTold S_city_CityTold;
typedef struct S_reflect_Reader S_reflect_Reader;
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
typedef struct S_fx_effect_Triple S_fx_effect_Triple;
typedef struct S_fx_effect_Paint S_fx_effect_Paint;
typedef struct S_fx_effect_Key S_fx_effect_Key;
typedef struct S_fx_effect_ColourKey S_fx_effect_ColourKey;
typedef struct S_fx_effect_Range S_fx_effect_Range;
typedef struct S_fx_effect_Burst S_fx_effect_Burst;
typedef struct S_fx_effect_Noise S_fx_effect_Noise;
typedef struct S_fx_effect_Plane S_fx_effect_Plane;
typedef struct S_fx_effect_Distances S_fx_effect_Distances;
typedef struct S_fx_effect_Collision S_fx_effect_Collision;
typedef struct S_fx_effect_SubEmitter S_fx_effect_SubEmitter;
typedef struct S_fx_effect_Trail S_fx_effect_Trail;
typedef struct S_fx_effect_Light S_fx_effect_Light;
typedef struct S_fx_effect_BySpeed S_fx_effect_BySpeed;
typedef struct S_fx_effect_VelocityOverLife S_fx_effect_VelocityOverLife;
typedef struct S_fx_effect_Force S_fx_effect_Force;
typedef struct S_fx_effect_Limits S_fx_effect_Limits;
typedef struct S_fx_effect_Inherit S_fx_effect_Inherit;
typedef struct S_fx_effect_Sphere S_fx_effect_Sphere;
typedef struct S_fx_effect_Trigger S_fx_effect_Trigger;
typedef struct S_fx_effect_Emitter S_fx_effect_Emitter;
typedef struct S_fx_effect_ForceField S_fx_effect_ForceField;
typedef struct S_fx_effect_MaterialTrack S_fx_effect_MaterialTrack;
typedef struct S_fx_effect_Model S_fx_effect_Model;
typedef struct S_fx_effect_Effect S_fx_effect_Effect;
typedef struct S_fx_write_Out S_fx_write_Out;
typedef struct S_graph_on_card_Sums S_graph_on_card_Sums;
typedef struct S_graph_play_Named S_graph_play_Named;
typedef struct S_graph_play_Play S_graph_play_Play;
typedef struct S_shader_graph_ShaderProgram S_shader_graph_ShaderProgram;
typedef struct S_shader_graph__Graph S_shader_graph__Graph;
typedef struct S_number_prefix_Parsed S_number_prefix_Parsed;
typedef struct S_places__Split S_places__Split;
typedef struct S_shader_nodes_Language S_shader_nodes_Language;
typedef struct S_shader_sums__Word S_shader_sums__Word;
typedef struct S_shader_sums__Sum S_shader_sums__Sum;
typedef struct S_0globals S_0globals;
#if __SIZEOF_POINTER__ == 8
typedef struct S_collections_Heap__640b85ba_4 S_collections_Heap__640b85ba_4;
#else
typedef struct S_collections_Heap__4d16e6a3_4 S_collections_Heap__4d16e6a3_4;
#endif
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
struct S_fx_effect_Triple { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Triple) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Triple, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Triple, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Triple, f2) == 8, "layout");
_Static_assert(sizeof(struct S_fx_effect_Triple) == 12, "layout");
#endif
struct S_fx_effect_Paint { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Paint) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f3) == 12, "layout");
_Static_assert(sizeof(struct S_fx_effect_Paint) == 16, "layout");
#endif
struct S_fx_effect_Key { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Key) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Key, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Key, f1) == 4, "layout");
_Static_assert(sizeof(struct S_fx_effect_Key) == 8, "layout");
#endif
struct S_fx_effect_ColourKey { float f0; S_fx_effect_Paint f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_ColourKey) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ColourKey, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ColourKey, f1) == 4, "layout");
_Static_assert(sizeof(struct S_fx_effect_ColourKey) == 20, "layout");
#endif
struct S_fx_effect_Plane { S_fx_effect_Triple f0; S_fx_effect_Triple f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Plane) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Plane, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Plane, f1) == 12, "layout");
_Static_assert(sizeof(struct S_fx_effect_Plane) == 24, "layout");
#endif
struct S_graph_on_card_Sums { uint64_t f0; uint64_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_on_card_Sums) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_on_card_Sums, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_on_card_Sums, f1) == 8, "layout");
_Static_assert(sizeof(struct S_graph_on_card_Sums) == 16, "layout");
#endif
struct S_number_prefix_Parsed { double f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_number_prefix_Parsed) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_number_prefix_Parsed, f0) == 8, "layout");
_Static_assert(sizeof(struct S_number_prefix_Parsed) == 16, "layout");
#endif
struct S_places__Split { uint64_t f0; int32_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_places__Split) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f2) == 12, "layout");
_Static_assert(sizeof(struct S_places__Split) == 16, "layout");
#endif
typedef struct { int32_t tag; int32_t v0_0; } E_9212486c;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_9212486c) == 8, "layout");
_Static_assert(__builtin_offsetof(E_9212486c, v0_0) == 4, "layout");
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
struct S_game_data_Node { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_game_data_Node) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f0) == 24, "layout");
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
struct S_game_data_Node { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
struct S_game_data__Reader { tn_arr * f0; int32_t f1; int32_t f2; tn_str * f3; tn_arr * f4; int32_t f5; tn_arr * f6; int32_t f7; };
#endif
struct S_game_data__Builder { tn_arr * f0; tn_arr * f1; tn_arr * f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data__Builder) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Builder, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Builder, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Builder, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Builder, f3) == 24, "layout");
#endif
struct S_game_rows_Doc { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Doc) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f2) == 16, "layout");
struct S_reflect_Reader { tn_arr * f0; tn_str * f3; int32_t f1; int32_t f2; int32_t f4; };
_Static_assert((sizeof(struct S_reflect_Reader) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_reflect_Reader, f4) == 24, "layout");
struct S_fx_effect_Range { tn_arr * f2; tn_arr * f3; float f0; float f1; };
_Static_assert((sizeof(struct S_fx_effect_Range) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Range, f1) == 20, "layout");
struct S_fx_effect_Burst { S_fx_effect_Range * f1; float f0; int32_t f2; float f3; float f4; };
_Static_assert((sizeof(struct S_fx_effect_Burst) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Burst, f4) == 20, "layout");
struct S_fx_effect_Noise { S_fx_effect_Range * f0; tn_arr * f11; S_fx_effect_Triple f1; float f2; float f3; int32_t f4; float f5; float f6; float f8; float f9; float f10; uint8_t f7; };
_Static_assert((sizeof(struct S_fx_effect_Noise) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f11) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Noise, f7) == 60, "layout");
struct S_fx_effect_Distances { tn_arr * f3; S_fx_effect_Triple f0; float f1; int32_t f2; };
_Static_assert((sizeof(struct S_fx_effect_Distances) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Distances, f2) == 24, "layout");
struct S_fx_effect_Collision { tn_arr * f8; S_fx_effect_Distances * f13; tn_str * f14; float f1; float f2; float f3; float f4; float f5; float f6; float f9; float f11; S_fx_effect_Triple f12; uint8_t f0; uint8_t f7; uint8_t f10; };
_Static_assert((sizeof(struct S_fx_effect_Collision) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f8) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f13) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f14) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f11) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f12) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f0) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f7) == 69, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Collision, f10) == 70, "layout");
struct S_fx_effect_SubEmitter { tn_str * f1; int32_t f0; float f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; };
_Static_assert((sizeof(struct S_fx_effect_SubEmitter) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f4) == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f5) == 18, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f6) == 19, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_SubEmitter, f7) == 20, "layout");
struct S_fx_effect_Trail { tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_str * f6; float f1; float f2; int32_t f7; int32_t f8; int32_t f13; float f14; float f15; int32_t f16; int32_t f18; uint8_t f0; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f17; };
_Static_assert((sizeof(struct S_fx_effect_Trail) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f1) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f2) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f13) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f14) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f15) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f16) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f18) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f0) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f9) == 69, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f10) == 70, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f11) == 71, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f12) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trail, f17) == 73, "layout");
struct S_fx_effect_Light { tn_arr * f9; tn_arr * f10; S_fx_effect_Paint f1; float f2; float f3; float f4; int32_t f5; uint8_t f0; uint8_t f6; uint8_t f7; uint8_t f8; };
_Static_assert((sizeof(struct S_fx_effect_Light) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f9) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f10) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f5) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f0) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f6) == 49, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f7) == 50, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Light, f8) == 51, "layout");
#else
struct S_reflect_Reader { tn_arr * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; };
struct S_fx_effect_Range { float f0; float f1; tn_arr * f2; tn_arr * f3; };
struct S_fx_effect_Burst { float f0; S_fx_effect_Range * f1; int32_t f2; float f3; float f4; };
struct S_fx_effect_Noise { S_fx_effect_Range * f0; S_fx_effect_Triple f1; float f2; float f3; int32_t f4; float f5; float f6; float f8; float f9; float f10; tn_arr * f11; uint8_t f7; };
struct S_fx_effect_Distances { S_fx_effect_Triple f0; float f1; int32_t f2; tn_arr * f3; };
struct S_fx_effect_Collision { float f1; float f2; float f3; float f4; float f5; float f6; tn_arr * f8; float f9; float f11; S_fx_effect_Triple f12; S_fx_effect_Distances * f13; tn_str * f14; uint8_t f0; uint8_t f7; uint8_t f10; };
struct S_fx_effect_SubEmitter { int32_t f0; tn_str * f1; float f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; };
struct S_fx_effect_Trail { float f1; float f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_str * f6; int32_t f7; int32_t f8; int32_t f13; float f14; float f15; int32_t f16; int32_t f18; uint8_t f0; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f17; };
struct S_fx_effect_Light { S_fx_effect_Paint f1; float f2; float f3; float f4; int32_t f5; tn_arr * f9; tn_arr * f10; uint8_t f0; uint8_t f6; uint8_t f7; uint8_t f8; };
#endif
struct S_fx_effect_BySpeed { S_fx_effect_Range * f1; tn_arr * f2; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_BySpeed) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_BySpeed, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_BySpeed, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_BySpeed, f0) == 16, "layout");
struct S_fx_effect_VelocityOverLife { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; S_fx_effect_Range * f5; S_fx_effect_Range * f6; S_fx_effect_Range * f7; S_fx_effect_Range * f9; S_fx_effect_Range * f10; S_fx_effect_Triple f8; uint8_t f0; uint8_t f4; };
_Static_assert((sizeof(struct S_fx_effect_VelocityOverLife) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f0) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_VelocityOverLife, f4) == 77, "layout");
#else
struct S_fx_effect_VelocityOverLife { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; S_fx_effect_Range * f5; S_fx_effect_Range * f6; S_fx_effect_Range * f7; S_fx_effect_Triple f8; S_fx_effect_Range * f9; S_fx_effect_Range * f10; uint8_t f0; uint8_t f4; };
#endif
struct S_fx_effect_Force { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; uint8_t f0; uint8_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Force) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f4) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Force, f5) == 26, "layout");
#endif
struct S_fx_effect_Limits { S_fx_effect_Range * f1; S_fx_effect_Range * f2; S_fx_effect_Range * f3; uint8_t f0; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Limits) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Limits, f4) == 25, "layout");
#endif
struct S_fx_effect_Inherit { S_fx_effect_Range * f2; uint8_t f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Inherit) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Inherit, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Inherit, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Inherit, f1) == 9, "layout");
#endif
struct S_fx_effect_Sphere { S_fx_effect_Triple f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Sphere) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Sphere, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Sphere, f1) == 12, "layout");
#endif
struct S_fx_effect_Trigger { tn_arr * f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; float f6; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Trigger) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Trigger, f0) == 28, "layout");
struct S_fx_effect_Emitter { tn_str * f3; S_fx_effect_Range * f11; S_fx_effect_Range * f12; S_fx_effect_Range * f13; S_fx_effect_Range * f16; S_fx_effect_Range * f17; S_fx_effect_Range * f18; S_fx_effect_Range * f19; S_fx_effect_Range * f20; S_fx_effect_Range * f26; tn_arr * f28; tn_arr * f29; S_fx_effect_Range * f31; tn_arr * f33; tn_arr * f34; tn_arr * f36; S_fx_effect_Range * f41; S_fx_effect_Range * f42; S_fx_effect_Range * f43; tn_arr * f44; tn_arr * f45; S_fx_effect_Noise * f46; S_fx_effect_Range * f48; S_fx_effect_Collision * f54; tn_arr * f55; S_fx_effect_Trail * f56; S_fx_effect_Light * f57; tn_str * f62; S_fx_effect_Range * f73; S_fx_effect_Range * f74; S_fx_effect_Range * f76; S_fx_effect_Range * f77; S_fx_effect_Range * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; S_fx_effect_Range * f84; S_fx_effect_Range * f85; S_fx_effect_BySpeed * f86; S_fx_effect_VelocityOverLife * f87; S_fx_effect_Force * f88; S_fx_effect_Limits * f89; S_fx_effect_Inherit * f93; S_fx_effect_BySpeed * f94; S_fx_effect_Range * f97; S_fx_effect_Range * f98; tn_arr * f101; tn_arr * f108; S_fx_effect_Trigger * f110; int32_t f0; int32_t f4; int32_t f5; float f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; float f14; S_fx_effect_Triple f21; float f22; int32_t f23; float f24; S_fx_effect_Triple f25; float f27; int32_t f30; S_fx_effect_Triple f32; int32_t f39; S_fx_effect_Triple f40; float f47; float f49; float f50; float f51; S_fx_effect_Triple f53; float f59; float f60; int32_t f61; S_fx_effect_Triple f63; float f64; float f65; float f66; float f68; int32_t f69; float f70; float f71; float f90; float f95; int32_t f96; float f99; float f100; S_fx_effect_Triple f102; float f103; int32_t f104; int32_t f105; float f106; float f107; uint8_t f1; uint8_t f2; uint8_t f15; uint8_t f35; uint8_t f37; uint8_t f38; uint8_t f52; uint8_t f58; uint8_t f67; uint8_t f72; uint8_t f75; uint8_t f83; uint8_t f91; uint8_t f92; uint8_t f109; };
_Static_assert((sizeof(struct S_fx_effect_Emitter) + 7) / 8 == 82, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f11) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f12) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f13) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f16) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f17) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f18) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f19) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f20) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f26) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f28) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f29) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f31) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f33) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f34) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f36) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f41) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f42) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f43) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f44) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f45) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f46) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f48) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f54) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f55) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f56) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f57) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f62) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f73) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f74) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f76) == 240, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f77) == 248, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f78) == 256, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f79) == 264, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f80) == 272, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f81) == 280, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f82) == 288, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f84) == 296, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f85) == 304, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f86) == 312, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f87) == 320, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f88) == 328, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f89) == 336, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f93) == 344, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f94) == 352, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f97) == 360, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f98) == 368, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f101) == 376, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f108) == 384, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f110) == 392, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f0) == 400, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f4) == 404, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f5) == 408, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f6) == 412, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f7) == 416, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f8) == 420, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f9) == 424, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f10) == 428, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f14) == 432, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f21) == 436, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f22) == 448, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f23) == 452, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f24) == 456, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f25) == 460, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f27) == 472, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f30) == 476, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f32) == 480, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f39) == 492, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f40) == 496, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f47) == 508, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f49) == 512, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f50) == 516, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f51) == 520, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f53) == 524, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f59) == 536, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f60) == 540, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f61) == 544, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f63) == 548, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f64) == 560, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f65) == 564, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f66) == 568, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f68) == 572, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f69) == 576, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f70) == 580, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f71) == 584, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f90) == 588, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f95) == 592, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f96) == 596, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f99) == 600, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f100) == 604, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f102) == 608, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f103) == 620, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f104) == 624, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f105) == 628, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f106) == 632, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f107) == 636, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f1) == 640, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f2) == 641, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f15) == 642, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f35) == 643, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f37) == 644, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f38) == 645, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f52) == 646, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f58) == 647, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f67) == 648, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f72) == 649, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f75) == 650, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f83) == 651, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f91) == 652, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f92) == 653, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Emitter, f109) == 654, "layout");
#else
struct S_fx_effect_Emitter { int32_t f0; tn_str * f3; int32_t f4; int32_t f5; float f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; S_fx_effect_Range * f11; S_fx_effect_Range * f12; S_fx_effect_Range * f13; float f14; S_fx_effect_Range * f16; S_fx_effect_Range * f17; S_fx_effect_Range * f18; S_fx_effect_Range * f19; S_fx_effect_Range * f20; S_fx_effect_Triple f21; float f22; int32_t f23; float f24; S_fx_effect_Triple f25; S_fx_effect_Range * f26; float f27; tn_arr * f28; tn_arr * f29; int32_t f30; S_fx_effect_Range * f31; S_fx_effect_Triple f32; tn_arr * f33; tn_arr * f34; tn_arr * f36; int32_t f39; S_fx_effect_Triple f40; S_fx_effect_Range * f41; S_fx_effect_Range * f42; S_fx_effect_Range * f43; tn_arr * f44; tn_arr * f45; S_fx_effect_Noise * f46; float f47; S_fx_effect_Range * f48; float f49; float f50; float f51; S_fx_effect_Triple f53; S_fx_effect_Collision * f54; tn_arr * f55; S_fx_effect_Trail * f56; S_fx_effect_Light * f57; float f59; float f60; int32_t f61; tn_str * f62; S_fx_effect_Triple f63; float f64; float f65; float f66; float f68; int32_t f69; float f70; float f71; S_fx_effect_Range * f73; S_fx_effect_Range * f74; S_fx_effect_Range * f76; S_fx_effect_Range * f77; S_fx_effect_Range * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; S_fx_effect_Range * f84; S_fx_effect_Range * f85; S_fx_effect_BySpeed * f86; S_fx_effect_VelocityOverLife * f87; S_fx_effect_Force * f88; S_fx_effect_Limits * f89; float f90; S_fx_effect_Inherit * f93; S_fx_effect_BySpeed * f94; float f95; int32_t f96; S_fx_effect_Range * f97; S_fx_effect_Range * f98; float f99; float f100; tn_arr * f101; S_fx_effect_Triple f102; float f103; int32_t f104; int32_t f105; float f106; float f107; tn_arr * f108; S_fx_effect_Trigger * f110; uint8_t f1; uint8_t f2; uint8_t f15; uint8_t f35; uint8_t f37; uint8_t f38; uint8_t f52; uint8_t f58; uint8_t f67; uint8_t f72; uint8_t f75; uint8_t f83; uint8_t f91; uint8_t f92; uint8_t f109; };
#endif
struct S_fx_effect_ForceField { S_fx_effect_Triple f0; float f2; float f3; float f4; S_fx_effect_Triple f5; float f6; float f7; float f8; float f9; float f10; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_ForceField) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f8) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f9) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f10) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_ForceField, f1) == 56, "layout");
struct S_fx_effect_MaterialTrack { tn_str * f0; tn_arr * f1; tn_arr * f4; tn_str * f5; float f2; float f3; };
_Static_assert((sizeof(struct S_fx_effect_MaterialTrack) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_MaterialTrack, f3) == 36, "layout");
struct S_fx_effect_Model { tn_str * f0; tn_str * f1; tn_arr * f5; float f2; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_fx_effect_Model) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Model, f4) == 29, "layout");
#else
struct S_fx_effect_MaterialTrack { tn_str * f0; tn_arr * f1; float f2; float f3; tn_arr * f4; tn_str * f5; };
struct S_fx_effect_Model { tn_str * f0; tn_str * f1; float f2; tn_arr * f5; uint8_t f3; uint8_t f4; };
#endif
struct S_fx_effect_Effect { tn_arr * f0; tn_arr * f1; S_fx_effect_Model * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Effect) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Effect, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Effect, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Effect, f2) == 16, "layout");
#endif
struct S_fx_write_Out { tn_arr * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_write_Out) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_write_Out, f0) == 0, "layout");
#endif
struct S_graph_play_Named { tn_str * f0; int32_t f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_play_Named) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Named, f3) == 16, "layout");
struct S_graph_play_Play { void * f0; tn_arr * f1; int64_t f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; };
_Static_assert((sizeof(struct S_graph_play_Play) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_play_Play, f11) == 88, "layout");
struct S_shader_graph_ShaderProgram { tn_str * f0; tn_str * f1; tn_str * f2; tn_str * f3; tn_str * f4; tn_arr * f5; tn_arr * f7; tn_arr * f8; int32_t f6; int32_t f9; int32_t f10; int32_t f12; uint8_t f11; };
_Static_assert((sizeof(struct S_shader_graph_ShaderProgram) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f6) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f9) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f10) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f12) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph_ShaderProgram, f11) == 80, "layout");
#else
struct S_graph_play_Play { int64_t f2; void * f0; tn_arr * f1; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; };
struct S_shader_graph_ShaderProgram { tn_str * f0; tn_str * f1; tn_str * f2; tn_str * f3; tn_str * f4; tn_arr * f5; int32_t f6; tn_arr * f7; tn_arr * f8; int32_t f9; int32_t f10; int32_t f12; uint8_t f11; };
#endif
struct S_shader_graph__Graph { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; S_game_data_Node * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_shader_graph__Graph) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph__Graph, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph__Graph, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph__Graph, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph__Graph, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_graph__Graph, f4) == 32, "layout");
#endif
struct S_shader_nodes_Language { tn_str * f1; tn_str * f2; tn_str * f3; uint8_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_shader_nodes_Language) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_nodes_Language, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_nodes_Language, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_nodes_Language, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_nodes_Language, f0) == 24, "layout");
struct S_shader_sums__Word { tn_str * f1; double f2; int32_t f0; };
_Static_assert((sizeof(struct S_shader_sums__Word) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Word, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Word, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Word, f0) == 16, "layout");
#else
struct S_shader_sums__Word { double f2; int32_t f0; tn_str * f1; };
#endif
struct S_shader_sums__Sum { tn_arr * f0; tn_arr * f1; tn_str * f3; tn_arr * f4; int32_t f5; int32_t f6; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_shader_sums__Sum) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Sum, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Sum, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Sum, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Sum, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Sum, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Sum, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_shader_sums__Sum, f2) == 40, "layout");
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
struct S_collections_Heap__640b85ba_4 { tn_arr * f0; uint8_t f1; };
_Static_assert((sizeof(struct S_collections_Heap__640b85ba_4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_collections_Heap__640b85ba_4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_collections_Heap__640b85ba_4, f1) == 8, "layout");
#else
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
struct S_collections_Heap__4d16e6a3_4 { tn_arr * f0; uint8_t f1; };
#endif
typedef struct { int32_t tag; int32_t f0; } V_c7488975;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_c7488975) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_c7488975, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_11;
_Static_assert((sizeof(V_93a359bc_11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_11, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_13;
_Static_assert((sizeof(V_93a359bc_13) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_13, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_11;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_13;
#endif
typedef struct { int32_t tag; int64_t f0; } V_ccf3b86e;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_ccf3b86e) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_ccf3b86e, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_20;
_Static_assert((sizeof(V_93a359bc_20) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_20, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_21;
_Static_assert((sizeof(V_93a359bc_21) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_21, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_22;
_Static_assert((sizeof(V_93a359bc_22) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_22, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_14;
_Static_assert((sizeof(V_caa9cd69_14) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_14, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_23;
_Static_assert((sizeof(V_93a359bc_23) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_23, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_16;
_Static_assert((sizeof(V_caa9cd69_16) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_16, f0) == 8, "layout");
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
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_20;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_21;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_22;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_14;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_23;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_16;
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4;
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4_2;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_96;
#endif
typedef struct { int32_t tag; double f0; } V_70b88fff_2;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_70b88fff_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_70b88fff_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_97;
_Static_assert((sizeof(V_93a359bc_97) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_97, f0) == 8, "layout");
typedef struct { int32_t tag; S_shader_graph_ShaderProgram * f0; } V_f1efe33b;
_Static_assert((sizeof(V_f1efe33b) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_f1efe33b, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_284;
_Static_assert((sizeof(V_93a359bc_284) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_284, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_92;
_Static_assert((sizeof(V_caa9cd69_92) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_92, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_331;
_Static_assert((sizeof(V_93a359bc_331) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_331, f0) == 8, "layout");
typedef struct { int32_t tag; S_fx_effect_Effect * f0; } V_69a39021;
_Static_assert((sizeof(V_69a39021) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_69a39021, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_373;
_Static_assert((sizeof(V_93a359bc_373) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_373, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_97;
typedef struct { int32_t tag; S_shader_graph_ShaderProgram * f0; } V_42043b99;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_284;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_92;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_331;
typedef struct { int32_t tag; S_fx_effect_Effect * f0; } V_451337a6;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_373;
#endif
typedef struct { int32_t tag; S_real_Fix f0; } V_26353413;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_26353413) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_26353413, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_386;
_Static_assert((sizeof(V_93a359bc_386) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_386, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_386;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_encoding_f32_from fdg_encoding_f32_from
#define x_fdg_json_out fdg_json_out
#define x_fdg_json_text fdg_json_text
#define x_fdg_json_take fdg_json_take
#define x_fdg_reflect_f32_from fdg_reflect_f32_from
static void * f_graph_play_of(void * v0);
static tn_str * f_graph_card_fault(tn_arr * v0, int32_t v1, tn_str * v2, tn_str * v3, tn_arr * v4);
static tn_str * f_graph_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static tn_arr * f_graph_curves(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_graph_look_fault(tn_arr * v0, uint8_t v1, tn_arr * v2);
static inline int32_t f_graph_choice(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static tn_str * f_graph_choice_fault(int32_t v0);
static tn_str * f_graph_fingerprint(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6, tn_arr * v7);
static inline int32_t f_graph_take(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_graph_inputs_go_on(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f_shader_graph_of(tn_arr * v0, tn_arr * v1, tn_str * v2, uint8_t v3, tn_arr * v4);
static tn_arr * f_shader_graph_fill(tn_str * v0, tn_str * v1, tn_str * v2, int32_t v3, uint8_t v4, tn_arr * v5);
static tn_str * f_shader_graph_nodes(tn_arr * v0);
static tn_str * f_shader_graph_usual(tn_str * v0);
static S_game_data_Node * f__plain_game_data(int32_t v0, tn_str * v1);
static inline int32_t f_place_game_data(S_game_data_Node * v0, tn_str * v1);
static inline uint8_t f_has_name_game_data(S_game_data_Node * v0, tn_str * v1);
static S_game_data_Node * f_member_game_data(S_game_data_Node * v0, tn_str * v1);
static tn_str * f_text_in(S_game_data_Node * v0, tn_str * v1, tn_str * v2);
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
static tn_arr * f_bytes_of_game_data(tn_str * v0);
static inline int32_t f_most_rows(int32_t v0);
static tn_str * f_scan_game_data(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f__text_game_data(S_game_data__Builder * v0);
static S_game_data_Node * f__node_game_data(S_game_data__Builder * v0);
static S_game_data_Node * f_tree_game_data(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static inline uint8_t f__ok_graphs(int32_t v0, int32_t v1);
static inline uint8_t f_valid_graphs(tn_arr * v0);
static tn_enum * f_topological(tn_arr * v0);
static E_6f35766f f__digits_real(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline double f_f32_from_bits(uint64_t v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_bits_gpu(float v0);
static inline float f_number_gpu(int64_t v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static tn_str * f_decimal_amounts(double v0, int32_t v1);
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
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_quote_json(tn_str * v0);
static void * f_writer(void);
static tn_str * f_written_json(void * v0);
static void f_put_str_json(void * v0, tn_str * v1);
static S_reflect_Reader * f_reader_reflect(tn_arr * v0);
static void f_bad_reflect(S_reflect_Reader * v0, tn_str * v1);
static inline uint8_t f_need_reflect(S_reflect_Reader * v0, int32_t v1);
static void f_done_reflect(S_reflect_Reader * v0);
static inline uint64_t f_get_reflect(S_reflect_Reader * v0, int32_t v1);
static inline int32_t f_get_int_reflect(S_reflect_Reader * v0);
static inline float f_get_f32(S_reflect_Reader * v0);
static inline uint8_t f_get_bool_reflect(S_reflect_Reader * v0);
static inline int32_t f_get_len(S_reflect_Reader * v0);
static tn_str * f_get_str_reflect(S_reflect_Reader * v0);
static tn_str * f_word_fx_effect(tn_str * v0, int32_t v1);
static S_fx_effect_Range * f_between_fx_effect(float v0, float v1);
static S_fx_effect_Range * f_only_fx_effect(float v0);
static inline S_fx_effect_Triple f_point_fx_effect(float v0, float v1, float v2);
static tn_arr * f__fade_fx_effect(void);
static tn_arr * f__line_fx_effect(float v0, float v1);
static S_fx_effect_Noise * f_noise_fx_effect(void);
static S_fx_effect_Distances * f_no_distances(void);
static S_fx_effect_Collision * f_collision_fx_effect(void);
static S_fx_effect_Trail * f_trail_fx_effect(void);
static S_fx_effect_Light * f_light_fx_effect(void);
static S_fx_effect_BySpeed * f_by_speed(void);
static S_fx_effect_VelocityOverLife * f_velocity_over_life(void);
static S_fx_effect_Trigger * f_trigger(void);
static S_fx_effect_Emitter * f_emitter_fx_effect(int32_t v0);
static S_fx_effect_Effect * f_effect_fx_effect(void);
static inline uint8_t f_curved_fx_effect(S_fx_effect_Range * v0);
static inline uint8_t f_same_fx_effect(S_fx_effect_Range * v0, float v1, float v2);
static inline uint8_t f_noisy(S_fx_effect_Noise * v0);
static tn_str * f__real_fx_write(float v0);
static tn_str * f__list_fx_write(tn_arr * v0);
static tn_str * f__pair_fx_write(tn_str * v0, tn_str * v1);
static tn_str * f__three_fx_write(S_fx_effect_Triple v0);
static tn_str * f__keys_fx_write(tn_arr * v0);
static tn_str * f__range_fx_write(S_fx_effect_Range * v0);
static tn_str * f__channel_fx_write(float v0);
static tn_str * f_colour_fx_write(S_fx_effect_Paint v0);
static tn_str * f__colours_fx_write(tn_arr * v0);
static S_fx_write_Out * f__new_fx_write(void);
static void f__put_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2);
static tn_str * f__text_fx_write(S_fx_write_Out * v0);
static void f__word_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2);
static void f__choice_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3, tn_str * v4);
static void f__number_fx_write(S_fx_write_Out * v0, tn_str * v1, float v2, float v3);
static void f__whole_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3);
static void f__flag_fx_write(S_fx_write_Out * v0, tn_str * v1, uint8_t v2, uint8_t v3);
static void f__place_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Triple v2);
static void f__between_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2, float v3, float v4);
static void f__amount_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2);
static void f__curve_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2);
static void f__gradient_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2);
static void f__names_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2);
static void f__by_speed_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2, S_fx_effect_BySpeed * v3);
static void f__bursts_fx_write(S_fx_write_Out * v0, tn_arr * v1);
static void f__start_colour_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1);
static void f__noise_fx_write(S_fx_write_Out * v0, S_fx_effect_Noise * v1);
static void f__collision_fx_write(S_fx_write_Out * v0, S_fx_effect_Collision * v1);
static tn_str * f__sub_emitter(S_fx_effect_SubEmitter * v0);
static void f__trail_fx_write(S_fx_write_Out * v0, S_fx_effect_Trail * v1);
static void f__light_fx_write(S_fx_write_Out * v0, S_fx_effect_Light * v1);
static void f__motion_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1);
static void f__trigger_fx_write(S_fx_write_Out * v0, S_fx_effect_Trigger * v1);
static void f__modules_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1);
static tn_str * f__emitter_fx_write(S_fx_effect_Emitter * v0);
static tn_str * f__track_fx_write(S_fx_effect_MaterialTrack * v0);
static tn_str * f__model_fx_write(S_fx_effect_Model * v0);
static tn_str * f__field_fx_write(S_fx_effect_ForceField * v0);
static tn_str * f_write_fx_write(S_fx_effect_Effect * v0);
static inline int32_t f_take_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_is_inside_graph_inputs(float v0, float v1, float v2);
static inline uint8_t f_go_on_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_sound_particle_program(float v0);
static inline uint8_t f__are_sound(tn_arr * v0, int32_t v1, float v2);
static inline uint8_t f_sound_sizes(tn_arr * v0);
static inline uint8_t f_sound_drags(tn_arr * v0);
static inline uint8_t f_sound_colours(tn_arr * v0);
static inline uint8_t f__is_like(tn_arr * v0, tn_arr * v1);
static inline uint8_t f__is_usual_size(tn_arr * v0);
static inline uint8_t f__is_usual_colour(tn_arr * v0);
static tn_arr * f__keys_graph_on_card(tn_arr * v0);
static tn_arr * f__colours_graph_on_card(tn_arr * v0);
static inline int32_t f_customs_graph_on_card(S_fx_effect_Emitter * v0);
static inline uint8_t f__is_one_graph_on_card(S_fx_effect_Range * v0);
static tn_str * f_fault_graph_on_card(S_fx_effect_Effect * v0, int32_t v1, tn_str * v2, tn_str * v3);
static S_fx_effect_Effect * f__only_known(S_fx_effect_Emitter * v0, uint8_t v1);
static inline uint8_t f__in_graph_on_card(float v0, float v1, float v2);
static tn_str * f_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline float f__at_graph_on_card(tn_arr * v0, int32_t v1, int32_t v2, float v3, float v4);
static tn_arr * f_curves_graph_on_card(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f__source_graph_on_card(tn_str * v0);
static tn_str * f_look_fault(S_game_rows_Doc * v0, uint8_t v1, tn_arr * v2);
static inline int32_t f__whole_graph_on_card(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f_choice_graph_on_card(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3);
static tn_str * f_choice_fault_graph_on_card(int32_t v0);
static tn_str * f__six_graph_on_card(float v0);
static tn_str * f_card_name_graph_on_card(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6);
static inline S_graph_on_card_Sums f__add_graph_on_card(S_graph_on_card_Sums v0, tn_arr * v1);
static tn_str * f_fingerprint(tn_str * v0, tn_arr * v1);
static void * f__float_at_graph_play(tn_arr * v0, int64_t v1);
static void * f__long_at_graph_play(tn_arr * v0, int64_t v1);
static void f__bring_graph_play(void * v0, void * v1, int64_t v2);
static S_graph_play_Play * f_play_graph_play(void * v0);
static inline int64_t f__ask_graph_play(S_graph_play_Play * v0, int32_t v1, int64_t v2, int64_t v3);
static void f__say_graph_play(S_graph_play_Play * v0, tn_str * v1);
static inline int64_t f__refuse_graph_play(S_graph_play_Play * v0, tn_str * v1);
static void f__keep_graph_play(S_graph_play_Play * v0, int64_t v1);
static void f__forget_graph_play(S_graph_play_Play * v0, uint8_t v1);
static void f_end_graph_play(S_graph_play_Play * v0);
static inline int64_t f__begin_graph_play(S_graph_play_Play * v0, int32_t v1);
static inline int64_t f_start_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2);
static void f__add_graph_play(S_graph_play_Play * v0, tn_str * v1);
static inline int64_t f_start_shared(S_graph_play_Play * v0, int32_t v1);
static inline int64_t f__bits_graph_play(float v0);
static inline int64_t f_param(S_graph_play_Play * v0, int32_t v1, float v2, uint8_t v3);
static inline int64_t f_named_graph_play(S_graph_play_Play * v0, tn_str * v1, float v2, uint8_t v3);
static inline uint8_t f__read_sources(S_graph_play_Play * v0, tn_arr * v1);
static inline uint8_t f__use_sources(S_graph_play_Play * v0);
static inline int64_t f_burst_graph_play(S_graph_play_Play * v0);
static void f__own_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2);
static inline int64_t f__on_card_graph_play(S_graph_play_Play * v0, int32_t v1);
static inline int64_t f_step_graph_play(S_graph_play_Play * v0);
static inline uint8_t f__has_card(S_graph_play_Play * v0);
static inline int64_t f_step_gas(S_graph_play_Play * v0);
static inline int64_t f_seed_graph_play(S_graph_play_Play * v0, int64_t v1);
static inline int64_t f__seed_card(S_graph_play_Play * v0, int32_t v1, int64_t v2, tn_str * v3);
static void f_clear_graph_play(S_graph_play_Play * v0);
static void * f__byte_at_graph_play(tn_arr * v0, int64_t v1);
static tn_str * f__text_graph_play(void * v0, int64_t v1);
static void f__names_graph_play(S_graph_play_Play * v0, void * v1, tn_str * v2);
static void f__sources_graph_play(S_graph_play_Play * v0, void * v1, int32_t v2);
static inline int64_t f_operate_graph_play(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
static inline int64_t f__often(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4);
static inline int32_t f_count_shader_graph(void);
static tn_str * f_name_of_shader_graph(int32_t v0);
static inline int32_t f_inputs_of(int32_t v0);
static inline int32_t f_where_of(int32_t v0);
static inline int32_t f__place_shader_graph(tn_str * v0);
static inline int32_t f_domain_of(tn_str * v0);
static tn_enum * f__digits_shader_graph(S_game_data_Node * v0);
static tn_enum * f__four_shader_graph(tn_str * v0, S_game_data_Node * v1, tn_str * v2);
static tn_enum * f__whole_between(S_game_data_Node * v0, int64_t v1, int64_t v2, tn_str * v3);
static tn_arr * f__items_shader_graph(S_game_data_Node * v0);
static inline int32_t f__count_shader_graph(S_game_data_Node * v0);
static tn_str * f__word_shader_graph(S_game_data_Node * v0, tn_str * v1);
static inline uint8_t f__is_bright(tn_str * v0);
static inline uint8_t f__is_picture_shader_graph(tn_str * v0);
static tn_str * f__sum_of(S_game_data_Node * v0, int32_t v1);
static tn_enum * f__check_sum(tn_str * v0, S_game_data_Node * v1);
static tn_enum * f__summed(tn_str * v0, tn_arr * v1, uint8_t v2, tn_str * v3, tn_arr * v4);
static inline int32_t f__index_shader_graph(tn_arr * v0, tn_str * v1);
static tn_enum * f__take_picture(S_shader_graph_ShaderProgram * v0, S_game_data_Node * v1, tn_str * v2);
static tn_enum * f__check_node(S_shader_graph_ShaderProgram * v0, int32_t v1, tn_str * v2, S_game_data_Node * v3);
static tn_enum * f__check_head(S_game_data_Node * v0, tn_str * v1);
static inline uint8_t f__is_output_shader_graph(tn_str * v0, int32_t v1);
static inline uint8_t f__moves_shader_graph(tn_str * v0);
static void f__reach_shader_graph(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2);
static tn_enum * f__value_shader_graph(S_shader_graph_ShaderProgram * v0, S_shader_graph__Graph * v1, int32_t v2, S_shader_nodes_Language * v3, tn_arr * v4);
static tn_enum * f__lines_shader_graph(S_shader_graph_ShaderProgram * v0, S_shader_graph__Graph * v1, tn_arr * v2, uint8_t v3, uint8_t v4);
static tn_enum * f__check_rest(S_shader_graph_ShaderProgram * v0, S_game_data_Node * v1, S_shader_graph__Graph * v2);
static tn_enum * f_compile_shader_graph(S_game_data_Node * v0, tn_str * v1, uint8_t v2);
static tn_str * f__part_shader_graph(tn_arr * v0, int32_t v1);
static tn_enum * f_filled(tn_str * v0, tn_str * v1, tn_str * v2, int32_t v3, uint8_t v4, tn_arr * v5);
static tn_str * f__look_shader_graph(tn_str * v0, tn_str * v1, uint8_t v2);
static tn_str * f_usual_shader_graph(tn_str * v0);
static inline double f_f32_from_core(uint64_t v0);
static inline S_number_prefix_Parsed f_decimal_number_prefix(tn_str * v0, int32_t v1);
static tn_enum * f__fraction(tn_arr * v0, int32_t v1, int32_t v2);
static tn_enum * f__whole_data_fields(tn_arr * v0, int32_t v1, int32_t v2);
static tn_enum * f_whole_data_fields(S_game_data_Node * v0, int64_t v1);
static tn_enum * f_whole_in_data_fields(S_game_data_Node * v0, tn_str * v1, int64_t v2);
static inline uint8_t f_flag_in(S_game_data_Node * v0, tn_str * v1, uint8_t v2);
static inline S_places__Split f__split_places(double v0, int32_t v1);
static tn_str * f__tail_places(int32_t v0, int32_t v1);
static tn_str * f_fixed_places(double v0, int32_t v1);
static tn_str * f_fixed_answer(double v0, int32_t v1);
static void * f_out_core(void);
static void f_text_core(void * v0, tn_str * v1, int64_t v2);
static tn_str * f_take_core(void * v0);
static inline float f_f32_from_core_n(int64_t v0);
static inline int64_t f_signed_core(int64_t v0);
static S_shader_nodes_Language * f_language(uint8_t v0);
static tn_str * f__away_shader_nodes(tn_str * v0, tn_str * v1);
static tn_str * f__unit_shader_nodes(tn_str * v0);
static tn_str * f__lattice_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, uint8_t v2, tn_arr * v3);
static tn_str * f__cells_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_arr * v2);
static tn_str * f__relief_shader_nodes(S_shader_nodes_Language * v0, tn_arr * v1, tn_str * v2, tn_arr * v3);
static tn_str * f__source_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1);
static tn_str * f__of_one_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_str * v2);
static tn_str * f__of_two_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_str * v2, tn_str * v3);
static tn_str * f__of_more(S_shader_nodes_Language * v0, tn_str * v1, tn_arr * v2);
static tn_str * f_value_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f__digit_shader_sums(int32_t v0);
static inline uint8_t f__letter_shader_sums(int32_t v0);
static tn_enum * f__number_shader_sums(tn_str * v0);
static tn_enum * f__words_shader_sums(tn_str * v0);
static inline uint8_t f__next_shader_sums(S_shader_sums__Sum * v0, tn_str * v1);
static tn_enum * f__expect_shader_sums(S_shader_sums__Sum * v0, tn_str * v1);
static tn_str * f__four_shader_sums(S_shader_sums__Sum * v0);
static tn_enum * f__line_shader_sums(S_shader_sums__Sum * v0, tn_str * v1);
static tn_str * f__plain_shader_sums(S_shader_sums__Sum * v0, double v1);
static tn_enum * f__away_shader_sums(S_shader_sums__Sum * v0, tn_str * v1);
static tn_enum * f__sum_shader_sums(S_shader_sums__Sum * v0, int32_t v1);
static tn_enum * f__product_shader_sums(S_shader_sums__Sum * v0, int32_t v1);
static tn_enum * f__signed_shader_sums(S_shader_sums__Sum * v0, int32_t v1);
static tn_str * f__order_shader_sums(tn_str * v0);
static tn_enum * f__parts_shader_sums(S_shader_sums__Sum * v0, int32_t v1);
static tn_enum * f__given_shader_sums(S_shader_sums__Sum * v0, int32_t v1);
static tn_enum * f__one_shader_sums(S_shader_sums__Sum * v0, int32_t v1);
static inline int32_t f__takes_shader_sums(tn_str * v0);
static tn_enum * f__call_shader_sums(S_shader_sums__Sum * v0, tn_str * v1, tn_arr * v2);
static tn_enum * f_compile_shader_sums(tn_str * v0, tn_arr * v1, uint8_t v2, tn_str * v3, tn_arr * v4);
static tn_arr * f_bd_Af32(S_reflect_Reader * v0);
static inline S_fx_effect_Key f_bd_s_n_28(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_19(S_reflect_Reader * v0);
static S_fx_effect_Range * f_bd_s_n_29(S_reflect_Reader * v0);
static inline S_fx_effect_Triple f_bd_s_n_30(S_reflect_Reader * v0);
static inline S_fx_effect_Paint f_bd_s_n_31(S_reflect_Reader * v0);
static inline S_fx_effect_ColourKey f_bd_s_n_32(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_20(S_reflect_Reader * v0);
static S_fx_effect_Burst * f_bd_s_n_33(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_21(S_reflect_Reader * v0);
static S_fx_effect_Noise * f_bd_s_n_34(S_reflect_Reader * v0);
static inline S_fx_effect_Plane f_bd_s_n_35(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_22(S_reflect_Reader * v0);
static S_fx_effect_Distances * f_bd_s_n_36(S_reflect_Reader * v0);
static S_fx_effect_Collision * f_bd_s_n_37(S_reflect_Reader * v0);
static S_fx_effect_SubEmitter * f_bd_s_n_38(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_23(S_reflect_Reader * v0);
static S_fx_effect_Trail * f_bd_s_n_39(S_reflect_Reader * v0);
static S_fx_effect_Light * f_bd_s_n_40(S_reflect_Reader * v0);
static S_fx_effect_BySpeed * f_bd_s_n_41(S_reflect_Reader * v0);
static S_fx_effect_VelocityOverLife * f_bd_s_n_42(S_reflect_Reader * v0);
static S_fx_effect_Force * f_bd_s_n_43(S_reflect_Reader * v0);
static S_fx_effect_Limits * f_bd_s_n_44(S_reflect_Reader * v0);
static S_fx_effect_Inherit * f_bd_s_n_45(S_reflect_Reader * v0);
static tn_arr * f_bd_Astr(S_reflect_Reader * v0);
static S_fx_effect_Sphere * f_bd_s_n_46(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_24(S_reflect_Reader * v0);
static S_fx_effect_Trigger * f_bd_s_n_47(S_reflect_Reader * v0);
static S_fx_effect_Emitter * f_bd_s_n_48(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_25(S_reflect_Reader * v0);
static S_fx_effect_ForceField * f_bd_s_n_49(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_26(S_reflect_Reader * v0);
static S_fx_effect_MaterialTrack * f_bd_s_n_50(S_reflect_Reader * v0);
static tn_arr * f_bd_As_n_27(S_reflect_Reader * v0);
static S_fx_effect_Model * f_bd_s_n_51(S_reflect_Reader * v0);
static S_fx_effect_Effect * f_bd_s_n_52(S_reflect_Reader * v0);
static tn_enum * f_decode_s_n_9(tn_arr * v0);
static inline int64_t f_cut_real(S_real_Fix v0);
static E_51123c24 f_read_real(S_real_Fix v0, tn_arr * v1, int32_t v2, int32_t v3);
#if __SIZEOF_POINTER__ == 8
static S_collections_Heap__640b85ba_4 * f_heap_int_(void);
static void f_heap_push_int_(S_collections_Heap__640b85ba_4 * v0, int32_t v1);
static inline int32_t f_heap_len_int_(S_collections_Heap__640b85ba_4 * v0);
static E_9212486c f_heap_pop_int_(S_collections_Heap__640b85ba_4 * v0);
#else
static S_collections_Heap__4d16e6a3_4 * f_heap_int_(void);
static void f_heap_push_int_(S_collections_Heap__4d16e6a3_4 * v0, int32_t v1);
static inline int32_t f_heap_len_int_(S_collections_Heap__4d16e6a3_4 * v0);
static E_9212486c f_heap_pop_int_(S_collections_Heap__4d16e6a3_4 * v0);
#endif
static tn_enum * f__number_real_Fix__data_fields(tn_arr * v0, int32_t v1, int32_t v2, S_real_Fix v3);
#if __SIZEOF_POINTER__ == 8
static void f_sift_up_int_(S_collections_Heap__640b85ba_4 * v0, int32_t v1);
static void f_sift_hole_int_(S_collections_Heap__640b85ba_4 * v0, int32_t v1);
#else
static void f_sift_up_int_(S_collections_Heap__4d16e6a3_4 * v0, int32_t v1);
static void f_sift_hole_int_(S_collections_Heap__4d16e6a3_4 * v0, int32_t v1);
#endif
static inline int64_t f_graph_play_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
struct c_mesh_reduce_48 { int32_t * p_197; tn_u8 *o_197; tn_arr * v0; };
static void w_mesh_reduce_48(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_48 *c = c_;
int32_t * p_197 = c->p_197; tn_u8 *o_197 = c->o_197;
tn_arr * v0 = c->v0;
int32_t v2;
for (int64_t i_197 = lo; i_197 < hi; i_197++) {
v2 = p_197[i_197];
int32_t t_198 = v0->len;
uint8_t t_199 = f__ok_graphs(v2, t_198);
if (!t_199) { *acc = 1; return; }
}
}
struct c_mesh_reduce_886 { S_fx_effect_Key * p_38; tn_str * *o_38; };
static void w_mesh_reduce_792(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_886 *c = c_;
S_fx_effect_Key * p_38 = c->p_38; tn_str * *o_38 = c->o_38;
S_fx_effect_Key v1;
for (int64_t i_38 = lo; i_38 < hi; i_38++) {
v1 = p_38[i_38];
float t_39 = v1.f0;
tn_str * t_40 = f__real_fx_write(t_39);
float t_41 = v1.f1;
tn_str * t_42 = f__real_fx_write(t_41);
tn_str * t_43 = f__pair_fx_write(t_40, t_42);
o_38[i_38] = t_43;
}
}
struct c_mesh_reduce_887 { S_fx_effect_ColourKey * p_44; tn_str * *o_44; };
static void w_mesh_reduce_793(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_887 *c = c_;
S_fx_effect_ColourKey * p_44 = c->p_44; tn_str * *o_44 = c->o_44;
S_fx_effect_ColourKey v4;
for (int64_t i_44 = lo; i_44 < hi; i_44++) {
v4 = p_44[i_44];
S_fx_effect_Paint t_45 = v4.f1;
tn_str * t_46 = f_colour_fx_write(t_45);
o_44[i_44] = t_46;
}
}
struct c_mesh_reduce_888 { float * p_47; tn_str * *o_47; };
static void w_mesh_reduce_794(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_888 *c = c_;
float * p_47 = c->p_47; tn_str * *o_47 = c->o_47;
float v5;
for (int64_t i_47 = lo; i_47 < hi; i_47++) {
v5 = p_47[i_47];
tn_str * t_48 = f__real_fx_write(v5);
o_47[i_47] = t_48;
}
}
struct c_mesh_reduce_889 { S_fx_effect_Plane * p_49; tn_str * *o_49; };
static void w_mesh_reduce_795(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_889 *c = c_;
S_fx_effect_Plane * p_49 = c->p_49; tn_str * *o_49 = c->o_49;
S_fx_effect_Plane v6;
for (int64_t i_49 = lo; i_49 < hi; i_49++) {
v6 = p_49[i_49];
static const struct { int32_t len; char d[10]; } s_50 = { 9, { 123,34,112,111,105,110,116,34,58,0 } };
S_fx_effect_Triple t_51 = v6.f0;
tn_str * t_52 = f__three_fx_write(t_51);
static const struct { int32_t len; char d[11]; } s_53 = { 10, { 44,34,110,111,114,109,97,108,34,58,0 } };
S_fx_effect_Triple t_54 = v6.f1;
tn_str * t_55 = f__three_fx_write(t_54);
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 125,0 } };
tn_str * t_57 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_50), t_52, ((tn_str *)&s_53), t_55, ((tn_str *)&s_56) }, 5);
o_49[i_49] = t_57;
}
}
struct c_mesh_reduce_890 { S_fx_effect_Sphere * * p_58; tn_str * *o_58; };
static void w_mesh_reduce_796(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_890 *c = c_;
S_fx_effect_Sphere * * p_58 = c->p_58; tn_str * *o_58 = c->o_58;
S_fx_effect_Sphere * v3;
for (int64_t i_58 = lo; i_58 < hi; i_58++) {
v3 = p_58[i_58];
static const struct { int32_t len; char d[11]; } s_59 = { 10, { 123,34,99,101,110,116,101,114,34,58,0 } };
S_fx_effect_Triple t_60 = v3->f0;
tn_str * t_61 = f__three_fx_write(t_60);
static const struct { int32_t len; char d[11]; } s_62 = { 10, { 44,34,114,97,100,105,117,115,34,58,0 } };
float t_63 = v3->f1;
tn_str * t_64 = f__real_fx_write(t_63);
static const struct { int32_t len; char d[2]; } s_65 = { 1, { 125,0 } };
tn_str * t_66 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), t_61, ((tn_str *)&s_62), t_64, ((tn_str *)&s_65) }, 5);
o_58[i_58] = t_66;
}
}
struct c_mesh_reduce_945 { int64_t a_332; tn_u8 *o_332; tn_arr * v0; tn_arr * v1; };
static void w_mesh_reduce_851(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_945 *c = c_;
int64_t a_332 = c->a_332; tn_u8 *o_332 = c->o_332;
tn_arr * v0 = c->v0;
tn_arr * v1 = c->v1;
int32_t v2;
for (int64_t i_332 = lo; i_332 < hi; i_332++) {
v2 = a_332 + i_332;
int64_t t_333 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_333 >= (uint64_t)v0->len, 0)) tn_panic(1, 16827547701, t_333, v0->len);
float t_334 = ((float *)v0->p)[t_333];
int64_t t_335 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_335 >= (uint64_t)v1->len, 0)) tn_panic(1, 16827547701, t_335, v1->len);
float t_336 = ((float *)v1->p)[t_335];
if (!(t_334 == t_336)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_946 { int64_t a_337; tn_str * *o_337; int32_t v5; tn_arr * v4; };
static void w_mesh_reduce_852(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_946 *c = c_;
int64_t a_337 = c->a_337; tn_str * *o_337 = c->o_337;
int32_t v5 = c->v5;
tn_arr * v4 = c->v4;
int32_t v9;
for (int64_t i_337 = lo; i_337 < hi; i_337++) {
v9 = a_337 + i_337;
tn_str * t_338;
uint8_t t_339 = (((v5 >> (v9 & 31)) & 1) != 0);
switch (t_339) {
case INT64_C(1):
{
int64_t t_340 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_340 >= (uint64_t)v4->len, 0)) tn_panic(1, 16827547956, t_340, v4->len);
float t_341 = ((float *)v4->p)[t_340];
int64_t t_342 = tn_f2i(t_341);
tn_str * t_343 = tn_str_int(t_342);
t_338 = t_343;
break;
}
default: {
int64_t t_344 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_344 >= (uint64_t)v4->len, 0)) tn_panic(1, 16827547956, t_344, v4->len);
float t_345 = ((float *)v4->p)[t_344];
tn_str * t_346 = f__six_graph_on_card(t_345);
t_338 = t_346;
break;
}
}
o_337[i_337] = t_338;
}
}
struct c_mesh_reduce_947 { tn_str * * p_347; tn_u8 *o_347; tn_str * v3; };
static void w_mesh_reduce_853(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_947 *c = c_;
tn_str * * p_347 = c->p_347; tn_u8 *o_347 = c->o_347;
tn_str * v3 = c->v3;
tn_str * v6;
for (int64_t i_347 = lo; i_347 < hi; i_347++) {
v6 = p_347[i_347];
uint8_t t_348 = tn_ends(v3, v6);
if (t_348) { *acc = 1; return; }
}
}
struct c_mesh_reduce_948 { int32_t * p_349; tn_str * *o_349; };
static void w_mesh_reduce_854(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_948 *c = c_;
int32_t * p_349 = c->p_349; tn_str * *o_349 = c->o_349;
int32_t v7;
for (int64_t i_349 = lo; i_349 < hi; i_349++) {
v7 = p_349[i_349];
static const struct { int32_t len; char d[5]; } s_350 = { 4, { 115,103,95,110,0 } };
_Alignas(8) char b_351[72];
tn_str * t_352 = tn_str_int_at(b_351, v7);
tn_str * t_353 = tn_concat(((tn_str *)&s_350), t_352);
o_349[i_349] = t_353;
}
}
struct c_mesh_reduce_949 { S_game_data_Node * * p_354; tn_arr * *o_354; };
static void w_mesh_reduce_855(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_949 *c = c_;
S_game_data_Node * * p_354 = c->p_354; tn_arr * *o_354 = c->o_354;
S_game_data_Node * v18;
for (int64_t i_354 = lo; i_354 < hi; i_354++) {
v18 = p_354[i_354];
tn_arr * t_355 = tn_del_arr_new(0, 0, 4, 5181, 16861102387);
o_354[i_354] = t_355;
}
}
static void * f_graph_play_of(void * v0) {
S_graph_play_Play * v1;
uint8_t v2;
int64_t v3;
int64_t v4;
void * v5;
void * v6;
S_graph_play_Play * t_1 = f_play_graph_play(v0);
v1 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_graph_play_of_lambda;
*(S_graph_play_Play * *)((char *)t_2 + 8) = v1;
return t_2;
}
static tn_str * f_graph_card_fault(tn_arr * v0, int32_t v1, tn_str * v2, tn_str * v3, tn_arr * v4) {
S_fx_effect_Effect * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_enum * t_1 = f_decode_s_n_9(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_69a39021 *)t_2)->f0;
#else
v5 = ((V_451337a6 *)t_2)->f0;
#endif
tn_arr * t_3 = v5->f0;
int32_t t_4 = t_3->len;
if ((t_4 == 1)) {
int64_t t_5 = (int64_t)0;
tn_arr * t_6 = v5->f0;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 133093654548, t_7, t_6->len);
S_fx_effect_Emitter * t_8 = ((S_fx_effect_Emitter * *)t_6->p)[t_7];
int32_t t_9 = f_customs_graph_on_card(t_8);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v4->len, 0)) tn_panic(1, 133093654548, t_5, v4->len);
((int32_t *)v4->p)[t_5] = t_9;
}
tn_str * t_10 = f_fault_graph_on_card(v5, v1, v2, v3);
return t_10;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 110,111,32,101,102,102,101,99,116,0 } };
return ((tn_str *)&s_11);
}
static tn_str * f_graph_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
tn_str * t_1 = f_settings_fault(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_arr * f_graph_curves(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * t_1 = f_curves_graph_on_card(v0, v1, v2);
return t_1;
}
static tn_str * f_graph_look_fault(tn_arr * v0, uint8_t v1, tn_arr * v2) {
S_game_rows_Doc * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_enum * t_1 = f_open_game_rows(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_afaa0ee1 *)t_2)->f0;
#else
v3 = ((V_a6654ce4 *)t_2)->f0;
#endif
tn_str * t_3 = f_look_fault(v3, v1, v2);
return t_3;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[59]; } s_4 = { 58, { 71,80,85,32,109,97,116,101,114,105,97,108,32,110,101,101,100,115,32,97,32,112,97,114,116,105,99,108,101,45,100,111,109,97,105,110,32,115,104,97,100,101,114,71,114,97,112,104,32,118,101,114,115,105,111,110,32,49,0 } };
return ((tn_str *)&s_4);
}
static inline int32_t f_graph_choice(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
int32_t t_1 = f_choice_graph_on_card(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_graph_choice_fault(int32_t v0) {
tn_str * t_1 = f_choice_fault_graph_on_card(v0);
return t_1;
}
static tn_str * f_graph_fingerprint(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6, tn_arr * v7) {
tn_str * t_1 = f_card_name_graph_on_card(v0, v1, v2, v3, v4, v5, v6);
tn_str * t_2 = f_fingerprint(t_1, v7);
return t_2;
}
static inline int32_t f_graph_take(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t t_1 = f_take_graph_inputs(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_graph_inputs_go_on(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
uint8_t t_1 = f_go_on_graph_inputs(v0, v1, v2);
return t_1;
}
static tn_arr * f_shader_graph_of(tn_arr * v0, tn_arr * v1, tn_str * v2, uint8_t v3, tn_arr * v4) {
S_shader_graph_ShaderProgram * v5;
tn_arr * v6;
tn_str * v7;
int32_t v8;
tn_arr * v9;
int32_t v10;
tn_str * v11;
S_game_data_Node * t_1 = f_tree_game_data(v0, v0, v1, 0);
tn_enum * t_2 = f_compile_shader_graph(t_1, v2, v3);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_f1efe33b *)t_3)->f0;
#else
v5 = ((V_42043b99 *)t_3)->f0;
#endif
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_str * t_5 = v5->f0;
tn_str * t_6 = v5->f1;
tn_str * t_7 = v5->f2;
tn_str * t_8 = v5->f3;
tn_str * t_9 = v5->f4;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_10 = tn_arr_new(6, 8, 133093654581);
#else
tn_arr * t_10 = tn_arr_new(6, 4, 133093654581);
#endif
((tn_str * *)t_10->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_10->p)[1] = t_5;
((tn_str * *)t_10->p)[2] = t_6;
((tn_str * *)t_10->p)[3] = t_7;
((tn_str * *)t_10->p)[4] = t_8;
((tn_str * *)t_10->p)[5] = t_9;
v6 = t_10;
tn_arr * t_11 = v5->f5;
tn_arr * t_12 = t_11;
for (int64_t it_12 = 0; it_12 < t_12->len; it_12++) {
v7 = ((tn_str * *)t_12->p)[it_12];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = v7;
}


tn_arr * t_13 = v5->f7;
int32_t t_14 = t_13->len;
int32_t t_15 = t_14;
{
for (v8 = 0; v8 < t_15; v8++) {
tn_arr * t_16 = v5->f7;
int64_t t_17 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 133093654584, t_17, t_16->len);
tn_str * t_18 = ((tn_str * *)t_16->p)[t_17];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_18;
tn_arr * t_19 = v5->f8;
int64_t t_20 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 133093654585, t_20, t_19->len);
tn_str * t_21 = ((tn_str * *)t_19->p)[t_20];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_21;
}

}

tn_arr * t_22 = v5->f5;
int32_t t_23 = t_22->len;
int32_t t_24 = v5->f6;
int32_t t_25 = v5->f9;
int32_t t_26 = v5->f10;
int32_t t_27;
uint8_t t_28 = v5->f11;
uint8_t t_29 = t_28;
switch (t_29) {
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
int32_t t_30 = v5->f12;
tn_arr * t_31 = tn_del_arr_new(0, 6, 4, 5181, 133093654587);
((int32_t *)t_31->p)[0] = t_23;
((int32_t *)t_31->p)[1] = t_24;
((int32_t *)t_31->p)[2] = t_25;
((int32_t *)t_31->p)[3] = t_26;
((int32_t *)t_31->p)[4] = t_27;
((int32_t *)t_31->p)[5] = t_30;
v9 = t_31;
int32_t t_32 = v9->len;
int32_t t_33 = t_32;
int64_t l_34 = v4->len; void *d_34 = (void *)v4->p;
int64_t l_35 = v9->len; void *d_35 = (void *)v9->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_33, l_34) && tn_fits(INT64_C(0), 0, t_33, l_35), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_33; v10++) {
int64_t t_36 = (int64_t)v10;
int32_t t_37 = ((int32_t *)d_35)[(int64_t)v10];
((int32_t *)d_34)[t_36] = t_37;
}
} else {
for (v10 = 0; v10 < t_33; v10++) {
int64_t t_38 = (int64_t)v10;
int64_t t_39 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_35, 0)) tn_panic(1, 133093654588, t_39, l_35);
int32_t t_40 = ((int32_t *)d_35)[t_39];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_34, 0)) tn_panic(1, 133093654588, t_38, l_34);
((int32_t *)d_34)[t_38] = t_40;
}

}

return v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_284 *)t_3)->f0;
tn_arr * t_41 = tn_arr_new(1, 8, 133093654590);
#else
v11 = ((V_ea9277c9_284 *)t_3)->f0;
tn_arr * t_41 = tn_arr_new(1, 4, 133093654590);
#endif
((tn_str * *)t_41->p)[0] = v11;
return t_41;
break;
}
default: __builtin_unreachable();
}
}
static tn_arr * f_shader_graph_fill(tn_str * v0, tn_str * v1, tn_str * v2, int32_t v3, uint8_t v4, tn_arr * v5) {
tn_str * v6;
tn_str * v7;
tn_enum * t_1 = f_filled(v0, v1, v2, v3, v4, v5);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_21 *)t_2)->f0;
#else
v6 = ((V_ea9277c9_21 *)t_2)->f0;
#endif
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(2, 8, 133093654595);
#else
tn_arr * t_4 = tn_arr_new(2, 4, 133093654595);
#endif
((tn_str * *)t_4->p)[0] = ((tn_str *)&s_3);
((tn_str * *)t_4->p)[1] = v6;
return t_4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_22 *)t_2)->f0;
#else
v7 = ((V_ea9277c9_22 *)t_2)->f0;
#endif
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 133093654595);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 133093654595);
#endif
((tn_str * *)t_6->p)[0] = v7;
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
return t_6;
break;
}
default: __builtin_unreachable();
}
}
static tn_str * f_shader_graph_nodes(tn_arr * v0) {
tn_str * v1;
int32_t v2;
uint8_t v3;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
v3 = 0;
int32_t t_2 = f_count_shader_graph();
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_5, (int64_t)(0) * 2, ((int64_t)(t_3) - 1) * 2 + 1) && tn_fits(t_5, (int64_t)(0) * 2, ((int64_t)(t_3) - 1) * 2 + 1, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
if (1) {
if (v3) {
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 10,0 } };
v1 = tn_append(v1, own1, ((tn_str *)&s_6)); own1 = 1;
}
tn_str * t_7 = f_name_of_shader_graph(v2);
v1 = tn_append(v1, own1, t_7); own1 = 1;
v3 = 1;
}
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_8), 0)) tn_panic(217, 133093654603, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 133093654603, 0, 0);
int32_t t_10 = v0->len;
if ((t_9 < t_10)) {
int64_t t_11 = ((int64_t)2 * (int64_t)v2);
int32_t t_12 = f_inputs_of(v2);
((int32_t *)d_4)[t_11] = t_12;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_13), 0)) tn_panic(217, 133093654605, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 133093654605, 0, 0);
int64_t t_15 = (int64_t)t_14;
int32_t t_16 = f_where_of(v2);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 133093654605, t_15, l_4);
((int32_t *)d_4)[t_15] = t_16;
}
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
if (1) {
if (v3) {
static const struct { int32_t len; char d[2]; } s_17 = { 1, { 10,0 } };
v1 = tn_append(v1, own1, ((tn_str *)&s_17)); own1 = 1;
}
tn_str * t_18 = f_name_of_shader_graph(v2);
v1 = tn_append(v1, own1, t_18); own1 = 1;
v3 = 1;
}
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_19), 0)) tn_panic(217, 133093654603, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 133093654603, 0, 0);
int32_t t_21 = v0->len;
if ((t_20 < t_21)) {
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_22), 0)) tn_panic(217, 133093654604, 0, 0);
int64_t t_23 = (int64_t)t_22;
int32_t t_24 = f_inputs_of(v2);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 133093654604, t_23, l_4);
((int32_t *)d_4)[t_23] = t_24;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_25), 0)) tn_panic(217, 133093654605, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, 1, &t_26), 0)) tn_panic(217, 133093654605, 0, 0);
int64_t t_27 = (int64_t)t_26;
int32_t t_28 = f_where_of(v2);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_4, 0)) tn_panic(1, 133093654605, t_27, l_4);
((int32_t *)d_4)[t_27] = t_28;
}
}

}

own1 = 0;
return v1;
}
static tn_str * f_shader_graph_usual(tn_str * v0) {
tn_str * t_1 = f_usual_shader_graph(v0);
return t_1;
}
static inline S_game_data_Node * f__plain_game_data(int32_t v0, tn_str * v1) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 9395240991);
tn_arr * t_2 = tn_arr_new(0, 8, 9395240991);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 9395240991);
tn_arr * t_2 = tn_arr_new(0, 4, 9395240991);
#endif
S_game_data_Node * t_3 = tn_alloc(sizeof(S_game_data_Node));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static inline int32_t f_place_game_data(S_game_data_Node * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f2; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
tn_str * t_5 = ((tn_str * *)d_4)[(int64_t)v2];
if (((uint8_t)tn_streq(t_5, v1))) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_6 = v0->f2;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 9395241015, t_7, t_6->len);
tn_str * t_8 = ((tn_str * *)t_6->p)[t_7];
if (((uint8_t)tn_streq(t_8, v1))) {
return v2;
}
}

}

return (-1);
}
static inline uint8_t f_has_name_game_data(S_game_data_Node * v0, tn_str * v1) {
int32_t t_1 = f_place_game_data(v0, v1);
return (t_1 >= 0);
}
static S_game_data_Node * f_member_game_data(S_game_data_Node * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = f_place_game_data(v0, v1);
v2 = t_1;
S_game_data_Node * t_2;
uint8_t t_3 = (v2 < 0);
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
S_game_data_Node * t_5 = f__plain_game_data(0, ((tn_str *)&s_4));
t_2 = t_5;
break;
}
default: {
tn_arr * t_6 = v0->f3;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 9395241026, t_7, t_6->len);
S_game_data_Node * t_8 = ((S_game_data_Node * *)t_6->p)[t_7];
t_2 = t_8;
break;
}
}
return t_2;
}
static tn_str * f_text_in(S_game_data_Node * v0, tn_str * v1, tn_str * v2) {
S_game_data_Node * v3;
S_game_data_Node * t_1 = f_member_game_data(v0, v1);
v3 = t_1;
tn_str * t_2;
int32_t t_3 = v3->f0;
uint8_t t_4 = (t_3 == 3);
switch (t_4) {
case INT64_C(1):
{
tn_str * t_5 = v3->f1;
t_2 = t_5;
break;
}
default: {
t_2 = v2;
break;
}
}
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
static tn_arr * f_bytes_of_game_data(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_del_arr_fill(t_1, &(uint8_t){ 0 }, 1, 5176, 9395241279);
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
static tn_str * f__text_game_data(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241301, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v0->f3;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 9395241302, 0, 0);
v0->f3 = t_6;
tn_arr * t_7;
int32_t t_8 = v1.f3;
uint8_t t_9 = (t_8 > 0);
switch (t_9) {
case INT64_C(1):
{
tn_arr * t_10 = v0->f1;
t_7 = t_10;
break;
}
default: {
tn_arr * t_11 = v0->f0;
t_7 = t_11;
break;
}
}
int32_t t_12 = v1.f1;
int32_t t_13 = v1.f2;
tn_arr * t_14 = tn_arr_slice(t_7, t_12, (int64_t)t_13, 1, 5176, 9395241303);
tn_str * t_15 = tn_str_bytes(t_14);
return t_15;
}
static __attribute__((always_inline)) inline S_game_data_Node * f__node_game_data__6(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
S_game_data_Node * v2;
int32_t v3;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241307, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v1.f0;
if ((t_5 < 4)) {
int32_t t_6 = v1.f0;
tn_str * t_7 = f__text_game_data(v0);
S_game_data_Node * t_8 = f__plain_game_data(t_6, t_7);
return t_8;
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9395241309, 0, 0);
v0->f3 = t_10;
int32_t t_11 = v1.f0;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
S_game_data_Node * t_13 = f__plain_game_data(t_11, ((tn_str *)&s_12));
v2 = t_13;
int32_t t_14 = v1.f3;
int32_t t_15 = t_14;
{
for (v3 = 0; v3 < t_15; v3++) {
int32_t t_16 = v1.f0;
if ((t_16 == 5)) {
tn_arr * t_17 = v2->f2;
tn_str * t_18 = f__text_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;
}
tn_arr * t_19 = v2->f3;
S_game_data_Node * t_20 = f__node_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_game_data_Node * f__node_game_data__5(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
S_game_data_Node * v2;
int32_t v3;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241307, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v1.f0;
if ((t_5 < 4)) {
int32_t t_6 = v1.f0;
tn_str * t_7 = f__text_game_data(v0);
S_game_data_Node * t_8 = f__plain_game_data(t_6, t_7);
return t_8;
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9395241309, 0, 0);
v0->f3 = t_10;
int32_t t_11 = v1.f0;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
S_game_data_Node * t_13 = f__plain_game_data(t_11, ((tn_str *)&s_12));
v2 = t_13;
int32_t t_14 = v1.f3;
int32_t t_15 = t_14;
{
for (v3 = 0; v3 < t_15; v3++) {
int32_t t_16 = v1.f0;
if ((t_16 == 5)) {
tn_arr * t_17 = v2->f2;
tn_str * t_18 = f__text_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;
}
tn_arr * t_19 = v2->f3;
S_game_data_Node * t_20 = f__node_game_data__6(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_game_data_Node * f__node_game_data__4(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
S_game_data_Node * v2;
int32_t v3;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241307, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v1.f0;
if ((t_5 < 4)) {
int32_t t_6 = v1.f0;
tn_str * t_7 = f__text_game_data(v0);
S_game_data_Node * t_8 = f__plain_game_data(t_6, t_7);
return t_8;
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9395241309, 0, 0);
v0->f3 = t_10;
int32_t t_11 = v1.f0;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
S_game_data_Node * t_13 = f__plain_game_data(t_11, ((tn_str *)&s_12));
v2 = t_13;
int32_t t_14 = v1.f3;
int32_t t_15 = t_14;
{
for (v3 = 0; v3 < t_15; v3++) {
int32_t t_16 = v1.f0;
if ((t_16 == 5)) {
tn_arr * t_17 = v2->f2;
tn_str * t_18 = f__text_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;
}
tn_arr * t_19 = v2->f3;
S_game_data_Node * t_20 = f__node_game_data__5(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_game_data_Node * f__node_game_data__3(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
S_game_data_Node * v2;
int32_t v3;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241307, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v1.f0;
if ((t_5 < 4)) {
int32_t t_6 = v1.f0;
tn_str * t_7 = f__text_game_data(v0);
S_game_data_Node * t_8 = f__plain_game_data(t_6, t_7);
return t_8;
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9395241309, 0, 0);
v0->f3 = t_10;
int32_t t_11 = v1.f0;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
S_game_data_Node * t_13 = f__plain_game_data(t_11, ((tn_str *)&s_12));
v2 = t_13;
int32_t t_14 = v1.f3;
int32_t t_15 = t_14;
{
for (v3 = 0; v3 < t_15; v3++) {
int32_t t_16 = v1.f0;
if ((t_16 == 5)) {
tn_arr * t_17 = v2->f2;
tn_str * t_18 = f__text_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;
}
tn_arr * t_19 = v2->f3;
S_game_data_Node * t_20 = f__node_game_data__4(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_game_data_Node * f__node_game_data__2(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
S_game_data_Node * v2;
int32_t v3;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241307, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v1.f0;
if ((t_5 < 4)) {
int32_t t_6 = v1.f0;
tn_str * t_7 = f__text_game_data(v0);
S_game_data_Node * t_8 = f__plain_game_data(t_6, t_7);
return t_8;
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9395241309, 0, 0);
v0->f3 = t_10;
int32_t t_11 = v1.f0;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
S_game_data_Node * t_13 = f__plain_game_data(t_11, ((tn_str *)&s_12));
v2 = t_13;
int32_t t_14 = v1.f3;
int32_t t_15 = t_14;
{
for (v3 = 0; v3 < t_15; v3++) {
int32_t t_16 = v1.f0;
if ((t_16 == 5)) {
tn_arr * t_17 = v2->f2;
tn_str * t_18 = f__text_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;
}
tn_arr * t_19 = v2->f3;
S_game_data_Node * t_20 = f__node_game_data__3(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
static __attribute__((always_inline)) inline S_game_data_Node * f__node_game_data__1(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
S_game_data_Node * v2;
int32_t v3;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241307, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v1.f0;
if ((t_5 < 4)) {
int32_t t_6 = v1.f0;
tn_str * t_7 = f__text_game_data(v0);
S_game_data_Node * t_8 = f__plain_game_data(t_6, t_7);
return t_8;
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9395241309, 0, 0);
v0->f3 = t_10;
int32_t t_11 = v1.f0;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
S_game_data_Node * t_13 = f__plain_game_data(t_11, ((tn_str *)&s_12));
v2 = t_13;
int32_t t_14 = v1.f3;
int32_t t_15 = t_14;
{
for (v3 = 0; v3 < t_15; v3++) {
int32_t t_16 = v1.f0;
if ((t_16 == 5)) {
tn_arr * t_17 = v2->f2;
tn_str * t_18 = f__text_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;
}
tn_arr * t_19 = v2->f3;
S_game_data_Node * t_20 = f__node_game_data__2(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
static S_game_data_Node * f__node_game_data(S_game_data__Builder * v0) {
S_game_data_TextSpot v1;
S_game_data_Node * v2;
int32_t v3;
tn_arr * t_1 = v0->f2;
int32_t t_2 = v0->f3;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9395241307, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v1.f0;
if ((t_5 < 4)) {
int32_t t_6 = v1.f0;
tn_str * t_7 = f__text_game_data(v0);
S_game_data_Node * t_8 = f__plain_game_data(t_6, t_7);
return t_8;
}
int32_t t_9 = v0->f3;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9395241309, 0, 0);
v0->f3 = t_10;
int32_t t_11 = v1.f0;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
S_game_data_Node * t_13 = f__plain_game_data(t_11, ((tn_str *)&s_12));
v2 = t_13;
int32_t t_14 = v1.f3;
int32_t t_15 = t_14;
{
for (v3 = 0; v3 < t_15; v3++) {
int32_t t_16 = v1.f0;
if ((t_16 == 5)) {
tn_arr * t_17 = v2->f2;
tn_str * t_18 = f__text_game_data(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;
}
tn_arr * t_19 = v2->f3;
S_game_data_Node * t_20 = f__node_game_data__1(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
((S_game_data_Node * *)t_19->p)[t_19->len++] = t_20;
}

}

return v2;
}
#endif
static S_game_data_Node * f_tree_game_data(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_game_data__Builder * t_1 = tn_alloc(sizeof(S_game_data__Builder));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
S_game_data_Node * t_2 = f__node_game_data(t_1);
return t_2;
}
static inline uint8_t f__ok_graphs(int32_t v0, int32_t v1) {
uint8_t t_1 = (v0 >= 0);
if (t_1) {
t_1 = (v0 < v1);
}
return t_1;
}
static inline uint8_t f_valid_graphs(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
tn_arr * *p_1 = x_1->p;
uint8_t t_1 = 1;
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v1 = p_1[i_1];
tn_arr *x_2 = v1;
int64_t n_2 = x_2->len;
int32_t *p_2 = x_2->p;
uint8_t t_2 = 1;
struct c_mesh_reduce_48 c_mesh_reduce_48 = { p_2, 0, v0 };
if (tn_par(w_mesh_reduce_48, &c_mesh_reduce_48, sizeof c_mesh_reduce_48, n_2, 14, 1)) {
t_2 = !tn_par_any();
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v2 = p_2[i_2];
int32_t t_3 = v0->len;
uint8_t t_4 = f__ok_graphs(v2, t_3);
if (!t_4) { t_2 = 0; break; }
}
}
if (!t_2) { t_1 = 0; break; }
}
return t_1;
}
static tn_enum * f_topological(tn_arr * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_4 * v4;
#else
S_collections_Heap__4d16e6a3_4 * v4;
#endif
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
uint8_t t_1 = f_valid_graphs(v0);
if ((!t_1)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_2 = v0->len;
tn_arr * t_3 = tn_del_arr_fill(t_2, &(int32_t){ 0 }, 4, 5181, 49106911316);
v1 = t_3;
tn_arr * t_4 = v0;
int32_t t_5 = t_4->len;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) {
v2 = ((tn_arr * *)t_4->p)[it_4];
tn_arr * t_7 = v2;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_6, 0)) tn_panic(1, 49106911318, t_9, l_6);
int32_t t_10 = ((int32_t *)d_6)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 49106911318, 0, 0);
((int32_t *)d_6)[t_9] = t_11;
}


}


#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_4 * t_12 = f_heap_int_();
#else
S_collections_Heap__4d16e6a3_4 * t_12 = f_heap_int_();
#endif
v4 = t_12;
int32_t t_13 = v0->len;
int32_t t_14 = t_13;
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
{
for (v5 = 0; v5 < t_14; v5++) { tn_release(m_15); tn_del_round(dr_16);
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 49106911322, t_17, v1->len);
int32_t t_18 = ((int32_t *)v1->p)[t_17];
if ((t_18 == 0)) {
tn_ks = &sv0; tn_ksd = 0;
f_heap_push_int_(v4, v5);
}
}
tn_release(m_15); tn_del_round(dr_16);
}
tn_side_exit(&sv0); tn_del_out(dr_16);
tn_arr * t_19 = tn_del_arr_new(0, 0, 4, 5181, 49106911324);
v6 = t_19;
tn_side sv1; tn_side_enter(&sv1);
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
for (;;) { tn_release(m_20); tn_del_round(dr_21);
int32_t t_22 = f_heap_len_int_(v4);
if (!(t_22 > 0)) break;
int32_t t_23;
E_9212486c t_24 = f_heap_pop_int_(v4);
E_9212486c t_25 = t_24;
switch (t_25.tag) {
case INT64_C(0):
{
v7 = t_25.v0_0;
t_23 = v7;
break;
}
case INT64_C(1):
{
t_23 = 0;
break;
}
default: __builtin_unreachable();
}
v8 = t_23;
tn_del_alive(v6, 0, 49106911327);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv1);
((int32_t *)v6->p)[v6->len++] = v8;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 49106911328, t_26, v0->len);
tn_arr * t_27 = ((tn_arr * *)v0->p)[t_26];
tn_arr * t_28 = t_27;
tn_side sv2; tn_side_enter(&sv2);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v9 = ((int32_t *)t_28->p)[it_28];
int64_t t_31 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 49106911329, t_31, v1->len);
int32_t t_32 = ((int32_t *)v1->p)[t_31];
int32_t t_33; if (__builtin_expect(__builtin_sub_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 49106911329, 0, 0);
((int32_t *)v1->p)[t_31] = t_33;
int64_t t_34 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 49106911330, t_34, v1->len);
int32_t t_35 = ((int32_t *)v1->p)[t_34];
if ((t_35 == 0)) {
tn_ks = &sv1; tn_ksd = 0;
f_heap_push_int_(v4, v9);
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv2); tn_del_out(dr_30);
}
tn_release(m_20); tn_del_round(dr_21);
tn_side_exit(&sv1); tn_del_out(dr_21);
int32_t t_36 = v6->len;
int32_t t_37 = v0->len;
if ((t_36 < t_37)) {
return ((tn_enum *)&tags[1]);
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_caa9cd69_16));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_9cbc26ad_16));
#endif
t_38->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_16 *)t_38)->f0 = v6;
#else
((V_9cbc26ad_16 *)t_38)->f0 = v6;
#endif
return t_38;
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
static inline double f_f32_from_bits(uint64_t v0) {
double t_1 = f_f32_from_core(v0);
return t_1;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__4(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) {
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__3(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__4((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) {
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__2(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__3((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) {
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__1(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__2((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) {
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static tn_str * f_decimal_amounts(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__1((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) {
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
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
tn_arr * t_2 = tn_del_arr_fill(t_1, &(uint8_t){ 0 }, 1, 5176, 81570824211);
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
static inline S_reflect_Reader * f_reader_reflect(tn_arr * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_reflect_Reader * t_3 = tn_alloc(sizeof(S_reflect_Reader));
t_3->f0 = v0;
t_3->f1 = 0;
t_3->f2 = t_1;
t_3->f3 = ((tn_str *)&s_2);
t_3->f4 = 0;
return t_3;
}
static inline void f_bad_reflect(S_reflect_Reader * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_1, ((tn_str *)&s_2)))) {
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 114,101,102,108,101,99,116,58,32,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 32,97,116,32,98,121,116,101,32,0 } };
int32_t t_5 = v0->f1;
_Alignas(8) char b_6[72];
tn_str * t_7 = tn_str_int_at(b_6, t_5);
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v1, ((tn_str *)&s_4), t_7 }, 4);
tn_str * t_9 = tn_keep_ks(t_8, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_9;
}
int32_t t_10 = v0->f2;
v0->f1 = t_10;
}
static inline uint8_t f_need_reflect(S_reflect_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 65179484190, 0, 0);
if ((t_3 >= v1)) {
return 1;
}
static const struct { int32_t len; char d[14]; } s_4 = { 13, { 116,104,101,32,100,97,116,97,32,101,110,100,115,0 } };
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, ((tn_str *)&s_4));
return 0;
}
static void f_done_reflect(S_reflect_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)tn_streq(t_1, ((tn_str *)&s_2)));
if (t_3) {
int32_t t_4 = v0->f1;
int32_t t_5 = v0->f2;
t_3 = (t_4 != t_5);
}
if (t_3) {
int32_t t_6 = v0->f2;
int32_t t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_6, t_7, &t_8), 0)) tn_panic(217, 65179484211, 0, 0);
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, t_8);
static const struct { int32_t len; char d[21]; } s_11 = { 20, { 32,98,121,116,101,115,32,97,114,101,32,108,101,102,116,32,111,118,101,114,0 } };
tn_str * t_12 = tn_concat(t_10, ((tn_str *)&s_11));
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, t_12);
}
}
static inline uint64_t f_get_reflect(S_reflect_Reader * v0, int32_t v1) {
uint64_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_need_reflect(v0, v1);
if ((!t_1)) {
return UINT64_C(0);
}
v2 = UINT64_C(0);
int32_t t_2 = v1;
{
for (v3 = 0; v3 < t_2; v3++) {
tn_arr * t_3 = v0->f0;
int32_t t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, v3, &t_5), 0)) tn_panic(217, 65179484227, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 65179484227, t_6, t_3->len);
int32_t t_7 = ((tn_u8 *)t_3->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(8, v3, &t_8), 0)) tn_panic(217, 65179484227, 0, 0);
v2 = (v2 | ((uint64_t)((uint64_t)((uint64_t)((int64_t)t_7)) << (t_8 & 63))));
}

}

int32_t t_9 = v0->f1;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 65179484229, 0, 0);
v0->f1 = t_10;
return v2;
}
static inline int32_t f_get_int_reflect(S_reflect_Reader * v0) {
int64_t v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 4);
v1 = ((int64_t)t_1);
int64_t t_2 = f_signed_core(v1);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 65179484237, t_2, 4);
return ((int32_t)t_2);
}
static inline float f_get_f32(S_reflect_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 4);
float t_2 = f_f32_from_core_n(((int64_t)t_1));
return t_2;
}
static inline uint8_t f_get_bool_reflect(S_reflect_Reader * v0) {
uint64_t v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 1);
v1 = t_1;
if ((v1 > UINT64_C(1))) {
static const struct { int32_t len; char d[17]; } s_2 = { 16, { 97,32,98,111,111,108,32,105,115,32,48,32,111,114,32,49,0 } };
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, ((tn_str *)&s_2));
}
return (v1 == UINT64_C(1));
}
static inline int32_t f_get_len(S_reflect_Reader * v0) {
int64_t v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint64_t t_1 = f_get_reflect(v0, 4);
v1 = ((int64_t)t_1);
int32_t t_2 = v0->f2;
int32_t t_3 = v0->f1;
if ((v1 > ((int64_t)(((int64_t)t_2) - ((int64_t)t_3))))) {
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 97,32,99,111,117,110,116,32,111,102,32,0 } };
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, v1);
static const struct { int32_t len; char d[23]; } s_7 = { 22, { 32,105,115,32,109,111,114,101,32,116,104,97,110,32,116,104,101,32,100,97,116,97,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_6, ((tn_str *)&s_7) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_bad_reflect(v0, t_8);
return 0;
}
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 65179484309, v1, 4);
return ((int32_t)v1);
}
static tn_str * f_get_str_reflect(S_reflect_Reader * v0) {
int32_t v1;
tn_str * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
int32_t t_1 = f_get_len(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_need_reflect(v0, v1);
if ((!t_2)) {
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
return ((tn_str *)&s_3);
}
tn_arr * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int32_t t_6 = v0->f1;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v1, &t_7), 0)) tn_panic(217, 65179484320, 0, 0);
tn_arr * t_8 = tn_arr_slice(t_4, t_5, (int64_t)t_7, 1, 5176, 65179484320);
tn_str * t_9 = tn_str_bytes(t_8);
v2 = t_9;
int32_t t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v1, &t_11), 0)) tn_panic(217, 65179484321, 0, 0);
v0->f1 = t_11;
return v2;
}
static inline tn_str * f_word_fx_effect(tn_str * v0, int32_t v1) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 32,0 } };
tn_arr * t_2 = tn_split(v0, ((tn_str *)&s_1), 15619588368);
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 15619588368, t_3, t_2->len);
tn_str * t_4 = ((tn_str * *)t_2->p)[t_3];
return t_4;
}
static inline S_fx_effect_Range * f_between_fx_effect(float v0, float v1) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588375);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588375);
S_fx_effect_Range * t_3 = tn_alloc(sizeof(S_fx_effect_Range));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static S_fx_effect_Range * f_only_fx_effect(float v0) {
S_fx_effect_Range * t_1 = f_between_fx_effect(v0, v0);
return t_1;
}
static inline S_fx_effect_Triple f_point_fx_effect(float v0, float v1, float v2) {
return ((S_fx_effect_Triple){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline tn_arr * f__fade_fx_effect(void) {
tn_arr * t_1 = tn_arr_new(2, sizeof(S_fx_effect_ColourKey), 15619588382);
((S_fx_effect_ColourKey *)t_1->p)[0] = ((S_fx_effect_ColourKey){ .f0 = (0.0f), .f1 = ((S_fx_effect_Paint){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f), .f3 = (1.0f) }) });
((S_fx_effect_ColourKey *)t_1->p)[1] = ((S_fx_effect_ColourKey){ .f0 = (1.0f), .f1 = ((S_fx_effect_Paint){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f), .f3 = (0.0f) }) });
return t_1;
}
static inline tn_arr * f__line_fx_effect(float v0, float v1) {
tn_arr * t_1 = tn_arr_new(2, sizeof(S_fx_effect_Key), 15619588385);
((S_fx_effect_Key *)t_1->p)[0] = ((S_fx_effect_Key){ .f0 = (0.0f), .f1 = v0 });
((S_fx_effect_Key *)t_1->p)[1] = ((S_fx_effect_Key){ .f0 = (1.0f), .f1 = v1 });
return t_1;
}
static S_fx_effect_Noise * f_noise_fx_effect(void) {
S_fx_effect_Range * t_1 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_2 = f_point_fx_effect((1.0f), (1.0f), (1.0f));
tn_arr * t_3 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588391);
S_fx_effect_Noise * t_4 = tn_alloc(sizeof(S_fx_effect_Noise));
t_4->f0 = t_1;
t_4->f1 = t_2;
t_4->f2 = (0.5f);
t_4->f3 = (0.0f);
t_4->f4 = 1;
t_4->f5 = (0.5f);
t_4->f6 = (2.0f);
t_4->f7 = 0;
t_4->f8 = (1.0f);
t_4->f9 = (0.0f);
t_4->f10 = (0.0f);
t_4->f11 = t_3;
return t_4;
}
static S_fx_effect_Distances * f_no_distances(void) {
S_fx_effect_Triple t_1 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5184, 15619588394);
S_fx_effect_Distances * t_3 = tn_alloc(sizeof(S_fx_effect_Distances));
t_3->f0 = t_1;
t_3->f1 = (1.0f);
t_3->f2 = 0;
t_3->f3 = t_2;
return t_3;
}
static S_fx_effect_Collision * f_collision_fx_effect(void) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Plane), 15619588397);
S_fx_effect_Triple t_2 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Distances * t_3 = f_no_distances();
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
S_fx_effect_Collision * t_5 = tn_alloc(sizeof(S_fx_effect_Collision));
t_5->f0 = 0;
t_5->f1 = (0.0f);
t_5->f2 = (0.5f);
t_5->f3 = (0.0f);
t_5->f4 = (0.0f);
t_5->f5 = (0.0f);
t_5->f6 = (0.0f);
t_5->f7 = 1;
t_5->f8 = t_1;
t_5->f9 = (0.0f);
t_5->f10 = 0;
t_5->f11 = (0.0f);
t_5->f12 = t_2;
t_5->f13 = t_3;
t_5->f14 = ((tn_str *)&s_4);
return t_5;
}
static S_fx_effect_Trail * f_trail_fx_effect(void) {
tn_arr * t_1 = f__line_fx_effect((1.0f), (0.0f));
tn_arr * t_2 = f__fade_fx_effect();
tn_arr * t_3 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15619588406);
static const struct { int32_t len; char d[13]; } s_4 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
S_fx_effect_Trail * t_5 = tn_alloc(sizeof(S_fx_effect_Trail));
t_5->f0 = 0;
t_5->f1 = (0.3f);
t_5->f2 = (0.0f);
t_5->f3 = t_1;
t_5->f4 = t_2;
t_5->f5 = t_3;
t_5->f6 = ((tn_str *)&s_4);
t_5->f7 = 1;
t_5->f8 = 0;
t_5->f9 = 1;
t_5->f10 = 1;
t_5->f11 = 0;
t_5->f12 = 0;
t_5->f13 = 1;
t_5->f14 = (1.0f);
t_5->f15 = (0.0f);
t_5->f16 = 0;
t_5->f17 = 1;
t_5->f18 = 2;
return t_5;
}
static inline S_fx_effect_Light * f_light_fx_effect(void) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588413);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588413);
S_fx_effect_Light * t_3 = tn_alloc(sizeof(S_fx_effect_Light));
t_3->f0 = 0;
t_3->f1 = ((S_fx_effect_Paint){ .f0 = (1.0f), .f1 = (0.8f), .f2 = (0.6f), .f3 = (1.0f) });
t_3->f2 = (3.0f);
t_3->f3 = (1.0f);
t_3->f4 = (1.0f);
t_3->f5 = 8;
t_3->f6 = 1;
t_3->f7 = 0;
t_3->f8 = 1;
t_3->f9 = t_1;
t_3->f10 = t_2;
return t_3;
}
static S_fx_effect_BySpeed * f_by_speed(void) {
S_fx_effect_Range * t_1 = f_between_fx_effect((0.0f), (1.0f));
tn_arr * t_2 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588416);
S_fx_effect_BySpeed * t_3 = tn_alloc(sizeof(S_fx_effect_BySpeed));
t_3->f0 = 0;
t_3->f1 = t_1;
t_3->f2 = t_2;
return t_3;
}
static S_fx_effect_VelocityOverLife * f_velocity_over_life(void) {
S_fx_effect_Range * t_1 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_2 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_3 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_4 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_5 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_6 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_7 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_8 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_9 = f_only_fx_effect((1.0f));
S_fx_effect_VelocityOverLife * t_10 = tn_alloc(sizeof(S_fx_effect_VelocityOverLife));
t_10->f0 = 0;
t_10->f1 = t_1;
t_10->f2 = t_2;
t_10->f3 = t_3;
t_10->f4 = 0;
t_10->f5 = t_4;
t_10->f6 = t_5;
t_10->f7 = t_6;
t_10->f8 = t_7;
t_10->f9 = t_8;
t_10->f10 = t_9;
return t_10;
}
static inline S_fx_effect_Trigger * f_trigger(void) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15619588425);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15619588425);
#endif
S_fx_effect_Trigger * t_2 = tn_alloc(sizeof(S_fx_effect_Trigger));
t_2->f0 = 0;
t_2->f1 = t_1;
t_2->f2 = 0;
t_2->f3 = 0;
t_2->f4 = 0;
t_2->f5 = 0;
t_2->f6 = (0.0f);
return t_2;
}
static S_fx_effect_Emitter * f_emitter_fx_effect(int32_t v0) {
static const struct { int32_t len; char d[13]; } s_1 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
S_fx_effect_Range * t_2 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_3 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_4 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_5 = f_between_fx_effect((0.5f), (1.0f));
S_fx_effect_Range * t_6 = f_between_fx_effect((1.0f), (2.0f));
S_fx_effect_Range * t_7 = f_between_fx_effect((0.3f), (0.5f));
S_fx_effect_Range * t_8 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_9 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_10 = f_point_fx_effect((0.0f), (1.0f), (0.0f));
S_fx_effect_Triple t_11 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_12 = f_only_fx_effect((0.0f));
tn_arr * t_13 = f__line_fx_effect((1.0f), (1.0f));
tn_arr * t_14 = f__fade_fx_effect();
S_fx_effect_Range * t_15 = f_only_fx_effect((1.0f));
S_fx_effect_Triple t_16 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_17 = tn_arr_new(0, 8, 15619588432);
#else
tn_arr * t_17 = tn_arr_new(0, 4, 15619588432);
#endif
tn_arr * t_18 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15619588432);
tn_arr * t_19 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15619588432);
S_fx_effect_Triple t_20 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_21 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_22 = f_between_fx_effect((0.0f), (1.0f));
S_fx_effect_Range * t_23 = f_between_fx_effect((0.0f), (1.0f));
tn_arr * t_24 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15619588434);
tn_arr * t_25 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588434);
S_fx_effect_Noise * t_26 = f_noise_fx_effect();
S_fx_effect_Range * t_27 = f_only_fx_effect((0.0f));
S_fx_effect_Triple t_28 = f_point_fx_effect((1.0f), (1.0f), (1.0f));
S_fx_effect_Collision * t_29 = f_collision_fx_effect();
#if __SIZEOF_POINTER__ == 8
tn_arr * t_30 = tn_arr_new(0, 8, 15619588435);
#else
tn_arr * t_30 = tn_arr_new(0, 4, 15619588435);
#endif
S_fx_effect_Trail * t_31 = f_trail_fx_effect();
S_fx_effect_Light * t_32 = f_light_fx_effect();
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
S_fx_effect_Triple t_34 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
S_fx_effect_Range * t_35 = f_only_fx_effect((1.0f));
S_fx_effect_Range * t_36 = f_only_fx_effect((1.0f));
S_fx_effect_Range * t_37 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_38 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_39 = f_only_fx_effect((1.0f));
tn_arr * t_40 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 15619588439);
tn_arr * t_41 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588439);
tn_arr * t_42 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588439);
tn_arr * t_43 = tn_arr_new(0, sizeof(S_fx_effect_Key), 15619588439);
S_fx_effect_Range * t_44 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_45 = f_only_fx_effect((0.0f));
S_fx_effect_BySpeed * t_46 = f_by_speed();
S_fx_effect_VelocityOverLife * t_47 = f_velocity_over_life();
S_fx_effect_Range * t_48 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_49 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_50 = f_only_fx_effect((0.0f));
S_fx_effect_Force * t_51 = tn_alloc(sizeof(S_fx_effect_Force));
t_51->f0 = 0;
t_51->f1 = t_48;
t_51->f2 = t_49;
t_51->f3 = t_50;
t_51->f4 = 0;
t_51->f5 = 0;
S_fx_effect_Range * t_52 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_53 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_54 = f_only_fx_effect((0.0f));
S_fx_effect_Limits * t_55 = tn_alloc(sizeof(S_fx_effect_Limits));
t_55->f0 = 0;
t_55->f1 = t_52;
t_55->f2 = t_53;
t_55->f3 = t_54;
t_55->f4 = 0;
S_fx_effect_Range * t_56 = f_only_fx_effect((1.0f));
S_fx_effect_Inherit * t_57 = tn_alloc(sizeof(S_fx_effect_Inherit));
t_57->f0 = 0;
t_57->f1 = 0;
t_57->f2 = t_56;
S_fx_effect_BySpeed * t_58 = f_by_speed();
S_fx_effect_Range * t_59 = f_only_fx_effect((0.0f));
S_fx_effect_Range * t_60 = f_only_fx_effect((0.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_61 = tn_arr_new(0, 8, 15619588444);
#else
tn_arr * t_61 = tn_arr_new(0, 4, 15619588444);
#endif
S_fx_effect_Triple t_62 = f_point_fx_effect((0.0f), (0.0f), (0.0f));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_63 = tn_arr_new(0, 8, 15619588445);
#else
tn_arr * t_63 = tn_arr_new(0, 4, 15619588445);
#endif
S_fx_effect_Trigger * t_64 = f_trigger();
S_fx_effect_Emitter * t_65 = tn_alloc(sizeof(S_fx_effect_Emitter));
t_65->f0 = v0;
t_65->f1 = 0;
t_65->f2 = 0;
t_65->f3 = ((tn_str *)&s_1);
t_65->f4 = 1;
t_65->f5 = 1;
t_65->f6 = (0.0f);
t_65->f7 = 1;
t_65->f8 = 0;
t_65->f9 = 0;
t_65->f10 = 0;
t_65->f11 = t_2;
t_65->f12 = t_3;
t_65->f13 = t_4;
t_65->f14 = (0.0f);
t_65->f15 = 0;
t_65->f16 = t_5;
t_65->f17 = t_6;
t_65->f18 = t_7;
t_65->f19 = t_8;
t_65->f20 = t_9;
t_65->f21 = t_10;
t_65->f22 = (180.0f);
t_65->f23 = 0;
t_65->f24 = (0.0f);
t_65->f25 = t_11;
t_65->f26 = t_12;
t_65->f27 = (0.0f);
t_65->f28 = t_13;
t_65->f29 = t_14;
t_65->f30 = 1;
t_65->f31 = t_15;
t_65->f32 = t_16;
t_65->f33 = t_17;
t_65->f34 = t_18;
t_65->f35 = 0;
t_65->f36 = t_19;
t_65->f37 = 0;
t_65->f38 = 0;
t_65->f39 = 0;
t_65->f40 = t_20;
t_65->f41 = t_21;
t_65->f42 = t_22;
t_65->f43 = t_23;
t_65->f44 = t_24;
t_65->f45 = t_25;
t_65->f46 = t_26;
t_65->f47 = (1.0f);
t_65->f48 = t_27;
t_65->f49 = (360.0f);
t_65->f50 = (1.0f);
t_65->f51 = (0.0f);
t_65->f52 = 0;
t_65->f53 = t_28;
t_65->f54 = t_29;
t_65->f55 = t_30;
t_65->f56 = t_31;
t_65->f57 = t_32;
t_65->f58 = 0;
t_65->f59 = (0.2f);
t_65->f60 = (0.0f);
t_65->f61 = 0;
t_65->f62 = ((tn_str *)&s_33);
t_65->f63 = t_34;
t_65->f64 = (0.0f);
t_65->f65 = (0.0f);
t_65->f66 = (0.0f);
t_65->f67 = 0;
t_65->f68 = (0.0f);
t_65->f69 = 0;
t_65->f70 = (1.0f);
t_65->f71 = (0.0f);
t_65->f72 = 0;
t_65->f73 = t_35;
t_65->f74 = t_36;
t_65->f75 = 0;
t_65->f76 = t_37;
t_65->f77 = t_38;
t_65->f78 = t_39;
t_65->f79 = t_40;
t_65->f80 = t_41;
t_65->f81 = t_42;
t_65->f82 = t_43;
t_65->f83 = 0;
t_65->f84 = t_44;
t_65->f85 = t_45;
t_65->f86 = t_46;
t_65->f87 = t_47;
t_65->f88 = t_51;
t_65->f89 = t_55;
t_65->f90 = (1.0f);
t_65->f91 = 0;
t_65->f92 = 0;
t_65->f93 = t_57;
t_65->f94 = t_58;
t_65->f95 = (0.0f);
t_65->f96 = (-1);
t_65->f97 = t_59;
t_65->f98 = t_60;
t_65->f99 = (0.0f);
t_65->f100 = (0.0f);
t_65->f101 = t_61;
t_65->f102 = t_62;
t_65->f103 = (0.0f);
t_65->f104 = 0;
t_65->f105 = 0;
t_65->f106 = (0.0f);
t_65->f107 = (0.0f);
t_65->f108 = t_63;
t_65->f109 = 0;
t_65->f110 = t_64;
return t_65;
}
static inline S_fx_effect_Effect * f_effect_fx_effect(void) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15619588455);
tn_arr * t_2 = tn_arr_new(0, 8, 15619588455);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15619588455);
tn_arr * t_2 = tn_arr_new(0, 4, 15619588455);
#endif
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 15619588455);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 15619588455);
#endif
S_fx_effect_Model * t_6 = tn_alloc(sizeof(S_fx_effect_Model));
t_6->f0 = ((tn_str *)&s_3);
t_6->f1 = ((tn_str *)&s_4);
t_6->f2 = (1.0f);
t_6->f3 = 0;
t_6->f4 = 1;
t_6->f5 = t_5;
S_fx_effect_Effect * t_7 = tn_alloc(sizeof(S_fx_effect_Effect));
t_7->f0 = t_1;
t_7->f1 = t_2;
t_7->f2 = t_6;
return t_7;
}
static inline uint8_t f_curved_fx_effect(S_fx_effect_Range * v0) {
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
return (t_2 > 0);
}
static inline uint8_t f_same_fx_effect(S_fx_effect_Range * v0, float v1, float v2) {
uint8_t t_1 = f_curved_fx_effect(v0);
uint8_t t_2 = (!t_1);
if (t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 == 0);
}
uint8_t t_5 = t_2;
if (t_5) {
float t_6 = v0->f0;
t_5 = (t_6 == v1);
}
uint8_t t_7 = t_5;
if (t_7) {
float t_8 = v0->f1;
t_7 = (t_8 == v2);
}
return t_7;
}
static inline uint8_t f_noisy(S_fx_effect_Noise * v0) {
S_fx_effect_Range * t_1 = v0->f0;
float t_2 = t_1->f1;
uint8_t t_3 = ((uint8_t)tn_lt_f32((0.0f), t_2));
if (!t_3) {
S_fx_effect_Range * t_4 = v0->f0;
uint8_t t_5 = f_curved_fx_effect(t_4);
t_3 = t_5;
}
return t_3;
}
static tn_str * f__real_fx_write(float v0) {
double v1;
uint64_t v2;
double v3;
tn_str * v4;
int32_t v5;
tn_str * v6;
double t_1 = ((double)v0);
double t_2 = fabs(t_1);
v1 = (t_2 * (1000.0));
uint8_t t_3 = (v1 != v1);
if (!t_3) {
t_3 = (v1 > (9e18));
}
if (t_3) {
tn_str * t_4;
uint8_t t_5 = (v1 != v1);
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 48,0 } };
t_4 = ((tn_str *)&s_6);
break;
}
default: {
tn_str * t_7;
uint8_t t_8 = ((uint8_t)tn_lt_f32(v0, (0.0f)));
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 45,0 } };
t_7 = ((tn_str *)&s_9);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
t_7 = ((tn_str *)&s_10);
break;
}
}
double t_11 = ((double)v0);
double t_12 = fabs(t_11);
double t_13 = tn_min_f64(t_12, (1.8e19));
uint64_t t_14 = tn_f2u(t_13);
tn_str * t_15 = tn_str_u64(t_14);
tn_str * t_16 = tn_concat(t_7, t_15);
t_4 = t_16;
break;
}
}
return t_4;
}
uint64_t t_17 = tn_f2u(v1);
v2 = t_17;
v3 = (v1 - ((double)v2));
uint8_t t_18 = (v3 > (0.5));
if (!t_18) {
uint8_t t_19 = (v3 == (0.5));
if (t_19) {
uint64_t t_20 = UINT64_C(2);
if (__builtin_expect(t_20 == 0, 0)) tn_panic(2, 15653142539, 0, 0);
t_19 = ((v2 % t_20) == UINT64_C(1));
}
t_18 = t_19;
}
if (t_18) {
v2 = (v2 + UINT64_C(1));
}
if ((v2 == UINT64_C(0))) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 48,0 } };
return ((tn_str *)&s_21);
}
tn_str * t_22;
uint8_t t_23 = ((uint8_t)tn_lt_f32(v0, (0.0f)));
switch (t_23) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 45,0 } };
t_22 = ((tn_str *)&s_24);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
t_22 = ((tn_str *)&s_25);
break;
}
}
uint64_t t_26 = UINT64_C(1000);
if (__builtin_expect(t_26 == 0, 0)) tn_panic(2, 15653142541, 0, 0);
tn_str * t_27 = tn_str_u64((v2 / t_26));
tn_str * t_28 = tn_concat(t_22, t_27);
v4 = t_28;
uint64_t t_29 = UINT64_C(1000);
if (__builtin_expect(t_29 == 0, 0)) tn_panic(2, 15653142542, 0, 0);
uint64_t t_30 = (v2 % t_29);
if (__builtin_expect(t_30 > INT32_MAX, 0)) tn_panic(117, 15653142542, t_30, 4);
v5 = ((int32_t)t_30);
if ((v5 == 0)) {
return v4;
}
tn_str * t_31;
uint8_t t_32 = ((v5 % 100) == 0);
switch (t_32) {
case INT64_C(1):
{
tn_str * t_33 = tn_str_int((v5 / 100));
t_31 = t_33;
break;
}
default: {
tn_str * t_34;
uint8_t t_35 = ((v5 % 10) == 0);
switch (t_35) {
case INT64_C(1):
{
tn_str * t_36;
uint8_t t_37 = (v5 < 100);
switch (t_37) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_38 = { 1, { 48,0 } };
t_36 = ((tn_str *)&s_38);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_39 = { 0, { 0 } };
t_36 = ((tn_str *)&s_39);
break;
}
}
_Alignas(8) char b_40[72];
tn_str * t_41 = tn_str_int_at(b_40, (v5 / 10));
tn_str * t_42 = tn_concat(t_36, t_41);
t_34 = t_42;
break;
}
default: {
tn_str * t_43;
uint8_t t_44 = (v5 < 100);
switch (t_44) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_45 = { 1, { 48,0 } };
t_43 = ((tn_str *)&s_45);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_46 = { 0, { 0 } };
t_43 = ((tn_str *)&s_46);
break;
}
}
tn_str * t_47;
uint8_t t_48 = (v5 < 10);
switch (t_48) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_49 = { 1, { 48,0 } };
t_47 = ((tn_str *)&s_49);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
t_47 = ((tn_str *)&s_50);
break;
}
}
_Alignas(8) char b_51[72];
tn_str * t_52 = tn_str_int_at(b_51, v5);
tn_str * t_53 = tn_concat_n((tn_str *[]){ t_43, t_47, t_52 }, 3);
t_34 = t_53;
break;
}
}
t_31 = t_34;
break;
}
}
v6 = t_31;
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 46,0 } };
tn_str * t_55 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_54), v6 }, 3);
return t_55;
}
static inline tn_str * f__list_fx_write(tn_arr * v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 91,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 44,0 } };
tn_str * t_3 = tn_join(v0, ((tn_str *)&s_2));
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 93,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_3, ((tn_str *)&s_4) }, 3);
return t_5;
}
static inline tn_str * f__pair_fx_write(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 91,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 93,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 5);
return t_4;
}
static tn_str * f__three_fx_write(S_fx_effect_Triple v0) {
float t_1 = v0.f0;
tn_str * t_2 = f__real_fx_write(t_1);
float t_3 = v0.f1;
tn_str * t_4 = f__real_fx_write(t_3);
float t_5 = v0.f2;
tn_str * t_6 = f__real_fx_write(t_5);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(3, 8, 15653142552);
#else
tn_arr * t_7 = tn_arr_new(3, 4, 15653142552);
#endif
((tn_str * *)t_7->p)[0] = t_2;
((tn_str * *)t_7->p)[1] = t_4;
((tn_str * *)t_7->p)[2] = t_6;
tn_str * t_8 = f__list_fx_write(t_7);
return t_8;
}
static tn_str * f__keys_fx_write(tn_arr * v0) {
S_fx_effect_Key v1;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
S_fx_effect_Key *p_1 = x_1->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_1 = tn_arr_new(n_1, 8, 15653142554);
#else
tn_arr *t_1 = tn_arr_new(n_1, 4, 15653142554);
#endif
tn_str * *o_1 = t_1->p;
struct c_mesh_reduce_886 c_mesh_reduce_886 = { p_1, o_1 };
if (tn_par(w_mesh_reduce_792, &c_mesh_reduce_886, sizeof c_mesh_reduce_886, n_1, 2484, 0)) {
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v1 = p_1[i_1];
float t_2 = v1.f0;
tn_str * t_3 = f__real_fx_write(t_2);
float t_4 = v1.f1;
tn_str * t_5 = f__real_fx_write(t_4);
tn_str * t_6 = f__pair_fx_write(t_3, t_5);
o_1[i_1] = t_6;
}
}
tn_str * t_7 = f__list_fx_write(t_1);
return t_7;
}
static tn_str * f__range_fx_write(S_fx_effect_Range * v0) {
uint8_t t_1 = f_curved_fx_effect(v0);
if (t_1) {
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 123,34,99,117,114,118,101,34,58,0 } };
tn_arr * t_3 = v0->f2;
tn_str * t_4 = f__keys_fx_write(t_3);
tn_str * t_5;
tn_arr * t_6 = v0->f3;
int32_t t_7 = t_6->len;
uint8_t t_8 = (t_7 > 0);
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s_9 = { 12, { 44,34,99,117,114,118,101,77,105,110,34,58,0 } };
tn_arr * t_10 = v0->f3;
tn_str * t_11 = f__keys_fx_write(t_10);
tn_str * t_12 = tn_concat(((tn_str *)&s_9), t_11);
t_5 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_5 = ((tn_str *)&s_13);
break;
}
}
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 125,0 } };
tn_str * t_15 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_4, t_5, ((tn_str *)&s_14) }, 4);
return t_15;
}
tn_str * t_16;
float t_17 = v0->f0;
float t_18 = v0->f1;
uint8_t t_19 = (t_17 == t_18);
switch (t_19) {
case INT64_C(1):
{
float t_20 = v0->f0;
tn_str * t_21 = f__real_fx_write(t_20);
t_16 = t_21;
break;
}
default: {
float t_22 = v0->f0;
tn_str * t_23 = f__real_fx_write(t_22);
float t_24 = v0->f1;
tn_str * t_25 = f__real_fx_write(t_24);
tn_str * t_26 = f__pair_fx_write(t_23, t_25);
t_16 = t_26;
break;
}
}
return t_16;
}
static inline tn_str * f__channel_fx_write(float v0) {
int32_t v1;
float t_1 = tn_max_f32(v0, (0.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
double t_3 = floor((((double)(t_2 * (255.0f))) + (0.5)));
int32_t t_4 = tn_f2i32(t_3);
v1 = t_4;
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_6 = (int64_t)(v1 / 16);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)((tn_str *)&s_5)->len, 0)) tn_panic(1, 15653142565, t_6, ((tn_str *)&s_5)->len);
int32_t t_7 = (uint8_t)((tn_str *)&s_5)->d[t_6];
tn_str * t_8 = tn_chr(t_7, 15653142565);
static const struct { int32_t len; char d[17]; } s_9 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_10 = (int64_t)(v1 % 16);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)((tn_str *)&s_9)->len, 0)) tn_panic(1, 15653142565, t_10, ((tn_str *)&s_9)->len);
int32_t t_11 = (uint8_t)((tn_str *)&s_9)->d[t_10];
tn_str * t_12 = tn_chr(t_11, 15653142565);
tn_str * t_13 = tn_concat(t_8, t_12);
return t_13;
}
static tn_str * f_colour_fx_write(S_fx_effect_Paint v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 35,0 } };
float t_2 = v0.f0;
tn_str * t_3 = f__channel_fx_write(t_2);
float t_4 = v0.f1;
tn_str * t_5 = f__channel_fx_write(t_4);
float t_6 = v0.f2;
tn_str * t_7 = f__channel_fx_write(t_6);
float t_8 = v0.f3;
tn_str * t_9 = f__channel_fx_write(t_8);
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_3, t_5, t_7, t_9 }, 5);
return t_10;
}
static tn_str * f__colours_fx_write(tn_arr * v0) {
S_fx_effect_ColourKey v1;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_1 = tn_arr_new(v0->len, 8, 15653142570);
#else
tn_arr *t_1 = tn_arr_new(v0->len, 4, 15653142570);
#endif
t_1->len = 0;
for (int64_t i_1 = 0; i_1 < v0->len; i_1++) {
v1 = ((S_fx_effect_ColourKey *)v0->p)[i_1];
float t_2 = v1.f0;
tn_str * t_3 = f__real_fx_write(t_2);
S_fx_effect_Paint t_4 = v1.f1;
tn_str * t_5 = f_colour_fx_write(t_4);
tn_str * t_6 = f_quote_json(t_5);
tn_str * t_7 = f__pair_fx_write(t_3, t_6);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow(t_1, 8);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow(t_1, 4);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_7;

}
tn_str * t_8 = f__list_fx_write(t_1);
return t_8;
}
static inline S_fx_write_Out * f__new_fx_write(void) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15653142575);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15653142575);
#endif
S_fx_write_Out * t_2 = tn_alloc(sizeof(S_fx_write_Out));
t_2->f0 = t_1;
return t_2;
}
static inline void f__put_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 34,0 } };
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 34,58,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3), v2 }, 4);
tn_str * t_5 = tn_keep_ks(t_4, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_5;
}
static inline tn_str * f__text_fx_write(S_fx_write_Out * v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 123,0 } };
tn_arr * t_2 = v0->f0;
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 44,0 } };
tn_str * t_4 = tn_join(t_2, ((tn_str *)&s_3));
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 125,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_4, ((tn_str *)&s_5) }, 3);
return t_6;
}
static void f__word_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = f_quote_json(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
static void f__choice_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = f_word_fx_effect(v4, v2);
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, v1, t_1);
}
}
static void f__number_fx_write(S_fx_write_Out * v0, tn_str * v1, float v2, float v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = f__real_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
}
static void f__whole_fx_write(S_fx_write_Out * v0, tn_str * v1, int32_t v2, int32_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = tn_str_int(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
}
static void f__flag_fx_write(S_fx_write_Out * v0, tn_str * v1, uint8_t v2, uint8_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v2 != v3)) {
tn_str * t_1 = tn_str_bool(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_1);
}
}
static void f__place_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Triple v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v2.f0;
uint8_t t_2 = (t_1 != (0.0f));
if (!t_2) {
float t_3 = v2.f1;
t_2 = (t_3 != (0.0f));
}
uint8_t t_4 = t_2;
if (!t_4) {
float t_5 = v2.f2;
t_4 = (t_5 != (0.0f));
}
if (t_4) {
tn_str * t_6 = f__three_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_6);
}
}
static void f__between_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2, float v3, float v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_same_fx_effect(v2, v3, v4);
if ((!t_1)) {
tn_str * t_2 = f__range_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_2);
}
}
static void f__amount_fx_write(S_fx_write_Out * v0, tn_str * v1, S_fx_effect_Range * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_curved_fx_effect(v2);
uint8_t t_2 = t_1;
if (!t_2) {
float t_3 = v2->f0;
t_2 = (t_3 != (0.0f));
}
uint8_t t_4 = t_2;
if (!t_4) {
float t_5 = v2->f1;
t_4 = (t_5 != (0.0f));
}
if (t_4) {
tn_str * t_6 = f__range_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_6);
}
}
static void f__curve_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
if ((t_1 > 0)) {
tn_str * t_2 = f__keys_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_2);
}
}
static void f__gradient_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
if ((t_1 > 0)) {
tn_str * t_2 = f__colours_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_2);
}
}
static void f__names_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_arr * v2) {
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
if ((t_1 > 0)) {
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(v2->len, 8, 15653142620);
#else
tn_arr *t_2 = tn_arr_new(v2->len, 4, 15653142620);
#endif
t_2->len = 0;
for (int64_t i_2 = 0; i_2 < v2->len; i_2++) {
v3 = ((tn_str * *)v2->p)[i_2];
tn_str * t_3 = f_quote_json(v3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow(t_2, 8);
#else
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow(t_2, 4);
#endif
((tn_str * *)t_2->p)[t_2->len++] = t_3;

}
tn_str * t_4 = f__list_fx_write(t_2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_4);
}
}
static void f__by_speed_fx_write(S_fx_write_Out * v0, tn_str * v1, tn_str * v2, S_fx_effect_BySpeed * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v3->f0;
if (t_1) {
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 123,34,115,112,101,101,100,34,58,0 } };
S_fx_effect_Range * t_3 = v3->f1;
tn_str * t_4 = f__range_fx_write(t_3);
static const struct { int32_t len; char d[3]; } s_5 = { 2, { 44,34,0 } };
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 34,58,0 } };
tn_arr * t_7 = v3->f2;
tn_str * t_8 = f__keys_fx_write(t_7);
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 125,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_4, ((tn_str *)&s_5), v2, ((tn_str *)&s_6), t_8, ((tn_str *)&s_9) }, 7);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, v1, t_10);
}
}
static void f__bursts_fx_write(S_fx_write_Out * v0, tn_arr * v1) {
tn_arr * v2;
S_fx_effect_Burst * v3;
S_fx_write_Out * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
if ((t_1 == 0)) {
return;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 15653142629);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 15653142629);
#endif
v2 = t_2;
tn_arr * t_3 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((S_fx_effect_Burst * *)t_3->p)[it_3];
int32_t t_6 = v3->f2;
uint8_t t_7 = (t_6 == 1);
if (t_7) {
S_fx_effect_Range * t_8 = v3->f1;
uint8_t t_9 = f_curved_fx_effect(t_8);
t_7 = (!t_9);
}
uint8_t t_10 = t_7;
if (t_10) {
S_fx_effect_Range * t_11 = v3->f1;
float t_12 = t_11->f0;
S_fx_effect_Range * t_13 = v3->f1;
float t_14 = t_13->f1;
t_10 = (t_12 == t_14);
}
uint8_t t_15 = t_10;
if (t_15) {
float t_16 = v3->f4;
t_15 = (t_16 == (1.0f));
}
if (t_15) {
float t_17 = v3->f0;
tn_str * t_18 = f__real_fx_write(t_17);
S_fx_effect_Range * t_19 = v3->f1;
float t_20 = t_19->f0;
tn_str * t_21 = f__real_fx_write(t_20);
tn_str * t_22 = f__pair_fx_write(t_18, t_21);
tn_str * t_23 = tn_keep_str(t_22, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_23;
continue;
}
S_fx_write_Out * t_24 = f__new_fx_write();
v4 = t_24;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,105,109,101,0 } };
float t_26 = v3->f0;
tn_str * t_27 = f__real_fx_write(t_26);
f__put_fx_write(v4, ((tn_str *)&s_25), t_27);
static const struct { int32_t len; char d[6]; } s_28 = { 5, { 99,111,117,110,116,0 } };
S_fx_effect_Range * t_29 = v3->f1;
tn_str * t_30 = f__range_fx_write(t_29);
f__put_fx_write(v4, ((tn_str *)&s_28), t_30);
int32_t t_31 = v3->f2;
if ((t_31 != 1)) {
static const struct { int32_t len; char d[7]; } s_32 = { 6, { 99,121,99,108,101,115,0 } };
int32_t t_33 = v3->f2;
tn_str * t_34 = tn_str_int(t_33);
f__put_fx_write(v4, ((tn_str *)&s_32), t_34);
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 105,110,116,101,114,118,97,108,0 } };
float t_36 = v3->f3;
tn_str * t_37 = f__real_fx_write(t_36);
f__put_fx_write(v4, ((tn_str *)&s_35), t_37);
}
static const struct { int32_t len; char d[7]; } s_38 = { 6, { 99,104,97,110,99,101,0 } };
float t_39 = v3->f4;
f__number_fx_write(v4, ((tn_str *)&s_38), t_39, (1.0f));
tn_str * t_40 = f__text_fx_write(v4);
tn_str * t_41 = tn_keep_str(t_40, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_41;
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
static const struct { int32_t len; char d[7]; } s_42 = { 6, { 98,117,114,115,116,115,0 } };
tn_str * t_43 = f__list_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_42), t_43);
}
static void f__start_colour_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1) {
tn_arr * v2;
S_fx_write_Out * v3;
S_fx_effect_ColourKey v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f34;
v2 = t_1;
tn_arr * t_2 = v1->f36;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_3 > 0);
if (!t_4) {
uint8_t t_5 = v1->f37;
t_4 = t_5;
}
if (t_4) {
S_fx_write_Out * t_6 = f__new_fx_write();
v3 = t_6;
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 103,114,97,100,105,101,110,116,0 } };
tn_str * t_8 = f__colours_fx_write(v2);
f__put_fx_write(v3, ((tn_str *)&s_7), t_8);
static const struct { int32_t len; char d[12]; } s_9 = { 11, { 103,114,97,100,105,101,110,116,77,105,110,0 } };
tn_arr * t_10 = v1->f36;
f__gradient_fx_write(v3, ((tn_str *)&s_9), t_10);
static const struct { int32_t len; char d[9]; } s_11 = { 8, { 111,118,101,114,84,105,109,101,0 } };
uint8_t t_12 = v1->f37;
f__flag_fx_write(v3, ((tn_str *)&s_11), t_12, 0);
static const struct { int32_t len; char d[11]; } s_13 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
tn_str * t_14 = f__text_fx_write(v3);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_13), t_14);
} else {
int32_t t_15 = v2->len;
if ((t_15 == 1)) {
static const struct { int32_t len; char d[11]; } s_16 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 15653142657, t_17, v2->len);
S_fx_effect_Paint t_18 = ((S_fx_effect_ColourKey *)v2->p)[t_17].f1;
tn_str * t_19 = f_colour_fx_write(t_18);
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_16), t_19);
} else {
uint8_t t_20 = v1->f35;
uint8_t t_21 = t_20;
if (t_21) {
int32_t t_22 = v2->len;
t_21 = (t_22 == 2);
}
if (t_21) {
static const struct { int32_t len; char d[11]; } s_23 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
tn_arr *x_24 = v2;
int64_t n_24 = x_24->len;
S_fx_effect_ColourKey *p_24 = x_24->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_24 = tn_arr_new(n_24, 8, 15653142659);
#else
tn_arr *t_24 = tn_arr_new(n_24, 4, 15653142659);
#endif
tn_str * *o_24 = t_24->p;
struct c_mesh_reduce_887 c_mesh_reduce_887 = { p_24, o_24 };
if (tn_par(w_mesh_reduce_793, &c_mesh_reduce_887, sizeof c_mesh_reduce_887, n_24, 1110, 0)) {
} else {
for (int64_t i_24 = 0; i_24 < n_24; i_24++) {
v4 = p_24[i_24];
S_fx_effect_Paint t_25 = v4.f1;
tn_str * t_26 = f_colour_fx_write(t_25);
o_24[i_24] = t_26;
}
}
tn_ks = ks; tn_ksd = 0;
f__names_fx_write(v0, ((tn_str *)&s_23), t_24);
} else {
static const struct { int32_t len; char d[11]; } s_27 = { 10, { 115,116,97,114,116,67,111,108,111,114,0 } };
tn_ks = ks; tn_ksd = 0;
f__gradient_fx_write(v0, ((tn_str *)&s_27), v2);
}
}
}
}
static void f__noise_fx_write(S_fx_write_Out * v0, S_fx_effect_Noise * v1) {
S_fx_write_Out * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_noisy(v1);
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 115,116,114,101,110,103,116,104,0 } };
S_fx_effect_Range * t_4 = v1->f0;
tn_str * t_5 = f__range_fx_write(t_4);
f__put_fx_write(v2, ((tn_str *)&s_3), t_5);
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 102,114,101,113,117,101,110,99,121,0 } };
float t_7 = v1->f2;
tn_str * t_8 = f__real_fx_write(t_7);
f__put_fx_write(v2, ((tn_str *)&s_6), t_8);
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 115,99,114,111,108,108,0 } };
float t_10 = v1->f3;
f__number_fx_write(v2, ((tn_str *)&s_9), t_10, (0.0f));
float t_11 = v1->f1.f0;
uint8_t t_12 = (t_11 != (1.0f));
if (!t_12) {
float t_13 = v1->f1.f1;
t_12 = (t_13 != (1.0f));
}
uint8_t t_14 = t_12;
if (!t_14) {
float t_15 = v1->f1.f2;
t_14 = (t_15 != (1.0f));
}
if (t_14) {
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 97,120,101,115,0 } };
S_fx_effect_Triple t_17 = v1->f1;
tn_str * t_18 = f__three_fx_write(t_17);
f__put_fx_write(v2, ((tn_str *)&s_16), t_18);
}
int32_t t_19 = v1->f4;
if ((t_19 != 1)) {
static const struct { int32_t len; char d[8]; } s_20 = { 7, { 111,99,116,97,118,101,115,0 } };
int32_t t_21 = v1->f4;
tn_str * t_22 = tn_str_int(t_21);
f__put_fx_write(v2, ((tn_str *)&s_20), t_22);
static const struct { int32_t len; char d[17]; } s_23 = { 16, { 111,99,116,97,118,101,77,117,108,116,105,112,108,105,101,114,0 } };
float t_24 = v1->f5;
tn_str * t_25 = f__real_fx_write(t_24);
f__put_fx_write(v2, ((tn_str *)&s_23), t_25);
static const struct { int32_t len; char d[12]; } s_26 = { 11, { 111,99,116,97,118,101,83,99,97,108,101,0 } };
float t_27 = v1->f6;
tn_str * t_28 = f__real_fx_write(t_27);
f__put_fx_write(v2, ((tn_str *)&s_26), t_28);
}
static const struct { int32_t len; char d[8]; } s_29 = { 7, { 100,97,109,112,105,110,103,0 } };
uint8_t t_30 = v1->f7;
f__flag_fx_write(v2, ((tn_str *)&s_29), t_30, 0);
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 112,111,115,105,116,105,111,110,0 } };
float t_32 = v1->f8;
f__number_fx_write(v2, ((tn_str *)&s_31), t_32, (1.0f));
static const struct { int32_t len; char d[9]; } s_33 = { 8, { 114,111,116,97,116,105,111,110,0 } };
float t_34 = v1->f9;
f__number_fx_write(v2, ((tn_str *)&s_33), t_34, (0.0f));
static const struct { int32_t len; char d[5]; } s_35 = { 4, { 115,105,122,101,0 } };
float t_36 = v1->f10;
f__number_fx_write(v2, ((tn_str *)&s_35), t_36, (0.0f));
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 114,101,109,97,112,0 } };
tn_arr * t_38 = v1->f11;
f__curve_fx_write(v2, ((tn_str *)&s_37), t_38);
static const struct { int32_t len; char d[6]; } s_39 = { 5, { 110,111,105,115,101,0 } };
tn_str * t_40 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_39), t_40);
}
static void f__collision_fx_write(S_fx_write_Out * v0, S_fx_effect_Collision * v1) {
S_fx_write_Out * v2;
S_fx_effect_Distances * v3;
S_fx_write_Out * v4;
float v5;
S_fx_effect_Plane v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 104,101,105,103,104,116,0 } };
float t_4 = v1->f1;
f__number_fx_write(v2, ((tn_str *)&s_3), t_4, (0.0f));
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 98,111,117,110,99,101,0 } };
float t_6 = v1->f2;
tn_str * t_7 = f__real_fx_write(t_6);
f__put_fx_write(v2, ((tn_str *)&s_5), t_7);
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 100,97,109,112,101,110,0 } };
float t_9 = v1->f3;
f__number_fx_write(v2, ((tn_str *)&s_8), t_9, (0.0f));
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 108,105,102,101,76,111,115,115,0 } };
float t_11 = v1->f4;
f__number_fx_write(v2, ((tn_str *)&s_10), t_11, (0.0f));
static const struct { int32_t len; char d[13]; } s_12 = { 12, { 109,105,110,75,105,108,108,83,112,101,101,100,0 } };
float t_13 = v1->f5;
f__number_fx_write(v2, ((tn_str *)&s_12), t_13, (0.0f));
static const struct { int32_t len; char d[13]; } s_14 = { 12, { 109,97,120,75,105,108,108,83,112,101,101,100,0 } };
float t_15 = v1->f6;
f__number_fx_write(v2, ((tn_str *)&s_14), t_15, (0.0f));
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 103,114,111,117,110,100,0 } };
uint8_t t_17 = v1->f7;
f__flag_fx_write(v2, ((tn_str *)&s_16), t_17, 1);
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 115,99,101,110,101,0 } };
uint8_t t_19 = v1->f10;
f__flag_fx_write(v2, ((tn_str *)&s_18), t_19, 0);
float t_20 = v1->f11;
if (((uint8_t)tn_lt_f32((0.0f), t_20))) {
static const struct { int32_t len; char d[19]; } s_21 = { 18, { 115,116,97,116,105,99,83,112,104,101,114,101,82,97,100,105,117,115,0 } };
float t_22 = v1->f11;
tn_str * t_23 = f__real_fx_write(t_22);
f__put_fx_write(v2, ((tn_str *)&s_21), t_23);
static const struct { int32_t len; char d[19]; } s_24 = { 18, { 115,116,97,116,105,99,83,112,104,101,114,101,67,101,110,116,101,114,0 } };
S_fx_effect_Triple t_25 = v1->f12;
tn_str * t_26 = f__three_fx_write(t_25);
f__put_fx_write(v2, ((tn_str *)&s_24), t_26);
}
S_fx_effect_Distances * t_27 = v1->f13;
v3 = t_27;
tn_str * t_28 = v1->f14;
static const struct { int32_t len; char d[1]; } s_29 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_28, ((tn_str *)&s_29)))) {
static const struct { int32_t len; char d[10]; } s_30 = { 9, { 115,116,97,116,105,99,83,100,102,0 } };
tn_str * t_31 = v1->f14;
f__word_fx_write(v2, ((tn_str *)&s_30), t_31);
} else {
int32_t t_32 = v3->f2;
if ((t_32 > 0)) {
S_fx_write_Out * t_33 = f__new_fx_write();
v4 = t_33;
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 111,114,105,103,105,110,0 } };
S_fx_effect_Triple t_35 = v3->f0;
tn_str * t_36 = f__three_fx_write(t_35);
f__put_fx_write(v4, ((tn_str *)&s_34), t_36);
static const struct { int32_t len; char d[8]; } s_37 = { 7, { 115,112,97,99,105,110,103,0 } };
float t_38 = v3->f1;
tn_str * t_39 = f__real_fx_write(t_38);
f__put_fx_write(v4, ((tn_str *)&s_37), t_39);
static const struct { int32_t len; char d[10]; } s_40 = { 9, { 100,105,109,101,110,115,105,111,110,0 } };
int32_t t_41 = v3->f2;
tn_str * t_42 = tn_str_int(t_41);
f__put_fx_write(v4, ((tn_str *)&s_40), t_42);
static const struct { int32_t len; char d[8]; } s_43 = { 7, { 115,97,109,112,108,101,115,0 } };
tn_arr * t_44 = v3->f3;
tn_arr *x_45 = t_44;
int64_t n_45 = x_45->len;
float *p_45 = x_45->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_45 = tn_arr_new(n_45, 8, 15653142708);
#else
tn_arr *t_45 = tn_arr_new(n_45, 4, 15653142708);
#endif
tn_str * *o_45 = t_45->p;
struct c_mesh_reduce_888 c_mesh_reduce_888 = { p_45, o_45 };
if (tn_par(w_mesh_reduce_794, &c_mesh_reduce_888, sizeof c_mesh_reduce_888, n_45, 1078, 0)) {
} else {
for (int64_t i_45 = 0; i_45 < n_45; i_45++) {
v5 = p_45[i_45];
tn_str * t_46 = f__real_fx_write(v5);
o_45[i_45] = t_46;
}
}
tn_str * t_47 = f__list_fx_write(t_45);
f__put_fx_write(v4, ((tn_str *)&s_43), t_47);
static const struct { int32_t len; char d[10]; } s_48 = { 9, { 115,116,97,116,105,99,83,100,102,0 } };
tn_str * t_49 = f__text_fx_write(v4);
f__put_fx_write(v2, ((tn_str *)&s_48), t_49);
}
}
static const struct { int32_t len; char d[7]; } s_50 = { 6, { 114,97,100,105,117,115,0 } };
float t_51 = v1->f9;
f__number_fx_write(v2, ((tn_str *)&s_50), t_51, (0.0f));
tn_arr * t_52 = v1->f8;
int32_t t_53 = t_52->len;
if ((t_53 > 0)) {
static const struct { int32_t len; char d[7]; } s_54 = { 6, { 112,108,97,110,101,115,0 } };
tn_arr * t_55 = v1->f8;
tn_arr *x_56 = t_55;
int64_t n_56 = x_56->len;
S_fx_effect_Plane *p_56 = x_56->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_56 = tn_arr_new(n_56, 8, 15653142712);
#else
tn_arr *t_56 = tn_arr_new(n_56, 4, 15653142712);
#endif
tn_str * *o_56 = t_56->p;
struct c_mesh_reduce_889 c_mesh_reduce_889 = { p_56, o_56 };
if (tn_par(w_mesh_reduce_795, &c_mesh_reduce_889, sizeof c_mesh_reduce_889, n_56, 7576, 0)) {
} else {
for (int64_t i_56 = 0; i_56 < n_56; i_56++) {
v6 = p_56[i_56];
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 123,34,112,111,105,110,116,34,58,0 } };
S_fx_effect_Triple t_58 = v6.f0;
tn_str * t_59 = f__three_fx_write(t_58);
static const struct { int32_t len; char d[11]; } s_60 = { 10, { 44,34,110,111,114,109,97,108,34,58,0 } };
S_fx_effect_Triple t_61 = v6.f1;
tn_str * t_62 = f__three_fx_write(t_61);
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 125,0 } };
tn_str * t_64 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_57), t_59, ((tn_str *)&s_60), t_62, ((tn_str *)&s_63) }, 5);
o_56[i_56] = t_64;
}
}
tn_str * t_65 = f__list_fx_write(t_56);
f__put_fx_write(v2, ((tn_str *)&s_54), t_65);
}
static const struct { int32_t len; char d[10]; } s_66 = { 9, { 99,111,108,108,105,115,105,111,110,0 } };
tn_str * t_67 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_66), t_67);
}
static tn_str * f__sub_emitter(S_fx_effect_SubEmitter * v0) {
S_fx_write_Out * v1;
tn_arr * v2;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[3]; } s_2 = { 2, { 111,110,0 } };
static const struct { int32_t len; char d[37]; } s_3 = { 36, { 98,105,114,116,104,32,100,101,97,116,104,32,99,111,108,108,105,115,105,111,110,32,116,114,105,103,103,101,114,32,109,97,110,117,97,108,0 } };
int32_t t_4 = v0->f0;
tn_str * t_5 = f_word_fx_effect(((tn_str *)&s_3), t_4);
f__word_fx_write(v1, ((tn_str *)&s_2), t_5);
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 101,102,102,101,99,116,0 } };
tn_str * t_7 = v0->f1;
f__word_fx_write(v1, ((tn_str *)&s_6), t_7);
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 99,104,97,110,99,101,0 } };
float t_9 = v0->f2;
f__number_fx_write(v1, ((tn_str *)&s_8), t_9, (1.0f));
uint8_t t_10 = v0->f4;
uint8_t t_11 = t_10;
if (!t_11) {
uint8_t t_12 = v0->f5;
t_11 = t_12;
}
uint8_t t_13 = t_11;
if (!t_13) {
uint8_t t_14 = v0->f6;
t_13 = t_14;
}
uint8_t t_15 = t_13;
if (!t_15) {
uint8_t t_16 = v0->f7;
t_15 = t_16;
}
if (t_15) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_17 = tn_arr_new(0, 8, 15653142722);
#else
tn_arr * t_17 = tn_arr_new(0, 4, 15653142722);
#endif
v2 = t_17;
uint8_t t_18 = v0->f3;
if (t_18) {
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 99,111,108,111,114,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_19);
}
uint8_t t_20 = v0->f4;
if (t_20) {
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 115,105,122,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_21);
}
uint8_t t_22 = v0->f5;
if (t_22) {
static const struct { int32_t len; char d[9]; } s_23 = { 8, { 114,111,116,97,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_23);
}
uint8_t t_24 = v0->f6;
if (t_24) {
static const struct { int32_t len; char d[9]; } s_25 = { 8, { 108,105,102,101,116,105,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_25);
}
uint8_t t_26 = v0->f7;
if (t_26) {
static const struct { int32_t len; char d[9]; } s_27 = { 8, { 100,117,114,97,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_27);
}
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 105,110,104,101,114,105,116,0 } };
f__names_fx_write(v1, ((tn_str *)&s_28), v2);
} else {
static const struct { int32_t len; char d[13]; } s_29 = { 12, { 105,110,104,101,114,105,116,67,111,108,111,114,0 } };
uint8_t t_30 = v0->f3;
f__flag_fx_write(v1, ((tn_str *)&s_29), t_30, 0);
}
tn_str * t_31 = f__text_fx_write(v1);
return t_31;
}
static void f__trail_fx_write(S_fx_write_Out * v0, S_fx_effect_Trail * v1) {
S_fx_write_Out * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
uint8_t t_3 = v1->f12;
if (t_3) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 109,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 114,105,98,98,111,110,0 } };
f__word_fx_write(v2, ((tn_str *)&s_4), ((tn_str *)&s_5));
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 114,105,98,98,111,110,115,0 } };
int32_t t_7 = v1->f13;
f__whole_fx_write(v2, ((tn_str *)&s_6), t_7, 1);
}
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,105,109,101,0 } };
float t_9 = v1->f1;
f__number_fx_write(v2, ((tn_str *)&s_8), t_9, (0.3f));
float t_10 = v1->f2;
if (((uint8_t)tn_lt_f32((0.0f), t_10))) {
static const struct { int32_t len; char d[13]; } s_11 = { 12, { 108,105,102,101,70,114,97,99,116,105,111,110,0 } };
float t_12 = v1->f2;
tn_str * t_13 = f__real_fx_write(t_12);
f__put_fx_write(v2, ((tn_str *)&s_11), t_13);
}
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 119,105,100,116,104,0 } };
tn_arr * t_15 = v1->f3;
tn_str * t_16 = f__keys_fx_write(t_15);
f__put_fx_write(v2, ((tn_str *)&s_14), t_16);
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 99,111,108,111,114,0 } };
tn_arr * t_18 = v1->f4;
tn_str * t_19 = f__colours_fx_write(t_18);
f__put_fx_write(v2, ((tn_str *)&s_17), t_19);
static const struct { int32_t len; char d[10]; } s_20 = { 9, { 108,105,102,101,67,111,108,111,114,0 } };
tn_arr * t_21 = v1->f5;
f__gradient_fx_write(v2, ((tn_str *)&s_20), t_21);
tn_str * t_22 = v1->f6;
static const struct { int32_t len; char d[13]; } s_23 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
if (((uint8_t)!tn_streq(t_22, ((tn_str *)&s_23)))) {
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_str * t_25 = v1->f6;
f__word_fx_write(v2, ((tn_str *)&s_24), t_25);
}
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 98,108,101,110,100,0 } };
static const struct { int32_t len; char d[54]; } s_27 = { 53, { 97,108,112,104,97,32,97,100,100,105,116,105,118,101,32,112,114,101,109,117,108,116,105,112,108,105,101,100,32,109,117,108,116,105,112,108,121,32,115,117,98,116,114,97,99,116,32,111,112,97,113,117,101,0 } };
int32_t t_28 = v1->f7;
tn_str * t_29 = f_word_fx_effect(((tn_str *)&s_27), t_28);
f__word_fx_write(v2, ((tn_str *)&s_26), t_29);
static const struct { int32_t len; char d[11]; } s_30 = { 10, { 98,108,101,110,100,83,112,97,99,101,0 } };
static const struct { int32_t len; char d[15]; } s_31 = { 14, { 108,105,110,101,97,114,32,100,105,115,112,108,97,121,0 } };
int32_t t_32 = v1->f8;
tn_str * t_33 = f_word_fx_effect(((tn_str *)&s_31), t_32);
f__word_fx_write(v2, ((tn_str *)&s_30), t_33);
static const struct { int32_t len; char d[13]; } s_34 = { 12, { 105,110,104,101,114,105,116,67,111,108,111,114,0 } };
uint8_t t_35 = v1->f9;
f__flag_fx_write(v2, ((tn_str *)&s_34), t_35, 1);
static const struct { int32_t len; char d[17]; } s_36 = { 16, { 115,105,122,101,65,102,102,101,99,116,115,87,105,100,116,104,0 } };
uint8_t t_37 = v1->f10;
f__flag_fx_write(v2, ((tn_str *)&s_36), t_37, 1);
static const struct { int32_t len; char d[20]; } s_38 = { 19, { 115,105,122,101,65,102,102,101,99,116,115,76,105,102,101,116,105,109,101,0 } };
uint8_t t_39 = v1->f11;
f__flag_fx_write(v2, ((tn_str *)&s_38), t_39, 0);
static const struct { int32_t len; char d[6]; } s_40 = { 5, { 114,97,116,105,111,0 } };
float t_41 = v1->f14;
f__number_fx_write(v2, ((tn_str *)&s_40), t_41, (1.0f));
static const struct { int32_t len; char d[12]; } s_42 = { 11, { 109,105,110,68,105,115,116,97,110,99,101,0 } };
float t_43 = v1->f15;
f__number_fx_write(v2, ((tn_str *)&s_42), t_43, (0.0f));
static const struct { int32_t len; char d[12]; } s_44 = { 11, { 116,101,120,116,117,114,101,77,111,100,101,0 } };
int32_t t_45 = v1->f16;
static const struct { int32_t len; char d[24]; } s_46 = { 23, { 115,116,114,101,116,99,104,32,116,105,108,101,32,100,105,115,116,114,105,98,117,116,101,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_44), t_45, 0, ((tn_str *)&s_46));
static const struct { int32_t len; char d[17]; } s_47 = { 16, { 100,105,101,87,105,116,104,80,97,114,116,105,99,108,101,115,0 } };
uint8_t t_48 = v1->f17;
f__flag_fx_write(v2, ((tn_str *)&s_47), t_48, 1);
static const struct { int32_t len; char d[11]; } s_49 = { 10, { 109,105,110,81,117,97,108,105,116,121,0 } };
int32_t t_50 = v1->f18;
static const struct { int32_t len; char d[20]; } s_51 = { 19, { 111,102,102,32,108,111,119,32,109,101,100,105,117,109,32,104,105,103,104,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_49), t_50, 2, ((tn_str *)&s_51));
static const struct { int32_t len; char d[6]; } s_52 = { 5, { 116,114,97,105,108,0 } };
tn_str * t_53 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_52), t_53);
}
static void f__light_fx_write(S_fx_write_Out * v0, S_fx_effect_Light * v1) {
S_fx_write_Out * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 99,111,108,111,114,0 } };
S_fx_effect_Paint t_4 = v1->f1;
tn_str * t_5 = f_colour_fx_write(t_4);
tn_str * t_6 = tn_slice(t_5, 0, (int64_t)7, 15653142764);
f__word_fx_write(v2, ((tn_str *)&s_3), t_6);
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 114,97,100,105,117,115,0 } };
float t_8 = v1->f2;
tn_str * t_9 = f__real_fx_write(t_8);
f__put_fx_write(v2, ((tn_str *)&s_7), t_9);
static const struct { int32_t len; char d[10]; } s_10 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
float t_11 = v1->f3;
tn_str * t_12 = f__real_fx_write(t_11);
f__put_fx_write(v2, ((tn_str *)&s_10), t_12);
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 114,97,116,105,111,0 } };
float t_14 = v1->f4;
f__number_fx_write(v2, ((tn_str *)&s_13), t_14, (1.0f));
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 109,97,120,0 } };
int32_t t_16 = v1->f5;
f__whole_fx_write(v2, ((tn_str *)&s_15), t_16, 8);
static const struct { int32_t len; char d[17]; } s_17 = { 16, { 117,115,101,80,97,114,116,105,99,108,101,67,111,108,111,114,0 } };
uint8_t t_18 = v1->f6;
f__flag_fx_write(v2, ((tn_str *)&s_17), t_18, 1);
static const struct { int32_t len; char d[18]; } s_19 = { 17, { 115,105,122,101,65,102,102,101,99,116,115,82,97,100,105,117,115,0 } };
uint8_t t_20 = v1->f7;
f__flag_fx_write(v2, ((tn_str *)&s_19), t_20, 0);
static const struct { int32_t len; char d[22]; } s_21 = { 21, { 97,108,112,104,97,65,102,102,101,99,116,115,73,110,116,101,110,115,105,116,121,0 } };
uint8_t t_22 = v1->f8;
f__flag_fx_write(v2, ((tn_str *)&s_21), t_22, 1);
static const struct { int32_t len; char d[15]; } s_23 = { 14, { 114,97,100,105,117,115,79,118,101,114,76,105,102,101,0 } };
tn_arr * t_24 = v1->f9;
f__curve_fx_write(v2, ((tn_str *)&s_23), t_24);
static const struct { int32_t len; char d[18]; } s_25 = { 17, { 105,110,116,101,110,115,105,116,121,79,118,101,114,76,105,102,101,0 } };
tn_arr * t_26 = v1->f10;
f__curve_fx_write(v2, ((tn_str *)&s_25), t_26);
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 108,105,103,104,116,0 } };
tn_str * t_28 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_27), t_28);
}
static void f__motion_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1) {
S_fx_effect_VelocityOverLife * v2;
S_fx_write_Out * v3;
S_fx_effect_Force * v4;
S_fx_write_Out * v5;
S_fx_effect_Limits * v6;
S_fx_write_Out * v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_effect_VelocityOverLife * t_1 = v1->f87;
v2 = t_1;
uint8_t t_2 = v2->f0;
if (t_2) {
S_fx_write_Out * t_3 = f__new_fx_write();
v3 = t_3;
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 120,0 } };
S_fx_effect_Range * t_5 = v2->f1;
f__amount_fx_write(v3, ((tn_str *)&s_4), t_5);
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 121,0 } };
S_fx_effect_Range * t_7 = v2->f2;
f__amount_fx_write(v3, ((tn_str *)&s_6), t_7);
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 122,0 } };
S_fx_effect_Range * t_9 = v2->f3;
f__amount_fx_write(v3, ((tn_str *)&s_8), t_9);
uint8_t t_10 = v2->f4;
if (t_10) {
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 119,111,114,108,100,0 } };
f__word_fx_write(v3, ((tn_str *)&s_11), ((tn_str *)&s_12));
}
static const struct { int32_t len; char d[9]; } s_13 = { 8, { 111,114,98,105,116,97,108,88,0 } };
S_fx_effect_Range * t_14 = v2->f5;
f__amount_fx_write(v3, ((tn_str *)&s_13), t_14);
static const struct { int32_t len; char d[9]; } s_15 = { 8, { 111,114,98,105,116,97,108,89,0 } };
S_fx_effect_Range * t_16 = v2->f6;
f__amount_fx_write(v3, ((tn_str *)&s_15), t_16);
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 111,114,98,105,116,97,108,90,0 } };
S_fx_effect_Range * t_18 = v2->f7;
f__amount_fx_write(v3, ((tn_str *)&s_17), t_18);
static const struct { int32_t len; char d[14]; } s_19 = { 13, { 111,114,98,105,116,97,108,79,102,102,115,101,116,0 } };
S_fx_effect_Triple t_20 = v2->f8;
f__place_fx_write(v3, ((tn_str *)&s_19), t_20);
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 114,97,100,105,97,108,0 } };
S_fx_effect_Range * t_22 = v2->f9;
f__amount_fx_write(v3, ((tn_str *)&s_21), t_22);
static const struct { int32_t len; char d[14]; } s_23 = { 13, { 115,112,101,101,100,77,111,100,105,102,105,101,114,0 } };
S_fx_effect_Range * t_24 = v2->f10;
f__between_fx_write(v3, ((tn_str *)&s_23), t_24, (1.0f), (1.0f));
static const struct { int32_t len; char d[17]; } s_25 = { 16, { 118,101,108,111,99,105,116,121,79,118,101,114,76,105,102,101,0 } };
tn_str * t_26 = f__text_fx_write(v3);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_25), t_26);
}
S_fx_effect_Force * t_27 = v1->f88;
v4 = t_27;
uint8_t t_28 = v4->f0;
if (t_28) {
S_fx_write_Out * t_29 = f__new_fx_write();
v5 = t_29;
static const struct { int32_t len; char d[2]; } s_30 = { 1, { 120,0 } };
S_fx_effect_Range * t_31 = v4->f1;
f__amount_fx_write(v5, ((tn_str *)&s_30), t_31);
static const struct { int32_t len; char d[2]; } s_32 = { 1, { 121,0 } };
S_fx_effect_Range * t_33 = v4->f2;
f__amount_fx_write(v5, ((tn_str *)&s_32), t_33);
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 122,0 } };
S_fx_effect_Range * t_35 = v4->f3;
f__amount_fx_write(v5, ((tn_str *)&s_34), t_35);
uint8_t t_36 = v4->f4;
if ((!t_36)) {
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_38 = { 5, { 108,111,99,97,108,0 } };
f__word_fx_write(v5, ((tn_str *)&s_37), ((tn_str *)&s_38));
}
static const struct { int32_t len; char d[10]; } s_39 = { 9, { 114,97,110,100,111,109,105,122,101,0 } };
uint8_t t_40 = v4->f5;
f__flag_fx_write(v5, ((tn_str *)&s_39), t_40, 0);
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 102,111,114,99,101,0 } };
tn_str * t_42 = f__text_fx_write(v5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_41), t_42);
}
S_fx_effect_Limits * t_43 = v1->f89;
v6 = t_43;
uint8_t t_44 = v6->f0;
if (t_44) {
S_fx_write_Out * t_45 = f__new_fx_write();
v7 = t_45;
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 120,0 } };
S_fx_effect_Range * t_47 = v6->f1;
tn_str * t_48 = f__range_fx_write(t_47);
f__put_fx_write(v7, ((tn_str *)&s_46), t_48);
static const struct { int32_t len; char d[2]; } s_49 = { 1, { 121,0 } };
S_fx_effect_Range * t_50 = v6->f2;
tn_str * t_51 = f__range_fx_write(t_50);
f__put_fx_write(v7, ((tn_str *)&s_49), t_51);
static const struct { int32_t len; char d[2]; } s_52 = { 1, { 122,0 } };
S_fx_effect_Range * t_53 = v6->f3;
tn_str * t_54 = f__range_fx_write(t_53);
f__put_fx_write(v7, ((tn_str *)&s_52), t_54);
uint8_t t_55 = v6->f4;
if (t_55) {
static const struct { int32_t len; char d[6]; } s_56 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 119,111,114,108,100,0 } };
f__word_fx_write(v7, ((tn_str *)&s_56), ((tn_str *)&s_57));
}
static const struct { int32_t len; char d[15]; } s_58 = { 14, { 115,112,101,101,100,76,105,109,105,116,65,120,101,115,0 } };
tn_str * t_59 = f__text_fx_write(v7);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_58), t_59);
}
static const struct { int32_t len; char d[12]; } s_60 = { 11, { 108,105,109,105,116,68,97,109,112,101,110,0 } };
float t_61 = v1->f90;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_60), t_61, (1.0f));
static const struct { int32_t len; char d[11]; } s_62 = { 10, { 100,114,97,103,66,121,83,105,122,101,0 } };
uint8_t t_63 = v1->f91;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_62), t_63, 0);
static const struct { int32_t len; char d[12]; } s_64 = { 11, { 100,114,97,103,66,121,83,112,101,101,100,0 } };
uint8_t t_65 = v1->f92;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_64), t_65, 0);
S_fx_effect_Inherit * t_66 = v1->f93;
uint8_t t_67 = t_66->f0;
if (t_67) {
static const struct { int32_t len; char d[16]; } s_68 = { 15, { 105,110,104,101,114,105,116,86,101,108,111,99,105,116,121,0 } };
static const struct { int32_t len; char d[10]; } s_69 = { 9, { 123,34,109,111,100,101,34,58,34,0 } };
static const struct { int32_t len; char d[16]; } s_70 = { 15, { 105,110,105,116,105,97,108,32,99,117,114,114,101,110,116,0 } };
S_fx_effect_Inherit * t_71 = v1->f93;
uint8_t t_72 = t_71->f1;
tn_str * t_73 = f_word_fx_effect(((tn_str *)&s_70), ((int32_t)(t_72)));
static const struct { int32_t len; char d[12]; } s_74 = { 11, { 34,44,34,97,109,111,117,110,116,34,58,0 } };
S_fx_effect_Inherit * t_75 = v1->f93;
S_fx_effect_Range * t_76 = t_75->f2;
tn_str * t_77 = f__range_fx_write(t_76);
static const struct { int32_t len; char d[2]; } s_78 = { 1, { 125,0 } };
tn_str * t_79 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_69), t_73, ((tn_str *)&s_74), t_77, ((tn_str *)&s_78) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_68), t_79);
}
static const struct { int32_t len; char d[12]; } s_80 = { 11, { 108,105,102,101,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[7]; } s_81 = { 6, { 102,97,99,116,111,114,0 } };
S_fx_effect_BySpeed * t_82 = v1->f94;
tn_ks = ks; tn_ksd = 0;
f__by_speed_fx_write(v0, ((tn_str *)&s_80), ((tn_str *)&s_81), t_82);
static const struct { int32_t len; char d[15]; } s_83 = { 14, { 101,120,116,101,114,110,97,108,70,111,114,99,101,115,0 } };
float t_84 = v1->f95;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_83), t_84, (0.0f));
}
static void f__trigger_fx_write(S_fx_write_Out * v0, S_fx_effect_Trigger * v1) {
S_fx_write_Out * v2;
S_fx_effect_Sphere * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f0;
if ((!t_1)) {
return;
}
S_fx_write_Out * t_2 = f__new_fx_write();
v2 = t_2;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 118,111,108,117,109,101,115,0 } };
tn_arr * t_4 = v1->f1;
tn_arr *x_5 = t_4;
int64_t n_5 = x_5->len;
S_fx_effect_Sphere * *p_5 = x_5->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_5 = tn_arr_new(n_5, 8, 15653142823);
#else
tn_arr *t_5 = tn_arr_new(n_5, 4, 15653142823);
#endif
tn_str * *o_5 = t_5->p;
struct c_mesh_reduce_890 c_mesh_reduce_890 = { p_5, o_5 };
if (tn_par(w_mesh_reduce_796, &c_mesh_reduce_890, sizeof c_mesh_reduce_890, n_5, 5026, 0)) {
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v3 = p_5[i_5];
static const struct { int32_t len; char d[11]; } s_6 = { 10, { 123,34,99,101,110,116,101,114,34,58,0 } };
S_fx_effect_Triple t_7 = v3->f0;
tn_str * t_8 = f__three_fx_write(t_7);
static const struct { int32_t len; char d[11]; } s_9 = { 10, { 44,34,114,97,100,105,117,115,34,58,0 } };
float t_10 = v3->f1;
tn_str * t_11 = f__real_fx_write(t_10);
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 125,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), t_8, ((tn_str *)&s_9), t_11, ((tn_str *)&s_12) }, 5);
o_5[i_5] = t_13;
}
}
tn_str * t_14 = f__list_fx_write(t_5);
f__put_fx_write(v2, ((tn_str *)&s_3), t_14);
static const struct { int32_t len; char d[7]; } s_15 = { 6, { 105,110,115,105,100,101,0 } };
int32_t t_16 = v1->f2;
static const struct { int32_t len; char d[21]; } s_17 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_15), t_16, 0, ((tn_str *)&s_17));
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 111,117,116,115,105,100,101,0 } };
int32_t t_19 = v1->f3;
static const struct { int32_t len; char d[21]; } s_20 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_18), t_19, 0, ((tn_str *)&s_20));
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 101,110,116,101,114,0 } };
int32_t t_22 = v1->f4;
static const struct { int32_t len; char d[21]; } s_23 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_21), t_22, 0, ((tn_str *)&s_23));
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 101,120,105,116,0 } };
int32_t t_25 = v1->f5;
static const struct { int32_t len; char d[21]; } s_26 = { 20, { 105,103,110,111,114,101,32,107,105,108,108,32,99,97,108,108,98,97,99,107,0 } };
f__choice_fx_write(v2, ((tn_str *)&s_24), t_25, 0, ((tn_str *)&s_26));
static const struct { int32_t len; char d[7]; } s_27 = { 6, { 114,97,100,105,117,115,0 } };
float t_28 = v1->f6;
f__number_fx_write(v2, ((tn_str *)&s_27), t_28, (0.0f));
static const struct { int32_t len; char d[8]; } s_29 = { 7, { 116,114,105,103,103,101,114,0 } };
tn_str * t_30 = f__text_fx_write(v2);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_29), t_30);
}
static void f__modules_fx_write(S_fx_write_Out * v0, S_fx_effect_Emitter * v1) {
S_fx_effect_SubEmitter * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 97,115,112,101,99,116,0 } };
S_fx_effect_Range * t_2 = v1->f31;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_1), t_2, (1.0f), (1.0f));
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 111,102,102,115,101,116,0 } };
S_fx_effect_Triple t_4 = v1->f32;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_3), t_4);
tn_arr * t_5 = v1->f33;
tn_ks = ks; tn_ksd = 0;
f__bursts_fx_write(v0, t_5);
tn_ks = ks; tn_ksd = 0;
f__start_colour_fx_write(v0, v1);
uint8_t t_6 = v1->f38;
if (t_6) {
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 115,112,97,99,101,0 } };
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 108,111,99,97,108,0 } };
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_7), ((tn_str *)&s_8));
}
static const struct { int32_t len; char d[13]; } s_9 = { 12, { 109,97,120,80,97,114,116,105,99,108,101,115,0 } };
int32_t t_10 = v1->f39;
tn_ks = ks; tn_ksd = 0;
f__whole_fx_write(v0, ((tn_str *)&s_9), t_10, 0);
static const struct { int32_t len; char d[9]; } s_11 = { 8, { 118,101,108,111,99,105,116,121,0 } };
S_fx_effect_Triple t_12 = v1->f40;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_11), t_12);
static const struct { int32_t len; char d[11]; } s_13 = { 10, { 115,112,101,101,100,76,105,109,105,116,0 } };
S_fx_effect_Range * t_14 = v1->f41;
tn_ks = ks; tn_ksd = 0;
f__amount_fx_write(v0, ((tn_str *)&s_13), t_14);
tn_arr * t_15 = v1->f44;
int32_t t_16 = t_15->len;
if ((t_16 > 0)) {
static const struct { int32_t len; char d[13]; } s_17 = { 12, { 99,111,108,111,114,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_18 = { 9, { 123,34,115,112,101,101,100,34,58,0 } };
S_fx_effect_Range * t_19 = v1->f42;
tn_str * t_20 = f__range_fx_write(t_19);
static const struct { int32_t len; char d[10]; } s_21 = { 9, { 44,34,99,111,108,111,114,34,58,0 } };
tn_arr * t_22 = v1->f44;
tn_str * t_23 = f__colours_fx_write(t_22);
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 125,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), t_20, ((tn_str *)&s_21), t_23, ((tn_str *)&s_24) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_17), t_25);
}
tn_arr * t_26 = v1->f45;
int32_t t_27 = t_26->len;
if ((t_27 > 0)) {
static const struct { int32_t len; char d[12]; } s_28 = { 11, { 115,105,122,101,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_29 = { 9, { 123,34,115,112,101,101,100,34,58,0 } };
S_fx_effect_Range * t_30 = v1->f43;
tn_str * t_31 = f__range_fx_write(t_30);
static const struct { int32_t len; char d[9]; } s_32 = { 8, { 44,34,115,105,122,101,34,58,0 } };
tn_arr * t_33 = v1->f45;
tn_str * t_34 = f__keys_fx_write(t_33);
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 125,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_29), t_31, ((tn_str *)&s_32), t_34, ((tn_str *)&s_35) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_28), t_36);
}
S_fx_effect_Noise * t_37 = v1->f46;
tn_ks = ks; tn_ksd = 0;
f__noise_fx_write(v0, t_37);
static const struct { int32_t len; char d[7]; } s_38 = { 6, { 99,121,99,108,101,115,0 } };
float t_39 = v1->f47;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_38), t_39, (1.0f));
static const struct { int32_t len; char d[11]; } s_40 = { 10, { 115,116,97,114,116,70,114,97,109,101,0 } };
S_fx_effect_Range * t_41 = v1->f48;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_40), t_41, (0.0f), (0.0f));
static const struct { int32_t len; char d[4]; } s_42 = { 3, { 97,114,99,0 } };
float t_43 = v1->f49;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_42), t_43, (360.0f));
static const struct { int32_t len; char d[10]; } s_44 = { 9, { 116,104,105,99,107,110,101,115,115,0 } };
float t_45 = v1->f50;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_44), t_45, (1.0f));
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 114,97,100,105,97,108,0 } };
float t_47 = v1->f51;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_46), t_47, (0.0f));
static const struct { int32_t len; char d[7]; } s_48 = { 6, { 104,105,100,100,101,110,0 } };
uint8_t t_49 = v1->f52;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_48), t_49, 0);
int32_t t_50 = v1->f23;
uint8_t t_51 = (t_50 == 6);
if (!t_51) {
float t_52 = v1->f53.f0;
t_51 = (t_52 != (1.0f));
}
uint8_t t_53 = t_51;
if (!t_53) {
float t_54 = v1->f53.f1;
t_53 = (t_54 != (1.0f));
}
uint8_t t_55 = t_53;
if (!t_55) {
float t_56 = v1->f53.f2;
t_55 = (t_56 != (1.0f));
}
if (t_55) {
static const struct { int32_t len; char d[4]; } s_57 = { 3, { 98,111,120,0 } };
S_fx_effect_Triple t_58 = v1->f53;
tn_str * t_59 = f__three_fx_write(t_58);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_57), t_59);
}
S_fx_effect_Collision * t_60 = v1->f54;
tn_ks = ks; tn_ksd = 0;
f__collision_fx_write(v0, t_60);
tn_arr * t_61 = v1->f55;
int32_t t_62 = t_61->len;
if ((t_62 > 0)) {
static const struct { int32_t len; char d[12]; } s_63 = { 11, { 115,117,98,69,109,105,116,116,101,114,115,0 } };
tn_arr * t_64 = v1->f55;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_65 = tn_arr_new(t_64->len, 8, 15653142852);
#else
tn_arr *t_65 = tn_arr_new(t_64->len, 4, 15653142852);
#endif
t_65->len = 0;
for (int64_t i_65 = 0; i_65 < t_64->len; i_65++) {
v2 = ((S_fx_effect_SubEmitter * *)t_64->p)[i_65];
tn_str * t_66 = f__sub_emitter(v2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 8);
#else
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 4);
#endif
((tn_str * *)t_65->p)[t_65->len++] = t_66;

}
tn_str * t_67 = f__list_fx_write(t_65);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_63), t_67);
}
S_fx_effect_Trail * t_68 = v1->f56;
tn_ks = ks; tn_ksd = 0;
f__trail_fx_write(v0, t_68);
S_fx_effect_Light * t_69 = v1->f57;
tn_ks = ks; tn_ksd = 0;
f__light_fx_write(v0, t_69);
static const struct { int32_t len; char d[8]; } s_70 = { 7, { 112,114,101,119,97,114,109,0 } };
uint8_t t_71 = v1->f58;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_70), t_71, 0);
int32_t t_72 = v1->f23;
uint8_t t_73 = (t_72 == 8);
if (!t_73) {
float t_74 = v1->f59;
t_73 = (t_74 != (0.2f));
}
if (t_73) {
static const struct { int32_t len; char d[12]; } s_75 = { 11, { 100,111,110,117,116,82,97,100,105,117,115,0 } };
float t_76 = v1->f59;
tn_str * t_77 = f__real_fx_write(t_76);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_75), t_77);
}
static const struct { int32_t len; char d[7]; } s_78 = { 6, { 108,101,110,103,116,104,0 } };
float t_79 = v1->f60;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_78), t_79, (0.0f));
static const struct { int32_t len; char d[9]; } s_80 = { 8, { 101,109,105,116,70,114,111,109,0 } };
int32_t t_81 = v1->f61;
static const struct { int32_t len; char d[34]; } s_82 = { 33, { 118,111,108,117,109,101,32,115,104,101,108,108,32,101,100,103,101,32,118,101,114,116,101,120,32,116,114,105,97,110,103,108,101,0 } };
tn_ks = ks; tn_ksd = 0;
f__choice_fx_write(v0, ((tn_str *)&s_80), t_81, 0, ((tn_str *)&s_82));
tn_str * t_83 = v1->f62;
static const struct { int32_t len; char d[1]; } s_84 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_83, ((tn_str *)&s_84)))) {
static const struct { int32_t len; char d[5]; } s_85 = { 4, { 109,101,115,104,0 } };
tn_str * t_86 = v1->f62;
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_85), t_86);
}
static const struct { int32_t len; char d[14]; } s_87 = { 13, { 115,104,97,112,101,82,111,116,97,116,105,111,110,0 } };
S_fx_effect_Triple t_88 = v1->f63;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_87), t_88);
static const struct { int32_t len; char d[16]; } s_89 = { 15, { 114,97,110,100,111,109,68,105,114,101,99,116,105,111,110,0 } };
float t_90 = v1->f64;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_89), t_90, (0.0f));
static const struct { int32_t len; char d[19]; } s_91 = { 18, { 115,112,104,101,114,105,99,97,108,68,105,114,101,99,116,105,111,110,0 } };
float t_92 = v1->f65;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_91), t_92, (0.0f));
static const struct { int32_t len; char d[15]; } s_93 = { 14, { 114,97,110,100,111,109,80,111,115,105,116,105,111,110,0 } };
float t_94 = v1->f66;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_93), t_94, (0.0f));
static const struct { int32_t len; char d[17]; } s_95 = { 16, { 97,108,105,103,110,84,111,68,105,114,101,99,116,105,111,110,0 } };
uint8_t t_96 = v1->f67;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_95), t_96, 0);
static const struct { int32_t len; char d[13]; } s_97 = { 12, { 102,108,105,112,82,111,116,97,116,105,111,110,0 } };
float t_98 = v1->f68;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_97), t_98, (0.0f));
int32_t t_99 = v1->f69;
if ((t_99 != 0)) {
static const struct { int32_t len; char d[8]; } s_100 = { 7, { 97,114,99,77,111,100,101,0 } };
static const struct { int32_t len; char d[28]; } s_101 = { 27, { 114,97,110,100,111,109,32,108,111,111,112,32,112,105,110,103,112,111,110,103,32,115,112,114,101,97,100,0 } };
int32_t t_102 = v1->f69;
tn_str * t_103 = f_word_fx_effect(((tn_str *)&s_101), t_102);
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_100), t_103);
static const struct { int32_t len; char d[9]; } s_104 = { 8, { 97,114,99,83,112,101,101,100,0 } };
float t_105 = v1->f70;
tn_str * t_106 = f__real_fx_write(t_105);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_104), t_106);
static const struct { int32_t len; char d[10]; } s_107 = { 9, { 97,114,99,83,112,114,101,97,100,0 } };
float t_108 = v1->f71;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_107), t_108, (0.0f));
}
uint8_t t_109 = v1->f72;
if (t_109) {
static const struct { int32_t len; char d[6]; } s_110 = { 5, { 115,105,122,101,89,0 } };
S_fx_effect_Range * t_111 = v1->f73;
tn_str * t_112 = f__range_fx_write(t_111);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_110), t_112);
static const struct { int32_t len; char d[6]; } s_113 = { 5, { 115,105,122,101,90,0 } };
S_fx_effect_Range * t_114 = v1->f74;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_113), t_114, (1.0f), (1.0f));
}
uint8_t t_115 = v1->f75;
if (t_115) {
static const struct { int32_t len; char d[11]; } s_116 = { 10, { 114,111,116,97,116,105,111,110,51,68,0 } };
static const struct { int32_t len; char d[6]; } s_117 = { 5, { 123,34,120,34,58,0 } };
S_fx_effect_Range * t_118 = v1->f76;
tn_str * t_119 = f__range_fx_write(t_118);
static const struct { int32_t len; char d[6]; } s_120 = { 5, { 44,34,121,34,58,0 } };
S_fx_effect_Range * t_121 = v1->f77;
tn_str * t_122 = f__range_fx_write(t_121);
static const struct { int32_t len; char d[2]; } s_123 = { 1, { 125,0 } };
tn_str * t_124 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_117), t_119, ((tn_str *)&s_120), t_122, ((tn_str *)&s_123) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_116), t_124);
}
static const struct { int32_t len; char d[13]; } s_125 = { 12, { 103,114,97,118,105,116,121,83,99,97,108,101,0 } };
S_fx_effect_Range * t_126 = v1->f78;
tn_ks = ks; tn_ksd = 0;
f__between_fx_write(v0, ((tn_str *)&s_125), t_126, (1.0f), (1.0f));
static const struct { int32_t len; char d[9]; } s_127 = { 8, { 99,111,108,111,114,77,105,110,0 } };
tn_arr * t_128 = v1->f79;
tn_ks = ks; tn_ksd = 0;
f__gradient_fx_write(v0, ((tn_str *)&s_127), t_128);
static const struct { int32_t len; char d[16]; } s_129 = { 15, { 115,105,122,101,79,118,101,114,76,105,102,101,77,105,110,0 } };
tn_arr * t_130 = v1->f80;
tn_ks = ks; tn_ksd = 0;
f__curve_fx_write(v0, ((tn_str *)&s_129), t_130);
static const struct { int32_t len; char d[14]; } s_131 = { 13, { 115,105,122,101,79,118,101,114,76,105,102,101,89,0 } };
tn_arr * t_132 = v1->f81;
tn_ks = ks; tn_ksd = 0;
f__curve_fx_write(v0, ((tn_str *)&s_131), t_132);
static const struct { int32_t len; char d[14]; } s_133 = { 13, { 115,105,122,101,79,118,101,114,76,105,102,101,90,0 } };
tn_arr * t_134 = v1->f82;
tn_ks = ks; tn_ksd = 0;
f__curve_fx_write(v0, ((tn_str *)&s_133), t_134);
uint8_t t_135 = v1->f83;
if (t_135) {
static const struct { int32_t len; char d[7]; } s_136 = { 6, { 115,112,105,110,51,68,0 } };
static const struct { int32_t len; char d[6]; } s_137 = { 5, { 123,34,120,34,58,0 } };
S_fx_effect_Range * t_138 = v1->f84;
tn_str * t_139 = f__range_fx_write(t_138);
static const struct { int32_t len; char d[6]; } s_140 = { 5, { 44,34,121,34,58,0 } };
S_fx_effect_Range * t_141 = v1->f85;
tn_str * t_142 = f__range_fx_write(t_141);
static const struct { int32_t len; char d[2]; } s_143 = { 1, { 125,0 } };
tn_str * t_144 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_137), t_139, ((tn_str *)&s_140), t_142, ((tn_str *)&s_143) }, 5);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_136), t_144);
}
static const struct { int32_t len; char d[12]; } s_145 = { 11, { 115,112,105,110,66,121,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[5]; } s_146 = { 4, { 115,112,105,110,0 } };
S_fx_effect_BySpeed * t_147 = v1->f86;
tn_ks = ks; tn_ksd = 0;
f__by_speed_fx_write(v0, ((tn_str *)&s_145), ((tn_str *)&s_146), t_147);
tn_ks = ks; tn_ksd = 0;
f__motion_fx_write(v0, v1);
int32_t t_148 = v1->f96;
if ((t_148 == (-2))) {
static const struct { int32_t len; char d[4]; } s_149 = { 3, { 114,111,119,0 } };
static const struct { int32_t len; char d[7]; } s_150 = { 6, { 114,97,110,100,111,109,0 } };
tn_ks = ks; tn_ksd = 0;
f__word_fx_write(v0, ((tn_str *)&s_149), ((tn_str *)&s_150));
} else {
int32_t t_151 = v1->f96;
if ((t_151 >= 0)) {
static const struct { int32_t len; char d[4]; } s_152 = { 3, { 114,111,119,0 } };
int32_t t_153 = v1->f96;
tn_str * t_154 = tn_str_int(t_153);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_152), t_154);
}
}
static const struct { int32_t len; char d[14]; } s_155 = { 13, { 102,114,97,109,101,79,118,101,114,84,105,109,101,0 } };
S_fx_effect_Range * t_156 = v1->f97;
tn_ks = ks; tn_ksd = 0;
f__amount_fx_write(v0, ((tn_str *)&s_155), t_156);
S_fx_effect_Range * t_157 = v1->f98;
float t_158 = t_157->f1;
if (((uint8_t)tn_lt_f32((0.0f), t_158))) {
static const struct { int32_t len; char d[14]; } s_159 = { 13, { 102,114,97,109,101,115,66,121,83,112,101,101,100,0 } };
S_fx_effect_Range * t_160 = v1->f98;
tn_str * t_161 = f__range_fx_write(t_160);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_159), t_161);
}
float t_162 = v1->f99;
uint8_t t_163 = (t_162 != (0.0f));
if (!t_163) {
float t_164 = v1->f100;
t_163 = (t_164 != (0.0f));
}
if (t_163) {
static const struct { int32_t len; char d[5]; } s_165 = { 4, { 102,108,105,112,0 } };
float t_166 = v1->f99;
tn_str * t_167 = f__real_fx_write(t_166);
float t_168 = v1->f100;
tn_str * t_169 = f__real_fx_write(t_168);
tn_str * t_170 = f__pair_fx_write(t_167, t_169);
tn_ks = ks; tn_ksd = 0;
f__put_fx_write(v0, ((tn_str *)&s_165), t_170);
}
static const struct { int32_t len; char d[8]; } s_171 = { 7, { 115,112,114,105,116,101,115,0 } };
tn_arr * t_172 = v1->f101;
tn_ks = ks; tn_ksd = 0;
f__names_fx_write(v0, ((tn_str *)&s_171), t_172);
static const struct { int32_t len; char d[6]; } s_173 = { 5, { 112,105,118,111,116,0 } };
S_fx_effect_Triple t_174 = v1->f102;
tn_ks = ks; tn_ksd = 0;
f__place_fx_write(v0, ((tn_str *)&s_173), t_174);
static const struct { int32_t len; char d[14]; } s_175 = { 13, { 99,97,109,101,114,97,83,116,114,101,116,99,104,0 } };
float t_176 = v1->f103;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_175), t_176, (0.0f));
static const struct { int32_t len; char d[5]; } s_177 = { 4, { 115,111,114,116,0 } };
int32_t t_178 = v1->f104;
static const struct { int32_t len; char d[35]; } s_179 = { 34, { 97,117,116,111,32,110,111,110,101,32,100,105,115,116,97,110,99,101,32,111,108,100,101,115,116,32,121,111,117,110,103,101,115,116,0 } };
tn_ks = ks; tn_ksd = 0;
f__choice_fx_write(v0, ((tn_str *)&s_177), t_178, 0, ((tn_str *)&s_179));
static const struct { int32_t len; char d[10]; } s_180 = { 9, { 115,111,114,116,79,114,100,101,114,0 } };
int32_t t_181 = v1->f105;
tn_ks = ks; tn_ksd = 0;
f__whole_fx_write(v0, ((tn_str *)&s_180), t_181, 0);
static const struct { int32_t len; char d[14]; } s_182 = { 13, { 109,105,110,83,99,114,101,101,110,83,105,122,101,0 } };
float t_183 = v1->f106;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_182), t_183, (0.0f));
static const struct { int32_t len; char d[14]; } s_184 = { 13, { 109,97,120,83,99,114,101,101,110,83,105,122,101,0 } };
float t_185 = v1->f107;
tn_ks = ks; tn_ksd = 0;
f__number_fx_write(v0, ((tn_str *)&s_184), t_185, (0.0f));
static const struct { int32_t len; char d[7]; } s_186 = { 6, { 109,101,115,104,101,115,0 } };
tn_arr * t_187 = v1->f108;
tn_ks = ks; tn_ksd = 0;
f__names_fx_write(v0, ((tn_str *)&s_186), t_187);
static const struct { int32_t len; char d[11]; } s_188 = { 10, { 114,105,110,103,66,117,102,102,101,114,0 } };
uint8_t t_189 = v1->f109;
tn_ks = ks; tn_ksd = 0;
f__flag_fx_write(v0, ((tn_str *)&s_188), t_189, 0);
S_fx_effect_Trigger * t_190 = v1->f110;
tn_ks = ks; tn_ksd = 0;
f__trigger_fx_write(v0, t_190);
}
static tn_str * f__emitter_fx_write(S_fx_effect_Emitter * v0) {
S_fx_write_Out * v1;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
tn_str * t_2 = v0->f3;
static const struct { int32_t len; char d[13]; } s_3 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
if (((uint8_t)!tn_streq(t_2, ((tn_str *)&s_3)))) {
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_str * t_5 = v0->f3;
f__word_fx_write(v1, ((tn_str *)&s_4), t_5);
}
int32_t t_6 = v0->f4;
uint8_t t_7 = (t_6 != 1);
if (!t_7) {
int32_t t_8 = v0->f5;
t_7 = (t_8 != 1);
}
if (t_7) {
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 102,114,97,109,101,115,0 } };
int32_t t_10 = v0->f4;
tn_str * t_11 = tn_str_int(t_10);
int32_t t_12 = v0->f5;
tn_str * t_13 = tn_str_int(t_12);
tn_str * t_14 = f__pair_fx_write(t_11, t_13);
f__put_fx_write(v1, ((tn_str *)&s_9), t_14);
}
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 102,112,115,0 } };
float t_16 = v0->f6;
f__number_fx_write(v1, ((tn_str *)&s_15), t_16, (0.0f));
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 98,108,101,110,100,0 } };
static const struct { int32_t len; char d[54]; } s_18 = { 53, { 97,108,112,104,97,32,97,100,100,105,116,105,118,101,32,112,114,101,109,117,108,116,105,112,108,105,101,100,32,109,117,108,116,105,112,108,121,32,115,117,98,116,114,97,99,116,32,111,112,97,113,117,101,0 } };
int32_t t_19 = v0->f7;
tn_str * t_20 = f_word_fx_effect(((tn_str *)&s_18), t_19);
f__word_fx_write(v1, ((tn_str *)&s_17), t_20);
static const struct { int32_t len; char d[11]; } s_21 = { 10, { 98,108,101,110,100,83,112,97,99,101,0 } };
int32_t t_22 = v0->f8;
static const struct { int32_t len; char d[15]; } s_23 = { 14, { 108,105,110,101,97,114,32,100,105,115,112,108,97,121,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_21), t_22, 0, ((tn_str *)&s_23));
static const struct { int32_t len; char d[6]; } s_24 = { 5, { 97,108,105,103,110,0 } };
int32_t t_25 = v0->f9;
static const struct { int32_t len; char d[43]; } s_26 = { 42, { 99,97,109,101,114,97,32,118,101,108,111,99,105,116,121,32,103,114,111,117,110,100,32,117,112,114,105,103,104,116,32,119,111,114,108,100,32,108,111,99,97,108,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_24), t_25, 0, ((tn_str *)&s_26));
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 98,117,114,115,116,0 } };
int32_t t_28 = v0->f10;
f__whole_fx_write(v1, ((tn_str *)&s_27), t_28, 0);
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 114,97,116,101,0 } };
S_fx_effect_Range * t_30 = v0->f11;
f__amount_fx_write(v1, ((tn_str *)&s_29), t_30);
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 112,101,114,77,101,116,101,114,0 } };
S_fx_effect_Range * t_32 = v0->f12;
f__amount_fx_write(v1, ((tn_str *)&s_31), t_32);
static const struct { int32_t len; char d[6]; } s_33 = { 5, { 100,101,108,97,121,0 } };
S_fx_effect_Range * t_34 = v0->f13;
f__amount_fx_write(v1, ((tn_str *)&s_33), t_34);
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 100,117,114,97,116,105,111,110,0 } };
float t_36 = v0->f14;
f__number_fx_write(v1, ((tn_str *)&s_35), t_36, (0.0f));
static const struct { int32_t len; char d[5]; } s_37 = { 4, { 108,111,111,112,0 } };
uint8_t t_38 = v0->f15;
f__flag_fx_write(v1, ((tn_str *)&s_37), t_38, 0);
static const struct { int32_t len; char d[5]; } s_39 = { 4, { 108,105,102,101,0 } };
S_fx_effect_Range * t_40 = v0->f16;
tn_str * t_41 = f__range_fx_write(t_40);
f__put_fx_write(v1, ((tn_str *)&s_39), t_41);
static const struct { int32_t len; char d[6]; } s_42 = { 5, { 115,112,101,101,100,0 } };
S_fx_effect_Range * t_43 = v0->f17;
tn_str * t_44 = f__range_fx_write(t_43);
f__put_fx_write(v1, ((tn_str *)&s_42), t_44);
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 115,105,122,101,0 } };
S_fx_effect_Range * t_46 = v0->f18;
tn_str * t_47 = f__range_fx_write(t_46);
f__put_fx_write(v1, ((tn_str *)&s_45), t_47);
static const struct { int32_t len; char d[9]; } s_48 = { 8, { 114,111,116,97,116,105,111,110,0 } };
S_fx_effect_Range * t_49 = v0->f19;
f__between_fx_write(v1, ((tn_str *)&s_48), t_49, (0.0f), (0.0f));
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 115,112,105,110,0 } };
S_fx_effect_Range * t_51 = v0->f20;
f__between_fx_write(v1, ((tn_str *)&s_50), t_51, (0.0f), (0.0f));
float t_52 = v0->f21.f0;
uint8_t t_53 = (t_52 != (0.0f));
if (!t_53) {
float t_54 = v0->f21.f1;
t_53 = (t_54 != (1.0f));
}
uint8_t t_55 = t_53;
if (!t_55) {
float t_56 = v0->f21.f2;
t_55 = (t_56 != (0.0f));
}
if (t_55) {
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 100,105,114,101,99,116,105,111,110,0 } };
S_fx_effect_Triple t_58 = v0->f21;
tn_str * t_59 = f__three_fx_write(t_58);
f__put_fx_write(v1, ((tn_str *)&s_57), t_59);
}
static const struct { int32_t len; char d[7]; } s_60 = { 6, { 115,112,114,101,97,100,0 } };
float t_61 = v0->f22;
f__number_fx_write(v1, ((tn_str *)&s_60), t_61, (180.0f));
static const struct { int32_t len; char d[6]; } s_62 = { 5, { 115,104,97,112,101,0 } };
int32_t t_63 = v0->f23;
static const struct { int32_t len; char d[59]; } s_64 = { 58, { 112,111,105,110,116,32,115,112,104,101,114,101,32,100,105,115,99,32,114,105,110,103,32,104,101,109,105,115,112,104,101,114,101,32,99,111,110,101,32,98,111,120,32,108,105,110,101,32,100,111,110,117,116,32,109,101,115,104,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_62), t_63, 0, ((tn_str *)&s_64));
static const struct { int32_t len; char d[7]; } s_65 = { 6, { 114,97,100,105,117,115,0 } };
float t_66 = v0->f24;
f__number_fx_write(v1, ((tn_str *)&s_65), t_66, (0.0f));
static const struct { int32_t len; char d[8]; } s_67 = { 7, { 103,114,97,118,105,116,121,0 } };
S_fx_effect_Triple t_68 = v0->f25;
f__place_fx_write(v1, ((tn_str *)&s_67), t_68);
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 100,114,97,103,0 } };
S_fx_effect_Range * t_70 = v0->f26;
f__amount_fx_write(v1, ((tn_str *)&s_69), t_70);
static const struct { int32_t len; char d[8]; } s_71 = { 7, { 115,116,114,101,116,99,104,0 } };
float t_72 = v0->f27;
f__number_fx_write(v1, ((tn_str *)&s_71), t_72, (0.0f));
static const struct { int32_t len; char d[13]; } s_73 = { 12, { 115,105,122,101,79,118,101,114,76,105,102,101,0 } };
tn_arr * t_74 = v0->f28;
tn_str * t_75 = f__keys_fx_write(t_74);
f__put_fx_write(v1, ((tn_str *)&s_73), t_75);
static const struct { int32_t len; char d[6]; } s_76 = { 5, { 99,111,108,111,114,0 } };
tn_arr * t_77 = v0->f29;
tn_str * t_78 = f__colours_fx_write(t_77);
f__put_fx_write(v1, ((tn_str *)&s_76), t_78);
static const struct { int32_t len; char d[11]; } s_79 = { 10, { 109,105,110,81,117,97,108,105,116,121,0 } };
int32_t t_80 = v0->f30;
static const struct { int32_t len; char d[20]; } s_81 = { 19, { 111,102,102,32,108,111,119,32,109,101,100,105,117,109,32,104,105,103,104,0 } };
f__choice_fx_write(v1, ((tn_str *)&s_79), t_80, 1, ((tn_str *)&s_81));
f__modules_fx_write(v1, v0);
tn_str * t_82 = f__text_fx_write(v1);
return t_82;
}
static tn_str * f__track_fx_write(S_fx_effect_MaterialTrack * v0) {
S_fx_write_Out * v1;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
tn_str * t_2 = v0->f0;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_2, ((tn_str *)&s_3)))) {
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 109,97,116,101,114,105,97,108,0 } };
tn_str * t_5 = v0->f0;
f__word_fx_write(v1, ((tn_str *)&s_4), t_5);
}
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 99,111,108,111,114,0 } };
tn_arr * t_7 = v0->f1;
f__gradient_fx_write(v1, ((tn_str *)&s_6), t_7);
tn_str * t_8 = v0->f5;
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_8, ((tn_str *)&s_9)))) {
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 98,108,101,110,100,0 } };
tn_str * t_11 = v0->f5;
f__word_fx_write(v1, ((tn_str *)&s_10), t_11);
}
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 117,118,83,112,101,101,100,0 } };
float t_13 = v0->f2;
tn_str * t_14 = f__real_fx_write(t_13);
float t_15 = v0->f3;
tn_str * t_16 = f__real_fx_write(t_15);
tn_str * t_17 = f__pair_fx_write(t_14, t_16);
f__put_fx_write(v1, ((tn_str *)&s_12), t_17);
static const struct { int32_t len; char d[9]; } s_18 = { 8, { 116,101,120,116,117,114,101,115,0 } };
tn_arr * t_19 = v0->f4;
f__names_fx_write(v1, ((tn_str *)&s_18), t_19);
tn_str * t_20 = f__text_fx_write(v1);
return t_20;
}
static tn_str * f__model_fx_write(S_fx_effect_Model * v0) {
S_fx_write_Out * v1;
S_fx_effect_MaterialTrack * v2;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 115,111,117,114,99,101,0 } };
tn_str * t_3 = v0->f0;
f__word_fx_write(v1, ((tn_str *)&s_2), t_3);
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 100,117,114,97,116,105,111,110,0 } };
float t_5 = v0->f2;
tn_str * t_6 = f__real_fx_write(t_5);
f__put_fx_write(v1, ((tn_str *)&s_4), t_6);
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 99,97,115,116,83,104,97,100,111,119,0 } };
uint8_t t_8 = v0->f4;
f__flag_fx_write(v1, ((tn_str *)&s_7), t_8, 1);
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 108,111,111,112,0 } };
uint8_t t_10 = v0->f3;
f__flag_fx_write(v1, ((tn_str *)&s_9), t_10, 0);
tn_str * t_11 = v0->f1;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_11, ((tn_str *)&s_12)))) {
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 99,108,105,112,0 } };
tn_str * t_14 = v0->f1;
f__word_fx_write(v1, ((tn_str *)&s_13), t_14);
}
tn_arr * t_15 = v0->f5;
int32_t t_16 = t_15->len;
if ((t_16 > 0)) {
static const struct { int32_t len; char d[10]; } s_17 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
tn_arr * t_18 = v0->f5;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_19 = tn_arr_new(t_18->len, 8, 15653142952);
#else
tn_arr *t_19 = tn_arr_new(t_18->len, 4, 15653142952);
#endif
t_19->len = 0;
for (int64_t i_19 = 0; i_19 < t_18->len; i_19++) {
v2 = ((S_fx_effect_MaterialTrack * *)t_18->p)[i_19];
tn_str * t_20 = f__track_fx_write(v2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 8);
#else
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow(t_19, 4);
#endif
((tn_str * *)t_19->p)[t_19->len++] = t_20;

}
tn_str * t_21 = f__list_fx_write(t_19);
f__put_fx_write(v1, ((tn_str *)&s_17), t_21);
}
tn_str * t_22 = f__text_fx_write(v1);
return t_22;
}
static tn_str * f__field_fx_write(S_fx_effect_ForceField * v0) {
S_fx_write_Out * v1;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 112,111,115,105,116,105,111,110,0 } };
S_fx_effect_Triple t_3 = v0->f0;
f__place_fx_write(v1, ((tn_str *)&s_2), t_3);
uint8_t t_4 = v0->f1;
if (t_4) {
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 115,104,97,112,101,0 } };
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 99,121,108,105,110,100,101,114,0 } };
f__word_fx_write(v1, ((tn_str *)&s_5), ((tn_str *)&s_6));
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 108,101,110,103,116,104,0 } };
float t_8 = v0->f4;
f__number_fx_write(v1, ((tn_str *)&s_7), t_8, (0.0f));
}
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 114,97,100,105,117,115,0 } };
float t_10 = v0->f2;
tn_str * t_11 = f__real_fx_write(t_10);
f__put_fx_write(v1, ((tn_str *)&s_9), t_11);
static const struct { int32_t len; char d[12]; } s_12 = { 11, { 115,116,97,114,116,82,97,100,105,117,115,0 } };
float t_13 = v0->f3;
f__number_fx_write(v1, ((tn_str *)&s_12), t_13, (0.0f));
static const struct { int32_t len; char d[10]; } s_14 = { 9, { 100,105,114,101,99,116,105,111,110,0 } };
S_fx_effect_Triple t_15 = v0->f5;
f__place_fx_write(v1, ((tn_str *)&s_14), t_15);
float t_16 = v0->f6;
if ((t_16 != (0.0f))) {
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 103,114,97,118,105,116,121,0 } };
float t_18 = v0->f6;
tn_str * t_19 = f__real_fx_write(t_18);
f__put_fx_write(v1, ((tn_str *)&s_17), t_19);
static const struct { int32_t len; char d[13]; } s_20 = { 12, { 103,114,97,118,105,116,121,70,111,99,117,115,0 } };
float t_21 = v0->f7;
f__number_fx_write(v1, ((tn_str *)&s_20), t_21, (0.0f));
}
float t_22 = v0->f8;
if ((t_22 != (0.0f))) {
static const struct { int32_t len; char d[9]; } s_23 = { 8, { 114,111,116,97,116,105,111,110,0 } };
float t_24 = v0->f8;
tn_str * t_25 = f__real_fx_write(t_24);
f__put_fx_write(v1, ((tn_str *)&s_23), t_25);
static const struct { int32_t len; char d[19]; } s_26 = { 18, { 114,111,116,97,116,105,111,110,65,116,116,114,97,99,116,105,111,110,0 } };
float t_27 = v0->f9;
f__number_fx_write(v1, ((tn_str *)&s_26), t_27, (0.0f));
}
static const struct { int32_t len; char d[5]; } s_28 = { 4, { 100,114,97,103,0 } };
float t_29 = v0->f10;
f__number_fx_write(v1, ((tn_str *)&s_28), t_29, (0.0f));
tn_str * t_30 = f__text_fx_write(v1);
return t_30;
}
static tn_str * f_write_fx_write(S_fx_effect_Effect * v0) {
S_fx_write_Out * v1;
S_fx_effect_Emitter * v2;
S_fx_effect_ForceField * v3;
S_fx_write_Out * t_1 = f__new_fx_write();
v1 = t_1;
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 101,109,105,116,116,101,114,115,0 } };
tn_arr * t_3 = v0->f0;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_4 = tn_arr_new(t_3->len, 8, 15653142980);
#else
tn_arr *t_4 = tn_arr_new(t_3->len, 4, 15653142980);
#endif
t_4->len = 0;
for (int64_t i_4 = 0; i_4 < t_3->len; i_4++) {
v2 = ((S_fx_effect_Emitter * *)t_3->p)[i_4];
tn_str * t_5 = f__emitter_fx_write(v2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow(t_4, 8);
#else
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow(t_4, 4);
#endif
((tn_str * *)t_4->p)[t_4->len++] = t_5;

}
tn_str * t_6 = f__list_fx_write(t_4);
f__put_fx_write(v1, ((tn_str *)&s_2), t_6);
S_fx_effect_Model * t_7 = v0->f2;
tn_str * t_8 = t_7->f0;
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_8, ((tn_str *)&s_9)))) {
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 109,111,100,101,108,0 } };
S_fx_effect_Model * t_11 = v0->f2;
tn_str * t_12 = f__model_fx_write(t_11);
f__put_fx_write(v1, ((tn_str *)&s_10), t_12);
}
tn_arr * t_13 = v0->f1;
int32_t t_14 = t_13->len;
if ((t_14 > 0)) {
static const struct { int32_t len; char d[12]; } s_15 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
tn_arr * t_16 = v0->f1;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_17 = tn_arr_new(t_16->len, 8, 15653142982);
#else
tn_arr *t_17 = tn_arr_new(t_16->len, 4, 15653142982);
#endif
t_17->len = 0;
for (int64_t i_17 = 0; i_17 < t_16->len; i_17++) {
v3 = ((S_fx_effect_ForceField * *)t_16->p)[i_17];
tn_str * t_18 = f__field_fx_write(v3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((tn_str * *)t_17->p)[t_17->len++] = t_18;

}
tn_str * t_19 = f__list_fx_write(t_17);
f__put_fx_write(v1, ((tn_str *)&s_15), t_19);
}
tn_str * t_20 = f__text_fx_write(v1);
return t_20;
}
static inline int32_t f_take_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
double v7;
int64_t l_1 = v3->len; void *d_1 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_1), 1), 1, 1.0)) {
for (v4 = 0; v4 < 3; v4++) {
int64_t t_2 = (int64_t)v4;
((int32_t *)d_1)[t_2] = 0;
}
} else {
for (v4 = 0; v4 < 3; v4++) {
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)l_1, 0)) tn_panic(1, 15720251483, t_3, l_1);
((int32_t *)d_1)[t_3] = 0;
}

}

int32_t t_4 = v0->len;
int32_t t_5 = (t_4 / 7);
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->p;
int64_t l_9 = v2->len; void *d_9 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_5; v5++) {
v6 = (v5 * 7);
float t_10 = ((float *)d_6)[(int64_t)v5];
int64_t t_11 = ((int64_t)v6 + (int64_t)3);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251486, t_11, l_7);
float t_12 = ((float *)d_7)[t_11];
int64_t t_13 = ((int64_t)v6 + (int64_t)4);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251486, t_13, l_7);
float t_14 = ((float *)d_7)[t_13];
v7 = ((((double)t_10) * ((double)t_12)) + ((double)t_14));
int64_t t_15 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251487, t_15, l_7);
float t_16 = ((float *)d_7)[t_15];
uint8_t t_17 = (v7 >= ((double)t_16));
if (t_17) {
int64_t t_18 = ((int64_t)v6 + (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251487, t_18, l_7);
float t_19 = ((float *)d_7)[t_18];
t_17 = (v7 <= ((double)t_19));
}
uint8_t t_20 = t_17;
if (t_20) {
double t_21 = fabs(v7);
t_20 = (t_21 <= (10000000.0));
}
if (t_20) {
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_8, 0)) tn_panic(1, 15720251488, t_22, l_8);
int32_t t_23 = ((int32_t *)d_8)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 15720251488, 0, 0);
((int32_t *)d_8)[t_22] = t_24;
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251489, t_25, l_7);
float t_26 = ((float *)d_7)[t_25];
int32_t t_27 = tn_f2i32(t_26);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_9, 0)) tn_panic(1, 15720251489, t_28, l_9);
((float *)d_9)[t_28] = ((float)v7);
} else {
int64_t t_29 = ((int64_t)v6 + (int64_t)6);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251490, t_29, l_7);
float t_30 = ((float *)d_7)[t_29];
if ((t_30 != (0.0f))) {
int64_t t_31 = (int64_t)2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_8, 0)) tn_panic(1, 15720251491, t_31, l_8);
int32_t t_32 = ((int32_t *)d_8)[t_31];
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 15720251491, 0, 0);
((int32_t *)d_8)[t_31] = t_33;
return v5;
} else {
int64_t t_34 = (int64_t)1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_8, 0)) tn_panic(1, 15720251494, t_34, l_8);
int32_t t_35 = ((int32_t *)d_8)[t_34];
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, 1, &t_36), 0)) tn_panic(217, 15720251494, 0, 0);
((int32_t *)d_8)[t_34] = t_36;
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251495, t_37, l_7);
float t_38 = ((float *)d_7)[t_37];
int32_t t_39 = tn_f2i32(t_38);
int64_t t_40 = (int64_t)t_39;
int64_t t_41 = ((int64_t)v6 + (int64_t)5);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251495, t_41, l_7);
float t_42 = ((float *)d_7)[t_41];
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_9, 0)) tn_panic(1, 15720251495, t_40, l_9);
((float *)d_9)[t_40] = t_42;
}
}
}
} else {
for (v5 = 0; v5 < t_5; v5++) {
v6 = (v5 * 7);
int64_t t_43 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_6, 0)) tn_panic(1, 15720251486, t_43, l_6);
float t_44 = ((float *)d_6)[t_43];
int64_t t_45 = ((int64_t)v6 + (int64_t)3);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251486, t_45, l_7);
float t_46 = ((float *)d_7)[t_45];
int64_t t_47 = ((int64_t)v6 + (int64_t)4);
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251486, t_47, l_7);
float t_48 = ((float *)d_7)[t_47];
v7 = ((((double)t_44) * ((double)t_46)) + ((double)t_48));
int64_t t_49 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251487, t_49, l_7);
float t_50 = ((float *)d_7)[t_49];
uint8_t t_51 = (v7 >= ((double)t_50));
if (t_51) {
int64_t t_52 = ((int64_t)v6 + (int64_t)2);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251487, t_52, l_7);
float t_53 = ((float *)d_7)[t_52];
t_51 = (v7 <= ((double)t_53));
}
uint8_t t_54 = t_51;
if (t_54) {
double t_55 = fabs(v7);
t_54 = (t_55 <= (10000000.0));
}
if (t_54) {
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_8, 0)) tn_panic(1, 15720251488, t_56, l_8);
int32_t t_57 = ((int32_t *)d_8)[t_56];
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_57, 1, &t_58), 0)) tn_panic(217, 15720251488, 0, 0);
((int32_t *)d_8)[t_56] = t_58;
int64_t t_59 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251489, t_59, l_7);
float t_60 = ((float *)d_7)[t_59];
int32_t t_61 = tn_f2i32(t_60);
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_9, 0)) tn_panic(1, 15720251489, t_62, l_9);
((float *)d_9)[t_62] = ((float)v7);
} else {
int64_t t_63 = ((int64_t)v6 + (int64_t)6);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251490, t_63, l_7);
float t_64 = ((float *)d_7)[t_63];
if ((t_64 != (0.0f))) {
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_8, 0)) tn_panic(1, 15720251491, t_65, l_8);
int32_t t_66 = ((int32_t *)d_8)[t_65];
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_66, 1, &t_67), 0)) tn_panic(217, 15720251491, 0, 0);
((int32_t *)d_8)[t_65] = t_67;
return v5;
} else {
int64_t t_68 = (int64_t)1;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_8, 0)) tn_panic(1, 15720251494, t_68, l_8);
int32_t t_69 = ((int32_t *)d_8)[t_68];
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(t_69, 1, &t_70), 0)) tn_panic(217, 15720251494, 0, 0);
((int32_t *)d_8)[t_68] = t_70;
int64_t t_71 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251495, t_71, l_7);
float t_72 = ((float *)d_7)[t_71];
int32_t t_73 = tn_f2i32(t_72);
int64_t t_74 = (int64_t)t_73;
int64_t t_75 = ((int64_t)v6 + (int64_t)5);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_7, 0)) tn_panic(1, 15720251495, t_75, l_7);
float t_76 = ((float *)d_7)[t_75];
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_9, 0)) tn_panic(1, 15720251495, t_74, l_9);
((float *)d_9)[t_74] = t_76;
}
}
}

}

return (-1);
}
static inline uint8_t f_is_inside_graph_inputs(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f_go_on_graph_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
float v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 6);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
{
for (v3 = 0; v3 < t_2; v3++) {
v4 = (v3 * 6);
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251508, t_5, l_3);
float t_6 = ((float *)d_3)[t_5];
uint8_t t_7 = (t_6 >= (0.0f));
if (t_7) {
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251508, t_8, l_3);
float t_9 = ((float *)d_3)[t_8];
t_7 = ((uint8_t)tn_lt_f32(t_9, ((float)8)));
}
if ((!t_7)) {
return 0;
}
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251509, t_10, l_3);
float t_11 = ((float *)d_3)[t_10];
int32_t t_12 = tn_f2i32(t_11);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 15720251509, t_13, l_4);
float t_14 = ((float *)d_4)[t_13];
v5 = t_14;
int64_t t_15 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_15, l_3);
float t_16 = ((float *)d_3)[t_15];
int64_t t_17 = ((int64_t)v4 + (int64_t)2);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_17, l_3);
float t_18 = ((float *)d_3)[t_17];
uint8_t t_19 = f_is_inside_graph_inputs(v5, t_16, t_18);
uint8_t t_20 = (!t_19);
if (!t_20) {
int64_t t_21 = ((int64_t)v4 + (int64_t)3);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_21, l_3);
float t_22 = ((float *)d_3)[t_21];
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_23, l_3);
float t_24 = ((float *)d_3)[t_23];
t_20 = (t_22 != t_24);
}
uint8_t t_25 = t_20;
if (!t_25) {
int64_t t_26 = ((int64_t)v4 + (int64_t)4);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_26, l_3);
float t_27 = ((float *)d_3)[t_26];
int64_t t_28 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_28, l_3);
float t_29 = ((float *)d_3)[t_28];
t_25 = ((uint8_t)tn_lt_f32(t_29, t_27));
}
uint8_t t_30 = t_25;
if (!t_30) {
int64_t t_31 = ((int64_t)v4 + (int64_t)5);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_31, l_3);
float t_32 = ((float *)d_3)[t_31];
int64_t t_33 = ((int64_t)v4 + (int64_t)2);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_33, l_3);
float t_34 = ((float *)d_3)[t_33];
t_30 = ((uint8_t)tn_lt_f32(t_32, t_34));
}
uint8_t t_35 = t_30;
if (!t_35) {
int64_t t_36 = ((int64_t)v4 + (int64_t)4);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_36, l_3);
float t_37 = ((float *)d_3)[t_36];
int64_t t_38 = ((int64_t)v4 + (int64_t)5);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_3, 0)) tn_panic(1, 15720251510, t_38, l_3);
float t_39 = ((float *)d_3)[t_38];
uint8_t t_40 = f_is_inside_graph_inputs(v5, t_37, t_39);
t_35 = (!t_40);
}
if (t_35) {
return 0;
}
}

}

v6 = 0;
int32_t t_41 = v1->len;
int32_t t_42 = (t_41 / 5);
int64_t l_43 = v1->len; void *d_43 = (void *)v1->p;
{
for (v7 = 0; v7 < t_42; v7++) {
v8 = (v7 * 5);
int64_t t_44 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_43, 0)) tn_panic(1, 15720251515, t_44, l_43);
float t_45 = ((float *)d_43)[t_44];
uint8_t t_46 = (t_45 >= (0.0f));
if (t_46) {
int64_t t_47 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_43, 0)) tn_panic(1, 15720251515, t_47, l_43);
float t_48 = ((float *)d_43)[t_47];
t_46 = ((uint8_t)tn_lt_f32(t_48, ((float)8)));
}
uint8_t t_49 = (!t_46);
if (!t_49) {
int64_t t_50 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_43, 0)) tn_panic(1, 15720251515, t_50, l_43);
float t_51 = ((float *)d_43)[t_50];
int32_t t_52 = tn_f2i32(t_51);
t_49 = (((v6 >> (t_52 & 31)) & 1) != 0);
}
uint8_t t_53 = t_49;
if (!t_53) {
int64_t t_54 = ((int64_t)v8 + (int64_t)1);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_43, 0)) tn_panic(1, 15720251515, t_54, l_43);
float t_55 = ((float *)d_43)[t_54];
int64_t t_56 = ((int64_t)v8 + (int64_t)2);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_43, 0)) tn_panic(1, 15720251515, t_56, l_43);
float t_57 = ((float *)d_43)[t_56];
int64_t t_58 = ((int64_t)v8 + (int64_t)3);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_43, 0)) tn_panic(1, 15720251515, t_58, l_43);
float t_59 = ((float *)d_43)[t_58];
uint8_t t_60 = f_is_inside_graph_inputs(t_55, t_57, t_59);
t_53 = (!t_60);
}
if (t_53) {
return 0;
}
int64_t t_61 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_43, 0)) tn_panic(1, 15720251516, t_61, l_43);
float t_62 = ((float *)d_43)[t_61];
int32_t t_63 = tn_f2i32(t_62);
v6 = (v6 | ((int32_t)((uint32_t)1 << (t_63 & 31))));
}

}

int32_t t_64 = v1->len;
int32_t t_65 = (t_64 / 5);
int64_t l_66 = v1->len; void *d_66 = (void *)v1->p;
int64_t l_67 = v2->len; void *d_67 = (void *)v2->p;
int64_t t_68 = INT64_C(0) * 5;
int64_t t_69 = 4;
int64_t t_70 = t_68 + t_69;
int64_t t_71 = INT64_C(0) * 5;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_70, (int64_t)(0) * 5, ((int64_t)(t_65) - 1) * 5 + 1, l_66) && tn_fits(t_71, (int64_t)(0) * 5, ((int64_t)(t_65) - 1) * 5 + 1, l_66), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_65; v9++) {
float t_72 = ((float *)d_66)[(((int64_t)v9 * (int64_t)5) + (int64_t)4)];
if ((t_72 != (0.0f))) {
float t_73 = ((float *)d_66)[((int64_t)v9 * (int64_t)5)];
int32_t t_74 = tn_f2i32(t_73);
int64_t t_75 = (int64_t)t_74;
int64_t t_76 = (((int64_t)v9 * (int64_t)5) + (int64_t)1);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_66, 0)) tn_panic(1, 15720251518, t_76, l_66);
float t_77 = ((float *)d_66)[t_76];
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_67, 0)) tn_panic(1, 15720251518, t_75, l_67);
((float *)d_67)[t_75] = t_77;
}
}
} else {
for (v9 = 0; v9 < t_65; v9++) {
int64_t t_78 = (((int64_t)v9 * (int64_t)5) + (int64_t)4);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_66, 0)) tn_panic(1, 15720251518, t_78, l_66);
float t_79 = ((float *)d_66)[t_78];
if ((t_79 != (0.0f))) {
int64_t t_80 = ((int64_t)v9 * (int64_t)5);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_66, 0)) tn_panic(1, 15720251518, t_80, l_66);
float t_81 = ((float *)d_66)[t_80];
int32_t t_82 = tn_f2i32(t_81);
int64_t t_83 = (int64_t)t_82;
int64_t t_84 = (((int64_t)v9 * (int64_t)5) + (int64_t)1);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_66, 0)) tn_panic(1, 15720251518, t_84, l_66);
float t_85 = ((float *)d_66)[t_84];
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_67, 0)) tn_panic(1, 15720251518, t_83, l_67);
((float *)d_67)[t_83] = t_85;
}
}

}

return 1;
}
static inline uint8_t f_sound_particle_program(float v0) {
float t_1 = fabsf(v0);
return (t_1 <= (10000000.0f));
}
static inline uint8_t f__are_sound(tn_arr * v0, int32_t v1, float v2) {
float v3;
int32_t v4;
float v5;
int32_t v6;
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(64, v1, &t_2), 0)) tn_panic(217, 16827547684, 0, 0);
if ((t_1 > t_2)) {
return 0;
}
v3 = (-1.0f);
int32_t t_3 = v0->len;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 16827547686, 0, 0);
int32_t t_4 = (t_3 / v1);
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
{
for (v4 = 0; v4 < t_4; v4++) {
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_6), 0)) tn_panic(217, 16827547687, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 16827547687, t_7, l_5);
float t_8 = ((float *)d_5)[t_7];
v5 = t_8;
uint8_t t_9 = (v5 >= (0.0f));
if (t_9) {
t_9 = (v5 <= (1.0f));
}
uint8_t t_10 = t_9;
if (t_10) {
t_10 = ((uint8_t)tn_lt_f32(v3, v5));
}
if ((!t_10)) {
return 0;
}
v3 = v5;
int32_t t_11 = v1;
int64_t t_12 = v4;
int64_t t_13 = v1;
int64_t t_14 = t_12 * t_13;
int64_t t_15 = INT64_C(0) + t_14;
int64_t t_16 = v4;
int64_t t_17 = v1;
int64_t t_18 = t_16 * t_17;
int64_t t_19 = INT64_C(0) + t_18;
if (__builtin_expect_with_probability(__builtin_expect(t_14 == (int32_t)t_14 && tn_fits_int(t_15, 1, t_11) && tn_fits(t_15, 1, t_11, l_5) && t_18 == (int32_t)t_18 && tn_fits_int(t_19, 1, t_11) && tn_fits(t_19, 1, t_11, l_5), 1), 1, 1.0)) {
for (v6 = 1; v6 < t_11; v6++) {
float t_20 = ((float *)d_5)[(((int64_t)v4 * (int64_t)v1) + (int64_t)v6)];
uint8_t t_21 = (t_20 >= (0.0f));
if (t_21) {
float t_22 = ((float *)d_5)[(((int64_t)v4 * (int64_t)v1) + (int64_t)v6)];
t_21 = (t_22 <= v2);
}
if ((!t_21)) {
return 0;
}
}
} else {
for (v6 = 1; v6 < t_11; v6++) {
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_23), 0)) tn_panic(217, 16827547690, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, v6, &t_24), 0)) tn_panic(217, 16827547690, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_5, 0)) tn_panic(1, 16827547690, t_25, l_5);
float t_26 = ((float *)d_5)[t_25];
uint8_t t_27 = (t_26 >= (0.0f));
if (t_27) {
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_28), 0)) tn_panic(217, 16827547690, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, v6, &t_29), 0)) tn_panic(217, 16827547690, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_5, 0)) tn_panic(1, 16827547690, t_30, l_5);
float t_31 = ((float *)d_5)[t_30];
t_27 = (t_31 <= v2);
}
if ((!t_27)) {
return 0;
}
}

}

}

}

return 1;
}
static inline uint8_t f_sound_sizes(tn_arr * v0) {
uint8_t t_1 = f__are_sound(v0, 2, (1000.0f));
return t_1;
}
static inline uint8_t f_sound_drags(tn_arr * v0) {
uint8_t t_1 = f__are_sound(v0, 2, (50.0f));
return t_1;
}
static inline uint8_t f_sound_colours(tn_arr * v0) {
uint8_t t_1 = f__are_sound(v0, 5, (1.0f));
return t_1;
}
static inline uint8_t f__is_like(tn_arr * v0, tn_arr * v1) {
int32_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
int32_t t_3 = v1->len;
uint8_t t_4 = (t_2 == t_3);
if (t_4) {
int32_t t_5 = v0->len;
int64_t a_6 = 0, n_6 = tn_range_len(a_6, t_5, 16827547701);
uint8_t t_6 = 1;
struct c_mesh_reduce_945 c_mesh_reduce_945 = { a_6, 0, v0, v1 };
if (tn_par(w_mesh_reduce_851, &c_mesh_reduce_945, sizeof c_mesh_reduce_945, n_6, 7, 1)) {
t_6 = !tn_par_any();
} else {
for (int64_t i_6 = 0; i_6 < n_6; i_6++) {
v2 = a_6 + i_6;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16827547701, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16827547701, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
if (!(t_8 == t_10)) { t_6 = 0; break; }
}
}
t_4 = t_6;
}
uint8_t t_11 = t_4;
tn_release(mark); tn_del_out(dr_1); return t_11;
}
static inline uint8_t f__is_usual_size(tn_arr * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
uint8_t t_3 = (t_2 == 0);
if (!t_3) {
tn_arr * t_4 = tn_del_arr_new(0, 4, 4, 5184, 16827547703);
((float *)t_4->p)[0] = (0.0f);
((float *)t_4->p)[1] = (1.0f);
((float *)t_4->p)[2] = (1.0f);
((float *)t_4->p)[3] = (1.0f);
uint8_t t_5 = f__is_like(v0, t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline uint8_t f__is_usual_colour(tn_arr * v0) {
tn_arr * t_1 = tn_del_arr_new(0, 10, 4, 5184, 16827547705);
((float *)t_1->p)[0] = (0.0f);
((float *)t_1->p)[1] = (1.0f);
((float *)t_1->p)[2] = (1.0f);
((float *)t_1->p)[3] = (1.0f);
((float *)t_1->p)[4] = (1.0f);
((float *)t_1->p)[5] = (1.0f);
((float *)t_1->p)[6] = (1.0f);
((float *)t_1->p)[7] = (1.0f);
((float *)t_1->p)[8] = (1.0f);
((float *)t_1->p)[9] = (0.0f);
uint8_t t_2 = f__is_like(v0, t_1);
return t_2;
}
static tn_arr * f__keys_graph_on_card(tn_arr * v0) {
tn_arr * v1;
S_fx_effect_Key v2;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5184, 16827547708);
v1 = t_1;
tn_arr * t_2 = v0;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v2 = ((S_fx_effect_Key *)t_2->p)[it_2];
float t_3 = v2.f0;
tn_del_alive(v1, 0, 16827547710);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_3;
float t_4 = v2.f1;
tn_del_alive(v1, 0, 16827547711);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_4;
}


return v1;
}
static tn_arr * f__colours_graph_on_card(tn_arr * v0) {
tn_arr * v1;
S_fx_effect_ColourKey v2;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5184, 16827547717);
v1 = t_1;
tn_arr * t_2 = v0;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v2 = ((S_fx_effect_ColourKey *)t_2->p)[it_2];
float t_3 = v2.f0;
tn_del_alive(v1, 0, 16827547719);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_3;
float t_4 = v2.f1.f0;
tn_del_alive(v1, 0, 16827547720);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_4;
float t_5 = v2.f1.f1;
tn_del_alive(v1, 0, 16827547721);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_5;
float t_6 = v2.f1.f2;
tn_del_alive(v1, 0, 16827547722);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_6;
float t_7 = v2.f1.f3;
tn_del_alive(v1, 0, 16827547723);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((float *)v1->p)[v1->len++] = t_7;
}


return v1;
}
static inline int32_t f_customs_graph_on_card(S_fx_effect_Emitter * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2;
tn_arr * t_3 = v0->f28;
tn_arr * t_4 = f__keys_graph_on_card(t_3);
uint8_t t_5 = f__is_usual_size(t_4);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_2 = 0;
break;
}
default: {
t_2 = 1;
break;
}
}
int32_t t_7;
tn_arr * t_8 = v0->f29;
tn_arr * t_9 = f__colours_graph_on_card(t_8);
uint8_t t_10 = f__is_usual_colour(t_9);
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_7 = 0;
break;
}
default: {
t_7 = 2;
break;
}
}
int32_t t_12;
S_fx_effect_Range * t_13 = v0->f26;
uint8_t t_14 = f_curved_fx_effect(t_13);
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_12 = 4;
break;
}
default: {
t_12 = 0;
break;
}
}
int32_t t_16 = ((t_2 | t_7) | t_12);
tn_release(mark); tn_del_out(dr_1); return t_16;
}
static inline uint8_t f__is_one_graph_on_card(S_fx_effect_Range * v0) {
uint8_t t_1 = f_curved_fx_effect(v0);
uint8_t t_2 = (!t_1);
if (t_2) {
float t_3 = v0->f0;
float t_4 = v0->f1;
t_2 = (t_3 == t_4);
}
return t_2;
}
static tn_str * f_fault_graph_on_card(S_fx_effect_Effect * v0, int32_t v1, tn_str * v2, tn_str * v3) {
S_fx_effect_Emitter * v4;
S_fx_effect_Collision * v5;
uint8_t v6;
uint8_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
if ((t_2 != 1)) {
static const struct { int32_t len; char d[40]; } s_3 = { 39, { 71,80,85,32,118,49,32,110,101,101,100,115,32,101,120,97,99,116,108,121,32,111,110,101,32,115,112,114,105,116,101,32,101,109,105,116,116,101,114,0 } };
return ((tn_str *)&s_3);
}
tn_arr * t_4 = v0->f1;
int32_t t_5 = t_4->len;
if ((t_5 > 0)) {
static const struct { int32_t len; char d[34]; } s_6 = { 33, { 71,80,85,32,118,49,32,104,97,115,32,110,111,32,101,102,102,101,99,116,32,102,111,114,99,101,32,102,105,101,108,100,115,0 } };
return ((tn_str *)&s_6);
}
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16827547744, t_8, t_7->len);
S_fx_effect_Emitter * t_9 = ((S_fx_effect_Emitter * *)t_7->p)[t_8];
v4 = t_9;
if (((v1 & (1 | 2)) != 0)) {
uint8_t t_10 = ((v1 & 32) == 0);
if (!t_10) {
t_10 = ((v1 & 1) == 0);
}
if (t_10) {
static const struct { int32_t len; char d[73]; } s_11 = { 72, { 115,104,97,100,101,114,71,114,97,112,104,32,114,101,113,117,105,114,101,115,32,111,112,116,45,105,110,32,103,112,117,77,97,116,101,114,105,97,108,32,97,110,100,32,97,32,99,111,109,112,108,101,116,101,32,112,97,114,116,105,99,108,101,32,109,97,116,101,114,105,97,108,0 } };
return ((tn_str *)&s_11);
}
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v2, ((tn_str *)&s_12)))) {
return v2;
}
}
if (((v1 & 4) != 0)) {
if (((v1 & 64) == 0)) {
static const struct { int32_t len; char d[60]; } s_13 = { 59, { 112,97,114,116,105,99,108,101,32,86,77,32,110,101,101,100,115,32,101,120,112,108,105,99,105,116,32,71,80,85,32,112,114,111,103,114,97,109,32,111,112,116,45,105,110,59,32,67,80,85,32,102,97,108,108,98,97,99,107,0 } };
return ((tn_str *)&s_13);
}
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
return v3;
}
}
int32_t t_15 = v4->f10;
uint8_t t_16 = (t_15 <= 0);
if (!t_16) {
int32_t t_17 = v4->f10;
t_16 = (t_17 > 64);
}
if (t_16) {
static const struct { int32_t len; char d[56]; } s_18 = { 55, { 71,80,85,32,118,49,32,115,117,112,112,111,114,116,115,32,111,110,108,121,32,111,110,101,45,115,104,111,116,32,98,117,114,115,116,115,32,111,102,32,49,46,46,54,52,32,112,97,114,116,105,99,108,101,115,0 } };
return ((tn_str *)&s_18);
}
S_fx_effect_Range * t_19 = v4->f16;
uint8_t t_20 = f__is_one_graph_on_card(t_19);
uint8_t t_21 = (!t_20);
if (!t_21) {
S_fx_effect_Range * t_22 = v4->f17;
uint8_t t_23 = f__is_one_graph_on_card(t_22);
t_21 = (!t_23);
}
uint8_t t_24 = t_21;
if (!t_24) {
S_fx_effect_Range * t_25 = v4->f18;
uint8_t t_26 = f__is_one_graph_on_card(t_25);
t_24 = (!t_26);
}
uint8_t t_27 = t_24;
if (!t_27) {
S_fx_effect_Range * t_28 = v4->f26;
uint8_t t_29 = f__is_one_graph_on_card(t_28);
uint8_t t_30 = (!t_29);
if (t_30) {
S_fx_effect_Range * t_31 = v4->f26;
uint8_t t_32 = f_curved_fx_effect(t_31);
t_30 = (!t_32);
}
t_27 = t_30;
}
if (t_27) {
static const struct { int32_t len; char d[62]; } s_33 = { 61, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,101,120,101,99,117,116,101,32,114,97,110,100,111,109,105,122,101,100,32,111,114,32,101,109,105,116,116,101,114,45,116,105,109,101,32,98,105,114,116,104,32,114,97,110,103,101,115,0 } };
return ((tn_str *)&s_33);
}
int32_t t_34 = v4->f8;
if ((t_34 == 1)) {
static const struct { int32_t len; char d[54]; } s_35 = { 53, { 100,105,115,112,108,97,121,45,115,112,97,99,101,32,98,108,101,110,100,105,110,103,32,117,115,101,115,32,116,104,101,32,67,80,85,32,112,114,101,115,101,110,116,97,116,105,111,110,32,112,97,116,104,0 } };
return ((tn_str *)&s_35);
}
tn_str * t_36 = v4->f3;
static const struct { int32_t len; char d[13]; } s_37 = { 12, { 98,117,105,108,116,105,110,58,115,111,102,116,0 } };
uint8_t t_38 = ((uint8_t)!tn_streq(t_36, ((tn_str *)&s_37)));
if (!t_38) {
int32_t t_39 = v4->f7;
t_38 = (t_39 != 1);
}
uint8_t t_40 = t_38;
if (!t_40) {
int32_t t_41 = v4->f9;
t_40 = (t_41 != 0);
}
uint8_t t_42 = t_40;
if (!t_42) {
int32_t t_43 = v4->f23;
t_42 = (t_43 != 0);
}
if (t_42) {
static const struct { int32_t len; char d[63]; } s_44 = { 62, { 71,80,85,32,118,49,32,115,117,112,112,111,114,116,115,32,111,110,108,121,32,97,100,100,105,116,105,118,101,32,115,111,102,116,32,99,97,109,101,114,97,45,102,97,99,105,110,103,32,112,111,105,110,116,32,115,112,114,105,116,101,115,0 } };
return ((tn_str *)&s_44);
}
S_fx_effect_Collision * t_45 = v4->f54;
v5 = t_45;
uint8_t t_46 = v5->f0;
uint8_t t_47 = t_46;
if (t_47) {
float t_48 = v5->f11;
t_47 = ((uint8_t)tn_lt_f32((0.0f), t_48));
}
v6 = t_47;
uint8_t t_49 = v5->f0;
uint8_t t_50 = t_49;
if (t_50) {
t_50 = ((v1 & 8) != 0);
}
v7 = t_50;
if (((v1 & 16) == 0)) {
static const struct { int32_t len; char d[26]; } s_51 = { 25, { 105,110,118,97,108,105,100,32,115,116,97,116,105,99,32,83,68,70,32,118,111,108,117,109,101,0 } };
return ((tn_str *)&s_51);
}
uint8_t t_52 = v5->f0;
uint8_t t_53 = t_52;
if (t_53) {
uint8_t t_54 = (v6 == v7);
if (!t_54) {
uint8_t t_55 = v5->f7;
t_54 = t_55;
}
uint8_t t_56 = t_54;
if (!t_56) {
uint8_t t_57 = v5->f10;
t_56 = t_57;
}
uint8_t t_58 = t_56;
if (!t_58) {
tn_arr * t_59 = v5->f8;
int32_t t_60 = t_59->len;
t_58 = (t_60 > 0);
}
uint8_t t_61 = t_58;
if (!t_61) {
float t_62 = v5->f1;
t_61 = (t_62 != (0.0f));
}
uint8_t t_63 = t_61;
if (!t_63) {
float t_64 = v5->f4;
t_63 = (t_64 != (0.0f));
}
uint8_t t_65 = t_63;
if (!t_65) {
float t_66 = v5->f5;
t_65 = (t_66 != (0.0f));
}
uint8_t t_67 = t_65;
if (!t_67) {
float t_68 = v5->f6;
t_67 = (t_68 != (0.0f));
}
uint8_t t_69 = t_67;
if (!t_69) {
t_69 = ((v1 & 4) != 0);
}
uint8_t t_70 = t_69;
if (!t_70) {
S_fx_effect_Range * t_71 = v4->f26;
float t_72 = t_71->f0;
t_70 = (t_72 != (0.0f));
}
t_53 = t_70;
}
if (t_53) {
static const struct { int32_t len; char d[112]; } s_73 = { 111, { 71,80,85,32,115,116,97,116,105,99,32,99,111,108,108,105,115,105,111,110,32,114,101,113,117,105,114,101,115,32,101,120,97,99,116,108,121,32,111,110,101,32,115,112,104,101,114,101,32,111,114,32,115,97,109,112,108,101,100,32,83,68,70,44,32,110,111,32,100,114,97,103,44,32,86,77,44,32,115,99,101,110,101,47,103,114,111,117,110,100,32,111,114,32,108,105,102,101,116,105,109,101,32,114,101,115,112,111,110,115,101,0 } };
return ((tn_str *)&s_73);
}
uint8_t t_74 = v4->f52;
uint8_t t_75 = t_74;
if (!t_75) {
S_fx_effect_Noise * t_76 = v4->f46;
uint8_t t_77 = f_noisy(t_76);
t_75 = t_77;
}
uint8_t t_78 = t_75;
if (!t_78) {
S_fx_effect_Trail * t_79 = v4->f56;
uint8_t t_80 = t_79->f0;
t_78 = t_80;
}
uint8_t t_81 = t_78;
if (!t_81) {
S_fx_effect_Light * t_82 = v4->f57;
uint8_t t_83 = t_82->f0;
t_81 = t_83;
}
uint8_t t_84 = t_81;
if (!t_84) {
S_fx_effect_Trigger * t_85 = v4->f110;
uint8_t t_86 = t_85->f0;
t_84 = t_86;
}
uint8_t t_87 = t_84;
if (!t_87) {
tn_arr * t_88 = v4->f55;
int32_t t_89 = t_88->len;
t_87 = (t_89 > 0);
}
uint8_t t_90 = t_87;
if (!t_90) {
S_fx_effect_Force * t_91 = v4->f88;
uint8_t t_92 = t_91->f0;
t_90 = t_92;
}
uint8_t t_93 = t_90;
if (!t_93) {
S_fx_effect_VelocityOverLife * t_94 = v4->f87;
uint8_t t_95 = t_94->f0;
t_93 = t_95;
}
uint8_t t_96 = t_93;
if (!t_96) {
S_fx_effect_Inherit * t_97 = v4->f93;
uint8_t t_98 = t_97->f0;
t_96 = t_98;
}
uint8_t t_99 = t_96;
if (!t_99) {
tn_arr * t_100 = v4->f108;
int32_t t_101 = t_100->len;
t_99 = (t_101 > 0);
}
uint8_t t_102 = t_99;
if (!t_102) {
tn_arr * t_103 = v4->f101;
int32_t t_104 = t_103->len;
t_102 = (t_104 > 0);
}
if (t_102) {
static const struct { int32_t len; char d[69]; } s_105 = { 68, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,101,120,101,99,117,116,101,32,99,117,115,116,111,109,32,115,104,97,100,101,114,115,44,32,109,111,100,117,108,101,115,44,32,116,114,97,105,108,115,32,111,114,32,115,117,98,45,101,102,102,101,99,116,115,0 } };
return ((tn_str *)&s_105);
}
S_fx_effect_Range * t_106 = v4->f16;
tn_arr * t_107 = t_106->f3;
int32_t t_108 = t_107->len;
S_fx_effect_Range * t_109 = v4->f17;
tn_arr * t_110 = t_109->f3;
int32_t t_111 = t_110->len;
int32_t t_112; if (__builtin_expect(__builtin_add_overflow(t_108, t_111, &t_112), 0)) tn_panic(217, 16827547767, 0, 0);
S_fx_effect_Range * t_113 = v4->f18;
tn_arr * t_114 = t_113->f3;
int32_t t_115 = t_114->len;
int32_t t_116; if (__builtin_expect(__builtin_add_overflow(t_112, t_115, &t_116), 0)) tn_panic(217, 16827547767, 0, 0);
S_fx_effect_Range * t_117 = v4->f26;
tn_arr * t_118 = t_117->f3;
int32_t t_119 = t_118->len;
int32_t t_120; if (__builtin_expect(__builtin_add_overflow(t_116, t_119, &t_120), 0)) tn_panic(217, 16827547767, 0, 0);
if ((t_120 > 0)) {
static const struct { int32_t len; char d[43]; } s_121 = { 42, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,101,120,101,99,117,116,101,32,77,105,110,77,97,120,67,117,114,118,101,32,118,97,114,105,97,110,116,115,0 } };
return ((tn_str *)&s_121);
}
float t_122 = v4->f22;
if ((t_122 != (0.0f))) {
static const struct { int32_t len; char d[38]; } s_123 = { 37, { 71,80,85,32,118,49,32,104,97,115,32,110,111,32,115,112,114,101,97,100,47,114,97,110,100,111,109,32,100,105,114,101,99,116,105,111,110,0 } };
return ((tn_str *)&s_123);
}
float t_124 = v4->f25.f0;
uint8_t t_125 = (t_124 != (0.0f));
if (!t_125) {
float t_126 = v4->f25.f2;
t_125 = (t_126 != (0.0f));
}
if (t_125) {
static const struct { int32_t len; char d[39]; } s_127 = { 38, { 71,80,85,32,118,49,32,105,109,112,108,101,109,101,110,116,115,32,111,110,108,121,32,119,111,114,108,100,32,89,32,103,114,97,118,105,116,121,0 } };
return ((tn_str *)&s_127);
}
tn_arr * t_128 = v4->f28;
tn_arr * t_129 = f__keys_graph_on_card(t_128);
uint8_t t_130 = f_sound_sizes(t_129);
uint8_t t_131 = (!t_130);
if (!t_131) {
tn_arr * t_132 = v4->f29;
tn_arr * t_133 = f__colours_graph_on_card(t_132);
uint8_t t_134 = f_sound_colours(t_133);
t_131 = (!t_134);
}
uint8_t t_135 = t_131;
if (!t_135) {
S_fx_effect_Range * t_136 = v4->f26;
tn_arr * t_137 = t_136->f2;
tn_arr * t_138 = f__keys_graph_on_card(t_137);
uint8_t t_139 = f_sound_drags(t_138);
t_135 = (!t_139);
}
uint8_t t_140 = t_135;
if (!t_140) {
tn_arr * t_141 = v4->f79;
int32_t t_142 = t_141->len;
t_140 = (t_142 > 0);
}
uint8_t t_143 = t_140;
if (!t_143) {
tn_arr * t_144 = v4->f80;
int32_t t_145 = t_144->len;
t_143 = (t_145 > 0);
}
if (t_143) {
static const struct { int32_t len; char d[60]; } s_146 = { 59, { 71,80,85,32,108,101,103,97,99,121,32,99,117,114,118,101,115,32,114,101,113,117,105,114,101,32,102,105,110,105,116,101,32,111,114,100,101,114,101,100,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,107,101,121,115,0 } };
return ((tn_str *)&s_146);
}
int32_t t_147 = f_customs_graph_on_card(v4);
uint8_t t_148 = (t_147 != 0);
if (t_148) {
uint8_t t_149 = v5->f0;
uint8_t t_150 = t_149;
if (!t_150) {
t_150 = ((v1 & (128 | 512)) != 0);
}
t_148 = t_150;
}
if (t_148) {
static const struct { int32_t len; char d[60]; } s_151 = { 59, { 71,80,85,32,108,101,103,97,99,121,32,99,117,114,118,101,115,32,114,101,113,117,105,114,101,32,110,111,110,45,99,111,108,108,105,100,105,110,103,32,98,105,108,108,98,111,97,114,100,32,112,97,114,116,105,99,108,101,115,0 } };
return ((tn_str *)&s_151);
}
tn_str * t_152 = f_write_fx_write(v0);
uint8_t t_153 = v6;
if (!t_153) {
t_153 = v7;
}
tn_ks = ks; tn_ksd = 0;
S_fx_effect_Effect * t_154 = f__only_known(v4, t_153);
tn_str * t_155 = f_write_fx_write(t_154);
if (((uint8_t)!tn_streq(t_152, t_155))) {
static const struct { int32_t len; char d[69]; } s_156 = { 68, { 71,80,85,32,118,49,32,99,97,110,110,111,116,32,112,114,101,115,101,114,118,101,32,101,118,101,114,121,32,101,109,105,116,116,101,114,32,109,111,100,117,108,101,59,32,117,115,101,32,116,104,101,32,102,117,108,108,32,67,80,85,32,101,102,102,101,99,116,0 } };
return ((tn_str *)&s_156);
}
static const struct { int32_t len; char d[1]; } s_157 = { 0, { 0 } };
return ((tn_str *)&s_157);
}
static S_fx_effect_Effect * f__only_known(S_fx_effect_Emitter * v0, uint8_t v1) {
S_fx_effect_Effect * v2;
S_fx_effect_Emitter * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_effect_Effect * t_1 = f_effect_fx_effect();
v2 = t_1;
S_fx_effect_Emitter * t_2 = f_emitter_fx_effect(0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_3[] = { 0, 3, 656, 50, 0, 105, 8, 106, 16, 106, 24, 106, 32, 106, 40, 106, 48, 106, 56, 106, 64, 106, 72, 106, 80, 114, 88, 118, 96, 106, 104, 122, 112, 118, 120, 118, 128, 106, 136, 106, 144, 106, 152, 118, 160, 114, 168, 132, 176, 106, 184, 140, 192, 164, 200, 174, 208, 186, 216, 105, 224, 106, 232, 106, 240, 106, 248, 106, 256, 106, 264, 118, 272, 114, 280, 114, 288, 114, 296, 106, 304, 106, 312, 194, 320, 202, 328, 222, 336, 232, 344, 242, 352, 194, 360, 106, 368, 106, 376, 248, 384, 248, 392, 252, -1, 1, 3, 24, 2, 0, 114, 8, 114, -1, 2, 8, 0, -1, 2, 20, 0, -1, 2, 8, 126, -1, 3, 24, 1, 0, 106, -1, 3, 64, 2, 0, 106, 8, 114, -1, 3, 72, 3, 0, 150, 8, 154, 16, 105, -1, 2, 24, 0, -1, 3, 32, 1, 0, 160, -1, 2, 4, 0, 5184, 2, 8, 168, -1, 3, 21, 1, 0, 105, -1, 3, 74, 4, 0, 114, 8, 118, 16, 118, 24, 105, -1, 3, 56, 2, 0, 114, 8, 114, -1, 3, 17, 2, 0, 106, 8, 114, -1, 3, 80, 8, 0, 106, 8, 106, 16, 106, 24, 106, 32, 106, 40, 106, 48, 106, 56, 106, -1, 3, 27, 3, 0, 106, 8, 106, 16, 106, -1, 3, 26, 3, 0, 106, 8, 106, 16, 106, -1, 3, 10, 1, 0, 106, -1, 2, 8, 105, -1, 3, 29, 1, 0, 258, -1, 2, 8, 262, -1, 3, 16, 0, -1 };
#else
static const int32_t D_3[] = { 0, 3, 456, 50, 4, 105, 36, 106, 40, 106, 44, 106, 52, 106, 56, 106, 60, 106, 64, 106, 68, 106, 108, 106, 116, 114, 120, 118, 128, 106, 144, 122, 148, 118, 152, 118, 172, 106, 176, 106, 180, 106, 184, 118, 188, 114, 192, 132, 200, 106, 228, 140, 232, 164, 236, 174, 240, 186, 256, 105, 300, 106, 304, 106, 308, 106, 312, 106, 316, 106, 320, 118, 324, 114, 328, 114, 332, 114, 336, 106, 340, 106, 344, 194, 348, 202, 352, 222, 356, 232, 364, 242, 368, 194, 380, 106, 384, 106, 396, 248, 432, 248, 436, 252, -1, 1, 3, 16, 2, 8, 114, 12, 114, -1, 2, 8, 0, -1, 2, 20, 0, -1, 2, 4, 126, -1, 3, 20, 1, 4, 106, -1, 3, 56, 2, 0, 106, 48, 114, -1, 3, 60, 3, 24, 150, 48, 154, 52, 105, -1, 2, 24, 0, -1, 3, 24, 1, 20, 160, -1, 2, 4, 0, 5184, 2, 4, 168, -1, 3, 17, 1, 4, 105, -1, 3, 58, 4, 8, 114, 12, 118, 16, 118, 20, 105, -1, 3, 44, 2, 32, 114, 36, 114, -1, 3, 9, 2, 0, 106, 4, 114, -1, 3, 48, 8, 0, 106, 4, 106, 8, 106, 12, 106, 16, 106, 20, 106, 36, 106, 40, 106, -1, 3, 15, 3, 0, 106, 4, 106, 8, 106, -1, 3, 14, 3, 0, 106, 4, 106, 8, 106, -1, 3, 8, 1, 0, 106, -1, 2, 4, 105, -1, 3, 25, 1, 0, 258, -1, 2, 4, 262, -1, 3, 16, 0, -1 };
#endif
S_fx_effect_Emitter * t_4 = tn_keep_made(t_2, ks, D_3);
v3 = t_4;
int32_t t_5 = v0->f10;
v3->f10 = t_5;
S_fx_effect_Range * t_6 = v0->f16;
v3->f16 = t_6;
S_fx_effect_Range * t_7 = v0->f17;
v3->f17 = t_7;
S_fx_effect_Range * t_8 = v0->f18;
v3->f18 = t_8;
v3->f22 = (0.0f);
S_fx_effect_Triple t_9 = v0->f25;
v3->f25 = t_9;
S_fx_effect_Range * t_10 = v0->f26;
v3->f26 = t_10;
tn_arr * t_11 = v0->f28;
v3->f28 = t_11;
tn_arr * t_12 = v0->f29;
v3->f29 = t_12;
if (v1) {
S_fx_effect_Collision * t_13 = v0->f54;
v3->f54 = t_13;
}
tn_arr * t_14 = v2->f0;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_14->len == t_14->cap, 0)) tn_grow_in(t_14, 8, ks);
#else
if (__builtin_expect(t_14->len == t_14->cap, 0)) tn_grow_in(t_14, 4, ks);
#endif
((S_fx_effect_Emitter * *)t_14->p)[t_14->len++] = v3;
return v2;
}
static inline uint8_t f__in_graph_on_card(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static tn_str * f_settings_fault(int64_t v0, int64_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
uint8_t v7;
uint8_t v8;
uint8_t v9;
uint8_t v10;
int32_t v11;
v7 = ((v2 & 128) != 0);
v8 = ((v2 & 1024) != 0);
int64_t t_1 = (int64_t)5;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547816, t_1, v3->len);
float t_2 = ((float *)v3->p)[t_1];
v9 = ((uint8_t)tn_lt_f32((0.0f), t_2));
v10 = ((v2 & 8) != 0);
uint8_t t_3 = ((v2 & 256) == 0);
if (!t_3) {
uint8_t t_4 = v7;
if (t_4) {
uint8_t t_5 = (!v8);
if (!t_5) {
t_5 = ((v2 & ((32 | 1) | 2)) != 0);
}
t_4 = t_5;
}
t_3 = t_4;
}
if (t_3) {
static const struct { int32_t len; char d[67]; } s_6 = { 66, { 86,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,115,32,114,101,113,117,105,114,101,32,100,101,100,105,99,97,116,101,100,32,71,80,85,32,109,97,116,101,114,105,97,108,32,97,110,100,32,82,101,113,117,105,114,101,71,112,117,0 } };
return ((tn_str *)&s_6);
}
uint8_t t_7 = (v0 == INT64_C(0));
if (!t_7) {
t_7 = (v0 > INT64_C(262144));
}
if (t_7) {
static const struct { int32_t len; char d[55]; } s_8 = { 54, { 71,80,85,32,101,109,105,116,116,101,114,32,99,97,112,97,99,105,116,121,32,101,120,99,101,101,100,115,32,97,108,108,111,99,97,116,105,111,110,32,115,97,102,101,116,121,32,99,101,105,108,105,110,103,0 } };
return ((tn_str *)&s_8);
}
uint8_t t_9 = (v1 == INT64_C(0));
if (!t_9) {
t_9 = (v1 > INT64_C(64));
}
if (t_9) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 71,80,85,32,101,109,105,116,116,101,114,32,98,117,114,115,116,32,109,117,115,116,32,98,101,32,49,46,46,54,52,0 } };
return ((tn_str *)&s_10);
}
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547821, t_11, v3->len);
float t_12 = ((float *)v3->p)[t_11];
uint8_t t_13 = f__in_graph_on_card(t_12, (0.01f), (60.0f));
if ((!t_13)) {
static const struct { int32_t len; char d[17]; } s_14 = { 16, { 105,110,118,97,108,105,100,32,108,105,102,101,116,105,109,101,0 } };
return ((tn_str *)&s_14);
}
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547822, t_15, v3->len);
float t_16 = ((float *)v3->p)[t_15];
uint8_t t_17 = f__in_graph_on_card(t_16, (0.0f), (500.0f));
if ((!t_17)) {
static const struct { int32_t len; char d[14]; } s_18 = { 13, { 105,110,118,97,108,105,100,32,115,112,101,101,100,0 } };
return ((tn_str *)&s_18);
}
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547823, t_19, v3->len);
float t_20 = ((float *)v3->p)[t_19];
uint8_t t_21 = ((uint8_t)tn_lt_f32((0.0f), t_20));
if (t_21) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547823, t_22, v3->len);
float t_23 = ((float *)v3->p)[t_22];
t_21 = (t_23 <= (100.0f));
}
if ((!t_21)) {
static const struct { int32_t len; char d[13]; } s_24 = { 12, { 105,110,118,97,108,105,100,32,115,105,122,101,0 } };
return ((tn_str *)&s_24);
}
int64_t t_25 = (int64_t)3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547824, t_25, v3->len);
float t_26 = ((float *)v3->p)[t_25];
uint8_t t_27 = f__in_graph_on_card(t_26, (-1000.0f), (1000.0f));
if ((!t_27)) {
static const struct { int32_t len; char d[16]; } s_28 = { 15, { 105,110,118,97,108,105,100,32,103,114,97,118,105,116,121,0 } };
return ((tn_str *)&s_28);
}
int64_t t_29 = (int64_t)4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547825, t_29, v3->len);
float t_30 = ((float *)v3->p)[t_29];
uint8_t t_31 = f__in_graph_on_card(t_30, (0.0f), (50.0f));
if ((!t_31)) {
static const struct { int32_t len; char d[13]; } s_32 = { 12, { 105,110,118,97,108,105,100,32,100,114,97,103,0 } };
return ((tn_str *)&s_32);
}
uint8_t t_33 = f_sound_sizes(v4);
uint8_t t_34 = (!t_33);
if (!t_34) {
uint8_t t_35 = f_sound_colours(v5);
t_34 = (!t_35);
}
uint8_t t_36 = t_34;
if (!t_36) {
uint8_t t_37 = f_sound_drags(v6);
t_36 = (!t_37);
}
uint8_t t_38 = t_36;
if (!t_38) {
uint8_t t_39 = ((v2 & 2048) == 0);
if (t_39) {
int32_t t_40 = v5->len;
t_39 = (t_40 > 0);
}
t_38 = t_39;
}
if (t_38) {
static const struct { int32_t len; char d[36]; } s_41 = { 35, { 105,110,118,97,108,105,100,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,108,101,103,97,99,121,32,99,117,114,118,101,115,0 } };
return ((tn_str *)&s_41);
}
int32_t t_42 = v4->len;
uint8_t t_43 = (t_42 > 0);
if (!t_43) {
t_43 = ((v2 & 2048) != 0);
}
uint8_t t_44 = t_43;
if (!t_44) {
int32_t t_45 = v6->len;
t_44 = (t_45 > 0);
}
uint8_t t_46 = t_44;
if (t_46) {
uint8_t t_47 = ((v2 & ((128 | 4096) | 512)) != 0);
if (!t_47) {
t_47 = v10;
}
uint8_t t_48 = t_47;
if (!t_48) {
t_48 = v9;
}
t_46 = t_48;
}
if (t_46) {
static const struct { int32_t len; char d[68]; } s_49 = { 67, { 108,101,103,97,99,121,32,99,117,114,118,101,115,32,114,101,113,117,105,114,101,32,105,110,100,101,112,101,110,100,101,110,116,32,110,111,110,45,99,111,108,108,105,100,105,110,103,32,98,105,108,108,98,111,97,114,100,32,112,97,114,116,105,99,108,101,115,0 } };
return ((tn_str *)&s_49);
}
if ((v1 > v0)) {
static const struct { int32_t len; char d[34]; } s_50 = { 33, { 111,110,101,32,98,117,114,115,116,32,101,120,99,101,101,100,115,32,97,118,97,105,108,97,98,108,101,32,115,108,111,116,115,0 } };
return ((tn_str *)&s_50);
}
int32_t t_51 = (6 + 3);
int64_t l_52 = v3->len; void *d_52 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 6, t_51, l_52), 1), 1, 1.0)) {
for (v11 = 6; v11 < t_51; v11++) {
float t_53 = ((float *)d_52)[(int64_t)v11];
uint8_t t_54 = f__in_graph_on_card(t_53, (-1000000.0f), (1000000.0f));
if ((!t_54)) {
static const struct { int32_t len; char d[34]; } s_55 = { 33, { 105,110,118,97,108,105,100,32,97,110,97,108,121,116,105,99,32,115,112,104,101,114,101,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_55);
}
}
} else {
for (v11 = 6; v11 < t_51; v11++) {
int64_t t_56 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_52, 0)) tn_panic(1, 16827547831, t_56, l_52);
float t_57 = ((float *)d_52)[t_56];
uint8_t t_58 = f__in_graph_on_card(t_57, (-1000000.0f), (1000000.0f));
if ((!t_58)) {
static const struct { int32_t len; char d[34]; } s_59 = { 33, { 105,110,118,97,108,105,100,32,97,110,97,108,121,116,105,99,32,115,112,104,101,114,101,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_59);
}
}

}

int64_t t_60 = (int64_t)5;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547832, t_60, v3->len);
float t_61 = ((float *)v3->p)[t_60];
uint8_t t_62 = f__in_graph_on_card(t_61, (0.0f), (10000.0f));
uint8_t t_63 = (!t_62);
if (!t_63) {
int64_t t_64 = (int64_t)9;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547832, t_64, v3->len);
float t_65 = ((float *)v3->p)[t_64];
uint8_t t_66 = f__in_graph_on_card(t_65, (0.0f), (2.0f));
t_63 = (!t_66);
}
uint8_t t_67 = t_63;
if (!t_67) {
int64_t t_68 = (int64_t)10;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547832, t_68, v3->len);
float t_69 = ((float *)v3->p)[t_68];
uint8_t t_70 = f__in_graph_on_card(t_69, (0.0f), (1.0f));
t_67 = (!t_70);
}
uint8_t t_71 = t_67;
if (!t_71) {
int64_t t_72 = (int64_t)11;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547832, t_72, v3->len);
float t_73 = ((float *)v3->p)[t_72];
uint8_t t_74 = f__in_graph_on_card(t_73, (0.0f), (10.0f));
t_71 = (!t_74);
}
if (t_71) {
static const struct { int32_t len; char d[34]; } s_75 = { 33, { 105,110,118,97,108,105,100,32,97,110,97,108,121,116,105,99,32,115,112,104,101,114,101,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_75);
}
uint8_t t_76 = ((v2 & 4096) != 0);
if (t_76) {
uint8_t t_77 = (!v8);
if (!t_77) {
t_77 = v10;
}
uint8_t t_78 = t_77;
if (!t_78) {
t_78 = v9;
}
uint8_t t_79 = t_78;
if (!t_79) {
t_79 = ((v2 & 4) != 0);
}
t_76 = t_79;
}
if (t_76) {
static const struct { int32_t len; char d[70]; } s_80 = { 69, { 100,101,112,116,104,32,99,111,108,108,105,115,105,111,110,32,114,101,113,117,105,114,101,115,32,110,97,116,105,118,101,32,82,101,113,117,105,114,101,71,112,117,32,97,110,100,32,110,111,32,115,116,97,116,105,99,47,86,77,32,99,111,108,108,105,115,105,111,110,0 } };
return ((tn_str *)&s_80);
}
uint8_t t_81 = ((v2 & 16) == 0);
if (!t_81) {
uint8_t t_82 = v10;
if (t_82) {
t_82 = v9;
}
t_81 = t_82;
}
if (t_81) {
static const struct { int32_t len; char d[38]; } s_83 = { 37, { 105,110,118,97,108,105,100,32,111,114,32,99,111,109,98,105,110,101,100,32,115,116,97,116,105,99,32,83,68,70,32,118,111,108,117,109,101,0 } };
return ((tn_str *)&s_83);
}
static const struct { int32_t len; char d[1]; } s_84 = { 0, { 0 } };
return ((tn_str *)&s_84);
}
static inline float f__at_graph_on_card(tn_arr * v0, int32_t v1, int32_t v2, float v3, float v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t t_1 = v0->len;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 16827547840, 0, 0);
v5 = (t_1 / v1);
if ((v5 == 0)) {
return v4;
}
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16827547842, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
if ((v3 <= t_3)) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16827547842, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
return t_5;
}
int32_t t_6 = v5;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
{
for (v6 = 1; v6 < t_6; v6++) {
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow((v6 - 1), v1, &t_8), 0)) tn_panic(217, 16827547844, 0, 0);
v7 = t_8;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v6, v1, &t_9), 0)) tn_panic(217, 16827547845, 0, 0);
v8 = t_9;
int64_t t_10 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 16827547846, t_10, l_7);
float t_11 = ((float *)d_7)[t_10];
if (((uint8_t)tn_lt_f32(v3, t_11))) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, v2, &t_12), 0)) tn_panic(217, 16827547846, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_7, 0)) tn_panic(1, 16827547846, t_13, l_7);
float t_14 = ((float *)d_7)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v8, v2, &t_15), 0)) tn_panic(217, 16827547846, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_7, 0)) tn_panic(1, 16827547846, t_16, l_7);
float t_17 = ((float *)d_7)[t_16];
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v7, v2, &t_18), 0)) tn_panic(217, 16827547846, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_7, 0)) tn_panic(1, 16827547846, t_19, l_7);
float t_20 = ((float *)d_7)[t_19];
int64_t t_21 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_7, 0)) tn_panic(1, 16827547846, t_21, l_7);
float t_22 = ((float *)d_7)[t_21];
int64_t t_23 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_7, 0)) tn_panic(1, 16827547846, t_23, l_7);
float t_24 = ((float *)d_7)[t_23];
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_7, 0)) tn_panic(1, 16827547846, t_25, l_7);
float t_26 = ((float *)d_7)[t_25];
float t_27 = tn_max_f32((1e-6f), (t_24 - t_26));
return (t_14 + ((t_17 - t_20) * ((v3 - t_22) / t_27)));
}
}

}

int32_t t_28; if (__builtin_expect(__builtin_mul_overflow((v5 - 1), v1, &t_28), 0)) tn_panic(217, 16827547848, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, v2, &t_29), 0)) tn_panic(217, 16827547848, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 16827547848, t_30, v0->len);
float t_31 = ((float *)v0->p)[t_30];
return t_31;
}
static tn_arr * f_curves_graph_on_card(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
float v5;
int32_t v6;
float v7;
uint8_t t_1 = f_sound_sizes(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f_sound_colours(v1);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f_sound_drags(v2);
t_4 = (!t_5);
}
if (t_4) {
tn_arr * t_6 = tn_del_arr_new(0, 0, 4, 5184, 16827547853);
return t_6;
}
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5184, 16827547854);
v3 = t_7;
{
for (v4 = 0; v4 < 32; v4++) {
v5 = (((float)v4) / ((float)(32 - 1)));
float t_8 = f__at_graph_on_card(v0, 2, 1, v5, (1.0f));
tn_del_alive(v3, 0, 16827547857);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = t_8;
{
for (v6 = 1; v6 < 5; v6++) {
float t_9 = f__at_graph_on_card(v1, 5, v6, v5, (1.0f));
tn_del_alive(v3, 0, 16827547858);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = t_9;
}

}

}

}

int32_t t_10 = v2->len;
int64_t t_11 = ((int64_t)t_10);
int64_t t_12 = INT64_C(2);
double t_13 = f_f32_from_bits(((uint64_t)(t_11 / t_12)));
tn_del_alive(v3, 0, 16827547860);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = ((float)t_13);
tn_arr * t_14 = v2;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v7 = ((float *)t_14->p)[it_14];
tn_del_alive(v3, 0, 16827547861);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = v7;
}


return v3;
}
static inline int32_t f__source_graph_on_card(tn_str * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = v0;
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 97,103,101,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 108,105,102,101,116,105,109,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 114,97,110,100,111,109,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 122,101,114,111,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
int32_t t_7 = 0;
tn_release(mark); tn_del_out(dr_1); return t_7;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
int32_t t_8 = 1;
tn_release(mark); tn_del_out(dr_1); return t_8;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
int32_t t_9 = 2;
tn_release(mark); tn_del_out(dr_1); return t_9;
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
int32_t t_10 = 3;
tn_release(mark); tn_del_out(dr_1); return t_10;
} else
if (1) {
} else
__builtin_unreachable();
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v1 = 0; v1 < 8; v1++) { tn_release(m_11); tn_del_round(dr_12);
static const struct { int32_t len; char d[10]; } s_13 = { 9, { 97,116,116,114,105,98,117,116,101,0 } };
_Alignas(8) char b_14[72];
tn_str * t_15 = tn_str_int_at(b_14, v1);
tn_str * t_16 = tn_concat(((tn_str *)&s_13), t_15);
if (((uint8_t)tn_streq(v0, t_16))) {
int32_t t_17 = (4 + v1);
tn_release(mark); tn_del_out(dr_1); return t_17;
}
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 112,97,114,97,109,0 } };
_Alignas(8) char b_19[72];
tn_str * t_20 = tn_str_int_at(b_19, v1);
tn_str * t_21 = tn_concat(((tn_str *)&s_18), t_20);
if (((uint8_t)tn_streq(v0, t_21))) {
int32_t t_22 = (12 + v1);
tn_release(mark); tn_del_out(dr_1); return t_22;
}
}
tn_release(m_11); tn_del_round(dr_12);
}
 tn_del_out(dr_12);
int32_t t_23 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_23;
}
static tn_str * f_look_fault(S_game_rows_Doc * v0, uint8_t v1, tn_arr * v2) {
tn_arr * v3;
S_game_rows_At v4;
S_game_rows_At v5;
S_game_rows_At v6;
int32_t v7;
S_game_rows_At v8;
S_game_rows_At v9;
tn_str * v10;
tn_arr * v11;
int32_t v12;
tn_arr * v13;
int32_t v14;
tn_str * v15;
tn_arr * t_1 = f_list_of_game_rows(v0, ((S_game_rows_At){ .f0 = 0 }));
v3 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547889, t_2, v3->len);
S_game_rows_At t_3 = ((S_game_rows_At *)v3->p)[t_2];
v4 = t_3;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 16827547890, t_4, v3->len);
S_game_rows_At t_5 = ((S_game_rows_At *)v3->p)[t_4];
v5 = t_5;
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 118,101,114,115,105,111,110,0 } };
S_game_rows_At t_7 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_6));
int32_t t_8 = f__whole_graph_on_card(v0, t_7);
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 100,111,109,97,105,110,0 } };
S_game_rows_At t_11 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_10));
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
tn_str * t_13 = f_word_game_rows(v0, t_11, ((tn_str *)&s_12));
static const struct { int32_t len; char d[9]; } s_14 = { 8, { 112,97,114,116,105,99,108,101,0 } };
t_9 = ((uint8_t)!tn_streq(t_13, ((tn_str *)&s_14)));
}
if (t_9) {
static const struct { int32_t len; char d[59]; } s_15 = { 58, { 71,80,85,32,109,97,116,101,114,105,97,108,32,110,101,101,100,115,32,97,32,112,97,114,116,105,99,108,101,45,100,111,109,97,105,110,32,115,104,97,100,101,114,71,114,97,112,104,32,118,101,114,115,105,111,110,32,49,0 } };
return ((tn_str *)&s_15);
}
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 110,111,100,101,115,0 } };
S_game_rows_At t_17 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_16));
v6 = t_17;
int32_t t_18;
int32_t t_19 = f_kind_of_game_rows(v0, v6);
uint8_t t_20 = (t_19 == 4);
switch (t_20) {
case INT64_C(1):
{
tn_arr * t_21 = v0->f2;
int32_t t_22 = v6.f0;
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16827547895, t_23, t_21->len);
int32_t t_24 = ((S_game_data_TextSpot *)t_21->p)[t_23].f3;
t_18 = t_24;
break;
}
default: {
t_18 = 0;
break;
}
}
v7 = t_18;
uint8_t t_25 = (v7 == 0);
if (!t_25) {
t_25 = (v7 > 32);
}
if (t_25) {
static const struct { int32_t len; char d[54]; } s_26 = { 53, { 71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,32,115,117,112,112,111,114,116,115,32,49,46,46,51,50,32,112,117,114,101,32,102,114,97,103,109,101,110,116,32,110,111,100,101,115,0 } };
return ((tn_str *)&s_26);
}
static const struct { int32_t len; char d[8]; } s_27 = { 7, { 111,117,116,112,117,116,115,0 } };
S_game_rows_At t_28 = f_value_of_game_rows(v0, v4, ((tn_str *)&s_27));
v8 = t_28;
int32_t t_29 = f_kind_of_game_rows(v0, v8);
uint8_t t_30 = (t_29 != 5);
if (!t_30) {
tn_arr * t_31 = v0->f2;
int32_t t_32 = v8.f0;
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16827547898, t_33, t_31->len);
int32_t t_34 = ((S_game_data_TextSpot *)t_31->p)[t_33].f3;
t_30 = (t_34 != 1);
}
uint8_t t_35 = t_30;
if (!t_35) {
static const struct { int32_t len; char d[6]; } s_36 = { 5, { 99,111,108,111,114,0 } };
S_game_rows_At t_37 = f_value_of_game_rows(v0, v8, ((tn_str *)&s_36));
int32_t t_38 = f_kind_of_game_rows(v0, t_37);
t_35 = (t_38 != 3);
}
if (t_35) {
static const struct { int32_t len; char d[53]; } s_39 = { 52, { 71,80,85,32,109,97,116,101,114,105,97,108,32,115,117,112,112,111,114,116,115,32,111,110,108,121,32,116,104,101,32,102,114,97,103,109,101,110,116,32,99,111,108,111,114,32,111,117,116,112,117,116,0 } };
return ((tn_str *)&s_39);
}
tn_arr * t_40 = f_list_of_game_rows(v0, v6);
tn_arr * t_41 = t_40;
int32_t t_42 = t_41->len;
char *m_43 = tn_mark();
int64_t dr_44 = tn_del_in();
for (int64_t it_41 = 0; it_41 < t_42; it_41++) { tn_release(m_43); tn_del_round(dr_44);
v9 = ((S_game_rows_At *)t_41->p)[it_41];
static const struct { int32_t len; char d[3]; } s_45 = { 2, { 111,112,0 } };
S_game_rows_At t_46 = f_value_of_game_rows(v0, v9, ((tn_str *)&s_45));
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
tn_str * t_48 = f_word_game_rows(v0, t_46, ((tn_str *)&s_47));
v10 = t_48;
static const struct { int32_t len; char d[1]; } s_49 = { 0, { 0 } };
uint8_t t_50 = ((uint8_t)tn_streq(v10, ((tn_str *)&s_49)));
if (!t_50) {
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 32,0 } };
uint8_t t_52 = tn_find(v10, ((tn_str *)&s_51)) >= 0;
t_50 = t_52;
}
uint8_t t_53 = t_50;
if (!t_53) {
static const struct { int32_t len; char d[195]; } s_54 = { 194, { 32,99,111,110,115,116,97,110,116,32,112,97,114,97,109,101,116,101,114,32,105,110,112,117,116,32,117,118,32,116,101,120,116,117,114,101,32,118,101,114,116,101,120,67,111,108,111,114,32,112,97,114,116,105,99,108,101,65,103,101,32,112,97,114,116,105,99,108,101,76,105,102,101,116,105,109,101,32,112,97,114,116,105,99,108,101,65,103,101,48,49,32,112,97,114,116,105,99,108,101,82,97,110,100,111,109,32,97,100,100,32,115,117,98,116,114,97,99,116,32,109,117,108,116,105,112,108,121,32,109,105,110,32,109,97,120,32,99,108,97,109,112,32,111,110,101,77,105,110,117,115,32,109,105,120,32,114,101,100,32,103,114,101,101,110,32,98,108,117,101,32,97,108,112,104,97,32,99,111,109,98,105,110,101,32,115,101,116,65,108,112,104,97,32,0 } };
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 32,0 } };
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 32,0 } };
tn_str * t_57 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_55), v10, ((tn_str *)&s_56) }, 3);
uint8_t t_58 = tn_find(((tn_str *)&s_54), t_57) >= 0;
t_53 = (!t_58);
}
if (t_53) {
static const struct { int32_t len; char d[43]; } s_59 = { 42, { 71,80,85,32,109,97,116,101,114,105,97,108,32,100,111,101,115,32,110,111,116,32,115,117,112,112,111,114,116,32,103,114,97,112,104,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 39,0 } };
tn_str * t_61 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), v10, ((tn_str *)&s_60) }, 3);
tn_str * t_62 = t_61;
tn_del_out(dr_44);
return t_62;
}
static const struct { int32_t len; char d[15]; } s_63 = { 14, { 112,97,114,116,105,99,108,101,82,97,110,100,111,109,0 } };
uint8_t t_64 = ((uint8_t)tn_streq(v10, ((tn_str *)&s_63)));
if (t_64) {
int32_t t_65 = f_kind_of_game_rows(v0, v5);
t_64 = (t_65 == 0);
}
if (t_64) {
static const struct { int32_t len; char d[68]; } s_66 = { 67, { 71,80,85,32,109,97,116,101,114,105,97,108,32,110,101,101,100,115,32,101,120,112,108,105,99,105,116,32,103,114,97,112,104,73,110,112,117,116,115,32,102,111,114,32,116,104,101,32,112,97,114,116,105,99,108,101,82,97,110,100,111,109,32,108,97,110,101,0 } };
tn_str * t_67 = ((tn_str *)&s_66);
tn_del_out(dr_44);
return t_67;
}
}
tn_release(m_43); tn_del_round(dr_44);
 tn_del_out(dr_44);
tn_arr * t_68 = tn_del_arr_new(0, 4, 4, 5181, 16827547906);
((int32_t *)t_68->p)[0] = 0;
((int32_t *)t_68->p)[1] = 1;
((int32_t *)t_68->p)[2] = 3;
((int32_t *)t_68->p)[3] = 3;
v11 = t_68;
int64_t l_69 = v2->len; void *d_69 = (void *)v2->p;
int64_t l_70 = v11->len; void *d_70 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_69) && tn_fits(INT64_C(0), 0, 4, l_70), 1), 1, 1.0)) {
for (v12 = 0; v12 < 4; v12++) {
int64_t t_71 = (int64_t)v12;
int32_t t_72 = ((int32_t *)d_70)[(int64_t)v12];
((int32_t *)d_69)[t_71] = t_72;
}
} else {
for (v12 = 0; v12 < 4; v12++) {
int64_t t_73 = (int64_t)v12;
int64_t t_74 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_70, 0)) tn_panic(1, 16827547907, t_74, l_70);
int32_t t_75 = ((int32_t *)d_70)[t_74];
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_69, 0)) tn_panic(1, 16827547907, t_73, l_69);
((int32_t *)d_69)[t_73] = t_75;
}

}

int32_t t_76 = f_kind_of_game_rows(v0, v5);
if ((t_76 == 0)) {
static const struct { int32_t len; char d[1]; } s_77 = { 0, { 0 } };
return ((tn_str *)&s_77);
}
tn_arr * t_78;
int32_t t_79 = f_kind_of_game_rows(v0, v5);
uint8_t t_80 = (t_79 == 4);
switch (t_80) {
case INT64_C(1):
{
tn_arr * t_81 = f_list_of_game_rows(v0, v5);
t_78 = t_81;
break;
}
default: {
tn_arr * t_82 = tn_arr_new(0, sizeof(S_game_rows_At), 16827547909);
t_78 = t_82;
break;
}
}
v13 = t_78;
int32_t t_83 = v13->len;
if ((t_83 != 4)) {
static const struct { int32_t len; char d[62]; } s_84 = { 61, { 71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,73,110,112,117,116,115,32,114,101,113,117,105,114,101,115,32,101,120,97,99,116,108,121,32,102,111,117,114,32,115,111,117,114,99,101,32,115,116,114,105,110,103,115,0 } };
return ((tn_str *)&s_84);
}
int64_t l_85 = v13->len; void *d_85 = (void *)v13->p;
int64_t l_86 = v2->len; void *d_86 = (void *)v2->p;
char *m_87 = tn_mark();
int64_t dr_88 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_85) && tn_fits(INT64_C(0), 0, 4, l_86), 1), 1, 1.0)) {
for (v14 = 0; v14 < 4; v14++) { tn_release(m_87); tn_del_round(dr_88);
S_game_rows_At t_89 = ((S_game_rows_At *)d_85)[(int64_t)v14];
int32_t t_90 = f_kind_of_game_rows(v0, t_89);
if ((t_90 != 3)) {
static const struct { int32_t len; char d[37]; } s_91 = { 36, { 71,80,85,32,109,97,116,101,114,105,97,108,32,115,111,117,114,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_92 = ((tn_str *)&s_91);
tn_del_out(dr_88);
return t_92;
}
int64_t t_93 = (int64_t)v14;
int32_t t_94 = ((S_game_rows_At *)d_85)[t_93].f0;
tn_str * t_95 = f_text_of_game_rows(v0, t_94);
v15 = t_95;
int64_t t_96 = (int64_t)v14;
int32_t t_97 = f__source_graph_on_card(v15);
((int32_t *)d_86)[t_96] = t_97;
int32_t t_98 = ((int32_t *)d_86)[(int64_t)v14];
uint8_t t_99 = (t_98 == 2);
if (t_99) {
t_99 = (!v1);
}
if (t_99) {
static const struct { int32_t len; char d[59]; } s_100 = { 58, { 115,116,97,98,108,101,32,112,97,114,116,105,99,108,101,32,114,97,110,100,111,109,32,115,111,117,114,99,101,32,105,115,32,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,32,105,110,32,71,80,85,32,86,77,0 } };
tn_str * t_101 = ((tn_str *)&s_100);
tn_del_out(dr_88);
return t_101;
}
int32_t t_102 = ((int32_t *)d_86)[(int64_t)v14];
if ((t_102 < 0)) {
static const struct { int32_t len; char d[39]; } s_103 = { 38, { 117,110,115,117,112,112,111,114,116,101,100,32,71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,32,105,110,112,117,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_104 = { 1, { 39,0 } };
tn_str * t_105 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_103), v15, ((tn_str *)&s_104) }, 3);
tn_str * t_106 = t_105;
tn_del_out(dr_88);
return t_106;
}
}
} else {
for (v14 = 0; v14 < 4; v14++) { tn_release(m_87); tn_del_round(dr_88);
int64_t t_107 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_85, 0)) tn_panic(1, 16827547912, t_107, l_85);
S_game_rows_At t_108 = ((S_game_rows_At *)d_85)[t_107];
int32_t t_109 = f_kind_of_game_rows(v0, t_108);
if ((t_109 != 3)) {
static const struct { int32_t len; char d[37]; } s_110 = { 36, { 71,80,85,32,109,97,116,101,114,105,97,108,32,115,111,117,114,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_111 = ((tn_str *)&s_110);
tn_del_out(dr_88);
return t_111;
}
int64_t t_112 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)l_85, 0)) tn_panic(1, 16827547913, t_112, l_85);
int32_t t_113 = ((S_game_rows_At *)d_85)[t_112].f0;
tn_str * t_114 = f_text_of_game_rows(v0, t_113);
v15 = t_114;
int64_t t_115 = (int64_t)v14;
int32_t t_116 = f__source_graph_on_card(v15);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)l_86, 0)) tn_panic(1, 16827547914, t_115, l_86);
((int32_t *)d_86)[t_115] = t_116;
int64_t t_117 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_86, 0)) tn_panic(1, 16827547915, t_117, l_86);
int32_t t_118 = ((int32_t *)d_86)[t_117];
uint8_t t_119 = (t_118 == 2);
if (t_119) {
t_119 = (!v1);
}
if (t_119) {
static const struct { int32_t len; char d[59]; } s_120 = { 58, { 115,116,97,98,108,101,32,112,97,114,116,105,99,108,101,32,114,97,110,100,111,109,32,115,111,117,114,99,101,32,105,115,32,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,32,105,110,32,71,80,85,32,86,77,0 } };
tn_str * t_121 = ((tn_str *)&s_120);
tn_del_out(dr_88);
return t_121;
}
int64_t t_122 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_86, 0)) tn_panic(1, 16827547916, t_122, l_86);
int32_t t_123 = ((int32_t *)d_86)[t_122];
if ((t_123 < 0)) {
static const struct { int32_t len; char d[39]; } s_124 = { 38, { 117,110,115,117,112,112,111,114,116,101,100,32,71,80,85,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,32,105,110,112,117,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_125 = { 1, { 39,0 } };
tn_str * t_126 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_124), v15, ((tn_str *)&s_125) }, 3);
tn_str * t_127 = t_126;
tn_del_out(dr_88);
return t_127;
}
}
tn_release(m_87); tn_del_round(dr_88);
}
 tn_del_out(dr_88);
static const struct { int32_t len; char d[1]; } s_128 = { 0, { 0 } };
return ((tn_str *)&s_128);
}
static inline int32_t f__whole_graph_on_card(S_game_rows_Doc * v0, S_game_rows_At v1) {
double v2;
double t_1 = f_number_game_rows(v0, v1);
v2 = t_1;
int32_t t_2;
double t_3 = fabs(v2);
uint8_t t_4 = (t_3 < (2000000000.0));
switch (t_4) {
case INT64_C(1):
{
int32_t t_5 = tn_f2i32(v2);
t_2 = t_5;
break;
}
default: {
t_2 = 0;
break;
}
}
return t_2;
}
static inline int32_t f_choice_graph_on_card(int32_t v0, uint8_t v1, uint8_t v2, uint8_t v3) {
int32_t v4;
uint8_t t_1 = v1;
if (t_1) {
t_1 = (v0 == 1);
}
if (t_1) {
return (-1);
}
int32_t t_2;
uint8_t t_3 = v1;
switch (t_3) {
case INT64_C(1):
{
t_2 = 3;
break;
}
default: {
t_2 = v0;
break;
}
}
v4 = t_2;
uint8_t t_4 = (!v2);
if (!t_4) {
t_4 = v3;
}
if (t_4) {
return v4;
}
int32_t t_5;
uint8_t t_6 = (v4 == 3);
switch (t_6) {
case INT64_C(1):
{
t_5 = (-2);
break;
}
default: {
t_5 = 1;
break;
}
}
return t_5;
}
static inline tn_str * f_choice_fault_graph_on_card(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 == (-1));
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[33]; } s_3 = { 32, { 86,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,115,32,114,101,113,117,105,114,101,32,71,80,85,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[80]; } s_4 = { 79, { 114,117,110,116,105,109,101,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,115,32,110,101,101,100,32,97,110,32,101,110,97,98,108,101,100,32,71,80,85,32,86,77,32,112,114,111,103,114,97,109,59,32,82,101,113,117,105,114,101,71,112,117,32,114,101,106,101,99,116,101,100,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
return t_1;
}
static tn_str * f__six_graph_on_card(float v0) {
tn_str * t_1;
uint8_t t_2 = (v0 == (0.0f));
if (t_2) {
t_2 = ((uint8_t)tn_lt_f32(((1.0f) / v0), (0.0f)));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 45,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
t_1 = ((tn_str *)&s_5);
break;
}
}
tn_str * t_6 = f_decimal_amounts(((double)v0), 6);
tn_str * t_7 = tn_concat(t_1, t_6);
return t_7;
}
static tn_str * f_card_name_graph_on_card(tn_str * v0, tn_str * v1, tn_arr * v2, uint8_t v3, tn_arr * v4, int32_t v5, int64_t v6) {
tn_str * v7;
int64_t v8;
int32_t v9;
int own7 = 0;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 83,80,70,82,49,124,0 } };
v7 = ((tn_str *)&s_1);
own7 = 0;
tn_arr * t_2 = v2;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) {
v8 = ((int64_t *)t_2->p)[it_2];
_Alignas(8) char b_4[72];
tn_str * t_5 = tn_str_int_at(b_4, v8);
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 124,0 } };
v7 = tn_append(v7, own7, t_5); own7 = 1;
v7 = tn_append(v7, own7, ((tn_str *)&s_6)); own7 = 1;
}


static const struct { int32_t len; char d[2]; } s_7 = { 1, { 10,0 } };
v7 = tn_append(v7, own7, v0); own7 = 1;
v7 = tn_append(v7, own7, ((tn_str *)&s_7)); own7 = 1;
v7 = tn_append(v7, own7, v1); own7 = 1;
if (v3) {
static const struct { int32_t len; char d[20]; } s_8 = { 19, { 10,97,108,108,111,99,97,116,111,114,61,111,119,110,101,100,45,118,50,0 } };
v7 = tn_append(v7, own7, ((tn_str *)&s_8)); own7 = 1;
}
int32_t t_9 = v4->len;
if ((t_9 > 0)) {
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 10,118,111,108,117,109,101,61,0 } };
int32_t t_11 = v4->len;
int64_t a_12 = 0, n_12 = tn_range_len(a_12, t_11, 16827547956);
#if __SIZEOF_POINTER__ == 8
tn_arr *t_12 = tn_arr_new(n_12, 8, 16827547956);
#else
tn_arr *t_12 = tn_arr_new(n_12, 4, 16827547956);
#endif
tn_str * *o_12 = t_12->p;
struct c_mesh_reduce_946 c_mesh_reduce_946 = { a_12, o_12, v5, v4 };
if (tn_par(w_mesh_reduce_852, &c_mesh_reduce_946, sizeof c_mesh_reduce_946, n_12, 0, 2)) {
} else {
for (int64_t i_12 = 0; i_12 < n_12; i_12++) {
v9 = a_12 + i_12;
tn_str * t_13;
uint8_t t_14 = (((v5 >> (v9 & 31)) & 1) != 0);
switch (t_14) {
case INT64_C(1):
{
int64_t t_15 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16827547956, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
int64_t t_17 = tn_f2i(t_16);
tn_str * t_18 = tn_str_int(t_17);
t_13 = t_18;
break;
}
default: {
int64_t t_19 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 16827547956, t_19, v4->len);
float t_20 = ((float *)v4->p)[t_19];
tn_str * t_21 = f__six_graph_on_card(t_20);
t_13 = t_21;
break;
}
}
o_12[i_12] = t_13;
}
}
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_join(t_12, ((tn_str *)&s_22));
v7 = tn_append(v7, own7, ((tn_str *)&s_10)); own7 = 1;
v7 = tn_append(v7, own7, t_23); own7 = 1;
}
if ((v6 >= INT64_C(0))) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 10,83,80,86,84,61,0 } };
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v6);
v7 = tn_append(v7, own7, ((tn_str *)&s_24)); own7 = 1;
v7 = tn_append(v7, own7, t_26); own7 = 1;
}
own7 = 0;
return v7;
}
static inline S_graph_on_card_Sums f__add_graph_on_card(S_graph_on_card_Sums v0, tn_arr * v1) {
uint64_t v2;
uint64_t v3;
int32_t v4;
uint64_t t_1 = v0.f0;
v2 = t_1;
uint64_t t_2 = v0.f1;
v3 = t_2;
tn_arr * t_3 = v1;
int32_t t_4 = t_3->len;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) {
v4 = ((tn_u8 *)t_3->p)[it_3];
if (1) {
v2 = ((v2 ^ ((uint64_t)((int64_t)v4))) * UINT64_C(1099511628211));
v3 = ((v3 ^ ((uint64_t)((int64_t)v4))) * UINT64_C(14029467366897019727));
}
}


return ((S_graph_on_card_Sums){ .f0 = v2, .f1 = v3 });
}
static tn_str * f_fingerprint(tn_str * v0, tn_arr * v1) {
S_graph_on_card_Sums v2;
tn_arr * t_1 = f_bytes_of_game_data(v0);
S_graph_on_card_Sums t_2 = f__add_graph_on_card(((S_graph_on_card_Sums){ .f0 = UINT64_C(14695981039346656037), .f1 = UINT64_C(7809847782465536322) }), t_1);
S_graph_on_card_Sums t_3 = f__add_graph_on_card(t_2, v1);
v2 = t_3;
static const struct { int32_t len; char d[19]; } s_4 = { 18, { 83,80,70,82,49,45,102,105,110,103,101,114,112,114,105,110,116,124,0 } };
uint64_t t_5 = v2.f0;
tn_str * t_6 = tn_str_u64(t_5);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 124,0 } };
uint64_t t_8 = v2.f1;
tn_str * t_9 = tn_str_u64(t_8);
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_6, ((tn_str *)&s_7), t_9 }, 4);
return t_10;
}
static inline void * f__float_at_graph_play(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_graph_play(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void f__bring_graph_play(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline S_graph_play_Play * f_play_graph_play(void * v0) {
tn_arr * t_1 = tn_del_arr_fill(6, &(int64_t){ INT64_C(0) }, 8, 5185, 16844324967);
tn_arr * t_2 = tn_del_arr_fill(8, &(float){ (0.0f) }, 4, 5184, 16844324967);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(0, 8, 16844324967);
#else
tn_arr * t_3 = tn_arr_new(0, 4, 16844324967);
#endif
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 5181, 16844324967);
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 5184, 16844324967);
tn_arr * t_6 = tn_del_arr_new(0, 0, 4, 5184, 16844324967);
tn_arr * t_7 = tn_del_arr_new(0, 3, 4, 5181, 16844324967);
((int32_t *)t_7->p)[0] = 0;
((int32_t *)t_7->p)[1] = 0;
((int32_t *)t_7->p)[2] = 0;
tn_arr * t_8 = tn_del_arr_new(0, 0, 8, 5185, 16844324967);
tn_arr * t_9 = tn_del_arr_new(0, 1, 4, 5181, 16844324967);
((int32_t *)t_9->p)[0] = 0;
tn_arr * t_10 = tn_del_arr_new(0, 1, 4, 5181, 16844324967);
((int32_t *)t_10->p)[0] = 0;
S_graph_play_Play * t_11 = tn_alloc(sizeof(S_graph_play_Play));
t_11->f0 = v0;
t_11->f1 = t_1;
t_11->f2 = INT64_C(-1);
t_11->f3 = t_2;
t_11->f4 = t_3;
t_11->f5 = t_4;
t_11->f6 = t_5;
t_11->f7 = t_6;
t_11->f8 = t_7;
t_11->f9 = t_8;
t_11->f10 = t_9;
t_11->f11 = t_10;
return t_11;
}
static inline int64_t f__ask_graph_play(S_graph_play_Play * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, v1, v2, v3);
return t_2;
}
static void f__say_graph_play(S_graph_play_Play * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 1, 8, 5185, 16844324972);
((int64_t *)t_3->p)[0] = INT64_C(0);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f__refuse_graph_play(S_graph_play_Play * v0, tn_str * v1) {
f__say_graph_play(v0, v1);
return INT64_C(0);
}
static void f__keep_graph_play(S_graph_play_Play * v0, int64_t v1) {
int64_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844324982, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4 = v0->f11;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16844324983, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
if ((t_6 >= 65536)) {
tn_arr * t_7 = v0->f9;
tn_arr * t_8 = v0->f10;
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16844324984, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16844324984, t_11, t_7->len);
int64_t t_12 = ((int64_t *)t_7->p)[t_11];
int64_t t_13 = f__ask_graph_play(v0, 12, v2, t_12);
tn_arr * t_14 = v0->f9;
tn_arr * t_15 = v0->f10;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16844324985, t_16, t_15->len);
int32_t t_17 = ((int32_t *)t_15->p)[t_16];
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16844324985, t_18, t_14->len);
((int64_t *)t_14->p)[t_18] = v1;
tn_arr * t_19 = v0->f10;
int64_t t_20 = (int64_t)0;
tn_arr * t_21 = v0->f10;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16844324986, t_22, t_21->len);
int32_t t_23 = ((int32_t *)t_21->p)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 16844324986, 0, 0);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16844324986, t_20, t_19->len);
((int32_t *)t_19->p)[t_20] = (t_24 % 65536);
return;
}
tn_arr * t_25 = v0->f11;
int64_t t_26 = (int64_t)0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16844324989, t_26, t_25->len);
int32_t t_27 = ((int32_t *)t_25->p)[t_26];
tn_arr * t_28 = v0->f9;
int32_t t_29 = t_28->len;
if ((t_27 < t_29)) {
tn_arr * t_30 = v0->f9;
tn_arr * t_31 = v0->f11;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16844324989, t_32, t_31->len);
int32_t t_33 = ((int32_t *)t_31->p)[t_32];
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16844324989, t_34, t_30->len);
((int64_t *)t_30->p)[t_34] = v1;
} else {
tn_arr * t_35 = v0->f9;
tn_del_alive(t_35, 0, 16844324989);
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow_in(t_35, 8, ks);
((int64_t *)t_35->p)[t_35->len++] = v1;
}
tn_arr * t_36 = v0->f11;
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16844324990, t_37, t_36->len);
int32_t t_38 = ((int32_t *)t_36->p)[t_37];
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 16844324990, 0, 0);
((int32_t *)t_36->p)[t_37] = t_39;
}
static void f__forget_graph_play(S_graph_play_Play * v0, uint8_t v1) {
int32_t v2;
if (v1) {
tn_arr * t_1 = v0->f11;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844324994, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
int32_t t_4 = t_3;
{
for (v2 = 0; v2 < t_4; v2++) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16844324994, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
tn_arr * t_8 = v0->f9;
tn_arr * t_9 = v0->f10;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16844324994, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v2, &t_12), 0)) tn_panic(217, 16844324994, 0, 0);
int64_t t_13 = (int64_t)(t_12 % 65536);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16844324994, t_13, t_8->len);
int64_t t_14 = ((int64_t *)t_8->p)[t_13];
int64_t t_15 = f__ask_graph_play(v0, 12, t_7, t_14);
}

}

}
tn_arr * t_16 = v0->f11;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16844324995, t_17, t_16->len);
((int32_t *)t_16->p)[t_17] = 0;
tn_arr * t_18 = v0->f10;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16844324996, t_19, t_18->len);
((int32_t *)t_18->p)[t_19] = 0;
}
static void f_end_graph_play(S_graph_play_Play * v0) {
int32_t v1;
int32_t v2;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325000, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
f__forget_graph_play(v0, (t_3 == INT64_C(3)));
tn_arr *r_4 = v0->f3; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 8, l_4), 1), 1, 1.0)) {
for (v1 = 0; v1 < 8; v1++) {
int64_t t_5 = (int64_t)v1;
((float *)d_4)[t_5] = (0.0f);
}
} else {
for (v1 = 0; v1 < 8; v1++) {
tn_arr * t_6 = v0->f3;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16844325001, t_7, t_6->len);
((float *)t_6->p)[t_7] = (0.0f);
}

}

for (;;) {
tn_arr * t_8 = v0->f4;
int32_t t_9 = t_8->len;
if (!(t_9 > 0)) break;
tn_arr * t_10 = v0->f4;
if (__builtin_expect(t_10->len == 0, 0)) tn_panic(4, 16844325002, 0, 0);
S_graph_play_Named * t_11 = ((S_graph_play_Named * *)t_10->p)[--t_10->len];
}


for (;;) {
tn_arr * t_12 = v0->f5;
int32_t t_13 = t_12->len;
if (!(t_13 > 0)) break;
tn_arr * t_14 = v0->f5;
if (__builtin_expect(t_14->len == 0, 0)) tn_panic(4, 16844325003, 0, 0);
int32_t t_15 = ((int32_t *)t_14->p)[--t_14->len];
}


for (;;) {
tn_arr * t_16 = v0->f6;
int32_t t_17 = t_16->len;
if (!(t_17 > 0)) break;
tn_arr * t_18 = v0->f6;
if (__builtin_expect(t_18->len == 0, 0)) tn_panic(4, 16844325004, 0, 0);
float t_19 = ((float *)t_18->p)[--t_18->len];
}


for (;;) {
tn_arr * t_20 = v0->f7;
int32_t t_21 = t_20->len;
if (!(t_21 > 0)) break;
tn_arr * t_22 = v0->f7;
if (__builtin_expect(t_22->len == 0, 0)) tn_panic(4, 16844325005, 0, 0);
float t_23 = ((float *)t_22->p)[--t_22->len];
}


tn_arr *r_24 = v0->f1; int64_t l_24 = r_24 ? r_24->len : 0; void *d_24 = r_24 ? r_24->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 6, l_24), 1), 1, 1.0)) {
for (v2 = 0; v2 < 6; v2++) {
int64_t t_25 = (int64_t)v2;
((int64_t *)d_24)[t_25] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 6; v2++) {
tn_arr * t_26 = v0->f1;
int64_t t_27 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16844325006, t_27, t_26->len);
((int64_t *)t_26->p)[t_27] = INT64_C(0);
}

}

int64_t t_28 = f__ask_graph_play(v0, 6, INT64_C(1), INT64_C(0));
int64_t t_29 = f__ask_graph_play(v0, 7, INT64_C(1), INT64_C(0));
v0->f2 = INT64_C(-1);
}
static inline int64_t f__begin_graph_play(S_graph_play_Play * v0, int32_t v1) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325013, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = ((int64_t)v1);
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16844325014, t_4, t_3->len);
((int64_t *)t_3->p)[t_4] = INT64_C(1);
return INT64_C(1);
}
static inline int64_t f_start_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2) {
if ((v1 == 1)) {
static const struct { int32_t len; char d[24]; } s_1 = { 23, { 67,80,85,32,101,120,112,108,105,99,105,116,108,121,32,115,101,108,101,99,116,101,100,0 } };
f__say_graph_play(v0, ((tn_str *)&s_1));
} else {
if (((v2 & 1) == 0)) {
int64_t t_2 = f__ask_graph_play(v0, 2, INT64_C(0), INT64_C(0));
} else {
uint8_t t_3 = ((v2 & 2) == 0);
if (!t_3) {
int64_t t_4 = f__ask_graph_play(v0, 5, INT64_C(0), INT64_C(0));
t_3 = (t_4 == INT64_C(0));
}
if (t_3) {
static const struct { int32_t len; char d[55]; } s_5 = { 54, { 71,80,85,32,99,111,109,112,117,116,101,32,117,110,97,118,97,105,108,97,98,108,101,32,111,114,32,71,80,85,32,113,117,97,108,105,116,121,32,105,115,32,98,101,108,111,119,32,77,101,100,105,117,109,0 } };
f__say_graph_play(v0, ((tn_str *)&s_5));
} else {
int64_t t_6 = f__ask_graph_play(v0, 6, INT64_C(0), INT64_C(0));
uint8_t t_7 = (t_6 != INT64_C(0));
if (t_7) {
int64_t t_8 = f__ask_graph_play(v0, 6, INT64_C(4), INT64_C(0));
t_7 = (t_8 != INT64_C(0));
}
if (t_7) {
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)2;
int64_t t_11 = f__ask_graph_play(v0, 6, INT64_C(2), INT64_C(0));
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16844325029, t_10, t_9->len);
((int64_t *)t_9->p)[t_10] = t_11;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_12));
int64_t t_13 = f__begin_graph_play(v0, 2);
return t_13;
}
static const struct { int32_t len; char d[38]; } s_14 = { 37, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,105,110,105,116,105,97,108,105,122,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
f__say_graph_play(v0, ((tn_str *)&s_14));
int64_t t_15 = f__ask_graph_play(v0, 3, INT64_C(1), INT64_C(0));
int64_t t_16 = f__ask_graph_play(v0, 6, INT64_C(1), INT64_C(0));
}
}
}
uint8_t t_17 = (v1 == 3);
if (!t_17) {
t_17 = ((v2 & 4) != 0);
}
if (t_17) {
return INT64_C(0);
}
int64_t t_18 = f__ask_graph_play(v0, 7, INT64_C(0), INT64_C(0));
if ((t_18 == INT64_C(0))) {
static const struct { int32_t len; char d[29]; } s_19 = { 28, { 59,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,58,58,105,110,105,116,58,32,0 } };
f__add_graph_play(v0, ((tn_str *)&s_19));
int64_t t_20 = f__ask_graph_play(v0, 4, INT64_C(0), INT64_C(0));
return INT64_C(0);
}
int64_t t_21 = f__ask_graph_play(v0, 7, INT64_C(7), INT64_C(0));
v0->f2 = t_21;
int64_t t_22 = v0->f2;
if ((t_22 < INT64_C(0))) {
static const struct { int32_t len; char d[46]; } s_23 = { 45, { 59,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,32,114,101,106,101,99,116,101,100,32,99,111,109,112,105,108,101,100,32,101,102,102,101,99,116,0 } };
f__add_graph_play(v0, ((tn_str *)&s_23));
int64_t t_24 = f__ask_graph_play(v0, 7, INT64_C(1), INT64_C(0));
return INT64_C(0);
}
int64_t t_25 = f__begin_graph_play(v0, 1);
return t_25;
}
static void f__add_graph_play(S_graph_play_Play * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 1, 8, 5185, 16844325053);
((int64_t *)t_3->p)[0] = INT64_C(0);
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 1, INT64_C(0), t_3, t_4, INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f_start_shared(S_graph_play_Play * v0, int32_t v1) {
if ((v1 == 3)) {
static const struct { int32_t len; char d[107]; } s_1 = { 106, { 115,104,97,114,101,100,32,99,114,111,115,115,45,105,110,115,116,97,110,99,101,32,98,97,116,99,104,105,110,103,32,99,117,114,114,101,110,116,108,121,32,117,115,101,115,32,116,104,101,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,59,32,82,101,113,117,105,114,101,71,112,117,32,99,97,110,110,111,116,32,115,105,108,101,110,116,108,121,32,102,97,108,108,32,98,97,99,107,0 } };
int64_t t_2 = f__refuse_graph_play(v0, ((tn_str *)&s_1));
return t_2;
}
int64_t t_3 = f__ask_graph_play(v0, 8, INT64_C(0), INT64_C(0));
if ((t_3 == INT64_C(0))) {
static const struct { int32_t len; char d[47]; } s_4 = { 46, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,66,97,116,99,104,87,111,114,108,100,32,105,115,32,110,111,116,32,105,110,105,116,105,97,108,105,122,101,100,0 } };
int64_t t_5 = f__refuse_graph_play(v0, ((tn_str *)&s_4));
return t_5;
}
int64_t t_6 = f__ask_graph_play(v0, 8, INT64_C(1), INT64_C(0));
v0->f2 = t_6;
int64_t t_7;
int64_t t_8 = v0->f2;
uint8_t t_9 = (t_8 < INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
t_7 = INT64_C(0);
break;
}
default: {
int64_t t_10 = f__begin_graph_play(v0, 3);
t_7 = t_10;
break;
}
}
return t_7;
}
static inline int64_t f__bits_graph_play(float v0) {
int64_t t_1 = f_bits_gpu(v0);
return t_1;
}
static inline int64_t f_param(S_graph_play_Play * v0, int32_t v1, float v2, uint8_t v3) {
int64_t v4;
int64_t v5;
int32_t v6;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325067, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
t_4 = (v1 < 0);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v1 >= 8);
}
uint8_t t_6 = t_5;
if (!t_6) {
uint8_t t_7 = f_sound_particle_program(v2);
t_6 = (!t_7);
}
if (t_6) {
static const struct { int32_t len; char d[81]; } s_8 = { 80, { 83,112,101,99,116,114,97,70,88,32,112,101,114,45,115,111,117,114,99,101,32,86,77,32,112,97,114,97,109,101,116,101,114,115,32,110,101,101,100,32,97,110,32,105,110,105,116,105,97,108,105,122,101,100,32,114,117,110,116,105,109,101,32,97,110,100,32,102,105,110,105,116,101,32,115,99,97,108,97,114,0 } };
int64_t t_9 = f__refuse_graph_play(v0, ((tn_str *)&s_8));
return t_9;
}
int64_t t_10 = f__bits_graph_play(v2);
int64_t t_11;
uint8_t t_12 = v3;
switch (t_12) {
case INT64_C(1):
{
t_11 = INT64_C(256);
break;
}
default: {
t_11 = INT64_C(0);
break;
}
}
v4 = ((((int64_t)((uint64_t)t_10 << (32 & 63))) | t_11) | ((int64_t)((int64_t)v1)));
tn_arr * t_13 = v0->f1;
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16844325071, t_14, t_13->len);
int64_t t_15 = ((int64_t *)t_13->p)[t_14];
v5 = t_15;
if ((v5 == INT64_C(2))) {
int64_t t_16 = f__ask_graph_play(v0, 9, INT64_C(0), v4);
if ((t_16 == INT64_C(0))) {
static const struct { int32_t len; char d[52]; } s_17 = { 51, { 77,101,116,97,108,32,86,77,32,112,97,114,97,109,101,116,101,114,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,98,121,32,116,104,105,115,32,71,80,85,32,101,102,102,101,99,116,0 } };
int64_t t_18 = f__refuse_graph_play(v0, ((tn_str *)&s_17));
return t_18;
}
} else {
if (v3) {
tn_arr * t_19 = v0->f11;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16844325075, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int32_t t_22 = t_21;
{
for (v6 = 0; v6 < t_22; v6++) {
tn_arr * t_23 = v0->f9;
tn_arr * t_24 = v0->f10;
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16844325075, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, v6, &t_27), 0)) tn_panic(217, 16844325075, 0, 0);
int64_t t_28 = (int64_t)(t_27 % 65536);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16844325075, t_28, t_23->len);
int64_t t_29 = ((int64_t *)t_23->p)[t_28];
int64_t t_30 = f__ask_graph_play(v0, 13, (((int64_t)((uint64_t)t_29 << (2 & 63))) | v5), v4);
}

}

}
}
tn_arr * t_31 = v0->f3;
int64_t t_32 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16844325077, t_32, t_31->len);
((float *)t_31->p)[t_32] = v2;
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_33));
return INT64_C(1);
}
static inline int64_t f_named_graph_play(S_graph_play_Play * v0, tn_str * v1, float v2, uint8_t v3) {
S_graph_play_Named * v4;
tn_arr * t_1 = v0->f4;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v4 = ((S_graph_play_Named * *)t_2->p)[it_2];
tn_str * t_6 = v4->f0;
if (((uint8_t)!tn_streq(t_6, v1))) {
continue;
}
float t_7 = v4->f2;
float t_8 = v4->f3;
uint8_t t_9 = f_is_inside_graph_inputs(v2, t_7, t_8);
if ((!t_9)) {
static const struct { int32_t len; char d[44]; } s_10 = { 43, { 111,117,116,45,111,102,45,114,97,110,103,101,32,83,112,101,99,116,114,97,70,88,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
int64_t t_13 = f__refuse_graph_play(v0, t_12);
int64_t t_14 = t_13;
tn_del_out(dr_5);
return t_14;
}
int32_t t_15 = v4->f1;
int64_t t_16 = f_param(v0, t_15, v2, v3);
int64_t t_17 = t_16;
tn_del_out(dr_5);
return t_17;
}
tn_release(m_4); tn_del_round(dr_5);
 tn_del_out(dr_5);
static const struct { int32_t len; char d[39]; } s_18 = { 38, { 117,110,107,110,111,119,110,32,83,112,101,99,116,114,97,70,88,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 39,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), v1, ((tn_str *)&s_19) }, 3);
int64_t t_21 = f__refuse_graph_play(v0, t_20);
return t_21;
}
static inline uint8_t f__read_sources(S_graph_play_Play * v0, tn_arr * v1) {
int32_t v2;
int64_t v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f5;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v2 = 0; v2 < t_4; v2++) {
int64_t t_5 = f__ask_graph_play(v0, 10, ((int64_t)v2), INT64_C(0));
v3 = t_5;
tn_arr * t_6 = v0->f7;
int64_t t_7 = (int64_t)v2;
float t_8;
uint8_t t_9 = ((v3 >> (32 & 63)) != INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
float t_10 = f_number_gpu(v3);
t_8 = t_10;
break;
}
default: {
float t_11 = f_number_gpu(INT64_C(2143289344));
t_8 = t_11;
break;
}
}
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16844325095, t_7, t_6->len);
((float *)t_6->p)[t_7] = t_8;
}

}

tn_arr * t_12 = v0->f6;
tn_arr * t_13 = v0->f7;
tn_arr * t_14 = v0->f8;
int32_t t_15 = f_take_graph_inputs(t_12, t_13, v1, t_14);
v4 = t_15;
int64_t t_16 = 3;
int64_t t_17 = INT64_C(0) + t_16;
tn_arr *r_18 = v0->f1; int64_t l_18 = r_18 ? r_18->len : 0; void *d_18 = r_18 ? r_18->p : 0;
tn_arr *r_19 = v0->f8; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_17, 0, 3, l_18) && tn_fits(INT64_C(0), 0, 3, l_19), 1), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_20 = ((int64_t)3 + (int64_t)v5);
int32_t t_21 = ((int32_t *)d_19)[(int64_t)v5];
((int64_t *)d_18)[t_20] = ((int64_t)t_21);
}
} else {
for (v5 = 0; v5 < 3; v5++) {
tn_arr * t_22 = v0->f1;
int64_t t_23 = ((int64_t)3 + (int64_t)v5);
tn_arr * t_24 = v0->f8;
int64_t t_25 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16844325098, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16844325098, t_23, t_22->len);
((int64_t *)t_22->p)[t_23] = ((int64_t)t_26);
}

}

if ((v4 < 0)) {
uint8_t t_27 = 1;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
static const struct { int32_t len; char d[79]; } s_28 = { 78, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,114,101,113,117,105,114,101,100,32,112,114,111,118,105,100,101,114,47,99,104,97,110,110,101,108,32,111,114,32,118,97,108,117,101,32,117,110,97,118,97,105,108,97,98,108,101,32,102,111,114,32,39,0 } };
tn_arr * t_29 = v0->f4;
tn_arr * t_30 = v0->f5;
int64_t t_31 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16844325100, t_31, t_30->len);
int32_t t_32 = ((int32_t *)t_30->p)[t_31];
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16844325100, t_33, t_29->len);
S_graph_play_Named * t_34 = ((S_graph_play_Named * *)t_29->p)[t_33];
tn_str * t_35 = t_34->f0;
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 39,0 } };
tn_str * t_37 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), t_35, ((tn_str *)&s_36) }, 3);
f__say_graph_play(v0, t_37);
uint8_t t_38 = 0;
tn_release(mark); tn_del_out(dr_1); return t_38;
}
static inline uint8_t f__use_sources(S_graph_play_Play * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f5;
int32_t t_3 = t_2->len;
if ((t_3 == 0)) {
uint8_t t_4 = 1;
tn_release(mark); tn_del_out(dr_1); return t_4;
}
tn_arr * t_5 = v0->f3;
tn_arr * t_6 = tn_arr_slice(t_5, 0, (int64_t)8, 4, 5184, 16844325107);
v1 = t_6;
tn_arr * t_7 = v0->f3;
tn_arr * t_8 = tn_arr_slice(t_7, 0, (int64_t)8, 4, 5184, 16844325108);
v2 = t_8;
uint8_t t_9 = f__read_sources(v0, v2);
if ((!t_9)) {
uint8_t t_10 = 0;
tn_release(mark); tn_del_out(dr_1); return t_10;
}
tn_arr * t_11 = v0->f5;
int32_t t_12 = t_11->len;
int32_t t_13 = t_12;
int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
int64_t l_15 = v1->len; void *d_15 = (void *)v1->p;
char *m_16 = tn_mark();
int64_t dr_17 = tn_del_in();
{
for (v3 = 0; v3 < t_13; v3++) { tn_release(m_16); tn_del_round(dr_17);
tn_arr * t_18 = v0->f4;
tn_arr * t_19 = v0->f5;
int64_t t_20 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16844325111, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16844325111, t_22, t_18->len);
S_graph_play_Named * t_23 = ((S_graph_play_Named * *)t_18->p)[t_22];
int32_t t_24 = t_23->f1;
v4 = t_24;
int64_t t_25 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_14, 0)) tn_panic(1, 16844325112, t_25, l_14);
float t_26 = ((float *)d_14)[t_25];
int64_t t_27 = f_param(v0, v4, t_26, 0);
if ((t_27 != INT64_C(0))) {
continue;
}
int32_t t_28 = v3;
{
for (v5 = 0; v5 < t_28; v5++) {
tn_arr * t_29 = v0->f4;
tn_arr * t_30 = v0->f5;
int64_t t_31 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16844325114, t_31, t_30->len);
int32_t t_32 = ((int32_t *)t_30->p)[t_31];
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16844325114, t_33, t_29->len);
S_graph_play_Named * t_34 = ((S_graph_play_Named * *)t_29->p)[t_33];
int32_t t_35 = t_34->f1;
v6 = t_35;
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_15, 0)) tn_panic(1, 16844325115, t_36, l_15);
float t_37 = ((float *)d_15)[t_36];
int64_t t_38 = f_param(v0, v6, t_37, 0);
}

}

static const struct { int32_t len; char d[55]; } s_39 = { 54, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,98,97,99,107,101,110,100,32,114,101,106,101,99,116,101,100,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
tn_arr * t_40 = v0->f4;
tn_arr * t_41 = v0->f5;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16844325117, t_42, t_41->len);
int32_t t_43 = ((int32_t *)t_41->p)[t_42];
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16844325117, t_44, t_40->len);
S_graph_play_Named * t_45 = ((S_graph_play_Named * *)t_40->p)[t_44];
tn_str * t_46 = t_45->f0;
static const struct { int32_t len; char d[55]; } s_47 = { 54, { 39,58,32,77,101,116,97,108,32,86,77,32,112,97,114,97,109,101,116,101,114,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,98,121,32,116,104,105,115,32,71,80,85,32,101,102,102,101,99,116,0 } };
tn_str * t_48 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_39), t_46, ((tn_str *)&s_47) }, 3);
f__say_graph_play(v0, t_48);
uint8_t t_49 = 0;
tn_release(mark); tn_del_out(dr_1); return t_49;
}
tn_release(m_16); tn_del_round(dr_17);
}
 tn_del_out(dr_17);
uint8_t t_50 = 1;
tn_release(mark); tn_del_out(dr_1); return t_50;
}
static inline int64_t f_burst_graph_play(S_graph_play_Play * v0) {
uint8_t v1;
int32_t v2;
int64_t v3;
int64_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325124, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return INT64_C(0);
}
v1 = 0;
{
for (v2 = 0; v2 < 1; v2++) {
uint8_t t_4 = f__use_sources(v0);
v1 = t_4;
}

}

if ((!v1)) {
return INT64_C(0);
}
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16844325128, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
v3 = t_7;
if ((v3 == INT64_C(2))) {
int64_t t_8 = f__ask_graph_play(v0, 6, INT64_C(5), INT64_C(0));
return t_8;
}
void * t_9 = v0->f0;
int64_t t_10 = v0->f2;
tn_arr * t_11 = v0->f3;
void * t_12 = f__float_at_graph_play(t_11, INT64_C(0));
int64_t t_13 = f_data_at(t_9, 11, v3, t_10, t_12, (INT64_C(4) * INT64_C(8)));
v4 = t_13;
if ((v4 == INT64_C(0))) {
return INT64_C(0);
}
tn_ks = ks; tn_ksd = 0;
f__keep_graph_play(v0, v4);
return INT64_C(1);
}
static void f__own_graph_play(S_graph_play_Play * v0, int32_t v1, int32_t v2) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325140, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16844325140, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 == INT64_C(3));
}
if (t_4) {
return;
}
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16844325141, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
if ((t_10 == INT64_C(2))) {
int64_t t_11 = f__ask_graph_play(v0, 6, ((int64_t)v1), INT64_C(0));
} else {
int64_t t_12 = f__ask_graph_play(v0, 7, ((int64_t)v2), INT64_C(0));
}
}
static inline int64_t f__on_card_graph_play(S_graph_play_Play * v0, int32_t v1) {
int64_t v2;
int64_t t_1 = f__ask_graph_play(v0, 6, ((int64_t)v1), INT64_C(0));
v2 = t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)2;
int64_t t_4 = f__ask_graph_play(v0, 6, INT64_C(2), INT64_C(0));
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16844325146, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = t_4;
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)0;
int64_t t_7 = f__ask_graph_play(v0, 6, INT64_C(3), INT64_C(0));
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16844325147, t_6, t_5->len);
((int64_t *)t_5->p)[t_6] = t_7;
if ((v2 == INT64_C(0))) {
int64_t t_8 = f__ask_graph_play(v0, 3, INT64_C(0), INT64_C(0));
}
return v2;
}
static inline int64_t f_step_graph_play(S_graph_play_Play * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325153, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return INT64_C(0);
}
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16844325154, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if ((t_6 == INT64_C(2))) {
int64_t t_7 = f__on_card_graph_play(v0, 7);
return t_7;
}
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16844325155, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
if ((t_10 == INT64_C(1))) {
int64_t t_11 = f__ask_graph_play(v0, 7, INT64_C(3), INT64_C(0));
}
return INT64_C(1);
}
static inline uint8_t f__has_card(S_graph_play_Play * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325159, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16844325159, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 == INT64_C(2));
}
uint8_t t_8 = t_4;
if (t_8) {
int64_t t_9 = f__ask_graph_play(v0, 6, INT64_C(4), INT64_C(0));
t_8 = (t_9 != INT64_C(0));
}
return t_8;
}
static inline int64_t f_step_gas(S_graph_play_Play * v0) {
int64_t v1;
uint8_t t_1 = f__has_card(v0);
if ((!t_1)) {
static const struct { int32_t len; char d[56]; } s_2 = { 55, { 80,97,114,116,105,99,108,101,32,118,111,108,117,109,101,32,99,111,117,112,108,105,110,103,32,114,101,113,117,105,114,101,115,32,100,101,100,105,99,97,116,101,100,32,71,80,85,32,114,117,110,116,105,109,101,0 } };
int64_t t_3 = f__refuse_graph_play(v0, ((tn_str *)&s_2));
return t_3;
}
int64_t t_4 = f__on_card_graph_play(v0, 8);
v1 = t_4;
if ((v1 != INT64_C(0))) {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_5));
}
return v1;
}
static inline int64_t f_seed_graph_play(S_graph_play_Play * v0, int64_t v1) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325169, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16844325169, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 != INT64_C(1));
}
if (t_4) {
static const struct { int32_t len; char d[66]; } s_8 = { 65, { 68,101,116,101,114,109,105,110,105,115,116,105,99,32,114,101,112,108,97,121,32,115,101,101,100,32,114,101,113,117,105,114,101,115,32,97,32,100,101,100,105,99,97,116,101,100,32,67,80,85,32,80,97,114,116,105,99,108,101,83,121,115,116,101,109,0 } };
int64_t t_9 = f__refuse_graph_play(v0, ((tn_str *)&s_8));
return t_9;
}
int64_t t_10 = f__ask_graph_play(v0, 7, INT64_C(5), v1);
f__forget_graph_play(v0, 0);
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_11));
return INT64_C(1);
}
static inline int64_t f__seed_card(S_graph_play_Play * v0, int32_t v1, int64_t v2, tn_str * v3) {
uint8_t t_1 = f__has_card(v0);
if ((!t_1)) {
int64_t t_2 = f__refuse_graph_play(v0, v3);
return t_2;
}
int64_t t_3 = f__ask_graph_play(v0, 6, ((int64_t)v1), v2);
if ((t_3 == INT64_C(0))) {
int64_t t_4 = f__ask_graph_play(v0, 3, INT64_C(0), INT64_C(0));
return INT64_C(0);
}
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
f__say_graph_play(v0, ((tn_str *)&s_5));
return INT64_C(1);
}
static void f_clear_graph_play(S_graph_play_Play * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16844325188, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return;
}
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16844325189, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if ((t_6 != INT64_C(2))) {
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16844325189, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
f__forget_graph_play(v0, (t_9 == INT64_C(3)));
}
f__own_graph_play(v0, 12, 6);
}
static inline void * f__byte_at_graph_play(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_str * f__text_graph_play(void * v0, int64_t v1) {
tn_arr * v2;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16844325198, v1, 4);
tn_arr * t_1 = tn_del_arr_fill(((int32_t)v1), &(uint8_t){ 0 }, 1, 5176, 16844325198);
v2 = t_1;
if ((v1 > INT64_C(0))) {
void * t_2 = f__byte_at_graph_play(v2, INT64_C(0));
f__bring_graph_play(t_2, v0, v1);
}
tn_str * t_3 = tn_str_bytes(v2);
return t_3;
}
static void f__names_graph_play(S_graph_play_Play * v0, void * v1, tn_str * v2) {
tn_arr * v3;
tn_arr * v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 10,0 } };
tn_arr * t_2 = tn_split(v2, ((tn_str *)&s_1), 16844325205);
v3 = t_2;
int32_t t_3 = v3->len;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(3, t_3, &t_4), 0)) tn_panic(217, 16844325206, 0, 0);
tn_arr * t_5 = tn_del_arr_fill(t_4, &(float){ (0.0f) }, 4, 5184, 16844325206);
v4 = t_5;
void * t_6 = f__float_at_graph_play(v4, INT64_C(0));
int32_t t_7 = v3->len;
f__bring_graph_play(t_6, v1, (INT64_C(12) * ((int64_t)(((int64_t)t_7) - INT64_C(1)))));
int32_t t_8 = v3->len;
int32_t t_9 = (t_8 - 1);
{
for (v5 = 0; v5 < t_9; v5++) {
tn_arr * t_10 = v0->f4;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 16844325208, t_11, v3->len);
tn_str * t_12 = ((tn_str * *)v3->p)[t_11];
tn_str * t_13 = tn_keep_ks(t_12, ks);
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(3, v5, &t_14), 0)) tn_panic(217, 16844325208, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16844325208, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
int32_t t_17 = tn_f2i32(t_16);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(3, v5, &t_18), 0)) tn_panic(217, 16844325208, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 16844325208, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v4->len, 0)) tn_panic(1, 16844325208, t_20, v4->len);
float t_21 = ((float *)v4->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(3, v5, &t_22), 0)) tn_panic(217, 16844325208, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 2, &t_23), 0)) tn_panic(217, 16844325208, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v4->len, 0)) tn_panic(1, 16844325208, t_24, v4->len);
float t_25 = ((float *)v4->p)[t_24];
S_graph_play_Named * t_26 = tn_alloc_in(ks, sizeof(S_graph_play_Named));
t_26->f0 = t_13;
t_26->f1 = t_17;
t_26->f2 = t_21;
t_26->f3 = t_25;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow_in(t_10, 8, ks);
#else
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow_in(t_10, 4, ks);
#endif
((S_graph_play_Named * *)t_10->p)[t_10->len++] = t_26;
}

}

}
static void f__sources_graph_play(S_graph_play_Play * v0, void * v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow((7 + 1), v2, &t_1), 0)) tn_panic(217, 16844325213, 0, 0);
tn_arr * t_2 = tn_del_arr_fill(t_1, &(float){ (0.0f) }, 4, 5184, 16844325213);
v3 = t_2;
void * t_3 = f__float_at_graph_play(v3, INT64_C(0));
int32_t t_4 = v3->len;
f__bring_graph_play(t_3, v1, (INT64_C(4) * ((int64_t)((int64_t)t_4))));
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(7, v2, &t_5), 0)) tn_panic(217, 16844325215, 0, 0);
int32_t t_6 = t_5;
{
for (v4 = 0; v4 < t_6; v4++) {
tn_arr * t_7 = v0->f6;
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 16844325215, t_8, v3->len);
float t_9 = ((float *)v3->p)[t_8];
tn_del_alive(t_7, 0, 16844325215);
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow_in(t_7, 4, ks);
((float *)t_7->p)[t_7->len++] = t_9;
}

}

int32_t t_10 = v2;
{
for (v5 = 0; v5 < t_10; v5++) {
tn_arr * t_11 = v0->f5;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(7, v2, &t_12), 0)) tn_panic(217, 16844325217, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v5, &t_13), 0)) tn_panic(217, 16844325217, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 16844325217, t_14, v3->len);
float t_15 = ((float *)v3->p)[t_14];
int32_t t_16 = tn_f2i32(t_15);
tn_del_alive(t_11, 0, 16844325217);
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow_in(t_11, 4, ks);
((int32_t *)t_11->p)[t_11->len++] = t_16;
tn_arr * t_17 = v0->f7;
tn_del_alive(t_17, 0, 16844325218);
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow_in(t_17, 4, ks);
((float *)t_17->p)[t_17->len++] = (0.0f);
}

}

}
static inline int64_t f_operate_graph_play(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
int64_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
tn_arr * t_2 = v0->f1;
void * t_3 = f__long_at_graph_play(t_2, INT64_C(0));
int64_t t_4 = f_address_gpu(t_3);
return t_4;
break;
}
case INT64_C(1):
{
f_end_graph_play(v0);
break;
}
case INT64_C(2):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16844325227, v2, 4);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16844325227, v3, 4);
int64_t t_5 = f_start_graph_play(v0, ((int32_t)v2), ((int32_t)v3));
return t_5;
break;
}
case INT64_C(3):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16844325228, v2, 4);
int64_t t_6 = f_start_shared(v0, ((int32_t)v2));
return t_6;
break;
}
case INT64_C(4):
{
tn_str * t_7 = f__text_graph_play(v5, v2);
tn_ks = ks; tn_ksd = 0;
f__names_graph_play(v0, v4, t_7);
break;
}
case INT64_C(5):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16844325230, v2, 4);
tn_ks = ks; tn_ksd = 0;
f__sources_graph_play(v0, v4, ((int32_t)v2));
break;
}
case INT64_C(8):
{
tn_ks = ks; tn_ksd = 0;
int64_t t_8 = f_burst_graph_play(v0);
return t_8;
break;
}
default: {
v6 = INT64_C(0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_9); tn_del_round(dr_10);
int64_t t_11 = f__often(v0, v1, v2, v3, v5);
v6 = t_11;
}
tn_release(m_9); tn_del_round(dr_10);
}
 tn_del_out(dr_10);
return v6;
break;
}
}
return INT64_C(0);
}
static inline int64_t f__often(S_graph_play_Play * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4) {
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(6):
{
int32_t t_2;
uint8_t t_3 = (v2 >= INT64_C(8));
switch (t_3) {
case INT64_C(1):
{
t_2 = 8;
break;
}
default: {
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16844325243, v2, 4);
t_2 = ((int32_t)v2);
break;
}
}
float t_4 = f_number_gpu(v3);
int64_t t_5 = f_param(v0, t_2, t_4, (((v3 >> (32 & 63)) & INT64_C(1)) != INT64_C(0)));
return t_5;
break;
}
case INT64_C(7):
{
tn_str * t_6 = f__text_graph_play(v4, v2);
float t_7 = f_number_gpu(v3);
int64_t t_8 = f_named_graph_play(v0, t_6, t_7, (((v3 >> (32 & 63)) & INT64_C(1)) != INT64_C(0)));
return t_8;
break;
}
case INT64_C(9):
{
f__own_graph_play(v0, 6, 2);
break;
}
case INT64_C(10):
{
int64_t t_9 = f_step_graph_play(v0);
return t_9;
break;
}
case INT64_C(11):
{
int64_t t_10 = f_step_gas(v0);
return t_10;
break;
}
case INT64_C(12):
{
f__own_graph_play(v0, 9, 4);
break;
}
case INT64_C(13):
{
int64_t t_11 = f_seed_graph_play(v0, v2);
return t_11;
break;
}
case INT64_C(14):
{
static const struct { int32_t len; char d[60]; } s_12 = { 59, { 71,80,85,32,97,108,108,111,99,97,116,105,111,110,32,115,101,101,100,32,114,101,113,117,105,114,101,115,32,100,101,100,105,99,97,116,101,100,32,97,99,116,105,118,101,32,77,101,116,97,108,32,101,109,105,116,116,101,114,0 } };
int64_t t_13 = f__seed_card(v0, 10, v2, ((tn_str *)&s_12));
return t_13;
break;
}
case INT64_C(15):
{
static const struct { int32_t len; char d[56]; } s_14 = { 55, { 71,80,85,32,115,104,97,100,101,114,32,115,101,101,100,32,114,101,113,117,105,114,101,115,32,100,101,100,105,99,97,116,101,100,32,97,99,116,105,118,101,32,77,101,116,97,108,32,101,109,105,116,116,101,114,0 } };
int64_t t_15 = f__seed_card(v0, 11, v2, ((tn_str *)&s_14));
return t_15;
break;
}
case INT64_C(16):
{
f_clear_graph_play(v0);
break;
}
default: {
break;
}
}
return INT64_C(0);
}
static inline int32_t f_count_shader_graph(void) {
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f227;
int32_t t_3 = t_2->len;
return t_3;
}
static inline tn_str * f_name_of_shader_graph(int32_t v0) {
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f227;
int64_t t_3 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16861102130, t_3, t_2->len);
tn_str * t_4 = ((tn_str * *)t_2->p)[t_3];
return t_4;
}
static inline int32_t f_inputs_of(int32_t v0) {
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f228;
int64_t t_3 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16861102131, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
return t_4;
}
static inline int32_t f_where_of(int32_t v0) {
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f229;
int64_t t_3 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16861102132, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
return t_4;
}
static inline int32_t f__place_shader_graph(tn_str * v0) {
int32_t v1;
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f227;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v1 = 0; v1 < t_4; v1++) {
S_0globals * t_5 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_6 = t_5->f227;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16861102136, t_7, t_6->len);
tn_str * t_8 = ((tn_str * *)t_6->p)[t_7];
if (((uint8_t)tn_streq(t_8, v0))) {
return v1;
}
}

}

return (-1);
}
static inline int32_t f_domain_of(tn_str * v0) {
int32_t t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 109,97,116,101,114,105,97,108,0 } };
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 112,111,115,116,102,120,0 } };
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 112,97,114,116,105,99,108,101,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
t_1 = 1;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
t_1 = 2;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
t_1 = 4;
} else
if (1) {
t_1 = 0;
} else
__builtin_unreachable();
return t_1;
}
static tn_enum * f__digits_shader_graph(S_game_data_Node * v0) {
double v1;
int32_t t_1 = v0->f0;
if ((t_1 != 2)) {
static const struct { int32_t len; char d[36]; } s_2 = { 35, { 99,111,110,115,116,97,110,116,32,99,111,109,112,111,110,101,110,116,115,32,109,117,115,116,32,98,101,32,110,117,109,98,101,114,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_3)->f0 = ((tn_str *)&s_2);
#else
((V_ea9277c9_22 *)t_3)->f0 = ((tn_str *)&s_2);
#endif
return t_3;
}
tn_str * t_4 = v0->f1;
uint8_t t_5 = tn_is_float(t_4, 16861102161);
if (t_5) {
tn_str * t_6 = v0->f1;
double t_7 = tn_parse_float(t_6, 16861102162);
v1 = t_7;
double t_8 = fabs(v1);
if ((t_8 <= (1000000.0))) {
tn_str * t_9 = f_fixed_answer(v1, 8);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_10->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_10)->f0 = t_9;
#else
((V_ea9277c9_21 *)t_10)->f0 = t_9;
#endif
return t_10;
}
}
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 99,111,110,115,116,97,110,116,32,109,117,115,116,32,98,101,32,102,105,110,105,116,101,32,97,110,100,32,119,105,116,104,105,110,32,43,47,45,49,48,48,48,48,48,48,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_12->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_12)->f0 = ((tn_str *)&s_11);
#else
((V_ea9277c9_22 *)t_12)->f0 = ((tn_str *)&s_11);
#endif
return t_12;
}
static tn_enum * f__four_shader_graph(tn_str * v0, S_game_data_Node * v1, tn_str * v2) {
tn_str * v3;
tn_str * v4;
tn_str * v5;
S_game_data_Node * v6;
tn_str * v7;
tn_str * v8;
uint8_t v9;
int own5 = 0;
int32_t t_1 = v1->f0;
if ((t_1 == 2)) {
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 40,0 } };
tn_str * t_3;
tn_enum * t_4 = f__digits_shader_graph(v1);
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_21 *)t_5)->f0;
#else
v4 = ((V_ea9277c9_21 *)t_5)->f0;
#endif
t_3 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_22 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_22));
#else
v3 = ((V_ea9277c9_22 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_6)->f0 = v3;
#else
((V_ea9277c9_22 *)t_6)->f0 = v3;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 41,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_2), t_3, ((tn_str *)&s_7) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_9->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_9)->f0 = t_8;
#else
((V_ea9277c9_21 *)t_9)->f0 = t_8;
#endif
return t_9;
}
int32_t t_10 = v1->f0;
uint8_t t_11 = (t_10 != 4);
if (!t_11) {
tn_arr * t_12 = v1->f3;
int32_t t_13 = t_12->len;
t_11 = (t_13 != 4);
}
if (t_11) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_14)->f0 = v2;
#else
((V_ea9277c9_22 *)t_14)->f0 = v2;
#endif
return t_14;
}
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
v5 = ((tn_str *)&s_15);
own5 = 0;
v9 = 0;
tn_arr * t_16 = v1->f3;
tn_arr * t_17 = t_16;
int32_t t_18 = t_17->len;
tn_side sv0; tn_side_enter(&sv0);
char *m_19 = tn_mark();
int64_t dr_20 = tn_del_in();
for (int64_t it_17 = 0; it_17 < t_18; it_17++) { tn_release(m_19); tn_del_round(dr_20);
v6 = ((S_game_data_Node * *)t_17->p)[it_17];
if (1) {
if (v9) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 44,0 } };
v5 = tn_append_in(v5, own5, ((tn_str *)&s_21), &sv0); own5 = 1;
}
tn_str * t_22;
tn_enum * t_23 = f__digits_shader_graph(v6);
tn_enum * t_24 = t_23;
switch (t_24->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_21 *)t_24)->f0;
#else
v8 = ((V_ea9277c9_21 *)t_24)->f0;
#endif
t_22 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_22 *)t_24)->f0;
#else
v7 = ((V_ea9277c9_22 *)t_24)->f0;
#endif
tn_str * t_25 = tn_keep_str(v7, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_26 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_22 *)t_26)->f0 = t_25;
#endif
tn_enum * t_27 = t_26;
tn_side_exit(&sv0);
tn_enum * t_28 = t_27;
tn_del_out(dr_20);
return t_28;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = tn_append_in(v5, own5, t_22, &sv0); own5 = 1;
v9 = 1;
}
}
tn_release(m_19); tn_del_round(dr_20);
tn_side_exit(&sv0); tn_del_out(dr_20);
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_30 = { 1, { 41,0 } };
tn_str * t_31 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_29), v5, ((tn_str *)&s_30) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_32->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_32)->f0 = t_31;
#else
((V_ea9277c9_21 *)t_32)->f0 = t_31;
#endif
return t_32;
}
static tn_enum * f__whole_between(S_game_data_Node * v0, int64_t v1, int64_t v2, tn_str * v3) {
tn_str * v4;
int64_t v5;
int64_t v6;
int32_t t_1 = v0->f0;
if ((t_1 != 2)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_2)->f0 = v3;
#else
((V_ea9277c9_11 *)t_2)->f0 = v3;
#endif
return t_2;
}
int64_t t_3;
tn_enum * t_4 = f_whole_data_fields(v0, INT64_C(0));
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
v5 = ((V_ccf3b86e *)t_5)->f0;
t_3 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_20 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_11));
#else
v4 = ((V_ea9277c9_20 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_6)->f0 = v4;
#else
((V_ea9277c9_11 *)t_6)->f0 = v4;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t_3;
tn_str * t_7 = v0->f1;
uint8_t t_8 = tn_is_float(t_7, 16861102180);
uint8_t t_9 = (!t_8);
if (!t_9) {
tn_str * t_10 = v0->f1;
double t_11 = tn_parse_float(t_10, 16861102180);
t_9 = (t_11 != ((double)v6));
}
uint8_t t_12 = t_9;
if (!t_12) {
t_12 = (v6 < v1);
}
uint8_t t_13 = t_12;
if (!t_13) {
t_13 = (v6 > v2);
}
if (t_13) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_14)->f0 = v3;
#else
((V_ea9277c9_11 *)t_14)->f0 = v3;
#endif
return t_14;
}
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 16861102181, v6, 4);
tn_enum * t_15 = tn_alloc(sizeof(V_c7488975));
t_15->tag = 0;
((V_c7488975 *)t_15)->f0 = ((int32_t)v6);
return t_15;
}
static inline tn_arr * f__items_shader_graph(S_game_data_Node * v0) {
tn_arr * t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 == 4);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f3;
t_1 = t_4;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 16861102184);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 16861102184);
#endif
t_1 = t_5;
break;
}
}
return t_1;
}
static inline int32_t f__count_shader_graph(S_game_data_Node * v0) {
int32_t t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 == 4);
if (!t_3) {
int32_t t_4 = v0->f0;
t_3 = (t_4 == 5);
}
uint8_t t_5 = t_3;
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f3;
int32_t t_7 = t_6->len;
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
static tn_str * f__word_shader_graph(S_game_data_Node * v0, tn_str * v1) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
tn_str * t_2 = f_text_in(v0, v1, ((tn_str *)&s_1));
return t_2;
}
static inline uint8_t f__is_bright(tn_str * v0) {
static const struct { int32_t len; char d[15]; } s_1 = { 14, { 115,97,109,112,108,101,82,97,100,105,97,110,99,101,0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[18]; } s_3 = { 17, { 115,97,109,112,108,101,82,97,100,105,97,110,99,101,76,111,100,0 } };
t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_3)));
}
return t_2;
}
static inline uint8_t f__is_picture_shader_graph(tn_str * v0) {
uint8_t t_1 = f__is_bright(v0);
uint8_t t_2 = t_1;
if (!t_2) {
static const struct { int32_t len; char d[14]; } s_3 = { 13, { 115,97,109,112,108,101,84,101,120,116,117,114,101,0 } };
t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_3)));
}
uint8_t t_4 = t_2;
if (!t_4) {
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 115,97,109,112,108,101,84,101,120,116,117,114,101,76,111,100,0 } };
t_4 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_5)));
}
return t_4;
}
static tn_str * f__sum_of(S_game_data_Node * v0, int32_t v1) {
tn_str * t_1;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 101,120,112,114,0 } };
uint8_t t_3 = f_has_name_game_data(v0, ((tn_str *)&s_2));
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 101,120,112,114,0 } };
tn_str * t_6 = f__word_shader_graph(v0, ((tn_str *)&s_5));
t_1 = t_6;
break;
}
default: {
tn_str * t_7;
uint8_t t_8 = (v1 > 0);
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 97,0 } };
t_7 = ((tn_str *)&s_9);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 118,101,99,52,40,48,41,0 } };
t_7 = ((tn_str *)&s_10);
break;
}
}
t_1 = t_7;
break;
}
}
return t_1;
}
static tn_enum * f__check_sum(tn_str * v0, S_game_data_Node * v1) {
S_game_data_Node * v2;
tn_arr * v3;
int32_t v4;
tn_str * v5;
tn_str * v6;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 105,110,112,117,116,115,0 } };
S_game_data_Node * t_2 = f_member_game_data(v1, ((tn_str *)&s_1));
v2 = t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 105,110,112,117,116,115,0 } };
uint8_t t_4 = f_has_name_game_data(v1, ((tn_str *)&s_3));
uint8_t t_5 = t_4;
if (t_5) {
int32_t t_6 = v2->f0;
t_5 = (t_6 != 4);
}
uint8_t t_7 = t_5;
if (!t_7) {
int32_t t_8 = f__count_shader_graph(v2);
t_7 = (t_8 > 4);
}
if (t_7) {
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 39,58,32,101,120,112,114,101,115,115,105,111,110,32,116,97,107,101,115,32,48,46,46,52,32,105,110,112,117,116,115,0 } };
tn_str * t_11 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_9), v0, ((tn_str *)&s_10) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_12->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_12)->f0 = t_11;
#else
((V_ea9277c9_13 *)t_12)->f0 = t_11;
#endif
return t_12;
}
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 101,120,112,114,0 } };
uint8_t t_14 = f_has_name_game_data(v1, ((tn_str *)&s_13));
uint8_t t_15 = t_14;
if (t_15) {
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 101,120,112,114,0 } };
S_game_data_Node * t_17 = f_member_game_data(v1, ((tn_str *)&s_16));
int32_t t_18 = t_17->f0;
t_15 = (t_18 != 3);
}
if (t_15) {
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[25]; } s_20 = { 24, { 39,58,32,101,120,112,114,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v0, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_13 *)t_22)->f0 = t_21;
#endif
return t_22;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_23 = tn_arr_new(0, 8, 16861102203);
#else
tn_arr * t_23 = tn_arr_new(0, 4, 16861102203);
#endif
v3 = t_23;
int32_t t_24 = f__count_shader_graph(v2);
int32_t t_25 = t_24;
{
for (v4 = 0; v4 < t_25; v4++) {
static const struct { int32_t len; char d[9]; } s_26 = { 8, { 115,103,95,99,104,101,99,107,0 } };
_Alignas(8) char b_27[72];
tn_str * t_28 = tn_str_int_at(b_27, v4);
tn_str * t_29 = tn_concat(((tn_str *)&s_26), t_28);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_str * *)v3->p)[v3->len++] = t_29;
}

}

int32_t t_30 = v3->len;
tn_str * t_31 = f__sum_of(v1, t_30);
static const struct { int32_t len; char d[9]; } s_32 = { 8, { 115,103,95,99,104,101,99,107,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_33 = tn_arr_new(0, 8, 16861102205);
#else
tn_arr * t_33 = tn_arr_new(0, 4, 16861102205);
#endif
tn_enum * t_34 = f__summed(t_31, v3, 0, ((tn_str *)&s_32), t_33);
tn_enum * t_35 = t_34;
switch (t_35->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_21 *)t_35)->f0;
#else
v6 = ((V_ea9277c9_21 *)t_35)->f0;
#endif
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_22 *)t_35)->f0;
tn_enum * t_36 = tn_alloc(sizeof(V_93a359bc_13));
#else
v5 = ((V_ea9277c9_22 *)t_35)->f0;
tn_enum * t_36 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_36->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_36)->f0 = v5;
#else
((V_ea9277c9_13 *)t_36)->f0 = v5;
#endif
return t_36;
break;
}
default: __builtin_unreachable();
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__summed(tn_str * v0, tn_arr * v1, uint8_t v2, tn_str * v3, tn_arr * v4) {
tn_str * v5;
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_enum * t_1;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_2 = f_compile_shader_sums(v0, v1, v2, v3, v4);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_21 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_21));
#else
v5 = ((V_ea9277c9_21 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_4->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_4)->f0 = v5;
#else
((V_ea9277c9_21 *)t_4)->f0 = v5;
#endif
t_1 = t_4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_22 *)t_3)->f0;
#else
v6 = ((V_ea9277c9_22 *)t_3)->f0;
#endif
static const struct { int32_t len; char d[13]; } s_5 = { 12, { 101,120,112,114,101,115,115,105,111,110,58,32,0 } };
tn_str * t_6 = tn_concat(((tn_str *)&s_5), v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_7)->f0 = t_6;
#else
((V_ea9277c9_22 *)t_7)->f0 = t_6;
#endif
return t_7;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
return t_1;
}
static inline int32_t f__index_shader_graph(tn_arr * v0, tn_str * v1) {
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 16861102217, t_5, l_3);
tn_str * t_6 = ((tn_str * *)d_3)[t_5];
if (((uint8_t)tn_streq(t_6, v1))) {
return v2;
}
}

}

return (-1);
}
static tn_enum * f__take_picture(S_shader_graph_ShaderProgram * v0, S_game_data_Node * v1, tn_str * v2) {
tn_str * v3;
uint8_t v4;
uint8_t v5;
tn_str * v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[8]; } s_1 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_str * t_2 = f__word_shader_graph(v1, ((tn_str *)&s_1));
v3 = t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_3)));
if (!t_4) {
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 47,0 } };
uint8_t t_6 = tn_starts(v3, ((tn_str *)&s_5));
t_4 = t_6;
}
uint8_t t_7 = t_4;
if (!t_7) {
static const struct { int32_t len; char d[3]; } s_8 = { 2, { 46,46,0 } };
uint8_t t_9 = tn_find(v3, ((tn_str *)&s_8)) >= 0;
t_7 = t_9;
}
uint8_t t_10 = t_7;
if (!t_10) {
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 92,0 } };
uint8_t t_12 = tn_find(v3, ((tn_str *)&s_11)) >= 0;
t_10 = t_12;
}
uint8_t t_13 = t_10;
if (!t_13) {
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 58,0 } };
uint8_t t_15 = tn_find(v3, ((tn_str *)&s_14)) >= 0;
t_13 = t_15;
}
if (t_13) {
static const struct { int32_t len; char d[55]; } s_16 = { 54, { 115,97,109,112,108,101,84,101,120,116,117,114,101,32,114,101,113,117,105,114,101,115,32,97,32,112,114,111,106,101,99,116,45,114,101,108,97,116,105,118,101,32,116,101,120,116,117,114,101,32,112,97,116,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_17 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_17 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_17->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_17)->f0 = ((tn_str *)&s_16);
#else
((V_ea9277c9_13 *)t_17)->f0 = ((tn_str *)&s_16);
#endif
return t_17;
}
int32_t t_18 = v3->len;
if ((t_18 > 512)) {
static const struct { int32_t len; char d[21]; } s_19 = { 20, { 105,110,118,97,108,105,100,32,116,101,120,116,117,114,101,32,112,97,116,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
uint8_t t_21 = f__is_bright(v2);
v4 = t_21;
static const struct { int32_t len; char d[10]; } s_22 = { 9, { 64,114,97,100,105,97,110,99,101,0 } };
v5 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_22)));
uint8_t t_23 = v5;
if (t_23) {
t_23 = (!v4);
}
if (t_23) {
static const struct { int32_t len; char d[34]; } s_24 = { 33, { 64,114,97,100,105,97,110,99,101,32,114,101,113,117,105,114,101,115,32,115,97,109,112,108,101,82,97,100,105,97,110,99,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_25 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_25 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_25->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_25)->f0 = ((tn_str *)&s_24);
#else
((V_ea9277c9_13 *)t_25)->f0 = ((tn_str *)&s_24);
#endif
return t_25;
}
uint8_t t_26 = v4;
if (t_26) {
static const struct { int32_t len; char d[5]; } s_27 = { 4, { 115,114,103,98,0 } };
uint8_t t_28 = f_flag_in(v1, ((tn_str *)&s_27), 0);
uint8_t t_29 = t_28;
if (!t_29) {
uint8_t t_30 = (!v5);
if (t_30) {
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 46,101,120,114,0 } };
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 46,104,100,114,0 } };
static const struct { int32_t len; char d[5]; } s_33 = { 4, { 46,100,100,115,0 } };
static const struct { int32_t len; char d[6]; } s_34 = { 5, { 46,107,116,120,50,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_35 = tn_arr_new(4, 8, 16861102229);
#else
tn_arr * t_35 = tn_arr_new(4, 4, 16861102229);
#endif
((tn_str * *)t_35->p)[0] = ((tn_str *)&s_31);
((tn_str * *)t_35->p)[1] = ((tn_str *)&s_32);
((tn_str * *)t_35->p)[2] = ((tn_str *)&s_33);
((tn_str * *)t_35->p)[3] = ((tn_str *)&s_34);
tn_arr *x_36 = t_35;
int64_t n_36 = x_36->len;
tn_str * *p_36 = x_36->p;
uint8_t t_36 = 0;
struct c_mesh_reduce_947 c_mesh_reduce_947 = { p_36, 0, v3 };
if (tn_par(w_mesh_reduce_853, &c_mesh_reduce_947, sizeof c_mesh_reduce_947, n_36, 42, 1)) {
t_36 = tn_par_any();
} else {
for (int64_t i_36 = 0; i_36 < n_36; i_36++) {
v6 = p_36[i_36];
uint8_t t_37 = tn_ends(v3, v6);
if (t_37) { t_36 = 1; break; }
}
}
t_30 = (!t_36);
}
t_29 = t_30;
}
t_26 = t_29;
}
if (t_26) {
static const struct { int32_t len; char d[88]; } s_38 = { 87, { 115,97,109,112,108,101,82,97,100,105,97,110,99,101,32,114,101,113,117,105,114,101,115,32,108,105,110,101,97,114,32,69,88,82,47,82,71,66,69,47,66,67,54,72,32,68,68,83,47,75,84,88,50,32,111,114,32,64,114,97,100,105,97,110,99,101,44,32,119,105,116,104,111,117,116,32,115,82,71,66,32,100,101,99,111,100,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_39->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_39)->f0 = ((tn_str *)&s_38);
#else
((V_ea9277c9_13 *)t_39)->f0 = ((tn_str *)&s_38);
#endif
return t_39;
}
tn_arr * t_40 = v0->f5;
int32_t t_41 = f__index_shader_graph(t_40, v3);
v7 = t_41;
if ((v7 < 0)) {
tn_arr * t_42 = v0->f5;
int32_t t_43 = t_42->len;
if ((t_43 >= 4)) {
static const struct { int32_t len; char d[46]; } s_44 = { 45, { 97,116,32,109,111,115,116,32,102,111,117,114,32,105,110,100,101,112,101,110,100,101,110,116,32,116,101,120,116,117,114,101,115,32,97,114,101,32,97,108,108,111,119,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_45 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_45 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_45->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_45)->f0 = ((tn_str *)&s_44);
#else
((V_ea9277c9_13 *)t_45)->f0 = ((tn_str *)&s_44);
#endif
return t_45;
}
if (v4) {
int32_t t_46 = v0->f6;
tn_arr * t_47 = v0->f5;
int32_t t_48 = t_47->len;
v0->f6 = (t_46 | ((int32_t)((uint32_t)1 << (t_48 & 31))));
}
tn_arr * t_49 = v0->f5;
tn_str * t_50 = tn_keep_ks(v3, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_49->len == t_49->cap, 0)) tn_grow_in(t_49, 8, ks);
#else
if (__builtin_expect(t_49->len == t_49->cap, 0)) tn_grow_in(t_49, 4, ks);
#endif
((tn_str * *)t_49->p)[t_49->len++] = t_50;
} else {
int32_t t_51 = v0->f6;
if ((((t_51 & ((int32_t)((uint32_t)1 << (v7 & 31)))) != 0) != v4)) {
static const struct { int32_t len; char d[57]; } s_52 = { 56, { 115,97,109,101,32,115,111,117,114,99,101,32,99,97,110,110,111,116,32,109,105,120,32,72,68,82,32,97,110,100,32,111,114,100,105,110,97,114,121,32,116,101,120,116,117,114,101,32,115,97,109,112,108,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_53->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_53)->f0 = ((tn_str *)&s_52);
#else
((V_ea9277c9_13 *)t_53)->f0 = ((tn_str *)&s_52);
#endif
return t_53;
}
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__check_node(S_shader_graph_ShaderProgram * v0, int32_t v1, tn_str * v2, S_game_data_Node * v3) {
tn_str * v4;
int32_t v5;
tn_str * v6;
tn_str * v7;
int32_t v8;
tn_str * v9;
S_game_data_Node * v10;
S_game_data_Node * v11;
tn_str * v12;
tn_str * v13;
S_game_data_Node * v14;
tn_str * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 111,112,0 } };
tn_str * t_2 = f__word_shader_graph(v3, ((tn_str *)&s_1));
v4 = t_2;
int32_t t_3 = f__place_shader_graph(v4);
v5 = t_3;
if ((v5 < 0)) {
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[21]; } s_5 = { 20, { 39,58,32,117,110,107,110,111,119,110,32,111,112,101,114,97,116,105,111,110,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), v2, ((tn_str *)&s_5) }, 3);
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
S_0globals * t_8 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_9 = t_8->f229;
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16861102244, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
if (((t_11 & v1) == 0)) {
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[34]; } s_13 = { 33, { 39,58,32,111,112,101,114,97,116,105,111,110,32,105,115,32,110,111,116,32,97,118,97,105,108,97,98,108,101,32,105,110,32,0 } };
tn_str * t_14 = v0->f0;
tn_str * t_15 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_12), v2, ((tn_str *)&s_13), t_14 }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_16 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_16 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_16->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_16)->f0 = t_15;
#else
((V_ea9277c9_11 *)t_16)->f0 = t_15;
#endif
return t_16;
}
static const struct { int32_t len; char d[21]; } s_17 = { 20, { 115,97,109,112,108,101,86,105,114,116,117,97,108,84,101,120,116,117,114,101,0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_17)))) {
v0->f11 = 1;
}
uint8_t t_18 = f__is_picture_shader_graph(v4);
if (t_18) {
tn_ks = ks; tn_ksd = 0;
tn_enum * t_19 = f__take_picture(v0, v3, v4);
tn_enum * t_20 = t_19;
switch (t_20->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_20)->f0;
tn_enum * t_21 = tn_alloc(sizeof(V_93a359bc_11));
#else
v6 = ((V_ea9277c9_13 *)t_20)->f0;
tn_enum * t_21 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_21)->f0 = v6;
#else
((V_ea9277c9_11 *)t_21)->f0 = v6;
#endif
return t_21;
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 115,119,105,122,122,108,101,0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_22)))) {
static const struct { int32_t len; char d[5]; } s_23 = { 4, { 109,97,115,107,0 } };
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 114,103,98,97,0 } };
tn_str * t_25 = f_text_in(v3, ((tn_str *)&s_23), ((tn_str *)&s_24));
v7 = t_25;
int32_t t_26 = v7->len;
if ((t_26 != 4)) {
static const struct { int32_t len; char d[35]; } s_27 = { 34, { 115,119,105,122,122,108,101,32,114,101,113,117,105,114,101,115,32,102,111,117,114,32,114,103,98,97,32,108,101,116,116,101,114,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_28 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_28 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_28->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_28)->f0 = ((tn_str *)&s_27);
#else
((V_ea9277c9_11 *)t_28)->f0 = ((tn_str *)&s_27);
#endif
return t_28;
}
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
{
for (v8 = 0; v8 < 4; v8++) { tn_release(m_29); tn_del_round(dr_30);
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 114,103,98,97,0 } };
tn_str * t_32 = tn_slice(v7, v8, (int64_t)(v8 + 1), 16861102251);
uint8_t t_33 = tn_find(((tn_str *)&s_31), t_32) >= 0;
if ((!t_33)) {
static const struct { int32_t len; char d[35]; } s_34 = { 34, { 115,119,105,122,122,108,101,32,114,101,113,117,105,114,101,115,32,102,111,117,114,32,114,103,98,97,32,108,101,116,116,101,114,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_35 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_35 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_35->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_35)->f0 = ((tn_str *)&s_34);
#else
((V_ea9277c9_11 *)t_35)->f0 = ((tn_str *)&s_34);
#endif
tn_enum * t_36 = t_35;
tn_del_out(dr_30);
return t_36;
}
}
tn_release(m_29); tn_del_round(dr_30);
}
 tn_del_out(dr_30);
}
static const struct { int32_t len; char d[10]; } s_37 = { 9, { 112,97,114,97,109,101,116,101,114,0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_37)))) {
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 110,97,109,101,0 } };
tn_str * t_39 = f_text_in(v3, ((tn_str *)&s_38), v2);
v9 = t_39;
static const struct { int32_t len; char d[1]; } s_40 = { 0, { 0 } };
uint8_t t_41 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_40)));
if (!t_41) {
int32_t t_42 = v9->len;
t_41 = (t_42 > 64);
}
if (t_41) {
static const struct { int32_t len; char d[23]; } s_43 = { 22, { 105,110,118,97,108,105,100,32,112,97,114,97,109,101,116,101,114,32,110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_44 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_44 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_44->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_44)->f0 = ((tn_str *)&s_43);
#else
((V_ea9277c9_11 *)t_44)->f0 = ((tn_str *)&s_43);
#endif
return t_44;
}
}
static const struct { int32_t len; char d[9]; } s_45 = { 8, { 112,111,115,105,116,105,111,110,0 } };
uint8_t t_46 = f_has_name_game_data(v3, ((tn_str *)&s_45));
if (t_46) {
static const struct { int32_t len; char d[9]; } s_47 = { 8, { 112,111,115,105,116,105,111,110,0 } };
S_game_data_Node * t_48 = f_member_game_data(v3, ((tn_str *)&s_47));
v10 = t_48;
int32_t t_49 = v10->f0;
uint8_t t_50 = (t_49 != 4);
if (!t_50) {
tn_arr * t_51 = v10->f3;
int32_t t_52 = t_51->len;
t_50 = (t_52 != 2);
}
if (t_50) {
static const struct { int32_t len; char d[23]; } s_53 = { 22, { 112,111,115,105,116,105,111,110,32,109,117,115,116,32,98,101,32,91,120,44,121,93,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_54 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_54 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_54->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_54)->f0 = ((tn_str *)&s_53);
#else
((V_ea9277c9_11 *)t_54)->f0 = ((tn_str *)&s_53);
#endif
return t_54;
}
tn_arr * t_55 = v10->f3;
tn_arr * t_56 = t_55;
int32_t t_57 = t_56->len;
char *m_58 = tn_mark();
int64_t dr_59 = tn_del_in();
for (int64_t it_56 = 0; it_56 < t_57; it_56++) { tn_release(m_58); tn_del_round(dr_59);
v11 = ((S_game_data_Node * *)t_56->p)[it_56];
tn_enum * t_60 = f__digits_shader_graph(v11);
tn_enum * t_61 = t_60;
switch (t_61->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_93a359bc_21 *)t_61)->f0;
#else
v13 = ((V_ea9277c9_21 *)t_61)->f0;
#endif
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_22 *)t_61)->f0;
tn_enum * t_62 = tn_alloc(sizeof(V_93a359bc_11));
#else
v12 = ((V_ea9277c9_22 *)t_61)->f0;
tn_enum * t_62 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_62->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_62)->f0 = v12;
#else
((V_ea9277c9_11 *)t_62)->f0 = v12;
#endif
tn_enum * t_63 = t_62;
tn_del_out(dr_59);
return t_63;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_58); tn_del_round(dr_59);
 tn_del_out(dr_59);
}
static const struct { int32_t len; char d[7]; } s_64 = { 6, { 105,110,112,117,116,115,0 } };
S_game_data_Node * t_65 = f_member_game_data(v3, ((tn_str *)&s_64));
v14 = t_65;
static const struct { int32_t len; char d[11]; } s_66 = { 10, { 101,120,112,114,101,115,115,105,111,110,0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_66)))) {
tn_enum * t_67 = f__check_sum(v2, v3);
tn_enum * t_68 = t_67;
switch (t_68->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_93a359bc_13 *)t_68)->f0;
tn_enum * t_69 = tn_alloc(sizeof(V_93a359bc_11));
#else
v15 = ((V_ea9277c9_13 *)t_68)->f0;
tn_enum * t_69 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_69->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_69)->f0 = v15;
#else
((V_ea9277c9_11 *)t_69)->f0 = v15;
#endif
return t_69;
break;
}
default: __builtin_unreachable();
}
} else {
int32_t t_70 = v14->f0;
uint8_t t_71 = (t_70 != 4);
if (t_71) {
S_0globals * t_72 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_73 = t_72->f228;
int64_t t_74 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_73->len, 0)) tn_panic(1, 16861102264, t_74, t_73->len);
int32_t t_75 = ((int32_t *)t_73->p)[t_74];
t_71 = (t_75 > 0);
}
uint8_t t_76 = t_71;
if (!t_76) {
int32_t t_77 = f__count_shader_graph(v14);
S_0globals * t_78 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_79 = t_78->f228;
int64_t t_80 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16861102264, t_80, t_79->len);
int32_t t_81 = ((int32_t *)t_79->p)[t_80];
t_76 = (t_77 != t_81);
}
if (t_76) {
static const struct { int32_t len; char d[7]; } s_82 = { 6, { 110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[21]; } s_83 = { 20, { 39,58,32,119,114,111,110,103,32,105,110,112,117,116,32,99,111,117,110,116,0 } };
tn_str * t_84 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_82), v2, ((tn_str *)&s_83) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_85 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_85 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_85->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_85)->f0 = t_84;
#else
((V_ea9277c9_11 *)t_85)->f0 = t_84;
#endif
return t_85;
}
}
tn_enum * t_86 = tn_alloc(sizeof(V_c7488975));
t_86->tag = 0;
((V_c7488975 *)t_86)->f0 = v5;
return t_86;
}
static tn_enum * f__check_head(S_game_data_Node * v0, tn_str * v1) {
tn_str * v2;
int64_t v3;
S_shader_graph_ShaderProgram * v4;
S_game_data_Node * v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 != 5);
if (!t_2) {
int64_t t_3;
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 118,101,114,115,105,111,110,0 } };
tn_enum * t_5 = f_whole_in_data_fields(v0, ((tn_str *)&s_4), INT64_C(0));
tn_enum * t_6 = t_5;
switch (t_6->tag) {
case INT64_C(0):
{
v3 = ((V_ccf3b86e *)t_6)->f0;
t_3 = v3;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc_20 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_284));
#else
v2 = ((V_ea9277c9_20 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_7)->f0 = v2;
#else
((V_ea9277c9_284 *)t_7)->f0 = v2;
#endif
return t_7;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_2 = (t_3 != INT64_C(1));
}
if (t_2) {
static const struct { int32_t len; char d[26]; } s_8 = { 25, { 101,120,112,101,99,116,101,100,32,118,101,114,115,105,111,110,32,49,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_284 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 100,111,109,97,105,110,0 } };
tn_str * t_11 = f__word_shader_graph(v0, ((tn_str *)&s_10));
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(0, 8, 16861102270);
tn_arr * t_17 = tn_arr_new(0, 8, 16861102270);
tn_arr * t_18 = tn_arr_new(0, 8, 16861102270);
#else
tn_arr * t_16 = tn_arr_new(0, 4, 16861102270);
tn_arr * t_17 = tn_arr_new(0, 4, 16861102270);
tn_arr * t_18 = tn_arr_new(0, 4, 16861102270);
#endif
S_shader_graph_ShaderProgram * t_19 = tn_alloc(sizeof(S_shader_graph_ShaderProgram));
t_19->f0 = t_11;
t_19->f1 = ((tn_str *)&s_12);
t_19->f2 = ((tn_str *)&s_13);
t_19->f3 = ((tn_str *)&s_14);
t_19->f4 = ((tn_str *)&s_15);
t_19->f5 = t_16;
t_19->f6 = 0;
t_19->f7 = t_17;
t_19->f8 = t_18;
t_19->f9 = 0;
t_19->f10 = 0;
t_19->f11 = 0;
t_19->f12 = 0;
v4 = t_19;
tn_str * t_20 = v4->f0;
int32_t t_21 = f_domain_of(t_20);
if ((t_21 == 0)) {
static const struct { int32_t len; char d[15]; } s_22 = { 14, { 117,110,107,110,111,119,110,32,100,111,109,97,105,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_23 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_23 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_23->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_23)->f0 = ((tn_str *)&s_22);
#else
((V_ea9277c9_284 *)t_23)->f0 = ((tn_str *)&s_22);
#endif
return t_23;
}
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
uint8_t t_25 = ((uint8_t)!tn_streq(v1, ((tn_str *)&s_24)));
if (t_25) {
tn_str * t_26 = v4->f0;
t_25 = ((uint8_t)!tn_streq(t_26, v1));
}
if (t_25) {
static const struct { int32_t len; char d[10]; } s_27 = { 9, { 101,120,112,101,99,116,101,100,32,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 44,32,103,111,116,32,0 } };
tn_str * t_29 = v4->f0;
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_27), v1, ((tn_str *)&s_28), t_29 }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_284 *)t_31)->f0 = t_30;
#endif
return t_31;
}
static const struct { int32_t len; char d[11]; } s_32 = { 10, { 109,105,110,81,117,97,108,105,116,121,0 } };
uint8_t t_33 = f_has_name_game_data(v0, ((tn_str *)&s_32));
if (t_33) {
static const struct { int32_t len; char d[4]; } s_34 = { 3, { 108,111,119,0 } };
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 109,101,100,105,117,109,0 } };
static const struct { int32_t len; char d[5]; } s_36 = { 4, { 104,105,103,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_37 = tn_arr_new(3, 8, 16861102274);
#else
tn_arr * t_37 = tn_arr_new(3, 4, 16861102274);
#endif
((tn_str * *)t_37->p)[0] = ((tn_str *)&s_34);
((tn_str * *)t_37->p)[1] = ((tn_str *)&s_35);
((tn_str * *)t_37->p)[2] = ((tn_str *)&s_36);
static const struct { int32_t len; char d[11]; } s_38 = { 10, { 109,105,110,81,117,97,108,105,116,121,0 } };
tn_str * t_39 = f__word_shader_graph(v0, ((tn_str *)&s_38));
int32_t t_40 = f__index_shader_graph(t_37, t_39);
v4->f12 = t_40;
tn_str * t_41 = v4->f0;
static const struct { int32_t len; char d[9]; } s_42 = { 8, { 109,97,116,101,114,105,97,108,0 } };
uint8_t t_43 = ((uint8_t)!tn_streq(t_41, ((tn_str *)&s_42)));
if (!t_43) {
int32_t t_44 = v4->f12;
t_43 = (t_44 < 0);
}
if (t_43) {
static const struct { int32_t len; char d[55]; } s_45 = { 54, { 109,105,110,81,117,97,108,105,116,121,32,105,115,32,108,111,119,124,109,101,100,105,117,109,124,104,105,103,104,32,102,111,114,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,115,32,111,110,108,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_46)->f0 = ((tn_str *)&s_45);
#else
((V_ea9277c9_284 *)t_46)->f0 = ((tn_str *)&s_45);
#endif
return t_46;
}
}
static const struct { int32_t len; char d[11]; } s_47 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
uint8_t t_48 = f_has_name_game_data(v0, ((tn_str *)&s_47));
if (t_48) {
static const struct { int32_t len; char d[11]; } s_49 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
S_game_data_Node * t_50 = f_member_game_data(v0, ((tn_str *)&s_49));
v5 = t_50;
int32_t t_51 = v5->f0;
if ((t_51 != 5)) {
static const struct { int32_t len; char d[29]; } s_52 = { 28, { 112,97,114,97,109,101,116,101,114,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_53->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_53)->f0 = ((tn_str *)&s_52);
#else
((V_ea9277c9_284 *)t_53)->f0 = ((tn_str *)&s_52);
#endif
return t_53;
}
tn_arr * t_54 = v5->f2;
int32_t t_55 = t_54->len;
int32_t t_56 = t_55;
char *m_57 = tn_mark();
int64_t dr_58 = tn_del_in();
tn_arr *r_59 = v5->f2; int64_t l_59 = r_59 ? r_59->len : 0; void *d_59 = r_59 ? r_59->p : 0;
tn_arr *r_60 = v5->f2; int64_t l_60 = r_60 ? r_60->len : 0; void *d_60 = r_60 ? r_60->p : 0;
tn_arr *r_61 = v5->f3; int64_t l_61 = r_61 ? r_61->len : 0; void *d_61 = r_61 ? r_61->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_56, l_59) && tn_fits(INT64_C(0), 0, t_56, l_60) && tn_fits(INT64_C(0), 0, t_56, l_61), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_56; v6++) { tn_release(m_57); tn_del_round(dr_58);
tn_str * t_62 = ((tn_str * *)d_59)[(int64_t)v6];
static const struct { int32_t len; char d[1]; } s_63 = { 0, { 0 } };
uint8_t t_64 = ((uint8_t)tn_streq(t_62, ((tn_str *)&s_63)));
if (!t_64) {
tn_str * t_65 = ((tn_str * *)d_60)[(int64_t)v6];
int32_t t_66 = t_65->len;
t_64 = (t_66 > 64);
}
if (t_64) {
static const struct { int32_t len; char d[23]; } s_67 = { 22, { 105,110,118,97,108,105,100,32,112,97,114,97,109,101,116,101,114,32,110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_68->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_68)->f0 = ((tn_str *)&s_67);
#else
((V_ea9277c9_284 *)t_68)->f0 = ((tn_str *)&s_67);
#endif
tn_enum * t_69 = t_68;
tn_del_out(dr_58);
return t_69;
}
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
S_game_data_Node * t_71 = ((S_game_data_Node * *)d_61)[(int64_t)v6];
static const struct { int32_t len; char d[41]; } s_72 = { 40, { 112,97,114,97,109,101,116,101,114,32,109,117,115,116,32,98,101,32,97,32,110,117,109,98,101,114,32,111,114,32,82,71,66,65,32,97,114,114,97,121,0 } };
tn_enum * t_73 = f__four_shader_graph(((tn_str *)&s_70), t_71, ((tn_str *)&s_72));
tn_enum * t_74 = t_73;
switch (t_74->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_21 *)t_74)->f0;
#else
v8 = ((V_ea9277c9_21 *)t_74)->f0;
#endif
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_22 *)t_74)->f0;
tn_enum * t_75 = tn_alloc(sizeof(V_93a359bc_284));
#else
v7 = ((V_ea9277c9_22 *)t_74)->f0;
tn_enum * t_75 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_75->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_75)->f0 = v7;
#else
((V_ea9277c9_284 *)t_75)->f0 = v7;
#endif
tn_enum * t_76 = t_75;
tn_del_out(dr_58);
return t_76;
break;
}
default: __builtin_unreachable();
}
}
} else {
for (v6 = 0; v6 < t_56; v6++) { tn_release(m_57); tn_del_round(dr_58);
tn_arr * t_77 = v5->f2;
int64_t t_78 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16861102281, t_78, t_77->len);
tn_str * t_79 = ((tn_str * *)t_77->p)[t_78];
static const struct { int32_t len; char d[1]; } s_80 = { 0, { 0 } };
uint8_t t_81 = ((uint8_t)tn_streq(t_79, ((tn_str *)&s_80)));
if (!t_81) {
tn_arr * t_82 = v5->f2;
int64_t t_83 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)t_82->len, 0)) tn_panic(1, 16861102281, t_83, t_82->len);
tn_str * t_84 = ((tn_str * *)t_82->p)[t_83];
int32_t t_85 = t_84->len;
t_81 = (t_85 > 64);
}
if (t_81) {
static const struct { int32_t len; char d[23]; } s_86 = { 22, { 105,110,118,97,108,105,100,32,112,97,114,97,109,101,116,101,114,32,110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_87 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_87 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_87->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_87)->f0 = ((tn_str *)&s_86);
#else
((V_ea9277c9_284 *)t_87)->f0 = ((tn_str *)&s_86);
#endif
tn_enum * t_88 = t_87;
tn_del_out(dr_58);
return t_88;
}
static const struct { int32_t len; char d[1]; } s_89 = { 0, { 0 } };
tn_arr * t_90 = v5->f3;
int64_t t_91 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 16861102282, t_91, t_90->len);
S_game_data_Node * t_92 = ((S_game_data_Node * *)t_90->p)[t_91];
static const struct { int32_t len; char d[41]; } s_93 = { 40, { 112,97,114,97,109,101,116,101,114,32,109,117,115,116,32,98,101,32,97,32,110,117,109,98,101,114,32,111,114,32,82,71,66,65,32,97,114,114,97,121,0 } };
tn_enum * t_94 = f__four_shader_graph(((tn_str *)&s_89), t_92, ((tn_str *)&s_93));
tn_enum * t_95 = t_94;
switch (t_95->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_21 *)t_95)->f0;
#else
v8 = ((V_ea9277c9_21 *)t_95)->f0;
#endif
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_22 *)t_95)->f0;
tn_enum * t_96 = tn_alloc(sizeof(V_93a359bc_284));
#else
v7 = ((V_ea9277c9_22 *)t_95)->f0;
tn_enum * t_96 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_96->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_96)->f0 = v7;
#else
((V_ea9277c9_284 *)t_96)->f0 = v7;
#endif
tn_enum * t_97 = t_96;
tn_del_out(dr_58);
return t_97;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_57); tn_del_round(dr_58);
}
 tn_del_out(dr_58);
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_98 = tn_alloc(sizeof(V_f1efe33b));
#else
tn_enum * t_98 = tn_alloc(sizeof(V_42043b99));
#endif
t_98->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_f1efe33b *)t_98)->f0 = v4;
#else
((V_42043b99 *)t_98)->f0 = v4;
#endif
return t_98;
}
static inline uint8_t f__is_output_shader_graph(tn_str * v0, int32_t v1) {
uint8_t t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 99,111,108,111,114,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 114,111,117,103,104,110,101,115,115,0 } };
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 109,101,116,97,108,108,105,99,0 } };
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 111,99,99,108,117,115,105,111,110,0 } };
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 101,109,105,115,115,105,111,110,0 } };
static const struct { int32_t len; char d[13]; } s_8 = { 12, { 118,101,114,116,101,120,79,102,102,115,101,116,0 } };
static const struct { int32_t len; char d[13]; } s_9 = { 12, { 118,101,114,116,101,120,78,111,114,109,97,108,0 } };
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 110,111,114,109,97,108,0 } };
static const struct { int32_t len; char d[16]; } s_11 = { 15, { 115,117,98,115,117,114,102,97,99,101,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[10]; } s_12 = { 9, { 116,104,105,99,107,110,101,115,115,0 } };
static const struct { int32_t len; char d[13]; } s_13 = { 12, { 116,114,97,110,115,109,105,115,115,105,111,110,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
t_1 = 1;
} else
if (tn_streq(t_2, ((tn_str *)&s_4)) || tn_streq(t_2, ((tn_str *)&s_5)) || tn_streq(t_2, ((tn_str *)&s_6)) || tn_streq(t_2, ((tn_str *)&s_7)) || tn_streq(t_2, ((tn_str *)&s_8)) || tn_streq(t_2, ((tn_str *)&s_9)) || tn_streq(t_2, ((tn_str *)&s_10)) || tn_streq(t_2, ((tn_str *)&s_11)) || tn_streq(t_2, ((tn_str *)&s_12)) || tn_streq(t_2, ((tn_str *)&s_13))) {
t_1 = (v1 == 1);
} else
if (1) {
t_1 = 0;
} else
__builtin_unreachable();
return t_1;
}
static inline uint8_t f__moves_shader_graph(tn_str * v0) {
static const struct { int32_t len; char d[13]; } s_1 = { 12, { 118,101,114,116,101,120,79,102,102,115,101,116,0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[13]; } s_3 = { 12, { 118,101,114,116,101,120,78,111,114,109,97,108,0 } };
t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_3)));
}
return t_2;
}
static __attribute__((always_inline)) inline void f__reach_shader_graph__6(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102305, t_1, v1->len);
uint8_t t_2 = ((tn_u8 *)v1->p)[t_1];
if (t_2) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102306, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = 1;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16861102307, t_5, t_4->len);
tn_arr * t_6 = ((tn_arr * *)t_4->p)[t_5];
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
f__reach_shader_graph(v0, v1, v3);
}


}
static __attribute__((always_inline)) inline void f__reach_shader_graph__5(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102305, t_1, v1->len);
uint8_t t_2 = ((tn_u8 *)v1->p)[t_1];
if (t_2) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102306, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = 1;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16861102307, t_5, t_4->len);
tn_arr * t_6 = ((tn_arr * *)t_4->p)[t_5];
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
f__reach_shader_graph__6(v0, v1, v3);
}


}
static __attribute__((always_inline)) inline void f__reach_shader_graph__4(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102305, t_1, v1->len);
uint8_t t_2 = ((tn_u8 *)v1->p)[t_1];
if (t_2) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102306, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = 1;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16861102307, t_5, t_4->len);
tn_arr * t_6 = ((tn_arr * *)t_4->p)[t_5];
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
f__reach_shader_graph__5(v0, v1, v3);
}


}
static __attribute__((always_inline)) inline void f__reach_shader_graph__3(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102305, t_1, v1->len);
uint8_t t_2 = ((tn_u8 *)v1->p)[t_1];
if (t_2) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102306, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = 1;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16861102307, t_5, t_4->len);
tn_arr * t_6 = ((tn_arr * *)t_4->p)[t_5];
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
f__reach_shader_graph__4(v0, v1, v3);
}


}
static __attribute__((always_inline)) inline void f__reach_shader_graph__2(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102305, t_1, v1->len);
uint8_t t_2 = ((tn_u8 *)v1->p)[t_1];
if (t_2) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102306, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = 1;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16861102307, t_5, t_4->len);
tn_arr * t_6 = ((tn_arr * *)t_4->p)[t_5];
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
f__reach_shader_graph__3(v0, v1, v3);
}


}
static __attribute__((always_inline)) inline void f__reach_shader_graph__1(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102305, t_1, v1->len);
uint8_t t_2 = ((tn_u8 *)v1->p)[t_1];
if (t_2) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102306, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = 1;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16861102307, t_5, t_4->len);
tn_arr * t_6 = ((tn_arr * *)t_4->p)[t_5];
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
f__reach_shader_graph__2(v0, v1, v3);
}


}
static void f__reach_shader_graph(S_shader_graph__Graph * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102305, t_1, v1->len);
uint8_t t_2 = ((tn_u8 *)v1->p)[t_1];
if (t_2) {
return;
}
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16861102306, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = 1;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16861102307, t_5, t_4->len);
tn_arr * t_6 = ((tn_arr * *)t_4->p)[t_5];
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v3 = ((int32_t *)t_7->p)[it_7];
f__reach_shader_graph__1(v0, v1, v3);
}


}
static tn_enum * f__value_shader_graph(S_shader_graph_ShaderProgram * v0, S_shader_graph__Graph * v1, int32_t v2, S_shader_nodes_Language * v3, tn_arr * v4) {
S_game_data_Node * v5;
tn_str * v6;
int32_t v7;
tn_arr * v8;
tn_str * v9;
uint8_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f0;
int64_t t_2 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16861102311, t_2, t_1->len);
S_game_data_Node * t_3 = ((S_game_data_Node * *)t_1->p)[t_2];
v5 = t_3;
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 111,112,0 } };
tn_str * t_5 = f__word_shader_graph(v5, ((tn_str *)&s_4));
v6 = t_5;
tn_arr * t_6 = v1->f2;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16861102313, t_7, t_6->len);
tn_arr * t_8 = ((tn_arr * *)t_6->p)[t_7];
tn_arr *x_9 = t_8;
int64_t n_9 = x_9->len;
int32_t *p_9 = x_9->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_9 = tn_arr_new(n_9, 8, 16861102313);
#else
tn_arr *t_9 = tn_arr_new(n_9, 4, 16861102313);
#endif
tn_str * *o_9 = t_9->p;
struct c_mesh_reduce_948 c_mesh_reduce_948 = { p_9, o_9 };
if (tn_par(w_mesh_reduce_854, &c_mesh_reduce_948, sizeof c_mesh_reduce_948, n_9, 164, 0)) {
} else {
for (int64_t i_9 = 0; i_9 < n_9; i_9++) {
v7 = p_9[i_9];
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 115,103,95,110,0 } };
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, v7);
tn_str * t_13 = tn_concat(((tn_str *)&s_10), t_12);
o_9[i_9] = t_13;
}
}
v8 = t_9;
tn_str * t_14 = v6;
static const struct { int32_t len; char d[9]; } s_15 = { 8, { 99,111,110,115,116,97,110,116,0 } };
static const struct { int32_t len; char d[10]; } s_16 = { 9, { 112,97,114,97,109,101,116,101,114,0 } };
static const struct { int32_t len; char d[11]; } s_17 = { 10, { 101,120,112,114,101,115,115,105,111,110,0 } };
static const struct { int32_t len; char d[21]; } s_18 = { 20, { 115,97,109,112,108,101,86,105,114,116,117,97,108,84,101,120,116,117,114,101,0 } };
static const struct { int32_t len; char d[11]; } s_19 = { 10, { 115,99,101,110,101,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[8]; } s_20 = { 7, { 116,101,120,116,117,114,101,0 } };
static const struct { int32_t len; char d[14]; } s_21 = { 13, { 115,97,109,112,108,101,84,101,120,116,117,114,101,0 } };
static const struct { int32_t len; char d[15]; } s_22 = { 14, { 115,97,109,112,108,101,82,97,100,105,97,110,99,101,0 } };
static const struct { int32_t len; char d[17]; } s_23 = { 16, { 115,97,109,112,108,101,84,101,120,116,117,114,101,76,111,100,0 } };
static const struct { int32_t len; char d[18]; } s_24 = { 17, { 115,97,109,112,108,101,82,97,100,105,97,110,99,101,76,111,100,0 } };
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 115,119,105,122,122,108,101,0 } };
if (tn_streq(t_14, ((tn_str *)&s_15)) || tn_streq(t_14, ((tn_str *)&s_16))) {
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[3]; } s_27 = { 2, { 105,100,0 } };
tn_str * t_28 = f__word_shader_graph(v5, ((tn_str *)&s_27));
tn_str * t_29 = f_text_in(v5, ((tn_str *)&s_26), t_28);
v9 = t_29;
static const struct { int32_t len; char d[10]; } s_30 = { 9, { 112,97,114,97,109,101,116,101,114,0 } };
uint8_t t_31 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_30)));
if (t_31) {
S_game_data_Node * t_32 = v1->f4;
uint8_t t_33 = f_has_name_game_data(t_32, v9);
t_31 = t_33;
}
v10 = t_31;
tn_str * t_34 = v3->f3;
S_game_data_Node * t_35;
uint8_t t_36 = v10;
switch (t_36) {
case INT64_C(1):
{
S_game_data_Node * t_37 = v1->f4;
t_35 = t_37;
break;
}
default: {
t_35 = v5;
break;
}
}
tn_str * t_38;
uint8_t t_39 = v10;
switch (t_39) {
case INT64_C(1):
{
t_38 = v9;
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_40 = { 5, { 118,97,108,117,101,0 } };
t_38 = ((tn_str *)&s_40);
break;
}
}
S_game_data_Node * t_41 = f_member_game_data(t_35, t_38);
static const struct { int32_t len; char d[56]; } s_42 = { 55, { 99,111,110,115,116,97,110,116,47,112,97,114,97,109,101,116,101,114,32,118,97,108,117,101,32,109,117,115,116,32,98,101,32,97,32,110,117,109,98,101,114,32,111,114,32,82,71,66,65,32,97,114,114,97,121,0 } };
tn_enum * t_43 = f__four_shader_graph(t_34, t_41, ((tn_str *)&s_42));
return t_43;
} else
if (tn_streq(t_14, ((tn_str *)&s_17))) {
int32_t t_44 = v8->len;
tn_str * t_45 = f__sum_of(v5, t_44);
uint8_t t_46 = v3->f0;
static const struct { int32_t len; char d[5]; } s_47 = { 4, { 115,103,95,110,0 } };
_Alignas(8) char b_48[72];
tn_str * t_49 = tn_str_int_at(b_48, v2);
tn_str * t_50 = tn_concat(((tn_str *)&s_47), t_49);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_51 = f__summed(t_45, v8, t_46, t_50, v4);
return t_51;
} else
if (tn_streq(t_14, ((tn_str *)&s_18))) {
static const struct { int32_t len; char d[19]; } s_52 = { 18, { 83,71,95,83,65,77,80,76,69,95,86,73,82,84,85,65,76,40,0 } };
int64_t t_53 = (int64_t)0;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v8->len, 0)) tn_panic(1, 16861102321, t_53, v8->len);
tn_str * t_54 = ((tn_str * *)v8->p)[t_53];
static const struct { int32_t len; char d[5]; } s_55 = { 4, { 46,120,121,41,0 } };
tn_str * t_56 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_52), t_54, ((tn_str *)&s_55) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_57 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_57 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_57->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_57)->f0 = t_56;
#else
((V_ea9277c9_21 *)t_57)->f0 = t_56;
#endif
return t_57;
} else
if (tn_streq(t_14, ((tn_str *)&s_19))) {
static const struct { int32_t len; char d[10]; } s_58 = { 9, { 83,71,95,83,67,69,78,69,40,0 } };
int64_t t_59 = (int64_t)0;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v8->len, 0)) tn_panic(1, 16861102322, t_59, v8->len);
tn_str * t_60 = ((tn_str * *)v8->p)[t_59];
static const struct { int32_t len; char d[5]; } s_61 = { 4, { 46,120,121,41,0 } };
tn_str * t_62 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_58), t_60, ((tn_str *)&s_61) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_63 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_63 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_63->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_63)->f0 = t_62;
#else
((V_ea9277c9_21 *)t_63)->f0 = t_62;
#endif
return t_63;
} else
if (tn_streq(t_14, ((tn_str *)&s_20))) {
static const struct { int32_t len; char d[11]; } s_64 = { 10, { 83,71,95,83,65,77,80,76,69,40,0 } };
int64_t t_65 = (int64_t)0;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v8->len, 0)) tn_panic(1, 16861102323, t_65, v8->len);
tn_str * t_66 = ((tn_str * *)v8->p)[t_65];
static const struct { int32_t len; char d[5]; } s_67 = { 4, { 46,120,121,41,0 } };
tn_str * t_68 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_64), t_66, ((tn_str *)&s_67) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_69 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_69 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_69->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_69)->f0 = t_68;
#else
((V_ea9277c9_21 *)t_69)->f0 = t_68;
#endif
return t_69;
} else
if (tn_streq(t_14, ((tn_str *)&s_21)) || tn_streq(t_14, ((tn_str *)&s_22))) {
static const struct { int32_t len; char d[11]; } s_70 = { 10, { 83,71,95,84,69,88,84,85,82,69,0 } };
tn_arr * t_71 = v0->f5;
static const struct { int32_t len; char d[8]; } s_72 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_str * t_73 = f__word_shader_graph(v5, ((tn_str *)&s_72));
int32_t t_74 = f__index_shader_graph(t_71, t_73);
_Alignas(8) char b_75[72];
tn_str * t_76 = tn_str_int_at(b_75, t_74);
static const struct { int32_t len; char d[2]; } s_77 = { 1, { 40,0 } };
int64_t t_78 = (int64_t)0;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v8->len, 0)) tn_panic(1, 16861102324, t_78, v8->len);
tn_str * t_79 = ((tn_str * *)v8->p)[t_78];
static const struct { int32_t len; char d[5]; } s_80 = { 4, { 46,120,121,41,0 } };
tn_str * t_81 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_70), t_76, ((tn_str *)&s_77), t_79, ((tn_str *)&s_80) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_82 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_82 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_82->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_82)->f0 = t_81;
#else
((V_ea9277c9_21 *)t_82)->f0 = t_81;
#endif
return t_82;
} else
if (tn_streq(t_14, ((tn_str *)&s_23)) || tn_streq(t_14, ((tn_str *)&s_24))) {
static const struct { int32_t len; char d[15]; } s_83 = { 14, { 83,71,95,84,69,88,84,85,82,69,95,76,79,68,0 } };
tn_arr * t_84 = v0->f5;
static const struct { int32_t len; char d[8]; } s_85 = { 7, { 116,101,120,116,117,114,101,0 } };
tn_str * t_86 = f__word_shader_graph(v5, ((tn_str *)&s_85));
int32_t t_87 = f__index_shader_graph(t_84, t_86);
_Alignas(8) char b_88[72];
tn_str * t_89 = tn_str_int_at(b_88, t_87);
static const struct { int32_t len; char d[2]; } s_90 = { 1, { 40,0 } };
int64_t t_91 = (int64_t)0;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v8->len, 0)) tn_panic(1, 16861102325, t_91, v8->len);
tn_str * t_92 = ((tn_str * *)v8->p)[t_91];
static const struct { int32_t len; char d[9]; } s_93 = { 8, { 46,120,121,44,109,97,120,40,0 } };
int64_t t_94 = (int64_t)1;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v8->len, 0)) tn_panic(1, 16861102325, t_94, v8->len);
tn_str * t_95 = ((tn_str * *)v8->p)[t_94];
static const struct { int32_t len; char d[9]; } s_96 = { 8, { 46,114,44,48,46,48,41,41,0 } };
tn_str * t_97 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_83), t_89, ((tn_str *)&s_90), t_92, ((tn_str *)&s_93), t_95, ((tn_str *)&s_96) }, 7);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_98 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_98 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_98->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_98)->f0 = t_97;
#else
((V_ea9277c9_21 *)t_98)->f0 = t_97;
#endif
return t_98;
} else
if (tn_streq(t_14, ((tn_str *)&s_25))) {
int64_t t_99 = (int64_t)0;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v8->len, 0)) tn_panic(1, 16861102326, t_99, v8->len);
tn_str * t_100 = ((tn_str * *)v8->p)[t_99];
static const struct { int32_t len; char d[2]; } s_101 = { 1, { 46,0 } };
static const struct { int32_t len; char d[5]; } s_102 = { 4, { 109,97,115,107,0 } };
static const struct { int32_t len; char d[5]; } s_103 = { 4, { 114,103,98,97,0 } };
tn_str * t_104 = f_text_in(v5, ((tn_str *)&s_102), ((tn_str *)&s_103));
tn_str * t_105 = tn_concat_n((tn_str *[]){ t_100, ((tn_str *)&s_101), t_104 }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_106 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_106 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_106->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_106)->f0 = t_105;
#else
((V_ea9277c9_21 *)t_106)->f0 = t_105;
#endif
return t_106;
} else
if (1) {
static const struct { int32_t len; char d[5]; } s_107 = { 4, { 115,103,95,110,0 } };
_Alignas(8) char b_108[72];
tn_str * t_109 = tn_str_int_at(b_108, v2);
tn_str * t_110 = tn_concat(((tn_str *)&s_107), t_109);
tn_ks = ks; tn_ksd = 0;
tn_str * t_111 = f_value_shader_nodes(v3, v6, t_110, v8, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_112 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_112 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_112->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_112)->f0 = t_111;
#else
((V_ea9277c9_21 *)t_112)->f0 = t_111;
#endif
return t_112;
} else
__builtin_unreachable();
}
static tn_enum * f__lines_shader_graph(S_shader_graph_ShaderProgram * v0, S_shader_graph__Graph * v1, tn_arr * v2, uint8_t v3, uint8_t v4) {
S_shader_nodes_Language * v5;
tn_arr * v6;
int32_t v7;
S_game_data_Node * v8;
tn_str * v9;
tn_str * v10;
tn_str * v11;
tn_str * v12;
uint8_t v13;
tn_str * v14;
S_shader_nodes_Language * t_1 = f_language(v4);
v5 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 16861102334);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 16861102334);
#endif
v6 = t_2;
tn_arr * t_3 = v1->f3;
tn_arr * t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (int64_t it_4 = 0; it_4 < t_4->len; it_4++) { tn_release(m_5); tn_del_round(dr_6);
v7 = ((int32_t *)t_4->p)[it_4];
int64_t t_7 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16861102336, t_7, v2->len);
uint8_t t_8 = ((tn_u8 *)v2->p)[t_7];
if ((!t_8)) {
continue;
}
tn_arr * t_9 = v1->f0;
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16861102337, t_10, t_9->len);
S_game_data_Node * t_11 = ((S_game_data_Node * *)t_9->p)[t_10];
v8 = t_11;
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 111,112,0 } };
tn_str * t_13 = f__word_shader_graph(v8, ((tn_str *)&s_12));
v9 = t_13;
uint8_t t_14 = v3;
if (t_14) {
S_0globals * t_15 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_16 = t_15->f229;
tn_arr * t_17 = v1->f1;
int64_t t_18 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16861102339, t_18, t_17->len);
int32_t t_19 = ((int32_t *)t_17->p)[t_18];
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16861102339, t_20, t_16->len);
int32_t t_21 = ((int32_t *)t_16->p)[t_20];
t_14 = ((t_21 & 8) == 0);
}
if (t_14) {
static const struct { int32_t len; char d[7]; } s_22 = { 6, { 110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[3]; } s_23 = { 2, { 105,100,0 } };
tn_str * t_24 = f__word_shader_graph(v8, ((tn_str *)&s_23));
static const struct { int32_t len; char d[41]; } s_25 = { 40, { 39,58,32,111,112,101,114,97,116,105,111,110,32,99,97,110,110,111,116,32,102,101,101,100,32,97,32,118,101,114,116,101,120,32,111,117,116,112,117,116,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), t_24, ((tn_str *)&s_25) }, 3);
tn_str * t_27 = tn_keep_str(t_26, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_28 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_28 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_28->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_28)->f0 = t_27;
#else
((V_ea9277c9_22 *)t_28)->f0 = t_27;
#endif
tn_enum * t_29 = t_28;
tn_side_exit(&sv0);
tn_enum * t_30 = t_29;
tn_del_out(dr_6);
return t_30;
}
tn_str * t_31;
tn_ks = &sv0; tn_ksd = 0;
tn_enum * t_32 = f__value_shader_graph(v0, v1, v7, v5, v6);
tn_enum * t_33 = t_32;
switch (t_33->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_21 *)t_33)->f0;
#else
v11 = ((V_ea9277c9_21 *)t_33)->f0;
#endif
t_31 = v11;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_22 *)t_33)->f0;
#else
v10 = ((V_ea9277c9_22 *)t_33)->f0;
#endif
tn_str * t_34 = tn_keep_str(v10, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_35 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_35 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_35->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_35)->f0 = t_34;
#else
((V_ea9277c9_22 *)t_35)->f0 = t_34;
#endif
tn_enum * t_36 = t_35;
tn_side_exit(&sv0);
tn_enum * t_37 = t_36;
tn_del_out(dr_6);
return t_37;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v12 = t_31;
tn_str * t_38 = v5->f3;
static const struct { int32_t len; char d[6]; } s_39 = { 5, { 32,115,103,95,110,0 } };
_Alignas(8) char b_40[72];
tn_str * t_41 = tn_str_int_at(b_40, v7);
static const struct { int32_t len; char d[4]; } s_42 = { 3, { 32,61,32,0 } };
static const struct { int32_t len; char d[3]; } s_43 = { 2, { 59,10,0 } };
tn_str * t_44 = tn_concat_n((tn_str *[]){ t_38, ((tn_str *)&s_39), t_41, ((tn_str *)&s_42), v12, ((tn_str *)&s_43) }, 6);
tn_str * t_45 = tn_keep_str(t_44, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, &sv0);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv0);
#endif
((tn_str * *)v6->p)[v6->len++] = t_45;
static const struct { int32_t len; char d[14]; } s_46 = { 13, { 115,97,109,112,108,101,84,101,120,116,117,114,101,0 } };
uint8_t t_47 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_46)));
if (!t_47) {
static const struct { int32_t len; char d[17]; } s_48 = { 16, { 115,97,109,112,108,101,84,101,120,116,117,114,101,76,111,100,0 } };
t_47 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_48)));
}
uint8_t t_49 = t_47;
if (!t_49) {
static const struct { int32_t len; char d[21]; } s_50 = { 20, { 115,97,109,112,108,101,86,105,114,116,117,97,108,84,101,120,116,117,114,101,0 } };
t_49 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_50)));
}
v13 = t_49;
static const struct { int32_t len; char d[8]; } s_51 = { 7, { 116,101,120,116,117,114,101,0 } };
uint8_t t_52 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_51)));
if (t_52) {
tn_str * t_53 = v0->f0;
static const struct { int32_t len; char d[9]; } s_54 = { 8, { 109,97,116,101,114,105,97,108,0 } };
t_52 = ((uint8_t)tn_streq(t_53, ((tn_str *)&s_54)));
}
uint8_t t_55 = t_52;
if (!t_55) {
uint8_t t_56 = v13;
if (t_56) {
static const struct { int32_t len; char d[5]; } s_57 = { 4, { 115,114,103,98,0 } };
uint8_t t_58 = f_flag_in(v8, ((tn_str *)&s_57), 0);
t_56 = t_58;
}
t_55 = t_56;
}
if (t_55) {
static const struct { int32_t len; char d[5]; } s_59 = { 4, { 115,103,95,110,0 } };
_Alignas(8) char b_60[72];
tn_str * t_61 = tn_str_int_at(b_60, v7);
static const struct { int32_t len; char d[5]; } s_62 = { 4, { 46,114,103,98,0 } };
tn_str * t_63 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), t_61, ((tn_str *)&s_62) }, 3);
v14 = t_63;
static const struct { int32_t len; char d[4]; } s_64 = { 3, { 32,61,32,0 } };
static const struct { int32_t len; char d[3]; } s_65 = { 2, { 42,40,0 } };
static const struct { int32_t len; char d[3]; } s_66 = { 2, { 42,40,0 } };
static const struct { int32_t len; char d[41]; } s_67 = { 40, { 42,48,46,51,48,53,51,48,54,48,49,49,43,48,46,54,56,50,49,55,49,49,49,49,41,43,48,46,48,49,50,53,50,50,56,55,56,41,59,10,0 } };
tn_str * t_68 = tn_concat_n((tn_str *[]){ v14, ((tn_str *)&s_64), v14, ((tn_str *)&s_65), v14, ((tn_str *)&s_66), v14, ((tn_str *)&s_67) }, 8);
tn_str * t_69 = tn_keep_str(t_68, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, &sv0);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv0);
#endif
((tn_str * *)v6->p)[v6->len++] = t_69;
}
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
tn_str * t_71 = tn_join(v6, ((tn_str *)&s_70));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_72 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_72 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_72->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_72)->f0 = t_71;
#else
((V_ea9277c9_21 *)t_72)->f0 = t_71;
#endif
return t_72;
}
static tn_enum * f__check_rest(S_shader_graph_ShaderProgram * v0, S_game_data_Node * v1, S_shader_graph__Graph * v2) {
S_game_data_Node * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
int32_t v7;
tn_str * v8;
tn_str * v9;
int32_t v10;
tn_arr * t_1 = v2->f0;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((S_game_data_Node * *)t_2->p)[it_2];
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 111,112,0 } };
tn_str * t_7 = f__word_shader_graph(v3, ((tn_str *)&s_6));
v4 = t_7;
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 116,101,120,116,117,114,101,0 } };
uint8_t t_9 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_8)));
if (!t_9) {
static const struct { int32_t len; char d[11]; } s_10 = { 10, { 115,99,101,110,101,67,111,108,111,114,0 } };
t_9 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_10)));
}
uint8_t t_11 = t_9;
if (!t_11) {
static const struct { int32_t len; char d[21]; } s_12 = { 20, { 115,97,109,112,108,101,86,105,114,116,117,97,108,84,101,120,116,117,114,101,0 } };
t_11 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_12)));
}
uint8_t t_13 = t_11;
if (!t_13) {
uint8_t t_14 = f__is_picture_shader_graph(v4);
t_13 = t_14;
}
if (t_13) {
int32_t t_15 = v0->f10;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 16861102355, 0, 0);
v0->f10 = t_16;
}
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 99,111,110,115,116,97,110,116,0 } };
uint8_t t_18 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_17)));
if (!t_18) {
static const struct { int32_t len; char d[10]; } s_19 = { 9, { 112,97,114,97,109,101,116,101,114,0 } };
t_18 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_19)));
}
if (t_18) {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 118,97,108,117,101,0 } };
S_game_data_Node * t_22 = f_member_game_data(v3, ((tn_str *)&s_21));
static const struct { int32_t len; char d[38]; } s_23 = { 37, { 99,111,110,115,116,97,110,116,47,112,97,114,97,109,101,116,101,114,32,118,97,108,117,101,32,109,117,115,116,32,98,101,32,82,71,66,65,0 } };
tn_enum * t_24 = f__four_shader_graph(((tn_str *)&s_20), t_22, ((tn_str *)&s_23));
tn_enum * t_25 = t_24;
switch (t_25->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_21 *)t_25)->f0;
break;
}
case INT64_C(1):
{
v5 = ((V_93a359bc_22 *)t_25)->f0;
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_21 *)t_25)->f0;
break;
}
case INT64_C(1):
{
v5 = ((V_ea9277c9_22 *)t_25)->f0;
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_26)->f0 = v5;
#else
((V_ea9277c9_13 *)t_26)->f0 = v5;
#endif
tn_enum * t_27 = t_26;
tn_del_out(dr_5);
return t_27;
break;
}
default: __builtin_unreachable();
}
}
}
tn_release(m_4); tn_del_round(dr_5);
 tn_del_out(dr_5);
v7 = 8;
static const struct { int32_t len; char d[13]; } s_28 = { 12, { 115,97,109,112,108,101,66,117,100,103,101,116,0 } };
uint8_t t_29 = f_has_name_game_data(v1, ((tn_str *)&s_28));
if (t_29) {
static const struct { int32_t len; char d[69]; } s_30 = { 68, { 115,97,109,112,108,101,66,117,100,103,101,116,32,109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,49,46,46,49,54,32,102,111,114,32,109,97,116,101,114,105,97,108,32,97,110,100,32,112,111,115,116,102,120,32,103,114,97,112,104,115,0 } };
v8 = ((tn_str *)&s_30);
tn_str * t_31 = v0->f0;
static const struct { int32_t len; char d[9]; } s_32 = { 8, { 112,97,114,116,105,99,108,101,0 } };
if (((uint8_t)tn_streq(t_31, ((tn_str *)&s_32)))) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_33 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_33 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_33->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_33)->f0 = v8;
#else
((V_ea9277c9_13 *)t_33)->f0 = v8;
#endif
return t_33;
}
int32_t t_34;
static const struct { int32_t len; char d[13]; } s_35 = { 12, { 115,97,109,112,108,101,66,117,100,103,101,116,0 } };
S_game_data_Node * t_36 = f_member_game_data(v1, ((tn_str *)&s_35));
tn_enum * t_37 = f__whole_between(t_36, INT64_C(1), INT64_C(16), v8);
tn_enum * t_38 = t_37;
switch (t_38->tag) {
case INT64_C(0):
{
v10 = ((V_c7488975 *)t_38)->f0;
t_34 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_11 *)t_38)->f0;
tn_enum * t_39 = tn_alloc(sizeof(V_93a359bc_13));
#else
v9 = ((V_ea9277c9_11 *)t_38)->f0;
tn_enum * t_39 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_39->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_39)->f0 = v9;
#else
((V_ea9277c9_13 *)t_39)->f0 = v9;
#endif
return t_39;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_34;
}
int32_t t_40 = v0->f10;
if ((t_40 > v7)) {
static const struct { int32_t len; char d[31]; } s_41 = { 30, { 116,101,120,116,117,114,101,32,115,97,109,112,108,101,32,98,117,100,103,101,116,32,101,120,99,101,101,100,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_42 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_42 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_42->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_42)->f0 = ((tn_str *)&s_41);
#else
((V_ea9277c9_13 *)t_42)->f0 = ((tn_str *)&s_41);
#endif
return t_42;
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_compile_shader_graph(S_game_data_Node * v0, tn_str * v1, uint8_t v2) {
tn_str * v3;
S_shader_graph_ShaderProgram * v4;
S_shader_graph_ShaderProgram * v5;
int32_t v6;
int32_t v7;
tn_str * v8;
tn_str * v9;
int32_t v10;
S_game_data_Node * v11;
S_shader_graph__Graph * v12;
tn_map * v13;
int32_t v14;
tn_str * v15;
tn_str * v16;
int32_t v17;
S_game_data_Node * v18;
tn_arr * v19;
int32_t v20;
tn_arr * v21;
S_game_data_Node * v22;
tn_arr * v23;
S_game_data_Node * v24;
tn_arr * v25;
int32_t v26;
uint8_t v27;
tn_arr * v28;
int32_t v29;
tn_str * v30;
tn_str * v31;
tn_str * v32;
tn_str * v33;
tn_str * v34;
tn_str * v35;
tn_str * v36;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_shader_graph_ShaderProgram * t_1;
tn_enum * t_2 = f__check_head(v0, v1);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_f1efe33b *)t_3)->f0;
#else
v4 = ((V_42043b99 *)t_3)->f0;
#endif
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_284 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_284));
#else
v3 = ((V_ea9277c9_284 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_4)->f0 = v3;
#else
((V_ea9277c9_284 *)t_4)->f0 = v3;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
tn_str * t_5 = v5->f0;
int32_t t_6 = f_domain_of(t_5);
v6 = t_6;
v7 = 128;
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 110,111,100,101,66,117,100,103,101,116,0 } };
uint8_t t_8 = f_has_name_game_data(v0, ((tn_str *)&s_7));
if (t_8) {
static const struct { int32_t len; char d[62]; } s_9 = { 61, { 110,111,100,101,66,117,100,103,101,116,32,109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,49,46,46,49,57,50,32,102,111,114,32,109,97,116,101,114,105,97,108,32,103,114,97,112,104,115,32,111,110,108,121,0 } };
v8 = ((tn_str *)&s_9);
if ((v6 != 1)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_10->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_10)->f0 = v8;
#else
((V_ea9277c9_284 *)t_10)->f0 = v8;
#endif
return t_10;
}
int32_t t_11;
static const struct { int32_t len; char d[11]; } s_12 = { 10, { 110,111,100,101,66,117,100,103,101,116,0 } };
S_game_data_Node * t_13 = f_member_game_data(v0, ((tn_str *)&s_12));
tn_enum * t_14 = f__whole_between(t_13, INT64_C(1), INT64_C(192), v8);
tn_enum * t_15 = t_14;
switch (t_15->tag) {
case INT64_C(0):
{
v10 = ((V_c7488975 *)t_15)->f0;
t_11 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_11 *)t_15)->f0;
tn_enum * t_16 = tn_alloc(sizeof(V_93a359bc_284));
#else
v9 = ((V_ea9277c9_11 *)t_15)->f0;
tn_enum * t_16 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_16->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_16)->f0 = v9;
#else
((V_ea9277c9_284 *)t_16)->f0 = v9;
#endif
return t_16;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_11;
}
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 110,111,100,101,115,0 } };
S_game_data_Node * t_18 = f_member_game_data(v0, ((tn_str *)&s_17));
v11 = t_18;
int32_t t_19 = v11->f0;
uint8_t t_20 = (t_19 != 4);
if (!t_20) {
tn_arr * t_21 = v11->f3;
int32_t t_22 = t_21->len;
t_20 = (t_22 == 0);
}
uint8_t t_23 = t_20;
if (!t_23) {
tn_arr * t_24 = v11->f3;
int32_t t_25 = t_24->len;
t_23 = (t_25 > v7);
}
if (t_23) {
static const struct { int32_t len; char d[13]; } s_26 = { 12, { 101,120,112,101,99,116,101,100,32,49,46,46,0 } };
_Alignas(8) char b_27[72];
tn_str * t_28 = tn_str_int_at(b_27, v7);
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 32,110,111,100,101,115,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_26), t_28, ((tn_str *)&s_29) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_284 *)t_31)->f0 = t_30;
#endif
return t_31;
}
tn_arr * t_32 = v11->f3;
tn_arr * t_33 = tn_del_arr_new(0, 0, 4, 5181, 16861102379);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_34 = tn_arr_new(0, 8, 16861102379);
#else
tn_arr * t_34 = tn_arr_new(0, 4, 16861102379);
#endif
tn_arr * t_35 = tn_del_arr_new(0, 0, 4, 5181, 16861102379);
static const struct { int32_t len; char d[11]; } s_36 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
S_game_data_Node * t_37 = f_member_game_data(v0, ((tn_str *)&s_36));
S_shader_graph__Graph * t_38 = tn_alloc(sizeof(S_shader_graph__Graph));
t_38->f0 = t_32;
t_38->f1 = t_33;
t_38->f2 = t_34;
t_38->f3 = t_35;
t_38->f4 = t_37;
v12 = t_38;
tn_map * t_39 = tn_map_new(0);
v13 = t_39;
tn_arr * t_40 = v12->f0;
int32_t t_41 = t_40->len;
int32_t t_42 = t_41;
tn_side sv0; tn_side_enter(&sv0);
char *m_43 = tn_mark();
int64_t dr_44 = tn_del_in();
{
for (v14 = 0; v14 < t_42; v14++) { tn_release(m_43); tn_del_round(dr_44);
tn_arr * t_45 = v12->f0;
int64_t t_46 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16861102382, t_46, t_45->len);
S_game_data_Node * t_47 = ((S_game_data_Node * *)t_45->p)[t_46];
static const struct { int32_t len; char d[3]; } s_48 = { 2, { 105,100,0 } };
tn_str * t_49 = f__word_shader_graph(t_47, ((tn_str *)&s_48));
v15 = t_49;
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
uint8_t t_51 = ((uint8_t)tn_streq(v15, ((tn_str *)&s_50)));
if (!t_51) {
int32_t t_52 = v15->len;
t_51 = (t_52 > 64);
}
uint8_t t_53 = t_51;
if (!t_53) {
uint8_t t_54 = tn_map_find(v13, (int64_t)v15, 1) != 0;
t_53 = t_54;
}
if (t_53) {
static const struct { int32_t len; char d[38]; } s_55 = { 37, { 101,109,112,116,121,44,32,100,117,112,108,105,99,97,116,101,32,111,114,32,111,118,101,114,115,105,122,101,100,32,110,111,100,101,32,105,100,0 } };
tn_str * t_56 = tn_keep_str(((tn_str *)&s_55), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_57 = tn_alloc_in(&sv0, sizeof(V_93a359bc_284));
#else
tn_enum * t_57 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_284));
#endif
t_57->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_57)->f0 = t_56;
#else
((V_ea9277c9_284 *)t_57)->f0 = t_56;
#endif
tn_enum * t_58 = t_57;
tn_side_exit(&sv0);
tn_enum * t_59 = t_58;
tn_del_out(dr_44);
return t_59;
}
*(int32_t *)tn_map_put_in(v13, (int64_t)v15, 1, &sv0) = v14;
tn_arr * t_60 = v12->f1;
int32_t t_61;
tn_arr * t_62 = v12->f0;
int64_t t_63 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16861102385, t_63, t_62->len);
S_game_data_Node * t_64 = ((S_game_data_Node * *)t_62->p)[t_63];
tn_ks = &sv0; tn_ksd = 0;
tn_enum * t_65 = f__check_node(v5, v6, v15, t_64);
tn_enum * t_66 = t_65;
switch (t_66->tag) {
case INT64_C(0):
{
v17 = ((V_c7488975 *)t_66)->f0;
t_61 = v17;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v16 = ((V_93a359bc_11 *)t_66)->f0;
tn_enum * t_67 = tn_alloc(sizeof(V_93a359bc_284));
#else
v16 = ((V_ea9277c9_11 *)t_66)->f0;
tn_enum * t_67 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_67->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_67)->f0 = v16;
#else
((V_ea9277c9_284 *)t_67)->f0 = v16;
#endif
tn_enum * t_68 = t_67;
tn_side_drop(&sv0);
tn_enum * t_69 = t_68;
tn_del_out(dr_44);
return t_69;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_del_alive(t_60, 0, 16861102385);
if (__builtin_expect(t_60->len == t_60->cap, 0)) tn_grow_in(t_60, 4, (ks ? ks : &sv0));
((int32_t *)t_60->p)[t_60->len++] = t_61;
}
tn_release(m_43); tn_del_round(dr_44);
}
tn_side_exit(&sv0); tn_del_out(dr_44);
tn_arr * t_70 = v12->f0;
tn_arr *x_71 = t_70;
int64_t n_71 = x_71->len;
S_game_data_Node * *p_71 = x_71->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_71 = tn_arr_new(n_71, 8, 16861102387);
#else
tn_arr *t_71 = tn_arr_new(n_71, 4, 16861102387);
#endif
tn_arr * *o_71 = t_71->p;
struct c_mesh_reduce_949 c_mesh_reduce_949 = { p_71, o_71 };
if (tn_par(w_mesh_reduce_855, &c_mesh_reduce_949, sizeof c_mesh_reduce_949, n_71, 24, 0)) {
} else {
for (int64_t i_71 = 0; i_71 < n_71; i_71++) {
v18 = p_71[i_71];
tn_arr * t_72 = tn_del_arr_new(0, 0, 4, 5181, 16861102387);
o_71[i_71] = t_72;
}
}
v19 = t_71;
tn_arr * t_73 = v12->f0;
int32_t t_74 = t_73->len;
int32_t t_75 = t_74;
tn_side sv1; tn_side_enter(&sv1);
char *m_76 = tn_mark();
int64_t dr_77 = tn_del_in();
{
for (v20 = 0; v20 < t_75; v20++) { tn_release(m_76); tn_del_round(dr_77);
tn_arr * t_78 = tn_del_arr_new((ks ? ks : &sv1), 0, 4, 5181, 16861102389);
v21 = t_78;
tn_arr * t_79 = v12->f0;
int64_t t_80 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16861102390, t_80, t_79->len);
S_game_data_Node * t_81 = ((S_game_data_Node * *)t_79->p)[t_80];
static const struct { int32_t len; char d[7]; } s_82 = { 6, { 105,110,112,117,116,115,0 } };
S_game_data_Node * t_83 = f_member_game_data(t_81, ((tn_str *)&s_82));
tn_arr * t_84 = f__items_shader_graph(t_83);
tn_arr * t_85 = t_84;
tn_side sv2; tn_side_enter(&sv2);
char *m_86 = tn_mark();
int64_t dr_87 = tn_del_in();
for (int64_t it_85 = 0; it_85 < t_85->len; it_85++) { tn_release(m_86); tn_del_round(dr_87);
v22 = ((S_game_data_Node * *)t_85->p)[it_85];
int32_t t_88 = v22->f0;
uint8_t t_89 = (t_88 != 3);
if (!t_89) {
tn_str * t_90 = v22->f1;
uint8_t t_91 = tn_map_find(v13, (int64_t)t_90, 1) != 0;
t_89 = (!t_91);
}
if (t_89) {
static const struct { int32_t len; char d[7]; } s_92 = { 6, { 110,111,100,101,32,39,0 } };
tn_arr * t_93 = v12->f0;
int64_t t_94 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_93->len, 0)) tn_panic(1, 16861102391, t_94, t_93->len);
S_game_data_Node * t_95 = ((S_game_data_Node * *)t_93->p)[t_94];
static const struct { int32_t len; char d[3]; } s_96 = { 2, { 105,100,0 } };
tn_str * t_97 = f__word_shader_graph(t_95, ((tn_str *)&s_96));
static const struct { int32_t len; char d[22]; } s_98 = { 21, { 39,58,32,109,105,115,115,105,110,103,32,105,110,112,117,116,32,110,111,100,101,0 } };
tn_str * t_99 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_92), t_97, ((tn_str *)&s_98) }, 3);
tn_str * t_100 = tn_keep_str(t_99, &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_101 = tn_alloc_in(&sv1, sizeof(V_93a359bc_284));
#else
tn_enum * t_101 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_284));
#endif
t_101->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_101)->f0 = t_100;
#else
((V_ea9277c9_284 *)t_101)->f0 = t_100;
#endif
tn_enum * t_102 = t_101;
tn_side_exit(&sv2);
tn_side_exit(&sv1);
tn_enum * t_103 = t_102;
tn_del_out(dr_77);
return t_103;
}
tn_str * t_104 = v22->f1;
int32_t t_105 = *(int32_t *)tn_map_at(v13, (int64_t)t_104, 1, 16861102392);
tn_del_alive(v21, 0, 16861102392);
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow_in(v21, 4, (ks ? ks : &sv1));
((int32_t *)v21->p)[v21->len++] = t_105;
tn_str * t_106 = v22->f1;
int32_t t_107 = *(int32_t *)tn_map_at(v13, (int64_t)t_106, 1, 16861102393);
int64_t t_108 = (int64_t)t_107;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v19->len, 0)) tn_panic(1, 16861102393, t_108, v19->len);
tn_arr * t_109 = ((tn_arr * *)v19->p)[t_108];
tn_del_alive(t_109, 0, 16861102393);
if (__builtin_expect(t_109->len == t_109->cap, 0)) tn_grow_in(t_109, 4, &sv1);
((int32_t *)t_109->p)[t_109->len++] = v20;
}
tn_release(m_86); tn_del_round(dr_87);
tn_side_exit(&sv2); tn_del_out(dr_87);
tn_arr * t_110 = v12->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_110->len == t_110->cap, 0)) tn_grow_in(t_110, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(t_110->len == t_110->cap, 0)) tn_grow_in(t_110, 4, (ks ? ks : &sv1));
#endif
((tn_arr * *)t_110->p)[t_110->len++] = v21;
}
tn_release(m_76); tn_del_round(dr_77);
}
tn_side_exit(&sv1); tn_del_out(dr_77);
tn_enum * t_111 = f_topological(v19);
tn_enum * t_112 = t_111;
switch (t_112->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v23 = ((V_caa9cd69_16 *)t_112)->f0;
#else
v23 = ((V_9cbc26ad_16 *)t_112)->f0;
#endif
v12->f3 = v23;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[26]; } s_113 = { 25, { 99,121,99,108,101,32,105,110,32,110,111,100,101,32,99,111,110,110,101,99,116,105,111,110,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_114 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_114 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_114->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_114)->f0 = ((tn_str *)&s_113);
#else
((V_ea9277c9_284 *)t_114)->f0 = ((tn_str *)&s_113);
#endif
return t_114;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[8]; } s_115 = { 7, { 111,117,116,112,117,116,115,0 } };
S_game_data_Node * t_116 = f_member_game_data(v0, ((tn_str *)&s_115));
v24 = t_116;
int32_t t_117 = v24->f0;
uint8_t t_118 = (t_117 != 5);
if (!t_118) {
static const struct { int32_t len; char d[6]; } s_119 = { 5, { 99,111,108,111,114,0 } };
S_game_data_Node * t_120 = f_member_game_data(v24, ((tn_str *)&s_119));
int32_t t_121 = t_120->f0;
t_118 = (t_121 != 3);
}
if (t_118) {
static const struct { int32_t len; char d[25]; } s_122 = { 24, { 99,111,108,111,114,32,111,117,116,112,117,116,32,105,115,32,114,101,113,117,105,114,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_123 = tn_alloc(sizeof(V_93a359bc_284));
#else
tn_enum * t_123 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_123->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_123)->f0 = ((tn_str *)&s_122);
#else
((V_ea9277c9_284 *)t_123)->f0 = ((tn_str *)&s_122);
#endif
return t_123;
}
tn_arr * t_124 = tn_del_arr_new(0, 0, 4, 5181, 16861102400);
v25 = t_124;
tn_arr * t_125 = v24->f2;
int32_t t_126 = t_125->len;
int32_t t_127 = t_126;
tn_side sv3; tn_side_enter(&sv3);
char *m_128 = tn_mark();
int64_t dr_129 = tn_del_in();
{
for (v26 = 0; v26 < t_127; v26++) { tn_release(m_128); tn_del_round(dr_129);
tn_arr * t_130 = v24->f2;
int64_t t_131 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)t_130->len, 0)) tn_panic(1, 16861102402, t_131, t_130->len);
tn_str * t_132 = ((tn_str * *)t_130->p)[t_131];
uint8_t t_133 = f__is_output_shader_graph(t_132, v6);
if ((!t_133)) {
static const struct { int32_t len; char d[21]; } s_134 = { 20, { 117,110,115,117,112,112,111,114,116,101,100,32,111,117,116,112,117,116,32,39,0 } };
tn_arr * t_135 = v24->f2;
int64_t t_136 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)t_135->len, 0)) tn_panic(1, 16861102402, t_136, t_135->len);
tn_str * t_137 = ((tn_str * *)t_135->p)[t_136];
static const struct { int32_t len; char d[2]; } s_138 = { 1, { 39,0 } };
tn_str * t_139 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_134), t_137, ((tn_str *)&s_138) }, 3);
tn_str * t_140 = tn_keep_str(t_139, &sv3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_141 = tn_alloc_in(&sv3, sizeof(V_93a359bc_284));
#else
tn_enum * t_141 = tn_alloc_in(&sv3, sizeof(V_ea9277c9_284));
#endif
t_141->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_141)->f0 = t_140;
#else
((V_ea9277c9_284 *)t_141)->f0 = t_140;
#endif
tn_enum * t_142 = t_141;
tn_side_exit(&sv3);
tn_enum * t_143 = t_142;
tn_del_out(dr_129);
return t_143;
}
tn_arr * t_144 = v24->f3;
int64_t t_145 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)t_144->len, 0)) tn_panic(1, 16861102403, t_145, t_144->len);
S_game_data_Node * t_146 = ((S_game_data_Node * *)t_144->p)[t_145];
int32_t t_147 = t_146->f0;
uint8_t t_148 = (t_147 != 3);
if (!t_148) {
tn_arr * t_149 = v24->f3;
int64_t t_150 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)t_149->len, 0)) tn_panic(1, 16861102403, t_150, t_149->len);
S_game_data_Node * t_151 = ((S_game_data_Node * *)t_149->p)[t_150];
tn_str * t_152 = t_151->f1;
uint8_t t_153 = tn_map_find(v13, (int64_t)t_152, 1) != 0;
t_148 = (!t_153);
}
if (t_148) {
static const struct { int32_t len; char d[9]; } s_154 = { 8, { 111,117,116,112,117,116,32,39,0 } };
tn_arr * t_155 = v24->f2;
int64_t t_156 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)t_155->len, 0)) tn_panic(1, 16861102403, t_156, t_155->len);
tn_str * t_157 = ((tn_str * *)t_155->p)[t_156];
static const struct { int32_t len; char d[16]; } s_158 = { 15, { 39,58,32,109,105,115,115,105,110,103,32,110,111,100,101,0 } };
tn_str * t_159 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_154), t_157, ((tn_str *)&s_158) }, 3);
tn_str * t_160 = tn_keep_str(t_159, &sv3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_161 = tn_alloc_in(&sv3, sizeof(V_93a359bc_284));
#else
tn_enum * t_161 = tn_alloc_in(&sv3, sizeof(V_ea9277c9_284));
#endif
t_161->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_161)->f0 = t_160;
#else
((V_ea9277c9_284 *)t_161)->f0 = t_160;
#endif
tn_enum * t_162 = t_161;
tn_side_exit(&sv3);
tn_enum * t_163 = t_162;
tn_del_out(dr_129);
return t_163;
}
tn_arr * t_164 = v24->f3;
int64_t t_165 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)t_164->len, 0)) tn_panic(1, 16861102404, t_165, t_164->len);
S_game_data_Node * t_166 = ((S_game_data_Node * *)t_164->p)[t_165];
tn_str * t_167 = t_166->f1;
int32_t t_168 = *(int32_t *)tn_map_at(v13, (int64_t)t_167, 1, 16861102404);
tn_del_alive(v25, 0, 16861102404);
if (__builtin_expect(v25->len == v25->cap, 0)) tn_grow_in(v25, 4, &sv3);
((int32_t *)v25->p)[v25->len++] = t_168;
tn_arr * t_169 = v5->f7;
tn_arr * t_170 = v24->f2;
int64_t t_171 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)t_170->len, 0)) tn_panic(1, 16861102405, t_171, t_170->len);
tn_str * t_172 = ((tn_str * *)t_170->p)[t_171];
tn_str * t_173 = tn_keep_str(t_172, &sv3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_169->len == t_169->cap, 0)) tn_grow_in(t_169, 8, &sv3);
#else
if (__builtin_expect(t_169->len == t_169->cap, 0)) tn_grow_in(t_169, 4, &sv3);
#endif
((tn_str * *)t_169->p)[t_169->len++] = t_173;
tn_arr * t_174 = v5->f8;
static const struct { int32_t len; char d[5]; } s_175 = { 4, { 115,103,95,110,0 } };
int64_t t_176 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v25->len, 0)) tn_panic(1, 16861102406, t_176, v25->len);
int32_t t_177 = ((int32_t *)v25->p)[t_176];
_Alignas(8) char b_178[72];
tn_str * t_179 = tn_str_int_at(b_178, t_177);
tn_str * t_180 = tn_concat(((tn_str *)&s_175), t_179);
tn_str * t_181 = tn_keep_str(t_180, &sv3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_174->len == t_174->cap, 0)) tn_grow_in(t_174, 8, &sv3);
#else
if (__builtin_expect(t_174->len == t_174->cap, 0)) tn_grow_in(t_174, 4, &sv3);
#endif
((tn_str * *)t_174->p)[t_174->len++] = t_181;
}
tn_release(m_128); tn_del_round(dr_129);
}
tn_side_exit(&sv3); tn_del_out(dr_129);
tn_arr * t_182 = v12->f0;
int32_t t_183 = t_182->len;
v5->f9 = t_183;
tn_arr * t_184 = tn_del_arr_new(0, 2, 1, 5188, 16861102409);
((tn_u8 *)t_184->p)[0] = 0;
((tn_u8 *)t_184->p)[1] = 1;
tn_arr * t_185 = t_184;
tn_side sv4; tn_side_enter_f(&sv4);
char *m_186 = tn_mark();
int64_t dr_187 = tn_del_in();
for (int64_t it_185 = 0; it_185 < t_185->len; it_185++) { tn_release(m_186); tn_del_round(dr_187); tn_side_round(&sv4);
v27 = ((tn_u8 *)t_185->p)[it_185];
tn_arr * t_188 = v12->f0;
int32_t t_189 = t_188->len;
tn_arr * t_190 = tn_del_arr_fill(t_189, &(uint8_t){ 0 }, 1, 5188, 16861102410);
v28 = t_190;
int32_t t_191 = v25->len;
int32_t t_192 = t_191;
int64_t l_193 = v25->len; void *d_193 = (void *)v25->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_192, l_193), 1), 1, 1.0)) {
for (v29 = 0; v29 < t_192; v29++) {
tn_arr * t_194 = v24->f2;
int64_t t_195 = (int64_t)v29;
if (__builtin_expect((uint64_t)t_195 >= (uint64_t)t_194->len, 0)) tn_panic(1, 16861102412, t_195, t_194->len);
tn_str * t_196 = ((tn_str * *)t_194->p)[t_195];
uint8_t t_197 = f__moves_shader_graph(t_196);
if ((t_197 == v27)) {
int32_t t_198 = ((int32_t *)d_193)[(int64_t)v29];
f__reach_shader_graph(v12, v28, t_198);
}
}
} else {
for (v29 = 0; v29 < t_192; v29++) {
tn_arr * t_199 = v24->f2;
int64_t t_200 = (int64_t)v29;
if (__builtin_expect((uint64_t)t_200 >= (uint64_t)t_199->len, 0)) tn_panic(1, 16861102412, t_200, t_199->len);
tn_str * t_201 = ((tn_str * *)t_199->p)[t_200];
uint8_t t_202 = f__moves_shader_graph(t_201);
if ((t_202 == v27)) {
int64_t t_203 = (int64_t)v29;
if (__builtin_expect((uint64_t)t_203 >= (uint64_t)l_193, 0)) tn_panic(1, 16861102412, t_203, l_193);
int32_t t_204 = ((int32_t *)d_193)[t_203];
f__reach_shader_graph(v12, v28, t_204);
}
}

}

tn_str * t_205;
tn_enum * t_206 = f__lines_shader_graph(v5, v12, v28, v27, 0);
tn_enum * t_207 = t_206;
switch (t_207->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v31 = ((V_93a359bc_21 *)t_207)->f0;
#else
v31 = ((V_ea9277c9_21 *)t_207)->f0;
#endif
t_205 = v31;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v30 = ((V_93a359bc_22 *)t_207)->f0;
#else
v30 = ((V_ea9277c9_22 *)t_207)->f0;
#endif
tn_str * t_208 = tn_keep_new(v30, &sv4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_209 = tn_alloc_in(&sv4, sizeof(V_93a359bc_284));
#else
tn_enum * t_209 = tn_alloc_in(&sv4, sizeof(V_ea9277c9_284));
#endif
t_209->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_209)->f0 = t_208;
#else
((V_ea9277c9_284 *)t_209)->f0 = t_208;
#endif
tn_enum * t_210 = t_209;
tn_side_exit(&sv4);
tn_enum * t_211 = t_210;
tn_del_out(dr_187);
return t_211;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v32 = t_205;
tn_str * t_212;
uint8_t t_213 = v2;
switch (t_213) {
case INT64_C(1):
{
tn_str * t_214;
tn_enum * t_215 = f__lines_shader_graph(v5, v12, v28, v27, 1);
tn_enum * t_216 = t_215;
switch (t_216->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v34 = ((V_93a359bc_21 *)t_216)->f0;
#else
v34 = ((V_ea9277c9_21 *)t_216)->f0;
#endif
t_214 = v34;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v33 = ((V_93a359bc_22 *)t_216)->f0;
tn_enum * t_217 = tn_alloc(sizeof(V_93a359bc_284));
#else
v33 = ((V_ea9277c9_22 *)t_216)->f0;
tn_enum * t_217 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_217->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_217)->f0 = v33;
#else
((V_ea9277c9_284 *)t_217)->f0 = v33;
#endif
tn_enum * t_218 = t_217;
tn_side_drop(&sv4);
tn_enum * t_219 = t_218;
tn_del_out(dr_187);
return t_219;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_212 = t_214;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_220 = { 0, { 0 } };
t_212 = ((tn_str *)&s_220);
break;
}
}
v35 = t_212;
if (v27) {
tn_str * t_221 = tn_keep_new(v32, &sv4);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv4, (void *)(v5->f3), D); }
v5->f3 = t_221;
tn_str * t_222 = tn_keep_new(v35, &sv4);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv4, (void *)(v5->f4), D); }
v5->f4 = t_222;
} else {
tn_str * t_223 = tn_keep_new(v32, &sv4);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv4, (void *)(v5->f1), D); }
v5->f1 = t_223;
tn_str * t_224 = tn_keep_new(v35, &sv4);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in(&sv4, (void *)(v5->f2), D); }
v5->f2 = t_224;
}
}
tn_release(m_186); tn_del_round(dr_187); tn_side_round(&sv4);
tn_side_exit(&sv4); tn_del_out(dr_187);
tn_enum * t_225 = f__check_rest(v5, v0, v12);
tn_enum * t_226 = t_225;
switch (t_226->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v36 = ((V_93a359bc_13 *)t_226)->f0;
tn_enum * t_227 = tn_alloc(sizeof(V_93a359bc_284));
#else
v36 = ((V_ea9277c9_13 *)t_226)->f0;
tn_enum * t_227 = tn_alloc(sizeof(V_ea9277c9_284));
#endif
t_227->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_284 *)t_227)->f0 = v36;
#else
((V_ea9277c9_284 *)t_227)->f0 = v36;
#endif
return t_227;
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_228 = tn_alloc(sizeof(V_f1efe33b));
#else
tn_enum * t_228 = tn_alloc(sizeof(V_42043b99));
#endif
t_228->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_f1efe33b *)t_228)->f0 = v5;
#else
((V_42043b99 *)t_228)->f0 = v5;
#endif
return t_228;
}
static tn_str * f__part_shader_graph(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16861102436, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
tn_str * t_3 = f_fixed_answer(((double)t_2), 6);
return t_3;
}
static tn_enum * f_filled(tn_str * v0, tn_str * v1, tn_str * v2, int32_t v3, uint8_t v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
tn_str * v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
static const struct { int32_t len; char d[9]; } s_1 = { 8, { 115,103,95,102,105,114,115,116,0 } };
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 115,103,95,115,101,99,111,110,100,0 } };
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 115,103,95,116,104,105,114,100,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 115,103,95,102,111,117,114,116,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(4, 8, 16861102444);
#else
tn_arr * t_5 = tn_arr_new(4, 4, 16861102444);
#endif
((tn_str * *)t_5->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_5->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_5->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_5->p)[3] = ((tn_str *)&s_4);
v6 = t_5;
int32_t t_6 = v5->len;
v7 = (t_6 / 4);
uint8_t t_7 = (v7 > 4);
if (!t_7) {
t_7 = (v7 != v3);
}
if (t_7) {
static const struct { int32_t len; char d[38]; } s_8 = { 37, { 97,32,114,101,103,105,111,110,32,102,111,114,32,101,97,99,104,32,116,101,120,116,117,114,101,32,105,115,32,114,101,113,117,105,114,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_22 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_10)))) {
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_12)->f0 = ((tn_str *)&s_11);
#else
((V_ea9277c9_21 *)t_12)->f0 = ((tn_str *)&s_11);
#endif
return t_12;
}
static const struct { int32_t len; char d[10]; } s_13 = { 9, { 47,42,103,114,97,112,104,42,47,0 } };
uint8_t t_14 = tn_find(v0, ((tn_str *)&s_13)) >= 0;
if ((!t_14)) {
static const struct { int32_t len; char d[36]; } s_15 = { 35, { 116,104,101,32,115,104,97,100,101,114,32,104,97,115,32,110,111,32,112,108,97,99,101,32,102,111,114,32,97,32,103,114,97,112,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_16 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_16 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_16->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_16)->f0 = ((tn_str *)&s_15);
#else
((V_ea9277c9_22 *)t_16)->f0 = ((tn_str *)&s_15);
#endif
return t_16;
}
tn_str * t_17;
uint8_t t_18 = v4;
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 102,108,111,97,116,50,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 118,101,99,50,0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v8 = t_17;
static const struct { int32_t len; char d[24]; } s_21 = { 23, { 10,35,100,101,102,105,110,101,32,83,71,95,83,65,77,80,76,69,40,117,118,41,32,0 } };
static const struct { int32_t len; char d[11]; } s_22 = { 10, { 115,103,95,112,105,99,116,117,114,101,0 } };
static const struct { int32_t len; char d[3]; } s_23 = { 2, { 117,118,0 } };
tn_str * t_24 = f__look_shader_graph(((tn_str *)&s_22), ((tn_str *)&s_23), v4);
static const struct { int32_t len; char d[2]; } s_25 = { 1, { 10,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_21), t_24, ((tn_str *)&s_25) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_27 = tn_arr_new(1, 8, 16861102450);
#else
tn_arr * t_27 = tn_arr_new(1, 4, 16861102450);
#endif
((tn_str * *)t_27->p)[0] = t_26;
v9 = t_27;
int32_t t_28 = v7;
tn_side sv0; tn_side_enter(&sv0);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
{
for (v10 = 0; v10 < t_28; v10++) { tn_release(m_29); tn_del_round(dr_30);
v11 = (4 * v10);
int64_t t_31 = ((int64_t)v11 + (int64_t)2);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v5->len, 0)) tn_panic(1, 16861102453, t_31, v5->len);
float t_32 = ((float *)v5->p)[t_31];
int64_t t_33 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v5->len, 0)) tn_panic(1, 16861102453, t_33, v5->len);
float t_34 = ((float *)v5->p)[t_33];
tn_str * t_35 = f_fixed_answer(((double)(t_32 - t_34)), 6);
v12 = t_35;
int64_t t_36 = ((int64_t)v11 + (int64_t)3);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v5->len, 0)) tn_panic(1, 16861102454, t_36, v5->len);
float t_37 = ((float *)v5->p)[t_36];
int64_t t_38 = ((int64_t)v11 + (int64_t)1);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v5->len, 0)) tn_panic(1, 16861102454, t_38, v5->len);
float t_39 = ((float *)v5->p)[t_38];
tn_str * t_40 = f_fixed_answer(((double)(t_37 - t_39)), 6);
v13 = t_40;
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_42 = { 1, { 40,0 } };
tn_str * t_43 = f__part_shader_graph(v5, v11);
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 44,0 } };
tn_str * t_45 = f__part_shader_graph(v5, (v11 + 1));
static const struct { int32_t len; char d[13]; } s_46 = { 12, { 41,43,102,114,97,99,116,40,117,118,41,42,0 } };
static const struct { int32_t len; char d[2]; } s_47 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 44,0 } };
static const struct { int32_t len; char d[3]; } s_49 = { 2, { 41,41,0 } };
tn_str * t_50 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v8, ((tn_str *)&s_42), t_43, ((tn_str *)&s_44), t_45, ((tn_str *)&s_46), v8, ((tn_str *)&s_47), v12, ((tn_str *)&s_48), v13, ((tn_str *)&s_49) }, 13);
v14 = t_50;
static const struct { int32_t len; char d[19]; } s_51 = { 18, { 35,100,101,102,105,110,101,32,83,71,95,84,69,88,84,85,82,69,0 } };
_Alignas(8) char b_52[72];
tn_str * t_53 = tn_str_int_at(b_52, v10);
static const struct { int32_t len; char d[6]; } s_54 = { 5, { 40,117,118,41,32,0 } };
int64_t t_55 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v6->len, 0)) tn_panic(1, 16861102456, t_55, v6->len);
tn_str * t_56 = ((tn_str * *)v6->p)[t_55];
tn_str * t_57 = f__look_shader_graph(t_56, v14, v4);
static const struct { int32_t len; char d[2]; } s_58 = { 1, { 10,0 } };
tn_str * t_59 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_51), t_53, ((tn_str *)&s_54), t_57, ((tn_str *)&s_58) }, 5);
tn_str * t_60 = tn_keep_str(t_59, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow_in(v9, 8, &sv0);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow_in(v9, 4, &sv0);
#endif
((tn_str * *)v9->p)[v9->len++] = t_60;
}
tn_release(m_29); tn_del_round(dr_30);
}
tn_side_exit(&sv0); tn_del_out(dr_30);
static const struct { int32_t len; char d[8]; } s_61 = { 7, { 114,101,116,117,114,110,32,0 } };
static const struct { int32_t len; char d[2]; } s_62 = { 1, { 59,0 } };
tn_str * t_63 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_61), v2, ((tn_str *)&s_62) }, 4);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((tn_str * *)v9->p)[v9->len++] = t_63;
static const struct { int32_t len; char d[10]; } s_64 = { 9, { 47,42,103,114,97,112,104,42,47,0 } };
static const struct { int32_t len; char d[1]; } s_65 = { 0, { 0 } };
tn_str * t_66 = tn_join(v9, ((tn_str *)&s_65));
tn_str * t_67 = tn_replace(v0, ((tn_str *)&s_64), t_66, 16861102459);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_68->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_68)->f0 = t_67;
#else
((V_ea9277c9_21 *)t_68)->f0 = t_67;
#endif
return t_68;
}
static inline tn_str * f__look_shader_graph(tn_str * v0, tn_str * v1, uint8_t v2) {
tn_str * t_1;
uint8_t t_2 = v2;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 46,115,97,109,112,108,101,40,0 } };
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 95,115,97,109,112,108,101,114,44,0 } };
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 41,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_3), v0, ((tn_str *)&s_4), v1, ((tn_str *)&s_5) }, 6);
t_1 = t_6;
break;
}
default: {
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 116,101,120,116,117,114,101,40,0 } };
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 41,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_7), v0, ((tn_str *)&s_8), v1, ((tn_str *)&s_9) }, 5);
t_1 = t_10;
break;
}
}
return t_1;
}
static inline tn_str * f_usual_shader_graph(tn_str * v0) {
static const struct { int32_t len; char d[24]; } s_1 = { 23, { 123,34,118,101,114,115,105,111,110,34,58,49,44,34,100,111,109,97,105,110,34,58,34,0 } };
static const struct { int32_t len; char d[88]; } s_2 = { 87, { 34,44,34,110,111,100,101,115,34,58,91,123,34,105,100,34,58,34,105,110,112,117,116,34,44,34,111,112,34,58,34,105,110,112,117,116,34,44,34,112,111,115,105,116,105,111,110,34,58,91,52,48,44,54,48,93,125,93,44,34,111,117,116,112,117,116,115,34,58,123,34,99,111,108,111,114,34,58,34,105,110,112,117,116,34,125,125,0 } };
tn_str * t_3 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2) }, 3);
return t_3;
}
static inline double f_f32_from_core(uint64_t v0) { return x_fdg_encoding_f32_from(v0); }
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
v3 = ((V_93a359bc_386 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_20));
#else
v3 = ((V_ea9277c9_386 *)t_3)->f0;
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 19444793368, t_6, v0->len);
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
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 19444793370, t_11, v0->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_13, 0)) tn_panic(1, 19444793374, t_15, l_13);
int32_t t_16 = ((tn_u8 *)d_13)[t_15];
t_14 = (t_16 >= 48);
}
uint8_t t_17 = t_14;
if (t_17) {
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_13, 0)) tn_panic(1, 19444793374, t_18, l_13);
int32_t t_19 = ((tn_u8 *)d_13)[t_18];
t_17 = (t_19 <= 57);
}
if (!t_17) break;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_13, 0)) tn_panic(1, 19444793375, t_20, l_13);
int32_t t_21 = ((tn_u8 *)d_13)[t_20];
v10 = (t_21 - 48);
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(v6, v7, &t_22), 0)) tn_panic(217, 19444793376, 0, 0);
uint8_t t_23 = (t_22 >= 18);
if (t_23) {
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(v6, v7, &t_24), 0)) tn_panic(217, 19444793376, 0, 0);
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
tn_arr * t_39 = tn_arr_slice(v0, v1, (int64_t)v2, 1, 5176, 19444793384);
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
static tn_enum * f_whole_data_fields(S_game_data_Node * v0, int64_t v1) {
tn_str * v2;
int64_t v3;
tn_enum * t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 == 2);
switch (t_3) {
case INT64_C(1):
{
tn_enum * t_4;
tn_str * t_5 = v0->f1;
tn_arr * t_6 = f_bytes_of_game_data(t_5);
tn_str * t_7 = v0->f1;
int32_t t_8 = t_7->len;
tn_enum * t_9 = f__whole_data_fields(t_6, 0, t_8);
tn_enum * t_10 = t_9;
switch (t_10->tag) {
case INT64_C(0):
{
v3 = ((V_ccf3b86e *)t_10)->f0;
tn_enum * t_11 = tn_alloc(sizeof(V_ccf3b86e));
t_11->tag = 0;
((V_ccf3b86e *)t_11)->f0 = v3;
t_4 = t_11;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc_20 *)t_10)->f0;
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_20));
#else
v2 = ((V_ea9277c9_20 *)t_10)->f0;
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_20));
#endif
t_12->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_20 *)t_12)->f0 = v2;
#else
((V_ea9277c9_20 *)t_12)->f0 = v2;
#endif
return t_12;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_1 = t_4;
break;
}
default: {
tn_enum * t_13 = tn_alloc(sizeof(V_ccf3b86e));
t_13->tag = 0;
((V_ccf3b86e *)t_13)->f0 = v1;
t_1 = t_13;
break;
}
}
return t_1;
}
static tn_enum * f_whole_in_data_fields(S_game_data_Node * v0, tn_str * v1, int64_t v2) {
S_game_data_Node * t_1 = f_member_game_data(v0, v1);
tn_enum * t_2 = f_whole_data_fields(t_1, v2);
return t_2;
}
static inline uint8_t f_flag_in(S_game_data_Node * v0, tn_str * v1, uint8_t v2) {
S_game_data_Node * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_game_data_Node * t_2 = f_member_game_data(v0, v1);
v3 = t_2;
uint8_t t_3;
int32_t t_4 = v3->f0;
uint8_t t_5 = (t_4 == 1);
switch (t_5) {
case INT64_C(1):
{
tn_str * t_6 = v3->f1;
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 116,114,117,101,0 } };
t_3 = ((uint8_t)tn_streq(t_6, ((tn_str *)&s_7)));
break;
}
default: {
t_3 = v2;
break;
}
}
uint8_t t_8 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static inline S_places__Split f__split_places(double v0, int32_t v1) {
double v2;
uint64_t v3;
double v4;
int32_t v5;
double v6;
int32_t v7;
double v8;
double v9;
double v10;
tn_u128 v11;
tn_u128 v12;
tn_u128 v13;
if ((v0 != v0)) {
return ((S_places__Split){ .f0 = ((uint64_t)UINT64_C(0)), .f1 = 0, .f2 = 0 });
}
double t_1 = fabs(v0);
double t_2 = tn_min_f64(t_1, (1.8e19));
v2 = t_2;
double t_3 = floor(v2);
uint64_t t_4 = tn_f2u(t_3);
v3 = t_4;
double t_5 = floor(v2);
v4 = (v2 - t_5);
S_0globals * t_6 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_7 = t_6->f263;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 19461570576, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
v5 = t_9;
v6 = (v4 * ((double)v5));
double t_10 = floor(v6);
int32_t t_11 = tn_f2i32(t_10);
v7 = t_11;
v8 = (v6 - ((double)v7));
double t_12 = (v8 - (0.5));
double t_13 = fabs(t_12);
if ((t_13 < (1e-6))) {
double t_14 = floor((v4 * (281474976710656.0)));
v9 = t_14;
v10 = (((v4 * (281474976710656.0)) - v9) * (281474976710656.0));
uint64_t t_15 = tn_f2u(v9);
uint64_t t_16 = tn_f2u(v10);
tn_u128 t_17 = (((tn_u128)((tn_u128)((tn_u128)((tn_u128)t_15)) << (48 & 127))) + ((tn_u128)((tn_u128)t_16))) * ((tn_u128)((tn_i128)v5));
v11 = t_17;
uint64_t t_18 = ((uint64_t)(v11 >> (96 & 127)));
if (__builtin_expect(t_18 > INT32_MAX, 0)) tn_panic(117, 19461570585, t_18, 4);
v7 = ((int32_t)t_18);
v12 = (v11 - ((tn_u128)((tn_u128)((tn_u128)((tn_i128)v7)) << (96 & 127))));
v13 = ((tn_u128)((tn_u128)((tn_u128)((tn_u128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(1)))) << (95 & 127)));
uint8_t t_19 = (v12 > v13);
if (!t_19) {
uint8_t t_20 = (v12 == v13);
if (t_20) {
int32_t t_21;
uint8_t t_22 = (v1 > 0);
switch (t_22) {
case INT64_C(1):
{
t_21 = (v7 % 2);
break;
}
default: {
uint64_t t_23 = UINT64_C(2);
if (__builtin_expect(t_23 == 0, 0)) tn_panic(2, 19461570588, 0, 0);
uint64_t t_24 = (v3 % t_23);
if (__builtin_expect(t_24 > INT32_MAX, 0)) tn_panic(117, 19461570588, t_24, 4);
t_21 = ((int32_t)t_24);
break;
}
}
t_20 = (t_21 == 1);
}
t_19 = t_20;
}
if (t_19) {
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_25), 0)) tn_panic(217, 19461570588, 0, 0);
v7 = t_25;
}
} else {
if ((v8 > (0.5))) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_26), 0)) tn_panic(217, 19461570589, 0, 0);
v7 = t_26;
}
}
if ((v7 == v5)) {
v7 = 0;
v3 = (v3 + ((uint64_t)UINT64_C(1)));
}
return ((S_places__Split){ .f0 = v3, .f1 = v7, .f2 = ((uint8_t)tn_lt_f64(v0, (0.0))) });
}
static inline tn_str * f__tail_places(int32_t v0, int32_t v1) {
tn_str * v2;
tn_str * t_1 = tn_str_int(v0);
v2 = t_1;
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 46,0 } };
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 48,48,48,48,48,48,48,48,48,0 } };
int32_t t_4 = v2->len;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, t_4, &t_5), 0)) tn_panic(217, 19461570599, 0, 0);
tn_str * t_6 = tn_slice(((tn_str *)&s_3), 0, (int64_t)t_5, 19461570599);
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_6, v2 }, 3);
return t_7;
}
static tn_str * f_fixed_places(double v0, int32_t v1) {
S_places__Split v2;
S_places__Split t_1 = f__split_places(v0, v1);
v2 = t_1;
tn_str * t_2;
uint8_t t_3 = v2.f2;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 45,0 } };
t_2 = ((tn_str *)&s_5);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
t_2 = ((tn_str *)&s_6);
break;
}
}
uint64_t t_7 = v2.f0;
tn_str * t_8 = tn_str_u64(t_7);
tn_str * t_9;
uint8_t t_10 = (v1 > 0);
switch (t_10) {
case INT64_C(1):
{
int32_t t_11 = v2.f1;
tn_str * t_12 = f__tail_places(t_11, v1);
t_9 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_9 = ((tn_str *)&s_13);
break;
}
}
tn_str * t_14 = tn_concat_n((tn_str *[]){ t_2, t_8, t_9 }, 3);
return t_14;
}
static tn_str * f_fixed_answer(double v0, int32_t v1) {
tn_str * t_1;
uint8_t t_2 = (v0 == (0.0));
if (t_2) {
t_2 = ((uint8_t)tn_lt_f64(((1.0) / v0), (0.0)));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 45,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
t_1 = ((tn_str *)&s_5);
break;
}
}
tn_str * t_6 = f_fixed_places(v0, v1);
tn_str * t_7 = tn_concat(t_1, t_6);
return t_7;
}
static inline void * f_out_core(void) { return x_fdg_json_out(); }
static inline void f_text_core(void * v0, tn_str * v1, int64_t v2) { x_fdg_json_text(v0, (const char *)v1->d, v2); }
static inline tn_str * f_take_core(void * v0) { return tn_from_cstr(x_fdg_json_take(v0)); }
static inline float f_f32_from_core_n(int64_t v0) { return x_fdg_reflect_f32_from(v0); }
static inline int64_t f_signed_core(int64_t v0) {
if ((v0 >= INT64_C(2147483648))) {
return (v0 - INT64_C(4294967296));
}
return v0;
}
static inline S_shader_nodes_Language * f_language(uint8_t v0) {
S_shader_nodes_Language * t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 102,108,111,97,116,50,0 } };
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 102,108,111,97,116,51,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 102,108,111,97,116,52,0 } };
S_shader_nodes_Language * t_6 = tn_alloc(sizeof(S_shader_nodes_Language));
t_6->f0 = v0;
t_6->f1 = ((tn_str *)&s_3);
t_6->f2 = ((tn_str *)&s_4);
t_6->f3 = ((tn_str *)&s_5);
t_1 = t_6;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 118,101,99,50,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 118,101,99,51,0 } };
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 118,101,99,52,0 } };
S_shader_nodes_Language * t_10 = tn_alloc(sizeof(S_shader_nodes_Language));
t_10->f0 = v0;
t_10->f1 = ((tn_str *)&s_7);
t_10->f2 = ((tn_str *)&s_8);
t_10->f3 = ((tn_str *)&s_9);
t_1 = t_10;
break;
}
}
return t_1;
}
static inline tn_str * f__away_shader_nodes(tn_str * v0, tn_str * v1) {
static const struct { int32_t len; char d[6]; } s_1 = { 5, { 40,109,105,120,40,0 } };
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 40,45,49,46,48,41,44,0 } };
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 40,49,46,48,41,44,115,116,101,112,40,0 } };
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 40,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[12]; } s_5 = { 11, { 41,41,42,109,97,120,40,97,98,115,40,0 } };
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 41,44,0 } };
static const struct { int32_t len; char d[12]; } s_7 = { 11, { 40,48,46,48,48,48,48,49,41,41,41,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2), v0, ((tn_str *)&s_3), v0, ((tn_str *)&s_4), v1, ((tn_str *)&s_5), v1, ((tn_str *)&s_6), v0, ((tn_str *)&s_7) }, 13);
return t_8;
}
static inline tn_str * f__unit_shader_nodes(tn_str * v0) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 40,0 } };
static const struct { int32_t len; char d[13]; } s_2 = { 12, { 47,109,97,120,40,108,101,110,103,116,104,40,0 } };
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 41,44,48,46,48,48,48,48,49,41,41,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2), v0, ((tn_str *)&s_3) }, 5);
return t_4;
}
static tn_str * f__lattice_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, uint8_t v2, tn_arr * v3) {
int32_t v4;
tn_str * v5;
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v4 = 0; v4 < 4; v4++) { tn_release(m_1); tn_del_round(dr_2);
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 95,104,0 } };
_Alignas(8) char b_4[72];
tn_str * t_5 = tn_str_int_at(b_4, v4);
tn_str * t_6 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_3), t_5 }, 3);
v5 = t_6;
tn_str * t_7 = v0->f1;
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 40,0 } };
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, (v4 % 2));
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 46,48,44,0 } };
_Alignas(8) char b_12[72];
tn_str * t_13 = tn_str_int_at(b_12, (v4 / 2));
static const struct { int32_t len; char d[4]; } s_14 = { 3, { 46,48,41,0 } };
tn_str * t_15 = tn_concat_n((tn_str *[]){ t_7, ((tn_str *)&s_8), t_10, ((tn_str *)&s_11), t_13, ((tn_str *)&s_14) }, 6);
v6 = t_15;
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 102,108,111,97,116,32,0 } };
static const struct { int32_t len; char d[16]; } s_17 = { 15, { 61,102,114,97,99,116,40,115,105,110,40,100,111,116,40,0 } };
static const struct { int32_t len; char d[4]; } s_18 = { 3, { 95,105,43,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 44,0 } };
tn_str * t_20 = v0->f1;
static const struct { int32_t len; char d[30]; } s_21 = { 29, { 40,49,50,55,46,49,44,51,49,49,46,55,41,41,41,42,52,51,55,53,56,46,53,52,53,51,41,59,10,0 } };
tn_str * t_22 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_16), v5, ((tn_str *)&s_17), v1, ((tn_str *)&s_18), v6, ((tn_str *)&s_19), t_20, ((tn_str *)&s_21) }, 9);
tn_str * t_23 = tn_keep_ks(t_22, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v3->p)[v3->len++] = t_23;
if (v2) {
static const struct { int32_t len; char d[6]; } s_24 = { 5, { 61,100,111,116,40,0 } };
tn_str * t_25 = v0->f1;
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 40,99,111,115,40,0 } };
static const struct { int32_t len; char d[17]; } s_27 = { 16, { 42,54,46,50,56,51,49,56,53,51,41,44,115,105,110,40,0 } };
static const struct { int32_t len; char d[14]; } s_28 = { 13, { 42,54,46,50,56,51,49,56,53,51,41,41,44,0 } };
static const struct { int32_t len; char d[4]; } s_29 = { 3, { 95,102,45,0 } };
static const struct { int32_t len; char d[4]; } s_30 = { 3, { 41,59,10,0 } };
tn_str * t_31 = tn_concat_n((tn_str *[]){ v5, ((tn_str *)&s_24), t_25, ((tn_str *)&s_26), v5, ((tn_str *)&s_27), v5, ((tn_str *)&s_28), v1, ((tn_str *)&s_29), v6, ((tn_str *)&s_30) }, 12);
tn_str * t_32 = tn_keep_ks(t_31, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v3->p)[v3->len++] = t_32;
}
}
tn_release(m_1); tn_del_round(dr_2);
}
tn_side_exit(&sv0); tn_del_out(dr_2);
static const struct { int32_t len; char d[4]; } s_33 = { 3, { 95,102,61,0 } };
static const struct { int32_t len; char d[4]; } s_34 = { 3, { 95,102,42,0 } };
static const struct { int32_t len; char d[13]; } s_35 = { 12, { 95,102,42,40,51,46,48,45,50,46,48,42,0 } };
static const struct { int32_t len; char d[6]; } s_36 = { 5, { 95,102,41,59,10,0 } };
tn_str * t_37 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_33), v1, ((tn_str *)&s_34), v1, ((tn_str *)&s_35), v1, ((tn_str *)&s_36) }, 8);
tn_str * t_38 = tn_keep_ks(t_37, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_38;
tn_str * t_39 = v0->f3;
static const struct { int32_t len; char d[10]; } s_40 = { 9, { 40,109,105,120,40,109,105,120,40,0 } };
static const struct { int32_t len; char d[5]; } s_41 = { 4, { 95,104,48,44,0 } };
static const struct { int32_t len; char d[5]; } s_42 = { 4, { 95,104,49,44,0 } };
static const struct { int32_t len; char d[11]; } s_43 = { 10, { 95,102,46,120,41,44,109,105,120,40,0 } };
static const struct { int32_t len; char d[5]; } s_44 = { 4, { 95,104,50,44,0 } };
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 95,104,51,44,0 } };
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 95,102,46,120,41,44,0 } };
static const struct { int32_t len; char d[6]; } s_47 = { 5, { 95,102,46,121,41,0 } };
tn_str * t_48;
uint8_t t_49 = v2;
switch (t_49) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s_50 = { 8, { 42,48,46,53,43,48,46,53,0 } };
t_48 = ((tn_str *)&s_50);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_51 = { 0, { 0 } };
t_48 = ((tn_str *)&s_51);
break;
}
}
static const struct { int32_t len; char d[2]; } s_52 = { 1, { 41,0 } };
tn_str * t_53 = tn_concat_n((tn_str *[]){ t_39, ((tn_str *)&s_40), v1, ((tn_str *)&s_41), v1, ((tn_str *)&s_42), v1, ((tn_str *)&s_43), v1, ((tn_str *)&s_44), v1, ((tn_str *)&s_45), v1, ((tn_str *)&s_46), v1, ((tn_str *)&s_47), t_48, ((tn_str *)&s_52) }, 18);
return t_53;
}
static tn_str * f__cells_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_arr * v2) {
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f1;
v3 = t_1;
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 102,108,111,97,116,32,0 } };
static const struct { int32_t len; char d[59]; } s_3 = { 58, { 95,100,61,56,46,48,59,10,102,111,114,40,105,110,116,32,115,121,61,45,49,59,115,121,60,61,49,59,43,43,115,121,41,102,111,114,40,105,110,116,32,115,120,61,45,49,59,115,120,60,61,49,59,43,43,115,120,41,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_str * t_5 = tn_keep_ks(t_4, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_5;
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 123,0 } };
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 32,99,101,108,108,61,0 } };
static const struct { int32_t len; char d[24]; } s_8 = { 23, { 40,102,108,111,97,116,40,115,120,41,44,102,108,111,97,116,40,115,121,41,41,59,32,0 } };
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 32,113,61,0 } };
static const struct { int32_t len; char d[10]; } s_10 = { 9, { 95,105,43,99,101,108,108,59,32,0 } };
static const struct { int32_t len; char d[14]; } s_11 = { 13, { 32,104,61,102,114,97,99,116,40,115,105,110,40,0 } };
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 40,100,111,116,40,113,44,0 } };
static const struct { int32_t len; char d[22]; } s_13 = { 21, { 40,49,50,55,46,49,44,51,49,49,46,55,41,41,44,100,111,116,40,113,44,0 } };
static const struct { int32_t len; char d[31]; } s_14 = { 30, { 40,50,54,57,46,53,44,49,56,51,46,51,41,41,41,41,42,52,51,55,53,56,46,53,52,53,51,41,59,32,0 } };
tn_str * t_15 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), v3, ((tn_str *)&s_7), v3, ((tn_str *)&s_8), v3, ((tn_str *)&s_9), v1, ((tn_str *)&s_10), v3, ((tn_str *)&s_11), v3, ((tn_str *)&s_12), v3, ((tn_str *)&s_13), v3, ((tn_str *)&s_14) }, 17);
tn_str * t_16 = tn_keep_ks(t_15, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_16;
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 95,100,61,109,105,110,40,0 } };
static const struct { int32_t len; char d[18]; } s_18 = { 17, { 95,100,44,108,101,110,103,116,104,40,99,101,108,108,43,104,45,0 } };
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 95,102,41,41,59,125,10,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_17), v1, ((tn_str *)&s_18), v1, ((tn_str *)&s_19) }, 6);
tn_str * t_21 = tn_keep_ks(t_20, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_21;
tn_str * t_22 = v0->f3;
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_24 = { 3, { 95,100,41,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ t_22, ((tn_str *)&s_23), v1, ((tn_str *)&s_24) }, 4);
return t_25;
}
static tn_str * f__relief_shader_nodes(S_shader_nodes_Language * v0, tn_arr * v1, tn_str * v2, tn_arr * v3) {
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f2;
v4 = t_1;
tn_str * t_2;
uint8_t t_3 = v0->f0;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 100,102,100,120,0 } };
t_2 = ((tn_str *)&s_5);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 100,70,100,120,0 } };
t_2 = ((tn_str *)&s_6);
break;
}
}
v5 = t_2;
tn_str * t_7;
uint8_t t_8 = v0->f0;
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 100,102,100,121,0 } };
t_7 = ((tn_str *)&s_10);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 100,70,100,121,0 } };
t_7 = ((tn_str *)&s_11);
break;
}
}
v6 = t_7;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 32,0 } };
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 95,112,61,0 } };
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 40,0 } };
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 21491613746, t_15, v1->len);
tn_str * t_16 = ((tn_str * *)v1->p)[t_15];
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 46,120,121,122,41,44,32,0 } };
static const struct { int32_t len; char d[4]; } s_18 = { 3, { 95,113,61,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 40,0 } };
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 21491613746, t_20, v1->len);
tn_str * t_21 = ((tn_str * *)v1->p)[t_20];
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 46,120,121,122,41,59,10,0 } };
tn_str * t_23 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_12), v2, ((tn_str *)&s_13), v5, ((tn_str *)&s_14), t_16, ((tn_str *)&s_17), v2, ((tn_str *)&s_18), v6, ((tn_str *)&s_19), t_21, ((tn_str *)&s_22) }, 14);
tn_str * t_24 = tn_keep_ks(t_23, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_24;
static const struct { int32_t len; char d[7]; } s_25 = { 6, { 102,108,111,97,116,32,0 } };
static const struct { int32_t len; char d[11]; } s_26 = { 10, { 95,100,61,108,101,110,103,116,104,40,0 } };
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 21491613747, t_27, v1->len);
tn_str * t_28 = ((tn_str * *)v1->p)[t_27];
static const struct { int32_t len; char d[8]; } s_29 = { 7, { 46,120,121,122,41,59,10,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), v2, ((tn_str *)&s_26), t_28, ((tn_str *)&s_29) }, 5);
tn_str * t_31 = tn_keep_ks(t_30, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_31;
static const struct { int32_t len; char d[2]; } s_32 = { 1, { 32,0 } };
static const struct { int32_t len; char d[4]; } s_33 = { 3, { 95,110,61,0 } };
static const struct { int32_t len; char d[19]; } s_34 = { 18, { 95,100,62,48,46,48,48,48,48,48,48,48,48,48,48,48,49,63,0 } };
int64_t t_35 = (int64_t)1;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 21491613748, t_35, v1->len);
tn_str * t_36 = ((tn_str * *)v1->p)[t_35];
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 46,120,121,122,47,0 } };
static const struct { int32_t len; char d[4]; } s_38 = { 3, { 95,100,58,0 } };
static const struct { int32_t len; char d[16]; } s_39 = { 15, { 40,48,46,48,44,49,46,48,44,48,46,48,41,59,10,0 } };
tn_str * t_40 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_32), v2, ((tn_str *)&s_33), v2, ((tn_str *)&s_34), t_36, ((tn_str *)&s_37), v2, ((tn_str *)&s_38), v4, ((tn_str *)&s_39) }, 12);
tn_str * t_41 = tn_keep_ks(t_40, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_41;
static const struct { int32_t len; char d[2]; } s_42 = { 1, { 32,0 } };
static const struct { int32_t len; char d[10]; } s_43 = { 9, { 95,114,61,99,114,111,115,115,40,0 } };
static const struct { int32_t len; char d[4]; } s_44 = { 3, { 95,113,44,0 } };
static const struct { int32_t len; char d[6]; } s_45 = { 5, { 95,110,41,44,32,0 } };
static const struct { int32_t len; char d[10]; } s_46 = { 9, { 95,116,61,99,114,111,115,115,40,0 } };
static const struct { int32_t len; char d[4]; } s_47 = { 3, { 95,110,44,0 } };
static const struct { int32_t len; char d[6]; } s_48 = { 5, { 95,112,41,59,10,0 } };
tn_str * t_49 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_42), v2, ((tn_str *)&s_43), v2, ((tn_str *)&s_44), v2, ((tn_str *)&s_45), v2, ((tn_str *)&s_46), v2, ((tn_str *)&s_47), v2, ((tn_str *)&s_48) }, 14);
tn_str * t_50 = tn_keep_ks(t_49, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_50;
static const struct { int32_t len; char d[8]; } s_51 = { 7, { 95,100,61,100,111,116,40,0 } };
static const struct { int32_t len; char d[4]; } s_52 = { 3, { 95,112,44,0 } };
static const struct { int32_t len; char d[6]; } s_53 = { 5, { 95,114,41,59,10,0 } };
tn_str * t_54 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_51), v2, ((tn_str *)&s_52), v2, ((tn_str *)&s_53) }, 6);
tn_str * t_55 = tn_keep_ks(t_54, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_55;
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 32,0 } };
static const struct { int32_t len; char d[8]; } s_57 = { 7, { 95,103,61,97,98,115,40,0 } };
static const struct { int32_t len; char d[5]; } s_58 = { 4, { 95,100,41,42,0 } };
static const struct { int32_t len; char d[9]; } s_59 = { 8, { 95,110,45,115,105,103,110,40,0 } };
static const struct { int32_t len; char d[6]; } s_60 = { 5, { 95,100,41,42,40,0 } };
static const struct { int32_t len; char d[2]; } s_61 = { 1, { 40,0 } };
int64_t t_62 = (int64_t)2;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v1->len, 0)) tn_panic(1, 21491613751, t_62, v1->len);
tn_str * t_63 = ((tn_str * *)v1->p)[t_62];
static const struct { int32_t len; char d[5]; } s_64 = { 4, { 46,114,41,42,0 } };
static const struct { int32_t len; char d[4]; } s_65 = { 3, { 95,114,43,0 } };
static const struct { int32_t len; char d[2]; } s_66 = { 1, { 40,0 } };
int64_t t_67 = (int64_t)2;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v1->len, 0)) tn_panic(1, 21491613751, t_67, v1->len);
tn_str * t_68 = ((tn_str * *)v1->p)[t_67];
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 46,114,41,42,0 } };
static const struct { int32_t len; char d[6]; } s_70 = { 5, { 95,116,41,59,10,0 } };
tn_str * t_71 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_56), v2, ((tn_str *)&s_57), v2, ((tn_str *)&s_58), v2, ((tn_str *)&s_59), v2, ((tn_str *)&s_60), v5, ((tn_str *)&s_61), t_63, ((tn_str *)&s_64), v2, ((tn_str *)&s_65), v6, ((tn_str *)&s_66), t_68, ((tn_str *)&s_69), v2, ((tn_str *)&s_70) }, 22);
tn_str * t_72 = tn_keep_ks(t_71, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_72;
static const struct { int32_t len; char d[7]; } s_73 = { 6, { 102,108,111,97,116,32,0 } };
static const struct { int32_t len; char d[16]; } s_74 = { 15, { 95,115,99,97,108,101,61,109,97,120,40,97,98,115,40,0 } };
static const struct { int32_t len; char d[15]; } s_75 = { 14, { 95,103,46,120,41,44,109,97,120,40,97,98,115,40,0 } };
static const struct { int32_t len; char d[11]; } s_76 = { 10, { 95,103,46,121,41,44,97,98,115,40,0 } };
static const struct { int32_t len; char d[10]; } s_77 = { 9, { 95,103,46,122,41,41,41,59,10,0 } };
tn_str * t_78 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_73), v2, ((tn_str *)&s_74), v2, ((tn_str *)&s_75), v2, ((tn_str *)&s_76), v2, ((tn_str *)&s_77) }, 9);
tn_str * t_79 = tn_keep_ks(t_78, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_79;
static const struct { int32_t len; char d[9]; } s_80 = { 8, { 95,103,47,61,109,97,120,40,0 } };
static const struct { int32_t len; char d[33]; } s_81 = { 32, { 95,115,99,97,108,101,44,48,46,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,49,41,59,10,0 } };
tn_str * t_82 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_80), v2, ((tn_str *)&s_81) }, 4);
tn_str * t_83 = tn_keep_ks(t_82, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_83;
tn_str * t_84 = v0->f3;
static const struct { int32_t len; char d[3]; } s_85 = { 2, { 40,40,0 } };
static const struct { int32_t len; char d[31]; } s_86 = { 30, { 95,115,99,97,108,101,62,48,46,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,48,49,63,0 } };
static const struct { int32_t len; char d[3]; } s_87 = { 2, { 95,103,0 } };
tn_str * t_88 = tn_concat(v2, ((tn_str *)&s_87));
tn_str * t_89 = f__unit_shader_nodes(t_88);
static const struct { int32_t len; char d[2]; } s_90 = { 1, { 58,0 } };
static const struct { int32_t len; char d[9]; } s_91 = { 8, { 95,110,41,44,48,46,48,41,0 } };
tn_str * t_92 = tn_concat_n((tn_str *[]){ t_84, ((tn_str *)&s_85), v2, ((tn_str *)&s_86), t_89, ((tn_str *)&s_90), v2, ((tn_str *)&s_91) }, 8);
return t_92;
}
static tn_str * f__source_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1) {
tn_str * v2;
tn_str * t_1 = v0->f3;
v2 = t_1;
tn_str * t_2;
tn_str * t_3 = v1;
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 117,118,0 } };
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 105,110,112,117,116,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 116,105,109,101,0 } };
static const struct { int32_t len; char d[14]; } s_7 = { 13, { 119,111,114,108,100,80,111,115,105,116,105,111,110,0 } };
static const struct { int32_t len; char d[15]; } s_8 = { 14, { 111,98,106,101,99,116,80,111,115,105,116,105,111,110,0 } };
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 110,111,114,109,97,108,0 } };
static const struct { int32_t len; char d[14]; } s_10 = { 13, { 118,105,101,119,68,105,114,101,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[12]; } s_11 = { 11, { 118,101,114,116,101,120,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[15]; } s_12 = { 14, { 115,99,114,101,101,110,80,111,115,105,116,105,111,110,0 } };
static const struct { int32_t len; char d[12]; } s_13 = { 11, { 112,97,114,116,105,99,108,101,65,103,101,0 } };
static const struct { int32_t len; char d[17]; } s_14 = { 16, { 112,97,114,116,105,99,108,101,76,105,102,101,116,105,109,101,0 } };
static const struct { int32_t len; char d[14]; } s_15 = { 13, { 112,97,114,116,105,99,108,101,65,103,101,48,49,0 } };
static const struct { int32_t len; char d[15]; } s_16 = { 14, { 112,97,114,116,105,99,108,101,82,97,110,100,111,109,0 } };
if (tn_streq(t_3, ((tn_str *)&s_4))) {
static const struct { int32_t len; char d[16]; } s_17 = { 15, { 40,115,103,95,117,118,44,48,46,48,44,49,46,48,41,0 } };
tn_str * t_18 = tn_concat(v2, ((tn_str *)&s_17));
t_2 = t_18;
} else
if (tn_streq(t_3, ((tn_str *)&s_5))) {
static const struct { int32_t len; char d[9]; } s_19 = { 8, { 115,103,95,105,110,112,117,116,0 } };
t_2 = ((tn_str *)&s_19);
} else
if (tn_streq(t_3, ((tn_str *)&s_6))) {
static const struct { int32_t len; char d[10]; } s_20 = { 9, { 40,115,103,95,116,105,109,101,41,0 } };
tn_str * t_21 = tn_concat(v2, ((tn_str *)&s_20));
t_2 = t_21;
} else
if (tn_streq(t_3, ((tn_str *)&s_7))) {
static const struct { int32_t len; char d[15]; } s_22 = { 14, { 40,115,103,95,119,111,114,108,100,44,49,46,48,41,0 } };
tn_str * t_23 = tn_concat(v2, ((tn_str *)&s_22));
t_2 = t_23;
} else
if (tn_streq(t_3, ((tn_str *)&s_8))) {
static const struct { int32_t len; char d[16]; } s_24 = { 15, { 40,115,103,95,111,98,106,101,99,116,44,49,46,48,41,0 } };
tn_str * t_25 = tn_concat(v2, ((tn_str *)&s_24));
t_2 = t_25;
} else
if (tn_streq(t_3, ((tn_str *)&s_9))) {
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 40,0 } };
static const struct { int32_t len; char d[10]; } s_27 = { 9, { 115,103,95,110,111,114,109,97,108,0 } };
tn_str * t_28 = f__unit_shader_nodes(((tn_str *)&s_27));
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 44,48,46,48,41,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_26), t_28, ((tn_str *)&s_29) }, 4);
t_2 = t_30;
} else
if (tn_streq(t_3, ((tn_str *)&s_10))) {
static const struct { int32_t len; char d[2]; } s_31 = { 1, { 40,0 } };
static const struct { int32_t len; char d[8]; } s_32 = { 7, { 115,103,95,118,105,101,119,0 } };
tn_str * t_33 = f__unit_shader_nodes(((tn_str *)&s_32));
static const struct { int32_t len; char d[6]; } s_34 = { 5, { 44,48,46,48,41,0 } };
tn_str * t_35 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_31), t_33, ((tn_str *)&s_34) }, 4);
t_2 = t_35;
} else
if (tn_streq(t_3, ((tn_str *)&s_11))) {
static const struct { int32_t len; char d[9]; } s_36 = { 8, { 115,103,95,99,111,108,111,114,0 } };
t_2 = ((tn_str *)&s_36);
} else
if (tn_streq(t_3, ((tn_str *)&s_12))) {
static const struct { int32_t len; char d[20]; } s_37 = { 19, { 40,115,103,95,115,99,114,101,101,110,44,48,46,48,44,49,46,48,41,0 } };
tn_str * t_38 = tn_concat(v2, ((tn_str *)&s_37));
t_2 = t_38;
} else
if (tn_streq(t_3, ((tn_str *)&s_13))) {
static const struct { int32_t len; char d[16]; } s_39 = { 15, { 40,115,103,95,112,97,114,116,105,99,108,101,46,120,41,0 } };
tn_str * t_40 = tn_concat(v2, ((tn_str *)&s_39));
t_2 = t_40;
} else
if (tn_streq(t_3, ((tn_str *)&s_14))) {
static const struct { int32_t len; char d[16]; } s_41 = { 15, { 40,115,103,95,112,97,114,116,105,99,108,101,46,121,41,0 } };
tn_str * t_42 = tn_concat(v2, ((tn_str *)&s_41));
t_2 = t_42;
} else
if (tn_streq(t_3, ((tn_str *)&s_15))) {
static const struct { int32_t len; char d[58]; } s_43 = { 57, { 40,99,108,97,109,112,40,115,103,95,112,97,114,116,105,99,108,101,46,120,47,109,97,120,40,115,103,95,112,97,114,116,105,99,108,101,46,121,44,48,46,48,48,48,48,49,41,44,48,46,48,44,49,46,48,41,41,0 } };
tn_str * t_44 = tn_concat(v2, ((tn_str *)&s_43));
t_2 = t_44;
} else
if (tn_streq(t_3, ((tn_str *)&s_16))) {
static const struct { int32_t len; char d[16]; } s_45 = { 15, { 40,115,103,95,112,97,114,116,105,99,108,101,46,122,41,0 } };
tn_str * t_46 = tn_concat(v2, ((tn_str *)&s_45));
t_2 = t_46;
} else
if (1) {
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
t_2 = ((tn_str *)&s_47);
} else
__builtin_unreachable();
return t_2;
}
static tn_str * f__of_one_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_str * v2) {
tn_str * v3;
tn_str * t_1 = v0->f3;
v3 = t_1;
tn_str * t_2;
tn_str * t_3 = v1;
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 114,101,99,105,112,114,111,99,97,108,0 } };
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 115,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 99,111,115,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 97,116,97,110,0 } };
static const struct { int32_t len; char d[4]; } s_8 = { 3, { 97,98,115,0 } };
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 115,105,103,110,0 } };
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 102,108,111,111,114,0 } };
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 99,101,105,108,0 } };
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 102,114,97,99,116,0 } };
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 102,119,105,100,116,104,0 } };
static const struct { int32_t len; char d[4]; } s_14 = { 3, { 100,100,120,0 } };
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 100,100,121,0 } };
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 114,111,117,110,100,0 } };
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 116,114,117,110,99,97,116,101,0 } };
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 110,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[4]; } s_19 = { 3, { 116,97,110,0 } };
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 97,115,105,110,0 } };
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 97,99,111,115,0 } };
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 114,97,100,105,97,110,115,0 } };
static const struct { int32_t len; char d[8]; } s_23 = { 7, { 100,101,103,114,101,101,115,0 } };
static const struct { int32_t len; char d[4]; } s_24 = { 3, { 101,120,112,0 } };
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 101,120,112,50,0 } };
static const struct { int32_t len; char d[4]; } s_26 = { 3, { 108,111,103,0 } };
static const struct { int32_t len; char d[5]; } s_27 = { 4, { 108,111,103,50,0 } };
static const struct { int32_t len; char d[5]; } s_28 = { 4, { 115,113,114,116,0 } };
static const struct { int32_t len; char d[12]; } s_29 = { 11, { 105,110,118,101,114,115,101,83,113,114,116,0 } };
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 99,108,97,109,112,0 } };
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 111,110,101,77,105,110,117,115,0 } };
static const struct { int32_t len; char d[10]; } s_32 = { 9, { 110,111,114,109,97,108,105,122,101,0 } };
static const struct { int32_t len; char d[11]; } s_33 = { 10, { 110,111,114,109,97,108,105,122,101,51,0 } };
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 108,101,110,103,116,104,0 } };
static const struct { int32_t len; char d[8]; } s_35 = { 7, { 108,101,110,103,116,104,51,0 } };
static const struct { int32_t len; char d[4]; } s_36 = { 3, { 114,101,100,0 } };
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 103,114,101,101,110,0 } };
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 98,108,117,101,0 } };
static const struct { int32_t len; char d[6]; } s_39 = { 5, { 97,108,112,104,97,0 } };
static const struct { int32_t len; char d[4]; } s_40 = { 3, { 114,103,98,0 } };
static const struct { int32_t len; char d[13]; } s_41 = { 12, { 99,104,101,99,107,101,114,98,111,97,114,100,0 } };
static const struct { int32_t len; char d[10]; } s_42 = { 9, { 108,117,109,105,110,97,110,99,101,0 } };
static const struct { int32_t len; char d[13]; } s_43 = { 12, { 115,114,103,98,84,111,76,105,110,101,97,114,0 } };
static const struct { int32_t len; char d[13]; } s_44 = { 12, { 108,105,110,101,97,114,84,111,83,114,103,98,0 } };
static const struct { int32_t len; char d[13]; } s_45 = { 12, { 110,111,114,109,97,108,85,110,112,97,99,107,0 } };
if (tn_streq(t_3, ((tn_str *)&s_4))) {
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 40,49,46,48,41,47,0 } };
tn_str * t_47 = f__away_shader_nodes(v3, v2);
tn_str * t_48 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_46), t_47 }, 3);
t_2 = t_48;
} else
if (tn_streq(t_3, ((tn_str *)&s_5)) || tn_streq(t_3, ((tn_str *)&s_6)) || tn_streq(t_3, ((tn_str *)&s_7)) || tn_streq(t_3, ((tn_str *)&s_8)) || tn_streq(t_3, ((tn_str *)&s_9)) || tn_streq(t_3, ((tn_str *)&s_10)) || tn_streq(t_3, ((tn_str *)&s_11)) || tn_streq(t_3, ((tn_str *)&s_12)) || tn_streq(t_3, ((tn_str *)&s_13))) {
static const struct { int32_t len; char d[2]; } s_49 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_50 = { 1, { 41,0 } };
tn_str * t_51 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_49), v2, ((tn_str *)&s_50) }, 4);
t_2 = t_51;
} else
if (tn_streq(t_3, ((tn_str *)&s_14))) {
tn_str * t_52;
uint8_t t_53 = v0->f0;
uint8_t t_54 = t_53;
switch (t_54) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_55 = { 4, { 100,102,100,120,0 } };
t_52 = ((tn_str *)&s_55);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_56 = { 4, { 100,70,100,120,0 } };
t_52 = ((tn_str *)&s_56);
break;
}
}
static const struct { int32_t len; char d[2]; } s_57 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_58 = { 1, { 41,0 } };
tn_str * t_59 = tn_concat_n((tn_str *[]){ t_52, ((tn_str *)&s_57), v2, ((tn_str *)&s_58) }, 4);
t_2 = t_59;
} else
if (tn_streq(t_3, ((tn_str *)&s_15))) {
tn_str * t_60;
uint8_t t_61 = v0->f0;
uint8_t t_62 = t_61;
switch (t_62) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_63 = { 4, { 100,102,100,121,0 } };
t_60 = ((tn_str *)&s_63);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_64 = { 4, { 100,70,100,121,0 } };
t_60 = ((tn_str *)&s_64);
break;
}
}
static const struct { int32_t len; char d[2]; } s_65 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_66 = { 1, { 41,0 } };
tn_str * t_67 = tn_concat_n((tn_str *[]){ t_60, ((tn_str *)&s_65), v2, ((tn_str *)&s_66) }, 4);
t_2 = t_67;
} else
if (tn_streq(t_3, ((tn_str *)&s_16))) {
static const struct { int32_t len; char d[7]; } s_68 = { 6, { 102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[2]; } s_69 = { 1, { 43,0 } };
static const struct { int32_t len; char d[7]; } s_70 = { 6, { 40,48,46,53,41,41,0 } };
tn_str * t_71 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_68), v2, ((tn_str *)&s_69), v3, ((tn_str *)&s_70) }, 5);
t_2 = t_71;
} else
if (tn_streq(t_3, ((tn_str *)&s_17))) {
static const struct { int32_t len; char d[6]; } s_72 = { 5, { 115,105,103,110,40,0 } };
static const struct { int32_t len; char d[13]; } s_73 = { 12, { 41,42,102,108,111,111,114,40,97,98,115,40,0 } };
static const struct { int32_t len; char d[3]; } s_74 = { 2, { 41,41,0 } };
tn_str * t_75 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_72), v2, ((tn_str *)&s_73), v2, ((tn_str *)&s_74) }, 5);
t_2 = t_75;
} else
if (tn_streq(t_3, ((tn_str *)&s_18))) {
static const struct { int32_t len; char d[2]; } s_76 = { 1, { 45,0 } };
tn_str * t_77 = tn_concat(((tn_str *)&s_76), v2);
t_2 = t_77;
} else
if (tn_streq(t_3, ((tn_str *)&s_19))) {
static const struct { int32_t len; char d[5]; } s_78 = { 4, { 115,105,110,40,0 } };
static const struct { int32_t len; char d[3]; } s_79 = { 2, { 41,47,0 } };
static const struct { int32_t len; char d[5]; } s_80 = { 4, { 99,111,115,40,0 } };
static const struct { int32_t len; char d[2]; } s_81 = { 1, { 41,0 } };
tn_str * t_82 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_80), v2, ((tn_str *)&s_81) }, 3);
tn_str * t_83 = f__away_shader_nodes(v3, t_82);
tn_str * t_84 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_78), v2, ((tn_str *)&s_79), t_83 }, 4);
t_2 = t_84;
} else
if (tn_streq(t_3, ((tn_str *)&s_20)) || tn_streq(t_3, ((tn_str *)&s_21))) {
static const struct { int32_t len; char d[8]; } s_85 = { 7, { 40,99,108,97,109,112,40,0 } };
static const struct { int32_t len; char d[2]; } s_86 = { 1, { 44,0 } };
static const struct { int32_t len; char d[8]; } s_87 = { 7, { 40,45,49,46,48,41,44,0 } };
static const struct { int32_t len; char d[8]; } s_88 = { 7, { 40,49,46,48,41,41,41,0 } };
tn_str * t_89 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_85), v2, ((tn_str *)&s_86), v3, ((tn_str *)&s_87), v3, ((tn_str *)&s_88) }, 8);
t_2 = t_89;
} else
if (tn_streq(t_3, ((tn_str *)&s_22))) {
static const struct { int32_t len; char d[15]; } s_90 = { 14, { 42,48,46,48,49,55,52,53,51,50,57,50,53,50,0 } };
tn_str * t_91 = tn_concat(v2, ((tn_str *)&s_90));
t_2 = t_91;
} else
if (tn_streq(t_3, ((tn_str *)&s_23))) {
static const struct { int32_t len; char d[15]; } s_92 = { 14, { 42,53,55,46,50,57,53,55,55,57,53,49,51,49,0 } };
tn_str * t_93 = tn_concat(v2, ((tn_str *)&s_92));
t_2 = t_93;
} else
if (tn_streq(t_3, ((tn_str *)&s_24)) || tn_streq(t_3, ((tn_str *)&s_25))) {
static const struct { int32_t len; char d[8]; } s_94 = { 7, { 40,99,108,97,109,112,40,0 } };
static const struct { int32_t len; char d[2]; } s_95 = { 1, { 44,0 } };
static const struct { int32_t len; char d[9]; } s_96 = { 8, { 40,45,56,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[9]; } s_97 = { 8, { 40,56,48,46,48,41,41,41,0 } };
tn_str * t_98 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_94), v2, ((tn_str *)&s_95), v3, ((tn_str *)&s_96), v3, ((tn_str *)&s_97) }, 8);
t_2 = t_98;
} else
if (tn_streq(t_3, ((tn_str *)&s_26)) || tn_streq(t_3, ((tn_str *)&s_27))) {
static const struct { int32_t len; char d[6]; } s_99 = { 5, { 40,109,97,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_100 = { 1, { 44,0 } };
static const struct { int32_t len; char d[12]; } s_101 = { 11, { 40,48,46,48,48,48,48,49,41,41,41,0 } };
tn_str * t_102 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_99), v2, ((tn_str *)&s_100), v3, ((tn_str *)&s_101) }, 6);
t_2 = t_102;
} else
if (tn_streq(t_3, ((tn_str *)&s_28))) {
static const struct { int32_t len; char d[10]; } s_103 = { 9, { 115,113,114,116,40,109,97,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_104 = { 1, { 44,0 } };
static const struct { int32_t len; char d[8]; } s_105 = { 7, { 40,48,46,48,41,41,41,0 } };
tn_str * t_106 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_103), v2, ((tn_str *)&s_104), v3, ((tn_str *)&s_105) }, 5);
t_2 = t_106;
} else
if (tn_streq(t_3, ((tn_str *)&s_29))) {
static const struct { int32_t len; char d[16]; } s_107 = { 15, { 40,49,46,48,41,47,115,113,114,116,40,109,97,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_108 = { 1, { 44,0 } };
static const struct { int32_t len; char d[12]; } s_109 = { 11, { 40,48,46,48,48,48,48,49,41,41,41,0 } };
tn_str * t_110 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_107), v2, ((tn_str *)&s_108), v3, ((tn_str *)&s_109) }, 6);
t_2 = t_110;
} else
if (tn_streq(t_3, ((tn_str *)&s_30))) {
static const struct { int32_t len; char d[7]; } s_111 = { 6, { 99,108,97,109,112,40,0 } };
static const struct { int32_t len; char d[2]; } s_112 = { 1, { 44,0 } };
static const struct { int32_t len; char d[7]; } s_113 = { 6, { 40,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[7]; } s_114 = { 6, { 40,49,46,48,41,41,0 } };
tn_str * t_115 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_111), v2, ((tn_str *)&s_112), v3, ((tn_str *)&s_113), v3, ((tn_str *)&s_114) }, 7);
t_2 = t_115;
} else
if (tn_streq(t_3, ((tn_str *)&s_31))) {
static const struct { int32_t len; char d[7]; } s_116 = { 6, { 40,49,46,48,41,45,0 } };
tn_str * t_117 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_116), v2 }, 3);
t_2 = t_117;
} else
if (tn_streq(t_3, ((tn_str *)&s_32))) {
tn_str * t_118 = f__unit_shader_nodes(v2);
t_2 = t_118;
} else
if (tn_streq(t_3, ((tn_str *)&s_33))) {
static const struct { int32_t len; char d[2]; } s_119 = { 1, { 40,0 } };
static const struct { int32_t len; char d[5]; } s_120 = { 4, { 46,120,121,122,0 } };
tn_str * t_121 = tn_concat(v2, ((tn_str *)&s_120));
tn_str * t_122 = f__unit_shader_nodes(t_121);
static const struct { int32_t len; char d[6]; } s_123 = { 5, { 44,48,46,48,41,0 } };
tn_str * t_124 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_119), t_122, ((tn_str *)&s_123) }, 4);
t_2 = t_124;
} else
if (tn_streq(t_3, ((tn_str *)&s_34))) {
static const struct { int32_t len; char d[9]; } s_125 = { 8, { 40,108,101,110,103,116,104,40,0 } };
static const struct { int32_t len; char d[3]; } s_126 = { 2, { 41,41,0 } };
tn_str * t_127 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_125), v2, ((tn_str *)&s_126) }, 4);
t_2 = t_127;
} else
if (tn_streq(t_3, ((tn_str *)&s_35))) {
static const struct { int32_t len; char d[9]; } s_128 = { 8, { 40,108,101,110,103,116,104,40,0 } };
static const struct { int32_t len; char d[7]; } s_129 = { 6, { 46,120,121,122,41,41,0 } };
tn_str * t_130 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_128), v2, ((tn_str *)&s_129) }, 4);
t_2 = t_130;
} else
if (tn_streq(t_3, ((tn_str *)&s_36))) {
static const struct { int32_t len; char d[2]; } s_131 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_132 = { 3, { 46,114,41,0 } };
tn_str * t_133 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_131), v2, ((tn_str *)&s_132) }, 4);
t_2 = t_133;
} else
if (tn_streq(t_3, ((tn_str *)&s_37))) {
static const struct { int32_t len; char d[2]; } s_134 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_135 = { 3, { 46,103,41,0 } };
tn_str * t_136 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_134), v2, ((tn_str *)&s_135) }, 4);
t_2 = t_136;
} else
if (tn_streq(t_3, ((tn_str *)&s_38))) {
static const struct { int32_t len; char d[2]; } s_137 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_138 = { 3, { 46,98,41,0 } };
tn_str * t_139 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_137), v2, ((tn_str *)&s_138) }, 4);
t_2 = t_139;
} else
if (tn_streq(t_3, ((tn_str *)&s_39))) {
static const struct { int32_t len; char d[2]; } s_140 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_141 = { 3, { 46,97,41,0 } };
tn_str * t_142 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_140), v2, ((tn_str *)&s_141) }, 4);
t_2 = t_142;
} else
if (tn_streq(t_3, ((tn_str *)&s_40))) {
static const struct { int32_t len; char d[2]; } s_143 = { 1, { 40,0 } };
static const struct { int32_t len; char d[10]; } s_144 = { 9, { 46,114,103,98,44,49,46,48,41,0 } };
tn_str * t_145 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_143), v2, ((tn_str *)&s_144) }, 4);
t_2 = t_145;
} else
if (tn_streq(t_3, ((tn_str *)&s_41))) {
static const struct { int32_t len; char d[19]; } s_146 = { 18, { 40,97,98,115,40,102,114,97,99,116,40,40,102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[11]; } s_147 = { 10, { 46,120,41,43,102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[16]; } s_148 = { 15, { 46,121,41,41,42,48,46,53,41,42,50,46,48,41,41,0 } };
tn_str * t_149 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_146), v2, ((tn_str *)&s_147), v2, ((tn_str *)&s_148) }, 6);
t_2 = t_149;
} else
if (tn_streq(t_3, ((tn_str *)&s_42))) {
static const struct { int32_t len; char d[6]; } s_150 = { 5, { 40,100,111,116,40,0 } };
static const struct { int32_t len; char d[6]; } s_151 = { 5, { 46,114,103,98,44,0 } };
tn_str * t_152 = v0->f2;
static const struct { int32_t len; char d[25]; } s_153 = { 24, { 40,48,46,50,49,50,54,44,48,46,55,49,53,50,44,48,46,48,55,50,50,41,41,41,0 } };
tn_str * t_154 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_150), v2, ((tn_str *)&s_151), t_152, ((tn_str *)&s_153) }, 6);
t_2 = t_154;
} else
if (tn_streq(t_3, ((tn_str *)&s_43))) {
static const struct { int32_t len; char d[2]; } s_155 = { 1, { 40,0 } };
static const struct { int32_t len; char d[7]; } s_156 = { 6, { 46,114,103,98,42,40,0 } };
static const struct { int32_t len; char d[7]; } s_157 = { 6, { 46,114,103,98,42,40,0 } };
static const struct { int32_t len; char d[44]; } s_158 = { 43, { 46,114,103,98,42,48,46,51,48,53,51,48,54,48,49,49,43,48,46,54,56,50,49,55,49,49,49,49,41,43,48,46,48,49,50,53,50,50,56,55,56,41,44,0 } };
static const struct { int32_t len; char d[4]; } s_159 = { 3, { 46,97,41,0 } };
tn_str * t_160 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_155), v2, ((tn_str *)&s_156), v2, ((tn_str *)&s_157), v2, ((tn_str *)&s_158), v2, ((tn_str *)&s_159) }, 10);
t_2 = t_160;
} else
if (tn_streq(t_3, ((tn_str *)&s_44))) {
static const struct { int32_t len; char d[6]; } s_161 = { 5, { 40,109,105,120,40,0 } };
static const struct { int32_t len; char d[26]; } s_162 = { 25, { 46,114,103,98,42,49,50,46,57,50,44,49,46,48,53,53,42,112,111,119,40,109,97,120,40,0 } };
static const struct { int32_t len; char d[6]; } s_163 = { 5, { 46,114,103,98,44,0 } };
tn_str * t_164 = v0->f2;
static const struct { int32_t len; char d[8]; } s_165 = { 7, { 40,48,46,48,41,41,44,0 } };
tn_str * t_166 = v0->f2;
static const struct { int32_t len; char d[27]; } s_167 = { 26, { 40,48,46,52,49,54,54,54,54,54,54,55,41,41,45,48,46,48,53,53,44,115,116,101,112,40,0 } };
tn_str * t_168 = v0->f2;
static const struct { int32_t len; char d[13]; } s_169 = { 12, { 40,48,46,48,48,51,49,51,48,56,41,44,0 } };
static const struct { int32_t len; char d[8]; } s_170 = { 7, { 46,114,103,98,41,41,44,0 } };
static const struct { int32_t len; char d[4]; } s_171 = { 3, { 46,97,41,0 } };
tn_str * t_172 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_161), v2, ((tn_str *)&s_162), v2, ((tn_str *)&s_163), t_164, ((tn_str *)&s_165), t_166, ((tn_str *)&s_167), t_168, ((tn_str *)&s_169), v2, ((tn_str *)&s_170), v2, ((tn_str *)&s_171) }, 16);
t_2 = t_172;
} else
if (tn_streq(t_3, ((tn_str *)&s_45))) {
static const struct { int32_t len; char d[2]; } s_173 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_174 = { 1, { 40,0 } };
static const struct { int32_t len; char d[14]; } s_175 = { 13, { 46,120,121,122,42,50,46,48,45,49,46,48,41,0 } };
tn_str * t_176 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_174), v2, ((tn_str *)&s_175) }, 3);
tn_str * t_177 = f__unit_shader_nodes(t_176);
static const struct { int32_t len; char d[6]; } s_178 = { 5, { 44,48,46,48,41,0 } };
tn_str * t_179 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_173), t_177, ((tn_str *)&s_178) }, 4);
t_2 = t_179;
} else
if (1) {
static const struct { int32_t len; char d[1]; } s_180 = { 0, { 0 } };
t_2 = ((tn_str *)&s_180);
} else
__builtin_unreachable();
return t_2;
}
static tn_str * f__of_two_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_str * v2, tn_str * v3) {
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * t_1 = v0->f3;
v4 = t_1;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 109,105,120,40,0 } };
tn_str * t_3 = v0->f2;
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 40,100,111,116,40,0 } };
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 46,114,103,98,44,0 } };
tn_str * t_6 = v0->f2;
static const struct { int32_t len; char d[26]; } s_7 = { 25, { 40,48,46,50,49,50,54,44,48,46,55,49,53,50,44,48,46,48,55,50,50,41,41,41,44,0 } };
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 46,114,103,98,44,0 } };
tn_str * t_9 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_3, ((tn_str *)&s_4), v2, ((tn_str *)&s_5), t_6, ((tn_str *)&s_7), v2, ((tn_str *)&s_8) }, 9);
v5 = t_9;
tn_str * t_10;
uint8_t t_11 = v0->f0;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 97,116,97,110,50,0 } };
t_10 = ((tn_str *)&s_13);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 97,116,97,110,0 } };
t_10 = ((tn_str *)&s_14);
break;
}
}
v6 = t_10;
tn_str * t_15;
tn_str * t_16 = v1;
static const struct { int32_t len; char d[4]; } s_17 = { 3, { 97,100,100,0 } };
static const struct { int32_t len; char d[9]; } s_18 = { 8, { 115,117,98,116,114,97,99,116,0 } };
static const struct { int32_t len; char d[9]; } s_19 = { 8, { 109,117,108,116,105,112,108,121,0 } };
static const struct { int32_t len; char d[7]; } s_20 = { 6, { 100,105,118,105,100,101,0 } };
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 97,116,97,110,50,0 } };
static const struct { int32_t len; char d[4]; } s_22 = { 3, { 112,111,119,0 } };
static const struct { int32_t len; char d[4]; } s_23 = { 3, { 109,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_24 = { 3, { 109,97,120,0 } };
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 115,116,101,112,0 } };
static const struct { int32_t len; char d[7]; } s_26 = { 6, { 109,111,100,117,108,111,0 } };
static const struct { int32_t len; char d[4]; } s_27 = { 3, { 100,111,116,0 } };
static const struct { int32_t len; char d[9]; } s_28 = { 8, { 100,105,115,116,97,110,99,101,0 } };
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 100,111,116,51,0 } };
static const struct { int32_t len; char d[10]; } s_30 = { 9, { 100,105,115,116,97,110,99,101,51,0 } };
static const struct { int32_t len; char d[6]; } s_31 = { 5, { 99,114,111,115,115,0 } };
static const struct { int32_t len; char d[8]; } s_32 = { 7, { 114,101,102,108,101,99,116,0 } };
static const struct { int32_t len; char d[9]; } s_33 = { 8, { 115,101,116,65,108,112,104,97,0 } };
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 97,112,112,101,110,100,0 } };
static const struct { int32_t len; char d[8]; } s_35 = { 7, { 112,111,108,97,114,85,86,0 } };
static const struct { int32_t len; char d[11]; } s_36 = { 10, { 100,101,115,97,116,117,114,97,116,101,0 } };
static const struct { int32_t len; char d[11]; } s_37 = { 10, { 115,97,116,117,114,97,116,105,111,110,0 } };
static const struct { int32_t len; char d[9]; } s_38 = { 8, { 99,111,110,116,114,97,115,116,0 } };
static const struct { int32_t len; char d[15]; } s_39 = { 14, { 110,111,114,109,97,108,83,116,114,101,110,103,116,104,0 } };
static const struct { int32_t len; char d[9]; } s_40 = { 8, { 108,101,115,115,84,104,97,110,0 } };
static const struct { int32_t len; char d[12]; } s_41 = { 11, { 103,114,101,97,116,101,114,84,104,97,110,0 } };
static const struct { int32_t len; char d[6]; } s_42 = { 5, { 101,113,117,97,108,0 } };
if (tn_streq(t_16, ((tn_str *)&s_17))) {
static const struct { int32_t len; char d[4]; } s_43 = { 3, { 32,43,32,0 } };
tn_str * t_44 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_43), v3 }, 3);
t_15 = t_44;
} else
if (tn_streq(t_16, ((tn_str *)&s_18))) {
static const struct { int32_t len; char d[4]; } s_45 = { 3, { 32,45,32,0 } };
tn_str * t_46 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_45), v3 }, 3);
t_15 = t_46;
} else
if (tn_streq(t_16, ((tn_str *)&s_19))) {
static const struct { int32_t len; char d[4]; } s_47 = { 3, { 32,42,32,0 } };
tn_str * t_48 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_47), v3 }, 3);
t_15 = t_48;
} else
if (tn_streq(t_16, ((tn_str *)&s_20))) {
static const struct { int32_t len; char d[2]; } s_49 = { 1, { 47,0 } };
tn_str * t_50 = f__away_shader_nodes(v4, v3);
tn_str * t_51 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_49), t_50 }, 3);
t_15 = t_51;
} else
if (tn_streq(t_16, ((tn_str *)&s_21))) {
static const struct { int32_t len; char d[2]; } s_52 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_53 = { 1, { 44,0 } };
tn_str * t_54 = f__away_shader_nodes(v4, v3);
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 41,0 } };
tn_str * t_56 = tn_concat_n((tn_str *[]){ v6, ((tn_str *)&s_52), v2, ((tn_str *)&s_53), t_54, ((tn_str *)&s_55) }, 6);
t_15 = t_56;
} else
if (tn_streq(t_16, ((tn_str *)&s_22))) {
static const struct { int32_t len; char d[23]; } s_57 = { 22, { 101,120,112,40,99,108,97,109,112,40,108,111,103,40,109,97,120,40,97,98,115,40,0 } };
static const struct { int32_t len; char d[3]; } s_58 = { 2, { 41,44,0 } };
static const struct { int32_t len; char d[13]; } s_59 = { 12, { 40,48,46,48,48,48,48,49,41,41,41,42,0 } };
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 44,0 } };
static const struct { int32_t len; char d[9]; } s_61 = { 8, { 40,45,56,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[9]; } s_62 = { 8, { 40,56,48,46,48,41,41,41,0 } };
tn_str * t_63 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_57), v2, ((tn_str *)&s_58), v4, ((tn_str *)&s_59), v3, ((tn_str *)&s_60), v4, ((tn_str *)&s_61), v4, ((tn_str *)&s_62) }, 11);
t_15 = t_63;
} else
if (tn_streq(t_16, ((tn_str *)&s_23)) || tn_streq(t_16, ((tn_str *)&s_24)) || tn_streq(t_16, ((tn_str *)&s_25))) {
static const struct { int32_t len; char d[2]; } s_64 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_65 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_66 = { 1, { 41,0 } };
tn_str * t_67 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_64), v2, ((tn_str *)&s_65), v3, ((tn_str *)&s_66) }, 6);
t_15 = t_67;
} else
if (tn_streq(t_16, ((tn_str *)&s_26))) {
static const struct { int32_t len; char d[2]; } s_68 = { 1, { 45,0 } };
tn_str * t_69 = f__away_shader_nodes(v4, v3);
static const struct { int32_t len; char d[8]; } s_70 = { 7, { 42,102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[2]; } s_71 = { 1, { 47,0 } };
tn_str * t_72 = f__away_shader_nodes(v4, v3);
static const struct { int32_t len; char d[2]; } s_73 = { 1, { 41,0 } };
tn_str * t_74 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_68), t_69, ((tn_str *)&s_70), v2, ((tn_str *)&s_71), t_72, ((tn_str *)&s_73) }, 8);
t_15 = t_74;
} else
if (tn_streq(t_16, ((tn_str *)&s_27)) || tn_streq(t_16, ((tn_str *)&s_28))) {
static const struct { int32_t len; char d[2]; } s_75 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_76 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_77 = { 1, { 44,0 } };
static const struct { int32_t len; char d[3]; } s_78 = { 2, { 41,41,0 } };
tn_str * t_79 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_75), v1, ((tn_str *)&s_76), v2, ((tn_str *)&s_77), v3, ((tn_str *)&s_78) }, 8);
t_15 = t_79;
} else
if (tn_streq(t_16, ((tn_str *)&s_29))) {
static const struct { int32_t len; char d[6]; } s_80 = { 5, { 40,100,111,116,40,0 } };
static const struct { int32_t len; char d[6]; } s_81 = { 5, { 46,120,121,122,44,0 } };
static const struct { int32_t len; char d[7]; } s_82 = { 6, { 46,120,121,122,41,41,0 } };
tn_str * t_83 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_80), v2, ((tn_str *)&s_81), v3, ((tn_str *)&s_82) }, 6);
t_15 = t_83;
} else
if (tn_streq(t_16, ((tn_str *)&s_30))) {
static const struct { int32_t len; char d[11]; } s_84 = { 10, { 40,100,105,115,116,97,110,99,101,40,0 } };
static const struct { int32_t len; char d[6]; } s_85 = { 5, { 46,120,121,122,44,0 } };
static const struct { int32_t len; char d[7]; } s_86 = { 6, { 46,120,121,122,41,41,0 } };
tn_str * t_87 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_84), v2, ((tn_str *)&s_85), v3, ((tn_str *)&s_86) }, 6);
t_15 = t_87;
} else
if (tn_streq(t_16, ((tn_str *)&s_31))) {
static const struct { int32_t len; char d[8]; } s_88 = { 7, { 40,99,114,111,115,115,40,0 } };
static const struct { int32_t len; char d[6]; } s_89 = { 5, { 46,120,121,122,44,0 } };
static const struct { int32_t len; char d[11]; } s_90 = { 10, { 46,120,121,122,41,44,48,46,48,41,0 } };
tn_str * t_91 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_88), v2, ((tn_str *)&s_89), v3, ((tn_str *)&s_90) }, 6);
t_15 = t_91;
} else
if (tn_streq(t_16, ((tn_str *)&s_32))) {
static const struct { int32_t len; char d[10]; } s_92 = { 9, { 40,114,101,102,108,101,99,116,40,0 } };
static const struct { int32_t len; char d[6]; } s_93 = { 5, { 46,120,121,122,44,0 } };
static const struct { int32_t len; char d[5]; } s_94 = { 4, { 46,120,121,122,0 } };
tn_str * t_95 = tn_concat(v3, ((tn_str *)&s_94));
tn_str * t_96 = f__unit_shader_nodes(t_95);
static const struct { int32_t len; char d[7]; } s_97 = { 6, { 41,44,48,46,48,41,0 } };
tn_str * t_98 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_92), v2, ((tn_str *)&s_93), t_96, ((tn_str *)&s_97) }, 6);
t_15 = t_98;
} else
if (tn_streq(t_16, ((tn_str *)&s_33))) {
static const struct { int32_t len; char d[2]; } s_99 = { 1, { 40,0 } };
static const struct { int32_t len; char d[6]; } s_100 = { 5, { 46,114,103,98,44,0 } };
static const struct { int32_t len; char d[4]; } s_101 = { 3, { 46,114,41,0 } };
tn_str * t_102 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_99), v2, ((tn_str *)&s_100), v3, ((tn_str *)&s_101) }, 6);
t_15 = t_102;
} else
if (tn_streq(t_16, ((tn_str *)&s_34))) {
static const struct { int32_t len; char d[2]; } s_103 = { 1, { 40,0 } };
static const struct { int32_t len; char d[5]; } s_104 = { 4, { 46,120,121,44,0 } };
static const struct { int32_t len; char d[5]; } s_105 = { 4, { 46,120,121,41,0 } };
tn_str * t_106 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_103), v2, ((tn_str *)&s_104), v3, ((tn_str *)&s_105) }, 6);
t_15 = t_106;
} else
if (tn_streq(t_16, ((tn_str *)&s_35))) {
static const struct { int32_t len; char d[9]; } s_107 = { 8, { 40,108,101,110,103,116,104,40,0 } };
static const struct { int32_t len; char d[5]; } s_108 = { 4, { 46,120,121,45,0 } };
static const struct { int32_t len; char d[6]; } s_109 = { 5, { 46,120,121,41,44,0 } };
static const struct { int32_t len; char d[2]; } s_110 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_111 = { 3, { 46,121,45,0 } };
static const struct { int32_t len; char d[4]; } s_112 = { 3, { 46,121,44,0 } };
static const struct { int32_t len; char d[4]; } s_113 = { 3, { 46,120,45,0 } };
static const struct { int32_t len; char d[40]; } s_114 = { 39, { 46,120,43,48,46,48,48,48,48,48,49,41,47,54,46,50,56,51,49,56,53,51,48,55,49,56,43,48,46,53,44,48,46,48,44,49,46,48,41,0 } };
tn_str * t_115 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_107), v2, ((tn_str *)&s_108), v3, ((tn_str *)&s_109), v6, ((tn_str *)&s_110), v2, ((tn_str *)&s_111), v3, ((tn_str *)&s_112), v2, ((tn_str *)&s_113), v3, ((tn_str *)&s_114) }, 16);
t_15 = t_115;
} else
if (tn_streq(t_16, ((tn_str *)&s_36))) {
static const struct { int32_t len; char d[2]; } s_116 = { 1, { 40,0 } };
static const struct { int32_t len; char d[5]; } s_117 = { 4, { 49,46,48,45,0 } };
static const struct { int32_t len; char d[5]; } s_118 = { 4, { 46,114,41,44,0 } };
static const struct { int32_t len; char d[4]; } s_119 = { 3, { 46,97,41,0 } };
tn_str * t_120 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_116), v5, ((tn_str *)&s_117), v3, ((tn_str *)&s_118), v2, ((tn_str *)&s_119) }, 8);
t_15 = t_120;
} else
if (tn_streq(t_16, ((tn_str *)&s_37))) {
static const struct { int32_t len; char d[2]; } s_121 = { 1, { 40,0 } };
static const struct { int32_t len; char d[5]; } s_122 = { 4, { 46,114,41,44,0 } };
static const struct { int32_t len; char d[4]; } s_123 = { 3, { 46,97,41,0 } };
tn_str * t_124 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_121), v5, v3, ((tn_str *)&s_122), v2, ((tn_str *)&s_123) }, 7);
t_15 = t_124;
} else
if (tn_streq(t_16, ((tn_str *)&s_38))) {
static const struct { int32_t len; char d[3]; } s_125 = { 2, { 40,40,0 } };
static const struct { int32_t len; char d[11]; } s_126 = { 10, { 46,114,103,98,45,48,46,53,41,42,0 } };
static const struct { int32_t len; char d[8]; } s_127 = { 7, { 46,114,43,48,46,53,44,0 } };
static const struct { int32_t len; char d[4]; } s_128 = { 3, { 46,97,41,0 } };
tn_str * t_129 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_125), v2, ((tn_str *)&s_126), v3, ((tn_str *)&s_127), v2, ((tn_str *)&s_128) }, 8);
t_15 = t_129;
} else
if (tn_streq(t_16, ((tn_str *)&s_39))) {
static const struct { int32_t len; char d[2]; } s_130 = { 1, { 40,0 } };
tn_str * t_131 = v0->f2;
static const struct { int32_t len; char d[2]; } s_132 = { 1, { 40,0 } };
static const struct { int32_t len; char d[5]; } s_133 = { 4, { 46,120,121,42,0 } };
static const struct { int32_t len; char d[4]; } s_134 = { 3, { 46,114,44,0 } };
static const struct { int32_t len; char d[4]; } s_135 = { 3, { 46,122,41,0 } };
tn_str * t_136 = tn_concat_n((tn_str *[]){ t_131, ((tn_str *)&s_132), v2, ((tn_str *)&s_133), v3, ((tn_str *)&s_134), v2, ((tn_str *)&s_135) }, 8);
tn_str * t_137 = f__unit_shader_nodes(t_136);
static const struct { int32_t len; char d[6]; } s_138 = { 5, { 44,48,46,48,41,0 } };
tn_str * t_139 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_130), t_137, ((tn_str *)&s_138) }, 4);
t_15 = t_139;
} else
if (tn_streq(t_16, ((tn_str *)&s_40))) {
static const struct { int32_t len; char d[12]; } s_140 = { 11, { 40,49,46,48,41,45,115,116,101,112,40,0 } };
static const struct { int32_t len; char d[2]; } s_141 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_142 = { 1, { 41,0 } };
tn_str * t_143 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_140), v3, ((tn_str *)&s_141), v2, ((tn_str *)&s_142) }, 6);
t_15 = t_143;
} else
if (tn_streq(t_16, ((tn_str *)&s_41))) {
static const struct { int32_t len; char d[12]; } s_144 = { 11, { 40,49,46,48,41,45,115,116,101,112,40,0 } };
static const struct { int32_t len; char d[2]; } s_145 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_146 = { 1, { 41,0 } };
tn_str * t_147 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_144), v2, ((tn_str *)&s_145), v3, ((tn_str *)&s_146) }, 6);
t_15 = t_147;
} else
if (tn_streq(t_16, ((tn_str *)&s_42))) {
static const struct { int32_t len; char d[12]; } s_148 = { 11, { 40,49,46,48,41,45,115,116,101,112,40,0 } };
static const struct { int32_t len; char d[15]; } s_149 = { 14, { 40,48,46,48,48,48,48,49,41,44,97,98,115,40,0 } };
static const struct { int32_t len; char d[2]; } s_150 = { 1, { 45,0 } };
static const struct { int32_t len; char d[3]; } s_151 = { 2, { 41,41,0 } };
tn_str * t_152 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_148), v4, ((tn_str *)&s_149), v2, ((tn_str *)&s_150), v3, ((tn_str *)&s_151) }, 8);
t_15 = t_152;
} else
if (1) {
static const struct { int32_t len; char d[1]; } s_153 = { 0, { 0 } };
t_15 = ((tn_str *)&s_153);
} else
__builtin_unreachable();
return t_15;
}
static tn_str * f__of_more(S_shader_nodes_Language * v0, tn_str * v1, tn_arr * v2) {
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * t_1 = v0->f3;
v3 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 21491613849, t_2, v2->len);
tn_str * t_3 = ((tn_str * *)v2->p)[t_2];
v4 = t_3;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 21491613850, t_4, v2->len);
tn_str * t_5 = ((tn_str * *)v2->p)[t_4];
v5 = t_5;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 21491613851, t_6, v2->len);
tn_str * t_7 = ((tn_str * *)v2->p)[t_6];
v6 = t_7;
tn_str * t_8;
tn_str * t_9 = v1;
static const struct { int32_t len; char d[4]; } s_10 = { 3, { 109,105,120,0 } };
static const struct { int32_t len; char d[11]; } s_11 = { 10, { 99,108,97,109,112,82,97,110,103,101,0 } };
static const struct { int32_t len; char d[12]; } s_12 = { 11, { 105,110,118,101,114,115,101,76,101,114,112,0 } };
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 114,101,109,97,112,0 } };
static const struct { int32_t len; char d[8]; } s_14 = { 7, { 114,101,102,114,97,99,116,0 } };
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 102,114,101,115,110,101,108,0 } };
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 99,111,109,98,105,110,101,0 } };
static const struct { int32_t len; char d[13]; } s_17 = { 12, { 116,105,108,105,110,103,79,102,102,115,101,116,0 } };
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 112,97,110,110,101,114,0 } };
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 98,114,97,110,99,104,0 } };
if (tn_streq(t_9, ((tn_str *)&s_10))) {
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 109,105,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 41,0 } };
tn_str * t_24 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_20), v4, ((tn_str *)&s_21), v5, ((tn_str *)&s_22), v6, ((tn_str *)&s_23) }, 7);
t_8 = t_24;
} else
if (tn_streq(t_9, ((tn_str *)&s_11))) {
static const struct { int32_t len; char d[7]; } s_25 = { 6, { 99,108,97,109,112,40,0 } };
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 44,109,105,110,40,0 } };
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 44,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 41,44,109,97,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 44,0 } };
static const struct { int32_t len; char d[3]; } s_30 = { 2, { 41,41,0 } };
tn_str * t_31 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), v4, ((tn_str *)&s_26), v5, ((tn_str *)&s_27), v6, ((tn_str *)&s_28), v5, ((tn_str *)&s_29), v6, ((tn_str *)&s_30) }, 11);
t_8 = t_31;
} else
if (tn_streq(t_9, ((tn_str *)&s_12))) {
static const struct { int32_t len; char d[2]; } s_32 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 45,0 } };
static const struct { int32_t len; char d[3]; } s_34 = { 2, { 41,47,0 } };
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 45,0 } };
static const struct { int32_t len; char d[2]; } s_37 = { 1, { 41,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_35), v5, ((tn_str *)&s_36), v4, ((tn_str *)&s_37) }, 5);
tn_str * t_39 = f__away_shader_nodes(v3, t_38);
tn_str * t_40 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_32), v6, ((tn_str *)&s_33), v4, ((tn_str *)&s_34), t_39 }, 6);
t_8 = t_40;
} else
if (tn_streq(t_9, ((tn_str *)&s_13))) {
int64_t t_41 = (int64_t)3;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 21491613856, t_41, v2->len);
tn_str * t_42 = ((tn_str * *)v2->p)[t_41];
static const struct { int32_t len; char d[3]; } s_43 = { 2, { 43,40,0 } };
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 45,0 } };
static const struct { int32_t len; char d[3]; } s_45 = { 2, { 41,47,0 } };
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_47 = { 1, { 45,0 } };
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 41,0 } };
tn_str * t_49 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_46), v6, ((tn_str *)&s_47), v5, ((tn_str *)&s_48) }, 5);
tn_str * t_50 = f__away_shader_nodes(v3, t_49);
static const struct { int32_t len; char d[3]; } s_51 = { 2, { 42,40,0 } };
int64_t t_52 = (int64_t)4;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v2->len, 0)) tn_panic(1, 21491613856, t_52, v2->len);
tn_str * t_53 = ((tn_str * *)v2->p)[t_52];
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 45,0 } };
int64_t t_55 = (int64_t)3;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v2->len, 0)) tn_panic(1, 21491613856, t_55, v2->len);
tn_str * t_56 = ((tn_str * *)v2->p)[t_55];
static const struct { int32_t len; char d[2]; } s_57 = { 1, { 41,0 } };
tn_str * t_58 = tn_concat_n((tn_str *[]){ t_42, ((tn_str *)&s_43), v4, ((tn_str *)&s_44), v5, ((tn_str *)&s_45), t_50, ((tn_str *)&s_51), t_53, ((tn_str *)&s_54), t_56, ((tn_str *)&s_57) }, 12);
t_8 = t_58;
} else
if (tn_streq(t_9, ((tn_str *)&s_14))) {
static const struct { int32_t len; char d[10]; } s_59 = { 9, { 40,114,101,102,114,97,99,116,40,0 } };
static const struct { int32_t len; char d[5]; } s_60 = { 4, { 46,120,121,122,0 } };
tn_str * t_61 = tn_concat(v4, ((tn_str *)&s_60));
tn_str * t_62 = f__unit_shader_nodes(t_61);
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 44,0 } };
static const struct { int32_t len; char d[5]; } s_64 = { 4, { 46,120,121,122,0 } };
tn_str * t_65 = tn_concat(v5, ((tn_str *)&s_64));
tn_str * t_66 = f__unit_shader_nodes(t_65);
static const struct { int32_t len; char d[2]; } s_67 = { 1, { 44,0 } };
static const struct { int32_t len; char d[9]; } s_68 = { 8, { 46,114,41,44,48,46,48,41,0 } };
tn_str * t_69 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_59), t_62, ((tn_str *)&s_63), t_66, ((tn_str *)&s_67), v6, ((tn_str *)&s_68) }, 8);
t_8 = t_69;
} else
if (tn_streq(t_9, ((tn_str *)&s_15))) {
static const struct { int32_t len; char d[24]; } s_70 = { 23, { 40,112,111,119,40,109,97,120,40,49,46,48,45,99,108,97,109,112,40,100,111,116,40,0 } };
static const struct { int32_t len; char d[5]; } s_71 = { 4, { 46,120,121,122,0 } };
tn_str * t_72 = tn_concat(v4, ((tn_str *)&s_71));
tn_str * t_73 = f__unit_shader_nodes(t_72);
static const struct { int32_t len; char d[2]; } s_74 = { 1, { 44,0 } };
static const struct { int32_t len; char d[5]; } s_75 = { 4, { 46,120,121,122,0 } };
tn_str * t_76 = tn_concat(v5, ((tn_str *)&s_75));
tn_str * t_77 = f__unit_shader_nodes(t_76);
static const struct { int32_t len; char d[25]; } s_78 = { 24, { 41,44,48,46,48,44,49,46,48,41,44,48,46,48,48,48,48,49,41,44,109,97,120,40,0 } };
static const struct { int32_t len; char d[10]; } s_79 = { 9, { 46,114,44,48,46,48,41,41,41,0 } };
tn_str * t_80 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_70), t_73, ((tn_str *)&s_74), t_77, ((tn_str *)&s_78), v6, ((tn_str *)&s_79) }, 8);
t_8 = t_80;
} else
if (tn_streq(t_9, ((tn_str *)&s_16))) {
static const struct { int32_t len; char d[2]; } s_81 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_82 = { 3, { 46,114,44,0 } };
static const struct { int32_t len; char d[4]; } s_83 = { 3, { 46,114,44,0 } };
static const struct { int32_t len; char d[4]; } s_84 = { 3, { 46,114,44,0 } };
int64_t t_85 = (int64_t)3;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v2->len, 0)) tn_panic(1, 21491613859, t_85, v2->len);
tn_str * t_86 = ((tn_str * *)v2->p)[t_85];
static const struct { int32_t len; char d[4]; } s_87 = { 3, { 46,114,41,0 } };
tn_str * t_88 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_81), v4, ((tn_str *)&s_82), v5, ((tn_str *)&s_83), v6, ((tn_str *)&s_84), t_86, ((tn_str *)&s_87) }, 10);
t_8 = t_88;
} else
if (tn_streq(t_9, ((tn_str *)&s_17))) {
static const struct { int32_t len; char d[2]; } s_89 = { 1, { 40,0 } };
static const struct { int32_t len; char d[5]; } s_90 = { 4, { 46,120,121,42,0 } };
static const struct { int32_t len; char d[5]; } s_91 = { 4, { 46,120,121,43,0 } };
static const struct { int32_t len; char d[13]; } s_92 = { 12, { 46,120,121,44,48,46,48,44,49,46,48,41,0 } };
tn_str * t_93 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_89), v4, ((tn_str *)&s_90), v5, ((tn_str *)&s_91), v6, ((tn_str *)&s_92) }, 8);
t_8 = t_93;
} else
if (tn_streq(t_9, ((tn_str *)&s_18))) {
static const struct { int32_t len; char d[2]; } s_94 = { 1, { 40,0 } };
static const struct { int32_t len; char d[5]; } s_95 = { 4, { 46,120,121,43,0 } };
static const struct { int32_t len; char d[5]; } s_96 = { 4, { 46,120,121,42,0 } };
static const struct { int32_t len; char d[12]; } s_97 = { 11, { 46,114,44,48,46,48,44,49,46,48,41,0 } };
tn_str * t_98 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_94), v4, ((tn_str *)&s_95), v5, ((tn_str *)&s_96), v6, ((tn_str *)&s_97) }, 8);
t_8 = t_98;
} else
if (tn_streq(t_9, ((tn_str *)&s_19))) {
static const struct { int32_t len; char d[5]; } s_99 = { 4, { 109,105,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_100 = { 1, { 44,0 } };
static const struct { int32_t len; char d[7]; } s_101 = { 6, { 44,115,116,101,112,40,0 } };
static const struct { int32_t len; char d[7]; } s_102 = { 6, { 40,48,46,53,41,44,0 } };
static const struct { int32_t len; char d[3]; } s_103 = { 2, { 41,41,0 } };
tn_str * t_104 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_99), v6, ((tn_str *)&s_100), v5, ((tn_str *)&s_101), v3, ((tn_str *)&s_102), v4, ((tn_str *)&s_103) }, 9);
t_8 = t_104;
} else
if (1) {
static const struct { int32_t len; char d[1]; } s_105 = { 0, { 0 } };
t_8 = ((tn_str *)&s_105);
} else
__builtin_unreachable();
return t_8;
}
static tn_str * f_value_shader_nodes(S_shader_nodes_Language * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[11]; } s_1 = { 10, { 115,109,111,111,116,104,115,116,101,112,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_1)))) {
tn_str * t_2 = v0->f3;
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 32,0 } };
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 95,116,61,99,108,97,109,112,40,40,0 } };
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613870, t_5, v3->len);
tn_str * t_6 = ((tn_str * *)v3->p)[t_5];
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 45,0 } };
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613870, t_8, v3->len);
tn_str * t_9 = ((tn_str * *)v3->p)[t_8];
static const struct { int32_t len; char d[3]; } s_10 = { 2, { 41,47,0 } };
tn_str * t_11 = v0->f3;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 40,0 } };
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613870, t_13, v3->len);
tn_str * t_14 = ((tn_str * *)v3->p)[t_13];
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 45,0 } };
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613870, t_16, v3->len);
tn_str * t_17 = ((tn_str * *)v3->p)[t_16];
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 41,0 } };
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_12), t_14, ((tn_str *)&s_15), t_17, ((tn_str *)&s_18) }, 5);
tn_str * t_20 = f__away_shader_nodes(t_11, t_19);
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 44,0 } };
tn_str * t_22 = v0->f3;
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 40,48,46,48,41,44,0 } };
tn_str * t_24 = v0->f3;
static const struct { int32_t len; char d[9]; } s_25 = { 8, { 40,49,46,48,41,41,59,10,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ t_2, ((tn_str *)&s_3), v2, ((tn_str *)&s_4), t_6, ((tn_str *)&s_7), t_9, ((tn_str *)&s_10), t_20, ((tn_str *)&s_21), t_22, ((tn_str *)&s_23), t_24, ((tn_str *)&s_25) }, 14);
tn_str * t_27 = tn_keep_ks(t_26, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, ks);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, ks);
#endif
((tn_str * *)v4->p)[v4->len++] = t_27;
static const struct { int32_t len; char d[4]; } s_28 = { 3, { 95,116,42,0 } };
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 95,116,42,40,0 } };
tn_str * t_30 = v0->f3;
static const struct { int32_t len; char d[11]; } s_31 = { 10, { 40,51,46,48,41,45,50,46,48,42,0 } };
static const struct { int32_t len; char d[4]; } s_32 = { 3, { 95,116,41,0 } };
tn_str * t_33 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_28), v2, ((tn_str *)&s_29), t_30, ((tn_str *)&s_31), v2, ((tn_str *)&s_32) }, 8);
return t_33;
}
static const struct { int32_t len; char d[9]; } s_34 = { 8, { 114,111,116,97,116,101,85,86,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_34)))) {
tn_str * t_35 = v0->f1;
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 32,0 } };
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 95,112,61,0 } };
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613874, t_38, v3->len);
tn_str * t_39 = ((tn_str * *)v3->p)[t_38];
static const struct { int32_t len; char d[5]; } s_40 = { 4, { 46,120,121,45,0 } };
int64_t t_41 = (int64_t)1;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613874, t_41, v3->len);
tn_str * t_42 = ((tn_str * *)v3->p)[t_41];
static const struct { int32_t len; char d[12]; } s_43 = { 11, { 46,120,121,59,32,102,108,111,97,116,32,0 } };
static const struct { int32_t len; char d[8]; } s_44 = { 7, { 95,99,61,99,111,115,40,0 } };
int64_t t_45 = (int64_t)2;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613874, t_45, v3->len);
tn_str * t_46 = ((tn_str * *)v3->p)[t_45];
static const struct { int32_t len; char d[5]; } s_47 = { 4, { 46,114,41,44,0 } };
static const struct { int32_t len; char d[8]; } s_48 = { 7, { 95,115,61,115,105,110,40,0 } };
int64_t t_49 = (int64_t)2;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613874, t_49, v3->len);
tn_str * t_50 = ((tn_str * *)v3->p)[t_49];
static const struct { int32_t len; char d[6]; } s_51 = { 5, { 46,114,41,59,10,0 } };
tn_str * t_52 = tn_concat_n((tn_str *[]){ t_35, ((tn_str *)&s_36), v2, ((tn_str *)&s_37), t_39, ((tn_str *)&s_40), t_42, ((tn_str *)&s_43), v2, ((tn_str *)&s_44), t_46, ((tn_str *)&s_47), v2, ((tn_str *)&s_48), t_50, ((tn_str *)&s_51) }, 16);
tn_str * t_53 = tn_keep_ks(t_52, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, ks);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, ks);
#endif
((tn_str * *)v4->p)[v4->len++] = t_53;
tn_str * t_54 = v0->f3;
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 40,0 } };
tn_str * t_56 = v0->f1;
static const struct { int32_t len; char d[2]; } s_57 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_58 = { 3, { 95,99,42,0 } };
static const struct { int32_t len; char d[6]; } s_59 = { 5, { 95,112,46,120,45,0 } };
static const struct { int32_t len; char d[4]; } s_60 = { 3, { 95,115,42,0 } };
static const struct { int32_t len; char d[6]; } s_61 = { 5, { 95,112,46,121,44,0 } };
static const struct { int32_t len; char d[4]; } s_62 = { 3, { 95,115,42,0 } };
static const struct { int32_t len; char d[6]; } s_63 = { 5, { 95,112,46,120,43,0 } };
static const struct { int32_t len; char d[4]; } s_64 = { 3, { 95,99,42,0 } };
static const struct { int32_t len; char d[7]; } s_65 = { 6, { 95,112,46,121,41,43,0 } };
int64_t t_66 = (int64_t)1;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613875, t_66, v3->len);
tn_str * t_67 = ((tn_str * *)v3->p)[t_66];
static const struct { int32_t len; char d[13]; } s_68 = { 12, { 46,120,121,44,48,46,48,44,49,46,48,41,0 } };
tn_str * t_69 = tn_concat_n((tn_str *[]){ t_54, ((tn_str *)&s_55), t_56, ((tn_str *)&s_57), v2, ((tn_str *)&s_58), v2, ((tn_str *)&s_59), v2, ((tn_str *)&s_60), v2, ((tn_str *)&s_61), v2, ((tn_str *)&s_62), v2, ((tn_str *)&s_63), v2, ((tn_str *)&s_64), v2, ((tn_str *)&s_65), t_67, ((tn_str *)&s_68) }, 22);
return t_69;
}
static const struct { int32_t len; char d[9]; } s_70 = { 8, { 102,108,105,112,98,111,111,107,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_70)))) {
static const struct { int32_t len; char d[7]; } s_71 = { 6, { 102,108,111,97,116,32,0 } };
static const struct { int32_t len; char d[14]; } s_72 = { 13, { 95,99,61,109,97,120,40,102,108,111,111,114,40,0 } };
int64_t t_73 = (int64_t)1;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613878, t_73, v3->len);
tn_str * t_74 = ((tn_str * *)v3->p)[t_73];
static const struct { int32_t len; char d[10]; } s_75 = { 9, { 46,114,41,44,49,46,48,41,44,0 } };
static const struct { int32_t len; char d[14]; } s_76 = { 13, { 95,114,61,109,97,120,40,102,108,111,111,114,40,0 } };
int64_t t_77 = (int64_t)2;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613878, t_77, v3->len);
tn_str * t_78 = ((tn_str * *)v3->p)[t_77];
static const struct { int32_t len; char d[17]; } s_79 = { 16, { 46,114,41,44,49,46,48,41,59,32,102,108,111,97,116,32,0 } };
static const struct { int32_t len; char d[14]; } s_80 = { 13, { 95,102,61,102,108,111,111,114,40,109,97,120,40,0 } };
int64_t t_81 = (int64_t)3;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613878, t_81, v3->len);
tn_str * t_82 = ((tn_str * *)v3->p)[t_81];
static const struct { int32_t len; char d[11]; } s_83 = { 10, { 46,114,44,48,46,48,41,41,59,32,0 } };
static const struct { int32_t len; char d[11]; } s_84 = { 10, { 95,102,45,61,102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[5]; } s_85 = { 4, { 95,102,47,40,0 } };
static const struct { int32_t len; char d[4]; } s_86 = { 3, { 95,99,42,0 } };
static const struct { int32_t len; char d[6]; } s_87 = { 5, { 95,114,41,41,42,0 } };
static const struct { int32_t len; char d[4]; } s_88 = { 3, { 95,99,42,0 } };
static const struct { int32_t len; char d[5]; } s_89 = { 4, { 95,114,59,10,0 } };
tn_str * t_90 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_71), v2, ((tn_str *)&s_72), t_74, ((tn_str *)&s_75), v2, ((tn_str *)&s_76), t_78, ((tn_str *)&s_79), v2, ((tn_str *)&s_80), t_82, ((tn_str *)&s_83), v2, ((tn_str *)&s_84), v2, ((tn_str *)&s_85), v2, ((tn_str *)&s_86), v2, ((tn_str *)&s_87), v2, ((tn_str *)&s_88), v2, ((tn_str *)&s_89) }, 25);
tn_str * t_91 = tn_keep_ks(t_90, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, ks);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, ks);
#endif
((tn_str * *)v4->p)[v4->len++] = t_91;
tn_str * t_92 = v0->f3;
static const struct { int32_t len; char d[3]; } s_93 = { 2, { 40,40,0 } };
int64_t t_94 = (int64_t)0;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613879, t_94, v3->len);
tn_str * t_95 = ((tn_str * *)v3->p)[t_94];
static const struct { int32_t len; char d[5]; } s_96 = { 4, { 46,120,121,43,0 } };
tn_str * t_97 = v0->f1;
static const struct { int32_t len; char d[2]; } s_98 = { 1, { 40,0 } };
static const struct { int32_t len; char d[10]; } s_99 = { 9, { 95,102,45,102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[4]; } s_100 = { 3, { 95,102,47,0 } };
static const struct { int32_t len; char d[5]; } s_101 = { 4, { 95,99,41,42,0 } };
static const struct { int32_t len; char d[10]; } s_102 = { 9, { 95,99,44,102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[4]; } s_103 = { 3, { 95,102,47,0 } };
static const struct { int32_t len; char d[7]; } s_104 = { 6, { 95,99,41,41,41,47,0 } };
tn_str * t_105 = v0->f1;
static const struct { int32_t len; char d[2]; } s_106 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_107 = { 3, { 95,99,44,0 } };
static const struct { int32_t len; char d[13]; } s_108 = { 12, { 95,114,41,44,48,46,48,44,49,46,48,41,0 } };
tn_str * t_109 = tn_concat_n((tn_str *[]){ t_92, ((tn_str *)&s_93), t_95, ((tn_str *)&s_96), t_97, ((tn_str *)&s_98), v2, ((tn_str *)&s_99), v2, ((tn_str *)&s_100), v2, ((tn_str *)&s_101), v2, ((tn_str *)&s_102), v2, ((tn_str *)&s_103), v2, ((tn_str *)&s_104), t_105, ((tn_str *)&s_106), v2, ((tn_str *)&s_107), v2, ((tn_str *)&s_108) }, 24);
return t_109;
}
static const struct { int32_t len; char d[6]; } s_110 = { 5, { 110,111,105,115,101,0 } };
uint8_t t_111 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_110)));
if (!t_111) {
static const struct { int32_t len; char d[14]; } s_112 = { 13, { 103,114,97,100,105,101,110,116,78,111,105,115,101,0 } };
t_111 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_112)));
}
uint8_t t_113 = t_111;
if (!t_113) {
static const struct { int32_t len; char d[8]; } s_114 = { 7, { 118,111,114,111,110,111,105,0 } };
t_113 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_114)));
}
if (t_113) {
tn_str * t_115 = v0->f1;
static const struct { int32_t len; char d[2]; } s_116 = { 1, { 32,0 } };
static const struct { int32_t len; char d[10]; } s_117 = { 9, { 95,105,61,102,108,111,111,114,40,0 } };
int64_t t_118 = (int64_t)0;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613882, t_118, v3->len);
tn_str * t_119 = ((tn_str * *)v3->p)[t_118];
static const struct { int32_t len; char d[6]; } s_120 = { 5, { 46,120,121,41,44,0 } };
static const struct { int32_t len; char d[10]; } s_121 = { 9, { 95,102,61,102,114,97,99,116,40,0 } };
int64_t t_122 = (int64_t)0;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613882, t_122, v3->len);
tn_str * t_123 = ((tn_str * *)v3->p)[t_122];
static const struct { int32_t len; char d[7]; } s_124 = { 6, { 46,120,121,41,59,10,0 } };
tn_str * t_125 = tn_concat_n((tn_str *[]){ t_115, ((tn_str *)&s_116), v2, ((tn_str *)&s_117), t_119, ((tn_str *)&s_120), v2, ((tn_str *)&s_121), t_123, ((tn_str *)&s_124) }, 10);
tn_str * t_126 = tn_keep_ks(t_125, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, ks);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, ks);
#endif
((tn_str * *)v4->p)[v4->len++] = t_126;
tn_str * t_127;
static const struct { int32_t len; char d[8]; } s_128 = { 7, { 118,111,114,111,110,111,105,0 } };
uint8_t t_129 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_128)));
switch (t_129) {
case INT64_C(1):
{
tn_ks = ks; tn_ksd = 0;
tn_str * t_130 = f__cells_shader_nodes(v0, v2, v4);
t_127 = t_130;
break;
}
default: {
static const struct { int32_t len; char d[14]; } s_131 = { 13, { 103,114,97,100,105,101,110,116,78,111,105,115,101,0 } };
tn_ks = ks; tn_ksd = 0;
tn_str * t_132 = f__lattice_shader_nodes(v0, v2, ((uint8_t)tn_streq(v1, ((tn_str *)&s_131))), v4);
t_127 = t_132;
break;
}
}
return t_127;
}
static const struct { int32_t len; char d[17]; } s_133 = { 16, { 110,111,114,109,97,108,70,114,111,109,72,101,105,103,104,116,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_133)))) {
tn_ks = ks; tn_ksd = 0;
tn_str * t_134 = f__relief_shader_nodes(v0, v3, v2, v4);
return t_134;
}
tn_str * t_135;
int32_t t_136 = v3->len;
int32_t t_137 = t_136;
switch (t_137) {
case INT64_C(0):
{
tn_str * t_138 = f__source_shader_nodes(v0, v1);
t_135 = t_138;
break;
}
case INT64_C(1):
{
int64_t t_139 = (int64_t)0;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613888, t_139, v3->len);
tn_str * t_140 = ((tn_str * *)v3->p)[t_139];
tn_str * t_141 = f__of_one_shader_nodes(v0, v1, t_140);
t_135 = t_141;
break;
}
case INT64_C(2):
{
int64_t t_142 = (int64_t)0;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613889, t_142, v3->len);
tn_str * t_143 = ((tn_str * *)v3->p)[t_142];
int64_t t_144 = (int64_t)1;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)v3->len, 0)) tn_panic(1, 21491613889, t_144, v3->len);
tn_str * t_145 = ((tn_str * *)v3->p)[t_144];
tn_str * t_146 = f__of_two_shader_nodes(v0, v1, t_143, t_145);
t_135 = t_146;
break;
}
default: {
tn_str * t_147 = f__of_more(v0, v1, v3);
t_135 = t_147;
break;
}
}
return t_135;
}
static inline uint8_t f__digit_shader_sums(int32_t v0) {
uint8_t t_1 = (v0 >= 48);
if (t_1) {
t_1 = (v0 <= 57);
}
return t_1;
}
static inline uint8_t f__letter_shader_sums(int32_t v0) {
uint8_t t_1 = (v0 >= 97);
if (t_1) {
t_1 = (v0 <= 122);
}
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = (v0 >= 65);
if (t_3) {
t_3 = (v0 <= 90);
}
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
t_4 = (v0 == 95);
}
return t_4;
}
static tn_enum * f__number_shader_sums(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
double v6;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 69,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 101,0 } };
tn_str * t_3 = tn_replace(v0, ((tn_str *)&s_1), ((tn_str *)&s_2), 21508390953);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 101,0 } };
tn_arr * t_5 = tn_split(t_3, ((tn_str *)&s_4), 21508390953);
v1 = t_5;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390954, t_6, v1->len);
tn_str * t_7 = ((tn_str * *)v1->p)[t_6];
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 46,0 } };
tn_arr * t_9 = tn_split(t_7, ((tn_str *)&s_8), 21508390954);
v2 = t_9;
int32_t t_10 = v2->len;
if ((t_10 <= 2)) {
tn_str * t_11;
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508390956, t_12, v2->len);
tn_str * t_13 = ((tn_str * *)v2->p)[t_12];
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
uint8_t t_15 = ((uint8_t)tn_streq(t_13, ((tn_str *)&s_14)));
switch (t_15) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 48,0 } };
t_11 = ((tn_str *)&s_16);
break;
}
default: {
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508390956, t_17, v2->len);
tn_str * t_18 = ((tn_str * *)v2->p)[t_17];
t_11 = t_18;
break;
}
}
v3 = t_11;
tn_str * t_19;
int32_t t_20 = v2->len;
uint8_t t_21 = (t_20 < 2);
if (!t_21) {
int64_t t_22 = (int64_t)1;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508390957, t_22, v2->len);
tn_str * t_23 = ((tn_str * *)v2->p)[t_22];
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
t_21 = ((uint8_t)tn_streq(t_23, ((tn_str *)&s_24)));
}
uint8_t t_25 = t_21;
switch (t_25) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 48,0 } };
t_19 = ((tn_str *)&s_26);
break;
}
default: {
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508390957, t_27, v2->len);
tn_str * t_28 = ((tn_str * *)v2->p)[t_27];
t_19 = t_28;
break;
}
}
v4 = t_19;
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 46,0 } };
tn_str * t_30;
int32_t t_31 = v1->len;
uint8_t t_32 = (t_31 > 1);
switch (t_32) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 101,0 } };
int64_t t_34 = (int64_t)1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390958, t_34, v1->len);
tn_str * t_35 = ((tn_str * *)v1->p)[t_34];
tn_str * t_36 = tn_concat(((tn_str *)&s_33), t_35);
t_30 = t_36;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_37 = { 0, { 0 } };
t_30 = ((tn_str *)&s_37);
break;
}
}
tn_str * t_38 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_29), v4, t_30 }, 4);
v5 = t_38;
uint8_t t_39 = tn_is_float(v5, 21508390959);
if (t_39) {
double t_40 = tn_parse_float(v5, 21508390960);
v6 = t_40;
double t_41 = fabs(v6);
if ((t_41 <= (1000000.0))) {
tn_enum * t_42 = tn_alloc(sizeof(V_70b88fff_2));
t_42->tag = 0;
((V_70b88fff_2 *)t_42)->f0 = v6;
return t_42;
}
}
}
static const struct { int32_t len; char d[13]; } s_43 = { 12, { 98,97,100,32,110,117,109,98,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 39,0 } };
tn_str * t_45 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_43), v0, ((tn_str *)&s_44) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_97));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_97));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_97 *)t_46)->f0 = t_45;
#else
((V_ea9277c9_97 *)t_46)->f0 = t_45;
#endif
return t_46;
}
static tn_enum * f__words_shader_sums(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_str * v6;
tn_str * v7;
double v8;
tn_arr * t_1 = f_bytes_of_game_data(v0);
v1 = t_1;
int32_t t_2 = v1->len;
uint8_t t_3 = (t_2 == 0);
if (!t_3) {
int32_t t_4 = v1->len;
t_3 = (t_4 > 2048);
}
if (t_3) {
static const struct { int32_t len; char d[19]; } s_5 = { 18, { 115,111,117,114,99,101,32,109,117,115,116,32,98,101,32,49,46,46,0 } };
_Alignas(8) char b_6[72];
tn_str * t_7 = tn_str_int_at(b_6, 2048);
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 32,98,121,116,101,115,0 } };
tn_str * t_9 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), t_7, ((tn_str *)&s_8) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_331));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_331));
#endif
t_10->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_331 *)t_10)->f0 = t_9;
#else
((V_ea9277c9_331 *)t_10)->f0 = t_9;
#endif
return t_10;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 21508390970);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 21508390970);
#endif
v2 = t_11;
v3 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
for (;;) { tn_release(m_12); tn_del_round(dr_13);
int32_t t_14 = v1->len;
if (!(v3 < t_14)) break;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390973, t_15, v1->len);
int32_t t_16 = ((tn_u8 *)v1->p)[t_15];
v4 = t_16;
uint8_t t_17 = (v4 == 32);
if (!t_17) {
t_17 = (v4 == 9);
}
uint8_t t_18 = t_17;
if (!t_18) {
t_18 = (v4 == 10);
}
uint8_t t_19 = t_18;
if (!t_19) {
t_19 = (v4 == 13);
}
if (t_19) {
v3 = (v3 + 1);
continue;
}
int32_t t_20 = v2->len;
if ((t_20 >= 512)) {
static const struct { int32_t len; char d[16]; } s_21 = { 15, { 116,111,111,32,109,97,110,121,32,116,111,107,101,110,115,0 } };
tn_str * t_22 = tn_keep_str(((tn_str *)&s_21), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_23 = tn_alloc_in(&sv0, sizeof(V_93a359bc_331));
#else
tn_enum * t_23 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_331));
#endif
t_23->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_331 *)t_23)->f0 = t_22;
#else
((V_ea9277c9_331 *)t_23)->f0 = t_22;
#endif
tn_enum * t_24 = t_23;
tn_side_exit(&sv0);
tn_enum * t_25 = t_24;
tn_del_out(dr_13);
return t_25;
}
v5 = v3;
uint8_t t_26 = f__digit_shader_sums(v4);
uint8_t t_27 = t_26;
if (!t_27) {
uint8_t t_28 = (v4 == 46);
if (t_28) {
int32_t t_29 = v1->len;
t_28 = ((v3 + 1) < t_29);
}
uint8_t t_30 = t_28;
if (t_30) {
int64_t t_31 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390980, t_31, v1->len);
int32_t t_32 = ((tn_u8 *)v1->p)[t_31];
uint8_t t_33 = f__digit_shader_sums(t_32);
t_30 = t_33;
}
t_27 = t_30;
}
if (t_27) {
for (;;) {
int32_t t_34 = v1->len;
uint8_t t_35 = (v5 < t_34);
if (t_35) {
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390981, t_36, v1->len);
int32_t t_37 = ((tn_u8 *)v1->p)[t_36];
uint8_t t_38 = f__digit_shader_sums(t_37);
uint8_t t_39 = t_38;
if (!t_39) {
int64_t t_40 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390981, t_40, v1->len);
int32_t t_41 = ((tn_u8 *)v1->p)[t_40];
t_39 = (t_41 == 46);
}
t_35 = t_39;
}
if (!t_35) break;
v5 = (v5 + 1);
}


int32_t t_42 = v1->len;
uint8_t t_43 = (v5 < t_42);
if (t_43) {
int64_t t_44 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390982, t_44, v1->len);
int32_t t_45 = ((tn_u8 *)v1->p)[t_44];
uint8_t t_46 = (t_45 == 101);
if (!t_46) {
int64_t t_47 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390982, t_47, v1->len);
int32_t t_48 = ((tn_u8 *)v1->p)[t_47];
t_46 = (t_48 == 69);
}
t_43 = t_46;
}
if (t_43) {
v5 = (v5 + 1);
int32_t t_49 = v1->len;
uint8_t t_50 = (v5 < t_49);
if (t_50) {
int64_t t_51 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390984, t_51, v1->len);
int32_t t_52 = ((tn_u8 *)v1->p)[t_51];
uint8_t t_53 = (t_52 == 43);
if (!t_53) {
int64_t t_54 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390984, t_54, v1->len);
int32_t t_55 = ((tn_u8 *)v1->p)[t_54];
t_53 = (t_55 == 45);
}
t_50 = t_53;
}
if (t_50) {
v5 = (v5 + 1);
}
for (;;) {
int32_t t_56 = v1->len;
uint8_t t_57 = (v5 < t_56);
if (t_57) {
int64_t t_58 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390985, t_58, v1->len);
int32_t t_59 = ((tn_u8 *)v1->p)[t_58];
uint8_t t_60 = f__digit_shader_sums(t_59);
t_57 = t_60;
}
if (!t_57) break;
v5 = (v5 + 1);
}


}
tn_arr * t_61 = tn_arr_slice(v1, v3, (int64_t)v5, 1, 5176, 21508390987);
tn_str * t_62 = tn_str_bytes(t_61);
v6 = t_62;
tn_str * t_63 = tn_keep_str(v6, &sv0);
double t_64;
tn_enum * t_65 = f__number_shader_sums(v6);
tn_enum * t_66 = t_65;
switch (t_66->tag) {
case INT64_C(0):
{
v8 = ((V_70b88fff_2 *)t_66)->f0;
t_64 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_97 *)t_66)->f0;
tn_enum * t_67 = tn_alloc(sizeof(V_93a359bc_331));
#else
v7 = ((V_ea9277c9_97 *)t_66)->f0;
tn_enum * t_67 = tn_alloc(sizeof(V_ea9277c9_331));
#endif
t_67->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_331 *)t_67)->f0 = v7;
#else
((V_ea9277c9_331 *)t_67)->f0 = v7;
#endif
tn_enum * t_68 = t_67;
tn_side_drop(&sv0);
tn_enum * t_69 = t_68;
tn_del_out(dr_13);
return t_69;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
S_shader_sums__Word * t_70 = tn_alloc_in(&sv0, sizeof(S_shader_sums__Word));
t_70->f0 = 0;
t_70->f1 = t_63;
t_70->f2 = t_64;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((S_shader_sums__Word * *)v2->p)[v2->len++] = t_70;
} else {
uint8_t t_71 = f__letter_shader_sums(v4);
if (t_71) {
for (;;) {
int32_t t_72 = v1->len;
uint8_t t_73 = (v5 < t_72);
if (t_73) {
int64_t t_74 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390990, t_74, v1->len);
int32_t t_75 = ((tn_u8 *)v1->p)[t_74];
uint8_t t_76 = f__letter_shader_sums(t_75);
uint8_t t_77 = t_76;
if (!t_77) {
int64_t t_78 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v1->len, 0)) tn_panic(1, 21508390990, t_78, v1->len);
int32_t t_79 = ((tn_u8 *)v1->p)[t_78];
uint8_t t_80 = f__digit_shader_sums(t_79);
t_77 = t_80;
}
t_73 = t_77;
}
if (!t_73) break;
v5 = (v5 + 1);
}


int32_t t_81; if (__builtin_expect(__builtin_sub_overflow(v5, v3, &t_81), 0)) tn_panic(217, 21508390991, 0, 0);
if ((t_81 > 32)) {
static const struct { int32_t len; char d[14]; } s_82 = { 13, { 110,97,109,101,32,116,111,111,32,108,111,110,103,0 } };
tn_str * t_83 = tn_keep_str(((tn_str *)&s_82), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_84 = tn_alloc_in(&sv0, sizeof(V_93a359bc_331));
#else
tn_enum * t_84 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_331));
#endif
t_84->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_331 *)t_84)->f0 = t_83;
#else
((V_ea9277c9_331 *)t_84)->f0 = t_83;
#endif
tn_enum * t_85 = t_84;
tn_side_exit(&sv0);
tn_enum * t_86 = t_85;
tn_del_out(dr_13);
return t_86;
}
tn_arr * t_87 = tn_arr_slice(v1, v3, (int64_t)v5, 1, 5176, 21508390992);
tn_str * t_88 = tn_str_bytes(t_87);
tn_str * t_89 = tn_keep_str(t_88, &sv0);
S_shader_sums__Word * t_90 = tn_alloc_in(&sv0, sizeof(S_shader_sums__Word));
t_90->f0 = 1;
t_90->f1 = t_89;
t_90->f2 = (0.0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((S_shader_sums__Word * *)v2->p)[v2->len++] = t_90;
} else {
v5 = (v5 + 1);
uint8_t t_91 = (v4 >= 128);
if (!t_91) {
static const struct { int32_t len; char d[9]; } s_92 = { 8, { 43,45,42,47,40,41,44,46,0 } };
tn_arr * t_93 = tn_arr_slice(v1, v3, (int64_t)v5, 1, 5176, 21508390995);
tn_str * t_94 = tn_str_bytes(t_93);
uint8_t t_95 = tn_find(((tn_str *)&s_92), t_94) >= 0;
t_91 = (!t_95);
}
if (t_91) {
static const struct { int32_t len; char d[21]; } s_96 = { 20, { 117,110,101,120,112,101,99,116,101,100,32,99,104,97,114,97,99,116,101,114,0 } };
tn_str * t_97 = tn_keep_str(((tn_str *)&s_96), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_98 = tn_alloc_in(&sv0, sizeof(V_93a359bc_331));
#else
tn_enum * t_98 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_331));
#endif
t_98->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_331 *)t_98)->f0 = t_97;
#else
((V_ea9277c9_331 *)t_98)->f0 = t_97;
#endif
tn_enum * t_99 = t_98;
tn_side_exit(&sv0);
tn_enum * t_100 = t_99;
tn_del_out(dr_13);
return t_100;
}
tn_arr * t_101 = tn_arr_slice(v1, v3, (int64_t)v5, 1, 5176, 21508390996);
tn_str * t_102 = tn_str_bytes(t_101);
tn_str * t_103 = tn_keep_str(t_102, &sv0);
S_shader_sums__Word * t_104 = tn_alloc_in(&sv0, sizeof(S_shader_sums__Word));
t_104->f0 = 2;
t_104->f1 = t_103;
t_104->f2 = (0.0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((S_shader_sums__Word * *)v2->p)[v2->len++] = t_104;
}
}
v3 = v5;
}
tn_release(m_12); tn_del_round(dr_13);
tn_side_exit(&sv0); tn_del_out(dr_13);
int32_t t_105 = v2->len;
if ((t_105 == 0)) {
static const struct { int32_t len; char d[6]; } s_106 = { 5, { 101,109,112,116,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_107 = tn_alloc(sizeof(V_93a359bc_331));
#else
tn_enum * t_107 = tn_alloc(sizeof(V_ea9277c9_331));
#endif
t_107->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_331 *)t_107)->f0 = ((tn_str *)&s_106);
#else
((V_ea9277c9_331 *)t_107)->f0 = ((tn_str *)&s_106);
#endif
return t_107;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_108 = tn_alloc(sizeof(V_caa9cd69_92));
#else
tn_enum * t_108 = tn_alloc(sizeof(V_9cbc26ad_92));
#endif
t_108->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_92 *)t_108)->f0 = v2;
#else
((V_9cbc26ad_92 *)t_108)->f0 = v2;
#endif
return t_108;
}
static inline uint8_t f__next_shader_sums(S_shader_sums__Sum * v0, tn_str * v1) {
int32_t t_1 = v0->f5;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_1 < t_3);
if (t_4) {
tn_arr * t_5 = v0->f0;
int32_t t_6 = v0->f5;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 21508391004, t_7, t_5->len);
S_shader_sums__Word * t_8 = ((S_shader_sums__Word * *)t_5->p)[t_7];
int32_t t_9 = t_8->f0;
t_4 = (t_9 == 2);
}
uint8_t t_10 = t_4;
if (t_10) {
tn_arr * t_11 = v0->f0;
int32_t t_12 = v0->f5;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 21508391004, t_13, t_11->len);
S_shader_sums__Word * t_14 = ((S_shader_sums__Word * *)t_11->p)[t_13];
tn_str * t_15 = t_14->f1;
t_10 = ((uint8_t)tn_streq(t_15, v1));
}
return t_10;
}
static tn_enum * f__expect_shader_sums(S_shader_sums__Sum * v0, tn_str * v1) {
uint8_t t_1 = f__next_shader_sums(v0, v1);
if ((!t_1)) {
static const struct { int32_t len; char d[11]; } s_2 = { 10, { 101,120,112,101,99,116,101,100,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_5)->f0 = t_4;
#else
((V_ea9277c9_13 *)t_5)->f0 = t_4;
#endif
return t_5;
}
int32_t t_6 = v0->f5;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 21508391008, 0, 0);
v0->f5 = t_7;
return ((tn_enum *)&tags[0]);
}
static inline tn_str * f__four_shader_sums(S_shader_sums__Sum * v0) {
tn_str * t_1;
uint8_t t_2 = v0->f2;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 102,108,111,97,116,52,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 118,101,99,52,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
}
return t_1;
}
static tn_enum * f__line_shader_sums(S_shader_sums__Sum * v0, tn_str * v1) {
tn_str * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f6;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 21508391015, 0, 0);
v0->f6 = t_2;
int32_t t_3 = v0->f6;
if ((t_3 > 256)) {
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 116,111,111,32,99,111,109,112,108,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_5)->f0 = ((tn_str *)&s_4);
#else
((V_ea9277c9_22 *)t_5)->f0 = ((tn_str *)&s_4);
#endif
return t_5;
}
tn_str * t_6 = v0->f3;
static const struct { int32_t len; char d[3]; } s_7 = { 2, { 95,101,0 } };
int32_t t_8 = v0->f6;
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, t_8);
tn_str * t_11 = tn_concat_n((tn_str *[]){ t_6, ((tn_str *)&s_7), t_10 }, 3);
v2 = t_11;
tn_arr * t_12 = v0->f4;
tn_str * t_13 = f__four_shader_sums(v0);
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 32,0 } };
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 32,61,32,0 } };
static const struct { int32_t len; char d[3]; } s_16 = { 2, { 59,10,0 } };
tn_str * t_17 = tn_concat_n((tn_str *[]){ t_13, ((tn_str *)&s_14), v2, ((tn_str *)&s_15), v1, ((tn_str *)&s_16) }, 6);
tn_str * t_18 = tn_keep_ks(t_17, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_12->len == t_12->cap, 0)) tn_grow_in(t_12, 8, ks);
#else
if (__builtin_expect(t_12->len == t_12->cap, 0)) tn_grow_in(t_12, 4, ks);
#endif
((tn_str * *)t_12->p)[t_12->len++] = t_18;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_19->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_19)->f0 = v2;
#else
((V_ea9277c9_21 *)t_19)->f0 = v2;
#endif
return t_19;
}
static tn_str * f__plain_shader_sums(S_shader_sums__Sum * v0, double v1) {
tn_str * t_1 = f__four_shader_sums(v0);
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 40,0 } };
tn_str * t_3 = f_fixed_answer(v1, 8);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 41,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ t_1, ((tn_str *)&s_2), t_3, ((tn_str *)&s_4) }, 4);
return t_5;
}
static tn_enum * f__away_shader_sums(S_shader_sums__Sum * v0, tn_str * v1) {
tn_str * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = f__four_shader_sums(v0);
v2 = t_1;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 109,105,120,40,0 } };
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 40,45,49,46,48,41,44,0 } };
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 40,49,46,48,41,44,115,116,101,112,40,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 40,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[12]; } s_6 = { 11, { 41,41,42,109,97,120,40,97,98,115,40,0 } };
static const struct { int32_t len; char d[3]; } s_7 = { 2, { 41,44,0 } };
static const struct { int32_t len; char d[11]; } s_8 = { 10, { 40,48,46,48,48,48,48,49,41,41,0 } };
tn_str * t_9 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v2, ((tn_str *)&s_3), v2, ((tn_str *)&s_4), v2, ((tn_str *)&s_5), v1, ((tn_str *)&s_6), v1, ((tn_str *)&s_7), v2, ((tn_str *)&s_8) }, 13);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_10 = f__line_shader_sums(v0, t_9);
return t_10;
}
static tn_enum * f__sum_shader_sums(S_shader_sums__Sum * v0, int32_t v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int own4 = 0;
if ((v1 > 24)) {
static const struct { int32_t len; char d[18]; } s_1 = { 17, { 110,101,115,116,101,100,32,116,111,111,32,100,101,101,112,108,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_22 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
tn_str * t_3;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_4 = f__product_shader_sums(v0, v1);
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_21 *)t_5)->f0;
#else
v3 = ((V_ea9277c9_21 *)t_5)->f0;
#endif
t_3 = v3;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc_22 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_22));
#else
v2 = ((V_ea9277c9_22 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_6)->f0 = v2;
#else
((V_ea9277c9_22 *)t_6)->f0 = v2;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v4 = t_3;
own4 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (;;) { tn_release(m_7); tn_del_round(dr_8);
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 43,0 } };
uint8_t t_10 = f__next_shader_sums(v0, ((tn_str *)&s_9));
uint8_t t_11 = t_10;
if (!t_11) {
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 45,0 } };
uint8_t t_13 = f__next_shader_sums(v0, ((tn_str *)&s_12));
t_11 = t_13;
}
if (!t_11) break;
tn_arr * t_14 = v0->f0;
int32_t t_15 = v0->f5;
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 21508391034, t_16, t_14->len);
S_shader_sums__Word * t_17 = ((S_shader_sums__Word * *)t_14->p)[t_16];
tn_str * t_18 = t_17->f1;
v5 = t_18;
int32_t t_19 = v0->f5;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 21508391035, 0, 0);
v0->f5 = t_20;
tn_str * t_21;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_22 = f__product_shader_sums(v0, v1);
tn_enum * t_23 = t_22;
switch (t_23->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_21 *)t_23)->f0;
#else
v7 = ((V_ea9277c9_21 *)t_23)->f0;
#endif
t_21 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_22 *)t_23)->f0;
#else
v6 = ((V_ea9277c9_22 *)t_23)->f0;
#endif
tn_str * t_24 = tn_keep_str(v6, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_25 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_25 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_25->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_25)->f0 = t_24;
#else
((V_ea9277c9_22 *)t_25)->f0 = t_24;
#endif
tn_enum * t_26 = t_25;
tn_side_exit(&sv0);
tn_enum * t_27 = t_26;
tn_del_out(dr_8);
return t_27;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_21;
tn_str * t_28;
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 32,0 } };
static const struct { int32_t len; char d[2]; } s_30 = { 1, { 32,0 } };
tn_str * t_31 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_29), v5, ((tn_str *)&s_30), v8 }, 5);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_32 = f__line_shader_sums(v0, t_31);
tn_enum * t_33 = t_32;
switch (t_33->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_21 *)t_33)->f0;
#else
v10 = ((V_ea9277c9_21 *)t_33)->f0;
#endif
t_28 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_22 *)t_33)->f0;
#else
v9 = ((V_ea9277c9_22 *)t_33)->f0;
#endif
tn_str * t_34 = tn_keep_str(v9, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_35 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_35 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_35->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_35)->f0 = t_34;
#else
((V_ea9277c9_22 *)t_35)->f0 = t_34;
#endif
tn_enum * t_36 = t_35;
tn_side_exit(&sv0);
tn_enum * t_37 = t_36;
tn_del_out(dr_8);
return t_37;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v4 = tn_set_in(v4, own4, t_28, &sv0); own4 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
own4 = 0;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_38->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_38)->f0 = v4;
#else
((V_ea9277c9_21 *)t_38)->f0 = v4;
#endif
return t_38;
}
static tn_enum * f__product_shader_sums(S_shader_sums__Sum * v0, int32_t v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
uint8_t v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
tn_str * v11;
tn_str * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int own4 = 0;
tn_str * t_1;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_2 = f__signed_shader_sums(v0, v1);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_21 *)t_3)->f0;
#else
v3 = ((V_ea9277c9_21 *)t_3)->f0;
#endif
t_1 = v3;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc_22 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_22));
#else
v2 = ((V_ea9277c9_22 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_4)->f0 = v2;
#else
((V_ea9277c9_22 *)t_4)->f0 = v2;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v4 = t_1;
own4 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (;;) { tn_release(m_5); tn_del_round(dr_6);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 42,0 } };
uint8_t t_8 = f__next_shader_sums(v0, ((tn_str *)&s_7));
uint8_t t_9 = t_8;
if (!t_9) {
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 47,0 } };
uint8_t t_11 = f__next_shader_sums(v0, ((tn_str *)&s_10));
t_9 = t_11;
}
if (!t_9) break;
tn_arr * t_12 = v0->f0;
int32_t t_13 = v0->f5;
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 21508391045, t_14, t_12->len);
S_shader_sums__Word * t_15 = ((S_shader_sums__Word * *)t_12->p)[t_14];
tn_str * t_16 = t_15->f1;
static const struct { int32_t len; char d[2]; } s_17 = { 1, { 42,0 } };
v5 = ((uint8_t)tn_streq(t_16, ((tn_str *)&s_17)));
int32_t t_18 = v0->f5;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 21508391046, 0, 0);
v0->f5 = t_19;
tn_str * t_20;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_21 = f__signed_shader_sums(v0, v1);
tn_enum * t_22 = t_21;
switch (t_22->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_21 *)t_22)->f0;
#else
v7 = ((V_ea9277c9_21 *)t_22)->f0;
#endif
t_20 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_22 *)t_22)->f0;
#else
v6 = ((V_ea9277c9_22 *)t_22)->f0;
#endif
tn_str * t_23 = tn_keep_str(v6, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_24 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_24)->f0 = t_23;
#else
((V_ea9277c9_22 *)t_24)->f0 = t_23;
#endif
tn_enum * t_25 = t_24;
tn_side_exit(&sv0);
tn_enum * t_26 = t_25;
tn_del_out(dr_6);
return t_26;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_20;
if ((!v5)) {
tn_str * t_27;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__away_shader_sums(v0, v8);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_21 *)t_29)->f0;
#else
v10 = ((V_ea9277c9_21 *)t_29)->f0;
#endif
t_27 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_22 *)t_29)->f0;
#else
v9 = ((V_ea9277c9_22 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v9, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_22 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_6);
return t_33;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_27;
}
tn_str * t_34;
tn_str * t_35;
uint8_t t_36 = v5;
switch (t_36) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 32,42,32,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_37), v8 }, 3);
t_35 = t_38;
break;
}
default: {
static const struct { int32_t len; char d[4]; } s_39 = { 3, { 32,47,32,0 } };
tn_str * t_40 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_39), v8 }, 3);
t_35 = t_40;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_41 = f__line_shader_sums(v0, t_35);
tn_enum * t_42 = t_41;
switch (t_42->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_21 *)t_42)->f0;
#else
v12 = ((V_ea9277c9_21 *)t_42)->f0;
#endif
t_34 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_22 *)t_42)->f0;
#else
v11 = ((V_ea9277c9_22 *)t_42)->f0;
#endif
tn_str * t_43 = tn_keep_str(v11, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_44 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_44 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_44->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_44)->f0 = t_43;
#else
((V_ea9277c9_22 *)t_44)->f0 = t_43;
#endif
tn_enum * t_45 = t_44;
tn_side_exit(&sv0);
tn_enum * t_46 = t_45;
tn_del_out(dr_6);
return t_46;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v4 = tn_set_in(v4, own4, t_34, &sv0); own4 = 1;
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
own4 = 0;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_47 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_47 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_47->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_47)->f0 = v4;
#else
((V_ea9277c9_21 *)t_47)->f0 = v4;
#endif
return t_47;
}
static tn_enum * f__signed_shader_sums(S_shader_sums__Sum * v0, int32_t v1) {
int32_t v2;
int32_t v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
int32_t v7;
tn_str * v8;
tn_str * v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int own6 = 0;
v2 = 0;
v3 = v1;
for (;;) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 45,0 } };
uint8_t t_2 = f__next_shader_sums(v0, ((tn_str *)&s_1));
uint8_t t_3 = t_2;
if (!t_3) {
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 43,0 } };
uint8_t t_5 = f__next_shader_sums(v0, ((tn_str *)&s_4));
t_3 = t_5;
}
if (!t_3) break;
tn_arr * t_6 = v0->f0;
int32_t t_7 = v0->f5;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 21508391058, t_8, t_6->len);
S_shader_sums__Word * t_9 = ((S_shader_sums__Word * *)t_6->p)[t_8];
tn_str * t_10 = t_9->f1;
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 45,0 } };
if (((uint8_t)tn_streq(t_10, ((tn_str *)&s_11)))) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_12), 0)) tn_panic(217, 21508391058, 0, 0);
v2 = t_12;
}
int32_t t_13 = v0->f5;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 1, &t_14), 0)) tn_panic(217, 21508391059, 0, 0);
v0->f5 = t_14;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_15), 0)) tn_panic(217, 21508391060, 0, 0);
v3 = t_15;
}


tn_str * t_16;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_17 = f__parts_shader_sums(v0, v3);
tn_enum * t_18 = t_17;
switch (t_18->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_21 *)t_18)->f0;
#else
v5 = ((V_ea9277c9_21 *)t_18)->f0;
#endif
t_16 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_22 *)t_18)->f0;
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_22));
#else
v4 = ((V_ea9277c9_22 *)t_18)->f0;
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_19->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_19)->f0 = v4;
#else
((V_ea9277c9_22 *)t_19)->f0 = v4;
#endif
return t_19;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t_16;
own6 = 0;
int32_t t_20 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
{
for (v7 = 0; v7 < t_20; v7++) { tn_release(m_21); tn_del_round(dr_22);
tn_str * t_23;
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 45,0 } };
tn_str * t_25 = tn_concat(((tn_str *)&s_24), v6);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_26 = f__line_shader_sums(v0, t_25);
tn_enum * t_27 = t_26;
switch (t_27->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_21 *)t_27)->f0;
#else
v9 = ((V_ea9277c9_21 *)t_27)->f0;
#endif
t_23 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_22 *)t_27)->f0;
#else
v8 = ((V_ea9277c9_22 *)t_27)->f0;
#endif
tn_str * t_28 = tn_keep_str(v8, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_29 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_29 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_29->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_29)->f0 = t_28;
#else
((V_ea9277c9_22 *)t_29)->f0 = t_28;
#endif
tn_enum * t_30 = t_29;
tn_side_exit(&sv0);
tn_enum * t_31 = t_30;
tn_del_out(dr_22);
return t_31;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = tn_set_in(v6, own6, t_23, &sv0); own6 = 1;
}
tn_release(m_21); tn_del_round(dr_22);
}
tn_side_exit(&sv0); tn_del_out(dr_22);
own6 = 0;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_32->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_32)->f0 = v6;
#else
((V_ea9277c9_21 *)t_32)->f0 = v6;
#endif
return t_32;
}
static tn_str * f__order_shader_sums(tn_str * v0) {
tn_str * v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 120,121,122,119,0 } };
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 114,103,98,97,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(2, 8, 21508391069);
#else
tn_arr * t_3 = tn_arr_new(2, 4, 21508391069);
#endif
((tn_str * *)t_3->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_3->p)[1] = ((tn_str *)&s_2);
tn_arr * t_4 = t_3;
int32_t t_5 = t_4->len;
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { tn_release(m_6); tn_del_round(dr_7);
v1 = ((tn_str * *)t_4->p)[it_4];
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(0, 8, 21508391070);
#else
tn_arr * t_8 = tn_arr_new(0, 4, 21508391070);
#endif
v2 = t_8;
int32_t t_9 = v0->len;
int32_t t_10 = t_9;
tn_side sv0; tn_side_enter(&sv0);
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v3 = 0; v3 < t_10; v3++) { tn_release(m_11); tn_del_round(dr_12);
tn_side sv1; tn_side_enter(&sv1);
char *m_13 = tn_mark();
int64_t dr_14 = tn_del_in();
{
for (v4 = 0; v4 < 4; v4++) { tn_release(m_13); tn_del_round(dr_14);
tn_str * t_15 = tn_slice(v0, v3, (int64_t)(v3 + 1), 21508391073);
tn_str * t_16 = tn_slice(v1, v4, (int64_t)(v4 + 1), 21508391073);
if (((uint8_t)tn_streq(t_15, t_16))) {
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 120,121,122,119,0 } };
tn_str * t_18 = tn_slice(((tn_str *)&s_17), v4, (int64_t)(v4 + 1), 21508391073);
tn_str * t_19 = tn_keep_str(t_18, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_19;
}
}
tn_release(m_13); tn_del_round(dr_14);
}
tn_side_exit(&sv1); tn_del_out(dr_14);
}
tn_release(m_11); tn_del_round(dr_12);
}
tn_side_exit(&sv0); tn_del_out(dr_12);
int32_t t_20 = v2->len;
int32_t t_21 = v0->len;
if ((t_20 == t_21)) {
static const struct { int32_t len; char d[1]; } s_22 = { 0, { 0 } };
tn_str * t_23 = tn_join(v2, ((tn_str *)&s_22));
tn_str * t_24 = t_23;
tn_del_out(dr_7);
return t_24;
}
}
tn_release(m_6); tn_del_round(dr_7);
 tn_del_out(dr_7);
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
return ((tn_str *)&s_25);
}
static tn_enum * f__parts_shader_sums(S_shader_sums__Sum * v0, int32_t v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int own4 = 0;
tn_str * t_1;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_2 = f__one_shader_sums(v0, v1);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_21 *)t_3)->f0;
#else
v3 = ((V_ea9277c9_21 *)t_3)->f0;
#endif
t_1 = v3;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc_22 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_22));
#else
v2 = ((V_ea9277c9_22 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_4)->f0 = v2;
#else
((V_ea9277c9_22 *)t_4)->f0 = v2;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v4 = t_1;
own4 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (;;) { tn_release(m_5); tn_del_round(dr_6);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 46,0 } };
uint8_t t_8 = f__next_shader_sums(v0, ((tn_str *)&s_7));
if (!t_8) break;
int32_t t_9 = v0->f5;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 21508391084, 0, 0);
v0->f5 = t_10;
int32_t t_11 = v0->f5;
tn_arr * t_12 = v0->f0;
int32_t t_13 = t_12->len;
uint8_t t_14 = (t_11 >= t_13);
if (!t_14) {
tn_arr * t_15 = v0->f0;
int32_t t_16 = v0->f5;
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_15->len, 0)) tn_panic(1, 21508391085, t_17, t_15->len);
S_shader_sums__Word * t_18 = ((S_shader_sums__Word * *)t_15->p)[t_17];
int32_t t_19 = t_18->f0;
t_14 = (t_19 != 1);
}
if (t_14) {
static const struct { int32_t len; char d[25]; } s_20 = { 24, { 115,119,105,122,122,108,101,32,108,101,116,116,101,114,115,32,101,120,112,101,99,116,101,100,0 } };
tn_str * t_21 = tn_keep_str(((tn_str *)&s_20), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_22 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_22 *)t_22)->f0 = t_21;
#endif
tn_enum * t_23 = t_22;
tn_side_exit(&sv0);
tn_enum * t_24 = t_23;
tn_del_out(dr_6);
return t_24;
}
tn_arr * t_25 = v0->f0;
int32_t t_26 = v0->f5;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 21508391086, t_27, t_25->len);
S_shader_sums__Word * t_28 = ((S_shader_sums__Word * *)t_25->p)[t_27];
tn_str * t_29 = t_28->f1;
tn_str * t_30 = f__order_shader_sums(t_29);
v5 = t_30;
int32_t t_31 = v0->f5;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, 1, &t_32), 0)) tn_panic(217, 21508391087, 0, 0);
v0->f5 = t_32;
int32_t t_33 = v5->len;
uint8_t t_34 = (t_33 != 1);
if (t_34) {
int32_t t_35 = v5->len;
t_34 = (t_35 != 4);
}
if (t_34) {
static const struct { int32_t len; char d[38]; } s_36 = { 37, { 115,119,105,122,122,108,101,32,105,115,32,111,110,101,32,111,114,32,102,111,117,114,32,111,102,32,120,121,122,119,32,47,32,114,103,98,97,0 } };
tn_str * t_37 = tn_keep_str(((tn_str *)&s_36), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_38 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_38)->f0 = t_37;
#else
((V_ea9277c9_22 *)t_38)->f0 = t_37;
#endif
tn_enum * t_39 = t_38;
tn_side_exit(&sv0);
tn_enum * t_40 = t_39;
tn_del_out(dr_6);
return t_40;
}
tn_str * t_41;
tn_str * t_42;
int32_t t_43 = v5->len;
uint8_t t_44 = (t_43 == 1);
switch (t_44) {
case INT64_C(1):
{
tn_str * t_45 = f__four_shader_sums(v0);
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_47 = { 1, { 46,0 } };
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 41,0 } };
tn_str * t_49 = tn_concat_n((tn_str *[]){ t_45, ((tn_str *)&s_46), v4, ((tn_str *)&s_47), v5, ((tn_str *)&s_48) }, 6);
t_42 = t_49;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_50 = { 1, { 46,0 } };
tn_str * t_51 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_50), v5 }, 3);
t_42 = t_51;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_52 = f__line_shader_sums(v0, t_42);
tn_enum * t_53 = t_52;
switch (t_53->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_21 *)t_53)->f0;
#else
v7 = ((V_ea9277c9_21 *)t_53)->f0;
#endif
t_41 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_22 *)t_53)->f0;
#else
v6 = ((V_ea9277c9_22 *)t_53)->f0;
#endif
tn_str * t_54 = tn_keep_str(v6, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_55 = tn_alloc_in(&sv0, sizeof(V_93a359bc_22));
#else
tn_enum * t_55 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_22));
#endif
t_55->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_55)->f0 = t_54;
#else
((V_ea9277c9_22 *)t_55)->f0 = t_54;
#endif
tn_enum * t_56 = t_55;
tn_side_exit(&sv0);
tn_enum * t_57 = t_56;
tn_del_out(dr_6);
return t_57;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v4 = tn_set_in(v4, own4, t_41, &sv0); own4 = 1;
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
own4 = 0;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_58 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_58 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_58->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_58)->f0 = v4;
#else
((V_ea9277c9_21 *)t_58)->f0 = v4;
#endif
return t_58;
}
static tn_enum * f__given_shader_sums(S_shader_sums__Sum * v0, int32_t v1) {
tn_str * v2;
tn_arr * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 40,0 } };
tn_enum * t_2 = f__expect_shader_sums(v0, ((tn_str *)&s_1));
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc_13 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_23));
#else
v2 = ((V_ea9277c9_13 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_4)->f0 = v2;
#else
((V_ea9277c9_23 *)t_4)->f0 = v2;
#endif
return t_4;
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 21508391096);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 21508391096);
#endif
v3 = t_5;
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 41,0 } };
uint8_t t_7 = f__next_shader_sums(v0, ((tn_str *)&s_6));
if ((!t_7)) {
tn_str * t_8;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_9), 0)) tn_panic(217, 21508391098, 0, 0);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_10 = f__sum_shader_sums(v0, t_9);
tn_enum * t_11 = t_10;
switch (t_11->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_21 *)t_11)->f0;
#else
v5 = ((V_ea9277c9_21 *)t_11)->f0;
#endif
t_8 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_22 *)t_11)->f0;
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_23));
#else
v4 = ((V_ea9277c9_22 *)t_11)->f0;
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_12->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_12)->f0 = v4;
#else
((V_ea9277c9_23 *)t_12)->f0 = v4;
#endif
return t_12;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_str * *)v3->p)[v3->len++] = t_8;
tn_side sv0; tn_side_enter(&sv0);
char *m_13 = tn_mark();
int64_t dr_14 = tn_del_in();
for (;;) { tn_release(m_13); tn_del_round(dr_14);
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 44,0 } };
uint8_t t_16 = f__next_shader_sums(v0, ((tn_str *)&s_15));
if (!t_16) break;
int32_t t_17 = v0->f5;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 1, &t_18), 0)) tn_panic(217, 21508391100, 0, 0);
v0->f5 = t_18;
tn_str * t_19;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_20), 0)) tn_panic(217, 21508391101, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_21 = f__sum_shader_sums(v0, t_20);
tn_enum * t_22 = t_21;
switch (t_22->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_21 *)t_22)->f0;
#else
v7 = ((V_ea9277c9_21 *)t_22)->f0;
#endif
t_19 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_22 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_93a359bc_23));
#else
v6 = ((V_ea9277c9_22 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_23->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_23)->f0 = v6;
#else
((V_ea9277c9_23 *)t_23)->f0 = v6;
#endif
tn_enum * t_24 = t_23;
tn_side_drop(&sv0);
tn_enum * t_25 = t_24;
tn_del_out(dr_14);
return t_25;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_str * t_26 = tn_keep_str(t_19, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_26;
}
tn_release(m_13); tn_del_round(dr_14);
tn_side_exit(&sv0); tn_del_out(dr_14);
}
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 41,0 } };
tn_enum * t_28 = f__expect_shader_sums(v0, ((tn_str *)&s_27));
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_13 *)t_29)->f0;
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_23));
#else
v8 = ((V_ea9277c9_13 *)t_29)->f0;
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_30)->f0 = v8;
#else
((V_ea9277c9_23 *)t_30)->f0 = v8;
#endif
return t_30;
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_31)->f0 = v3;
#else
((V_9cbc26ad_14 *)t_31)->f0 = v3;
#endif
return t_31;
}
static tn_enum * f__one_shader_sums(S_shader_sums__Sum * v0, int32_t v1) {
S_shader_sums__Word * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_arr * v9;
int32_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f5;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
if ((t_1 >= t_3)) {
static const struct { int32_t len; char d[15]; } s_4 = { 14, { 117,110,101,120,112,101,99,116,101,100,32,101,110,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_5)->f0 = ((tn_str *)&s_4);
#else
((V_ea9277c9_22 *)t_5)->f0 = ((tn_str *)&s_4);
#endif
return t_5;
}
tn_arr * t_6 = v0->f0;
int32_t t_7 = v0->f5;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 21508391110, t_8, t_6->len);
S_shader_sums__Word * t_9 = ((S_shader_sums__Word * *)t_6->p)[t_8];
v2 = t_9;
int32_t t_10 = v0->f5;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 21508391111, 0, 0);
v0->f5 = t_11;
int32_t t_12 = v2->f0;
if ((t_12 == 0)) {
double t_13 = v2->f2;
tn_str * t_14 = f__plain_shader_sums(v0, t_13);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_15 = f__line_shader_sums(v0, t_14);
return t_15;
}
tn_str * t_16 = v2->f1;
v3 = t_16;
int32_t t_17 = v2->f0;
if ((t_17 == 2)) {
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 40,0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_18)))) {
static const struct { int32_t len; char d[13]; } s_19 = { 12, { 117,110,101,120,112,101,99,116,101,100,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v3, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_22 *)t_22)->f0 = t_21;
#endif
return t_22;
}
tn_str * t_23;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_24), 0)) tn_panic(217, 21508391116, 0, 0);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_25 = f__sum_shader_sums(v0, t_24);
tn_enum * t_26 = t_25;
switch (t_26->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_21 *)t_26)->f0;
#else
v5 = ((V_ea9277c9_21 *)t_26)->f0;
#endif
t_23 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_22 *)t_26)->f0;
tn_enum * t_27 = tn_alloc(sizeof(V_93a359bc_22));
#else
v4 = ((V_ea9277c9_22 *)t_26)->f0;
tn_enum * t_27 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_27->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_27)->f0 = v4;
#else
((V_ea9277c9_22 *)t_27)->f0 = v4;
#endif
return t_27;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t_23;
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 41,0 } };
tn_enum * t_29 = f__expect_shader_sums(v0, ((tn_str *)&s_28));
tn_enum * t_30 = t_29;
switch (t_30->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_13 *)t_30)->f0;
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_22));
#else
v7 = ((V_ea9277c9_13 *)t_30)->f0;
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_31)->f0 = v7;
#else
((V_ea9277c9_22 *)t_31)->f0 = v7;
#endif
return t_31;
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_32->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_32)->f0 = v6;
#else
((V_ea9277c9_21 *)t_32)->f0 = v6;
#endif
return t_32;
}
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 40,0 } };
uint8_t t_34 = f__next_shader_sums(v0, ((tn_str *)&s_33));
if (t_34) {
tn_arr * t_35;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_36 = f__given_shader_sums(v0, v1);
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_caa9cd69_14 *)t_37)->f0;
#else
v9 = ((V_9cbc26ad_14 *)t_37)->f0;
#endif
t_35 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_23 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_22));
#else
v8 = ((V_ea9277c9_23 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_38)->f0 = v8;
#else
((V_ea9277c9_22 *)t_38)->f0 = v8;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_ks = ks; tn_ksd = 0;
tn_enum * t_39 = f__call_shader_sums(v0, v3, t_35);
return t_39;
}
int32_t t_40 = v3->len;
uint8_t t_41 = (t_40 == 1);
if (t_41) {
static const struct { int32_t len; char d[5]; } s_42 = { 4, { 97,98,99,100,0 } };
uint8_t t_43 = tn_find(((tn_str *)&s_42), v3) >= 0;
t_41 = t_43;
}
if (t_41) {
int32_t t_44;
static const struct { int32_t len; char d[2]; } s_45 = { 1, { 97,0 } };
uint8_t t_46 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_45)));
switch (t_46) {
case INT64_C(1):
{
t_44 = 0;
break;
}
default: {
int32_t t_47;
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 98,0 } };
uint8_t t_49 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_48)));
switch (t_49) {
case INT64_C(1):
{
t_47 = 1;
break;
}
default: {
int32_t t_50;
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 99,0 } };
uint8_t t_52 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_51)));
switch (t_52) {
case INT64_C(1):
{
t_50 = 2;
break;
}
default: {
t_50 = 3;
break;
}
}
t_47 = t_50;
break;
}
}
t_44 = t_47;
break;
}
}
v10 = t_44;
tn_arr * t_53 = v0->f1;
int32_t t_54 = t_53->len;
if ((v10 >= t_54)) {
static const struct { int32_t len; char d[8]; } s_55 = { 7, { 105,110,112,117,116,32,39,0 } };
static const struct { int32_t len; char d[19]; } s_56 = { 18, { 39,32,105,115,32,110,111,116,32,99,111,110,110,101,99,116,101,100,0 } };
tn_str * t_57 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_55), v3, ((tn_str *)&s_56) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_58 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_58 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_58->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_58)->f0 = t_57;
#else
((V_ea9277c9_22 *)t_58)->f0 = t_57;
#endif
return t_58;
}
tn_arr * t_59 = v0->f1;
int64_t t_60 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 21508391124, t_60, t_59->len);
tn_str * t_61 = ((tn_str * *)t_59->p)[t_60];
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_62->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_62)->f0 = t_61;
#else
((V_ea9277c9_21 *)t_62)->f0 = t_61;
#endif
return t_62;
}
static const struct { int32_t len; char d[3]; } s_63 = { 2, { 112,105,0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s_63)))) {
tn_str * t_64 = f__plain_shader_sums(v0, (3.14159265358979));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_65 = f__line_shader_sums(v0, t_64);
return t_65;
}
static const struct { int32_t len; char d[5]; } s_66 = { 4, { 116,105,109,101,0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s_66)))) {
tn_str * t_67 = f__four_shader_sums(v0);
static const struct { int32_t len; char d[10]; } s_68 = { 9, { 40,115,103,95,116,105,109,101,41,0 } };
tn_str * t_69 = tn_concat(t_67, ((tn_str *)&s_68));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_70 = f__line_shader_sums(v0, t_69);
return t_70;
}
static const struct { int32_t len; char d[15]; } s_71 = { 14, { 117,110,107,110,111,119,110,32,110,97,109,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_72 = { 1, { 39,0 } };
tn_str * t_73 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_71), v3, ((tn_str *)&s_72) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_74 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_74 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_74->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_74)->f0 = t_73;
#else
((V_ea9277c9_22 *)t_74)->f0 = t_73;
#endif
return t_74;
}
static inline int32_t f__takes_shader_sums(tn_str * v0) {
int32_t t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 115,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_4 = { 3, { 99,111,115,0 } };
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 97,98,115,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 115,105,103,110,0 } };
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 102,108,111,111,114,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 99,101,105,108,0 } };
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 102,114,97,99,116,0 } };
static const struct { int32_t len; char d[4]; } s_10 = { 3, { 116,97,110,0 } };
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 115,113,114,116,0 } };
static const struct { int32_t len; char d[4]; } s_12 = { 3, { 101,120,112,0 } };
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 101,120,112,50,0 } };
static const struct { int32_t len; char d[4]; } s_14 = { 3, { 108,111,103,0 } };
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 108,111,103,50,0 } };
static const struct { int32_t len; char d[10]; } s_16 = { 9, { 110,111,114,109,97,108,105,122,101,0 } };
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 115,97,116,117,114,97,116,101,0 } };
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 108,101,110,103,116,104,0 } };
static const struct { int32_t len; char d[4]; } s_19 = { 3, { 100,111,116,0 } };
static const struct { int32_t len; char d[4]; } s_20 = { 3, { 109,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_21 = { 3, { 109,97,120,0 } };
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 115,116,101,112,0 } };
static const struct { int32_t len; char d[4]; } s_23 = { 3, { 112,111,119,0 } };
static const struct { int32_t len; char d[4]; } s_24 = { 3, { 109,111,100,0 } };
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 97,116,97,110,50,0 } };
static const struct { int32_t len; char d[4]; } s_26 = { 3, { 109,105,120,0 } };
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 99,108,97,109,112,0 } };
static const struct { int32_t len; char d[11]; } s_28 = { 10, { 115,109,111,111,116,104,115,116,101,112,0 } };
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 118,101,99,52,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3)) || tn_streq(t_2, ((tn_str *)&s_4)) || tn_streq(t_2, ((tn_str *)&s_5)) || tn_streq(t_2, ((tn_str *)&s_6)) || tn_streq(t_2, ((tn_str *)&s_7)) || tn_streq(t_2, ((tn_str *)&s_8)) || tn_streq(t_2, ((tn_str *)&s_9)) || tn_streq(t_2, ((tn_str *)&s_10)) || tn_streq(t_2, ((tn_str *)&s_11)) || tn_streq(t_2, ((tn_str *)&s_12)) || tn_streq(t_2, ((tn_str *)&s_13)) || tn_streq(t_2, ((tn_str *)&s_14)) || tn_streq(t_2, ((tn_str *)&s_15)) || tn_streq(t_2, ((tn_str *)&s_16)) || tn_streq(t_2, ((tn_str *)&s_17)) || tn_streq(t_2, ((tn_str *)&s_18))) {
t_1 = 1;
} else
if (tn_streq(t_2, ((tn_str *)&s_19)) || tn_streq(t_2, ((tn_str *)&s_20)) || tn_streq(t_2, ((tn_str *)&s_21)) || tn_streq(t_2, ((tn_str *)&s_22)) || tn_streq(t_2, ((tn_str *)&s_23)) || tn_streq(t_2, ((tn_str *)&s_24)) || tn_streq(t_2, ((tn_str *)&s_25))) {
t_1 = 2;
} else
if (tn_streq(t_2, ((tn_str *)&s_26)) || tn_streq(t_2, ((tn_str *)&s_27)) || tn_streq(t_2, ((tn_str *)&s_28))) {
t_1 = 3;
} else
if (tn_streq(t_2, ((tn_str *)&s_29))) {
t_1 = 4;
} else
if (1) {
t_1 = 0;
} else
__builtin_unreachable();
return t_1;
}
static tn_enum * f__call_shader_sums(S_shader_sums__Sum * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
tn_str * v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_str * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f__takes_shader_sums(v1);
v3 = t_1;
if ((v3 == 0)) {
static const struct { int32_t len; char d[19]; } s_2 = { 18, { 117,110,107,110,111,119,110,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_5)->f0 = t_4;
#else
((V_ea9277c9_22 *)t_5)->f0 = t_4;
#endif
return t_5;
}
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 118,101,99,52,0 } };
uint8_t t_7 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_6)));
if (t_7) {
int32_t t_8 = v2->len;
t_7 = (t_8 == 1);
}
if (t_7) {
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391142, t_9, v2->len);
tn_str * t_10 = ((tn_str * *)v2->p)[t_9];
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_11->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_21 *)t_11)->f0 = t_10;
#endif
return t_11;
}
int32_t t_12 = v2->len;
if ((t_12 != v3)) {
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 32,116,97,107,101,115,32,0 } };
_Alignas(8) char b_14[72];
tn_str * t_15 = tn_str_int_at(b_14, v3);
static const struct { int32_t len; char d[13]; } s_16 = { 12, { 32,97,114,103,117,109,101,110,116,40,115,41,0 } };
tn_str * t_17 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_13), t_15, ((tn_str *)&s_16) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_18 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_18 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_18->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_18)->f0 = t_17;
#else
((V_ea9277c9_22 *)t_18)->f0 = t_17;
#endif
return t_18;
}
tn_str * t_19 = f__four_shader_sums(v0);
v4 = t_19;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391145, t_20, v2->len);
tn_str * t_21 = ((tn_str * *)v2->p)[t_20];
v5 = t_21;
static const struct { int32_t len; char d[4]; } s_22 = { 3, { 116,97,110,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_22)))) {
tn_str * t_23;
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 99,111,115,40,0 } };
static const struct { int32_t len; char d[2]; } s_25 = { 1, { 41,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_24), v5, ((tn_str *)&s_25) }, 3);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_27 = f__away_shader_sums(v0, t_26);
tn_enum * t_28 = t_27;
switch (t_28->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_21 *)t_28)->f0;
#else
v7 = ((V_ea9277c9_21 *)t_28)->f0;
#endif
t_23 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_22 *)t_28)->f0;
tn_enum * t_29 = tn_alloc(sizeof(V_93a359bc_22));
#else
v6 = ((V_ea9277c9_22 *)t_28)->f0;
tn_enum * t_29 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_29->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_29)->f0 = v6;
#else
((V_ea9277c9_22 *)t_29)->f0 = v6;
#endif
return t_29;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_23;
static const struct { int32_t len; char d[5]; } s_30 = { 4, { 115,105,110,40,0 } };
static const struct { int32_t len; char d[3]; } s_31 = { 2, { 41,47,0 } };
tn_str * t_32 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_30), v5, ((tn_str *)&s_31), v8 }, 4);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_33 = f__line_shader_sums(v0, t_32);
return t_33;
}
static const struct { int32_t len; char d[4]; } s_34 = { 3, { 109,111,100,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_34)))) {
tn_str * t_35;
int64_t t_36 = (int64_t)1;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391151, t_36, v2->len);
tn_str * t_37 = ((tn_str * *)v2->p)[t_36];
tn_ks = ks; tn_ksd = 0;
tn_enum * t_38 = f__away_shader_sums(v0, t_37);
tn_enum * t_39 = t_38;
switch (t_39->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_21 *)t_39)->f0;
#else
v10 = ((V_ea9277c9_21 *)t_39)->f0;
#endif
t_35 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_22 *)t_39)->f0;
tn_enum * t_40 = tn_alloc(sizeof(V_93a359bc_22));
#else
v9 = ((V_ea9277c9_22 *)t_39)->f0;
tn_enum * t_40 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_40->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_40)->f0 = v9;
#else
((V_ea9277c9_22 *)t_40)->f0 = v9;
#endif
return t_40;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v11 = t_35;
static const struct { int32_t len; char d[2]; } s_41 = { 1, { 45,0 } };
static const struct { int32_t len; char d[8]; } s_42 = { 7, { 42,102,108,111,111,114,40,0 } };
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 47,0 } };
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 41,0 } };
tn_str * t_45 = tn_concat_n((tn_str *[]){ v5, ((tn_str *)&s_41), v11, ((tn_str *)&s_42), v5, ((tn_str *)&s_43), v11, ((tn_str *)&s_44) }, 8);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_46 = f__line_shader_sums(v0, t_45);
return t_46;
}
static const struct { int32_t len; char d[6]; } s_47 = { 5, { 97,116,97,110,50,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_47)))) {
tn_str * t_48;
int64_t t_49 = (int64_t)1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391155, t_49, v2->len);
tn_str * t_50 = ((tn_str * *)v2->p)[t_49];
tn_ks = ks; tn_ksd = 0;
tn_enum * t_51 = f__away_shader_sums(v0, t_50);
tn_enum * t_52 = t_51;
switch (t_52->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_93a359bc_21 *)t_52)->f0;
#else
v13 = ((V_ea9277c9_21 *)t_52)->f0;
#endif
t_48 = v13;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_22 *)t_52)->f0;
tn_enum * t_53 = tn_alloc(sizeof(V_93a359bc_22));
#else
v12 = ((V_ea9277c9_22 *)t_52)->f0;
tn_enum * t_53 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_53->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_53)->f0 = v12;
#else
((V_ea9277c9_22 *)t_53)->f0 = v12;
#endif
return t_53;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v14 = t_48;
tn_str * t_54;
uint8_t t_55 = v0->f2;
uint8_t t_56 = t_55;
switch (t_56) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 97,116,97,110,50,0 } };
t_54 = ((tn_str *)&s_57);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_58 = { 4, { 97,116,97,110,0 } };
t_54 = ((tn_str *)&s_58);
break;
}
}
static const struct { int32_t len; char d[2]; } s_59 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 44,0 } };
static const struct { int32_t len; char d[2]; } s_61 = { 1, { 41,0 } };
tn_str * t_62 = tn_concat_n((tn_str *[]){ t_54, ((tn_str *)&s_59), v5, ((tn_str *)&s_60), v14, ((tn_str *)&s_61) }, 6);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_63 = f__line_shader_sums(v0, t_62);
return t_63;
}
tn_str * t_64;
tn_str * t_65 = v1;
static const struct { int32_t len; char d[5]; } s_66 = { 4, { 115,113,114,116,0 } };
static const struct { int32_t len; char d[4]; } s_67 = { 3, { 101,120,112,0 } };
static const struct { int32_t len; char d[5]; } s_68 = { 4, { 101,120,112,50,0 } };
static const struct { int32_t len; char d[4]; } s_69 = { 3, { 108,111,103,0 } };
static const struct { int32_t len; char d[5]; } s_70 = { 4, { 108,111,103,50,0 } };
static const struct { int32_t len; char d[10]; } s_71 = { 9, { 110,111,114,109,97,108,105,122,101,0 } };
static const struct { int32_t len; char d[9]; } s_72 = { 8, { 115,97,116,117,114,97,116,101,0 } };
static const struct { int32_t len; char d[7]; } s_73 = { 6, { 108,101,110,103,116,104,0 } };
static const struct { int32_t len; char d[4]; } s_74 = { 3, { 100,111,116,0 } };
static const struct { int32_t len; char d[4]; } s_75 = { 3, { 112,111,119,0 } };
static const struct { int32_t len; char d[5]; } s_76 = { 4, { 118,101,99,52,0 } };
if (tn_streq(t_65, ((tn_str *)&s_66))) {
static const struct { int32_t len; char d[10]; } s_77 = { 9, { 115,113,114,116,40,109,97,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_78 = { 1, { 44,0 } };
static const struct { int32_t len; char d[8]; } s_79 = { 7, { 40,48,46,48,41,41,41,0 } };
tn_str * t_80 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_77), v5, ((tn_str *)&s_78), v4, ((tn_str *)&s_79) }, 5);
t_64 = t_80;
} else
if (tn_streq(t_65, ((tn_str *)&s_67)) || tn_streq(t_65, ((tn_str *)&s_68))) {
static const struct { int32_t len; char d[8]; } s_81 = { 7, { 40,99,108,97,109,112,40,0 } };
static const struct { int32_t len; char d[2]; } s_82 = { 1, { 44,0 } };
static const struct { int32_t len; char d[9]; } s_83 = { 8, { 40,45,56,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[9]; } s_84 = { 8, { 40,56,48,46,48,41,41,41,0 } };
tn_str * t_85 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_81), v5, ((tn_str *)&s_82), v4, ((tn_str *)&s_83), v4, ((tn_str *)&s_84) }, 8);
t_64 = t_85;
} else
if (tn_streq(t_65, ((tn_str *)&s_69)) || tn_streq(t_65, ((tn_str *)&s_70))) {
static const struct { int32_t len; char d[6]; } s_86 = { 5, { 40,109,97,120,40,0 } };
static const struct { int32_t len; char d[2]; } s_87 = { 1, { 44,0 } };
static const struct { int32_t len; char d[12]; } s_88 = { 11, { 40,48,46,48,48,48,48,49,41,41,41,0 } };
tn_str * t_89 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_86), v5, ((tn_str *)&s_87), v4, ((tn_str *)&s_88) }, 6);
t_64 = t_89;
} else
if (tn_streq(t_65, ((tn_str *)&s_71))) {
static const struct { int32_t len; char d[2]; } s_90 = { 1, { 40,0 } };
static const struct { int32_t len; char d[13]; } s_91 = { 12, { 47,109,97,120,40,108,101,110,103,116,104,40,0 } };
static const struct { int32_t len; char d[12]; } s_92 = { 11, { 41,44,48,46,48,48,48,48,49,41,41,0 } };
tn_str * t_93 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_90), v5, ((tn_str *)&s_91), v5, ((tn_str *)&s_92) }, 5);
t_64 = t_93;
} else
if (tn_streq(t_65, ((tn_str *)&s_72))) {
static const struct { int32_t len; char d[7]; } s_94 = { 6, { 99,108,97,109,112,40,0 } };
static const struct { int32_t len; char d[2]; } s_95 = { 1, { 44,0 } };
static const struct { int32_t len; char d[7]; } s_96 = { 6, { 40,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[7]; } s_97 = { 6, { 40,49,46,48,41,41,0 } };
tn_str * t_98 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_94), v5, ((tn_str *)&s_95), v4, ((tn_str *)&s_96), v4, ((tn_str *)&s_97) }, 7);
t_64 = t_98;
} else
if (tn_streq(t_65, ((tn_str *)&s_73))) {
static const struct { int32_t len; char d[9]; } s_99 = { 8, { 40,108,101,110,103,116,104,40,0 } };
static const struct { int32_t len; char d[3]; } s_100 = { 2, { 41,41,0 } };
tn_str * t_101 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_99), v5, ((tn_str *)&s_100) }, 4);
t_64 = t_101;
} else
if (tn_streq(t_65, ((tn_str *)&s_74))) {
static const struct { int32_t len; char d[6]; } s_102 = { 5, { 40,100,111,116,40,0 } };
static const struct { int32_t len; char d[2]; } s_103 = { 1, { 44,0 } };
int64_t t_104 = (int64_t)1;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391165, t_104, v2->len);
tn_str * t_105 = ((tn_str * *)v2->p)[t_104];
static const struct { int32_t len; char d[3]; } s_106 = { 2, { 41,41,0 } };
tn_str * t_107 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_102), v5, ((tn_str *)&s_103), t_105, ((tn_str *)&s_106) }, 6);
t_64 = t_107;
} else
if (tn_streq(t_65, ((tn_str *)&s_75))) {
static const struct { int32_t len; char d[23]; } s_108 = { 22, { 101,120,112,40,99,108,97,109,112,40,108,111,103,40,109,97,120,40,97,98,115,40,0 } };
static const struct { int32_t len; char d[3]; } s_109 = { 2, { 41,44,0 } };
static const struct { int32_t len; char d[13]; } s_110 = { 12, { 40,48,46,48,48,48,48,49,41,41,41,42,0 } };
int64_t t_111 = (int64_t)1;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391166, t_111, v2->len);
tn_str * t_112 = ((tn_str * *)v2->p)[t_111];
static const struct { int32_t len; char d[2]; } s_113 = { 1, { 44,0 } };
static const struct { int32_t len; char d[9]; } s_114 = { 8, { 40,45,56,48,46,48,41,44,0 } };
static const struct { int32_t len; char d[9]; } s_115 = { 8, { 40,56,48,46,48,41,41,41,0 } };
tn_str * t_116 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_108), v5, ((tn_str *)&s_109), v4, ((tn_str *)&s_110), t_112, ((tn_str *)&s_113), v4, ((tn_str *)&s_114), v4, ((tn_str *)&s_115) }, 11);
t_64 = t_116;
} else
if (tn_streq(t_65, ((tn_str *)&s_76))) {
static const struct { int32_t len; char d[2]; } s_117 = { 1, { 40,0 } };
static const struct { int32_t len; char d[4]; } s_118 = { 3, { 46,120,44,0 } };
int64_t t_119 = (int64_t)1;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391167, t_119, v2->len);
tn_str * t_120 = ((tn_str * *)v2->p)[t_119];
static const struct { int32_t len; char d[4]; } s_121 = { 3, { 46,120,44,0 } };
int64_t t_122 = (int64_t)2;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391167, t_122, v2->len);
tn_str * t_123 = ((tn_str * *)v2->p)[t_122];
static const struct { int32_t len; char d[4]; } s_124 = { 3, { 46,120,44,0 } };
int64_t t_125 = (int64_t)3;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v2->len, 0)) tn_panic(1, 21508391167, t_125, v2->len);
tn_str * t_126 = ((tn_str * *)v2->p)[t_125];
static const struct { int32_t len; char d[4]; } s_127 = { 3, { 46,120,41,0 } };
tn_str * t_128 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_117), v5, ((tn_str *)&s_118), t_120, ((tn_str *)&s_121), t_123, ((tn_str *)&s_124), t_126, ((tn_str *)&s_127) }, 10);
t_64 = t_128;
} else
if (1) {
static const struct { int32_t len; char d[2]; } s_129 = { 1, { 40,0 } };
static const struct { int32_t len; char d[2]; } s_130 = { 1, { 44,0 } };
tn_str * t_131 = tn_join(v2, ((tn_str *)&s_130));
static const struct { int32_t len; char d[2]; } s_132 = { 1, { 41,0 } };
tn_str * t_133 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_129), t_131, ((tn_str *)&s_132) }, 4);
t_64 = t_133;
} else
__builtin_unreachable();
v15 = t_64;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_134 = f__line_shader_sums(v0, v15);
return t_134;
}
static tn_enum * f_compile_shader_sums(tn_str * v0, tn_arr * v1, uint8_t v2, tn_str * v3, tn_arr * v4) {
tn_str * v5;
tn_arr * v6;
S_shader_sums__Sum * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1;
tn_enum * t_2 = f__words_shader_sums(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_caa9cd69_92 *)t_3)->f0;
#else
v6 = ((V_9cbc26ad_92 *)t_3)->f0;
#endif
t_1 = v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_331 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_22));
#else
v5 = ((V_ea9277c9_331 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_4)->f0 = v5;
#else
((V_ea9277c9_22 *)t_4)->f0 = v5;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
S_shader_sums__Sum * t_5 = tn_alloc(sizeof(S_shader_sums__Sum));
t_5->f0 = t_1;
t_5->f1 = v1;
t_5->f2 = v2;
t_5->f3 = v3;
t_5->f4 = v4;
t_5->f5 = 0;
t_5->f6 = 0;
v7 = t_5;
tn_str * t_6;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_7 = f__sum_shader_sums(v7, 0);
tn_enum * t_8 = t_7;
switch (t_8->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_21 *)t_8)->f0;
#else
v9 = ((V_ea9277c9_21 *)t_8)->f0;
#endif
t_6 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_22 *)t_8)->f0;
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_22));
#else
v8 = ((V_ea9277c9_22 *)t_8)->f0;
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_9)->f0 = v8;
#else
((V_ea9277c9_22 *)t_9)->f0 = v8;
#endif
return t_9;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t_6;
int32_t t_10 = v7->f5;
tn_arr * t_11 = v7->f0;
int32_t t_12 = t_11->len;
if ((t_10 < t_12)) {
static const struct { int32_t len; char d[13]; } s_13 = { 12, { 117,110,101,120,112,101,99,116,101,100,32,39,0 } };
tn_arr * t_14 = v7->f0;
int32_t t_15 = v7->f5;
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 21508391177, t_16, t_14->len);
S_shader_sums__Word * t_17 = ((S_shader_sums__Word * *)t_14->p)[t_16];
tn_str * t_18 = t_17->f1;
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 39,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_13), t_18, ((tn_str *)&s_19) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_21 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_21 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_21)->f0 = t_20;
#else
((V_ea9277c9_22 *)t_21)->f0 = t_20;
#endif
return t_21;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_22->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_22)->f0 = v10;
#else
((V_ea9277c9_21 *)t_22)->f0 = v10;
#endif
return t_22;
}
static tn_arr * f_bd_Af32(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5184, 22733128504);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
float t_6 = f_get_f32(v0);
tn_del_alive(v1, 0, 22733128506);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
((float *)v1->p)[v1->len++] = t_6;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static inline S_fx_effect_Key f_bd_s_n_28(S_reflect_Reader * v0) {
float v1;
float v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
return ((S_fx_effect_Key){ .f0 = v1, .f1 = v2 });
}
static tn_arr * f_bd_As_n_19(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Key), 22733129544);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_Key t_6 = f_bd_s_n_28(v0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_fx_effect_Key), &sv0);
((S_fx_effect_Key *)v1->p)[v1->len++] = t_6;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Range * f_bd_s_n_29(S_reflect_Reader * v0) {
float v1;
float v2;
tn_arr * v3;
tn_arr * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_3 = f_bd_As_n_19(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_4 = f_bd_As_n_19(v0);
v4 = t_4;
S_fx_effect_Range * t_5 = tn_alloc(sizeof(S_fx_effect_Range));
t_5->f0 = v1;
t_5->f1 = v2;
t_5->f2 = v3;
t_5->f3 = v4;
return t_5;
}
static inline S_fx_effect_Triple f_bd_s_n_30(S_reflect_Reader * v0) {
float v1;
float v2;
float v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
return ((S_fx_effect_Triple){ .f0 = v1, .f1 = v2, .f2 = v3 });
}
static inline S_fx_effect_Paint f_bd_s_n_31(S_reflect_Reader * v0) {
float v1;
float v2;
float v3;
float v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
return ((S_fx_effect_Paint){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4 });
}
static inline S_fx_effect_ColourKey f_bd_s_n_32(S_reflect_Reader * v0) {
float v1;
S_fx_effect_Paint v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Paint t_2 = f_bd_s_n_31(v0);
v2 = t_2;
return ((S_fx_effect_ColourKey){ .f0 = v1, .f1 = v2 });
}
static tn_arr * f_bd_As_n_20(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_ColourKey), 22733129581);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_ColourKey t_6 = f_bd_s_n_32(v0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_fx_effect_ColourKey), &sv0);
((S_fx_effect_ColourKey *)v1->p)[v1->len++] = t_6;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Burst * f_bd_s_n_33(S_reflect_Reader * v0) {
float v1;
S_fx_effect_Range * v2;
int32_t v3;
float v4;
float v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
float t_1 = f_get_f32(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
int32_t t_3 = f_get_int_reflect(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
S_fx_effect_Burst * t_6 = tn_alloc(sizeof(S_fx_effect_Burst));
t_6->f0 = v1;
t_6->f1 = v2;
t_6->f2 = v3;
t_6->f3 = v4;
t_6->f4 = v5;
return t_6;
}
static tn_arr * f_bd_As_n_21(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22733129598);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22733129598);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_Burst * t_6 = f_bd_s_n_33(v0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_7[] = { 0, 3, 24, 1, 0, 7, -1, 3, 24, 2, 0, 15, 8, 15, -1, 2, 8, 0, -1 };
#else
static const int32_t D_7[] = { 0, 3, 20, 1, 4, 7, -1, 3, 16, 2, 8, 15, 12, 15, -1, 2, 8, 0, -1 };
#endif
S_fx_effect_Burst * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_Burst * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Noise * f_bd_s_n_34(S_reflect_Reader * v0) {
S_fx_effect_Range * v1;
S_fx_effect_Triple v2;
float v3;
float v4;
int32_t v5;
float v6;
float v7;
uint8_t v8;
float v9;
float v10;
float v11;
tn_arr * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_1 = f_bd_s_n_29(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_2 = f_bd_s_n_30(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
int32_t t_5 = f_get_int_reflect(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
float t_6 = f_get_f32(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool_reflect(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
float t_9 = f_get_f32(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
float t_10 = f_get_f32(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
float t_11 = f_get_f32(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_12 = f_bd_As_n_19(v0);
v12 = t_12;
S_fx_effect_Noise * t_13 = tn_alloc(sizeof(S_fx_effect_Noise));
t_13->f0 = v1;
t_13->f1 = v2;
t_13->f2 = v3;
t_13->f3 = v4;
t_13->f4 = v5;
t_13->f5 = v6;
t_13->f6 = v7;
t_13->f7 = v8;
t_13->f8 = v9;
t_13->f9 = v10;
t_13->f10 = v11;
t_13->f11 = v12;
return t_13;
}
static inline S_fx_effect_Plane f_bd_s_n_35(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
S_fx_effect_Triple v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_2 = f_bd_s_n_30(v0);
v2 = t_2;
return ((S_fx_effect_Plane){ .f0 = v1, .f1 = v2 });
}
static tn_arr * f_bd_As_n_22(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_fx_effect_Plane), 22733129628);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_Plane t_6 = f_bd_s_n_35(v0);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_fx_effect_Plane), &sv0);
((S_fx_effect_Plane *)v1->p)[v1->len++] = t_6;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Distances * f_bd_s_n_36(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
float v2;
int32_t v3;
tn_arr * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
int32_t t_3 = f_get_int_reflect(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_4 = f_bd_Af32(v0);
v4 = t_4;
S_fx_effect_Distances * t_5 = tn_alloc(sizeof(S_fx_effect_Distances));
t_5->f0 = v1;
t_5->f1 = v2;
t_5->f2 = v3;
t_5->f3 = v4;
return t_5;
}
static S_fx_effect_Collision * f_bd_s_n_37(S_reflect_Reader * v0) {
uint8_t v1;
float v2;
float v3;
float v4;
float v5;
float v6;
float v7;
uint8_t v8;
tn_arr * v9;
float v10;
uint8_t v11;
float v12;
S_fx_effect_Triple v13;
S_fx_effect_Distances * v14;
tn_str * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
float t_6 = f_get_f32(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool_reflect(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_9 = f_bd_As_n_22(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
float t_10 = f_get_f32(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_11 = f_get_bool_reflect(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
float t_12 = f_get_f32(v0);
v12 = t_12;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_13 = f_bd_s_n_30(v0);
v13 = t_13;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Distances * t_14 = f_bd_s_n_36(v0);
v14 = t_14;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_15 = f_get_str_reflect(v0);
v15 = t_15;
S_fx_effect_Collision * t_16 = tn_alloc(sizeof(S_fx_effect_Collision));
t_16->f0 = v1;
t_16->f1 = v2;
t_16->f2 = v3;
t_16->f3 = v4;
t_16->f4 = v5;
t_16->f5 = v6;
t_16->f6 = v7;
t_16->f7 = v8;
t_16->f8 = v9;
t_16->f9 = v10;
t_16->f10 = v11;
t_16->f11 = v12;
t_16->f12 = v13;
t_16->f13 = v14;
t_16->f14 = v15;
return t_16;
}
static S_fx_effect_SubEmitter * f_bd_s_n_38(S_reflect_Reader * v0) {
int32_t v1;
tn_str * v2;
float v3;
uint8_t v4;
uint8_t v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
int32_t t_1 = f_get_int_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_2 = f_get_str_reflect(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_4 = f_get_bool_reflect(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool_reflect(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_6 = f_get_bool_reflect(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_7 = f_get_bool_reflect(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool_reflect(v0);
v8 = t_8;
S_fx_effect_SubEmitter * t_9 = tn_alloc(sizeof(S_fx_effect_SubEmitter));
t_9->f0 = v1;
t_9->f1 = v2;
t_9->f2 = v3;
t_9->f3 = v4;
t_9->f4 = v5;
t_9->f5 = v6;
t_9->f6 = v7;
t_9->f7 = v8;
return t_9;
}
static tn_arr * f_bd_As_n_23(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22733129675);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22733129675);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_SubEmitter * t_6 = f_bd_s_n_38(v0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_7[] = { 0, 3, 21, 1, 0, 7, -1, 1 };
#else
static const int32_t D_7[] = { 0, 3, 17, 1, 4, 7, -1, 1 };
#endif
S_fx_effect_SubEmitter * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_SubEmitter * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Trail * f_bd_s_n_39(S_reflect_Reader * v0) {
uint8_t v1;
float v2;
float v3;
tn_arr * v4;
tn_arr * v5;
tn_arr * v6;
tn_str * v7;
int32_t v8;
int32_t v9;
uint8_t v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
int32_t v14;
float v15;
float v16;
int32_t v17;
uint8_t v18;
int32_t v19;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_4 = f_bd_As_n_19(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_5 = f_bd_As_n_20(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_6 = f_bd_As_n_20(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_7 = f_get_str_reflect(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
int32_t t_8 = f_get_int_reflect(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
int32_t t_9 = f_get_int_reflect(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_10 = f_get_bool_reflect(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_11 = f_get_bool_reflect(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_12 = f_get_bool_reflect(v0);
v12 = t_12;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_13 = f_get_bool_reflect(v0);
v13 = t_13;
tn_ks = ks; tn_ksd = ksd;
int32_t t_14 = f_get_int_reflect(v0);
v14 = t_14;
tn_ks = ks; tn_ksd = ksd;
float t_15 = f_get_f32(v0);
v15 = t_15;
tn_ks = ks; tn_ksd = ksd;
float t_16 = f_get_f32(v0);
v16 = t_16;
tn_ks = ks; tn_ksd = ksd;
int32_t t_17 = f_get_int_reflect(v0);
v17 = t_17;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_18 = f_get_bool_reflect(v0);
v18 = t_18;
tn_ks = ks; tn_ksd = ksd;
int32_t t_19 = f_get_int_reflect(v0);
v19 = t_19;
S_fx_effect_Trail * t_20 = tn_alloc(sizeof(S_fx_effect_Trail));
t_20->f0 = v1;
t_20->f1 = v2;
t_20->f2 = v3;
t_20->f3 = v4;
t_20->f4 = v5;
t_20->f5 = v6;
t_20->f6 = v7;
t_20->f7 = v8;
t_20->f8 = v9;
t_20->f9 = v10;
t_20->f10 = v11;
t_20->f11 = v12;
t_20->f12 = v13;
t_20->f13 = v14;
t_20->f14 = v15;
t_20->f15 = v16;
t_20->f16 = v17;
t_20->f17 = v18;
t_20->f18 = v19;
return t_20;
}
static S_fx_effect_Light * f_bd_s_n_40(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Paint v2;
float v3;
float v4;
float v5;
int32_t v6;
uint8_t v7;
uint8_t v8;
uint8_t v9;
tn_arr * v10;
tn_arr * v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Paint t_2 = f_bd_s_n_31(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
int32_t t_6 = f_get_int_reflect(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_7 = f_get_bool_reflect(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_8 = f_get_bool_reflect(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_9 = f_get_bool_reflect(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_10 = f_bd_As_n_19(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_11 = f_bd_As_n_19(v0);
v11 = t_11;
S_fx_effect_Light * t_12 = tn_alloc(sizeof(S_fx_effect_Light));
t_12->f0 = v1;
t_12->f1 = v2;
t_12->f2 = v3;
t_12->f3 = v4;
t_12->f4 = v5;
t_12->f5 = v6;
t_12->f6 = v7;
t_12->f7 = v8;
t_12->f8 = v9;
t_12->f9 = v10;
t_12->f10 = v11;
return t_12;
}
static S_fx_effect_BySpeed * f_bd_s_n_41(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
tn_arr * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_3 = f_bd_As_n_19(v0);
v3 = t_3;
S_fx_effect_BySpeed * t_4 = tn_alloc(sizeof(S_fx_effect_BySpeed));
t_4->f0 = v1;
t_4->f1 = v2;
t_4->f2 = v3;
return t_4;
}
static S_fx_effect_VelocityOverLife * f_bd_s_n_42(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
S_fx_effect_Range * v3;
S_fx_effect_Range * v4;
uint8_t v5;
S_fx_effect_Range * v6;
S_fx_effect_Range * v7;
S_fx_effect_Range * v8;
S_fx_effect_Triple v9;
S_fx_effect_Range * v10;
S_fx_effect_Range * v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_4 = f_bd_s_n_29(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool_reflect(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_6 = f_bd_s_n_29(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_7 = f_bd_s_n_29(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_8 = f_bd_s_n_29(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_9 = f_bd_s_n_30(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_10 = f_bd_s_n_29(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_11 = f_bd_s_n_29(v0);
v11 = t_11;
S_fx_effect_VelocityOverLife * t_12 = tn_alloc(sizeof(S_fx_effect_VelocityOverLife));
t_12->f0 = v1;
t_12->f1 = v2;
t_12->f2 = v3;
t_12->f3 = v4;
t_12->f4 = v5;
t_12->f5 = v6;
t_12->f6 = v7;
t_12->f7 = v8;
t_12->f8 = v9;
t_12->f9 = v10;
t_12->f10 = v11;
return t_12;
}
static S_fx_effect_Force * f_bd_s_n_43(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
S_fx_effect_Range * v3;
S_fx_effect_Range * v4;
uint8_t v5;
uint8_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_4 = f_bd_s_n_29(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool_reflect(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_6 = f_get_bool_reflect(v0);
v6 = t_6;
S_fx_effect_Force * t_7 = tn_alloc(sizeof(S_fx_effect_Force));
t_7->f0 = v1;
t_7->f1 = v2;
t_7->f2 = v3;
t_7->f3 = v4;
t_7->f4 = v5;
t_7->f5 = v6;
return t_7;
}
static S_fx_effect_Limits * f_bd_s_n_44(S_reflect_Reader * v0) {
uint8_t v1;
S_fx_effect_Range * v2;
S_fx_effect_Range * v3;
S_fx_effect_Range * v4;
uint8_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_2 = f_bd_s_n_29(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_4 = f_bd_s_n_29(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool_reflect(v0);
v5 = t_5;
S_fx_effect_Limits * t_6 = tn_alloc(sizeof(S_fx_effect_Limits));
t_6->f0 = v1;
t_6->f1 = v2;
t_6->f2 = v3;
t_6->f3 = v4;
t_6->f4 = v5;
return t_6;
}
static S_fx_effect_Inherit * f_bd_s_n_45(S_reflect_Reader * v0) {
uint8_t v1;
uint8_t v2;
S_fx_effect_Range * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_get_bool_reflect(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_3 = f_bd_s_n_29(v0);
v3 = t_3;
S_fx_effect_Inherit * t_4 = tn_alloc(sizeof(S_fx_effect_Inherit));
t_4->f0 = v1;
t_4->f1 = v2;
t_4->f2 = v3;
return t_4;
}
static tn_arr * f_bd_Astr(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22733129769);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22733129769);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
tn_str * t_6 = f_get_str_reflect(v0);
tn_str * t_7 = tn_keep_new(t_6, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((tn_str * *)v1->p)[v1->len++] = t_7;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Sphere * f_bd_s_n_46(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
float v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
float t_2 = f_get_f32(v0);
v2 = t_2;
S_fx_effect_Sphere * t_3 = tn_alloc(sizeof(S_fx_effect_Sphere));
t_3->f0 = v1;
t_3->f1 = v2;
return t_3;
}
static tn_arr * f_bd_As_n_24(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22733129783);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22733129783);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_Sphere * t_6 = f_bd_s_n_46(v0);
static const int32_t D_7[] = { 0, 3, 16, 0, -1 };
S_fx_effect_Sphere * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_Sphere * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Trigger * f_bd_s_n_47(S_reflect_Reader * v0) {
uint8_t v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_get_bool_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_2 = f_bd_As_n_24(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
int32_t t_3 = f_get_int_reflect(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
int32_t t_4 = f_get_int_reflect(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
int32_t t_5 = f_get_int_reflect(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
int32_t t_6 = f_get_int_reflect(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
S_fx_effect_Trigger * t_8 = tn_alloc(sizeof(S_fx_effect_Trigger));
t_8->f0 = v1;
t_8->f1 = v2;
t_8->f2 = v3;
t_8->f3 = v4;
t_8->f4 = v5;
t_8->f5 = v6;
t_8->f6 = v7;
return t_8;
}
static S_fx_effect_Emitter * f_bd_s_n_48(S_reflect_Reader * v0) {
int32_t v1;
uint8_t v2;
uint8_t v3;
tn_str * v4;
int32_t v5;
int32_t v6;
float v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
S_fx_effect_Range * v12;
S_fx_effect_Range * v13;
S_fx_effect_Range * v14;
float v15;
uint8_t v16;
S_fx_effect_Range * v17;
S_fx_effect_Range * v18;
S_fx_effect_Range * v19;
S_fx_effect_Range * v20;
S_fx_effect_Range * v21;
S_fx_effect_Triple v22;
float v23;
int32_t v24;
float v25;
S_fx_effect_Triple v26;
S_fx_effect_Range * v27;
float v28;
tn_arr * v29;
tn_arr * v30;
int32_t v31;
S_fx_effect_Range * v32;
S_fx_effect_Triple v33;
tn_arr * v34;
tn_arr * v35;
uint8_t v36;
tn_arr * v37;
uint8_t v38;
uint8_t v39;
int32_t v40;
S_fx_effect_Triple v41;
S_fx_effect_Range * v42;
S_fx_effect_Range * v43;
S_fx_effect_Range * v44;
tn_arr * v45;
tn_arr * v46;
S_fx_effect_Noise * v47;
float v48;
S_fx_effect_Range * v49;
float v50;
float v51;
float v52;
uint8_t v53;
S_fx_effect_Triple v54;
S_fx_effect_Collision * v55;
tn_arr * v56;
S_fx_effect_Trail * v57;
S_fx_effect_Light * v58;
uint8_t v59;
float v60;
float v61;
int32_t v62;
tn_str * v63;
S_fx_effect_Triple v64;
float v65;
float v66;
float v67;
uint8_t v68;
float v69;
int32_t v70;
float v71;
float v72;
uint8_t v73;
S_fx_effect_Range * v74;
S_fx_effect_Range * v75;
uint8_t v76;
S_fx_effect_Range * v77;
S_fx_effect_Range * v78;
S_fx_effect_Range * v79;
tn_arr * v80;
tn_arr * v81;
tn_arr * v82;
tn_arr * v83;
uint8_t v84;
S_fx_effect_Range * v85;
S_fx_effect_Range * v86;
S_fx_effect_BySpeed * v87;
S_fx_effect_VelocityOverLife * v88;
S_fx_effect_Force * v89;
S_fx_effect_Limits * v90;
float v91;
uint8_t v92;
uint8_t v93;
S_fx_effect_Inherit * v94;
S_fx_effect_BySpeed * v95;
float v96;
int32_t v97;
S_fx_effect_Range * v98;
S_fx_effect_Range * v99;
float v100;
float v101;
tn_arr * v102;
S_fx_effect_Triple v103;
float v104;
int32_t v105;
int32_t v106;
float v107;
float v108;
tn_arr * v109;
uint8_t v110;
S_fx_effect_Trigger * v111;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
int32_t t_1 = f_get_int_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_get_bool_reflect(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_3 = f_get_bool_reflect(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_4 = f_get_str_reflect(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
int32_t t_5 = f_get_int_reflect(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
int32_t t_6 = f_get_int_reflect(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
int32_t t_8 = f_get_int_reflect(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
int32_t t_9 = f_get_int_reflect(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
int32_t t_10 = f_get_int_reflect(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
int32_t t_11 = f_get_int_reflect(v0);
v11 = t_11;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_12 = f_bd_s_n_29(v0);
v12 = t_12;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_13 = f_bd_s_n_29(v0);
v13 = t_13;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_14 = f_bd_s_n_29(v0);
v14 = t_14;
tn_ks = ks; tn_ksd = ksd;
float t_15 = f_get_f32(v0);
v15 = t_15;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_16 = f_get_bool_reflect(v0);
v16 = t_16;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_17 = f_bd_s_n_29(v0);
v17 = t_17;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_18 = f_bd_s_n_29(v0);
v18 = t_18;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_19 = f_bd_s_n_29(v0);
v19 = t_19;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_20 = f_bd_s_n_29(v0);
v20 = t_20;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_21 = f_bd_s_n_29(v0);
v21 = t_21;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_22 = f_bd_s_n_30(v0);
v22 = t_22;
tn_ks = ks; tn_ksd = ksd;
float t_23 = f_get_f32(v0);
v23 = t_23;
tn_ks = ks; tn_ksd = ksd;
int32_t t_24 = f_get_int_reflect(v0);
v24 = t_24;
tn_ks = ks; tn_ksd = ksd;
float t_25 = f_get_f32(v0);
v25 = t_25;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_26 = f_bd_s_n_30(v0);
v26 = t_26;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_27 = f_bd_s_n_29(v0);
v27 = t_27;
tn_ks = ks; tn_ksd = ksd;
float t_28 = f_get_f32(v0);
v28 = t_28;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_29 = f_bd_As_n_19(v0);
v29 = t_29;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_30 = f_bd_As_n_20(v0);
v30 = t_30;
tn_ks = ks; tn_ksd = ksd;
int32_t t_31 = f_get_int_reflect(v0);
v31 = t_31;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_32 = f_bd_s_n_29(v0);
v32 = t_32;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_33 = f_bd_s_n_30(v0);
v33 = t_33;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_34 = f_bd_As_n_21(v0);
v34 = t_34;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_35 = f_bd_As_n_20(v0);
v35 = t_35;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_36 = f_get_bool_reflect(v0);
v36 = t_36;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_37 = f_bd_As_n_20(v0);
v37 = t_37;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_38 = f_get_bool_reflect(v0);
v38 = t_38;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_39 = f_get_bool_reflect(v0);
v39 = t_39;
tn_ks = ks; tn_ksd = ksd;
int32_t t_40 = f_get_int_reflect(v0);
v40 = t_40;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_41 = f_bd_s_n_30(v0);
v41 = t_41;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_42 = f_bd_s_n_29(v0);
v42 = t_42;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_43 = f_bd_s_n_29(v0);
v43 = t_43;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_44 = f_bd_s_n_29(v0);
v44 = t_44;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_45 = f_bd_As_n_20(v0);
v45 = t_45;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_46 = f_bd_As_n_19(v0);
v46 = t_46;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Noise * t_47 = f_bd_s_n_34(v0);
v47 = t_47;
tn_ks = ks; tn_ksd = ksd;
float t_48 = f_get_f32(v0);
v48 = t_48;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_49 = f_bd_s_n_29(v0);
v49 = t_49;
tn_ks = ks; tn_ksd = ksd;
float t_50 = f_get_f32(v0);
v50 = t_50;
tn_ks = ks; tn_ksd = ksd;
float t_51 = f_get_f32(v0);
v51 = t_51;
tn_ks = ks; tn_ksd = ksd;
float t_52 = f_get_f32(v0);
v52 = t_52;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_53 = f_get_bool_reflect(v0);
v53 = t_53;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_54 = f_bd_s_n_30(v0);
v54 = t_54;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Collision * t_55 = f_bd_s_n_37(v0);
v55 = t_55;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_56 = f_bd_As_n_23(v0);
v56 = t_56;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Trail * t_57 = f_bd_s_n_39(v0);
v57 = t_57;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Light * t_58 = f_bd_s_n_40(v0);
v58 = t_58;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_59 = f_get_bool_reflect(v0);
v59 = t_59;
tn_ks = ks; tn_ksd = ksd;
float t_60 = f_get_f32(v0);
v60 = t_60;
tn_ks = ks; tn_ksd = ksd;
float t_61 = f_get_f32(v0);
v61 = t_61;
tn_ks = ks; tn_ksd = ksd;
int32_t t_62 = f_get_int_reflect(v0);
v62 = t_62;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_63 = f_get_str_reflect(v0);
v63 = t_63;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_64 = f_bd_s_n_30(v0);
v64 = t_64;
tn_ks = ks; tn_ksd = ksd;
float t_65 = f_get_f32(v0);
v65 = t_65;
tn_ks = ks; tn_ksd = ksd;
float t_66 = f_get_f32(v0);
v66 = t_66;
tn_ks = ks; tn_ksd = ksd;
float t_67 = f_get_f32(v0);
v67 = t_67;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_68 = f_get_bool_reflect(v0);
v68 = t_68;
tn_ks = ks; tn_ksd = ksd;
float t_69 = f_get_f32(v0);
v69 = t_69;
tn_ks = ks; tn_ksd = ksd;
int32_t t_70 = f_get_int_reflect(v0);
v70 = t_70;
tn_ks = ks; tn_ksd = ksd;
float t_71 = f_get_f32(v0);
v71 = t_71;
tn_ks = ks; tn_ksd = ksd;
float t_72 = f_get_f32(v0);
v72 = t_72;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_73 = f_get_bool_reflect(v0);
v73 = t_73;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_74 = f_bd_s_n_29(v0);
v74 = t_74;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_75 = f_bd_s_n_29(v0);
v75 = t_75;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_76 = f_get_bool_reflect(v0);
v76 = t_76;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_77 = f_bd_s_n_29(v0);
v77 = t_77;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_78 = f_bd_s_n_29(v0);
v78 = t_78;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_79 = f_bd_s_n_29(v0);
v79 = t_79;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_80 = f_bd_As_n_20(v0);
v80 = t_80;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_81 = f_bd_As_n_19(v0);
v81 = t_81;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_82 = f_bd_As_n_19(v0);
v82 = t_82;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_83 = f_bd_As_n_19(v0);
v83 = t_83;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_84 = f_get_bool_reflect(v0);
v84 = t_84;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_85 = f_bd_s_n_29(v0);
v85 = t_85;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_86 = f_bd_s_n_29(v0);
v86 = t_86;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_BySpeed * t_87 = f_bd_s_n_41(v0);
v87 = t_87;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_VelocityOverLife * t_88 = f_bd_s_n_42(v0);
v88 = t_88;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Force * t_89 = f_bd_s_n_43(v0);
v89 = t_89;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Limits * t_90 = f_bd_s_n_44(v0);
v90 = t_90;
tn_ks = ks; tn_ksd = ksd;
float t_91 = f_get_f32(v0);
v91 = t_91;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_92 = f_get_bool_reflect(v0);
v92 = t_92;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_93 = f_get_bool_reflect(v0);
v93 = t_93;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Inherit * t_94 = f_bd_s_n_45(v0);
v94 = t_94;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_BySpeed * t_95 = f_bd_s_n_41(v0);
v95 = t_95;
tn_ks = ks; tn_ksd = ksd;
float t_96 = f_get_f32(v0);
v96 = t_96;
tn_ks = ks; tn_ksd = ksd;
int32_t t_97 = f_get_int_reflect(v0);
v97 = t_97;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_98 = f_bd_s_n_29(v0);
v98 = t_98;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Range * t_99 = f_bd_s_n_29(v0);
v99 = t_99;
tn_ks = ks; tn_ksd = ksd;
float t_100 = f_get_f32(v0);
v100 = t_100;
tn_ks = ks; tn_ksd = ksd;
float t_101 = f_get_f32(v0);
v101 = t_101;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_102 = f_bd_Astr(v0);
v102 = t_102;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_103 = f_bd_s_n_30(v0);
v103 = t_103;
tn_ks = ks; tn_ksd = ksd;
float t_104 = f_get_f32(v0);
v104 = t_104;
tn_ks = ks; tn_ksd = ksd;
int32_t t_105 = f_get_int_reflect(v0);
v105 = t_105;
tn_ks = ks; tn_ksd = ksd;
int32_t t_106 = f_get_int_reflect(v0);
v106 = t_106;
tn_ks = ks; tn_ksd = ksd;
float t_107 = f_get_f32(v0);
v107 = t_107;
tn_ks = ks; tn_ksd = ksd;
float t_108 = f_get_f32(v0);
v108 = t_108;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_109 = f_bd_Astr(v0);
v109 = t_109;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_110 = f_get_bool_reflect(v0);
v110 = t_110;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Trigger * t_111 = f_bd_s_n_47(v0);
v111 = t_111;
S_fx_effect_Emitter * t_112 = tn_alloc(sizeof(S_fx_effect_Emitter));
t_112->f0 = v1;
t_112->f1 = v2;
t_112->f2 = v3;
t_112->f3 = v4;
t_112->f4 = v5;
t_112->f5 = v6;
t_112->f6 = v7;
t_112->f7 = v8;
t_112->f8 = v9;
t_112->f9 = v10;
t_112->f10 = v11;
t_112->f11 = v12;
t_112->f12 = v13;
t_112->f13 = v14;
t_112->f14 = v15;
t_112->f15 = v16;
t_112->f16 = v17;
t_112->f17 = v18;
t_112->f18 = v19;
t_112->f19 = v20;
t_112->f20 = v21;
t_112->f21 = v22;
t_112->f22 = v23;
t_112->f23 = v24;
t_112->f24 = v25;
t_112->f25 = v26;
t_112->f26 = v27;
t_112->f27 = v28;
t_112->f28 = v29;
t_112->f29 = v30;
t_112->f30 = v31;
t_112->f31 = v32;
t_112->f32 = v33;
t_112->f33 = v34;
t_112->f34 = v35;
t_112->f35 = v36;
t_112->f36 = v37;
t_112->f37 = v38;
t_112->f38 = v39;
t_112->f39 = v40;
t_112->f40 = v41;
t_112->f41 = v42;
t_112->f42 = v43;
t_112->f43 = v44;
t_112->f44 = v45;
t_112->f45 = v46;
t_112->f46 = v47;
t_112->f47 = v48;
t_112->f48 = v49;
t_112->f49 = v50;
t_112->f50 = v51;
t_112->f51 = v52;
t_112->f52 = v53;
t_112->f53 = v54;
t_112->f54 = v55;
t_112->f55 = v56;
t_112->f56 = v57;
t_112->f57 = v58;
t_112->f58 = v59;
t_112->f59 = v60;
t_112->f60 = v61;
t_112->f61 = v62;
t_112->f62 = v63;
t_112->f63 = v64;
t_112->f64 = v65;
t_112->f65 = v66;
t_112->f66 = v67;
t_112->f67 = v68;
t_112->f68 = v69;
t_112->f69 = v70;
t_112->f70 = v71;
t_112->f71 = v72;
t_112->f72 = v73;
t_112->f73 = v74;
t_112->f74 = v75;
t_112->f75 = v76;
t_112->f76 = v77;
t_112->f77 = v78;
t_112->f78 = v79;
t_112->f79 = v80;
t_112->f80 = v81;
t_112->f81 = v82;
t_112->f82 = v83;
t_112->f83 = v84;
t_112->f84 = v85;
t_112->f85 = v86;
t_112->f86 = v87;
t_112->f87 = v88;
t_112->f88 = v89;
t_112->f89 = v90;
t_112->f90 = v91;
t_112->f91 = v92;
t_112->f92 = v93;
t_112->f93 = v94;
t_112->f94 = v95;
t_112->f95 = v96;
t_112->f96 = v97;
t_112->f97 = v98;
t_112->f98 = v99;
t_112->f99 = v100;
t_112->f100 = v101;
t_112->f101 = v102;
t_112->f102 = v103;
t_112->f103 = v104;
t_112->f104 = v105;
t_112->f105 = v106;
t_112->f106 = v107;
t_112->f107 = v108;
t_112->f108 = v109;
t_112->f109 = v110;
t_112->f110 = v111;
return t_112;
}
static tn_arr * f_bd_As_n_25(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22733129917);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22733129917);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) {
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Emitter * t_4 = f_bd_s_n_48(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((S_fx_effect_Emitter * *)v1->p)[v1->len++] = t_4;
}

}

return v1;
}
static S_fx_effect_ForceField * f_bd_s_n_49(S_reflect_Reader * v0) {
S_fx_effect_Triple v1;
uint8_t v2;
float v3;
float v4;
float v5;
S_fx_effect_Triple v6;
float v7;
float v8;
float v9;
float v10;
float v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_1 = f_bd_s_n_30(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_2 = f_get_bool_reflect(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
float t_5 = f_get_f32(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Triple t_6 = f_bd_s_n_30(v0);
v6 = t_6;
tn_ks = ks; tn_ksd = ksd;
float t_7 = f_get_f32(v0);
v7 = t_7;
tn_ks = ks; tn_ksd = ksd;
float t_8 = f_get_f32(v0);
v8 = t_8;
tn_ks = ks; tn_ksd = ksd;
float t_9 = f_get_f32(v0);
v9 = t_9;
tn_ks = ks; tn_ksd = ksd;
float t_10 = f_get_f32(v0);
v10 = t_10;
tn_ks = ks; tn_ksd = ksd;
float t_11 = f_get_f32(v0);
v11 = t_11;
S_fx_effect_ForceField * t_12 = tn_alloc(sizeof(S_fx_effect_ForceField));
t_12->f0 = v1;
t_12->f1 = v2;
t_12->f2 = v3;
t_12->f3 = v4;
t_12->f4 = v5;
t_12->f5 = v6;
t_12->f6 = v7;
t_12->f7 = v8;
t_12->f8 = v9;
t_12->f9 = v10;
t_12->f10 = v11;
return t_12;
}
static tn_arr * f_bd_As_n_26(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22733129940);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22733129940);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_ForceField * t_6 = f_bd_s_n_49(v0);
static const int32_t D_7[] = { 0, 3, 60, 0, -1 };
S_fx_effect_ForceField * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_ForceField * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_MaterialTrack * f_bd_s_n_50(S_reflect_Reader * v0) {
tn_str * v1;
tn_arr * v2;
float v3;
float v4;
tn_arr * v5;
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_1 = f_get_str_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_2 = f_bd_As_n_20(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
float t_4 = f_get_f32(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_5 = f_bd_Astr(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_6 = f_get_str_reflect(v0);
v6 = t_6;
S_fx_effect_MaterialTrack * t_7 = tn_alloc(sizeof(S_fx_effect_MaterialTrack));
t_7->f0 = v1;
t_7->f1 = v2;
t_7->f2 = v3;
t_7->f3 = v4;
t_7->f4 = v5;
t_7->f5 = v6;
return t_7;
}
static tn_arr * f_bd_As_n_27(S_reflect_Reader * v0) {
tn_arr * v1;
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 22733129958);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 22733129958);
#endif
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
int32_t t_2 = f_get_len(v0);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
S_fx_effect_MaterialTrack * t_6 = f_bd_s_n_50(v0);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_7[] = { 0, 3, 40, 4, 0, 13, 8, 14, 16, 18, 24, 13, -1, 1, 2, 20, 0, -1, 2, 8, 13, -1 };
#else
static const int32_t D_7[] = { 0, 3, 24, 4, 0, 13, 4, 14, 16, 18, 20, 13, -1, 1, 2, 20, 0, -1, 2, 4, 13, -1 };
#endif
S_fx_effect_MaterialTrack * t_8 = tn_keep_made(t_6, &sv0, D_7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
#endif
((S_fx_effect_MaterialTrack * *)v1->p)[v1->len++] = t_8;
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return v1;
}
static S_fx_effect_Model * f_bd_s_n_51(S_reflect_Reader * v0) {
tn_str * v1;
tn_str * v2;
float v3;
uint8_t v4;
uint8_t v5;
tn_arr * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_1 = f_get_str_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_str * t_2 = f_get_str_reflect(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
float t_3 = f_get_f32(v0);
v3 = t_3;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_4 = f_get_bool_reflect(v0);
v4 = t_4;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_5 = f_get_bool_reflect(v0);
v5 = t_5;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_6 = f_bd_As_n_27(v0);
v6 = t_6;
S_fx_effect_Model * t_7 = tn_alloc(sizeof(S_fx_effect_Model));
t_7->f0 = v1;
t_7->f1 = v2;
t_7->f2 = v3;
t_7->f3 = v4;
t_7->f4 = v5;
t_7->f5 = v6;
return t_7;
}
static S_fx_effect_Effect * f_bd_s_n_52(S_reflect_Reader * v0) {
tn_arr * v1;
tn_arr * v2;
S_fx_effect_Model * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_1 = f_bd_As_n_25(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
tn_arr * t_2 = f_bd_As_n_26(v0);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Model * t_3 = f_bd_s_n_51(v0);
v3 = t_3;
S_fx_effect_Effect * t_4 = tn_alloc(sizeof(S_fx_effect_Effect));
t_4->f0 = v1;
t_4->f1 = v2;
t_4->f2 = v3;
return t_4;
}
static tn_enum * f_decode_s_n_9(tn_arr * v0) {
S_reflect_Reader * v1;
S_fx_effect_Effect * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_reflect_Reader * t_1 = f_reader_reflect(v0);
v1 = t_1;
tn_ks = ks; tn_ksd = ksd;
S_fx_effect_Effect * t_2 = f_bd_s_n_52(v1);
v2 = t_2;
tn_ks = ks; tn_ksd = ksd;
f_done_reflect(v1);
tn_str * t_3 = v1->f3;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)))) {
tn_str * t_5 = v1->f3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_373));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_373));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_373 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_373 *)t_6)->f0 = t_5;
#endif
return t_6;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_69a39021));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_451337a6));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_69a39021 *)t_7)->f0 = v2;
#else
((V_451337a6 *)t_7)->f0 = v2;
#endif
return t_7;
}
static inline int64_t f_cut_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
int64_t t_2 = INT64_C(65536);
return (t_1 / t_2);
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
#if __SIZEOF_POINTER__ == 8
static inline S_collections_Heap__640b85ba_4 * f_heap_int_(void) {
#else
static inline S_collections_Heap__4d16e6a3_4 * f_heap_int_(void) {
#endif
tn_arr * v0;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5181, 99170124006);
v0 = t_1;
#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_4 * t_2 = tn_alloc(sizeof(S_collections_Heap__640b85ba_4));
#else
S_collections_Heap__4d16e6a3_4 * t_2 = tn_alloc(sizeof(S_collections_Heap__4d16e6a3_4));
#endif
t_2->f0 = v0;
t_2->f1 = 0;
return t_2;
}
#if __SIZEOF_POINTER__ == 8
static void f_heap_push_int_(S_collections_Heap__640b85ba_4 * v0, int32_t v1) {
#else
static void f_heap_push_int_(S_collections_Heap__4d16e6a3_4 * v0, int32_t v1) {
#endif
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
tn_del_alive(t_1, 0, 99170124028);
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
((int32_t *)t_1->p)[t_1->len++] = v1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
f_sift_up_int_(v0, (t_3 - 1));
}
#if __SIZEOF_POINTER__ == 8
static inline int32_t f_heap_len_int_(S_collections_Heap__640b85ba_4 * v0) {
#else
static inline int32_t f_heap_len_int_(S_collections_Heap__4d16e6a3_4 * v0) {
#endif
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
return t_2;
}
#if __SIZEOF_POINTER__ == 8
static E_9212486c f_heap_pop_int_(S_collections_Heap__640b85ba_4 * v0) {
#else
static E_9212486c f_heap_pop_int_(S_collections_Heap__4d16e6a3_4 * v0) {
#endif
int32_t v1;
int32_t v2;
int32_t v3;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
v1 = t_2;
if ((v1 == 0)) {
return ((E_9212486c){ .tag = 1 });
}
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 99170124037, t_4, t_3->len);
int32_t t_5 = ((int32_t *)t_3->p)[t_4];
v2 = t_5;
tn_arr * t_6 = v0->f0;
if (__builtin_expect(t_6->len == 0, 0)) tn_panic(4, 99170124038, 0, 0);
int32_t t_7 = ((int32_t *)t_6->p)[--t_6->len];
v3 = t_7;
if ((v1 > 1)) {
f_sift_hole_int_(v0, v3);
}
return ((E_9212486c){ .tag = 0, .v0_0 = v2 });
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
tn_arr * t_5 = tn_arr_slice(v0, v1, (int64_t)v2, 1, 5176, 19444793355);
tn_str * t_6 = tn_str_bytes(t_5);
static const struct { int32_t len; char d[66]; } s_7 = { 65, { 39,32,105,115,32,110,111,116,32,97,32,112,108,97,105,110,32,100,101,99,105,109,97,108,32,40,101,120,112,111,110,101,110,116,115,32,97,114,101,32,110,111,116,32,97,108,108,111,119,101,100,32,105,110,32,103,97,109,101,32,100,97,116,97,41,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_6, ((tn_str *)&s_7) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_386));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_386));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_386 *)t_9)->f0 = t_8;
#else
((V_ea9277c9_386 *)t_9)->f0 = t_8;
#endif
return t_9;
}
#if __SIZEOF_POINTER__ == 8
static void f_sift_up_int_(S_collections_Heap__640b85ba_4 * v0, int32_t v1) {
#else
static void f_sift_up_int_(S_collections_Heap__4d16e6a3_4 * v0, int32_t v1) {
#endif
tn_arr * v2;
int64_t v3;
int32_t v4;
int64_t v5;
int32_t v6;
int64_t v7;
int32_t v8;
tn_arr * t_1 = v0->f0;
v2 = t_1;
v3 = ((int64_t)v1);
if (__builtin_expect((uint64_t)v3 >= (uint64_t)v2->len, 0)) tn_panic(1, 19679674597, v3, v2->len);
int32_t t_2 = ((int32_t *)v2->p)[v3];
v4 = t_2;
uint8_t t_3 = v0->f1;
if (t_3) {
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
for (;;) {
if (!(v3 > INT64_C(0))) break;
v5 = ((v3 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v5 >= (uint64_t)l_4, 0)) tn_panic(1, 19679674601, v5, l_4);
int32_t t_5 = ((int32_t *)d_4)[v5];
v6 = t_5;
if ((v6 >= v4)) {
break;
}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)l_4, 0)) tn_panic(1, 19679674605, v3, l_4);
((int32_t *)d_4)[v3] = v6;
v3 = v5;
}


} else {
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
for (;;) {
if (!(v3 > INT64_C(0))) break;
v7 = ((v3 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v7 >= (uint64_t)l_6, 0)) tn_panic(1, 19679674611, v7, l_6);
int32_t t_7 = ((int32_t *)d_6)[v7];
v8 = t_7;
if ((v8 <= v4)) {
break;
}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)l_6, 0)) tn_panic(1, 19679674615, v3, l_6);
((int32_t *)d_6)[v3] = v8;
v3 = v7;
}


}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)v2->len, 0)) tn_panic(1, 19679674619, v3, v2->len);
((int32_t *)v2->p)[v3] = v4;
}
#if __SIZEOF_POINTER__ == 8
static void f_sift_hole_int_(S_collections_Heap__640b85ba_4 * v0, int32_t v1) {
#else
static void f_sift_hole_int_(S_collections_Heap__4d16e6a3_4 * v0, int32_t v1) {
#endif
tn_arr * v2;
int64_t v3;
int64_t v4;
int64_t v5;
int32_t v6;
int32_t v7;
int64_t v8;
int32_t v9;
int64_t v10;
int32_t v11;
int32_t v12;
int64_t v13;
int32_t v14;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v2->len;
v3 = ((int64_t)t_2);
v4 = INT64_C(0);
uint8_t t_3 = v0->f1;
if (t_3) {
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
for (;;) {
if (!1) break;
v5 = ((INT64_C(2) * v4) + INT64_C(1));
if ((v5 >= v3)) {
break;
}
if (__builtin_expect((uint64_t)v5 >= (uint64_t)l_4, 0)) tn_panic(1, 19679674683, v5, l_4);
int32_t t_5 = ((int32_t *)d_4)[v5];
v6 = t_5;
if (((v5 + INT64_C(1)) < v3)) {
int64_t t_6 = (v5 + INT64_C(1));
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 19679674685, t_6, l_4);
int32_t t_7 = ((int32_t *)d_4)[t_6];
v7 = t_7;
if ((v7 > v6)) {
v5 = (v5 + INT64_C(1));
v6 = v7;
}
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_4, 0)) tn_panic(1, 19679674691, v4, l_4);
((int32_t *)d_4)[v4] = v6;
v4 = v5;
}


int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
for (;;) {
if (!(v4 > INT64_C(0))) break;
v8 = ((v4 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v8 >= (uint64_t)l_8, 0)) tn_panic(1, 19679674696, v8, l_8);
int32_t t_9 = ((int32_t *)d_8)[v8];
v9 = t_9;
if ((v9 >= v1)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_8, 0)) tn_panic(1, 19679674700, v4, l_8);
((int32_t *)d_8)[v4] = v9;
v4 = v8;
}


} else {
int64_t l_10 = v2->len; void *d_10 = (void *)v2->p;
for (;;) {
if (!1) break;
v10 = ((INT64_C(2) * v4) + INT64_C(1));
if ((v10 >= v3)) {
break;
}
if (__builtin_expect((uint64_t)v10 >= (uint64_t)l_10, 0)) tn_panic(1, 19679674709, v10, l_10);
int32_t t_11 = ((int32_t *)d_10)[v10];
v11 = t_11;
if (((v10 + INT64_C(1)) < v3)) {
int64_t t_12 = (v10 + INT64_C(1));
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_10, 0)) tn_panic(1, 19679674711, t_12, l_10);
int32_t t_13 = ((int32_t *)d_10)[t_12];
v12 = t_13;
if ((v12 < v11)) {
v10 = (v10 + INT64_C(1));
v11 = v12;
}
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_10, 0)) tn_panic(1, 19679674717, v4, l_10);
((int32_t *)d_10)[v4] = v11;
v4 = v10;
}


int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
for (;;) {
if (!(v4 > INT64_C(0))) break;
v13 = ((v4 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_14, 0)) tn_panic(1, 19679674722, v13, l_14);
int32_t t_15 = ((int32_t *)d_14)[v13];
v14 = t_15;
if ((v14 <= v1)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_14, 0)) tn_panic(1, 19679674726, v4, l_14);
((int32_t *)d_14)[v4] = v14;
v4 = v13;
}


}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)v2->len, 0)) tn_panic(1, 19679674730, v4, v2->len);
((int32_t *)v2->p)[v4] = v1;
}
static inline int64_t f_graph_play_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_graph_play_Play * t_1 = *(S_graph_play_Play * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_graph_play(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t PlayDo;
enum { PlayDo_FACTS = 0, PlayDo_END = 1, PlayDo_START = 2, PlayDo_START_SHARED = 3, PlayDo_NAMES = 4, PlayDo_SOURCES = 5, PlayDo_PARAM = 6, PlayDo_NAMED = 7, PlayDo_BURST = 8, PlayDo_VIEW = 9, PlayDo_STEP = 10, PlayDo_STEP_GAS = 11, PlayDo_DRAW = 12, PlayDo_SEED = 13, PlayDo_CARD_PLACES = 14, PlayDo_CARD_LOOKS = 15, PlayDo_CLEAR = 16 };
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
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
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_fn_PlayDo_long_long_ptr_ptr__long
#define FL_TYPE_fl_fn_PlayDo_long_long_ptr_ptr__long
typedef struct { int64_t (*fn)(void *ctx, PlayDo, int64_t, int64_t, void *, void *); void *ctx; } fl_fn_PlayDo_long_long_ptr_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_PlayDo_long_long_ptr_ptr__long) == FL_ALIGNOF(void *));
#endif
fl_fn_PlayDo_long_long_ptr_ptr__long nemi_fdg_graph_play(void *host);
fl_str nemi_fdg_graph_card_fault(fl_arr_u8 effect, int32_t has, fl_str look, fl_str program, fl_arr_int customs);
fl_str nemi_fdg_graph_settings_fault(int64_t room, int64_t burst, int32_t has, fl_arr_f32 numbers, fl_arr_f32 sizes, fl_arr_f32 colours, fl_arr_f32 drags);
fl_arr_f32 nemi_fdg_graph_curves(fl_arr_f32 sizes, fl_arr_f32 colours, fl_arr_f32 drags);
fl_str nemi_fdg_graph_look_fault(fl_arr_u8 text, bool birth_random, fl_arr_int sources);
int32_t nemi_fdg_graph_choice(int32_t wants, bool is_cloud, bool has_names, bool serves);
fl_str nemi_fdg_graph_choice_fault(int32_t n);
fl_str nemi_fdg_graph_fingerprint(fl_str graph, fl_str changes, fl_arr_long flags, bool owned, fl_arr_f32 cloud, int32_t whole, int64_t volume, fl_arr_u8 files);
int32_t nemi_fdg_graph_take(fl_arr_f32 rows, fl_arr_f32 given, fl_arr_f32 next, fl_arr_int counts);
bool nemi_fdg_graph_inputs_go_on(fl_arr_f32 old, fl_arr_f32 a1, fl_arr_f32 values);
fl_arr_str nemi_fdg_shader_graph(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str expected, bool both, fl_arr_int about);
fl_arr_str nemi_fdg_shader_graph_fill(fl_str shader, fl_str lines, fl_str colour, int32_t pictures, bool metal, fl_arr_f32 regions);
fl_str nemi_fdg_shader_graph_nodes(fl_arr_int about);
fl_str nemi_fdg_shader_graph_usual(fl_str domain);
static int64_t fl_shim_43d4c605(void *ctx, PlayDo a0, int64_t a1, int64_t a2, void * a3, void * a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *, void *))*(void **)ctx)(ctx, (uint8_t)(a0), (int64_t)(a1), (int64_t)(a2), (void *)(a3), (void *)(a4));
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
__attribute__((visibility("default"))) fl_fn_PlayDo_long_long_ptr_ptr__long nemi_fdg_graph_play(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_graph_play_of(q0);
		tn_lib_ok();
		fl_fn_PlayDo_long_long_ptr_ptr__long r = (fl_fn_PlayDo_long_long_ptr_ptr__long){ fl_shim_43d4c605, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_PlayDo_long_long_ptr_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_card_fault(fl_arr_u8 fl_a0, int32_t fl_a1, fl_str fl_a2, fl_str fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_str * x = f_graph_card_fault(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_settings_fault(int64_t fl_a0, int64_t fl_a1, int32_t fl_a2, fl_arr_f32 fl_a3, fl_arr_f32 fl_a4, fl_arr_f32 fl_a5, fl_arr_f32 fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(4);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_str * x = f_graph_settings_fault(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) fl_arr_f32 nemi_fdg_graph_curves(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * x = f_graph_curves(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_look_fault(fl_arr_u8 fl_a0, bool fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_str * x = f_graph_look_fault(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_graph_choice(int32_t fl_a0, bool fl_a1, bool fl_a2, bool fl_a3) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_graph_choice((int32_t)(fl_a0), (uint8_t)((fl_a1) != 0), (uint8_t)((fl_a2) != 0), (uint8_t)((fl_a3) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_choice_fault(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_graph_choice_fault(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_graph_fingerprint(fl_str fl_a0, fl_str fl_a1, fl_arr_long fl_a2, bool fl_a3, fl_arr_f32 fl_a4, int32_t fl_a5, int64_t fl_a6, fl_arr_u8 fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int32_t q5 = (int32_t)(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		tn_str * x = f_graph_fingerprint(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_graph_take(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, fl_arr_int fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_graph_take(&s0, &s1, &s2, &s3);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (int32_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		int32_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		int32_t x = f_graph_take(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_graph_inputs_go_on(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_graph_inputs_go_on(&s0, &s1, &s2);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return ((x) != 0);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		bool none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		uint8_t x = f_graph_inputs_go_on(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_shader_graph(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_str fl_a2, bool fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * x = f_shader_graph_of(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_shader_graph_fill(fl_str fl_a0, fl_str fl_a1, fl_str fl_a2, int32_t fl_a3, bool fl_a4, fl_arr_f32 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		int32_t q3 = (int32_t)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * x = f_shader_graph_fill(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_shader_graph_nodes(fl_arr_int fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_str * x = f_shader_graph_nodes(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_shader_graph_usual(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * x = f_shader_graph_usual(q0);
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
